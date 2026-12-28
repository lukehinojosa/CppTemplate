#include "Device.h"

#include <algorithm>
#include <bit>
#include <cstring>

#include <core/Assert.h>

namespace renderer
{
    namespace
    {
        constexpr std::size_t MOST_SAMPLERS = 1000; // More means something makes new ones every frame
        constexpr std::size_t ROW_ALIGNMENT = 512; // What Direct3D 12 wants, or SDL has to copy it again

        bool isCompressed(Format format)
        {
            return format == Format::BC1 || format == Format::BC2 || format == Format::BC3;
        }

        // As many as the card can do, up to what was asked
        int fitSamples(Format format, int samples)
        {
            CORE_ASSERT(samples >= 1);
            int count = samples >= 8 ? 8 : samples >= 4 ? 4 : samples >= 2 ? 2 : 1;
            // Bounded: halves down to 1
            while (count > 1 && !SDL_GPUTextureSupportsSampleCount(device().pDevice, toSdl(format), toSampleCount(count)))
            {
                count /= 2;
            }
            return count;
        }

        SDL_GPUTexture* create(const TextureShape& shape)
        {
            CORE_ASSERT(shape.width > 0 && shape.height > 0);
            CORE_ASSERT(shape.levels >= 1);
            CORE_ASSERT(!shape.isCube || shape.width == shape.height);
            SDL_GPUTextureCreateInfo info{};
            info.type = shape.isCube ? SDL_GPU_TEXTURETYPE_CUBE : SDL_GPU_TEXTURETYPE_2D;
            info.format = toSdl(shape.format);
            info.width = (Uint32)shape.width;
            info.height = (Uint32)shape.height;
            info.layer_count_or_depth = shape.isCube ? 6 : 1;
            info.num_levels = (Uint32)shape.levels;
            info.sample_count = toSampleCount(shape.samples);
            if (shape.samples == 1)
            {
                info.usage |= SDL_GPU_TEXTUREUSAGE_SAMPLER;
            }
            if (shape.format == Format::DEPTH)
            {
                info.usage |= SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET;
            }
            else if (!isCompressed(shape.format))
            {
                info.usage |= SDL_GPU_TEXTUREUSAGE_COLOR_TARGET;
                info.usage |= shape.isWritten ? SDL_GPU_TEXTUREUSAGE_COMPUTE_STORAGE_WRITE : 0;
            }
            if (!SDL_GPUTextureSupportsFormat(device().pDevice, info.format, info.type, info.usage))
            {
                return nullptr;
            }
            // Direct3D clears faster to a value it was told of beforehand
            info.props = SDL_CreateProperties();
            SDL_SetFloatProperty(info.props, SDL_PROP_GPU_TEXTURE_CREATE_D3D12_CLEAR_DEPTH_FLOAT, FURTHEST);
            SDL_GPUTexture* pTexture = SDL_CreateGPUTexture(device().pDevice, &info);
            SDL_DestroyProperties(info.props);
            return pTexture;
        }

        SDL_GPUSamplerAddressMode toSdl(Wrap wrap)
        {
            return wrap == Wrap::REPEAT ? SDL_GPU_SAMPLERADDRESSMODE_REPEAT : wrap == Wrap::MIRROR ? SDL_GPU_SAMPLERADDRESSMODE_MIRRORED_REPEAT : SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
        }

        SDL_GPUFilter toSdl(Filter filter)
        {
            return filter == Filter::LINEAR ? SDL_GPU_FILTER_LINEAR : SDL_GPU_FILTER_NEAREST;
        }

        SDL_GPUSampler* findSampler(const Sampling& sampling)
        {
            Device& gpu = device();
            for (const std::pair<Sampling, SDL_GPUSampler*>& known : gpu.samplers)
            {
                if (known.first == sampling)
                {
                    return known.second;
                }
            }
            SDL_GPUSamplerCreateInfo info{};
            CORE_ASSERT(sampling.sharpness >= 1 && sampling.sharpness <= 16);
            CORE_ASSERT(gpu.samplers.size() < MOST_SAMPLERS);
            info.min_filter = toSdl(sampling.shrink);
            info.mag_filter = toSdl(sampling.grow);
            info.mipmap_mode = sampling.betweenLevels == Filter::LINEAR ? SDL_GPU_SAMPLERMIPMAPMODE_LINEAR : SDL_GPU_SAMPLERMIPMAPMODE_NEAREST;
            info.address_mode_u = toSdl(sampling.wrapX);
            info.address_mode_v = toSdl(sampling.wrapY);
            info.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
            info.mip_lod_bias = sampling.levelOffset;
            info.enable_anisotropy = sampling.sharpness > 1;
            info.max_anisotropy = (float)sampling.sharpness;
            info.enable_compare = sampling.comparesDepth;
            info.compare_op = SDL_GPU_COMPAREOP_LESS_OR_EQUAL;
            // Without levels, just enough that the card can still tell growing from shrinking
            info.max_lod = sampling.usesLevels ? 1000.0f : 0.25f;
            SDL_GPUSampler* pSampler = SDL_CreateGPUSampler(gpu.pDevice, &info);
            if (pSampler == nullptr)
            {
                warn("Couldn't make a sampler");
                return nullptr;
            }
            gpu.samplers.push_back({ sampling, pSampler });
            return pSampler;
        }
    }

    Texture* findTexture(unsigned int id)
    {
        std::unordered_map<unsigned int, Texture>& textures = device().textures;
        const auto it = textures.find(id);
        return it == textures.end() ? nullptr : &it->second;
    }

    SDL_GPUTextureFormat toSdl(Format format)
    {
        switch (format)
        {
        case Format::RGBA8:
            return SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
        case Format::SRGB8:
            return SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM_SRGB;
        case Format::R16F:
            return SDL_GPU_TEXTUREFORMAT_R16_FLOAT;
        case Format::RGBA16F:
            return SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT;
        case Format::R32F:
            return SDL_GPU_TEXTUREFORMAT_R32_FLOAT;
        case Format::RGBA32F:
            return SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT;
        case Format::BC1:
            return SDL_GPU_TEXTUREFORMAT_BC1_RGBA_UNORM;
        case Format::BC2:
            return SDL_GPU_TEXTUREFORMAT_BC2_RGBA_UNORM;
        case Format::BC3:
            return SDL_GPU_TEXTUREFORMAT_BC3_RGBA_UNORM;
        case Format::DEPTH:
            break;
        }
        return SDL_GPU_TEXTUREFORMAT_D32_FLOAT;
    }

    SDL_GPUSampleCount toSampleCount(int samples)
    {
        return samples >= 8 ? SDL_GPU_SAMPLECOUNT_8 : samples >= 4 ? SDL_GPU_SAMPLECOUNT_4 : samples >= 2 ? SDL_GPU_SAMPLECOUNT_2 : SDL_GPU_SAMPLECOUNT_1;
    }

    std::size_t getNumBytes(Format format, int width, int height)
    {
        CORE_ASSERT(width > 0 && height > 0);
        return SDL_CalculateGPUTextureFormatSize(toSdl(format), (Uint32)width, (Uint32)height, 1);
    }

    unsigned int makeTexture(const TextureShape& shape)
    {
        Device& gpu = device();
        if (gpu.pDevice == nullptr || !CORE_ASSERT(shape.width > 0 && shape.height > 0))
        {
            return 0;
        }
        Texture texture;
        texture.shape = shape;
        texture.shape.samples = fitSamples(shape.format, shape.samples);
        texture.pTexture = create(texture.shape);
        texture.pSampler = findSampler(texture.sampling);
        if (texture.pTexture == nullptr)
        {
            warn("Couldn't make a texture");
            return 0;
        }
        CORE_ASSERT(texture.pSampler != nullptr);
        const unsigned int id = nextId();
        gpu.textures[id] = texture;
        return id;
    }

    void release(const Texture& texture)
    {
        Device& gpu = device();
        CORE_ASSERT(texture.pTexture != nullptr);
        CORE_ASSERT(gpu.pDevice != nullptr);
        if (texture.lastUse == gpu.batch)
        {
            gpu.oldTextures.push_back(texture.pTexture);
            return;
        }
        std::erase_if(gpu.textureCopies, [&texture](const TextureCopy& copy) { return copy.to.texture == texture.pTexture; });
        SDL_ReleaseGPUTexture(gpu.pDevice, texture.pTexture);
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
        if (pTarget != nullptr && (pTarget->color == id || pTarget->depth == id))
        {
            endPass();
        }
        CORE_ASSERT(pTexture->pTexture != nullptr);
        release(*pTexture);
        gpu.textures.erase(id);
        std::replace(gpu.boundTextures.begin(), gpu.boundTextures.end(), id, 0u);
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
        const TextureShape& shape = pTexture->shape;
        if (!CORE_ASSERT(region.x >= 0 && region.x + region.width <= std::max(shape.width >> region.level, 1)) ||
            !CORE_ASSERT(region.y >= 0 && region.y + region.height <= std::max(shape.height >> region.level, 1)))
        {
            return;
        }
        CORE_ASSERT(region.level < shape.levels && region.face < (shape.isCube ? 6 : 1));
        SDL_GPUTextureRegion to{};
        to.texture = pTexture->pTexture;
        to.mip_level = (Uint32)region.level;
        to.layer = (Uint32)region.face;
        to.x = (Uint32)region.x;
        to.y = (Uint32)region.y;
        to.w = (Uint32)region.width;
        to.h = (Uint32)region.height;
        to.d = 1;
        pTexture->isBlank = false;
        const std::size_t size = getNumBytes(shape.format, region.width, region.height);
        if (pTexture->lastUse == gpu.batch)
        {
            // Something in this batch draws with the old pixels, so that goes to the card first
            submit(Wait::NO);
        }
        Chunk* pChunk = findRoom(gpu.uploads, gpu.spareUploads, size, ROW_ALIGNMENT);
        if (pChunk == nullptr)
        {
            return;
        }
        std::memcpy(pChunk->pData + pChunk->used, pPixels, size);
        gpu.textureCopies.push_back({ { pChunk->pTransfer, (Uint32)pChunk->used, 0, 0 }, to });
        pChunk->used += size;
    }

    bool makeLevels(unsigned int id)
    {
        Device& gpu = device();
        Texture* pTexture = findTexture(id);
        if (pTexture == nullptr || isCompressed(pTexture->shape.format) || pTexture->shape.samples > 1)
        {
            return false;
        }
        // The copy below has to see what was written to the texture in this batch
        submit(Wait::NO);
        if (pTexture->shape.levels > 1)
        {
            SDL_GenerateMipmapsForGPUTexture(commands(), pTexture->pTexture);
            pTexture->lastUse = gpu.batch;
            return true;
        }
        TextureShape shape = pTexture->shape;
        shape.levels = (int)std::bit_width((unsigned int)std::max(shape.width, shape.height));
        CORE_ASSERT(shape.levels >= 1);
        SDL_GPUCommandBuffer* pCommands = commands();
        SDL_GPUTexture* pWhole = create(shape);
        if (pWhole == nullptr || pCommands == nullptr)
        {
            warn("Couldn't make a texture's smaller copies");
            return false;
        }
        SDL_GPUCopyPass* pPass = SDL_BeginGPUCopyPass(pCommands);
        for (Uint32 face = 0; face < (shape.isCube ? 6u : 1u); face++)
        {
            const SDL_GPUTextureLocation from{ pTexture->pTexture, 0, face, 0, 0, 0 };
            const SDL_GPUTextureLocation to{ pWhole, 0, face, 0, 0, 0 };
            SDL_CopyGPUTextureToTexture(pPass, &from, &to, (Uint32)shape.width, (Uint32)shape.height, 1, false);
        }
        SDL_EndGPUCopyPass(pPass);
        if (shape.levels > 1)
        {
            SDL_GenerateMipmapsForGPUTexture(pCommands, pWhole);
        }
        CORE_ASSERT(pTexture->pTexture != nullptr);
        gpu.oldTextures.push_back(pTexture->pTexture);
        pTexture->pTexture = pWhole;
        pTexture->shape = shape;
        pTexture->lastUse = gpu.batch;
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
        pTexture->pSampler = findSampler(sampling);
        CORE_ASSERT(pTexture->pSampler != nullptr);
    }

    bool readTexture(unsigned int id, void* pPixels)
    {
        Device& gpu = device();
        Texture* pTexture = findTexture(id);
        if (pTexture == nullptr || !CORE_ASSERT(pPixels != nullptr) || !CORE_ASSERT(pTexture->shape.samples == 1))
        {
            return false;
        }
        const std::size_t size = getNumBytes(pTexture->shape.format, pTexture->shape.width, pTexture->shape.height);
        const SDL_GPUTransferBufferCreateInfo info{ SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, (Uint32)size, 0 };
        SDL_GPUTransferBuffer* pTransfer = SDL_CreateGPUTransferBuffer(gpu.pDevice, &info);
        SDL_GPUCommandBuffer* pCommands = commands();
        if (pTransfer == nullptr || pCommands == nullptr)
        {
            warn("Couldn't read a texture");
            return false;
        }
        endPass();
        SDL_GPUCopyPass* pPass = SDL_BeginGPUCopyPass(pCommands);
        SDL_GPUTextureRegion from{};
        from.texture = pTexture->pTexture;
        from.w = (Uint32)pTexture->shape.width;
        from.h = (Uint32)pTexture->shape.height;
        from.d = 1;
        const SDL_GPUTextureTransferInfo to{ pTransfer, 0, 0, 0 };
        SDL_DownloadFromGPUTexture(pPass, &from, &to);
        SDL_EndGPUCopyPass(pPass);
        submit(Wait::FOR_CARD);
        const void* pData = SDL_MapGPUTransferBuffer(gpu.pDevice, pTransfer, false);
        if (pData != nullptr)
        {
            std::memcpy(pPixels, pData, size);
            SDL_UnmapGPUTransferBuffer(gpu.pDevice, pTransfer);
        }
        SDL_ReleaseGPUTransferBuffer(gpu.pDevice, pTransfer);
        return pData != nullptr;
    }

    unsigned int makeReader(std::size_t)
    {
        return 0; // Only what rays find is read this way, and SDL3 can't follow any
    }

    void freeReader(unsigned int)
    {
    }

    bool startReading(unsigned int, unsigned int)
    {
        return false;
    }

    void waitForReaders()
    {
    }

    bool finishReading(unsigned int, void*, std::size_t)
    {
        return false;
    }
}
