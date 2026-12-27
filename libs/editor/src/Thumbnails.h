#pragma once

#include <cstdint>
#include <map>
#include <memory>
#include <string>

#include <engine/Loader.h>
#include <engine/Texture.h>
#include <objects/World.h>

#include "SceneRenderer.h"

namespace editor
{
    class ProjectFiles;

    // Small pictures of what's in files, made one at a time while the editor carries on, and kept in a folder for next time
    class Thumbnails
    {
    public:
        Thumbnails() = default;
        ~Thumbnails();
        Thumbnails(const Thumbnails&) = delete;
        Thumbnails& operator=(const Thumbnails&) = delete;

        // Where they're kept. Forgets those of the project before.
        void setFolder(const std::string& folder);
        // Null for as long as there's none, which is always for a kind of file that has none. Ask each frame it's seen.
        const engine::Texture* find(const ProjectFiles& files, const std::string& path);
        // The file one is kept in, or empty when none was made yet
        std::string findFile(const ProjectFiles& files, const std::string& path) const;
        // Once a frame, outside of any drawing. Without the game's code, only of what doesn't need it.
        void update(const ProjectFiles& files, bool hasCode);
        // Lets go of any objects
        void stop();
        // Before the window closes
        void unload();

        static constexpr int SIZE = 192; // Pixels along the longer side

    private:
        struct Kept
        {
            engine::Texture picture;
            std::int64_t stamp = 0; // Of what it was made from
            int version = -1; // Of the project's files, when that was last looked at
            std::uint64_t asked = 0; // The frame it was last wanted in
            bool isMade = false; // Though it's empty when it couldn't be
        };

        // The one that's being made
        struct Making
        {
            std::string path;
            std::int64_t stamp = 0;
            engine::Image image;
            std::unique_ptr<objects::World> pWorld; // While it's drawn
            std::unique_ptr<engine::Effects> pEffects; // When it's one of those, with nothing else in the world
            engine::Camera3D camera{};
            int framesLeft = 0;
            bool isRead = false; // From the folder
        };

        // When it, or anything it's made from, last changed
        static std::int64_t findStamp(const ProjectFiles& files, const std::string& path);
        std::string findKept(const std::string& path, std::int64_t stamp) const;
        void start(const ProjectFiles& files, const std::string& path, std::int64_t stamp);
        [[nodiscard]] bool fillWorld(const std::string& path);
        // An effect as it is when there's the most of it
        [[nodiscard]] bool playEffect(const std::string& path);
        void drawOn();
        // In the background, along with any for the same file from before
        void save();
        void finish();
        void forgetSome();

        std::string mFolder;
        std::map<std::string, Kept> mAll; // By path
        std::unique_ptr<Making> mpMaking;
        engine::Loader mLoader;
        std::unique_ptr<SceneRenderer> mpRenderer;
        int mRested = 0; // Frames since it was used
        std::uint64_t mFrame = 1;
    };
}
