#include <algorithm>
#include <utility>

#include <core/Assert.h>

#include "Device.h"
#include "renderer/BothEyes.h"
#include "renderer/Vulkan.h"

namespace renderer
{
    namespace
    {
        VkImageView makeDensityView(const HeadsetPicture& picture)
        {
            Device& gpu = device();
            CORE_ASSERT(gpu.hasDensity);
            CORE_ASSERT(picture.density != VK_NULL_HANDLE);
            VkImageViewCreateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
            info.image = picture.density;
            info.viewType = picture.pictures > 1 ? VK_IMAGE_VIEW_TYPE_2D_ARRAY : VK_IMAGE_VIEW_TYPE_2D;
            info.format = VK_FORMAT_R8G8_UNORM;
            info.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, (std::uint32_t)picture.pictures };
            VkImageView view = VK_NULL_HANDLE;
            return worked(gpu.vk.createImageView(gpu.device, &info, nullptr, &view), "Couldn't make a view of how finely to draw") ? view : VK_NULL_HANDLE;
        }

        // Pictures for both eyes that never leave the card's chip
        unsigned int makePassing(const TextureShape& size, Format format, int samples)
        {
            Texture texture;
            CORE_ASSERT(size.width > 0 && size.height > 0);
            CORE_ASSERT(samples >= 1);
            texture.shape = { size.width, size.height, format, 1, samples };
            texture.pictures = EYES;
            texture.isPassing = true;
            return addTexture(texture);
        }

        // The depth keeps its number, as other targets have it too
        bool matchSamples(unsigned int depth, int samples)
        {
            Device& gpu = device();
            const TextureShape size = getShape(depth);
            if (size.samples == samples)
            {
                return true;
            }
            const unsigned int made = makePassing(size, Format::DEPTH, samples);
            const unsigned int smooth = samples > 1 ? makePassing(size, Format::RGBA8, samples) : 0;
            Texture* pDepth = findTexture(depth);
            Texture* pMade = findTexture(made);
            if (pDepth == nullptr || pMade == nullptr || (samples > 1 && smooth == 0))
            {
                freeTexture(made);
                freeTexture(smooth);
                return false;
            }
            CORE_ASSERT(made != depth);
            std::swap(*pDepth, *pMade);
            pDepth->smoothColors = smooth;
            freeTexture(made); // Now the old one, and what went with it
            CORE_ASSERT(gpu.textures.contains(depth));
            return true;
        }

        // How headsets want a picture back
        VkImageLayout findHandedOver(const Texture& texture)
        {
            CORE_ASSERT(texture.isBorrowed);
            return texture.shape.format == Format::DEPTH ? VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL : VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        }
    }

    VulkanHandles getVulkan()
    {
        const Device& gpu = device();
        CORE_ASSERT(isOpen());
        return { gpu.instance, gpu.card, gpu.device, gpu.queueFamily };
    }

    bool hasExtension(const char* pName)
    {
        const std::vector<std::string>& extensions = device().extensions;
        CORE_ASSERT(pName != nullptr);
        return std::find(extensions.begin(), extensions.end(), pName) != extensions.end();
    }

    unsigned int adoptPicture(const HeadsetPicture& picture)
    {
        Device& gpu = device();
        if (!CORE_ASSERT(isOpen()) || !CORE_ASSERT(picture.image != VK_NULL_HANDLE && picture.width > 0 && picture.height > 0))
        {
            return 0;
        }
        Texture texture;
        texture.image = picture.image;
        texture.shape = { picture.width, picture.height, picture.format, picture.levels };
        texture.format = toVulkan(picture.format);
        texture.pictures = (std::uint32_t)picture.pictures;
        texture.isBorrowed = true;
        // What both eyes are drawn into is seldom looked at here, so it can stay how headsets want it back
        texture.rest = picture.pictures > 1 ? findHandedOver(texture) : VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        if (!makeViews(texture))
        {
            return 0;
        }
        texture.density = picture.density != VK_NULL_HANDLE && gpu.hasDensity ? makeDensityView(picture) : VK_NULL_HANDLE;
        const unsigned int id = nextId();
        gpu.textures[id] = texture;
        Sampling sampling;
        sampling.grow = Filter::LINEAR;
        sampling.shrink = Filter::LINEAR;
        sampling.wrapX = Wrap::CLAMP;
        sampling.wrapY = Wrap::CLAMP;
        setSampling(id, sampling);
        CORE_ASSERT(id != 0);
        return id;
    }

    VkImageView getDensity(const Texture& texture)
    {
        CORE_ASSERT(texture.density == VK_NULL_HANDLE || texture.isBorrowed);
        return texture.usesDensity ? texture.density : VK_NULL_HANDLE;
    }

    void useDensity(unsigned int id, bool isUsed)
    {
        CORE_ASSERT(isOpen());
        Texture* pTexture = findTexture(id);
        if (CORE_ASSERT(pTexture != nullptr && pTexture->isBorrowed))
        {
            pTexture->usesDensity = isUsed;
        }
    }

    void storeTopFirst(unsigned int id)
    {
        Target* pTarget = findTarget(id);
        if (!CORE_ASSERT(pTarget != nullptr) || !CORE_ASSERT(id != WINDOW) || pTarget->startsAtTop)
        {
            return;
        }
        endPass(); // What's waiting was drawn the other way up
        pTarget->startsAtTop = true;
    }

    void handOver(unsigned int id)
    {
        CORE_ASSERT(isOpen());
        endPass();
        Texture* pTexture = findTexture(id);
        if (!CORE_ASSERT(pTexture != nullptr && pTexture->isBorrowed))
        {
            return;
        }
        const VkImageLayout wanted = findHandedOver(*pTexture);
        if (pTexture->rest != wanted && !pTexture->isBlank)
        {
            moveLayout(draws(), *pTexture, pTexture->rest, wanted);
        }
        pTexture->rest = pTexture->pictures > 1 ? wanted : pTexture->rest;
        pTexture->isBlank = true;
        submit(Wait::NO);
    }

    void waitForCard()
    {
        CORE_ASSERT(isOpen());
        submit(Wait::FOR_CARD);
    }

    bool canDrawBothEyes()
    {
        return isOpen() && device().canDrawBothEyes;
    }

    void placeEyes(const std::array<Matrix, 2>& moves)
    {
        Device& gpu = device();
        CORE_ASSERT(canDrawBothEyes());
        CORE_ASSERT(gpu.eyesVersion > 0);
        gpu.eyeMoves = moves;
        gpu.eyesVersion++;
    }

    unsigned int makeEyeDepth(int width, int height)
    {
        if (!CORE_ASSERT(canDrawBothEyes()) || !CORE_ASSERT(width > 0 && height > 0))
        {
            return 0;
        }
        return makePassing({ width, height }, Format::DEPTH, 1);
    }

    unsigned int wrapEyes(unsigned int texture, unsigned int depth, int samples)
    {
        Device& gpu = device();
        const Texture* pPicture = findTexture(texture);
        if (!CORE_ASSERT(pPicture != nullptr && pPicture->pictures == EYES) || !matchSamples(depth, fitSamples(samples)))
        {
            return 0;
        }
        const Texture* pDepth = findTexture(depth);
        CORE_ASSERT(pDepth != nullptr && pDepth->shape.width == getShape(texture).width);
        const unsigned int id = makeTarget();
        const bool isSmoothed = pDepth->smoothColors != 0;
        Target target;
        target.color = isSmoothed ? pDepth->smoothColors : texture;
        target.resolved = isSmoothed ? texture : 0;
        target.depth = depth;
        target.isForEyes = true;
        target.startsAtTop = true;
        gpu.targets[id] = target;
        CORE_ASSERT(id != 0);
        return id;
    }

    void drawCovering()
    {
        const Draw corners{ Primitive::TRIANGLES, IndexSize::NONE, 0, 3 };
        CORE_ASSERT(isOpen());
        CORE_ASSERT(getState().shader != 0);
        draw({}, corners);
    }

    bool canKeepDepth()
    {
        return isOpen() && device().canKeepDepth;
    }

    unsigned int keepDepth()
    {
        Device& gpu = device();
        Target* pTarget = findTarget(gpu.target);
        if (!CORE_ASSERT(pTarget != nullptr))
        {
            return 0;
        }
        const unsigned int depth = pTarget->depth;
        const Texture* pDepth = findTexture(depth);
        if (!CORE_ASSERT(canKeepDepth()) || !CORE_ASSERT(pDepth != nullptr && pDepth->isPassing && pDepth->pictures == EYES))
        {
            return 0;
        }
        unsigned int kept = pDepth->keptDepth;
        if (kept == 0)
        {
            Texture texture;
            texture.shape = { pDepth->shape.width, pDepth->shape.height, Format::DEPTH };
            texture.pictures = EYES;
            kept = addTexture(texture);
            findTexture(depth)->keptDepth = kept; // Looked up again, as there's one more now
        }
        pTarget->keepsDepth = kept != 0;
        return kept;
    }

    void letShadersRead(unsigned int id)
    {
        CORE_ASSERT(isOpen());
        endPass();
        Texture* pTexture = findTexture(id);
        if (!CORE_ASSERT(pTexture != nullptr && pTexture->isBorrowed && !pTexture->isBlank) || pTexture->rest == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL)
        {
            return;
        }
        moveLayout(draws(), *pTexture, pTexture->rest, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        pTexture->rest = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    }
}
