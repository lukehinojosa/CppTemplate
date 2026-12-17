#pragma once

#include <span>
#include <string>
#include <string_view>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>
#include <engine/Math.h>

namespace creatures
{
    // Where a paw goes in a movement, in hip heights from where it stands
    struct PawPlace
    {
        engine::Vector3 offset{}; // Outwards, up and ahead
        float heel = 0.0f; // Radians it's tipped onto its toes
    };

    // Whole-body movements for one kind of body, such as a dog's walk, or how it sits down. A Creature takes its pose from
    // these, and then fits it to the ground and to its own size. Make them in Blender; see "Creatures" in the README.
    class Moves
    {
    public:
        static constexpr int VERSION = 1;

        struct Event
        {
            std::string name;
            float seconds = 0.0f;
        };

        // When a paw is on the ground, as shares of a whole step
        struct Down
        {
            float start = 0.0f;
            float share = 1.0f;
        };

        struct Move
        {
            std::string name;
            float seconds = 1.0f;
            float speed = 0.0f; // For the size of the legs, as in Style
            bool isLoop = false;
            std::size_t frames = 0;
            std::vector<engine::Vector3> places; // Of the middle of the back, in hip heights from where it stands
            std::vector<engine::Vector3> bends; // A frame at a time, how each bone has turned from the one it hangs on
            std::vector<PawPlace> paws; // A frame at a time
            std::vector<Down> down; // For each paw, in a step
            std::vector<bool> isPawBusy; // Whether it ever leaves where it stands
            bool isOnTop = false; // No paw does, so it goes with whatever the legs are doing
            std::vector<engine::Vector3> usual; // Each bone's bend on average
            engine::Vector3 usualPlace{};
            std::vector<Event> events;

            float getEvent(std::string_view event, float fallback) const;
        };

        int find(std::string_view name) const;
        const Move& get(int move) const { return mMoves[(std::size_t)move]; }
        int getCount() const { return (int)mMoves.size(); }
        // Bones go by the names a Creature's skeleton has, and paws by their limb's, such as "fore.L"
        int findBone(std::string_view name) const;
        int findPaw(std::string_view name) const;
        // How high the hips are on the body they were made for, in metres, which is what their speeds go by
        float getHeight() const { return mHeight; }

        // Smoothly between the frames. The part is how far through it is, from 0 to 1.
        engine::Vector3 getBend(const Move& move, int bone, float part) const;
        engine::Vector3 getPlace(const Move& move, float part) const;
        PawPlace getPaw(const Move& move, int paw, float part) const;

        static core::Result<Moves> read(const core::Data& data);

    private:
        struct Between
        {
            std::size_t frames[4];
            float weights[4];
        };
        static Between findFrames(const Move& move, float part);
        static std::vector<engine::Vector3> readRows(const core::Data& rows, float scale);
        [[nodiscard]] bool readMove(const std::string& name, const core::Data& data);

        std::vector<std::string> mBones;
        std::vector<std::string> mPaws;
        std::vector<Move> mMoves;
        float mHeight = 1.0f;
    };

    core::Result<Moves> loadMoves(const std::string& path);
}
