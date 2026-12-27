#pragma once

#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <core/Result.h>
#include <engine/FileChoices.h>

#include "Artwork.h"

namespace editor
{
    class Importer;
    class ProjectFiles;

    // The drawings of the project that are being worked on, each until it's closed
    class Drawings
    {
    public:
        // Both have to outlive it
        Drawings(ProjectFiles& files, Importer& importer) : mFiles(files), mImporter(importer) {}

        struct Drawing
        {
            std::string path; // In the project
            Artwork artwork;
            std::string contents{}; // Of the file, when it was last read or written
            bool isChangedElsewhere = false; // By another program, while it had changes here as well
        };

        // Whether it's a file that can be drawn on
        [[nodiscard]] static bool canOpen(std::string_view path);
        // Whether it has room for layers, frames and moves, which a plain picture doesn't
        [[nodiscard]] static bool isLayered(std::string_view path) { return engine::LayeredPicture::isOne(path); }

        // Reads it, unless it's open already, and shows it
        [[nodiscard]] core::Result<Drawing*> open(const std::string& path);
        // A new file with something drawn in it, which isn't opened
        [[nodiscard]] core::Result<bool> add(const std::string& path, const Artwork::Picture& picture, const engine::FileChoices& choices);
        // A new file with nothing drawn in it
        [[nodiscard]] core::Result<Drawing*> make(const std::string& path, int width, int height, const engine::FileChoices& choices);
        [[nodiscard]] core::Result<bool> save(Drawing& drawing);
        // As another file, which is then the one that's worked on
        [[nodiscard]] core::Result<bool> saveAs(Drawing& drawing, const std::string& path);
        // Without saving it
        void close(const std::string& path);
        void closeAll();
        // That file, or all in that folder
        void closeInside(const std::string& path);

        const std::vector<std::unique_ptr<Drawing>>& getAll() const { return mAll; }
        Drawing* find(const std::string& path) const;
        // The one in front, or null when none is open
        Drawing* getShown() const { return mpShown; }
        void show(Drawing& drawing) { mpShown = &drawing; }
        std::vector<std::string> listUnsaved() const;
        // What it's called, such as "hero.aseprite"
        static std::string getName(const std::string& path);

        // Files of the project that were written to. Those that have no changes here are read again.
        void noteChanged(const std::vector<std::string>& paths);
        void noteMoved(const std::string& from, const std::string& to);
        // Gives up what was drawn here since for what another program saved, or the other way round
        [[nodiscard]] core::Result<bool> takeOther(Drawing& drawing);
        static void keepOwn(Drawing& drawing);

    private:
        std::string findSource(const std::string& path) const;
        [[nodiscard]] core::Result<bool> write(const std::string& path, const Artwork::Picture& picture);

        ProjectFiles& mFiles;
        Importer& mImporter;
        std::vector<std::unique_ptr<Drawing>> mAll;
        Drawing* mpShown = nullptr;
    };
}
