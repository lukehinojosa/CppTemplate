#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace engine
{
    // Goes through a file's bytes in order. Past the end it gives noughts, and says so afterwards.
    class ByteReader
    {
    public:
        explicit ByteReader(std::span<const unsigned char> bytes) : mBytes(bytes) {}

        int readByte();
        int readWord(); // Two bytes, never below nought
        int readShort(); // Two that can be
        std::uint32_t readLong(); // Four
        std::string readText(); // After how long it is
        void skip(std::size_t bytes);
        // The next few by themselves, moving past them
        std::span<const unsigned char> take(std::size_t bytes);
        std::span<const unsigned char> takeRest() { return take(mBytes.size() - mAt); }

        [[nodiscard]] bool isAtEnd() const { return mAt >= mBytes.size(); }
        [[nodiscard]] bool isShort() const { return mIsShort; } // More was asked for than there was

    private:
        std::span<const unsigned char> mBytes;
        std::size_t mAt = 0;
        bool mIsShort = false;
    };

    // Puts a file's bytes together in order
    class ByteWriter
    {
    public:
        void writeByte(int value) { mBytes.push_back((unsigned char)value); }
        void writeWord(int value);
        void writeLong(std::uint32_t value);
        void writeText(const std::string& text);
        void writeZeros(std::size_t count) { mBytes.insert(mBytes.end(), count, 0); }
        void write(std::span<const unsigned char> bytes) { mBytes.insert(mBytes.end(), bytes.begin(), bytes.end()); }

        std::size_t getSize() const { return mBytes.size(); }
        const std::vector<unsigned char>& getBytes() const { return mBytes; }

    private:
        std::vector<unsigned char> mBytes;
    };

    // Smaller, for a file
    std::vector<unsigned char> deflate(std::span<const unsigned char> bytes);

    // What was made smaller for a file, back as it was. Empty unless it comes to exactly that many bytes.
    std::vector<unsigned char> inflate(std::span<const unsigned char> packed, std::size_t bytes);
}
