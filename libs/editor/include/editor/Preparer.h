#pragma once

#include <deque>
#include <optional>
#include <string>
#include <vector>

#include <engine/ChildProgram.h>

#include "Projects.h"

namespace editor
{
    // Has Blender turn files that only it can read into ones that games can, one at a time while the editor carries on. What
    // it makes is kept beside each, so whoever has no Blender still sees it.
    class Preparer
    {
    public:
        struct Job
        {
            std::string path; // In the project
            std::string file; // The same, as a whole path
            std::string source{}; // What Blender opens: that, or an artist's own that has the same in it
        };

        struct Done
        {
            std::string path;
            std::string problem; // Why there's nothing new, or empty
        };

        // Unless it's waiting already
        void add(const Job& job);
        // Gives up on all of them
        void clear();
        // Once a frame. Those that ended since.
        std::vector<Done> update(const Workplace& workplace);
        [[nodiscard]] bool isWaiting(const std::string& path) const;

        // Whether a file has to be done, or again, as something else is in it now
        [[nodiscard]] static bool isNeeded(const std::string& file);
        // The newest on this computer, or empty
        static const std::string& findBlender();
        // Such as 4.4 in "Blender 4.4", or nothing when it has none
        static std::optional<float> readVersion(const std::string& name);

    private:
        [[nodiscard]] bool start(const Workplace& workplace);
        std::string finish();

        std::deque<Job> mJobs; // The first is under way once the program runs
        engine::ChildProgram mProgram;
        std::string mContents; // Of the file it's being made from
        std::string mMistake; // The last that Blender told of
    };
}
