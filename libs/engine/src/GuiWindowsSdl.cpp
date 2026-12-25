#include "GuiWindows.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <string_view>
#include <utility>
#include <vector>

#include <imgui.h>
#include <imgui_impl_raylib.h>
#include <raylib.h>

#include <SDL3/SDL.h>

#include <core/Assert.h>

#include "SdlWindows.h"
#include "engine/DrawTarget.h"
#include "engine/Graphics.h"

namespace engine
{
    namespace
    {
        constexpr std::array<std::string_view, 3> SYSTEMS = { "windows", "x11", "cocoa" }; // Where a program can place its windows
        constexpr const char* IS_CLOSING = "CppTemplate.isClosing"; // Set by our addition to raylib
        constexpr int FRAMES_TO_SETTLE = 10; // Before a window that isn't where it was put must have been moved by someone

        struct Place
        {
            int x = 0;
            int y = 0;

            bool operator==(const Place&) const = default;
        };

        // One of the system's windows
        struct SideWindow
        {
            SDL_Window* pWindow = nullptr;
            SceneTarget target;
            Place size;
            Place put; // Where we last put it, from the main window's corner
            Place putSize;
            int framesSincePut = 0;
            bool isDrawn = false; // Since it was last shown
            bool canShow = false;
        };

        Place findPlace(SDL_Window* pWindow)
        {
            Place place;
            if (!SDL_GetWindowPosition(pWindow, &place.x, &place.y))
            {
                TraceLog(LOG_WARNING, "SDL: %s", SDL_GetError());
            }
            return place;
        }

        // Null for the main window, which isn't one of ours
        SideWindow* findSide(const ImGuiViewport* pViewport)
        {
            CORE_ASSERT(pViewport != nullptr);
            return static_cast<SideWindow*>(pViewport->PlatformUserData);
        }

        SDL_Window* findSystems(const ImGuiViewport* pViewport)
        {
            const SideWindow* pSide = findSide(pViewport);
            return pSide != nullptr ? pSide->pWindow : GetMainSdlWindow();
        }

        void check(bool hasWorked)
        {
            if (!hasWorked)
            {
                TraceLog(LOG_WARNING, "SDL: %s", SDL_GetError());
            }
        }

        // Each of ImGui's units is as many pixels as the scale says
        Place toPixels(ImVec2 units, float scale)
        {
            CORE_ASSERT(scale > 0.0f);
            return { (int)std::lround(units.x * scale), (int)std::lround(units.y * scale) };
        }

        ImVec2 toUnits(Place pixels, float scale)
        {
            CORE_ASSERT(scale > 0.0f);
            return { (float)pixels.x / scale, (float)pixels.y / scale };
        }

        ImVec2 findCorner(const SDL_Rect& area, Place main, float scale)
        {
            return toUnits({ area.x - main.x, area.y - main.y }, scale);
        }

        void readMonitors(Place main, float scale)
        {
            ImVector<ImGuiPlatformMonitor>& monitors = ImGui::GetPlatformIO().Monitors;
            int count = 0;
            SDL_DisplayID* pDisplays = SDL_GetDisplays(&count);
            monitors.resize(0);
            for (int i = 0; pDisplays != nullptr && i < count; i++)
            {
                SDL_Rect whole{};
                SDL_Rect work{};
                if (!SDL_GetDisplayBounds(pDisplays[i], &whole))
                {
                    continue;
                }
                const bool hasWork = SDL_GetDisplayUsableBounds(pDisplays[i], &work) && work.w > 0 && work.h > 0;
                work = hasWork ? work : whole;
                ImGuiPlatformMonitor monitor;
                monitor.MainPos = findCorner(whole, main, scale);
                monitor.MainSize = toUnits({ whole.w, whole.h }, scale);
                monitor.WorkPos = findCorner(work, main, scale);
                monitor.WorkSize = toUnits({ work.w, work.h }, scale);
                monitors.push_back(monitor);
            }
            SDL_free(pDisplays);
            CORE_ASSERT(count >= 0);
        }
    }

    struct GuiWindows::State
    {
        std::vector<std::unique_ptr<SideWindow>> sides;
        Place main; // Where the main window is
        float scale = 1.0f;
        bool isOn = false;

        void open(ImGuiViewport* pViewport);
        void close(ImGuiViewport* pViewport);
        void place(ImGuiViewport* pViewport, ImVec2 corner);
        void resize(ImGuiViewport* pViewport, ImVec2 size);
        void noteChanges(ImGuiViewport* pViewport, bool hasMainMoved);
        void draw(ImGuiViewport* pViewport);
        static State& get();
        static void setCallbacks(ImGuiPlatformIO& platform);
    };

    GuiWindows::State& GuiWindows::State::get()
    {
        State* pState = static_cast<State*>(ImGui::GetIO().BackendPlatformUserData);
        CORE_ASSERT(pState != nullptr);
        return *pState;
    }

    void GuiWindows::State::open(ImGuiViewport* pViewport)
    {
        const auto has = [pViewport](ImGuiViewportFlags flag) { return (pViewport->Flags & flag) != 0; };
        const Place size = toPixels(pViewport->Size, scale);
        SDL_WindowFlags flags = SDL_WINDOW_HIDDEN;
        flags |= has(ImGuiViewportFlags_NoDecoration) ? SDL_WINDOW_BORDERLESS : SDL_WINDOW_RESIZABLE;
        flags |= has(ImGuiViewportFlags_NoTaskBarIcon) ? SDL_WINDOW_UTILITY : 0;
        flags |= has(ImGuiViewportFlags_TopMost) ? SDL_WINDOW_ALWAYS_ON_TOP : 0;
        CORE_ASSERT(pViewport->PlatformUserData == nullptr);
        std::unique_ptr<SideWindow> pSide = std::make_unique<SideWindow>();
        pSide->putSize = { std::max(1, size.x), std::max(1, size.y) };
        pSide->pWindow = SDL_CreateWindow("", pSide->putSize.x, pSide->putSize.y, flags);
        if (pSide->pWindow != nullptr)
        {
            if (!has(ImGuiViewportFlags_TopMost))
            {
                check(SDL_SetWindowParent(pSide->pWindow, GetMainSdlWindow())); // So the main one never covers it
            }
            check(SDL_StartTextInput(pSide->pWindow));
            pSide->canShow = graphics::openWindow(pSide->pWindow);
        }
        else
        {
            check(false);
        }
        isOn = isOn && pSide->canShow; // They all stay inside from then on
        pViewport->PlatformUserData = pSide.get();
        sides.push_back(std::move(pSide));
        CORE_ASSERT(findSide(pViewport) == sides.back().get());
    }

    void GuiWindows::State::close(ImGuiViewport* pViewport)
    {
        SideWindow* pSide = findSide(pViewport);
        pViewport->PlatformUserData = nullptr;
        if (pSide == nullptr) // The main one, which closes by itself
        {
            return;
        }
        const auto it = std::find_if(sides.begin(), sides.end(), [pSide](const std::unique_ptr<SideWindow>& pOther) { return pOther.get() == pSide; });
        if (!CORE_ASSERT(it != sides.end()))
        {
            return;
        }
        pSide->target.unload();
        if (pSide->pWindow != nullptr)
        {
            graphics::closeWindow(pSide->pWindow);
            SDL_DestroyWindow(pSide->pWindow);
        }
        sides.erase(it);
        CORE_ASSERT(pViewport->PlatformUserData == nullptr);
    }

    void GuiWindows::State::place(ImGuiViewport* pViewport, ImVec2 corner)
    {
        SideWindow* pSide = findSide(pViewport);
        if (!CORE_ASSERT(pSide != nullptr) || pSide->pWindow == nullptr)
        {
            return;
        }
        CORE_ASSERT(scale > 0.0f);
        pSide->put = toPixels(corner, scale);
        pSide->framesSincePut = 0;
        check(SDL_SetWindowPosition(pSide->pWindow, main.x + pSide->put.x, main.y + pSide->put.y));
    }

    void GuiWindows::State::resize(ImGuiViewport* pViewport, ImVec2 size)
    {
        SideWindow* pSide = findSide(pViewport);
        const Place pixels = toPixels(size, scale);
        if (CORE_ASSERT(pSide != nullptr) && pSide->pWindow != nullptr)
        {
            pSide->putSize = { std::max(1, pixels.x), std::max(1, pixels.y) };
            pSide->framesSincePut = 0;
            check(SDL_SetWindowSize(pSide->pWindow, pSide->putSize.x, pSide->putSize.y));
        }
        CORE_ASSERT(pixels.x >= 0 && pixels.y >= 0);
    }

    void GuiWindows::State::noteChanges(ImGuiViewport* pViewport, bool hasMainMoved)
    {
        SideWindow* pSide = findSide(pViewport);
        if (pSide == nullptr || pSide->pWindow == nullptr)
        {
            return;
        }
        const SDL_PropertiesID properties = SDL_GetWindowProperties(pSide->pWindow);
        const Place at = findPlace(pSide->pWindow);
        const Place now = { at.x - main.x, at.y - main.y };
        pSide->framesSincePut = std::min(pSide->framesSincePut + 1, FRAMES_TO_SETTLE);
        const bool isSettled = pSide->framesSincePut == FRAMES_TO_SETTLE;
        const bool isElsewhere = now != pSide->put && isSettled;
        Place size = pSide->putSize;
        check(SDL_GetWindowSize(pSide->pWindow, &size.x, &size.y));
        if (hasMainMoved || isElsewhere)
        {
            pViewport->PlatformRequestMove = true;
            pSide->put = now;
        }
        if (size != pSide->putSize && isSettled) // Such as when Windows snaps it to a side of the screen
        {
            pViewport->PlatformRequestResize = true;
            pSide->putSize = size;
        }
        if (SDL_GetBooleanProperty(properties, IS_CLOSING, false))
        {
            pViewport->PlatformRequestClose = true;
            check(SDL_ClearProperty(properties, IS_CLOSING));
        }
        CORE_ASSERT(properties != 0);
        CORE_ASSERT(pSide->framesSincePut > 0);
    }

    void GuiWindows::State::draw(ImGuiViewport* pViewport)
    {
        SideWindow* pSide = findSide(pViewport);
        const bool isMinimized = (pViewport->Flags & ImGuiViewportFlags_IsMinimized) != 0;
        if (pSide == nullptr || !pSide->canShow || isMinimized || pViewport->DrawData == nullptr)
        {
            return;
        }
        const Place size = toPixels(pViewport->Size, scale);
        if (size.x <= 0 || size.y <= 0 || !pSide->target.open(size.x, size.y, 1.0f, 1.0f, 1, graphics::Colors::PLAIN))
        {
            return;
        }
        CORE_ASSERT(pViewport->PlatformWindowCreated);
        CORE_ASSERT(pSide->pWindow != nullptr);
        pSide->size = size;
        BeginTextureMode(pSide->target.getTarget());
        ClearBackground(BLACK);
        ImGui_ImplRaylib_RenderDrawData(pViewport->DrawData);
        EndTextureMode();
        pSide->isDrawn = true;
    }

    void GuiWindows::State::setCallbacks(ImGuiPlatformIO& platform)
    {
        platform.Platform_CreateWindow = [](ImGuiViewport* pViewport) { get().open(pViewport); };
        platform.Platform_DestroyWindow = [](ImGuiViewport* pViewport) { get().close(pViewport); };
        platform.Platform_SetWindowPos = [](ImGuiViewport* pViewport, ImVec2 corner) { get().place(pViewport, corner); };
        platform.Platform_SetWindowSize = [](ImGuiViewport* pViewport, ImVec2 size) { get().resize(pViewport, size); };
        platform.Platform_ShowWindow = [](ImGuiViewport* pViewport)
        {
            const bool takesFocus = (pViewport->Flags & ImGuiViewportFlags_NoFocusOnAppearing) == 0;
            check(SDL_SetHint(SDL_HINT_WINDOW_ACTIVATE_WHEN_SHOWN, takesFocus ? "1" : "0"));
            check(SDL_ShowWindow(findSystems(pViewport)));
        };
        platform.Platform_GetWindowPos = [](ImGuiViewport* pViewport)
        {
            const State& state = get();
            const Place at = findPlace(findSystems(pViewport));
            return toUnits({ at.x - state.main.x, at.y - state.main.y }, state.scale);
        };
        platform.Platform_GetWindowSize = [](ImGuiViewport* pViewport)
        {
            Place size;
            check(SDL_GetWindowSize(findSystems(pViewport), &size.x, &size.y));
            return toUnits(size, get().scale);
        };
        platform.Platform_GetWindowFramebufferScale = [](ImGuiViewport*) { return ImGui::GetIO().DisplayFramebufferScale; };
        platform.Platform_SetWindowFocus = [](ImGuiViewport* pViewport) { check(SDL_RaiseWindow(findSystems(pViewport))); };
        platform.Platform_GetWindowFocus = [](ImGuiViewport* pViewport) { return (SDL_GetWindowFlags(findSystems(pViewport)) & SDL_WINDOW_INPUT_FOCUS) != 0; };
        platform.Platform_GetWindowMinimized = [](ImGuiViewport* pViewport) { return (SDL_GetWindowFlags(findSystems(pViewport)) & SDL_WINDOW_MINIMIZED) != 0; };
        platform.Platform_SetWindowTitle = [](ImGuiViewport* pViewport, const char* pTitle) { check(SDL_SetWindowTitle(findSystems(pViewport), pTitle)); };
        platform.Platform_SetWindowAlpha = [](ImGuiViewport* pViewport, float alpha) { check(SDL_SetWindowOpacity(findSystems(pViewport), alpha)); };
        CORE_ASSERT(platform.Platform_CreateWindow != nullptr);
        CORE_ASSERT(platform.Platform_GetWindowPos != nullptr);
    }

    GuiWindows::GuiWindows() = default;

    GuiWindows::~GuiWindows()
    {
        CORE_ASSERT(mpState == nullptr);
    }

    void GuiWindows::start()
    {
        CORE_ASSERT(mpState == nullptr);
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
        const char* pSystem = SDL_GetCurrentVideoDriver();
        const bool canPlace = pSystem != nullptr && std::find(SYSTEMS.begin(), SYSTEMS.end(), pSystem) != SYSTEMS.end();
        if (!canPlace || !graphics::canOpenWindows())
        {
            TraceLog(LOG_INFO, "GUI: windows can't be dragged out of this one here");
            return;
        }
        mpState = std::make_unique<State>();
        mpState->isOn = true;
        ImGuiIO& io = ImGui::GetIO();
        io.BackendPlatformUserData = mpState.get();
        io.BackendFlags |= ImGuiBackendFlags_PlatformHasViewports | ImGuiBackendFlags_RendererHasViewports;
        io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
        State::setCallbacks(ImGui::GetPlatformIO());
        check(SDL_SetHint(SDL_HINT_MOUSE_FOCUS_CLICKTHROUGH, "1")); // Or the first click on another of them would be lost
    }

    void GuiWindows::stop()
    {
        if (mpState == nullptr)
        {
            return;
        }
        ImGui::DestroyPlatformWindows();
        CORE_ASSERT(mpState->sides.empty());
        ImGuiIO& io = ImGui::GetIO();
        io.ConfigFlags &= ~ImGuiConfigFlags_ViewportsEnable;
        io.BackendPlatformUserData = nullptr;
        mpState.reset();
        CORE_ASSERT(mpState == nullptr);
    }

    void GuiWindows::beginFrame(float scale)
    {
        if (mpState == nullptr)
        {
            return;
        }
        State& state = *mpState;
        ImGuiIO& io = ImGui::GetIO();
        io.ConfigFlags = state.isOn ? io.ConfigFlags | ImGuiConfigFlags_ViewportsEnable : io.ConfigFlags & ~ImGuiConfigFlags_ViewportsEnable;
        const Place main = findPlace(GetMainSdlWindow());
        const bool isMinimized = IsWindowMinimized(); // When its place is far from any screen
        const bool hasMoved = !isMinimized && main != state.main;
        CORE_ASSERT(scale > 0.0f);
        state.scale = scale;
        state.main = isMinimized ? state.main : main;
        readMonitors(state.main, scale);
        for (ImGuiViewport* pViewport : ImGui::GetPlatformIO().Viewports)
        {
            state.noteChanges(pViewport, hasMoved);
        }
        CORE_ASSERT(state.sides.empty() || io.BackendPlatformUserData == mpState.get());
    }

    void GuiWindows::draw()
    {
        if (mpState == nullptr)
        {
            return;
        }
        CORE_ASSERT(IsWindowReady());
        ImGui::UpdatePlatformWindows();
        CORE_ASSERT(ImGui::GetPlatformIO().Viewports.Size > 0);
        for (ImGuiViewport* pViewport : ImGui::GetPlatformIO().Viewports)
        {
            mpState->draw(pViewport);
        }
    }

    void GuiWindows::show()
    {
        if (mpState == nullptr)
        {
            return;
        }
        for (const std::unique_ptr<SideWindow>& pSide : mpState->sides)
        {
            if (pSide->isDrawn)
            {
                CORE_ASSERT(pSide->canShow);
                CORE_ASSERT(pSide->pWindow != nullptr);
                graphics::showInWindow(pSide->pWindow, pSide->target.getTarget().id);
                pSide->isDrawn = false;
            }
        }
        graphics::finishWindows();
    }

    Image GuiWindows::read(unsigned int id) const
    {
        const ImGuiViewport* pViewport = mpState != nullptr ? ImGui::FindViewportByID(id) : nullptr;
        const SideWindow* pSide = pViewport != nullptr ? findSide(pViewport) : nullptr;
        if (pSide == nullptr || pSide->size.x <= 0)
        {
            return Image();
        }
        CORE_ASSERT(pSide->size.y > 0);
        CORE_ASSERT(pSide->canShow);
        return readPicture(pSide->target.finish(), true);
    }
}
