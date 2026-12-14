#include "engine/Texture.h"

#include <utility>

#include <raylib.h>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        // raylib reads and draws straight into our pixels through this, so it mustn't be asked to resize or free them
        ::Image borrow(std::span<const Color> pixels, int width, int height)
        {
            CORE_ASSERT(pixels.size() == (std::size_t)width * (std::size_t)height);
            return { const_cast<Color*>(pixels.data()), width, height, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
        }

        // Frees raylib's picture afterwards
        std::vector<Color> takePixels(::Image image)
        {
            ImageFormat(&image, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
            const Color* pPixels = (const Color*)image.data;
            std::vector<Color> pixels;
            if (CORE_ASSERT(pPixels != nullptr))
            {
                pixels.assign(pPixels, pPixels + (std::size_t)image.width * (std::size_t)image.height);
            }
            UnloadImage(image);
            return pixels;
        }
    }

    Image::Image(int width, int height, Color fill)
    {
        if (!CORE_ASSERT(width > 0 && height > 0))
        {
            return;
        }
        mWidth = width;
        mHeight = height;
        mPixels.assign((std::size_t)width * (std::size_t)height, fill);
    }

    Image::Image(const std::string& path)
    {
        const ::Image image = LoadImage(path.c_str());
        if (image.data == nullptr)
        {
            return;
        }
        mWidth = image.width;
        mHeight = image.height;
        mPixels = takePixels(image);
    }

    Color Image::getPixel(int x, int y) const
    {
        if (!CORE_ASSERT(x >= 0 && x < mWidth) || !CORE_ASSERT(y >= 0 && y < mHeight))
        {
            return BLANK;
        }
        return mPixels[(std::size_t)y * (std::size_t)mWidth + (std::size_t)x];
    }

    void Image::setPixel(int x, int y, Color color)
    {
        if (x >= 0 && x < mWidth && y >= 0 && y < mHeight)
        {
            mPixels[(std::size_t)y * (std::size_t)mWidth + (std::size_t)x] = color;
        }
    }

    void Image::fillCircle(int x, int y, int radius, Color color)
    {
        if (!CORE_ASSERT(!isEmpty()) || !CORE_ASSERT(radius >= 0))
        {
            return;
        }
        ::Image image = borrow(mPixels, mWidth, mHeight);
        ImageDrawCircle(&image, x, y, radius, color);
    }

    void Image::fillTriangle(Vector2 a, Vector2 b, Vector2 c, Color color)
    {
        if (!CORE_ASSERT(!isEmpty()))
        {
            return;
        }
        ::Image image = borrow(mPixels, mWidth, mHeight);
        ImageDrawTriangle(&image, a, b, c, color);
    }

    void Image::resize(int width, int height)
    {
        if (!CORE_ASSERT(!isEmpty()) || !CORE_ASSERT(width > 0 && height > 0))
        {
            return;
        }
        ::Image image = ImageCopy(borrow(mPixels, mWidth, mHeight));
        ImageResize(&image, width, height);
        mWidth = image.width;
        mHeight = image.height;
        mPixels = takePixels(image);
    }

    bool Image::save(const std::string& path) const
    {
        return CORE_ASSERT(!isEmpty()) && ExportImage(borrow(mPixels, mWidth, mHeight), path.c_str());
    }

    Texture::Texture(const std::string& path)
    {
        if (CORE_ASSERT(IsWindowReady()))
        {
            mHandle = LoadTexture(path.c_str());
        }
    }

    Texture::Texture(const Image& image)
    {
        if (CORE_ASSERT(IsWindowReady()) && CORE_ASSERT(!image.isEmpty()))
        {
            mHandle = LoadTextureFromImage(borrow(image.getPixels(), image.getWidth(), image.getHeight()));
        }
    }

    Texture::Texture(int width, int height, PixelKind kind)
    {
        if (!CORE_ASSERT(IsWindowReady()) || !CORE_ASSERT(width > 0 && height > 0))
        {
            return;
        }
        ::Image blank = GenImageColor(width, height, BLACK);
        if (kind == PixelKind::GRAY)
        {
            ImageFormat(&blank, PIXELFORMAT_UNCOMPRESSED_GRAYSCALE);
        }
        mHandle = LoadTextureFromImage(blank);
        UnloadImage(blank);
    }

    Texture::~Texture()
    {
        // Closing the window has already freed everything on the graphics card
        if (isLoaded() && IsWindowReady())
        {
            UnloadTexture(mHandle);
        }
    }

    Texture::Texture(Texture&& other) noexcept : mHandle(std::exchange(other.mHandle, {}))
    {
    }

    Texture& Texture::operator=(Texture&& other) noexcept
    {
        Texture taken(std::move(other));
        std::swap(mHandle, taken.mHandle);
        return *this;
    }

    void Texture::update(std::span<const std::byte> pixels)
    {
        if (!CORE_ASSERT(isLoaded()) ||
            !CORE_ASSERT((int)pixels.size() >= GetPixelDataSize(mHandle.width, mHandle.height, mHandle.format)))
        {
            return;
        }
        UpdateTexture(mHandle, pixels.data());
    }

    void Texture::setSmoothing(Smoothing smoothing)
    {
        if (!CORE_ASSERT(isLoaded()))
        {
            return;
        }
        if (smoothing == Smoothing::MIPMAPS)
        {
            GenTextureMipmaps(&mHandle);
            SetTextureFilter(mHandle, TEXTURE_FILTER_TRILINEAR);
            return;
        }
        SetTextureFilter(mHandle, smoothing == Smoothing::NONE ? TEXTURE_FILTER_POINT : TEXTURE_FILTER_BILINEAR);
    }

    void Texture::setRepeating(bool isRepeating)
    {
        if (CORE_ASSERT(isLoaded()))
        {
            SetTextureWrap(mHandle, isRepeating ? TEXTURE_WRAP_REPEAT : TEXTURE_WRAP_CLAMP);
        }
    }
}
