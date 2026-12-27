#pragma once

#include <string>
#include <vector>

namespace engine
{
    // Files to read again once they've been edited, so a game can be changed while it runs. A thread looks at them a few
    // times a second, along with the ones in the project they were copied from. See "Editing while the game runs" in the
    // README. Models, textures, shaders and sounds do this by themselves. On the web and on Android nothing changes.
    class WatchedFiles
    {
    public:
        void add(const std::string& path);
        void clear() { mFiles.clear(); }
        // Since the last time it was asked. Quick enough for every frame.
        [[nodiscard]] bool haveChanged();

        // Goes up when any file that's watched by anyone is edited
        static int countEdits();

    private:
        struct File
        {
            std::size_t number = 0;
            int seen = 0;
        };

        std::vector<File> mFiles;
        int mSeen = 0;
    };
}
