#include "engine/Texture.h"

#include <algorithm>
#include <map>
#include <memory>
#include <optional>
#include <utility>

#include <raylib.h>

#include "LiveReload.h"
#include "core/Assert.h"
#include "engine/FileChoices.h"
#include "engine/LayeredPicture.h"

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

        // By the number the graphics card knows them by, which stays the same wherever they're moved to
        struct LiveTexture
        {
            TextureHandle handle{};
            std::string path;
            live::Watch watch;
        };
        using LiveTextures = std::map<unsigned int, LiveTexture>;

        LiveTextures& getLiveTextures()
        {
            static LiveTextures textures;
            return textures;
        }

        void replacePixels(unsigned int id, const Image& image)
        {
            const auto it = getLiveTextures().find(id);
            if (it == getLiveTextures().end() || !CORE_ASSERT(!image.isEmpty()))
            {
                return; // It went while this was being read
            }
            TextureHandle& handle = it->second.handle;
            CORE_ASSERT(handle.width > 0 && handle.height > 0);
            ::Image fitted = ImageCopy(borrow(image.getPixels(), image.getWidth(), image.getHeight()));
            if (fitted.width != handle.width || fitted.height != handle.height)
            {
                TraceLog(LOG_WARNING, "LIVE: %s is another size, so it's only as sharp as before until the game starts again", it->second.path.c_str());
                ImageResize(&fitted, handle.width, handle.height);
            }
            ImageFormat(&fitted, handle.format);
            UpdateTexture(handle, fitted.data);
            UnloadImage(fitted);
            if (handle.mipmaps > 1)
            {
                GenTextureMipmaps(&handle);
            }
            const std::optional<bool> isSmooth = FileChoices::read(it->second.path).isSmooth;
            if (isSmooth.has_value())
            {
                SetTextureFilter(handle, *isSmooth ? TEXTURE_FILTER_BILINEAR : TEXTURE_FILTER_POINT);
            }
            TraceLog(LOG_INFO, "LIVE: loaded %s again", it->second.path.c_str());
        }

        void readAgain(unsigned int id, const std::string& path)
        {
            const std::shared_ptr<Image> pImage = std::make_shared<Image>();
            const auto read = [pImage, path]
            {
                *pImage = Image(path);
                return !pImage->isEmpty();
            };
            const auto finish = [pImage, id]
            {
                replacePixels(id, *pImage);
                return true;
            };
            CORE_ASSERT(id != 0);
            CORE_ASSERT(!path.empty());
            live::getLoader().run(path, read, finish);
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
        if (LayeredPicture::isOne(path)) // As its first frame looks
        {
            const core::Result<LayeredPicture> file = LayeredPicture::read(path, 1);
            if (file.isOk() && CORE_ASSERT(!file.getValue().frames.empty()))
            {
                *this = file.getValue().mix(0);
                return;
            }
            TraceLog(LOG_WARNING, "IMAGE: couldn't read %s: %s", path.c_str(), file.getError().c_str());
            return;
        }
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

    void Image::paste(const Image& other, int x, int y)
    {
        CORE_ASSERT(this != &other);
        const int left = std::clamp(x, 0, mWidth);
        const int right = std::clamp(x + other.mWidth, left, mWidth);
        const int top = std::clamp(y, 0, mHeight);
        const int bottom = std::clamp(y + other.mHeight, top, mHeight);
        for (int row = top; row < bottom && right > left; row++)
        {
            const auto from = other.mPixels.begin() + (std::ptrdiff_t)(row - y) * other.mWidth + (left - x);
            std::copy_n(from, right - left, mPixels.begin() + (std::ptrdiff_t)row * mWidth + left);
        }
        CORE_ASSERT(mPixels.size() == (std::size_t)mWidth * (std::size_t)mHeight);
    }

    Image Image::getPart(int x, int y, int width, int height) const
    {
        CORE_ASSERT(width > 0 && height > 0);
        const int left = std::clamp(x, 0, mWidth);
        const int top = std::clamp(y, 0, mHeight);
        const int right = std::clamp(x + width, left, mWidth);
        const int bottom = std::clamp(y + height, top, mHeight);
        if (right == left || bottom == top)
        {
            return {};
        }
        Image part(right - left, bottom - top, BLANK);
        for (int row = top; row < bottom; row++)
        {
            for (int column = left; column < right; column++)
            {
                part.setPixel(column - left, row - top, getPixel(column, row));
            }
        }
        CORE_ASSERT(!part.isEmpty());
        return part;
    }

    bool Image::save(const std::string& path) const
    {
        return CORE_ASSERT(!isEmpty()) && ExportImage(borrow(mPixels, mWidth, mHeight), path.c_str());
    }

    Image readPicture(const TextureHandle& picture, bool isBottomUp)
    {
        if (picture.id == 0 || !CORE_ASSERT(picture.width > 0 && picture.height > 0))
        {
            return {};
        }
        ::Image read = LoadImageFromTexture(picture);
        if (!IsImageValid(read))
        {
            return {};
        }
        Image image(read.width, read.height, BLANK);
        const std::vector<Color> pixels = takePixels(read);
        const std::span<Color> places = image.getPixels();
        const std::size_t row = (std::size_t)image.getWidth();
        const std::size_t rows = (std::size_t)image.getHeight();
        CORE_ASSERT(pixels.size() == places.size());
        for (std::size_t y = 0; y < rows; y++)
        {
            const std::size_t from = isBottomUp ? rows - 1 - y : y;
            std::copy_n(pixels.begin() + (std::ptrdiff_t)(from * row), row, places.begin() + (std::ptrdiff_t)(y * row));
        }
        return image;
    }

    Texture::Texture(const std::string& path)
    {
        if (!CORE_ASSERT(IsWindowReady()))
        {
            return;
        }
        if (!live::isOn() && !LayeredPicture::isOne(path))
        {
            mHandle = LoadTexture(path.c_str());
            return;
        }
        // With room for see-through parts, which it may be given while the game runs
        const Image image(path);
        if (!image.isEmpty())
        {
            *this = Texture(image);
            reloadWhenEdited(path);
        }
    }

    void Texture::reloadWhenEdited(const std::string& path)
    {
        if (!live::isOn() || !CORE_ASSERT(isLoaded()))
        {
            return;
        }
        CORE_ASSERT(!path.empty());
        const unsigned int id = mHandle.id;
        getLiveTextures()[id] = { mHandle, path, live::Watch(path, [id, path] { readAgain(id, path); }) };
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
            if (live::isOn())
            {
                getLiveTextures().erase(mHandle.id);
            }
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

    void Texture::updatePart(int x, int y, int width, int height, std::span<const Color> pixels)
    {
        const bool isIn = x >= 0 && y >= 0 && width > 0 && height > 0 && x + width <= mHandle.width && y + height <= mHandle.height;
        if (!CORE_ASSERT(isIn) || !CORE_ASSERT(mHandle.format == PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 && pixels.size() == (std::size_t)width * (std::size_t)height))
        {
            return;
        }
        UpdateTextureRec(mHandle, { (float)x, (float)y, (float)width, (float)height }, pixels.data());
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
            const auto it = live::isOn() ? getLiveTextures().find(mHandle.id) : getLiveTextures().end();
            if (it != getLiveTextures().end())
            {
                it->second.handle = mHandle;
            }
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
