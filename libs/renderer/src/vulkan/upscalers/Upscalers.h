#pragma once

#include <memory>
#include <span>

#include "../Device.h"
#include "renderer/Upscaler.h"

// What the files of this folder share, and what the rest of the renderer needs of them
namespace renderer
{
    // Those of the card's that any of them could use, or none in a build without them
    [[nodiscard]] std::span<const char* const> getUpscalerExtensions();
    // Before the card is let go of, and once it has nothing left to do
    void stopUpscalers();

    inline constexpr std::uint32_t NVIDIA = 0x10de; // What Vulkan says made the card

    // One view's
    class ViewUpscaler
    {
    public:
        ViewUpscaler() = default;
        virtual ~ViewUpscaler() = default; // Once the card is done with it
        ViewUpscaler(const ViewUpscaler&) = delete;
        ViewUpscaler& operator=(const ViewUpscaler&) = delete;

        struct Pictures
        {
            const Texture& color;
            const Texture& depth;
            const Texture& motion;
            const Texture& output; // Laid out for anything
            // Null unless it cleans up rays
            const Texture* pDiffuse = nullptr;
            const Texture* pMirror = nullptr;
            const Texture* pNormals = nullptr;
            const Texture* pReflected = nullptr;
        };
        [[nodiscard]] virtual bool run(VkCommandBuffer commands, const Pictures& pictures, const UpscalerInput& input) = 0;
    };

    // What its maker built. Everything but stop() is called in the background, one thing at a time.
    class UpscalerMaker
    {
    public:
        UpscalerMaker() = default;
        virtual ~UpscalerMaker() = default;
        UpscalerMaker(const UpscalerMaker&) = delete;
        UpscalerMaker& operator=(const UpscalerMaker&) = delete;

        // False when it's not here, or the card won't do
        [[nodiscard]] virtual bool start() = 0;
        [[nodiscard]] virtual std::unique_ptr<ViewUpscaler> make(const UpscalerShape& shape) = 0;
        virtual void stop() = 0;
        [[nodiscard]] virtual const char* getName() const = 0;
        // Once it has started
        [[nodiscard]] virtual bool canCleanRays() const { return false; }
    };
    [[nodiscard]] std::unique_ptr<UpscalerMaker> makeDlss();
    [[nodiscard]] std::unique_ptr<UpscalerMaker> makeXess();
    [[nodiscard]] std::unique_ptr<UpscalerMaker> makeFsr();
}
