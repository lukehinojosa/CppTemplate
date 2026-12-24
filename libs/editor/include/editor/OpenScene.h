#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>
#include <objects/World.h>

#include "Edits.h"

namespace editor
{
    // The scene file that's being worked on. It's saved where the project keeps it, and beside the built games as well, so
    // that they have it at once. Until then a copy of what's been changed is kept, in case the editor is cut short.
    class OpenScene
    {
    public:
        // Where the copies of unsaved changes go
        explicit OpenScene(std::string recoveryFolder);

        // Those in a project's assets folder, as a game would open them: "assets/yard.scene"
        static std::vector<std::string> findScenes(const std::string& projectFolder);
        // What a typed name such as "yard" stands for, or an empty text when it can't be a file
        static std::string findPath(const std::string& name);

        // Lets go of the scene, whether or not it was saved
        void setProject(const std::string& folder, const std::string& target);
        [[nodiscard]] core::Result<bool> open(const std::string& path);
        // With a sun, a sky and a camera
        [[nodiscard]] core::Result<bool> make(const std::string& path);
        [[nodiscard]] core::Result<bool> save();
        // Opens what was left unsaved when the editor last closed without being told to give it up. Whether there was any.
        [[nodiscard]] bool recover();
        void close();
        // Before the window closes
        void unload();

        [[nodiscard]] bool isOpen() const { return !mPath.empty(); }
        // As a game would open it, or empty
        const std::string& getPath() const { return mPath; }
        // Such as "yard"
        std::string getName() const;
        [[nodiscard]] bool isSaved() const { return mEdits.getHistory().isSaved(); }
        Edits& getEdits() { return mEdits; }
        objects::World& getWorld() { return mWorld; }

        // The game reads the scene as it is here rather than its file, until this is called with false
        void lend(bool isLent);

        // Around changing the game's code: its components are taken away, and made again by the new code
        void putAway();
        void bringBack();

        // Once a frame. Keeps the copy of unsaved changes up to date, and opens the file again if something else changed it.
        void update(float dt);
        void keepCopy();

    private:
        std::string findSource(const std::string& path) const { return mFolder + "/" + path; }
        std::string findCopy() const;
        void use(const std::string& path);
        void dropCopy() const;
        void lookAgain();

        std::string mRecoveryFolder;
        std::string mFolder; // The project's
        std::string mTarget;
        std::string mPath;
        objects::World mWorld;
        Edits mEdits;
        bool mIsLent = false;
        core::Data mAway; // The objects, between putAway() and bringBack()
        std::int64_t mFileTime = 0; // When the file was written, as far as is known here
        int mCopied = 0; // The world's version in the copy
        float mSinceCopy = 0.0f; // Seconds
        float mSinceLook = 0.0f;
    };
}
