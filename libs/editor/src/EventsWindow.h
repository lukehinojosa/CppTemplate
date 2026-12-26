#pragma once

#include <map>
#include <optional>
#include <string>
#include <vector>

#include <imgui.h>

#include <engine/Math.h>

#include "ActionPicker.h"
#include "HistoryRows.h"
#include "editor/ChartCounts.h"
#include "editor/Editor.h"
#include "editor/EventChart.h"
#include "editor/Window.h"

namespace editor
{
    // Every event as a flow chart: what tells of it, what does something about it, and what's in between. Links are made by
    // dragging from one to the other, and are the same ones that the Inspector shows. What's in code can only be looked at.
    class EventsWindow : public Window
    {
    public:
        EventsWindow();

        void onDraw() override;
        void onUpdate(float dt) override;
        void onCommands(Commands& commands) override;
        void onCodeGoes() override;
        [[nodiscard]] bool hasKeys(int shortcut) const override;
        void onSave(core::Data& data) const override;
        void onLoad(const core::Data& data) override;

    private:
        friend struct EditorTester;

        using Links = std::vector<EventChart::Part>;

        // From places in the chart to those on the screen
        struct Sight
        {
            ImVec2 corner{}; // Of the picture
            ImVec2 size{};
            engine::Vector2 at{}; // What's in that corner
            float scale = 1.0f;

            ImVec2 show(engine::Vector2 place) const { return { corner.x + (place.x - at.x) * scale, corner.y + (place.y - at.y) * scale }; }
            engine::Vector2 find(ImVec2 spot) const { return { at.x + (spot.x - corner.x) / scale, at.y + (spot.y - corner.y) / scale }; }
        };

        // What's under the mouse
        struct Hit
        {
            enum class Kind
            {
                NONE,
                BOX,
                IN,
                OUT,
                LINE,
                START, // Of a line that's chosen, to move that end of it
                FINISH
            };

            Kind kind = Kind::NONE;
            std::size_t box = 0;
            std::size_t port = 0;
            std::size_t line = 0;
        };

        struct Drag
        {
            enum class Kind
            {
                NONE,
                LOOK, // Moves all of it
                BOXES,
                AREA, // Chooses all that's inside
                TO, // The end of a link, new or not
                FROM // The start of one there is
            };

            Kind kind = Kind::NONE;
            int button = 0;
            ImVec2 start{}; // On the screen
            Hit hit{};
            bool hasMoved = false;
        };

        // A link that's being made, or changed when it has some to replace
        struct Pending
        {
            Edits::Ids senders{};
            std::string event{};
            Edits::Ids targets{};
            std::string does{};
            Links replaced{};
            engine::Vector2 at{}; // Where it was let go of
        };

        // What a scene's chart is like besides what's in the scene
        struct Kept
        {
            ChartPlaces places{};
            bool isByHand = false;
            std::vector<objects::Id> added{};
            std::vector<std::string> made{};
        };

        // A line's middle, and enough points to draw it with
        struct Path
        {
            std::vector<ImVec2> points{};
            ImVec2 middle{};
        };

        // In EventsWindow.cpp
        void refresh();
        // How often each thing in the chart happened, while a game plays
        void refreshCounts();
        [[nodiscard]] bool isThere(objects::Id object) const;
        // Whether something else is chosen than what was chosen here
        void followChoice();
        Kept& getKept() { return mKept[mScene]; }
        ChartPlaces& getPlaces();
        // Makes it anew right away, laid out from the start unless it was by hand, and sees all of it
        void startOver();
        engine::Vector2 getPlace(std::size_t box) const;
        // Lays it all out anew
        void arrange();
        void look(const std::vector<std::size_t>& boxes, float largest);
        // Only as far as it isn't in sight already, or right at it
        void lookAtChosen(bool isOnlyIfHidden = false);
        void addObject(objects::Id object, engine::Vector2 at);
        void addEvent(const std::string& event, engine::Vector2 at);
        [[nodiscard]] core::Result<core::Data> showNamed(const std::string& name);
        core::Data describe(const std::string& show);
        core::Data describeLines(const EventChart& chart);
        // Something else each time the chart may have to be made anew
        std::string describeWish();
        // What it's called in commands, and in what's saved
        static EventChart::Show readShow(const std::string& name);
        // The scene and its events have places of their own
        std::string nameScene();
        void drawBar();
        void drawAdding();
        // One of the player's events with that text in its name, once it's clicked or as the first of them
        std::string pickInput(bool isFirstPicked) const;
        void drawView();
        void drawRightOfBar();
        [[nodiscard]] bool isFound(const EventChart::Box& box) const;
        void goToFound();

        // In EventsDrawing.cpp
        static float measure(std::string_view text);
        [[nodiscard]] bool isChosen(const EventChart::Box& box) const;
        [[nodiscard]] bool isChosen(const EventChart::Line& line) const;
        ImVec2 findPort(std::size_t box, std::size_t port, bool isOut) const;
        Path makePath(const EventChart::Line& line) const;
        void drawChart(ImDrawList& list) const;
        void drawGrid(ImDrawList& list) const;
        void drawLine(ImDrawList& list, const EventChart::Line& line) const;
        // How wide all of them are together
        static float measureSteps(const EventChart::Line& line);
        void drawSteps(ImDrawList& list, const EventChart::Line& line, ImVec2 middle, float alpha) const;
        void drawBox(ImDrawList& list, std::size_t which) const;
        void drawPorts(ImDrawList& list, std::size_t which, float alpha) const;
        void drawEvent(ImDrawList& list, std::size_t which, float alpha) const;
        void drawDrag(ImDrawList& list) const;
        void drawLegend(ImDrawList& list) const;
        void drawText(ImDrawList& list, ImVec2 at, float width, ImU32 color, const std::string& text, float size = 1.0f) const;
        void drawTip() const;
        std::string describeHovered() const;
        void drawHappened(ImDrawList& list, const EventChart::Line& line, const Path& path) const;
        void drawCount(ImDrawList& list, ImVec2 middle, int times, float glow) const;
        // Where something pauses the game
        void drawStop(ImDrawList& list, ImVec2 at) const;
        // Whether there's anything to show of what happened
        [[nodiscard]] bool hasCounts() const { return mIsCounting && mCounts.isFor(mChart); }

        // In EventsMouse.cpp
        void useMouse(bool isHovered);
        void useWheel();
        void useKeys();
        Hit findHit(ImVec2 spot) const;
        Hit findLine(ImVec2 spot) const;
        void press(int button);
        // Whether it took hold of an end of a link there is
        [[nodiscard]] bool takeEnd(const Hit& hit);
        void drag();
        void letGo();
        void click(const Hit& hit);
        void openCode(const EventChart::Line& line);
        void openMenu(const Hit& hit);
        void chooseArea();
        void chooseLinks(const Links& links);
        void removeChosen();
        // The end of a link was let go of there
        void finishTo(const Hit& hit);
        void finishFrom(const Hit& hit);
        void finishPicked(const ActionPicker::Picked& picked);
        void makeLink();
        void announce(const std::string& event);
        // Changes a value of every link that the menu is for
        void changeLinks(const std::string& value, const core::Data& to, bool isDragged = false);
        void drawPopups();
        void drawLinkMenu();
        void drawBoxMenu();
        void drawStartMenu();
        void takeDropped();
        void drawLinkSteps(const Links& links, bool isOn);
        // To pause the game when it happens, and to have it happen
        void drawPlayItems(const std::vector<objects::EventHistory::Stop>& stops, const char* pAct);
        // What pauses for a line, a port, or an event for anyone
        std::vector<objects::EventHistory::Stop> listStops(const EventChart::Line& line) const;
        static std::vector<objects::EventHistory::Stop> listStops(const EventChart::Box& box, std::optional<std::size_t> out);
        [[nodiscard]] bool hasStop(const std::vector<objects::EventHistory::Stop>& stops) const;

        // In EventsHistory.cpp
        [[nodiscard]] bool isHistoryShown() const;
        void drawHistory();
        void drawTimeline(const objects::EventHistory& history);
        void drawMarks(ImDrawList& list, const objects::EventHistory& history, ImVec2 low, ImVec2 high, double start) const;
        void refreshRows(const objects::EventHistory& history);
        void drawRows(const objects::EventHistory& history);
        void drawRow(const objects::EventHistory& history, const HistoryRow& row);
        void drawRowMenu(const objects::EventHistory& history, const HistoryRow& row);
        // What it was about, in the chart
        void chooseRow(const objects::EventHistory& history, const HistoryRow& row);

        EventChart mChart;
        EventChart::Wish mWish;
        std::string mBuiltFor; // What it was made from, to know when that's no longer so
        float mAge = 0.0f; // Seconds since then
        std::map<std::string, Kept, std::less<>> mKept; // By scene
        std::string mScene;
        ChartPlaces mChosenPlaces; // Of what's shown for what's chosen, which are its own
        objects::Id mNextObject{}; // It will be there next, and is to go to a place
        std::string mNextEvent; // The same for an event
        engine::Vector2 mNextPlace{};
        std::string mGoTo; // A box to have a look at once it's there
        bool mNeedsLook = true; // At all of it
        bool mIsWhole = false; // It was, and hasn't been moved since, so it's seen whole when the window has another size
        Sight mSight;
        float mZoom = 1.0f;
        std::string mSearch;
        std::size_t mFoundPlace = 0;
        std::string mAdding; // Being typed, for something to add

        Links mChosenLinks;
        std::string mChosenText; // Of a line in code
        std::optional<Edits::Ids> mOwnChoice; // What was chosen here last
        Hit mHovered;
        Drag mDrag;
        Pending mPending;
        ActionPicker mPicker;
        Hit mPickedFrom; // Where the link starts that it's for
        std::optional<EventChart::Line> mMenuLine;
        std::optional<EventChart::Box> mMenuBox;
        std::optional<std::size_t> mMenuOut; // Of its outs, when it's for one
        std::string mMenu; // To open

        ChartCounts mCounts;
        std::uint64_t mCountedVersion = 0; // Of the history
        std::string mCountedFor; // The chart they are for
        bool mIsCounting = false;
        bool mHasHistory = true; // Shown below the chart while a game plays
        float mHistoryHeight = 190.0f;
        std::vector<HistoryRow> mRows;
        std::uint64_t mRowsVersion = 0;
        std::string mRowsSearch;
        float mRowsAge = 0.0f;
        bool mIsRowWanted = false; // The last one that has happened, in sight
    };
}
