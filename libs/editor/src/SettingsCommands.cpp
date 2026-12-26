#include <algorithm>
#include <cstdint>
#include <string>
#include <utility>

#include <core/Assert.h>
#include <engine/StartSettings.h>

#include "Files.h"
#include "Text.h"
#include "editor/Editor.h"

// Commands for the settings of the project that's open
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;
        using Value = ProjectSettings::Value;

        constexpr std::string_view DETAILS = "project."; // What isn't from a settings file starts with this

        std::string write(const core::Data& value)
        {
            CORE_ASSERT(!value.isGroup());
            return value.getKind() == core::Data::Kind::TEXT ? value.getText() : value.write(false);
        }
    }

    void Editor::readDetails(float dt)
    {
        constexpr float SECONDS_BETWEEN = 1.0f;
        mSinceDetails += dt;
        const auto it = std::find_if(mProjects.begin(), mProjects.end(), [this](const Project& project) { return &project == mpProject; });
        if (it == mProjects.end() || it->file.empty() || mSinceDetails < SECONDS_BETWEEN)
        {
            return;
        }
        mSinceDetails = 0.0f;
        const std::int64_t time = getFileTime(it->file);
        if (time == mDetailsTime)
        {
            return;
        }
        mDetailsTime = time;
        const core::Result<Project> read = readProject(it->file);
        if (read.isOk())
        {
            it->name = read.getValue().name;
            it->version = read.getValue().version;
            it->maker = read.getValue().maker;
        }
        CORE_ASSERT(!it->name.empty());
        CORE_ASSERT(!it->target.empty());
    }

    Outcome Editor::changeDetail(const std::string& what, const std::string& text)
    {
        const std::string problem = ProjectSettings::findProblem(what, text);
        const auto it = std::find_if(mProjects.begin(), mProjects.end(), [this](const Project& project) { return &project == mpProject; });
        if (!problem.empty() || !CORE_ASSERT(it != mProjects.end()))
        {
            return Outcome::failure("the " + what + " " + problem);
        }
        std::string* pText = what == "name" ? &it->name : what == "version" ? &it->version : what == "maker" ? &it->maker : nullptr;
        if (pText == nullptr)
        {
            return Outcome::failure("a project has a name, a version and a maker");
        }
        const std::string before = std::exchange(*pText, text);
        const core::Result<bool> written = writeProject(*it);
        if (!written.isOk())
        {
            *pText = before;
            return Outcome::failure(written.getError());
        }
        CORE_ASSERT(!mpProject->name.empty());
        return core::Data(text);
    }

    Outcome Editor::changeSetting(const core::Data& given)
    {
        const std::string key = given.get("name").getText();
        const std::string text = given.get("value").getText();
        if (key.starts_with(DETAILS))
        {
            return changeDetail(key.substr(DETAILS.size()), text);
        }
        const std::string file = given.get("file").getText(mSettings.findFileWith(key));
        std::vector<Value> values = mSettings.getValues(file);
        const std::vector<Value> missing = mSettings.getMissing(file);
        values.insert(values.end(), missing.begin(), missing.end());
        const auto it = std::find_if(values.begin(), values.end(), [&key](const Value& value) { return value.key == key; });
        if (it == values.end())
        {
            return Outcome::failure("there's no setting called " + key + "; settings list says which there are");
        }
        const objects::Property property = { .name = it->key, .kind = it->kind, .hints = it->hints };
        core::Result<core::Data> read = objects::readTyped(property, text, mScene.getWorld());
        const ProjectSettings::Outcome changed = read.isOk() ? mSettings.set(file, key, read.getValue()) : ProjectSettings::Outcome::failure(key + " " + read.getError());
        if (!changed.isOk())
        {
            return Outcome::failure(changed.getError());
        }
        mPlayer.setPreview(nullptr); // As it's made with them
        mShownVersion = -1;
        CORE_ASSERT(!file.empty());
        return read;
    }

    Outcome Editor::listSettings(const std::string& search) const
    {
        core::Data all = core::Data::makeGroup();
        const auto add = [&all, &search](const std::string& key, const std::string& text)
        {
            if (hasText(key, search))
            {
                all.set(key, text);
            }
        };
        CORE_ASSERT(mpProject != nullptr);
        add("project.name", mpProject->name);
        add("project.version", mpProject->version);
        add("project.maker", mpProject->maker);
        for (const std::string& file : mSettings.getFiles())
        {
            for (const Value& value : mSettings.getValues(file))
            {
                add(value.key, write(value.value));
            }
            for (const Value& value : mSettings.getMissing(file))
            {
                add(value.key, write(value.value) + " (its default)");
            }
        }
        CORE_ASSERT(all.isGroup());
        return all;
    }

    void Editor::addSettingsCommands()
    {
        const auto isOpen = [this]() { return mpProject != nullptr; };
        const auto remove = [this](const core::Data& given) -> Outcome
        {
            const std::string key = given.get("name").getText();
            const ProjectSettings::Outcome removed = mSettings.remove(mSettings.findFileWith(key), key);
            mShownVersion = -1;
            return removed.isOk() ? Outcome(core::Data(key + (engine::findStartSetting(key) != nullptr ? " is at its default" : " is gone"))) : Outcome::failure(removed.getError());
        };
        const auto addControl = [this](const core::Data& given) -> Outcome
        {
            const std::string control = given.get("name").getText();
            const ProjectSettings::Outcome added = mSettings.addControl(control);
            mShownVersion = -1;
            return added.isOk() ? Outcome(core::Data(control)) : Outcome::failure(added.getError());
        };
        const Argument name = { "name", "with its section, such as window.width, or project.version" };
        const Argument file = { "file", "which one in the config folder, or the first that has it unless given", false };
        mCommands.add({ .name = "settings list",
                        .help = "What the project is called, and everything its game starts with",
                        .run = [this](const core::Data& given) { return listSettings(given.get("search").getText()); },
                        .arguments = { { "search", "only those with this in their name", false } },
                        .canRun = isOpen });
        mCommands.add({ .name = "settings set",
                        .help = "Changes one, for the next time the game starts",
                        .run = [this](const core::Data& given) { return changeSetting(given); },
                        .arguments = { name, { "value", "what to" }, file },
                        .canRun = isOpen });
        mCommands.add({ .name = "settings remove",
                        .help = "Takes one out of the file, so it goes back to its default",
                        .run = remove,
                        .arguments = { name },
                        .canRun = isOpen });
        mCommands.add({ .name = "settings addControl",
                        .help = "Adds something the player can do, such as open_door. Put it on keys and buttons with settings set controls.keyboard.open_door E and controls.gamepad.open_door X.",
                        .run = addControl,
                        .arguments = { { "name", "what links and the game's code call it" } },
                        .canRun = isOpen });
        CORE_ASSERT(mCommands.find("settings list") != nullptr);
        CORE_ASSERT(mCommands.find("settings set") != nullptr);
    }
}
