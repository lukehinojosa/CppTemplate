#include <algorithm>
#include <filesystem>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <imgui_internal.h>

#include <core/Assert.h>

#include "Icons.h"
#include "editor/Editor.h"
#include "editor/PlainText.h"
#include "editor/Tasks.h"

// One search for all that the editor can do and has open
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;
        using objects::GameObject;

        constexpr std::size_t MOST_USED = 12; // That it remembers
        constexpr int ONCE_USED = 60; // Counts for this much, so what's used often comes before what fits as well
        constexpr int NOT_NOW = 40; // Taken off a command that can't be used right now
        constexpr std::int64_t MOST_LISTED = 1000;
        constexpr const char* COMMAND_ICON = ICON_FA_BOLT;

        const char* getName(Found::Kind kind)
        {
            CORE_ASSERT((int)kind <= (int)Found::Kind::FILE);
            return kind == Found::Kind::COMMAND ? "command" : kind == Found::Kind::OBJECT ? "object" : "file";
        }

        // "Play/Step Back" is Step Back in Play
        void placeInMenu(Found& found, const std::string& menu)
        {
            const std::size_t last = menu.rfind('/');
            CORE_ASSERT(!menu.empty());
            found.name = last != std::string::npos ? menu.substr(last + 1) : menu;
            found.where = last != std::string::npos ? menu.substr(0, last) : std::string();
            CORE_ASSERT(!found.name.empty());
        }

        core::Data give(const std::string& name, const std::string& value)
        {
            core::Data given = core::Data::makeGroup();
            given.set(name, value);
            CORE_ASSERT(given.getCount() == 1);
            return given;
        }
    }

    std::vector<Found> Editor::search(const std::string& text, std::optional<Found::Kind> kind)
    {
        const std::vector<std::string> words = splitWords(text);
        std::vector<Found> found;
        if (kind.value_or(Found::Kind::COMMAND) == Found::Kind::COMMAND)
        {
            findCommands(words, found);
        }
        if (kind.value_or(Found::Kind::OBJECT) == Found::Kind::OBJECT)
        {
            findObjects(words, found);
        }
        if (kind.value_or(Found::Kind::FILE) == Found::Kind::FILE)
        {
            findFiles(words, found);
        }
        const bool isForUsed = words.empty() && !kind.has_value();
        for (Found& each : found)
        {
            const auto it = std::find(mUsed.begin(), mUsed.end(), each.getKey());
            const int place = (int)(it - mUsed.begin());
            each.score += it != mUsed.end() ? (words.empty() ? (int)MOST_USED - place + 1000 : ONCE_USED) : 0;
            each.score = isForUsed && it == mUsed.end() ? 0 : each.score;
        }
        sortFound(found);
        if (kind.value_or(Found::Kind::COMMAND) == Found::Kind::COMMAND)
        {
            readTyped(words, found);
        }
        CORE_ASSERT(mUsed.size() <= MOST_USED);
        return found;
    }

    void Editor::findCommands(const std::vector<std::string>& words, std::vector<Found>& found) const
    {
        for (const Command& command : mCommands.getAll())
        {
            Found each = { .target = command.name, .help = command.help, .pIcon = COMMAND_ICON };
            each.isTyped = command.menu.empty();
            if (command.menu.empty())
            {
                each.name = command.name;
                each.where = writeUse(command).substr(command.name.size() + (command.arguments.empty() ? 0 : 1));
            }
            else
            {
                placeInMenu(each, command.menu);
            }
            each.shortcut = command.shortcut != 0 ? ImGui::GetKeyChordName(command.shortcut) : "";
            const int score = rateMatch(each.name, each.where + " " + command.name, command.help, words);
            each.score = score > 0 && !Commands::canRun(command) ? std::max(1, score - NOT_NOW) : score;
            found.push_back(std::move(each));
        }
        for (const std::unique_ptr<Window>& pWindow : mWindows)
        {
            Found each = { .target = "window open", .given = give("title", pWindow->getTitle()), .help = pWindow->getHelp().empty() ? "Shows the window" : pWindow->getHelp(), .pIcon = ICON_FA_WINDOW_MAXIMIZE };
            placeInMenu(each, "Windows/" + pWindow->getPlace());
            each.score = rateMatch(each.name, each.where, pWindow->getHelp(), words);
            found.push_back(std::move(each));
        }
        for (const std::string& name : mLayouts.getNames())
        {
            Found each = { .name = name, .where = "Layout", .target = "layout load", .given = give("name", name), .help = "Puts the windows where they were when it was saved", .pIcon = ICON_FA_TABLE_COLUMNS };
            each.score = rateMatch(each.name, each.where, "", words);
            found.push_back(std::move(each));
        }
        findTasks(words, found);
        CORE_ASSERT(found.size() >= mCommands.getAll().size());
    }

    void Editor::findTasks(const std::vector<std::string>& words, std::vector<Found>& found)
    {
        for (const RoleLabel& role : getRoles())
        {
            Found each = { .name = role.pLabel, .where = "Workspace", .target = "workspace open", .given = give("name", std::string(role.name)), .help = role.pHelp, .pIcon = ICON_FA_TABLE_COLUMNS };
            each.score = rateMatch(each.name, each.where, each.help, words);
            found.push_back(std::move(each));
        }
        for (const Task& task : getTasks())
        {
            CORE_ASSERT(task.steps[0] != nullptr);
            Found each = { .name = task.pTitle, .where = std::string("How to") + (task.role.has_value() ? std::string(", ") + getLabel(*task.role).pLabel : ""), .target = "workspace show", .given = give("task", std::string(task.name)), .help = task.steps[0], .pIcon = ICON_FA_CIRCLE_QUESTION };
            each.score = rateMatch(each.name, each.where + " " + task.pWords, "", words);
            found.push_back(std::move(each));
        }
        CORE_ASSERT(!getTasks().empty());
    }

    void Editor::findObjects(const std::vector<std::string>& words, std::vector<Found>& found)
    {
        for (Edits* pEdits : listEdits())
        {
            CORE_ASSERT(pEdits->getWorld() != nullptr);
            const bool isGlobal = pEdits == findGlobalEdits();
            const std::string scene = isGlobal ? "Global" : mPlayer.isPlaying() ? mPlayer.getSceneName() : mScene.getName();
            for (const GameObject* pObject : pEdits->getWorld()->list())
            {
                if (pObject->getName().empty() || pEdits->isShownFile(*pObject))
                {
                    continue;
                }
                std::string types;
                for (const std::unique_ptr<objects::Component>& pComponent : pObject->getComponents())
                {
                    types += (types.empty() ? "" : ", ") + pComponent->getType();
                }
                const GameObject* pParent = pObject->getParent();
                Found each = { .kind = Found::Kind::OBJECT, .name = pObject->getName(), .target = "#" + objects::writeId(pObject->getId()), .help = types, .pIcon = getObjectIcon(*pObject) };
                each.where = scene + (pParent != nullptr ? "/" + pParent->getPath() : std::string());
                each.score = rateMatch(each.name, each.where + " " + types, "", words);
                found.push_back(std::move(each));
            }
        }
        CORE_ASSERT(mCommands.find("object select") != nullptr);
    }

    void Editor::findFiles(const std::vector<std::string>& words, std::vector<Found>& found) const
    {
        for (const ProjectFiles::Entry& entry : mFiles.getAll())
        {
            CORE_ASSERT(!entry.path.empty());
            const FileIcon icon = getFileIcon(entry.path, entry.isFolder);
            Found each = { .kind = Found::Kind::FILE, .name = std::filesystem::path(entry.path).filename().string(), .where = ProjectFiles::findFolder(entry.path), .target = entry.path, .pIcon = icon.pIcon, .color = icon.color };
            each.score = rateMatch(each.name, each.where, "", words);
            found.push_back(std::move(each));
        }
        CORE_ASSERT(mCommands.find("asset show") != nullptr);
    }

    void Editor::readTyped(const std::vector<std::string>& words, std::vector<Found>& found) const
    {
        std::string start;
        const Command* pCommand = nullptr;
        for (std::size_t i = 0; i + 1 < words.size() && pCommand == nullptr; i++) // Something has to come after its name
        {
            start += (i > 0 ? " " : "") + words[i];
            pCommand = mCommands.find(start);
        }
        if (pCommand == nullptr)
        {
            return;
        }
        const core::Result<Order> order = mCommands.read(words, mWorkplace.folder);
        const bool isRight = order.isOk() && order.getValue().help.empty();
        CORE_ASSERT(order.isOk() || !order.getError().empty());
        if (!isRight && !found.empty())
        {
            return;
        }
        Found typed = { .name = writeUse(*pCommand), .target = pCommand->name, .help = isRight ? pCommand->help : order.isOk() ? order.getValue().help : order.getError(), .pIcon = ICON_FA_TERMINAL, .score = 1, .isTyped = true };
        typed.given = isRight ? order.getValue().given : core::Data();
        found.insert(found.begin(), std::move(typed));
        CORE_ASSERT(!found.empty());
    }

    std::string Editor::describeSearched()
    {
        std::string text = std::to_string(mCommands.getAll().size()) + "|" + std::to_string(mFiles.getVersion()) + "|" + mFiles.getFolder() + "|" + getName(mPlayer.getState());
        for (const Edits* pEdits : listEdits())
        {
            CORE_ASSERT(pEdits->getWorld() != nullptr);
            text += "|" + std::to_string(pEdits->getWorld()->getVersion());
        }
        CORE_ASSERT(!text.empty());
        return text;
    }

    bool Editor::canUse(const Found& found) const
    {
        const Command* pCommand = found.kind == Found::Kind::COMMAND ? mCommands.find(found.target) : nullptr;
        CORE_ASSERT(!found.target.empty());
        CORE_ASSERT(found.kind != Found::Kind::FILE || !found.target.starts_with("#"));
        return found.kind != Found::Kind::COMMAND || (pCommand != nullptr && Commands::canRun(*pCommand));
    }

    core::Result<std::string> Editor::useFound(const Found& found, bool isOnlyShown)
    {
        using Answer = core::Result<std::string>;
        const std::string key = found.getKey();
        std::erase(mUsed, key);
        mUsed.insert(mUsed.begin(), key);
        mUsed.resize(std::min(mUsed.size(), MOST_USED));
        if (found.kind == Found::Kind::OBJECT)
        {
            const Outcome chosen = mCommands.run("object select", give("object", found.target));
            if (chosen.isOk() && !isOnlyShown)
            {
                use("view frame");
            }
            return chosen.isOk() ? Answer(std::string()) : Answer::failure(chosen.getError());
        }
        if (found.kind == Found::Kind::FILE)
        {
            isOnlyShown ? use("asset show", give("path", found.target)) : openFile(found.target);
            return std::string();
        }
        const Command* pCommand = mCommands.find(found.target);
        CORE_ASSERT(pCommand != nullptr);
        const core::Data given = found.given.isGroup() ? found.given : core::Data::makeGroup();
        if (pCommand == nullptr || !found.isTyped || pCommand->finish != nullptr || !findLosses(*pCommand, given).empty())
        {
            use(found.target, given);
            return std::string();
        }
        const Outcome told = mCommands.run(found.target, given);
        CORE_ASSERT(told.isOk() || !told.getError().empty());
        return told.isOk() ? Answer(writePlainly(told.getValue())) : Answer::failure(told.getError());
    }

    void Editor::openFile(const std::string& path)
    {
        const ProjectFiles::Entry* pEntry = mFiles.find(path);
        if (pEntry == nullptr || pEntry->isFolder)
        {
            use("asset show", give("path", path));
            return;
        }
        const bool isObjects = path.ends_with(".scene") || path.ends_with(OpenScene::PREFAB);
        CORE_ASSERT(!path.empty());
        CORE_ASSERT(mCommands.find("asset open") != nullptr);
        use(isObjects ? "scene open" : "asset open", give(isObjects ? "name" : "path", path)); // The first asks about changes that aren't saved
    }

    void Editor::addSearchCommands()
    {
        const auto open = [this](const core::Data& given) -> Outcome
        {
            mSearch.open(given.get("text").getText());
            return core::Data();
        };
        const auto list = [this](const core::Data& given) -> Outcome
        {
            const std::string named = given.get("kind").getText();
            const std::int64_t most = given.get("count").getWhole(20);
            if (most < 1 || most > MOST_LISTED)
            {
                return Outcome::failure("it can list from 1 to " + std::to_string(MOST_LISTED));
            }
            using Kind = Found::Kind;
            const std::optional<Kind> kind = named.empty() ? std::nullopt : std::optional<Kind>(named == "command" ? Kind::COMMAND : named == "object" ? Kind::OBJECT : Kind::FILE);
            core::Data all = core::Data::makeList();
            for (const Found& found : search(given.get("text").getText(), kind))
            {
                if ((std::int64_t)all.getCount() < most)
                {
                    core::Data one = core::Data::makeGroup();
                    one.set("kind", getName(found.kind));
                    one.set("name", found.name);
                    one.set("where", found.where);
                    one.set("use", found.getKey());
                    all.add(std::move(one));
                }
            }
            return all;
        };
        const auto hasNoQuestion = []() { return ImGui::GetTopMostPopupModal() == nullptr; }; // It would go away unanswered
        const Argument text = { "text", "words that have to be in its name, or in what else it's known by", false };
        Argument needed = text;
        needed.isNeeded = true;
        mCommands.add({ .name = "search open", .help = "Finds a command, an object or a file by typing some of its name", .run = open, .arguments = { text }, .menu = "Edit/Search...", .startsSection = true, .shortcut = ImGuiMod_Ctrl | ImGuiKey_K, .worksInGame = true, .canRun = hasNoQuestion, .worksWhileTyping = true });
        mCommands.add({ .name = "search find", .help = "Lists the commands, objects and files that fit some words, the best first", .run = list, .arguments = { needed, { "kind", "only those", false, Argument::Kind::TEXT, { "command", "object", "file" } }, { "count", "how many at most, 20 unless given", false, Argument::Kind::WHOLE } } });
        CORE_ASSERT(mCommands.find("search open") != nullptr);
        CORE_ASSERT(mCommands.find("search find") != nullptr);
    }
}
