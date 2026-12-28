#include "editor/ProjectSettings.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <utility>

#include <core/Assert.h>
#include <engine/StartSettings.h>
#include <engine/Storage.h>
#include <engine/Tools.h>

#include "Files.h"

namespace editor
{
    namespace
    {
        using objects::Property;

        constexpr const char* CONFIG = "config/";
        constexpr float SECONDS_BETWEEN = 1.0f;
        constexpr std::string_view KEYBOARD = "controls.keyboard.";
        constexpr std::string_view GAMEPAD = "controls.gamepad.";

        Property::Kind findKind(const engine::StartSetting& setting)
        {
            using Kind = engine::StartSetting::Kind;
            CORE_ASSERT(!setting.key.empty());
            switch (setting.kind)
            {
                case Kind::FLAG: return Property::Kind::FLAG;
                case Kind::WHOLE: return Property::Kind::WHOLE;
                case Kind::NUMBER: return Property::Kind::NUMBER;
                case Kind::CHOICE: return Property::Kind::CHOICE;
                case Kind::TEXT: break;
            }
            return Property::Kind::TEXT;
        }

        [[nodiscard]] bool isColor(const std::string& text)
        {
            const bool isLong = text.size() == 7 || text.size() == 9;
            return isLong && text.front() == '#' && std::all_of(text.begin() + 1, text.end(), [](char letter) { return std::isxdigit((unsigned char)letter) != 0; });
        }

        // A setting of the game's own is whatever its value looks like
        Property::Kind guessKind(const core::Data& value)
        {
            CORE_ASSERT(!value.isGroup());
            return value.getKind() == core::Data::Kind::FLAG ? Property::Kind::FLAG : value.getKind() != core::Data::Kind::TEXT ? Property::Kind::NUMBER : isColor(value.getText()) ? Property::Kind::COLOR : Property::Kind::TEXT;
        }

        [[nodiscard]] bool isControl(std::string_view key)
        {
            CORE_ASSERT(!key.empty());
            return key.starts_with(KEYBOARD) || key.starts_with(GAMEPAD);
        }

        void describeControl(ProjectSettings::Value& value)
        {
            CORE_ASSERT(isControl(value.key));
            value.isControl = true;
            value.kind = Property::Kind::TEXT;
            if (value.help.empty())
            {
                value.help = value.key.starts_with(KEYBOARD) ? "Keys, or LeftMouse, RightMouse and MiddleMouse, with commas between them, such as Space, W" : "Controller buttons, by the names Xbox or PlayStation has for them, with commas between, such as A, RB";
            }
        }

        // What's wrong with the keys or buttons a control is on, or nothing
        std::string findControlProblem(const std::string& key, const std::string& text)
        {
            const bool isKeyboard = key.starts_with(KEYBOARD);
            CORE_ASSERT(isControl(key));
            for (std::size_t start = 0; start < text.size();)
            {
                const std::size_t end = std::min(text.find(',', start), text.size());
                const std::string name = text.substr(start, end - start);
                const bool isKnown = isKeyboard ? engine::keyFromName(name) != engine::Key::NONE : engine::padButtonFromName(name) != engine::PadButton::NONE;
                if (!isKnown)
                {
                    return std::string("there's no ") + (isKeyboard ? "key" : "controller button") + " called \"" + name + "\"";
                }
                start = end + 1;
            }
            return {};
        }

        void describe(ProjectSettings::Value& value, const engine::StartSetting& setting)
        {
            CORE_ASSERT(value.key == setting.key);
            value.kind = findKind(setting);
            value.hints.choices = setting.choices;
            value.hints.least = setting.least;
            value.hints.most = setting.most;
            value.help = value.help.empty() ? std::string(setting.help) : value.help;
            value.isKnown = true;
        }
    }

    void ProjectSettings::setProject(const std::string& folder, const std::string& target)
    {
        CORE_ASSERT(!folder.empty());
        CORE_ASSERT(!target.empty());
        mFolder = folder + "/" + CONFIG;
        mTarget = target;
        mFiles.clear();
        lookAgain();
    }

    void ProjectSettings::update(float seconds)
    {
        mSinceLooked += seconds;
        if (mSinceLooked > SECONDS_BETWEEN && !mFolder.empty())
        {
            lookAgain();
        }
        CORE_ASSERT(mSinceLooked <= SECONDS_BETWEEN || mFolder.empty());
    }

    void ProjectSettings::lookAgain()
    {
        mSinceLooked = 0.0f;
        std::vector<std::string> names = findFiles(mFolder, ".yaml .yml");
        const auto rank = [this](const std::string& name) { return name == mTarget + ".yaml" ? 0 : name == "game.yaml" ? 1 : 2; };
        std::stable_sort(names.begin(), names.end(), [&rank](const std::string& one, const std::string& other) { return rank(one) < rank(other); });
        std::vector<File> files;
        for (const std::string& name : names)
        {
            const std::int64_t time = getFileTime(mFolder + name);
            const File* pBefore = find(name);
            files.push_back(pBefore != nullptr && pBefore->time == time ? *pBefore : File{ name, time, {} });
            if (pBefore == nullptr || pBefore->time != time)
            {
                files.back().content.read(readWhole(mFolder + name));
            }
        }
        const std::int64_t before = !mFiles.empty() ? mFiles.front().time : 0;
        const bool isNew = files.empty() || mFiles.empty() || files.front().name != mFiles.front().name || files.front().time != before;
        mFiles = std::move(files);
        mNames = std::move(names);
        if (isNew)
        {
            readGame();
        }
        CORE_ASSERT(mFiles.size() == mNames.size());
        CORE_ASSERT(!mTarget.empty());
    }

    void ProjectSettings::readGame()
    {
        core::Config config;
        const bool isRead = !mFiles.empty() && config.load(mFolder + mFiles.front().name);
        mControls = {};
        if (isRead)
        {
            mControls.load(config);
        }
        engine::GameConfig game;
        engine::readStartSettings(config, game);
        mBounces = game.quality.getRays().bounces;
        CORE_ASSERT(isRead || mControls.getActions().empty());
    }

    const ProjectSettings::File* ProjectSettings::find(const std::string& name) const
    {
        const auto it = std::find_if(mFiles.begin(), mFiles.end(), [&name](const File& file) { return file.name == name; });
        return it != mFiles.end() ? &*it : nullptr;
    }

    ProjectSettings::File* ProjectSettings::find(const std::string& name)
    {
        const auto it = std::find_if(mFiles.begin(), mFiles.end(), [&name](const File& file) { return file.name == name; });
        return it != mFiles.end() ? &*it : nullptr;
    }

    std::vector<ProjectSettings::Value> ProjectSettings::getValues(const std::string& file) const
    {
        std::vector<Value> values;
        const File* pFile = find(file);
        if (pFile == nullptr)
        {
            return values;
        }
        for (const SettingsFile::Entry& entry : pFile->content.getAll())
        {
            Value value;
            value.key = entry.key;
            value.value = SettingsFile::readValue(entry);
            value.help = entry.help;
            value.kind = guessKind(value.value);
            const engine::StartSetting* pSetting = isMain(file) ? engine::findStartSetting(entry.key) : nullptr;
            if (pSetting != nullptr)
            {
                describe(value, *pSetting);
                value.value = value.kind == Property::Kind::TEXT ? core::Data(entry.text) : value.value;
                value.canGo = !entry.isInline;
            }
            else if (isMain(file) && isControl(entry.key))
            {
                describeControl(value);
                value.value = core::Data(entry.text);
                value.canGo = !entry.isInline;
            }
            values.push_back(std::move(value));
        }
        CORE_ASSERT(values.size() == pFile->content.getAll().size());
        return values;
    }

    std::vector<ProjectSettings::Value> ProjectSettings::getMissing(const std::string& file) const
    {
        std::vector<Value> values;
        const File* pFile = find(file);
        if (pFile == nullptr || !isMain(file))
        {
            return values;
        }
        const engine::GameConfig usual;
        for (const engine::StartSetting& setting : engine::getStartSettings())
        {
            if (pFile->content.find(setting.key) == nullptr)
            {
                const core::Data now = setting.read(usual);
                Value value;
                value.key = setting.key;
                value.value = now.getKind() == core::Data::Kind::NUMBER ? objects::writeValue(now.getNumber()) : now;
                describe(value, setting);
                values.push_back(std::move(value));
            }
        }
        CORE_ASSERT(values.size() <= engine::getStartSettings().size());
        return values;
    }

    ProjectSettings::Outcome ProjectSettings::set(const std::string& file, const std::string& key, const core::Data& value)
    {
        File* pFile = find(file);
        if (pFile == nullptr || key.empty())
        {
            return Outcome::failure(key.empty() ? "it needs the name of a setting" : "there's no settings file called " + file);
        }
        const std::vector<Value> values = getValues(file);
        const std::vector<Value> missing = getMissing(file);
        const auto isIt = [&key](const Value& each) { return each.key == key; };
        const auto it = std::find_if(values.begin(), values.end(), isIt);
        const auto other = std::find_if(missing.begin(), missing.end(), isIt);
        if (it == values.end() && other == missing.end())
        {
            return Outcome::failure("there's no setting called " + key + " in " + file);
        }
        const Value& known = it != values.end() ? *it : *other;
        const Property property = { .name = known.key, .kind = known.kind, .hints = known.hints };
        const std::string problem = property.findProblem(value);
        const std::string unknown = known.isControl && problem.empty() ? findControlProblem(key, value.getText()) : std::string();
        if (!problem.empty() || !unknown.empty())
        {
            return Outcome::failure(!problem.empty() ? key + " " + problem : unknown);
        }
        const SettingsFile::Outcome changed = pFile->content.set(key, value, known.help);
        CORE_ASSERT(changed.isOk() || !changed.getError().empty());
        return changed.isOk() ? save(*pFile) : changed;
    }

    ProjectSettings::Outcome ProjectSettings::addControl(const std::string& name)
    {
        const bool isName = !name.empty() && std::all_of(name.begin(), name.end(), [](char letter) { return letter == '_' || std::isalnum((unsigned char)letter) != 0; });
        const std::vector<std::string> known = mControls.getActions();
        if (mFiles.empty() || !isName || std::find(known.begin(), known.end(), name) != known.end())
        {
            return Outcome::failure(mFiles.empty() ? "there's no settings file to add it to" : !isName ? "its name has to be letters, digits and _, such as open_door" : "there's already a control called " + name);
        }
        for (const std::string_view section : { KEYBOARD, GAMEPAD })
        {
            const SettingsFile::Outcome added = mFiles.front().content.set(std::string(section) + name, core::Data(std::string()), {});
            if (!added.isOk())
            {
                return added;
            }
        }
        CORE_ASSERT(mFiles.front().content.find(std::string(KEYBOARD) + name) != nullptr);
        return save(mFiles.front());
    }

    ProjectSettings::Outcome ProjectSettings::remove(const std::string& file, const std::string& key)
    {
        File* pFile = find(file);
        if (pFile == nullptr || !isMain(file) || key.empty() || (engine::findStartSetting(key) == nullptr && !isControl(key)))
        {
            return Outcome::failure("only controls, and settings that every game has, can be taken out");
        }
        const SettingsFile::Outcome removed = pFile->content.remove(key);
        CORE_ASSERT(removed.isOk() || !removed.getError().empty());
        return removed.isOk() ? save(*pFile) : removed;
    }

    ProjectSettings::Outcome ProjectSettings::save(File& file)
    {
        CORE_ASSERT(!file.name.empty());
        const std::string path = mFolder + file.name;
        if (!engine::writeText(path, file.content.getText()))
        {
            return Outcome::failure("couldn't write " + path);
        }
        file.time = getFileTime(path);
        if (isMain(file.name))
        {
            readGame();
        }
        const std::string copy = CONFIG + file.name; // Of the built games, whose folder the editor runs in
        std::error_code error;
        if (!std::filesystem::equivalent(path, copy, error))
        {
            std::filesystem::create_directories(std::filesystem::path(copy).parent_path(), error);
            std::filesystem::copy_file(path, copy, std::filesystem::copy_options::overwrite_existing, error);
        }
        if (error)
        {
            engine::logWarning("EDITOR: couldn't copy %s to the built games, so they'll have it after the next build", file.name.c_str());
        }
        CORE_ASSERT(file.time != 0);
        return true;
    }

    std::string ProjectSettings::getText(const std::string& key) const
    {
        const SettingsFile::Entry* pEntry = !mFiles.empty() ? mFiles.front().content.find(key) : nullptr;
        CORE_ASSERT(!key.empty());
        return pEntry != nullptr ? pEntry->text : std::string();
    }

    std::string ProjectSettings::findFileWith(const std::string& key) const
    {
        CORE_ASSERT(mFiles.size() == mNames.size());
        const auto it = std::find_if(mFiles.begin(), mFiles.end(), [&key](const File& file) { return !key.empty() && file.content.find(key) != nullptr; });
        return it != mFiles.end() ? it->name : !mNames.empty() ? mNames.front() : std::string();
    }

    std::string ProjectSettings::findProblem(std::string_view what, const std::string& text)
    {
        constexpr std::string_view TROUBLE = "\"\\/<>|?*;$@%#`"; // To files, compilers and CMake
        CORE_ASSERT(!what.empty());
        const bool hasTrouble = std::any_of(text.begin(), text.end(), [TROUBLE](char letter) { return (letter >= 0 && letter < ' ') || TROUBLE.find(letter) != std::string_view::npos; });
        if (hasTrouble)
        {
            return "can't have any of " + std::string(TROUBLE);
        }
        if (what == "version")
        {
            const bool isFine = !text.empty() && std::isdigit((unsigned char)text.front()) != 0 && std::isdigit((unsigned char)text.back()) != 0 && text.find("..") == std::string::npos
                && std::all_of(text.begin(), text.end(), [](char letter) { return letter == '.' || std::isdigit((unsigned char)letter) != 0; });
            return isFine ? "" : "has to be numbers with dots between, such as 1.2";
        }
        return text.empty() && what == "name" ? "can't be empty" : "";
    }
}
