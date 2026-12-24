#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <vector>

#include "Shader.h"
#include "ShadowPages.h"
#include "TextureHandle.h"
#include "View.h"

namespace engine
{
    class CasterScene;
    class Lighting;

    // The sun's shadows as fine as the screen everywhere, for Lighting. Each frame it notes which parts of one enormous map
    // show, and a few frames later draws those that it doesn't have yet or that something has moved in. Until then a
    // coarser part stands in. It takes our own Vulkan renderer, which can read a picture back without waiting for it.
    class VirtualShadows
    {
    public:
        VirtualShadows();
        ~VirtualShadows();
        VirtualShadows(VirtualShadows&&) noexcept;
        VirtualShadows& operator=(VirtualShadows&&) noexcept;

        void unload();
        // How many pages to keep, each taking 64 KB, or 0 for none of this. Cheap when it's that already.
        void setRoom(int pages);

        // Between these, what's drawn is noted as casting shadows. False when there's no room or the computer can't.
        [[nodiscard]] bool begin();
        void end();
        // Then finds what's missing or out of date, and draws it with the lighting's shaders for casters
        void draw(const Lighting& lighting, Vector3 toSun, Vector3 eye, float reach);
        // And notes which pages a view shows, with shaders from page_marks.frag.hlsl
        void mark(const Lighting& lighting, const View& view, std::array<Shader*, 4> shaders);

        // Pixels across something a metre wide, a metre away
        void setPixels(float perMetre) { mPixels = perMetre; }
        void upload(Shader& shader, bool isInUse) const;
        void bind(int mapSlot, int tableSlot) const;
        void moveOrigin(Vector3 by);

        const ShadowPages& getPages() const { return mPages; }
        int countDrawn() const { return mDrawn; } // In the last frame

    private:
        // The marks of an earlier frame, on their way back
        struct Reading
        {
            unsigned int reader = 0;
            bool isBusy = false;
            ShadowPages::Levels levels{};
        };

        [[nodiscard]] bool makePool();
        [[nodiscard]] bool makeMarks(int width, int height);
        void freeMarks();
        void read();
        void drawPage(const Lighting& lighting, const ShadowPages::Page& page, int which) const;
        void sendTable();

        std::unique_ptr<CasterScene> mpScene;
        ShadowPages mPages;
        TargetHandle mPool{};
        TargetHandle mMarks{};
        TextureHandle mTable{};
        std::array<Reading, 4> mReadings;
        std::vector<ShadowPages::Cell> mCells;
        std::vector<std::uint8_t> mPixelsRead;
        std::vector<bool> mSeen; // The cells already asked for in one reading
        Vector3 mEye{};
        float mPixels = 700.0f;
        float mReach = 0.0f;
        int mRoom = 0;
        int mDrawn = 0;
        std::uint32_t mFrame = 0;
        bool mHasFailed = false;
    };
}
