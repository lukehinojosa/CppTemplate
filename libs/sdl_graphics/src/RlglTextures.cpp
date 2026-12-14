#include "Rlgl.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>

#include <core/Assert.h>

#include "Device.h"

using namespace sdl_graphics;
using namespace sdl_graphics::rlgl;

namespace
{
    constexpr unsigned char FULL = 255;
    constexpr int FACES = 6;
    constexpr int BLOCK = 4; // Compressed pixels come in squares of this many

    // How raylib lays out pixels, and the nearest the graphics card has
    struct PixelLayout
    {
        const char* pName;
        std::size_t size; // Of one pixel, or of a block when they're compressed
        Format format;
        bool isSupported;
    };
    constexpr std::array<PixelLayout, RL_PIXELFORMAT_COMPRESSED_ASTC_8x8_RGBA + 1> LAYOUTS = { {
        { "UNKNOWN", 1, Format::RGBA8, false },
        { "GRAYSCALE", 1, Format::RGBA8, true },
        { "GRAY_ALPHA", 2, Format::RGBA8, true },
        { "R5G6B5", 2, Format::RGBA8, true },
        { "R8G8B8", 3, Format::RGBA8, true },
        { "R5G5B5A1", 2, Format::RGBA8, true },
        { "R4G4B4A4", 2, Format::RGBA8, true },
        { "R8G8B8A8", 4, Format::RGBA8, true },
        { "R32", 4, Format::R32F, true },
        { "R32G32B32", 12, Format::RGBA32F, true },
        { "R32G32B32A32", 16, Format::RGBA32F, true },
        { "R16", 2, Format::R16F, true },
        { "R16G16B16", 6, Format::RGBA16F, true },
        { "R16G16B16A16", 8, Format::RGBA16F, true },
        { "DXT1_RGB", 8, Format::BC1, true },
        { "DXT1_RGBA", 8, Format::BC1, true },
        { "DXT3_RGBA", 16, Format::BC2, true },
        { "DXT5_RGBA", 16, Format::BC3, true },
        { "ETC1_RGB", 8, Format::RGBA8, false },
        { "ETC2_RGB", 8, Format::RGBA8, false },
        { "ETC2_RGBA", 16, Format::RGBA8, false },
        { "PVRT_RGB", 8, Format::RGBA8, false },
        { "PVRT_RGBA", 8, Format::RGBA8, false },
        { "ASTC_4x4_RGBA", 16, Format::RGBA8, false },
        { "ASTC_8x8_RGBA", 4, Format::RGBA8, false },
    } };

    const PixelLayout& findLayout(int format)
    {
        return CORE_ASSERT(format > 0 && format < (int)LAYOUTS.size()) ? LAYOUTS[(std::size_t)format] : LAYOUTS[0];
    }

    std::size_t countBytes(int format, int width, int height)
    {
        CORE_ASSERT(width > 0 && height > 0);
        const bool isCompressed = format >= RL_PIXELFORMAT_COMPRESSED_DXT1_RGB;
        const int across = isCompressed ? (width + BLOCK - 1) / BLOCK : width;
        const int down = isCompressed ? (height + BLOCK - 1) / BLOCK : height;
        return (std::size_t)across * (std::size_t)down * findLayout(format).size;
    }

    // Part of a packed pixel, spread out over a whole byte
    unsigned char widen(unsigned int packed, unsigned int shift, unsigned int most)
    {
        CORE_ASSERT(shift < 16 && most > 0);
        return (unsigned char)(((packed >> shift & most) * FULL + most / 2) / most);
    }

    std::uint16_t narrow(unsigned char value, unsigned int shift, unsigned int most)
    {
        CORE_ASSERT(shift < 16 && most > 0);
        return (std::uint16_t)((value * most + FULL / 2) / FULL << shift);
    }

    std::array<unsigned char, 4> widenPixel(const unsigned char* pPixel, int format)
    {
        CORE_ASSERT(pPixel != nullptr);
        std::uint16_t packed = 0;
        std::memcpy(&packed, pPixel, std::min(findLayout(format).size, sizeof(packed)));
        switch (format)
        {
        case RL_PIXELFORMAT_UNCOMPRESSED_GRAYSCALE:
            return { pPixel[0], pPixel[0], pPixel[0], FULL };
        case RL_PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA:
            return { pPixel[0], pPixel[0], pPixel[0], pPixel[1] };
        case RL_PIXELFORMAT_UNCOMPRESSED_R8G8B8:
            return { pPixel[0], pPixel[1], pPixel[2], FULL };
        case RL_PIXELFORMAT_UNCOMPRESSED_R5G6B5:
            return { widen(packed, 11, 31), widen(packed, 5, 63), widen(packed, 0, 31), FULL };
        case RL_PIXELFORMAT_UNCOMPRESSED_R5G5B5A1:
            return { widen(packed, 11, 31), widen(packed, 6, 31), widen(packed, 1, 31), widen(packed, 0, 1) };
        default:
            CORE_ASSERT(format == RL_PIXELFORMAT_UNCOMPRESSED_R4G4B4A4);
            return { widen(packed, 12, 15), widen(packed, 8, 15), widen(packed, 4, 15), widen(packed, 0, 15) };
        }
    }

    // The other way round, and back where it came from
    void narrowPixel(const std::array<unsigned char, 4>& from, int format, unsigned char* pPixel)
    {
        CORE_ASSERT(pPixel != nullptr);
        int packed = 0;
        switch (format)
        {
        case RL_PIXELFORMAT_UNCOMPRESSED_GRAYSCALE:
        case RL_PIXELFORMAT_UNCOMPRESSED_R8G8B8:
            std::copy_n(from.begin(), findLayout(format).size, pPixel);
            return;
        case RL_PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA:
            pPixel[0] = from[0];
            pPixel[1] = from[3];
            return;
        case RL_PIXELFORMAT_UNCOMPRESSED_R5G6B5:
            packed = narrow(from[0], 11, 31) | narrow(from[1], 5, 63) | narrow(from[2], 0, 31);
            break;
        case RL_PIXELFORMAT_UNCOMPRESSED_R5G5B5A1:
            packed = narrow(from[0], 11, 31) | narrow(from[1], 6, 31) | narrow(from[2], 1, 31) | narrow(from[3], 0, 1);
            break;
        default:
            CORE_ASSERT(format == RL_PIXELFORMAT_UNCOMPRESSED_R4G4B4A4);
            packed = narrow(from[0], 12, 15) | narrow(from[1], 8, 15) | narrow(from[2], 4, 15) | narrow(from[3], 0, 15);
            break;
        }
        const std::uint16_t value = (std::uint16_t)packed;
        std::memcpy(pPixel, &value, sizeof(value));
    }

    // Three numbers for each pixel become four, with a full alpha
    void addAlpha(const unsigned char* pFrom, std::size_t pixels, std::size_t size, std::vector<unsigned char>& to)
    {
        constexpr float ONE = 1.0f;
        constexpr std::uint16_t HALF_SIZE_ONE = 0x3C00;
        const std::size_t part = size / 3;
        CORE_ASSERT(part == sizeof(ONE) || part == sizeof(HALF_SIZE_ONE));
        CORE_ASSERT(pFrom != nullptr && pixels > 0);
        to.resize(pixels * part * 4);
        for (std::size_t i = 0; i < pixels; i++)
        {
            unsigned char* pTo = to.data() + i * part * 4;
            std::memcpy(pTo, pFrom + i * size, size);
            std::memcpy(pTo + size, part == sizeof(ONE) ? (const void*)&ONE : (const void*)&HALF_SIZE_ONE, part);
        }
    }

    // The pixels themselves when the card can use them as they are, or else a converted copy that's kept in storage
    const unsigned char* convert(const void* pData, int width, int height, int format, std::vector<unsigned char>& storage)
    {
        const unsigned char* pPixels = (const unsigned char*)pData;
        const std::size_t size = findLayout(format).size;
        const std::size_t pixels = (std::size_t)width * (std::size_t)height;
        CORE_ASSERT(pixels > 0);
        CORE_ASSERT(pPixels != nullptr && size > 0);
        if (format == RL_PIXELFORMAT_UNCOMPRESSED_R32G32B32 || format == RL_PIXELFORMAT_UNCOMPRESSED_R16G16B16)
        {
            addAlpha(pPixels, pixels, size, storage);
            return storage.data();
        }
        if (format >= RL_PIXELFORMAT_UNCOMPRESSED_R8G8B8A8)
        {
            return pPixels;
        }
        storage.resize(pixels * 4);
        for (std::size_t i = 0; i < pixels; i++)
        {
            const std::array<unsigned char, 4> wide = widenPixel(pPixels + i * size, format);
            std::memcpy(storage.data() + i * wide.size(), wide.data(), wide.size());
        }
        return storage.data();
    }

    Wrap toWrap(int value)
    {
        return value == RL_TEXTURE_WRAP_REPEAT ? Wrap::REPEAT : value == RL_TEXTURE_WRAP_CLAMP ? Wrap::CLAMP : Wrap::MIRROR;
    }

    void setShrink(Sampling& sampling, int value)
    {
        CORE_ASSERT(value >= RL_TEXTURE_FILTER_NEAREST);
        CORE_ASSERT(value <= RL_TEXTURE_FILTER_MIP_LINEAR);
        const bool isLinear = value == RL_TEXTURE_FILTER_LINEAR || value == RL_TEXTURE_FILTER_LINEAR_MIP_NEAREST || value == RL_TEXTURE_FILTER_MIP_LINEAR;
        const bool isSmooth = value == RL_TEXTURE_FILTER_NEAREST_MIP_LINEAR || value == RL_TEXTURE_FILTER_MIP_LINEAR;
        sampling.usesLevels = value >= RL_TEXTURE_FILTER_MIP_NEAREST;
        sampling.shrink = isLinear ? Filter::LINEAR : Filter::NEAREST;
        sampling.betweenLevels = isSmooth ? Filter::LINEAR : Filter::NEAREST;
    }

    // Every level of every side, one after another
    unsigned int load(const void* pData, TextureShape shape, int format)
    {
        const PixelLayout& layout = findLayout(format);
        if (!layout.isSupported)
        {
            warn("This kind of texture isn't supported");
            return 0;
        }
        CORE_ASSERT(shape.width > 0 && shape.height > 0);
        shape.format = layout.format;
        const unsigned int id = makeTexture(shape);
        CORE_ASSERT(id != 0);
        const unsigned char* pPixels = (const unsigned char*)pData;
        std::vector<unsigned char> storage;
        const int faces = shape.isCube ? FACES : 1;
        for (int i = 0; pPixels != nullptr && i < shape.levels * faces; i++)
        {
            const int level = i / faces;
            const int width = std::max(shape.width >> level, 1);
            const int height = std::max(shape.height >> level, 1);
            updateTexture(id, { 0, 0, width, height, level, i % faces }, convert(pPixels, width, height, format, storage));
            pPixels += countBytes(format, width, height);
        }
        Sampling sampling;
        if (shape.levels > 1)
        {
            setShrink(sampling, RL_TEXTURE_FILTER_MIP_LINEAR);
            sampling.grow = Filter::LINEAR;
        }
        setSampling(id, sampling);
        return id;
    }

    void clampToEdge(unsigned int id, Sampling sampling)
    {
        CORE_ASSERT(id != 0);
        sampling.wrapX = Wrap::CLAMP;
        sampling.wrapY = Wrap::CLAMP;
        setSampling(id, sampling);
    }
}

extern "C"
{
    unsigned int rlLoadTexture(const void* data, int width, int height, int format, int mipmapCount)
    {
        return load(data, { width, height, Format::RGBA8, std::max(mipmapCount, 1) }, format);
    }

    unsigned int rlLoadTextureCubemap(const void* data, int size, int format, int mipmapCount)
    {
        const unsigned int id = load(data, { size, size, Format::RGBA8, std::max(mipmapCount, 1), 1, true }, format);
        Sampling sampling = getSampling(id);
        sampling.shrink = Filter::LINEAR;
        sampling.grow = Filter::LINEAR;
        clampToEdge(id, sampling);
        return id;
    }

    unsigned int rlLoadTextureDepth(int width, int height, bool)
    {
        const unsigned int id = makeTexture({ width, height, Format::DEPTH });
        clampToEdge(id, {});
        return id;
    }

    void rlUpdateTexture(unsigned int id, int offsetX, int offsetY, int width, int height, int format, const void* data)
    {
        if (data == nullptr || width <= 0 || height <= 0)
        {
            return;
        }
        CORE_ASSERT(format < RL_PIXELFORMAT_COMPRESSED_DXT1_RGB);
        if (!CORE_ASSERT(getShape(id).format == findLayout(format).format))
        {
            return;
        }
        std::vector<unsigned char> storage;
        updateTexture(id, { offsetX, offsetY, width, height }, convert(data, width, height, format, storage));
    }

    const char* rlGetPixelFormatName(unsigned int format)
    {
        return findLayout((int)format).pName;
    }

    void rlUnloadTexture(unsigned int id)
    {
        freeTexture(id);
    }

    void rlGenTextureMipmaps(unsigned int id, int, int, int, int* mipmaps)
    {
        if (makeLevels(id) && CORE_ASSERT(mipmaps != nullptr))
        {
            *mipmaps = getShape(id).levels;
        }
    }

    void* rlReadTexturePixels(unsigned int id, int width, int height, int format)
    {
        const TextureShape shape = getShape(id);
        const PixelLayout& layout = findLayout(format);
        if (!CORE_ASSERT(shape.width == width && shape.height == height && shape.format == layout.format))
        {
            return nullptr;
        }
        const std::size_t pixels = (std::size_t)width * (std::size_t)height;
        std::vector<unsigned char> whole(getNumBytes(shape.format, width, height));
        // raylib frees this itself, with C's free()
        unsigned char* pPixels = (unsigned char*)std::calloc(pixels, layout.size);
        if (!CORE_ASSERT(pPixels != nullptr) || !readTexture(id, whole.data()))
        {
            return pPixels;
        }
        const std::size_t wide = whole.size() / pixels;
        for (std::size_t i = 0; i < pixels; i++)
        {
            if (format < RL_PIXELFORMAT_UNCOMPRESSED_R8G8B8A8)
            {
                std::array<unsigned char, 4> pixel{};
                std::memcpy(pixel.data(), whole.data() + i * wide, pixel.size());
                narrowPixel(pixel, format, pPixels + i * layout.size);
                continue;
            }
            std::memcpy(pPixels + i * layout.size, whole.data() + i * wide, std::min(wide, layout.size));
        }
        return pPixels;
    }

    void rlTextureParameters(unsigned int id, int param, int value)
    {
        CORE_ASSERT(id != 0);
        Sampling sampling = getSampling(id);
        switch (param)
        {
        case RL_TEXTURE_WRAP_S:
            sampling.wrapX = toWrap(value);
            break;
        case RL_TEXTURE_WRAP_T:
            sampling.wrapY = toWrap(value);
            break;
        case RL_TEXTURE_MAG_FILTER:
            sampling.grow = value == RL_TEXTURE_FILTER_NEAREST ? Filter::NEAREST : Filter::LINEAR;
            break;
        case RL_TEXTURE_MIN_FILTER:
            setShrink(sampling, value);
            break;
        case RL_TEXTURE_FILTER_ANISOTROPIC:
            sampling.sharpness = std::clamp(value, 1, 16);
            break;
        case RL_TEXTURE_MIPMAP_BIAS_RATIO:
            sampling.levelOffset = (float)value / 100.0f;
            break;
        default:
            CORE_ASSERT(false);
            break;
        }
        setSampling(id, sampling);
    }

    void rlCubemapParameters(unsigned int id, int param, int value)
    {
        rlTextureParameters(id, param, value);
    }

    void rlActiveTextureSlot(int slot)
    {
        if (CORE_ASSERT(slot >= 0 && slot < (int)MAX_TEXTURES))
        {
            state().textureSlot = (std::size_t)slot;
        }
    }

    void rlEnableTexture(unsigned int id)
    {
        bindTexture(state().textureSlot, id);
    }

    void rlDisableTexture(void)
    {
        bindTexture(state().textureSlot, 0);
    }

    void rlEnableTextureCubemap(unsigned int id)
    {
        bindTexture(state().textureSlot, id);
    }

    void rlDisableTextureCubemap(void)
    {
        bindTexture(state().textureSlot, 0);
    }
}
