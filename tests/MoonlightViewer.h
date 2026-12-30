#pragma once

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// Puts pictures together again from the packets they were sent in, going by what's known of the Moonlight app
class PictureReader
{
public:
    struct Picture
    {
        std::uint32_t number = 0;
        std::vector<std::uint8_t> bytes;
        bool isWhole = false;
        int madeUp = 0; // Packets that were lost, and worked out from the rest
    };

    // Gives the picture that this was the last missing part of
    std::optional<Picture> take(const std::vector<std::uint8_t>& packet);
    bool isRight() const { return mIsRight; } // Whether everything made sense so far

private:
    struct Block
    {
        std::map<std::size_t, std::vector<std::uint8_t>> pieces;
        std::size_t count = 0;
        std::size_t extras = 0;
    };

    std::vector<std::vector<std::uint8_t>> makeUp(const Block& block, int& madeUp);
    std::optional<Picture> finish(std::size_t blocks);
    void expect(bool isTrue) { mIsRight = mIsRight && isTrue; }

    std::map<std::size_t, Block> mBlocks;
    std::uint32_t mNumber = 0;
    bool mIsDone = true;
    bool mIsRight = true;
};

// Puts sound together again from its packets, as Moonlight does
class SoundReader
{
public:
    SoundReader(std::vector<std::uint8_t> key, std::uint32_t number);
    ~SoundReader();

    void take(const std::vector<std::uint8_t>& packet);
    // What's in the packets so far, with a number for each ear by turns. Those that are lost for good are left out.
    std::vector<float> read();
    int getMadeUp() const { return mMadeUp; }
    int getLost() const { return mLost; }
    bool isRight() const { return mIsRight; }

private:
    struct Block
    {
        std::map<std::size_t, std::vector<std::uint8_t>> pieces;
        std::map<std::size_t, std::vector<std::uint8_t>> extras;
    };

    void makeUp(Block& block);
    std::vector<std::uint8_t> open(const std::vector<std::uint8_t>& secret, std::uint32_t number);
    void expect(bool isTrue) { mIsRight = mIsRight && isTrue; }

    std::vector<std::uint8_t> mKey;
    std::uint32_t mNumber = 0;
    std::map<std::uint32_t, Block> mBlocks; // By the number of the first packet
    void* mpDecoder = nullptr;
    int mMadeUp = 0;
    int mLost = 0;
    bool mIsRight = true;
};

// Starts a game at a computer on this one, and is shown it. It has to be paired already.
class MoonlightViewer
{
public:
    MoonlightViewer();
    ~MoonlightViewer();

    // Empty when it worked, or what the computer said
    std::string start(std::uint16_t port, const std::string& game, const std::string& mode, const std::string& command = "launch");
    // For a moment. Give it time often enough, as nothing arrives otherwise.
    void update();
    std::vector<PictureReader::Picture> takePictures();
    // Everything that was heard since it started
    std::vector<float> hear();
    int countMadeUpSound() const;
    void tell(std::uint16_t kind, const std::vector<std::uint8_t>& body);
    // What the computer said meanwhile, each beginning with which kind it is and how long
    std::vector<std::vector<std::uint8_t>> takeMessages();
    // Loses every so many packets on the way, or none
    void setLoss(int every);
    void leave();

    [[nodiscard]] bool isConnected() const;
    [[nodiscard]] bool isRight() const;
    // Whether the computer said that it's over
    [[nodiscard]] bool isEnded() const;

private:
    struct Impl;
    std::unique_ptr<Impl> mpImpl;
};
