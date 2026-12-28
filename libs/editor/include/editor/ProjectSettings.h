#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include <engine/Bindings.h>
#include <engine/Rays.h>
#include <objects/Property.h>

#include "Projects.h"
#include "SettingsFile.h"

namespace editor
{
    // What a project is called, and what its game starts with, from the settings files in its config folder. The first is
    // the one main() reads, called after the project's target or game.yaml, and what every game understands can be added to it.
    class ProjectSettings
    {
    public:
        struct Value
        {
            std::string key;
            core::Data value;
            objects::Property::Kind kind = objects::Property::Kind::TEXT;
            objects::Hints hints{}; // Its help is in help, as that can be from the file
            std::string help{};
            bool isKnown = false; // One of those every game understands
            bool canGo = false; // Back to its default, by taking it out of the file
            bool isControl = false; // Which keys or buttons one of the game's controls is on
        };
        using Outcome = core::Result<bool>;

        // What isn't there yet is made when it's first needed. The folder of the built games gets every change as well.
        void setProject(const std::string& folder, const std::string& target);
        // Reads what has changed outside the editor, now and then
        void update(float seconds);
        void lookAgain();

        // Counted from the config folder
        const std::vector<std::string>& getFiles() const { return mNames; }
        std::vector<Value> getValues(const std::string& file) const;
        // Those that could be added to it
        std::vector<Value> getMissing(const std::string& file) const;

        // The game's, as the first file has them
        engine::Bindings& getControls() { return mControls; }
        // How things light each other in the game, as the first file and its quality say
        engine::Bounces getBounces() const { return mBounces; }
        // Adds one that isn't on anything yet, called something such as "open_door"
        Outcome addControl(const std::string& name);

        // Of one that's there, or one of those
        Outcome set(const std::string& file, const std::string& key, const core::Data& value);
        Outcome remove(const std::string& file, const std::string& key);
        // What the first of them has for it, as it's written, or empty
        std::string getText(const std::string& key) const;
        // The one file a setting is in, or else the first
        std::string findFileWith(const std::string& key) const;

        // What's wrong with a name, a version or a maker, or nothing
        static std::string findProblem(std::string_view what, const std::string& text);

    private:
        struct File
        {
            std::string name;
            std::int64_t time = 0;
            SettingsFile content;
        };

        File* find(const std::string& name);
        const File* find(const std::string& name) const;
        [[nodiscard]] bool isMain(const std::string& name) const { return !mFiles.empty() && name == mFiles.front().name; }
        Outcome save(File& file);
        void readGame();

        std::string mFolder; // The project's config folder
        std::string mTarget;
        std::vector<File> mFiles;
        std::vector<std::string> mNames;
        engine::Bindings mControls;
        engine::Bounces mBounces = engine::Bounces::NONE;
        float mSinceLooked = 0.0f;
    };
}
