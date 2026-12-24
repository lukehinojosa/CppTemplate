#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

#include "Light.h"
#include "Shader.h"
#include "ShadowPages.h"
#include "TextureHandle.h"
#include "View.h"

namespace engine
{
    class CasterScene;
    class Frustum;
    class Lighting;

    // Shadows as fine as the screen everywhere, for Lighting. Each frame it notes which parts of enormous maps show, and draws
    // those that it doesn't have yet or that something has moved in. What never moves is drawn once and copied from then on.
    //
    // The notes take about two frames to come back, so they're made for where the view is heading. When it jumps instead,
    // it waits for them once. Until a part is there a coarser one stands in. It takes our own Vulkan renderer.
    class VirtualShadows
    {
    public:
        VirtualShadows();
        ~VirtualShadows();
        VirtualShadows(VirtualShadows&&) noexcept;
        VirtualShadows& operator=(VirtualShadows&&) noexcept;

        void unload();
        // How many pages to keep, each taking 80 KB, or 0 for none of this. Cheap when it's that already.
        void setRoom(int pages);

        // Between these, what's drawn is noted as casting shadows. False when there's no room or the computer can't.
        [[nodiscard]] bool begin();
        void end();

        struct Scene
        {
            bool hasSun = false;
            Vector3 toSun{};
            float reach = 0.0f; // How far the sun's shadows go
            std::span<const Light> lights; // Those with shadows, the nearest to a spot first
            Vector3 focus{};
        };
        // Then, in this order: finds what has changed
        void look(const Scene& scene, const View& view);
        // Whether it's looking somewhere else than expected, so it's worth marking that and waiting for it
        [[nodiscard]] bool hasJumped(const View& view) const;
        // Notes which pages a view shows, with shaders from page_marks.frag.hlsl, then lamp_marks.frag.hlsl
        void mark(const Lighting& lighting, const View& view, std::array<Shader*, 4> shaders, Shader& lampShader);
        void wait();
        // Picks the pages to draw, and draws them with the lighting's shaders for casters
        void choose();
        enum class Of : std::uint8_t
        {
            SUN,
            LAMPS
        };
        void draw(const Lighting& lighting, Of of);
        void finish(const View& view);
        // Where a view will be once what's marked for it is back
        View foresee(const View& view) const;

        // Pixels across something a metre wide, a metre away
        void setPixels(float perMetre) { mPixels = perMetre; }
        // Which of the shaders' lamps with shadows a light is, or -1
        int findLamp(std::size_t light) const;
        void upload(Shader& shader, bool isInUse) const;
        void bind(int mapSlot, int tableSlot) const;
        void moveOrigin(Vector3 by);

        const ShadowPages& getPages() const { return mPages; }
        int countDrawn() const { return mDrawn; } // In the last frame
        int countWaits() const { return mWaits; } // So far
        float getCoarser() const { return mCoarser; } // 1 while everything fits

    private:
        // The marks of an earlier frame, on their way back
        struct Reading
        {
            unsigned int reader = 0;
            unsigned int lampReader = 0;
            bool isBusy = false;
            bool isLampBusy = false;
            ShadowPages::Levels levels{};
            View view{};
        };

        [[nodiscard]] bool makePool();
        [[nodiscard]] bool makeMarks(int width, int height);
        void freeMarks();
        [[nodiscard]] bool makeLampMarks(int width, int height);
        void markLamps(Reading& reading, const View& marked, Shader& shader);
        void read();
        void readSun(const ShadowPages::Levels& levels);
        void readLamps();
        void setLamps(const Scene& scene, const Frustum& seen);
        void drawStill(const Lighting& lighting, std::span<const int> wanted);
        void drawAll(const Lighting& lighting, const TargetHandle& target, std::span<const int> wanted) const;
        void lookAlong(int level) const;
        // At this number's place in the target in use
        void drawPage(const Lighting& lighting, const ShadowPages::Page& page, int place, bool isCleared, int part) const;
        void sendTable();
        void uploadSun(Shader& shader) const;

        std::unique_ptr<CasterScene> mpScene;
        ShadowPages mPages;
        TargetHandle mPool{};
        TargetHandle mStill{}; // The copies of what never moves
        TargetHandle mMarks{};
        TargetHandle mLampMarks{};
        TextureHandle mTable{};
        std::array<Reading, 4> mReadings;
        std::vector<ShadowPages::Cell> mCells;
        std::vector<std::uint8_t> mPixelsRead;
        std::vector<Vector4> mLampsRead;
        std::vector<int> mWanted;
        std::vector<View> mSeenViews; // The last ones that were marked and are back
        View mBefore{};
        std::array<int, ShadowLamp::MOST> mLampLights{}; // Which light each one is, or -1
        std::vector<bool> mSeen; // The cells already asked for in one reading
        Vector3 mEye{};
        float mPixels = 700.0f;
        float mCoarser = 1.0f; // Times as wide as texels should be, while the pool is too small for that
        bool mHasRead = false; // In this frame
        float mReach = 0.0f;
        int mRoom = 0;
        int mDrawn = 0;
        int mLamps = 0; // In use
        int mWaits = 0;
        std::uint32_t mLastWait = 0;
        std::uint32_t mFrame = 0;
        std::uint32_t mMarkNumber = 0;
        bool mHasFailed = false;
    };
}
