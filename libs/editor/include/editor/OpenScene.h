#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>
#include <objects/World.h>

#include "Edits.h"
#include "Settling.h"

namespace editor
{
    // The scene or prefab file that's being worked on. It's saved where the project keeps it, and beside the built games as well, so
    // that they have it at once. Until then a copy of what's been changed is kept, in case the editor is cut short.
    class OpenScene
    {
    public:
        // Where the copies of unsaved changes go
        explicit OpenScene(std::string recoveryFolder);

        // Those in a project's assets folder, as a game would open them: "assets/yard.scene"
        static std::vector<std::string> findScenes(const std::string& projectFolder);
        // What a typed name such as "yard" or "post.prefab" stands for, or an empty text when it can't be a file
        static std::string findPath(const std::string& name);

        // What scenes opened from now on can point at, and are drawn with. A prefab can't, as it's for any scene.
        void setGlobal(objects::World* pGlobal) { mpGlobal = pGlobal; }

        // Lets go of the scene, whether or not it was saved
        void setProject(const std::string& folder, const std::string& target);
        [[nodiscard]] core::Result<bool> open(const std::string& path);
        // What there is in a new one, besides a camera
        enum class Start
        {
            USUAL, // A sun, a sky and some ground
            FLAT, // A floor to stand on, for a 2D game
            BARE, // The same without that, for a level that's painted
            EMPTY // Not even the camera
        };
        [[nodiscard]] core::Result<bool> make(const std::string& path, Start start = Start::USUAL);
        [[nodiscard]] core::Result<bool> save();
        // The prefabs that the scene has objects from. Each needs an object by its Id, and writes to its prefab's file.
        // Has it, and what's inside it, in a new one, which it becomes an instance of
        [[nodiscard]] core::Result<bool> makePrefab(objects::Id id, const std::string& path);
        // Puts what was changed in the instance it's part of in the prefab, and so in every other instance
        [[nodiscard]] core::Result<bool> applyPrefab(objects::Id id);
        // The same for only one value, such as "Light.intensity"
        [[nodiscard]] core::Result<bool> applyValue(objects::Id id, const std::string& address);
        // Something else changed these files, so what's from them is made again
        void noteChanged(const std::vector<std::string>& paths);
        // A file or folder has moved, and the files that name it were changed already
        void noteMoved(const std::string& from, const std::string& to);
        // Whether it's a prefab that's open, rather than a scene
        [[nodiscard]] bool isPrefab() const { return mPath.ends_with(PREFAB); }
        // The scene that was open last, which can be this one, or empty
        const std::string& getLastScene() const { return mLastScene; }
        static constexpr std::string_view PREFAB = ".prefab";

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
        [[nodiscard]] bool isSaved() const { return mEdits.getHistory().isSaved() && !mSettling.isChanged(); }
        Edits& getEdits() { return mEdits; }
        objects::World& getWorld() { return mWorld; }
        const objects::World& getWorld() const { return mWorld; }
        // What two people changed in two ways, when Git merged it
        Settling& getSettling() { return mSettling; }
        // Has the scene be as one side has it for each of those, or stay as it is now. Those that can't be are left, and
        // the reason is given for the first of them.
        [[nodiscard]] core::Result<bool> settle(const std::vector<std::size_t>& which, std::optional<objects::Side> side);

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
        // Where the project keeps it, and beside the built games
        [[nodiscard]] core::Result<bool> write(const std::string& path, const core::Data& data) const;
        // Not in what's kept for undoing about those objects, which has to go back to how they were
        void reloadPrefabs(const Edits::Ids& except);
        void dropCopy() const;
        void lookAgain();
        // Says what in it can't be right
        void warn() const;

        std::string mRecoveryFolder;
        std::string mFolder; // The project's
        std::string mTarget;
        std::string mPath;
        std::string mLastScene;
        objects::World* mpGlobal = nullptr;
        objects::World mWorld;
        Edits mEdits;
        Settling mSettling;
        bool mIsLent = false;
        core::Data mAway; // The objects, between putAway() and bringBack()
        std::int64_t mFileTime = 0; // When the file was written, as far as is known here
        int mCopied = 0; // The world's version in the copy
        float mSinceCopy = 0.0f; // Seconds
        float mSinceLook = 0.0f;
    };
}
