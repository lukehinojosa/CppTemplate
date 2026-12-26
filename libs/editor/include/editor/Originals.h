#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace editor
{
    // Where on this computer the project's files were brought in from, so that when an artist saves one of those, the
    // project's is changed as well. Each person has their own, so it isn't part of the project.
    class Originals
    {
    public:
        struct Original
        {
            std::string from; // A whole path
            std::int64_t time = 0; // When that was written, the last time it was brought in
            std::string contents{}; // Of the project's, then
        };

        // Reads them from a file, which they're kept in from then on
        void open(const std::string& file);
        // From now on, by its path in the project, which has the same in it
        void follow(const std::string& path, const std::string& from);
        // Whether it was followed
        [[nodiscard]] bool stop(const std::string& path);
        const Original* find(const std::string& path) const;
        // A file or folder of the project
        void noteMoved(const std::string& from, const std::string& to);
        void noteRemoved(const std::string& path);
        void noteCopied(const std::string& path); // Once the project's has in it what the original has

        // Once a frame, though it only looks every so often. The paths of those saved since, once nothing is writing them.
        std::vector<std::string> update(float dt);
        std::vector<std::string> lookAgain();

    private:
        void save() const;

        std::string mFile;
        std::map<std::string, Original> mAll; // By path in the project
        std::map<std::string, std::int64_t> mChanging; // Until it has stayed the same for one look
        float mSinceLook = 0.0f; // Seconds
    };
}
