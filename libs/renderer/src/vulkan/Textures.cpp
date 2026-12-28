#include <algorithm>
#include <bit>
#include <cstring>

#include <core/Assert.h>

#include "Device.h"

namespace renderer
{
    namespace
    {
        constexpr std::size_t MOST_SAMPLERS = 1000; // More means something makes new ones every frame
        constexpr std::size_t SMALLEST_ALIGNMENT = 16; // Of pixels on their way to the card, for any format
        constexpr std::uint32_t FACES = 6;

        bool isCompressed(Format format)
        {
            return format == Format::BC1 || format == Format::BC2 || format == Format::BC3;
        }

        std::uint32_t countLayers(const Texture& texture)
        {
            return texture.shape.isCube ? FACES : texture.pictures;
        }

        VkImageAspectFlags getAspect(const Texture& texture)
        {
            return texture.shape.format == Format::DEPTH ? VK_IMAGE_ASPECT_DEPTH_BIT : VK_IMAGE_ASPECT_COLOR_BIT;
        }

        VkImageUsageFlags chooseUsage(const Texture& texture)
        {
            CORE_ASSERT(texture.shape.samples > 0);
            CORE_ASSERT(!texture.isPassing || !isCompressed(texture.shape.format));
            const bool isDepth = texture.shape.format == Format::DEPTH;
            const VkImageUsageFlags drawn = isDepth ? VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT : VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
            if (texture.isPassing)
            {
                return drawn | VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT;
            }
            if (texture.shape.samples > 1)
            {
                return drawn;
            }
            const VkImageUsageFlags read = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
            const VkImageUsageFlags written = texture.shape.isWritten ? VK_IMAGE_USAGE_STORAGE_BIT : 0;
            return isCompressed(texture.shape.format) ? read : read | drawn | written;
        }

        VkImageLayout chooseRest(const Texture& texture)
        {
            if (texture.shape.samples == 1 && !texture.isPassing)
            {
                return VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
            }
            return texture.shape.format == Format::DEPTH ? VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL : VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        }

        bool makeImage(Texture& texture)
        {
            Device& gpu = device();
            const TextureShape& shape = texture.shape;
            CORE_ASSERT(shape.width > 0 && shape.height > 0 && shape.levels >= 1);
            CORE_ASSERT(!shape.isCube || shape.width == shape.height);
            VkImageCreateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
            info.flags = shape.isCube ? VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT : 0;
            info.imageType = VK_IMAGE_TYPE_2D;
            info.format = texture.format;
            info.extent = { (std::uint32_t)shape.width, (std::uint32_t)shape.height, 1 };
            info.mipLevels = (std::uint32_t)shape.levels;
            info.arrayLayers = countLayers(texture);
            info.samples = toSampleCount(shape.samples);
            info.tiling = VK_IMAGE_TILING_OPTIMAL;
            info.usage = chooseUsage(texture);
            VkImageFormatProperties limits{};
            const VkResult possible =
                gpu.vk.getPhysicalDeviceImageFormatProperties(gpu.card, info.format, info.imageType, info.tiling, info.usage, info.flags, &limits);
            if (possible != VK_SUCCESS || info.extent.width > limits.maxExtent.width || info.extent.height > limits.maxExtent.height)
            {
                warn("The graphics card can't have a texture of this kind or size");
                return false;
            }
            if (!worked(gpu.vk.createImage(gpu.device, &info, nullptr, &texture.image), "Couldn't make a texture"))
            {
                return false;
            }
            VkMemoryRequirements needs{};
            gpu.vk.getImageMemoryRequirements(gpu.device, texture.image, &needs);
            if (!allocate(needs, texture.isPassing ? MemoryUse::PASSING : MemoryUse::CARD, MemoryKind::PICTURE, texture.memory) ||
                !worked(gpu.vk.bindImageMemory(gpu.device, texture.image, getMemory(texture.memory), texture.memory.offset), "Couldn't give a texture its memory"))
            {
                gpu.vk.destroyImage(gpu.device, texture.image, nullptr);
                texture.image = VK_NULL_HANDLE;
                return false;
            }
            return true;
        }

        // The picture of one level in every layer, and all of it for a level below 0
        VkImageSubresourceRange getRange(const Texture& texture, int level = -1)
        {
            CORE_ASSERT(level < texture.shape.levels);
            const std::uint32_t first = level < 0 ? 0 : (std::uint32_t)level;
            return { getAspect(texture), first, level < 0 ? (std::uint32_t)texture.shape.levels : 1, 0, countLayers(texture) };
        }

        // What may have used a picture that's laid out like this, or is about to
        struct LayoutUse
        {
            VkPipelineStageFlags stages;
            VkAccessFlags access;
        };

        LayoutUse describeUse(VkImageLayout layout)
        {
            switch (layout)
            {
            case VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL:
                return { VK_PIPELINE_STAGE_TRANSFER_BIT, VK_ACCESS_TRANSFER_READ_BIT };
            case VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL:
                return { VK_PIPELINE_STAGE_TRANSFER_BIT, VK_ACCESS_TRANSFER_WRITE_BIT };
            case VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL:
                return { VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, VK_ACCESS_SHADER_READ_BIT };
            case VK_IMAGE_LAYOUT_GENERAL: // Only while a compute shader writes to it
                return { VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_SHADER_WRITE_BIT };
            case VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL:
                return { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT };
            case VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL:
                return { VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT,
                         VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT };
            default:
                return { VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, 0 };
            }
        }

        enum class Contents
        {
            KEEP,
            FORGET
        };

        void moveRange(VkCommandBuffer commands, VkImage image, const VkImageSubresourceRange& range, VkImageLayout from, VkImageLayout to,
                       Contents contents = Contents::KEEP)
        {
            const LayoutUse before = describeUse(from);
            const LayoutUse after = describeUse(to);
            CORE_ASSERT(commands != VK_NULL_HANDLE);
            CORE_ASSERT(image != VK_NULL_HANDLE);
            VkImageMemoryBarrier barrier{};
            barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
            barrier.srcAccessMask = before.access;
            barrier.dstAccessMask = after.access;
            barrier.oldLayout = contents == Contents::KEEP ? from : VK_IMAGE_LAYOUT_UNDEFINED;
            barrier.newLayout = to;
            barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            barrier.image = image;
            barrier.subresourceRange = range;
            device().vk.cmdPipelineBarrier(commands, before.stages, after.stages, 0, 0, nullptr, 0, nullptr, 1, &barrier);
        }

        VkSamplerAddressMode toVulkan(Wrap wrap)
        {
            return wrap == Wrap::REPEAT ? VK_SAMPLER_ADDRESS_MODE_REPEAT : wrap == Wrap::MIRROR ? VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT : VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        }

        VkFilter toVulkan(Filter filter)
        {
            return filter == Filter::LINEAR ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
        }

        // The same part of every level from one texture to another that has at least as many
        void copyLevels(VkCommandBuffer commands, const Texture& from, const Texture& to)
        {
            const std::uint32_t layers = countLayers(from);
            CORE_ASSERT(from.shape.levels <= to.shape.levels);
            CORE_ASSERT(layers == countLayers(to));
            for (int level = 0; level < from.shape.levels; level++)
            {
                VkImageCopy copy{};
                copy.srcSubresource = { getAspect(from), (std::uint32_t)level, 0, layers };
                copy.dstSubresource = copy.srcSubresource;
                copy.extent = { (std::uint32_t)std::max(from.shape.width >> level, 1), (std::uint32_t)std::max(from.shape.height >> level, 1), 1 };
                device().vk.cmdCopyImage(commands, from.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, to.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &copy);
            }
        }

        // Swaps in a new picture with the same in it, and room for this many levels
        bool renew(Texture& texture, int levels, VkCommandBuffer commands)
        {
            Texture renewed = texture;
            renewed.shape.levels = levels;
            renewed.image = VK_NULL_HANDLE;
            renewed.memory = {};
            renewed.whole = VK_NULL_HANDLE;
            renewed.drawn = VK_NULL_HANDLE;
            CORE_ASSERT(!texture.isBorrowed && !texture.isPassing);
            if (commands == VK_NULL_HANDLE || !makeImage(renewed) || !makeViews(renewed))
            {
                return false;
            }
            moveLayout(commands, texture, texture.rest, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
            moveLayout(commands, renewed, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
            copyLevels(commands, texture, renewed);
            moveLayout(commands, texture, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, texture.rest);
            moveLayout(commands, renewed, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, renewed.rest);
            release(texture);
            texture = renewed;
            return true;
        }

        // Makes each level from the one before
        void fillLevels(const Texture& texture, VkCommandBuffer commands)
        {
            const Functions& vk = device().vk;
            int width = texture.shape.width;
            int height = texture.shape.height;
            CORE_ASSERT(texture.shape.levels > 1);
            CORE_ASSERT(commands != VK_NULL_HANDLE);
            moveRange(commands, texture.image, getRange(texture, 0), texture.rest, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
            for (int level = 1; level < texture.shape.levels; level++)
            {
                const int smallWidth = std::max(width / 2, 1);
                const int smallHeight = std::max(height / 2, 1);
                VkImageBlit blit{};
                blit.srcSubresource = { getAspect(texture), (std::uint32_t)level - 1, 0, countLayers(texture) };
                blit.srcOffsets[1] = { width, height, 1 };
                blit.dstSubresource = { getAspect(texture), (std::uint32_t)level, 0, countLayers(texture) };
                blit.dstOffsets[1] = { smallWidth, smallHeight, 1 };
                moveRange(commands, texture.image, getRange(texture, level), texture.rest, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, Contents::FORGET);
                vk.cmdBlitImage(commands, texture.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, texture.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &blit,
                                VK_FILTER_LINEAR);
                moveRange(commands, texture.image, getRange(texture, level), VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
                width = smallWidth;
                height = smallHeight;
            }
            moveLayout(commands, texture, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, texture.rest);
        }

        bool isInside(const Region& region, const TextureShape& shape)
        {
            if (!CORE_ASSERT(region.level >= 0 && region.level < shape.levels))
            {
                return false;
            }
            CORE_ASSERT(region.face >= 0 && region.face < (shape.isCube ? (int)FACES : 1));
            return region.x >= 0 && region.x + region.width <= std::max(shape.width >> region.level, 1) && region.y >= 0 &&
                   region.y + region.height <= std::max(shape.height >> region.level, 1);
        }

        VkBufferImageCopy describeCopy(const Texture& texture, const Region& region, std::size_t offset)
        {
            VkBufferImageCopy copy{};
            CORE_ASSERT(region.width > 0 && region.height > 0);
            CORE_ASSERT(offset % 4 == 0);
            copy.bufferOffset = offset;
            copy.imageSubresource = { getAspect(texture), (std::uint32_t)region.level, (std::uint32_t)region.face, 1 };
            copy.imageOffset = { region.x, region.y, 0 };
            copy.imageExtent = { (std::uint32_t)region.width, (std::uint32_t)region.height, 1 };
            return copy;
        }

        // Into memory we can read once the card is done with this batch
        bool copyOut(const Texture& texture, VkBuffer to)
        {
            Device& gpu = device();
            endPass();
            VkCommandBuffer commands = draws();
            if (commands == VK_NULL_HANDLE || !CORE_ASSERT(texture.shape.samples == 1) || !CORE_ASSERT(to != VK_NULL_HANDLE))
            {
                return false;
            }
            const VkBufferImageCopy copy = describeCopy(texture, { 0, 0, texture.shape.width, texture.shape.height }, 0);
            const VkMemoryBarrier barrier{ VK_STRUCTURE_TYPE_MEMORY_BARRIER, nullptr, VK_ACCESS_TRANSFER_WRITE_BIT, VK_ACCESS_HOST_READ_BIT };
            moveLayout(commands, texture, texture.rest, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
            gpu.vk.cmdCopyImageToBuffer(commands, texture.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, to, 1, &copy);
            moveLayout(commands, texture, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, texture.rest);
            gpu.vk.cmdPipelineBarrier(commands, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_HOST_BIT, 0, 1, &barrier, 0, nullptr, 0, nullptr);
            return true;
        }
    }

    Texture* findTexture(unsigned int id)
    {
        std::unordered_map<unsigned int, Texture>& textures = device().textures;
        const auto it = textures.find(id);
        return it == textures.end() ? nullptr : &it->second;
    }

    VkFormat toVulkan(Format format)
    {
        switch (format)
        {
        case Format::RGBA8:
        case Format::SRGB8: // The colours are ready for the screen already, so the card needn't know
            return VK_FORMAT_R8G8B8A8_UNORM;
        case Format::R16F:
            return VK_FORMAT_R16_SFLOAT;
        case Format::RGBA16F:
            return VK_FORMAT_R16G16B16A16_SFLOAT;
        case Format::R32F:
            return VK_FORMAT_R32_SFLOAT;
        case Format::RGBA32F:
            return VK_FORMAT_R32G32B32A32_SFLOAT;
        case Format::BC1:
            return VK_FORMAT_BC1_RGBA_UNORM_BLOCK;
        case Format::BC2:
            return VK_FORMAT_BC2_UNORM_BLOCK;
        case Format::BC3:
            return VK_FORMAT_BC3_UNORM_BLOCK;
        case Format::DEPTH:
            break;
        }
        return VK_FORMAT_D32_SFLOAT;
    }

    VkSampleCountFlagBits toSampleCount(int samples)
    {
        return samples >= 8 ? VK_SAMPLE_COUNT_8_BIT : samples >= 4 ? VK_SAMPLE_COUNT_4_BIT : samples >= 2 ? VK_SAMPLE_COUNT_2_BIT : VK_SAMPLE_COUNT_1_BIT;
    }

    // As many as the card can do, up to what was asked
    int fitSamples(int samples)
    {
        const VkPhysicalDeviceLimits& limits = device().properties.limits;
        const VkSampleCountFlags possible = limits.framebufferColorSampleCounts & limits.framebufferDepthSampleCounts;
        CORE_ASSERT(samples >= 1);
        int count = samples >= 8 ? 8 : samples >= 4 ? 4 : samples >= 2 ? 2 : 1;
        // Bounded: halves down to 1
        while (count > 1 && (possible & toSampleCount(count)) == 0)
        {
            count /= 2;
        }
        return count;
    }

    std::size_t getNumBytes(Format format, int width, int height)
    {
        CORE_ASSERT(width > 0 && height > 0);
        const std::size_t pixels = (std::size_t)width * (std::size_t)height;
        const std::size_t blocks = ((std::size_t)width + 3) / 4 * (((std::size_t)height + 3) / 4);
        switch (format)
        {
        case Format::R16F:
            return pixels * 2;
        case Format::RGBA16F:
            return pixels * 8;
        case Format::RGBA32F:
            return pixels * 16;
        case Format::BC1:
            return blocks * 8;
        case Format::BC2:
        case Format::BC3:
            return blocks * 16;
        default:
            return pixels * 4;
        }
    }

    void moveLayout(VkCommandBuffer commands, const Texture& texture, VkImageLayout from, VkImageLayout to)
    {
        moveRange(commands, texture.image, getRange(texture), from, to);
    }

    bool makeViews(Texture& texture)
    {
        Device& gpu = device();
        CORE_ASSERT(texture.image != VK_NULL_HANDLE);
        CORE_ASSERT(texture.whole == VK_NULL_HANDLE && texture.drawn == VK_NULL_HANDLE);
        const VkImageViewType drawn = texture.pictures > 1 ? VK_IMAGE_VIEW_TYPE_2D_ARRAY : VK_IMAGE_VIEW_TYPE_2D;
        VkImageViewCreateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        info.image = texture.image;
        info.viewType = texture.shape.isCube ? VK_IMAGE_VIEW_TYPE_CUBE : drawn;
        info.format = texture.format;
        info.subresourceRange = getRange(texture);
        if (!worked(gpu.vk.createImageView(gpu.device, &info, nullptr, &texture.whole), "Couldn't make a view of a texture"))
        {
            return false;
        }
        if (isCompressed(texture.shape.format))
        {
            return true;
        }
        info.viewType = drawn;
        info.subresourceRange.levelCount = 1;
        info.subresourceRange.layerCount = texture.pictures;
        return worked(gpu.vk.createImageView(gpu.device, &info, nullptr, &texture.drawn), "Couldn't make a view of a texture");
    }

    unsigned int addTexture(Texture& texture)
    {
        Device& gpu = device();
        texture.format = toVulkan(texture.shape.format);
        texture.rest = chooseRest(texture);
        texture.sampler = findSampler(texture.sampling);
        CORE_ASSERT(gpu.device != VK_NULL_HANDLE);
        CORE_ASSERT(texture.image == VK_NULL_HANDLE);
        VkCommandBuffer commands = copies();
        if (commands == VK_NULL_HANDLE || !makeImage(texture))
        {
            return 0;
        }
        if (!makeViews(texture))
        {
            release(texture);
            return 0;
        }
        moveLayout(commands, texture, VK_IMAGE_LAYOUT_UNDEFINED, texture.rest);
        const unsigned int id = nextId();
        gpu.textures[id] = texture;
        return id;
    }

    VkSampler findSampler(const Sampling& sampling)
    {
        Device& gpu = device();
        for (const std::pair<Sampling, VkSampler>& known : gpu.samplers)
        {
            if (known.first == sampling)
            {
                return known.second;
            }
        }
        VkSamplerCreateInfo info{};
        CORE_ASSERT(sampling.sharpness >= 1 && sampling.sharpness <= 16);
        CORE_ASSERT(gpu.samplers.size() < MOST_SAMPLERS);
        info.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
        info.minFilter = toVulkan(sampling.shrink);
        info.magFilter = toVulkan(sampling.grow);
        info.mipmapMode = sampling.betweenLevels == Filter::LINEAR ? VK_SAMPLER_MIPMAP_MODE_LINEAR : VK_SAMPLER_MIPMAP_MODE_NEAREST;
        info.addressModeU = toVulkan(sampling.wrapX);
        info.addressModeV = toVulkan(sampling.wrapY);
        info.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        info.mipLodBias = sampling.levelOffset;
        info.anisotropyEnable = sampling.sharpness > 1;
        info.maxAnisotropy = std::min((float)sampling.sharpness, gpu.properties.limits.maxSamplerAnisotropy);
        info.compareEnable = sampling.comparesDepth;
        info.compareOp = VK_COMPARE_OP_LESS_OR_EQUAL;
        // Without levels, just enough that the card can still tell growing from shrinking
        info.maxLod = sampling.usesLevels ? VK_LOD_CLAMP_NONE : 0.25f;
        VkSampler sampler = VK_NULL_HANDLE;
        if (!worked(gpu.vk.createSampler(gpu.device, &info, nullptr, &sampler), "Couldn't make a sampler"))
        {
            return VK_NULL_HANDLE;
        }
        gpu.samplers.push_back({ sampling, sampler });
        return sampler;
    }

    unsigned int makeTexture(const TextureShape& shape)
    {
        if (!isOpen() || !CORE_ASSERT(shape.width > 0 && shape.height > 0))
        {
            return 0;
        }
        Texture texture;
        texture.shape = shape;
        texture.shape.samples = fitSamples(shape.samples);
        CORE_ASSERT(texture.shape.samples == 1 || shape.levels == 1);
        return addTexture(texture);
    }

    void release(const Texture& texture)
    {
        Garbage& garbage = getGarbage();
        CORE_ASSERT(texture.image != VK_NULL_HANDLE);
        CORE_ASSERT(!texture.isBorrowed || texture.memory.block == 0);
        dropFramebuffers(texture.drawn);
        for (VkImageView view : { texture.whole, texture.drawn, texture.density })
        {
            garbage.views.push_back(view); // Freeing none does nothing
        }
        if (!texture.isBorrowed)
        {
            garbage.images.push_back(texture.image);
            garbage.memory.push_back(texture.memory);
        }
    }

    void freeTexture(unsigned int id)
    {
        Device& gpu = device();
        const Texture* pTexture = findTexture(id);
        if (pTexture == nullptr)
        {
            return;
        }
        CORE_ASSERT(id != 0);
        const Target* pTarget = findTarget(gpu.target);
        if (pTarget != nullptr && (pTarget->color == id || pTarget->depth == id || pTarget->resolved == id))
        {
            endPass();
        }
        const std::array<unsigned int, 2> along = { pTexture->smoothColors, pTexture->keptDepth };
        release(*pTexture);
        gpu.textures.erase(id);
        std::replace(gpu.boundTextures.begin(), gpu.boundTextures.end(), id, 0u);
        for (unsigned int other : along)
        {
            const Texture* pOther = findTexture(other);
            if (pOther != nullptr)
            {
                CORE_ASSERT(pOther->smoothColors == 0 && pOther->keptDepth == 0);
                release(*pOther);
                gpu.textures.erase(other);
            }
        }
    }

    TextureShape getShape(unsigned int texture)
    {
        const Texture* pTexture = findTexture(texture);
        return pTexture != nullptr ? pTexture->shape : TextureShape{};
    }

    void updateTexture(unsigned int id, const Region& region, const void* pPixels)
    {
        Device& gpu = device();
        Texture* pTexture = findTexture(id);
        if (pTexture == nullptr || pPixels == nullptr || region.width <= 0 || region.height <= 0)
        {
            return;
        }
        if (!CORE_ASSERT(isInside(region, pTexture->shape)) || !CORE_ASSERT(pTexture->shape.samples == 1))
        {
            return;
        }
        if (pTexture->lastDrawn == gpu.batch)
        {
            submit(Wait::NO); // What was drawn into it has to be there first
        }
        const std::size_t size = getNumBytes(pTexture->shape.format, region.width, region.height);
        Room room;
        if (!findRoom(size, std::max((std::size_t)gpu.properties.limits.optimalBufferCopyOffsetAlignment, SMALLEST_ALIGNMENT), room))
        {
            return;
        }
        CORE_ASSERT(room.pData != nullptr);
        std::memcpy(room.pData, pPixels, size);
        VkCommandBuffer commands = copies();
        // Draws waiting in this batch keep the old one
        if (commands == VK_NULL_HANDLE || (pTexture->lastUse == gpu.batch && !renew(*pTexture, pTexture->shape.levels, commands)))
        {
            return;
        }
        const VkBufferImageCopy copy = describeCopy(*pTexture, region, room.offset);
        moveLayout(commands, *pTexture, pTexture->rest, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        gpu.vk.cmdCopyBufferToImage(commands, room.buffer, pTexture->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &copy);
        moveLayout(commands, *pTexture, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, pTexture->rest);
        pTexture->isBlank = false;
        pTexture->lastUse = pTexture->lastUse == gpu.batch ? 0 : pTexture->lastUse;
    }

    bool makeLevels(unsigned int id)
    {
        Device& gpu = device();
        Texture* pTexture = findTexture(id);
        if (pTexture == nullptr || isCompressed(pTexture->shape.format) || pTexture->shape.samples > 1)
        {
            return false;
        }
        if (pTexture->lastUse == gpu.batch)
        {
            endPass(); // Draws that are waiting are meant to see it as it is
        }
        VkCommandBuffer commands = draws();
        const int most = (int)std::bit_width((unsigned int)std::max(pTexture->shape.width, pTexture->shape.height));
        CORE_ASSERT(most >= 1);
        CORE_ASSERT(pTexture->shape.levels <= most);
        if (commands == VK_NULL_HANDLE || (pTexture->shape.levels == 1 && most > 1 && !renew(*pTexture, most, commands)))
        {
            warn("Couldn't make a texture's smaller copies");
            return false;
        }
        if (pTexture->shape.levels > 1)
        {
            fillLevels(*pTexture, commands);
        }
        pTexture->lastUse = gpu.batch;
        pTexture->lastDrawn = gpu.batch;
        return true;
    }

    Sampling getSampling(unsigned int texture)
    {
        const Texture* pTexture = findTexture(texture);
        return pTexture != nullptr ? pTexture->sampling : Sampling{};
    }

    void setSampling(unsigned int texture, const Sampling& sampling)
    {
        Texture* pTexture = findTexture(texture);
        if (pTexture == nullptr || !CORE_ASSERT(sampling.sharpness >= 1))
        {
            return;
        }
        pTexture->sampling = sampling;
        pTexture->sampler = findSampler(sampling);
        pTexture->finer = VK_NULL_HANDLE;
        CORE_ASSERT(pTexture->sampler != VK_NULL_HANDLE);
    }

    bool readTexture(unsigned int id, void* pPixels)
    {
        Device& gpu = device();
        const Texture* pTexture = findTexture(id);
        if (pTexture == nullptr || !CORE_ASSERT(pPixels != nullptr))
        {
            return false;
        }
        Buffer buffer;
        buffer.size = getNumBytes(pTexture->shape.format, pTexture->shape.width, pTexture->shape.height);
        if (!makeHandle(buffer, MemoryUse::READING_BACK))
        {
            return false;
        }
        const bool isCopied = copyOut(*pTexture, buffer.buffer);
        if (isCopied)
        {
            submit(Wait::FOR_CARD);
            CORE_ASSERT(buffer.memory.pData != nullptr);
            std::memcpy(pPixels, buffer.memory.pData, buffer.size);
        }
        gpu.vk.destroyBuffer(gpu.device, buffer.buffer, nullptr);
        giveBack(buffer.memory);
        return isCopied;
    }

    unsigned int makeReader(std::size_t size)
    {
        Reader reader;
        reader.buffer.size = size;
        if (!CORE_ASSERT(size > 0) || !makeHandle(reader.buffer, MemoryUse::READING_BACK))
        {
            return 0;
        }
        const unsigned int id = nextId();
        CORE_ASSERT(id != 0);
        device().readers[id] = reader;
        return id;
    }

    void freeReader(unsigned int id)
    {
        std::unordered_map<unsigned int, Reader>& readers = device().readers;
        const auto it = readers.find(id);
        if (it != readers.end())
        {
            CORE_ASSERT(it->second.buffer.buffer != VK_NULL_HANDLE);
            release(it->second.buffer);
            readers.erase(it);
        }
    }

    bool startReading(unsigned int id, unsigned int texture)
    {
        Device& gpu = device();
        const auto it = gpu.readers.find(id);
        const Texture* pTexture = findTexture(texture);
        if (it == gpu.readers.end() || !CORE_ASSERT(pTexture != nullptr) ||
            !CORE_ASSERT(getNumBytes(pTexture->shape.format, pTexture->shape.width, pTexture->shape.height) <= it->second.buffer.size))
        {
            return false;
        }
        const bool isCopied = copyOut(*pTexture, it->second.buffer.buffer);
        it->second.batch = isCopied ? gpu.batch : 0;
        return isCopied;
    }

    void waitForReaders()
    {
        CORE_ASSERT(device().device != VK_NULL_HANDLE);
        submit(Wait::FOR_CARD);
        CORE_ASSERT(device().sent.empty());
    }

    bool finishReading(unsigned int id, void* pPixels, std::size_t size)
    {
        Device& gpu = device();
        const auto it = gpu.readers.find(id);
        if (it == gpu.readers.end() || it->second.batch == 0 || it->second.batch > gpu.finished || !CORE_ASSERT(pPixels != nullptr) ||
            !CORE_ASSERT(size <= it->second.buffer.size))
        {
            return false;
        }
        CORE_ASSERT(it->second.buffer.memory.pData != nullptr);
        std::memcpy(pPixels, it->second.buffer.memory.pData, size);
        it->second.batch = 0;
        return true;
    }
}
