#pragma once

#include <array>
#include <cstddef>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "Graphics.h"

namespace engine
{
    // Where the time of each frame goes, for the processor and the graphics card, part by part. Whatever a CostPart is made
    // for counts, and parts can be inside others. While nothing measures they cost next to nothing.
    class FrameCosts
    {
    public:
        // How long one part took for each frame, in seconds, with all that's inside it
        struct Cost
        {
            std::string name;
            int depth = 0; // How many parts it's inside
            double processor = 0.0;
            double graphics = 0.0;
        };
        // How many of something there were, such as patches of light
        struct Tally
        {
            std::string name;
            double count = 0.0;
        };
        // As it was over the last half a second or so. The first is the whole frame, and each comes before what's inside it.
        struct Summary
        {
            std::vector<Cost> costs{};
            std::vector<Tally> tallies{};
            bool hasGraphics = false; // Whether the card said how long the whole took
            bool hasGraphicsParts = false; // And how long each part did
            int number = 0; // Of summaries so far
        };
        // The newest last, in seconds
        using History = std::vector<float>;

        ~FrameCosts();
        FrameCosts() = default;
        FrameCosts(const FrameCosts&) = delete;
        FrameCosts& operator=(const FrameCosts&) = delete;

        // Around everything that counts. In between, this is the one that's found by getCurrent().
        void beginFrame();
        void endFrame();
        // The card is a few frames behind, so its times come by themselves. The parts are numbered as they were split.
        void addGraphics(double seconds, std::span<const double> parts);
        // How many there were in a frame, which is averaged like the times. Only between beginFrame() and endFrame().
        void count(std::string_view name, double count);
        void forget();
        // What another program measured, in place of what's here
        void show(Summary summary, History processor, History graphics);

        const Summary& getSummary() const { return mSummary; }
        const History& getProcessorHistory() const { return mProcessorHistory; }
        const History& getGraphicsHistory() const { return mGraphicsHistory; }

        // The one that measures now, or null, which is nearly always
        [[nodiscard]] static FrameCosts* getCurrent();

    private:
        friend class CostPart;

        static constexpr std::size_t MOST_PARTS = 128;
        static constexpr std::size_t MOST_DEEP = 16;
        static constexpr std::size_t MOST_KEPT = 240; // Frames
        static constexpr int NONE = -1;

        struct Part
        {
            std::string name;
            int inside = NONE;
            int slot = NONE; // Its number to the card's timer, if it has one
            int uses = 0; // Since the last summary
            double processor = 0.0; // All of that time together
            double graphics = 0.0; // The same, without what's inside
        };
        struct Counted
        {
            Tally all; // Of the frames that said
            int frames = 0;
        };
        struct Open
        {
            int part = NONE;
            int slot = 0; // What's drawn counts as
            double start = 0.0;
        };

        void open(std::string_view name, bool isDrawn);
        void close();
        int findPart(std::string_view name, int inside, bool isDrawn);
        void split(int slot) const;
        void summarize(double now);
        // Each before what's inside it
        std::vector<int> listInOrder() const;
        static void keep(History& history, double seconds);

        std::vector<Part> mParts;
        std::vector<Counted> mCounted; // Since the last summary
        std::array<Open, MOST_DEEP> mOpen{};
        std::size_t mDepth = 0;
        std::size_t mTooDeep = 0; // How many more are open than there's room for
        int mSlots = 1; // Those handed out
        int mFrames = 0; // Since the last summary
        int mGraphicsFrames = 0;
        int mStaleGraphics = 0; // Times still to come from before it measured
        double mSummaryStart = 0.0;
        Summary mSummary;
        History mProcessorHistory;
        History mGraphicsHistory;
    };

    // Counts from where it's made to the end of its scope as one part of the frame: const CostPart part("Shadows");
    class CostPart
    {
    public:
        enum class Of
        {
            ALL,
            PROCESSOR // For what draws nothing, and for what happens so often that asking the card each time would show
        };

        explicit CostPart(std::string_view name, Of of = Of::ALL);
        ~CostPart();
        CostPart(const CostPart&) = delete;
        CostPart& operator=(const CostPart&) = delete;

    private:
        FrameCosts* mpCosts = nullptr;
    };
}
