#pragma once

#include <memory>
#include <string>
#include <vector>

#include <core/Result.h>

#include "SongDraft.h"

namespace editor
{
    class ProjectFiles;

    // The songs of the project that are being worked on, each until it's closed
    class SongFiles
    {
    public:
        // It has to outlive this
        explicit SongFiles(ProjectFiles& files) : mFiles(files) {}

        struct Open
        {
            std::string path; // In the project
            SongDraft draft;
            std::string contents{}; // Of the file, when it was last read or written
            bool isChangedElsewhere = false; // By another program, while it had changes here as well
        };

        // Reads it, unless it's open already, and shows it
        [[nodiscard]] core::Result<Open*> open(const std::string& path);
        // A new file, which isn't opened
        [[nodiscard]] core::Result<bool> add(const std::string& path, const music::Song& song);
        [[nodiscard]] core::Result<bool> save(Open& song);
        // Without saving it
        void close(const std::string& path);
        void closeAll();
        // That file, or all in that folder
        void closeInside(const std::string& path);

        const std::vector<std::unique_ptr<Open>>& getAll() const { return mAll; }
        Open* find(const std::string& path) const;
        // The one in front, or null when none is open
        Open* getShown() const { return mpShown; }
        void show(Open& song) { mpShown = &song; }
        std::vector<std::string> listUnsaved() const;
        [[nodiscard]] static bool isOne(const std::string& path) { return path.ends_with(music::Song::ENDING); }
        // As people call it: "assets/music/Cave.song" is Cave
        static std::string getName(const std::string& path);

        // Files of the project that were written to. Those that have no changes here are read again.
        void noteChanged(const std::vector<std::string>& paths);
        void noteMoved(const std::string& from, const std::string& to);
        // Gives up what was done here since for what another program saved, or the other way round
        [[nodiscard]] core::Result<bool> takeOther(Open& song);
        static void keepOwn(Open& song);

    private:
        std::string findSource(const std::string& path) const;
        [[nodiscard]] core::Result<bool> write(const std::string& path, const music::Song& song);

        ProjectFiles& mFiles;
        std::vector<std::unique_ptr<Open>> mAll;
        Open* mpShown = nullptr;
    };
}
