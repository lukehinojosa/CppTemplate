#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "Builder.h"
#include "Projects.h"

namespace editor
{
    // Makes the one file to give to players, for each kind of computer that a game can be built for here. Each has a build
    // folder of its own, so the first takes as long as building everything does, and the editor carries on meanwhile.
    class ReleaseMaker
    {
    public:
        struct Platform
        {
            std::string_view name; // For commands
            std::string_view label;
            std::string_view help;
            std::string_view preset; // Of CMakePresets.json
            bool isApp = false; // For Android, rather than a file to unpack
        };
        static const std::vector<Platform>& getPlatforms();
        // Null when there's none by that name
        static const Platform* find(std::string_view name);
        // Whether it has been built before, so that it's quicker
        [[nodiscard]] static bool isReady(const Workplace& workplace, const Platform& platform);
        // What has to be run, one after another
        static std::vector<Builder::Step> plan(const Workplace& workplace, const Project& project, const Platform& platform);

        [[nodiscard]] bool start(const Workplace& workplace, const Project& project, const Platform& platform);
        void stop();
        // Once a frame
        Builder::State update(LogKeeper& log);

        [[nodiscard]] bool isBusy() const { return mBuilder.isBuilding(); }
        std::string getProgress() const { return mBuilder.getProgress(); }
        const std::vector<std::string>& getMistakes() const { return mBuilder.getMistakes(); }
        // The file that came of the last one, or empty when it failed or there hasn't been any
        const std::string& getMade() const { return mMade; }
        // The one being made, or that was last
        const Platform* getPlatform() const { return mpPlatform; }

    private:
        Builder mBuilder;
        const Platform* mpPlatform = nullptr;
        std::string mPlace; // The app that's made, or the folder that packages go in
        std::string mMade;
    };
}
