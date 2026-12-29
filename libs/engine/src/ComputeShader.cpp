#include "engine/ComputeShader.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <map>
#include <string>
#include <utility>

#include <raylib.h>
#include <rlgl.h>

#include "LiveReload.h"
#include "core/Assert.h"
#include "engine/Graphics.h"

namespace engine
{
    // What it was told is kept while files are watched, so that an edited one can be told the same
    struct ComputeShader::Data
    {
        struct Value
        {
            std::vector<std::byte> bytes;
            std::size_t itemSize = 0;
        };

        unsigned int id = 0;
        std::string text; // Empty when nothing is watched
        std::map<std::string, Value> values;
        std::map<std::string, std::pair<int, unsigned int>> given;

        explicit Data(unsigned int loaded) : id(loaded) {}
        ~Data();
        Data(const Data&) = delete;
        Data& operator=(const Data&) = delete;
    };

    namespace
    {
        enum Given
        {
            BUFFER,
            TEXTURE,
            PICTURE
        };

        std::vector<ComputeShader::Data*>& getLive()
        {
            static std::vector<ComputeShader::Data*> all;
            return all;
        }

        void giveTo(unsigned int shader, const char* pName, int kind, unsigned int id)
        {
            CORE_ASSERT(shader != 0 && id != 0);
            switch (kind)
            {
            case BUFFER:
                (void)graphics::giveBuffer(shader, pName, id);
                break;
            case TEXTURE:
                (void)graphics::giveTexture(shader, pName, id);
                break;
            default:
                CORE_ASSERT(kind == PICTURE);
                (void)graphics::givePicture(shader, pName, id);
                break;
            }
        }
    }

    ComputeShader::Data::~Data()
    {
        if (!text.empty())
        {
            const std::size_t erased = std::erase(getLive(), this);
            CORE_ASSERT(erased == 1);
        }
        if (id != 0 && IsWindowReady())
        {
            graphics::freeComputeShader(id);
        }
    }

    int live::replaceComputeShaders(const std::string& file, const std::string& made)
    {
        int count = 0;
        CORE_ASSERT(!made.empty());
        for (ComputeShader::Data* pData : getLive())
        {
            const unsigned int id = isMadeFrom(pData->text, file) ? graphics::makeComputeShader(made.c_str()) : 0;
            if (id == 0)
            {
                continue;
            }
            for (const std::pair<const std::string, ComputeShader::Data::Value>& each : pData->values)
            {
                const std::size_t itemSize = each.second.itemSize;
                CORE_ASSERT(itemSize > 0);
                (void)graphics::setComputeValue(id, each.first.c_str(), each.second.bytes.data(), itemSize, (int)(each.second.bytes.size() / itemSize));
            }
            for (const std::pair<const std::string, std::pair<int, unsigned int>>& each : pData->given)
            {
                giveTo(id, each.first.c_str(), each.second.first, each.second.second);
            }
            graphics::freeComputeShader(pData->id);
            pData->id = id;
            pData->text = made;
            count++;
        }
        return count;
    }

    ComputePicture::ComputePicture(int width, int height, bool isVivid)
    {
        if (!CORE_ASSERT(IsWindowReady()) || !CORE_ASSERT(width > 0 && height > 0) || !ComputeShader::isPossible())
        {
            return;
        }
        const graphics::Colors colors = isVivid ? graphics::Colors::UNBOUNDED : graphics::Colors::PLAIN;
        const int format = isVivid ? PIXELFORMAT_UNCOMPRESSED_R16G16B16A16 : PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
        mHandle = { graphics::makeComputePicture({ width, height }, colors), width, height, 1, format };
        if (mHandle.id != 0)
        {
            SetTextureFilter(mHandle, TEXTURE_FILTER_BILINEAR);
            SetTextureWrap(mHandle, TEXTURE_WRAP_CLAMP);
        }
    }

    ComputePicture::~ComputePicture()
    {
        if (mHandle.id != 0 && IsWindowReady())
        {
            graphics::freeComputePicture(mHandle.id);
        }
    }

    ComputePicture::ComputePicture(ComputePicture&& other) noexcept : mHandle(std::exchange(other.mHandle, {})), mIsSmooth(other.mIsSmooth)
    {
    }

    ComputePicture& ComputePicture::operator=(ComputePicture&& other) noexcept
    {
        std::swap(mHandle, other.mHandle);
        std::swap(mIsSmooth, other.mIsSmooth);
        return *this;
    }

    void ComputePicture::setRepeating(bool isRepeating)
    {
        CORE_ASSERT(IsWindowReady());
        mHandle.id != 0 ? SetTextureWrap(mHandle, isRepeating ? TEXTURE_WRAP_REPEAT : TEXTURE_WRAP_CLAMP) : void();
    }

    void ComputePicture::setSmooth(bool isSmooth)
    {
        if (isSmooth != mIsSmooth && mHandle.id != 0)
        {
            SetTextureFilter(mHandle, isSmooth ? TEXTURE_FILTER_BILINEAR : TEXTURE_FILTER_POINT);
            mIsSmooth = isSmooth;
        }
        CORE_ASSERT(mHandle.id == 0 || mIsSmooth == isSmooth);
    }

    bool ComputeShader::isPossible()
    {
        return IsWindowReady() && graphics::hasCompute();
    }

    ComputeShader::ComputeShader(const char* pText)
    {
        if (!CORE_ASSERT(pText != nullptr) || !CORE_ASSERT(IsWindowReady()) || !isPossible())
        {
            return;
        }
        const unsigned int id = graphics::makeComputeShader(pText);
        if (id == 0)
        {
            return;
        }
        mpData = std::make_unique<Data>(id);
        if (live::isOn())
        {
            mpData->text = pText;
            getLive().push_back(mpData.get());
        }
    }

    ComputeShader::ComputeShader() = default;
    ComputeShader::~ComputeShader() = default;
    ComputeShader::ComputeShader(ComputeShader&& other) noexcept = default;
    ComputeShader& ComputeShader::operator=(ComputeShader&& other) noexcept = default;

    void ComputeShader::send(const char* pName, const void* pValues, std::size_t itemSize, std::size_t count)
    {
        CORE_ASSERT(pName != nullptr);
        if (!CORE_ASSERT(isLoaded()) || count == 0)
        {
            return;
        }
        if (!mpData->text.empty())
        {
            Data::Value& kept = mpData->values[pName];
            const std::byte* pBytes = static_cast<const std::byte*>(pValues);
            kept.bytes.assign(pBytes, pBytes + itemSize * count);
            kept.itemSize = itemSize;
        }
        (void)graphics::setComputeValue(mpData->id, pName, pValues, itemSize, (int)count);
    }

    void ComputeShader::give(const char* pName, int kind, unsigned int id)
    {
        if (!CORE_ASSERT(isLoaded()) || !CORE_ASSERT(id != 0))
        {
            return;
        }
        if (!mpData->text.empty())
        {
            mpData->given[pName] = { kind, id };
        }
        giveTo(mpData->id, pName, kind, id);
    }

    void ComputeShader::set(const char* pName, int value)
    {
        send(pName, &value, sizeof(value), 1);
    }

    void ComputeShader::set(const char* pName, float value)
    {
        send(pName, &value, sizeof(value), 1);
    }

    void ComputeShader::set(const char* pName, Vector2 value)
    {
        send(pName, &value, sizeof(value), 1);
    }

    void ComputeShader::set(const char* pName, Vector3 value)
    {
        send(pName, &value, sizeof(value), 1);
    }

    void ComputeShader::set(const char* pName, Vector4 value)
    {
        send(pName, &value, sizeof(value), 1);
    }

    void ComputeShader::set(const char* pName, const Matrix& m)
    {
        const std::array<float, 16> values = { m.m0, m.m1, m.m2, m.m3, m.m4, m.m5, m.m6, m.m7, m.m8, m.m9, m.m10, m.m11, m.m12, m.m13, m.m14, m.m15 };
        send(pName, values.data(), sizeof(values), 1);
    }

    void ComputeShader::set(const char* pName, std::span<const float> values)
    {
        send(pName, values.data(), sizeof(float), values.size());
    }

    void ComputeShader::set(const char* pName, std::span<const Vector4> values)
    {
        send(pName, values.data(), sizeof(Vector4), values.size());
    }

    void ComputeShader::set(const char* pName, const ComputeBuffer& buffer)
    {
        give(pName, BUFFER, buffer.getId());
    }

    void ComputeShader::set(const char* pName, const TextureHandle& texture)
    {
        give(pName, TEXTURE, texture.id);
    }

    void ComputeShader::set(const char* pName, const ComputePicture& picture)
    {
        give(pName, PICTURE, picture.getHandle().id);
    }

    void ComputeShader::run(int x, int y, int z) const
    {
        if (!CORE_ASSERT(isLoaded()) || !CORE_ASSERT(x >= 0 && y >= 0 && z >= 0))
        {
            return;
        }
        rlDrawRenderBatchActive(); // What it's to come after
        graphics::compute(mpData->id, { (std::uint32_t)x, (std::uint32_t)y, (std::uint32_t)z });
    }
}
