#pragma once

#include <array>
#include <span>
#include <vector>

#include "LooseSand.h"
#include "Mesh.h"
#include "Texture.h"

namespace engine
{
    class WaterSurface;

    // A picture of the sand around whoever looks at it: how much each spot was moved, and how damp it is. It comes round at its
    // edges, so only what changed or came into reach is sent to the graphics card.
    class SandMap
    {
    public:
        static constexpr int SIZE = 1024; // Pixels each way, one for each point of the sand

        // Before it's drawn, with a window. The eye is where it is from the ground's middle.
        void follow(const LooseSand& sand, Vector3 eye) { follow(&sand, sand.getCell(), eye); }
        // The same of ground without any that's loose, for how wet it is, with pixels so far apart
        void follow(float apart, Vector3 eye) { follow(nullptr, apart, eye); }
        // After that, how wet water leaves it that the processor works out, see WaterSurface::getGrid(). A few blocks at a time.
        struct Soaking
        {
            const WaterSurface* pWater = nullptr;
            Vector2 middle{}; // From the ground's
        };
        void soak(const LooseSand* pSand, std::span<const Soaking> waters);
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
            int wet = 0; // Another number when it's wet in another way, or 0 while it's dry
        };
        static constexpr int LOOKS = 11; // At the water for a block, each way, with one more all around
        // How damp it is, how much of a film lies on it, and how much foam
        using Wet = std::array<Vector3, (std::size_t)LOOKS * LOOKS>;

        // Which block shows a tile
        static std::size_t findBlock(GroundPoint tile);
        static constexpr int CHANGED = -1; // Under water that's still to be looked at

        void follow(const LooseSand* pSand, float apart, Vector3 eye);
        void begin();
        [[nodiscard]] bool soakBlock(std::size_t which, const LooseSand* pSand, std::span<const Soaking> waters);
        // Another number when a block is wet in another way, or 0 while it's dry
        int lookAt(const WaterSurface& water, Vector2 corner) const;
        // On top of what others leave
        void readAround(const WaterSurface& water, Vector2 corner);
        Vector3 findWet(std::size_t block, int x, int z) const;
        void send(std::size_t block, const LooseSand::Grains* pGrains);

        Texture mPicture;
        std::vector<Block> mBlocks;
        std::vector<Color> mPixels; // Of one block
        GroundPoint mMiddle{}; // The tile the eye is over
        float mCell = 0.0f;
        int mSent = 0;
        Wet mWet{}; // Of one block
        std::vector<Vector2> mRagged; // How far off to look at each point, as sand soaks water up unevenly
        std::size_t mNext = 0; // To look at
        int mChanges = 0;
        bool mIsSoaked = false; // Since the last follow()
        bool mHasWet = false; // While one is sent
    };
}
