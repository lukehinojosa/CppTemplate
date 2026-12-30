#include "engine/HostWindow.h"

#include <algorithm>

#include <imgui.h>
#include <imgui_impl_raylib.h>
#include <raylib.h>
#include <rlImGui.h>

#include <core/Assert.h>
#include <core/Threads.h>

#include "GuiWindows.h"
#include "LiveReload.h"
#include "Platform.h"
#include "ToolLook.h"
#include "WindowStandIn.h"
#include "engine/CrashReports.h"
#include "engine/Graphics.h"
#include "engine/Touch.h"

namespace engine
{
    namespace
    {
        constexpr int OWN_GUI = 1; // Games have the first; see rlImGuiUseGui()
        Image readScreen()
        {
            const ::Image screen = LoadImageFromScreen();
            CORE_ASSERT(IsImageValid(screen));
            CORE_ASSERT(screen.format == PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
            Image image(screen.width, screen.height, BLACK);
            const Color* pPixels = (const Color*)screen.data;
            std::copy_n(pPixels, image.getPixels().size(), image.getPixels().begin());
            UnloadImage(screen);
            return image;
        }

        constexpr double HIDDEN_SECONDS = 1.0 / 60.0; // Between frames while it's minimized
    }

    HostWindow::HostWindow() : mpWindows(std::make_unique<GuiWindows>())
    {
    }

    HostWindow::~HostWindow()
    {
        CORE_ASSERT(!mIsOpen);
    }

    bool HostWindow::open(const Settings& settings)
    {
        if (!CORE_ASSERT(!IsWindowReady()) || !CORE_ASSERT(settings.width > 0 && settings.height > 0))
        {
            return false;
        }
        core::becomeMainThread();
        platform::enterGameFolder();
        startCrashReports({ settings.title, settings.version });
        SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT | FLAG_WINDOW_ALWAYS_RUN);
        listenForTouch();
        platform::prepareWindow();
        graphics::setVideoWanted(settings.makesVideo);
        InitWindow(settings.width, settings.height, settings.title.c_str());
        if (!IsWindowReady())
        {
            return false;
        }
        platform::finishWindow();
        SetExitKey(KEY_NULL);
        if (settings.isMaximized)
        {
            MaximizeWindow();
            PollInputEvents(); // So the first frame already has the new size
        }
        rlImGuiUseGui(OWN_GUI);
        rlImGuiSetup(true);
        ImGuiIO& io = ImGui::GetIO();
        io.IniFilename = nullptr; // Whoever opened it keeps its layouts
        io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
        styleTools();
        mpWindows->start();
        mIsOpen = true;
        mIsWaiting = true;
        live::start(); // So that saved files show without a game running too
        live::keepGoing(true);
        return true;
    }

    void HostWindow::close()
    {
        if (!mIsOpen)
        {
            return;
        }
        CORE_ASSERT(IsWindowReady());
        live::keepGoing(false);
        live::stop();
        rlImGuiUseGui(OWN_GUI);
        mpWindows->stop();
        rlImGuiShutdown();
        rlImGuiUseGui(0);
        if (IsAudioDeviceReady()) // Left open by the games
        {
            CloseAudioDevice();
        }
        CloseWindow();
        mIsOpen = false;
        CORE_ASSERT(!IsWindowReady());
    }

    void HostWindow::setTitle(const std::string& title)
    {
        CORE_ASSERT(mIsOpen);
        CORE_ASSERT(!title.empty());
        SetWindowTitle(title.c_str());
    }

    bool HostWindow::isClosing() const
    {
        return WindowShouldClose();
    }

    void HostWindow::stayOpen()
    {
        CORE_ASSERT(mIsOpen);
        KeepWindowOpen();
        CORE_ASSERT(!isClosing());
    }

    std::vector<std::string> HostWindow::takeDropped()
    {
        std::vector<std::string> paths;
        if (!mIsOpen || !IsFileDropped())
        {
            return paths;
        }
        const FilePathList files = LoadDroppedFiles();
        for (unsigned int i = 0; i < files.count; i++)
        {
            CORE_ASSERT(files.paths[i] != nullptr);
            paths.emplace_back(files.paths[i]);
        }
        UnloadDroppedFiles(files);
        CORE_ASSERT(!IsFileDropped());
        return paths;
    }

    void HostWindow::chooseFiles(const std::string& label, const std::string& endings)
    {
        if (mIsOpen)
        {
            CORE_ASSERT(core::isMainThread());
            platform::askForFiles(label, endings);
        }
    }

    std::vector<std::string> HostWindow::takeChosen()
    {
        return mIsOpen ? platform::takeChosenFiles() : std::vector<std::string>();
    }

    bool HostWindow::openOutside(const std::string& path)
    {
        CORE_ASSERT(!path.empty());
        return platform::openOutside(path);
    }

    void HostWindow::holdMouse(bool isHeld)
    {
        if (!mIsOpen || isHeld == mIsMouseHeld)
        {
            return;
        }
        CORE_ASSERT(IsWindowReady());
        platform::holdMouse(isHeld);
        mIsMouseHeld = isHeld;
        mHeldMovement = {};
        platform::readHeldMouse(); // What came before doesn't count
    }

    void HostWindow::setWaiting(bool isWaiting)
    {
        if (!mIsOpen || isWaiting == mIsWaiting)
        {
            return;
        }
        CORE_ASSERT(IsWindowReady());
        isWaiting ? SetWindowState(FLAG_VSYNC_HINT) : ClearWindowState(FLAG_VSYNC_HINT);
        mIsWaiting = isWaiting;
        CORE_ASSERT(IsWindowState(FLAG_VSYNC_HINT) == isWaiting);
    }

    void HostWindow::beginFrame()
    {
        if (!CORE_ASSERT(mIsOpen))
        {
            return;
        }
        mHeldMovement = mIsMouseHeld ? platform::readHeldMouse() : Vector2{};
        mScale = std::clamp(GetWindowScaleDPI().x, 1.0f, 4.0f);
        BeginDrawing();
        ClearBackground(BLACK);
        rlImGuiSetScale(mScale);
        mpWindows->beginFrame(mScale);
        rlImGuiBegin();
        live::update();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    int HostWindow::countReloads() const
    {
        CORE_ASSERT(!mIsOpen || IsWindowReady());
        return live::countReloads();
    }

    Vector2 HostWindow::getCorner() const
    {
        CORE_ASSERT(mScale > 0.0f);
        const Vector2 corner = mIsOpen ? GetWindowPosition() : Vector2{};
        return { std::round(corner.x / mScale), std::round(corner.y / mScale) };
    }

    Image HostWindow::readWindow(unsigned int viewport) const
    {
        CORE_ASSERT(mIsOpen);
        CORE_ASSERT(viewport != 0);
        return mpWindows->read(viewport);
    }

    void HostWindow::endFrame(Image* pPicture)
    {
        if (!CORE_ASSERT(mIsOpen))
        {
            return;
        }
        ImGui::Render();
        mpWindows->draw();
        ImGui_ImplRaylib_RenderDrawData(ImGui::GetDrawData());
        if (pPicture != nullptr)
        {
            *pPicture = readScreen();
        }
        EndDrawing();
        mpWindows->show();
        if (mIsWaiting && IsWindowMinimized()) // There's no screen to wait for then
        {
            WaitTime(HIDDEN_SECONDS);
        }
    }
}
