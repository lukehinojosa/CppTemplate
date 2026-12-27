#pragma once

#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <core/Result.h>

#include "SoundDraft.h"

namespace editor
{
    class ProjectFiles;

    // The sounds of the project that are being worked on, each until it's closed
    class SoundFiles
    {
    public:
        // It has to outlive this
        explicit SoundFiles(ProjectFiles& files) : mFiles(files) {}

        struct Open
        {
            std::string path; // In the project
            SoundDraft draft;
            std::string contents{}; // Of the file, when it was last read or written
            bool isChangedElsewhere = false; // By another program, while it had changes here as well
        };

        // Reads it, unless it's open already, and shows it
        [[nodiscard]] core::Result<Open*> open(const std::string& path);
        // A new file, which isn't opened
        [[nodiscard]] core::Result<bool> add(const std::string& path, const SoundMix& mix);
        [[nodiscard]] core::Result<bool> save(Open& sound);
        // Without saving it
        void close(const std::string& path);
        void closeAll();
        // That file, or all in that folder
        void closeInside(const std::string& path);

        const std::vector<std::unique_ptr<Open>>& getAll() const { return mAll; }
        Open* find(const std::string& path) const;
        // The one in front, or null when none is open
        Open* getShown() const { return mpShown; }
        void show(Open& sound) { mpShown = &sound; }
        std::vector<std::string> listUnsaved() const;
        // Whether it's one that can be opened. Only a .wav can be saved, so others become one first.
        [[nodiscard]] static bool isOne(const std::string& path);
        // As people call it: "assets/sounds/Door.wav" is Door
        static std::string getName(const std::string& path);

        // Files of the project that were written to. Those that have no changes here are read again.
        void noteChanged(const std::vector<std::string>& paths);
        void noteMoved(const std::string& from, const std::string& to);
        // Gives up what was done here since for what another program saved, or the other way round
        [[nodiscard]] core::Result<bool> takeOther(Open& sound);
        static void keepOwn(Open& sound);

    private:
        std::string findSource(const std::string& path) const;
        [[nodiscard]] core::Result<bool> write(const std::string& path, const SoundMix& mix);

        ProjectFiles& mFiles;
        std::vector<std::unique_ptr<Open>> mAll;
        Open* mpShown = nullptr;
    };
}
