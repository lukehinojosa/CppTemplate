#pragma once

#include <array>
#include <cstddef>
#include <memory>

#include "engine/ComputeBuffer.h"
#include "engine/ComputeShader.h"
#include "engine/Shader.h"
#include "engine/View.h"

// Pictures that face the eye, which compute shaders put in place and the graphics card then draws by itself. Only for the
// engine's own files.
namespace engine
{
    // The shaders for all of them, which are there for as long as anything uses them
    struct CardTools
    {
        ComputeShader sortNear;
        ComputeShader sortFar;
        ComputeShader moveCrowd;
        ComputeShader arrangeCrowd;
        ComputeShader showCrowd;
        ComputeShader arrangePoints;
        ComputeShader showPoints;
        Shader draw;

        [[nodiscard]] bool areLoaded() const;
        // Null where there are no compute shaders
        static std::shared_ptr<CardTools> share();
    };

    class CardSprites
    {
    public:
        static constexpr std::size_t FEWEST = 256; // As sorting goes by that many at a time

        // Room for at least this many. False when there isn't any.
        [[nodiscard]] bool fit(std::size_t most);
        std::size_t getRoom() const { return mKeys.getCount(); }

        // Has a shader find what's seen: keys gets their numbers, with how they're sorted, and counts how many there are
        void beginFinding(ComputeShader& shader);
        // Puts the smallest keys first
        void sort(CardTools& tools);
        // Has a shader make a picture of each of those, whose layout is in sprites.hlsli
        void beginShowing(ComputeShader& shader);
        // With the blending and so on that's set
        void draw(CardTools& tools, const View& view, const TextureHandle& texture) const;

        CardSprites() = default;
        ~CardSprites() { unload(); }
        CardSprites(const CardSprites&) = delete;
        CardSprites& operator=(const CardSprites&) = delete;

    private:
        void connect();
        void unload();

        ComputeBuffer mKeys;
        ComputeBuffer mCounts;
        ComputeBuffer mSprites;
        unsigned int mArray = 0;
    };

    // The eye's own directions, for what faces it
    struct EyeAxes
    {
        Vector3 right;
        Vector3 back;
    };
    EyeAxes getEyeAxes(const View& view);
}
