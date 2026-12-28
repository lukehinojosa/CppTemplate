#pragma once

#include <vector>

#include "LooseSand.h"
#include "Mesh.h"
#include "Texture.h"

namespace engine
{
    // A picture of the sand around whoever looks at it: how much each spot was moved, and how damp it is. It comes round at its
    // edges, so only what changed or came into reach is sent to the graphics card.
    class SandMap
    {
    public:
        static constexpr int SIZE = 1024; // Pixels each way, one for each point of the sand

        // Before it's drawn, with a window. The eye is where it is from the ground's middle.
        void follow(const LooseSand& sand, Vector3 eye);
        void clear();
        // The rest of it is up to whoever draws the ground
        void addTo(PaintedSurfaces::Sand& sand) const;
        // Tiles sent since it was made
        int countSent() const { return mSent; }

    private:
        static constexpr int ACROSS = SIZE / LooseSand::TILE; // Tiles
        struct Block
        {
            GroundPoint place{}; // The tile it shows
            int version = 0;
            bool isUsed = false;
        };

        // Which block shows a tile
        static std::size_t findBlock(GroundPoint tile);
        void send(std::size_t block, const LooseSand::Grains* pGrains);

        Texture mPicture;
        std::vector<Block> mBlocks;
        std::vector<Color> mPixels; // Of one block
        GroundPoint mMiddle{}; // The tile the eye is over
        float mCell = 0.0f;
        int mSent = 0;
    };
}
