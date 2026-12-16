#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <span>

// What goes in a crash report. All of it is in plain arrays that never move, as little else can be trusted by then.
namespace engine
{
    // Text that's added to without asking for memory. What doesn't fit is left out.
    class CrashText
    {
    public:
        void clear() { mLength = 0; }
        void add(const char* pText);
        void addNumber(unsigned long long number);
        void addAddress(unsigned long long address);
        const char* getText() const { return mText.data(); }
        std::size_t getLength() const { return mLength; }

    private:
        std::array<char, 64 * 1024> mText{};
        std::size_t mLength = 0;
    };

    // One function that was running
    struct CrashFrame
    {
        std::array<char, 400> text{};
    };

    class CrashNotes
    {
    public:
        void begin(const char* pTitle, const char* pVersion, const char* pStarted);
        void setFact(const char* pName, const char* pValue);
        void addLine(const char* pLevel, const char* pText);
        // Everything, with why it stopped and where
        void write(CrashText& text, const char* pReason, std::span<const CrashFrame> frames) const;

    private:
        static constexpr std::size_t LENGTH = 220;
        static constexpr std::size_t FIRST_LINES = 60; // Which say what the computer and its graphics card are
        static constexpr std::size_t LAST_LINES = 80;
        static constexpr std::size_t MAX_FACTS = 24;
        using Line = std::array<char, LENGTH>;

        struct Fact
        {
            std::array<char, 48> name{};
            Line value{};
        };

        void writeLines(CrashText& text) const;
        static void copy(std::span<char> to, const char* pText);

        Line mTitle{};
        Line mVersion{};
        Line mStarted{};
        double mStartSeconds = 0.0;
        std::array<Fact, MAX_FACTS> mFacts{};
        std::atomic<std::size_t> mFactCount{ 0 };
        std::array<Line, FIRST_LINES> mFirst{};
        std::array<Line, LAST_LINES> mLast{};
        std::atomic<std::size_t> mLineCount{ 0 };
    };

    CrashNotes& getCrashNotes();

    // Where a platform puts what it has to say, made beforehand
    struct CrashPlace
    {
        std::array<char, 512> folder{};
        std::array<char, 512> file{};
        std::array<char, 512> dump{}; // For what a debugger can open, where there is such a thing
    };

    // In CrashWindows.cpp, CrashPosix.cpp and CrashWeb.cpp, of which only one is built
    void watchForCrashes(const CrashPlace& place);
}
