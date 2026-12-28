#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

#include "engine/ComputeBuffer.h"
#include "engine/ComputeShader.h"
#include "engine/Math.h"
#include "engine/TextureHandle.h"
#include "engine/View.h"

namespace engine
{
    class Changes;
    class Shader;

    // The light that things throw onto each other, kept in small patches on everything solid, larger further away. Each has a
    // few rays a frame and goes by what the patches they reach know, so light goes on from room to room by itself. They're
    // found by where they are, in a table that's made again every frame. Lighting runs this.
    class LightPatches
    {
    public:
        static constexpr std::size_t MOST = 65536; // The same numbers as in patch.hlsli
        static constexpr std::size_t PLACES = 262144; // In the table, which has to stay mostly empty
        static constexpr std::size_t MOST_WANTED = 4096;
        static constexpr float FINEST = 0.25f; // Metres across, within 8 metres of the eye

        // One as the graphics card keeps it, see patch.hlsli
        struct Patch
        {
            Vector3 home;
            std::uint32_t facing;
            Vector3 from;
            std::uint32_t turned;
            Vector3 own;
            float frames;
            Vector4 shape;
            Vector3 smoothOwn;
            std::uint32_t nearSeen;
            Vector4 smoothShape;
            std::array<std::uint32_t, 4> slopes;
        };
        enum class Count
        {
            FREE,
            TAKEN,
            LIVE,
            WANTED,
            LIVE_BEFORE,
            WANTED_BEFORE,
            NEW,
            COUNTS
        };

        // What's on the screen: how far off it is, and which way it faces
        struct Sight
        {
            const View& view;
            const TextureHandle& depth;
            const TextureHandle& solids;
            Vector3 centre; // What patches are finest around, the same for every view of a frame
        };

        void unload();
        // Before the rest each frame. False where there's no room, or no card for it.
        [[nodiscard]] bool begin();
        // Needs the lights sent to it before run()
        [[nodiscard]] ComputeShader& getLightShader() { return mLight; }
        // Once rays can be followed. Around changes it goes faster, which is grainier, and slower while everything is calm.
        void run(const Sight& sight, const TextureHandle& baked, const Changes& changes);
        void moveOrigin(Vector3 by);

        [[nodiscard]] bool areReady() const { return mFrame > 0; }
        // Whether they can be read before this frame's run() too
        [[nodiscard]] bool areCurrent() const { return areReady() && length(mMoved) == 0.0f; }
        // For shaders that read them with patches.hlsli, which find none before there are any
        void upload(Shader& shader) const;
        void upload(ComputeShader& shader) const;
        void bind() const;
        // For tests and tools, which can read them
        ComputeBuffer& getPatches() { return mPatches; }
        ComputeBuffer& getCounts() { return mCounts; }

    private:
        [[nodiscard]] bool load();
        void giveLists();
        void tellCosts();
        void giveSight(ComputeShader& shader, const Sight& sight) const;

        ComputeShader mClear;
        ComputeShader mFill;
        ComputeShader mFind;
        ComputeShader mWant;
        ComputeShader mLight;
        ComputeShader mSmoothen;
        ComputeBuffer mTable;
        ComputeBuffer mPatches;
        ComputeBuffer mMarks;
        ComputeBuffer mNumbers;
        ComputeBuffer mCounts;
        ComputeBuffer mWanted;
        Vector3 mCentre{};
        Vector3 mMoved{};
        int mFrame = 0;
        bool mHasFailed = false;
    };
}
