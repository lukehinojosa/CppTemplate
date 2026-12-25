#pragma once

#include <cstddef>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include <engine/Math.h>
#include <objects/World.h>

namespace editor
{
    // What tells of events and what does something about them, as boxes with lines between them. The Event System window draws
    // it. Things that are alike, such as every coin, are one box, and so is each event that's for anyone.
    class EventChart
    {
    public:
        enum class Show
        {
            LINKED, // Those that a line goes from or to
            CHOSEN, // What's chosen, and all it has to do with
            ALL // Whatever tells of anything
        };

        struct Wish
        {
            Show show = Show::LINKED;
            bool hasGlobal = true;
            bool hasCode = true; // What components list in connect()
            bool hasAnyone = true; // Events for anyone
            std::vector<objects::Id> chosen{};
            std::string event{}; // That's chosen instead
            std::vector<objects::Id> added{}; // Objects to show in any case
            std::vector<std::string> made{}; // Events that nothing tells of or hears yet
            std::set<std::string> apart{}; // By Box::kin, those to have a box each
        };

        struct Source
        {
            objects::World* pWorld = nullptr;
            bool isGlobal = false;
        };

        // On the left of a box is what it can do, and on the right what it tells of
        struct Port
        {
            std::string name; // An event, or an action such as "Light.turnOn"
            std::string label;
            std::string help{};
            std::string component{}; // The type of the one whose code has it, or empty
            bool isHearing = false; // What code does about an event, so a link can't have it done
            bool isLinked = false;
        };

        struct Box
        {
            enum class Kind
            {
                OBJECT,
                EVENT, // For anyone
                GONE // What a link points at that isn't there
            };

            Kind kind = Kind::OBJECT;
            std::string key; // The same for the same one the next time
            std::string kin{}; // The same for all that could be one box
            std::string title;
            std::string note{}; // Such as "Nobody listens"
            std::vector<objects::Id> objects{};
            const char* pIcon = nullptr;
            bool isGlobal = false;
            bool isPrefab = false;
            bool isOff = false;
            std::vector<Port> ins{};
            std::vector<Port> outs{};
        };

        struct End
        {
            std::size_t box = 0;
            std::size_t port = 0;
            friend bool operator==(const End&, const End&) = default;
        };

        struct Part
        {
            objects::Id object;
            objects::Id component;
            friend bool operator==(const Part&, const Part&) = default;
        };

        struct Line
        {
            End from; // Of the outs of its box
            End to; // Of the ins
            std::vector<Part> links{}; // Or none when it's written in code
            std::string event;
            std::string text; // All of it in words
            std::string problem{};
            std::vector<std::string> steps{}; // Such as "Wait 2 s"
            bool isOff = false;
            int beside = 0; // How many others go the same way before it
            [[nodiscard]] bool isCode() const { return links.empty(); }
        };

        EventChart() = default;
        EventChart(const std::vector<Source>& sources, const Wish& wish);

        const std::vector<Box>& getBoxes() const { return mBoxes; }
        const std::vector<Line>& getLines() const { return mLines; }
        const Box* findBox(std::string_view key) const;

    private:
        friend class ChartMaker;

        std::vector<Box> mBoxes;
        std::vector<Line> mLines;
    };

    // How large each box is, and where its ports are, at its usual size
    struct ChartShape
    {
        static constexpr float HEAD = 26.0f;
        static constexpr float ROW = 22.0f;
        static constexpr float FOOT = 6.0f;
        static constexpr float EVENT_HEIGHT = 40.0f;
        using Measure = std::function<float(std::string_view text)>;

        static engine::Vector2 findSize(const EventChart::Box& box, const Measure& measure);
        // From its top
        static float findPort(const EventChart::Box& box, std::size_t port);
        // What's seen of a step on its line
        static float findStepWidth(const std::string& step, const Measure& measure);
    };

    using ChartPlaces = std::map<std::string, engine::Vector2, std::less<>>; // Top left corners, by Box::key

    // Puts what tells on the left of what hears, with as few lines crossing as it can, and each group that has nothing to do
    // with the others by itself
    ChartPlaces arrangeChart(const EventChart& chart, const ChartShape::Measure& measure);
    // Finds places only for those that have none yet: near what they're joined to, or else under all that's there
    void placeNew(const EventChart& chart, const ChartShape::Measure& measure, ChartPlaces& places);
}
