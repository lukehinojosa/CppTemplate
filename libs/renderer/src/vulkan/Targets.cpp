#include <algorithm>
#include <cstring>

#include <SDL3/SDL_video.h>

#include <core/Assert.h>

#include "Device.h"

namespace renderer
{
    namespace
    {
        constexpr std::size_t BYTES_PER_PIXEL = 4;
        constexpr int MARGIN = 8; // Kept around the part of a headset's picture that's in use, as it blends into what's outside

        // A pass that's about to be drawn, and everything it draws into
        struct OpenPass
        {
            PassKind kind;
            PassPictures pictures;
            VkRect2D area{};
            std::array<VkClearValue, 2> clears{}; // Of the colour and the depth, in that order, without one that isn't there
        };

        Start chooseStart(const Texture& texture, bool isCleared)
        {
            CORE_ASSERT(texture.image != VK_NULL_HANDLE);
            if (isCleared || texture.isBlank)
            {
                return Start::CLEAR;
            }
            if (texture.isPassing)
            {
                warn("Something interrupted drawing for the headset, and what came before it is lost");
                return Start::CLEAR;
            }
            return Start::KEEP;
        }

        void noteDrawn(Texture& texture, End end)
        {
            CORE_ASSERT(texture.image != VK_NULL_HANDLE);
            texture.isBlank = end == End::FORGET;
            texture.lastUse = device().batch;
            texture.lastDrawn = device().batch;
        }

        // Smooths the colours as the pass ends. Some phones leave out a pass that only does that.
        bool addSmoothing(Target& target, OpenPass& pass)
        {
            const TextureShape shape = getShape(target.color);
            CORE_ASSERT(shape.samples > 1);
            CORE_ASSERT(pass.pictures.color != VK_NULL_HANDLE);
            if (target.resolved == 0)
            {
                target.resolved = makeTexture({ shape.width, shape.height, shape.format });
            }
            Texture* pResolved = findTexture(target.resolved);
            if (pResolved == nullptr)
            {
                return false;
            }
            pass.pictures.resolved = pResolved->drawn;
            pass.pictures.density = getDensity(*pResolved);
            pass.kind.resolvedRest = pResolved->rest;
            noteDrawn(*pResolved, End::KEEP);
            return true;
        }

        bool addColor(Target& target, OpenPass& pass)
        {
            Texture* pColor = findTexture(target.color);
            if (pColor == nullptr)
            {
                return true;
            }
            const Color& color = target.clearColor;
            CORE_ASSERT(pass.pictures.color == VK_NULL_HANDLE);
            CORE_ASSERT(pColor->drawn != VK_NULL_HANDLE);
            pass.pictures.color = pColor->drawn;
            pass.pictures.density = getDensity(*pColor);
            pass.kind.colorRest = pColor->rest;
            pass.kind.colorStart = chooseStart(*pColor, target.clearsColor);
            pass.kind.colorEnd = pColor->isPassing ? End::FORGET : End::KEEP;
            if (target.clearsColor)
            {
                pass.clears[0].color = { { color[0], color[1], color[2], color[3] } };
            }
            noteDrawn(*pColor, pass.kind.colorEnd);
            return pColor->shape.samples == 1 || addSmoothing(target, pass);
        }

        void addDepth(const Target& target, OpenPass& pass)
        {
            Texture* pDepth = findTexture(target.depth);
            if (pDepth == nullptr)
            {
                return;
            }
            CORE_ASSERT(pass.pictures.depth == VK_NULL_HANDLE);
            CORE_ASSERT(pDepth->drawn != VK_NULL_HANDLE);
            pass.pictures.depth = pDepth->drawn;
            pass.kind.depthRest = pDepth->rest;
            pass.kind.depthStart = chooseStart(*pDepth, target.clearsDepth);
            pass.kind.depthEnd = pDepth->isPassing || target.forgetsDepth ? End::FORGET : End::KEEP;
            pass.clears[pass.pictures.color != VK_NULL_HANDLE ? 1 : 0].depthStencil = { FURTHEST, 0 };
            noteDrawn(*pDepth, pass.kind.depthEnd);
            Texture* pKept = target.keepsDepth ? findTexture(pDepth->keptDepth) : nullptr;
            if (pKept == nullptr)
            {
                return;
            }
            // Without smoothing, it's drawn there in the first place
            const bool isSmoothed = pDepth->shape.samples > 1;
            (isSmoothed ? pass.pictures.keptDepth : pass.pictures.depth) = pKept->drawn;
            pass.kind.depthRest = isSmoothed ? pass.kind.depthRest : pKept->rest;
            pass.kind.depthEnd = isSmoothed ? pass.kind.depthEnd : End::KEEP;
            pass.kind.keepsDepth = isSmoothed;
            noteDrawn(*pKept, End::KEEP);
        }

        // Headsets' pictures can be larger than what's in use of them, and the rest needn't be gone over
        void narrowArea(const Target& target, OpenPass& pass)
        {
            const std::vector<Call>& calls = device().calls;
            CORE_ASSERT(pass.pictures.width > 0);
            CORE_ASSERT(pass.pictures.height > 0);
            pass.area.extent = { pass.pictures.width, pass.pictures.height };
            if (!target.startsAtTop || calls.empty())
            {
                return;
            }
            const int width = (int)pass.pictures.width;
            const int height = (int)pass.pictures.height;
            int left = width;
            int low = height;
            int right = 0;
            int high = 0;
            for (const Call& call : calls)
            {
                if (call.times != VK_NULL_HANDLE)
                {
                    continue;
                }
                const Region& view = call.viewport;
                left = std::min(left, view.x - MARGIN);
                low = std::min(low, view.y - MARGIN);
                right = std::max(right, view.x + view.width + MARGIN);
                high = std::max(high, view.y + view.height + MARGIN);
            }
            left = std::clamp(left, 0, width - 1);
            low = std::clamp(low, 0, height - 1);
            right = std::clamp(right, left + 1, width);
            high = std::clamp(high, low + 1, height);
            pass.area = { { left, height - high }, { (std::uint32_t)(right - left), (std::uint32_t)(high - low) } };
        }

        // Draws what's waiting, in a pass of its own
        bool drawPass(VkCommandBuffer commands, const OpenPass& pass)
        {
            Device& gpu = device();
            VkRenderPassBeginInfo info{};
            info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
            info.renderPass = findPass(pass.kind);
            if (info.renderPass == VK_NULL_HANDLE || commands == VK_NULL_HANDLE)
            {
                return false;
            }
            info.framebuffer = findFramebuffer(pass.pictures, info.renderPass);
            if (info.framebuffer == VK_NULL_HANDLE)
            {
                return false;
            }
            CORE_ASSERT(pass.area.extent.width > 0);
            CORE_ASSERT(pass.area.extent.height > 0);
            info.renderArea = pass.area;
            info.clearValueCount = (std::uint32_t)pass.clears.size();
            info.pClearValues = pass.clears.data();
            gpu.vk.cmdBeginRenderPass(commands, &info, VK_SUBPASS_CONTENTS_INLINE);
            drawCalls(commands, pass.kind.target, (int)pass.pictures.height);
            gpu.vk.cmdEndRenderPass(commands);
            return true;
        }

        void drawTarget(unsigned int id)
        {
            Device& gpu = device();
            Target* pTarget = findTarget(id);
            if (!CORE_ASSERT(pTarget != nullptr))
            {
                return;
            }
            const TextureShape shape = getShape(pTarget->color != 0 ? pTarget->color : pTarget->depth);
            OpenPass pass;
            CORE_ASSERT(shape.width >= 0 && shape.height >= 0);
            pass.pictures.width = (std::uint32_t)shape.width;
            pass.pictures.height = (std::uint32_t)shape.height;
            if (shape.width > 0)
            {
                pass.kind.target = describeTarget(*pTarget);
                const bool isWhole = addColor(*pTarget, pass);
                addDepth(*pTarget, pass);
                narrowArea(*pTarget, pass);
                if (!isWhole || !drawPass(draws(), pass))
                {
                    warn("Couldn't draw to a target");
                }
            }
            gpu.hasDrawnEyes = gpu.hasDrawnEyes || pTarget->isForEyes;
            pTarget->clearsColor = false;
            pTarget->clearsDepth = false;
            pTarget->forgetsDepth = false;
            pTarget->keepsDepth = false;
            gpu.calls.clear();
        }
    }

    // Follows the window's size, once a frame. Like OpenGL's, its picture is lost when that changes.
    void fitWindowTarget()
    {
        Device& gpu = device();
        Target& window = gpu.targets[WINDOW];
        int width = 0;
        int height = 0;
        if (gpu.isWindowChecked || !SDL_GetWindowSizeInPixels(gpu.pWindow, &width, &height))
        {
            return;
        }
        gpu.isWindowChecked = true;
        const TextureShape now = getShape(window.color);
        if (width <= 0 || height <= 0 || (now.width == width && now.height == height))
        {
            return;
        }
        gpu.isWindowResized = true;
        for (unsigned int* pTexture : { &window.color, &window.depth, &window.resolved })
        {
            const unsigned int old = *pTexture;
            *pTexture = 0;
            freeTexture(old);
        }
        window.color = makeTexture({ width, height, Format::RGBA8, 1, gpu.samples });
        window.depth = makeTexture({ width, height, Format::DEPTH, 1, gpu.samples });
        CORE_ASSERT(window.color != 0);
        CORE_ASSERT(window.depth != 0);
    }

    TargetKind describeTarget(const Target& target)
    {
        const Texture* pColor = findTexture(target.color);
        const Texture* pDepth = findTexture(target.depth);
        const Texture* pResolved = findTexture(target.resolved);
        TargetKind kind;
        CORE_ASSERT(pColor != nullptr || pDepth != nullptr);
        if (pDepth != nullptr)
        {
            kind.depthFormat = (std::uint32_t)pDepth->format;
            kind.samples = (std::uint8_t)pDepth->shape.samples;
            kind.pictures = (std::uint8_t)pDepth->pictures;
        }
        if (pColor != nullptr)
        {
            kind.colorFormat = (std::uint32_t)pColor->format;
            kind.samples = (std::uint8_t)pColor->shape.samples;
            kind.pictures = (std::uint8_t)pColor->pictures;
            kind.hasDensity = getDensity(*pColor) != VK_NULL_HANDLE;
        }
        if (pResolved != nullptr && getDensity(*pResolved) != VK_NULL_HANDLE)
        {
            kind.hasDensity = 1;
        }
        kind.isRightWayUp = target.startsAtTop;
        CORE_ASSERT(kind.samples >= 1);
        return kind;
    }

    Target* findTarget(unsigned int id)
    {
        std::unordered_map<unsigned int, Target>& targets = device().targets;
        const auto it = targets.find(id);
        return it == targets.end() ? nullptr : &it->second;
    }

    unsigned int makeTarget()
    {
        if (!CORE_ASSERT(isOpen()))
        {
            return 0;
        }
        const unsigned int id = nextId();
        CORE_ASSERT(id != WINDOW);
        device().targets[id] = {};
        return id;
    }

    void freeTarget(unsigned int target)
    {
        const Target* pTarget = target != WINDOW ? findTarget(target) : nullptr;
        if (pTarget == nullptr)
        {
            return;
        }
        CORE_ASSERT(isOpen());
        CORE_ASSERT(target <= device().lastId);
        if (device().target == target)
        {
            useTarget(WINDOW);
        }
        if (!pTarget->isForEyes)
        {
            freeTexture(pTarget->resolved);
        }
        device().targets.erase(target);
    }

    void attachColor(unsigned int target, unsigned int texture)
    {
        Target* pTarget = findTarget(target);
        if (pTarget == nullptr || !CORE_ASSERT(target != WINDOW))
        {
            return;
        }
        CORE_ASSERT(!pTarget->isForEyes);
        endPass();
        freeTexture(pTarget->resolved);
        pTarget->resolved = 0;
        pTarget->color = texture;
    }

    void attachDepth(unsigned int target, unsigned int texture)
    {
        Target* pTarget = findTarget(target);
        if (pTarget == nullptr || !CORE_ASSERT(target != WINDOW))
        {
            return;
        }
        endPass();
        pTarget->depth = texture;
    }

    unsigned int getDepth(unsigned int target)
    {
        const Target* pTarget = findTarget(target);
        return pTarget != nullptr ? pTarget->depth : 0;
    }

    bool isComplete(unsigned int target)
    {
        const Target* pTarget = findTarget(target);
        if (pTarget == nullptr)
        {
            return false;
        }
        const Texture* pColor = findTexture(pTarget->color);
        const Texture* pDepth = findTexture(pTarget->depth);
        if (pColor == nullptr || pDepth == nullptr)
        {
            return pColor != nullptr || pDepth != nullptr;
        }
        return pColor->shape.samples == pDepth->shape.samples;
    }

    void useTarget(unsigned int target)
    {
        Device& gpu = device();
        target = target == WINDOW ? gpu.windowStandIn : target;
        if (gpu.target == target || !CORE_ASSERT(findTarget(target) != nullptr))
        {
            return;
        }
        endPass();
        gpu.target = target;
    }

    void setWindowStandIn(unsigned int target)
    {
        Device& gpu = device();
        if (!CORE_ASSERT(findTarget(target) != nullptr))
        {
            return;
        }
        const bool isInUse = gpu.target == gpu.windowStandIn;
        gpu.windowStandIn = target;
        if (isInUse)
        {
            useTarget(target);
        }
        CORE_ASSERT(gpu.windowStandIn == target);
    }

    unsigned int getTarget()
    {
        return device().target;
    }

    void clear(const Color& color)
    {
        Target* pTarget = findTarget(device().target);
        if (!CORE_ASSERT(pTarget != nullptr))
        {
            return;
        }
        endPass();
        pTarget->clearsColor = true;
        // Depth that's protected from being drawn over is protected from this too
        pTarget->clearsDepth = pTarget->clearsDepth || getState().writesDepth;
        pTarget->clearColor = color;
    }

    void endPass()
    {
        Device& gpu = device();
        const Target* pTarget = findTarget(gpu.target);
        // The window's clear can wait longer, as nothing reads the window without resolve()
        const bool isClearWaiting = gpu.target != WINDOW && pTarget != nullptr && pTarget->clearsColor;
        if (gpu.device != VK_NULL_HANDLE && (!gpu.calls.empty() || isClearWaiting))
        {
            drawTarget(gpu.target);
        }
        CORE_ASSERT(gpu.calls.empty());
    }

    unsigned int resolve(unsigned int target)
    {
        if (target == WINDOW)
        {
            fitWindowTarget();
        }
        const Target* pTarget = findTarget(target);
        if (pTarget == nullptr || findTexture(pTarget->color) == nullptr)
        {
            return 0;
        }
        endPass();
        const bool isSmoothed = getShape(pTarget->color).samples > 1;
        if (pTarget->clearsColor || (isSmoothed && pTarget->resolved == 0))
        {
            drawTarget(target);
        }
        CORE_ASSERT(!pTarget->clearsColor);
        CORE_ASSERT(!isSmoothed || pTarget->resolved != 0);
        return isSmoothed ? pTarget->resolved : pTarget->color;
    }

    bool drawToScreen(VkCommandBuffer commands)
    {
        Device& gpu = device();
        Target* pWindow = findTarget(WINDOW);
        Texture* pColor = pWindow != nullptr ? findTexture(pWindow->color) : nullptr;
        Texture* pDepth = pWindow != nullptr ? findTexture(pWindow->depth) : nullptr;
        const Screen& screen = gpu.screen;
        const bool isWhole = gpu.target == WINDOW && !gpu.calls.empty() && pColor != nullptr && pDepth != nullptr && pWindow->clearsColor && pWindow->clearsDepth;
        if (!isWhole || pColor->shape.width != (int)screen.size.width || pColor->shape.height != (int)screen.size.height)
        {
            return false;
        }
        CORE_ASSERT(commands != VK_NULL_HANDLE);
        CORE_ASSERT(screen.current < screen.views.size());
        OpenPass pass;
        pass.kind.target = describeTarget(*pWindow);
        pass.kind.target.colorFormat = (std::uint32_t)screen.format;
        pass.kind.target.isRightWayUp = 1;
        pass.pictures.width = screen.size.width;
        pass.pictures.height = screen.size.height;
        const bool isSmoothed = pColor->shape.samples > 1;
        if (isSmoothed && pColor->format != screen.format)
        {
            return false;
        }
        const Color& color = pWindow->clearColor;
        pass.clears[0].color = { { color[0], color[1], color[2], color[3] } };
        pass.clears[1].depthStencil = { FURTHEST, 0 };
        // None of it is kept but what's shown, as with OpenGL once a frame has been shown
        pass.kind.colorStart = Start::CLEAR;
        pass.kind.colorEnd = isSmoothed ? End::FORGET : End::KEEP;
        pass.kind.depthStart = Start::CLEAR;
        pass.kind.depthRest = pDepth->rest;
        pass.kind.colorRest = isSmoothed ? pColor->rest : VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
        pass.kind.resolvedRest = isSmoothed ? VK_IMAGE_LAYOUT_PRESENT_SRC_KHR : pass.kind.resolvedRest;
        pass.pictures.color = isSmoothed ? pColor->drawn : screen.views[screen.current];
        pass.pictures.resolved = isSmoothed ? screen.views[screen.current] : VK_NULL_HANDLE;
        pass.pictures.depth = pDepth->drawn;
        narrowArea(*pWindow, pass);
        if (!drawPass(commands, pass))
        {
            return false;
        }
        noteDrawn(*pColor, End::FORGET);
        noteDrawn(*pDepth, End::FORGET);
        pWindow->clearsColor = false;
        pWindow->clearsDepth = false;
        gpu.calls.clear();
        return true;
    }

    void copyTarget(unsigned int from, unsigned int to, const Region& place)
    {
        Device& gpu = device();
        CORE_ASSERT(from != to);
        CORE_ASSERT(place.width > 0 && place.height > 0);
        const Target* pFrom = findTarget(from);
        const Target* pTo = findTarget(to);
        const bool startsAtTop = pFrom != nullptr && pFrom->startsAtTop;
        const Texture* pSource = findTexture(resolve(from));
        if (pTo != nullptr && pTo->clearsColor)
        {
            drawTarget(to);
        }
        Texture* pTarget = pTo != nullptr ? findTexture(pTo->color) : nullptr;
        VkCommandBuffer commands = draws();
        if (pSource == nullptr || pTarget == nullptr || commands == VK_NULL_HANDLE || !CORE_ASSERT(pTarget->shape.samples == 1))
        {
            return;
        }
        VkImageCopy copy{};
        copy.srcSubresource = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 };
        copy.dstSubresource = copy.srcSubresource;
        copy.srcOffset.y = startsAtTop ? pSource->shape.height - place.height : 0;
        copy.dstOffset = { place.x, place.y, 0 };
        copy.extent = { (std::uint32_t)place.width, (std::uint32_t)place.height, 1 };
        moveLayout(commands, *pSource, pSource->rest, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        moveLayout(commands, *pTarget, pTarget->isBlank ? VK_IMAGE_LAYOUT_UNDEFINED : pTarget->rest, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        gpu.vk.cmdCopyImage(commands, pSource->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, pTarget->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &copy);
        moveLayout(commands, *pSource, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, pSource->rest);
        moveLayout(commands, *pTarget, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, pTarget->rest);
        noteDrawn(*pTarget, End::KEEP);
    }

    bool copyDepth(unsigned int from, unsigned int to, std::span<const DepthPart> parts)
    {
        Device& gpu = device();
        CORE_ASSERT(from != to);
        CORE_ASSERT(!parts.empty());
        endPass();
        const Texture* pSource = findTexture(from);
        Texture* pTarget = findTexture(to);
        VkCommandBuffer commands = draws();
        if (pSource == nullptr || pTarget == nullptr || commands == VK_NULL_HANDLE || !CORE_ASSERT(pSource->format == pTarget->format))
        {
            return false;
        }
        std::vector<VkImageCopy> copies(parts.size());
        std::transform(parts.begin(), parts.end(), copies.begin(), [](const DepthPart& part)
        {
            VkImageCopy copy{};
            copy.srcSubresource = { VK_IMAGE_ASPECT_DEPTH_BIT, 0, 0, 1 };
            copy.dstSubresource = copy.srcSubresource;
            copy.srcOffset = { part.from.x, part.from.y, 0 };
            copy.dstOffset = { part.x, part.y, 0 };
            copy.extent = { (std::uint32_t)part.from.width, (std::uint32_t)part.from.height, 1 };
            return copy;
        });
        moveLayout(commands, *pSource, pSource->rest, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        moveLayout(commands, *pTarget, pTarget->isBlank ? VK_IMAGE_LAYOUT_UNDEFINED : pTarget->rest, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        gpu.vk.cmdCopyImage(commands, pSource->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, pTarget->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                            (std::uint32_t)copies.size(), copies.data());
        moveLayout(commands, *pSource, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, pSource->rest);
        moveLayout(commands, *pTarget, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, pTarget->rest);
        noteDrawn(*pTarget, End::KEEP);
        return true;
    }

    bool readTarget(int width, int height, unsigned char* pPixels)
    {
        if (!CORE_ASSERT(width > 0 && height > 0) || !CORE_ASSERT(pPixels != nullptr))
        {
            return false;
        }
        const unsigned int picture = resolve(getTarget());
        const TextureShape shape = getShape(picture);
        const std::size_t wholeRow = (std::size_t)shape.width * BYTES_PER_PIXEL;
        const std::size_t row = (std::size_t)width * BYTES_PER_PIXEL;
        std::vector<unsigned char> whole(wholeRow * (std::size_t)shape.height);
        std::fill_n(pPixels, row * (std::size_t)height, (unsigned char)0);
        if ((shape.format != Format::RGBA8 && shape.format != Format::SRGB8) || !readTexture(picture, whole.data()))
        {
            return false;
        }
        for (std::size_t y = 0; y < (std::size_t)std::min(height, shape.height); y++)
        {
            std::memcpy(pPixels + y * row, whole.data() + y * wholeRow, std::min(row, wholeRow));
        }
        return true;
    }
}
