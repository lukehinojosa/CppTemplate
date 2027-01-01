#pragma once

#include <cstddef>
#include <memory>
#include <span>
#include <type_traits>

namespace engine
{
    // A list of numbers or structs that compute shaders read and write, kept by the graphics card. In the shader it's a
    // StructuredBuffer, or a RWStructuredBuffer to write to, of a struct laid out the same: give each float3 a float after it.
    class ComputeBuffer
    {
    public:
        ComputeBuffer() = default;
        // All zeros
        ComputeBuffer(std::size_t count, std::size_t itemSize) : ComputeBuffer(count, itemSize, nullptr) {}
        template<typename T> explicit ComputeBuffer(std::span<const T> items) : ComputeBuffer(items.size(), sizeof(T), items.data()) { static_assert(IS_PLAIN<T>); }
        ~ComputeBuffer();
        ComputeBuffer(ComputeBuffer&& other) noexcept;
        ComputeBuffer& operator=(ComputeBuffer&& other) noexcept;

        // False where there are no compute shaders; see ComputeShader::isPossible()
        [[nodiscard]] bool isLoaded() const { return mId != 0; }
        std::size_t getCount() const { return mCount; }
        std::size_t getItemSize() const { return mItemSize; }

        // Replaces some of it, after whatever has been computed so far
        template<typename T> void set(std::span<const T> items, std::size_t first = 0)
        {
            static_assert(IS_PLAIN<T>);
            write(items.data(), items.size(), sizeof(T), first);
        }
        // Reads some of it back without holding anything up: ask for it, then try each frame until take() says it's there.
        // Asking again before that does nothing.
        void ask(std::size_t first, std::size_t count);
        [[nodiscard]] bool isOnItsWay() const { return mAsked > 0; }
        template<typename T> [[nodiscard]] bool take(std::span<T> items)
        {
            static_assert(IS_PLAIN<T>);
            return finish(items.data(), items.size_bytes(), false);
        }
        // At once, which holds up the game until the graphics card has done all it was told. For tools and tests.
        template<typename T> [[nodiscard]] bool read(std::span<T> items, std::size_t first = 0)
        {
            static_assert(IS_PLAIN<T>);
            mAsked = 0;
            ask(first, items.size());
            return finish(items.data(), items.size_bytes(), true);
        }

        // The graphics card's number for it, for drawing with. Don't keep it longer than this.
        unsigned int getId() const { return mId; }

    private:
        template<typename T> static constexpr bool IS_PLAIN = std::is_trivially_copyable_v<T> && sizeof(T) % 4 == 0;

        ComputeBuffer(std::size_t count, std::size_t itemSize, const void* pData);
        void write(const void* pData, std::size_t count, std::size_t itemSize, std::size_t first);
        [[nodiscard]] bool finish(void* pData, std::size_t size, bool waits);

        unsigned int mId = 0;
        unsigned int mReader = 0;
        std::size_t mReaderSize = 0;
        std::size_t mAsked = 0; // Bytes on their way
        std::size_t mCount = 0;
        std::size_t mItemSize = 0;
    };
}
