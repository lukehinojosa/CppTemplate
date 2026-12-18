#pragma once

#include <array>
#include <string>

#include <engine/SoundField.h>

// Listens to one sound for a while with each way of following echoes, to see how far they agree and how much each
// wavers from one picture to the next. Stay still while it does.
class Comparison
{
public:
    void start(engine::SoundField& field);
    void update(engine::SoundField& field, engine::SoundHandle sound);
    [[nodiscard]] bool isRunning() const { return mRound < ROUNDS; }
    // What it has found, or an empty line for what it hasn't
    const std::string& getLine(std::size_t round) const { return mLines[round]; }

    static constexpr std::size_t ROUNDS = 4;

private:
    void begin(engine::SoundField& field);
    void finish();

    std::array<std::string, ROUNDS> mLines;
    std::size_t mRound = ROUNDS;
    std::uint32_t mLastPicture = 0;
    int mCount = 0; // Pictures this round
    double mSum = 0.0; // Of decibels, and of their squares
    double mSquares = 0.0;
    double mMilliseconds = 0.0;
    engine::EchoTracing mUsualTracing = engine::EchoTracing::PROCESSOR;
    acoustics::SpaceSettings mUsual;
};
