#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

// Writes .aseprite files a piece at a time, as Aseprite's own description of them says to
class AsepriteWriter
{
public:
    using Bytes = std::vector<unsigned char>;

    AsepriteWriter(int width, int height, int bits, int clear = 0) : mWidth(width), mHeight(height), mBits(bits), mClear(clear) {}

    void startFrame(int milliseconds) { mFrames.push_back({ milliseconds, {} }); }

    void addLayer(const std::string& name, int flags, int kind = 0, int depth = 0, int mixing = 0, int strength = 255)
    {
        Bytes chunk;
        addWords(chunk, { flags, kind, depth, 0, 0, mixing });
        chunk.push_back((unsigned char)strength);
        chunk.insert(chunk.end(), 3, 0);
        addText(chunk, name);
        if (kind == 2)
        {
            addLong(chunk, 0);
        }
        addChunk(0x2004, chunk);
    }

    void addCel(int layer, int x, int y, int width, int height, const Bytes& pixels, bool isPacked = true, int strength = 255)
    {
        Bytes chunk = startCel(layer, x, y, strength, isPacked ? 2 : 0);
        addWords(chunk, { width, height });
        const Bytes rest = isPacked ? pack(pixels) : pixels;
        chunk.insert(chunk.end(), rest.begin(), rest.end());
        addChunk(0x2005, chunk);
    }

    void addLinkedCel(int layer, int frame)
    {
        Bytes chunk = startCel(layer, 0, 0, 255, 1);
        addWords(chunk, { frame });
        addChunk(0x2005, chunk);
    }

    void addTileCel(int layer, int width, int height, const std::vector<std::uint32_t>& tiles)
    {
        Bytes chunk = startCel(layer, 0, 0, 255, 3);
        addWords(chunk, { width, height, 32 });
        for (const std::uint32_t mask : { 0x1fffffffu, 0x80000000u, 0x40000000u, 0x20000000u })
        {
            addLong(chunk, mask);
        }
        chunk.insert(chunk.end(), 10, 0);
        Bytes places;
        for (const std::uint32_t tile : tiles)
        {
            addLong(places, tile);
        }
        const Bytes packed = pack(places);
        chunk.insert(chunk.end(), packed.begin(), packed.end());
        addChunk(0x2005, chunk);
    }

    void addTileSet(int count, int width, int height, const Bytes& pixels)
    {
        Bytes chunk;
        addLong(chunk, 0);
        addLong(chunk, 2);
        addLong(chunk, (std::uint32_t)count);
        addWords(chunk, { width, height, 1 });
        chunk.insert(chunk.end(), 14, 0);
        addText(chunk, "tiles");
        const Bytes packed = pack(pixels);
        addLong(chunk, (std::uint32_t)packed.size());
        chunk.insert(chunk.end(), packed.begin(), packed.end());
        addChunk(0x2023, chunk);
    }

    void addPalette(const std::vector<Bytes>& colors)
    {
        Bytes chunk;
        addLong(chunk, (std::uint32_t)colors.size());
        addLong(chunk, 0);
        addLong(chunk, (std::uint32_t)colors.size() - 1);
        chunk.insert(chunk.end(), 8, 0);
        for (const Bytes& color : colors)
        {
            addWords(chunk, { 0 });
            chunk.insert(chunk.end(), color.begin(), color.end());
        }
        addChunk(0x2019, chunk);
    }

    // Any part there is, such as a note about the one before it
    void addPart(int kind, const Bytes& bytes) { addChunk(kind, bytes); }

    void addTag(const std::string& name, int from, int to, int direction, int repeats = 0)
    {
        Bytes chunk;
        addWords(chunk, { 1 });
        chunk.insert(chunk.end(), 8, 0);
        addWords(chunk, { from, to });
        chunk.push_back((unsigned char)direction);
        addWords(chunk, { repeats });
        chunk.insert(chunk.end(), 10, 0);
        addText(chunk, name);
        addChunk(0x2018, chunk);
    }

    Bytes write() const
    {
        Bytes body;
        for (const Frame& frame : mFrames)
        {
            addLong(body, (std::uint32_t)frame.chunks.size() + 16);
            addWords(body, { 0xF1FA, 1, frame.milliseconds, 0, 0, 0 });
            body.insert(body.end(), frame.chunks.begin(), frame.chunks.end());
        }
        Bytes file;
        addLong(file, (std::uint32_t)body.size() + 128);
        addWords(file, { 0xA5E0, (int)mFrames.size(), mWidth, mHeight, mBits });
        addLong(file, 1);
        file.insert(file.end(), 10, 0);
        file.push_back((unsigned char)mClear);
        file.resize(128);
        file.insert(file.end(), body.begin(), body.end());
        return file;
    }

private:
    struct Frame
    {
        int milliseconds = 100;
        Bytes chunks;
    };

    static void addWords(Bytes& to, const std::vector<int>& words)
    {
        const std::size_t start = to.size();
        to.resize(start + words.size() * 2);
        for (std::size_t i = 0; i < words.size(); i++)
        {
            to[start + i * 2] = (unsigned char)((unsigned int)words[i] & 255u);
            to[start + i * 2 + 1] = (unsigned char)(((unsigned int)words[i] >> 8u) & 255u);
        }
    }

    static void addLong(Bytes& to, std::uint32_t value)
    {
        addWords(to, { (int)(value & 0xffffu), (int)(value >> 16u) });
    }

    static void addText(Bytes& to, const std::string& text)
    {
        addWords(to, { (int)text.size() });
        to.insert(to.end(), text.begin(), text.end());
    }

    static Bytes startCel(int layer, int x, int y, int strength, int kind)
    {
        Bytes chunk;
        addWords(chunk, { layer, x, y });
        chunk.push_back((unsigned char)strength);
        addWords(chunk, { kind, 0 });
        chunk.insert(chunk.end(), 5, 0);
        return chunk;
    }

    // In the way that such files are, though no smaller
    static Bytes pack(const Bytes& bytes)
    {
        Bytes packed = { 0x78, 0x01, 0x01 };
        addWords(packed, { (int)bytes.size(), (int)(~(unsigned int)bytes.size() & 0xffffu) });
        packed.insert(packed.end(), bytes.begin(), bytes.end());
        packed.insert(packed.end(), 4, 0);
        return packed;
    }

    void addChunk(int kind, const Bytes& chunk)
    {
        Bytes& to = mFrames.back().chunks;
        addLong(to, (std::uint32_t)chunk.size() + 6);
        addWords(to, { kind });
        to.insert(to.end(), chunk.begin(), chunk.end());
    }

    int mWidth = 0;
    int mHeight = 0;
    int mBits = 32;
    int mClear = 0;
    std::vector<Frame> mFrames;
};
