#pragma once

#include <string>

#include <engine/Level.h>
#include <engine/WatchedFiles.h>

#include "Solid.h"

namespace objects
{
    // A place made in Blender, with what's solid, what's loose and where the lights are; see "Levels" in the README. It stays
    // where it was made, wherever its object is. Things that a script moves are better as objects of their own.
    class Level : public Solid
    {
    public:
        static constexpr const char* TYPE = "Level";

        std::string file; // Such as "assets/town.glb"
        bool isSolid = true;
        bool hasEchoes = true; // Sounds bounce off it and are held back by it, once anything in the scene is heard

        // Null when it couldn't be read
        engine::Level* getLevel();

        void visit(Properties& values) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onChanged() override;
        void onStart() override;
        void onStop() override;
        void onPrepare(engine::Loader& loader) override;
        void onLight(engine::Lighting& lighting) override;
        void onDraw(const Drawing& drawing) override;
        std::uint64_t findBlocking() override;
        void addBlockers(engine::Blockers& blockers) override;
        [[nodiscard]] bool findBox(engine::Box& box) override;
        [[nodiscard]] bool canSoak() const override { return false; }
        engine::RayHit castRay(const engine::Ray& ray) override;

    private:
        void beforeStep(float dt) override;
        void afterStep() override;
        void show(float alpha) override;

        void putIn();
        void takeOut();
        void readAgainIfEdited();

        engine::Level mLevel;
        std::string mRead; // The file that's in it
        engine::WatchedFiles mMissing; // That file when it couldn't be read, to try again once it's there
        std::uint32_t mTimesRead = 0;
        bool mIsGood = false;
        bool mIsRunning = false;
        bool mIsIn = false; // The physics
    };
}
