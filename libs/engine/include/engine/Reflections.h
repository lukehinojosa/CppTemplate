#pragma once

#include <array>
#include <cstddef>
#include <span>

#include <core/FixedVector.h>

#include "Math.h"
#include "Mesh.h"
#include "Shader.h"
#include "TextureHandle.h"
#include "View.h"

namespace engine
{
    // A place whose reflections are its own, such as each room of a house
    struct Room
    {
        Box box; // Reaching its walls, as reflections line up with them
        Vector3 eye{}; // What's reflected is as seen from here, so keep it clear of furniture
    };

    // Pictures of rooms for shiny things to reflect, for Lighting, blurrier for rougher ones. They show a room as it was
    // when they were made, without anything that has moved since.
    class Reflections
    {
    public:
        static constexpr int NOTHING_TO_BLUR = -1;
        static constexpr std::size_t MOST_ROOMS = 4; // The same number as in lights.hlsli

        void unload();
        void moveOrigin(Vector3 by);
        // Of the sharpest, each way for every direction there is. 0 turns them off.
        void setSize(int size);
        // Gives how many pictures to draw. Any rooms past the most are left out.
        std::size_t start(std::span<const Room> rooms);
        const View& beginPicture(std::size_t picture);
        void endPicture(std::size_t picture);

        // Whether there are rooms, and every one has its picture
        [[nodiscard]] bool areReady() const { return mRoomsReady > 0 && mRoomsReady == mRooms.size(); }
        // The same for the sky, which has a place of its own after the rooms. Gives none to draw while it's as it was.
        std::size_t startSky(bool hasChanged);
        const View& beginSkyPicture(std::size_t picture);
        void endSkyPicture(std::size_t picture);
        // Once a frame. All of it the first time, and then a little at a time.
        void blurSky();

        void upload(Shader& shader) const;
        void bind(int slot) const;

    private:
        const View& beginFace(Vector3 eye, std::size_t face);
        [[nodiscard]] bool makeTargets(std::size_t rows);
        void freeTargets();
        void blurRow(std::size_t row, int level);

        Shader mBlur;
        TargetHandle mFaces{}; // Six pictures of one room
        TargetHandle mMap{};
        core::FixedVector<Room, MOST_ROOMS> mRooms;
        View mView;
        std::size_t mRowsFitted = 0; // The last is the sky's, if it has one
        bool mHasSky = false;
        bool mIsSkyReady = false;
        int mSkyLevel = NOTHING_TO_BLUR; // The next to blur
        std::size_t mRoomsReady = 0;
        int mSize = 0;
        bool mHasFailed = false;
    };
}
