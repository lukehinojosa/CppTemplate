#include <algorithm>
#include <utility>

#include <imgui.h>

#include <core/Assert.h>

#include "LibraryWindow.h"
#include "StartWindow.h"
#include "Text.h"
#include "editor/Editor.h"
#include "editor/ReadyMades.h"
#include "editor/Tasks.h"

// The windows as they're set out for each role, and what whoever has it can do there
namespace editor
{
    using Outcome = core::Result<core::Data>;

    namespace
    {
        std::vector<std::string> listRoleNames()
        {
            std::vector<std::string> names;
            std::for_each(getRoles().begin(), getRoles().end(), [&names](const RoleLabel& role) { names.emplace_back(role.name); });
            CORE_ASSERT(!names.empty());
            return names;
        }

        // The button of one, as it would be typed
        std::string writeCommand(const Task::Button& button)
        {
            CORE_ASSERT(button.pCommand != nullptr);
            const std::string value = button.pValue != nullptr ? std::string(" --") + button.pValue + " " + quote(button.pTo) : std::string();
            return std::string(button.pCommand) + (button.isNamed ? " NAME" : value);
        }

        core::Data describeTask(const Task& task)
        {
            core::Data data = core::Data::makeGroup();
            core::Data steps = core::Data::makeList();
            for (const char* pStep : task.steps)
            {
                if (pStep != nullptr)
                {
                    steps.add(pStep);
                }
            }
            data.set("name", std::string(task.name));
            data.set("title", task.pTitle);
            data.set("for", task.role.has_value() ? std::string(getLabel(*task.role).name) : std::string("anyone"));
            data.set("steps", std::move(steps));
            data.set("command", writeCommand(task.button));
            CORE_ASSERT(data.get("steps").getCount() > 0);
            return data;
        }
    }

    void Editor::openWorkspace(Role role)
    {
        if (mWorkspace == role)
        {
            return;
        }
        const bool isSetOut = !mWorkspace.has_value() && role == Role::CODE; // As it's what there is until someone says
        if (mWorkspace.has_value())
        {
            mWorkspaces.set(std::string(getLabel(*mWorkspace).name), mNextLayout.has_value() ? *mNextLayout : describeLayout());
        }
        mWorkspace = role;
        mAskedBy = role;
        if (!isSetOut)
        {
            mNextLayout = mWorkspaces.get(getLabel(role).name);
        }
        CORE_ASSERT(mWorkspace.has_value());
        CORE_ASSERT(mWorkspaces.getCount() <= getRoles().size());
    }

    void Editor::settleLayout()
    {
        if (mNextLayout.has_value())
        {
            useLayout(*std::exchange(mNextLayout, std::nullopt));
        }
        if (!mNextPlaces.empty())
        {
            ImGui::LoadIniSettingsFromMemory(mNextPlaces.c_str(), mNextPlaces.size());
            mNextPlaces.clear();
        }
        CORE_ASSERT(!mNextLayout.has_value());
        CORE_ASSERT(mNextPlaces.empty());
    }

    std::vector<Editor::Waiting> Editor::listWaiting(Role role) const
    {
        std::vector<Waiting> waiting;
        const std::vector<Request>& asked = mLibrary.getRequests().getAll();
        for (const Request& request : asked)
        {
            const bool isTheirs = request.part.has_value() ? getLabel(*request.part).role.value_or(Role::DESIGN) == role : request.by != role;
            const Thing* pThing = mLibrary.find(request.thing);
            if (isTheirs)
            {
                waiting.push_back({ .path = pThing != nullptr ? request.thing : std::string(), .name = pThing != nullptr ? pThing->name : "The game", .what = request.text.empty() ? request.describe() : request.text, .isAsked = true });
            }
        }
        for (const Thing& thing : mLibrary.getThings())
        {
            std::string parts;
            for (const Part part : thing.listNeeds())
            {
                const bool isAsked = std::any_of(asked.begin(), asked.end(), [&thing, part](const Request& request) { return request.isFor(thing.path, part); });
                parts += getLabel(part).role != role || isAsked ? std::string() : (parts.empty() ? "" : ", ") + std::string(getLabel(part).name);
            }
            if (!parts.empty())
            {
                waiting.push_back({ .path = thing.path, .name = thing.name, .what = "needs " + parts });
            }
        }
        CORE_ASSERT(waiting.size() <= asked.size() + mLibrary.getThings().size());
        return waiting;
    }

    void Editor::pointOut(const std::string& title, float seconds)
    {
        CORE_ASSERT(find(title) != nullptr);
        CORE_ASSERT(seconds >= 0.0f);
        mPointed = { title, seconds };
    }

    void Editor::drawPointed()
    {
        constexpr float WIDTH = 3.0f;
        constexpr float FADES = 0.4f; // In seconds, at the end
        const Window* pWindow = mPointed.title.empty() ? nullptr : find(mPointed.title);
        CORE_ASSERT(mPointed.title.empty() || pWindow != nullptr);
        const bool isAsking = ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel); // Which it would be drawn over
        if (pWindow != nullptr && pWindow->mIsSeen && !isAsking)
        {
            const std::array<float, 4>& place = pWindow->mWhole;
            const float strength = mPointed.seconds > 0.0f ? std::min(1.0f, mPointed.seconds / FADES) : 1.0f;
            ImGuiViewport* pViewport = pWindow->mViewport != 0 ? ImGui::FindViewportByID(pWindow->mViewport) : nullptr;
            ImDrawList& list = *ImGui::GetForegroundDrawList(pViewport != nullptr ? pViewport : ImGui::GetMainViewport());
            list.AddRect({ place[0] + 1.0f, place[1] + 1.0f }, { place[0] + place[2] - 1.0f, place[1] + place[3] - 1.0f }, ImGui::GetColorU32({ 0.35f, 0.62f, 1.0f, strength }), 4.0f, 0, WIDTH);
        }
        mPointed.seconds -= ImGui::GetIO().DeltaTime;
        if (mPointed.seconds <= 0.0f)
        {
            mPointed = {};
        }
    }

    std::string Editor::drawWorkspaces() const
    {
        const float gap = 4.0f;
        const ImVec2 padding = ImGui::GetStyle().FramePadding;
        float width = ImGui::GetStyle().WindowPadding.x;
        std::for_each(getRoles().begin(), getRoles().end(), [&width, padding, gap](const RoleLabel& role) { width += ImGui::CalcTextSize(role.pLabel).x + (padding.x + 6.0f) * 2.0f + gap; });
        const float start = ImGui::GetWindowWidth() - width;
        std::string chosen;
        CORE_ASSERT(width > 0.0f);
        start > ImGui::GetCursorPosX() ? ImGui::SetCursorPosX(start) : void();
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, { padding.x + 6.0f, padding.y });
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { gap, 0.0f });
        for (const RoleLabel& role : getRoles())
        {
            const bool isOn = mWorkspace == role.role;
            ImGui::PushStyleColor(ImGuiCol_Button, isOn ? ImVec4(0.20f, 0.42f, 0.74f, 1.0f) : ImVec4());
            ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(isOn ? ImGuiCol_Text : ImGuiCol_TextDisabled));
            if (ImGui::Button(role.pLabel))
            {
                chosen = std::string(role.name);
            }
            ImGui::PopStyleColor(2);
            ImGui::SetItemTooltip("%s", role.pHelp);
        }
        ImGui::PopStyleVar(2);
        CORE_ASSERT(chosen.empty() || findRole(chosen).has_value());
        return chosen;
    }

    void Editor::addWorkspaceCommands()
    {
        const auto open = [this](const core::Data& given) -> Outcome
        {
            openWorkspace(*findRole(given.get("name").getText()));
            return given.get("name");
        };
        const auto list = [this](const core::Data&) -> Outcome
        {
            core::Data all = core::Data::makeList();
            for (const RoleLabel& role : getRoles())
            {
                core::Data one = core::Data::makeGroup();
                one.set("name", std::string(role.name));
                one.set("help", role.pHelp);
                one.set("open", mWorkspace == role.role);
                all.add(std::move(one));
            }
            return all;
        };
        const auto waiting = [this](const core::Data& given) -> Outcome
        {
            core::Data all = core::Data::makeList();
            for (const Waiting& each : listWaiting(findRole(given.get("for").getText()).value_or(mWorkspace.value_or(Role::CODE))))
            {
                core::Data one = core::Data::makeGroup();
                one.set("name", each.name);
                one.set("what", each.what);
                one.set("path", each.path);
                all.add(std::move(one));
            }
            return all;
        };
        const auto hasProject = [this]() { return mpProject != nullptr; };
        const Argument whose = { .name = "for", .help = "whose, or those of the workspace that's open unless given", .isNeeded = false, .choices = listRoleNames() };
        mCommands.add({ .name = "workspace open", .help = "Sets the windows out for someone's work, as they were left the last time", .run = open, .arguments = { { .name = "name", .help = "whose", .choices = listRoleNames() } } });
        mCommands.add({ .name = "workspace list", .help = "Lists the workspaces, and says which is open", .run = list });
        mCommands.add({ .name = "workspace waiting", .help = "Lists what's asked of someone, and what still needs something that they make", .run = waiting, .arguments = { whose }, .canRun = hasProject });
        addTaskCommands();
        addAskingCommands();
        CORE_ASSERT(mCommands.find("workspace open") != nullptr);
    }

    void Editor::addTaskCommands()
    {
        const auto list = [this](const core::Data& given) -> Outcome
        {
            const std::optional<Role> asked = findRole(given.get("for").getText());
            const Role role = asked.value_or(mWorkspace.value_or(Role::CODE));
            core::Data all = core::Data::makeList();
            for (const Task& task : getTasks())
            {
                if (!task.role.has_value() || task.role == role)
                {
                    all.add(describeTask(task));
                }
            }
            return all;
        };
        const auto showTask = [this](const core::Data& given) -> Outcome
        {
            const std::string name = given.get("task").getText();
            Window* pStart = find("Start");
            if (findTask(name) == nullptr || !CORE_ASSERT(pStart != nullptr))
            {
                return Outcome::failure("there's no task called " + name + "; \"workspace tasks\" lists them");
            }
            if (!mWorkspace.has_value()) // It would still be asking whose it is
            {
                openWorkspace(findTask(name)->role.value_or(Role::CODE));
            }
            static_cast<StartWindow&>(*pStart).openTask(name);
            show(*pStart);
            return core::Data(name);
        };
        const Argument whose = { .name = "for", .help = "whose, or those of the workspace that's open unless given", .isNeeded = false, .choices = listRoleNames() };
        mCommands.add({ .name = "workspace tasks", .help = "Says what there is to do, how it's done, and with which command", .run = list, .arguments = { whose } });
        mCommands.add({ .name = "workspace show", .help = "Shows how something is done, in the Start window", .run = showTask, .arguments = { { "task", "such as bring-art; \"workspace tasks\" lists them" } } });
        CORE_ASSERT(mCommands.find("workspace tasks") != nullptr);
    }

    void Editor::addAskingCommands()
    {
        CORE_ASSERT(mCommands.find("library show") == nullptr);
        const auto showLibrary = [this](const core::Data& given) -> Outcome
        {
            static_cast<LibraryWindow&>(*find("Library")).showNeeds(findRole(given.get("needs").getText()));
            show(*find("Library"));
            return core::Data();
        };
        const auto make = [this](const core::Data& given) -> Outcome
        {
            const std::string from = given.get("from").getText();
            if (!from.empty() && findReadyMade(from) == nullptr)
            {
                return Outcome::failure("there's nothing called " + from + " to start from; \"library starts\" lists them");
            }
            static_cast<LibraryWindow&>(*find("Library")).startNew(from);
            show(*find("Library"));
            return core::Data();
        };
        const auto ask = [this](const core::Data&) -> Outcome
        {
            startAsking({}, std::nullopt);
            return core::Data();
        };
        const auto hasProject = [this]() { return mpProject != nullptr; };
        mCommands.add({ .name = "library show", .help = "Shows the Library, with everything or only what still needs something", .run = showLibrary, .arguments = { { .name = "needs", .help = "whom it waits for", .isNeeded = false, .choices = listRoleNames() } }, .canRun = hasProject });
        mCommands.add({ .name = "library new", .help = "Asks what to make, as New in the Library does", .run = make, .arguments = { { "from", "what to start from; \"library starts\" lists them", false } }, .canRun = hasProject });
        mCommands.add({ .name = "request write", .help = "Asks what's needed, as Ask in the Library does", .run = ask, .canRun = hasProject });
        CORE_ASSERT(mCommands.find("library show") != nullptr);
    }
}
