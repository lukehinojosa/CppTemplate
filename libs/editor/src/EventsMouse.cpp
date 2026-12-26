#include <algorithm>
#include <cmath>
#include <utility>

#include <IconsFontAwesome6.h>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/Actions.h>
#include <objects/Link.h>

#include "EventsWindow.h"
#include "ValueEditor.h"

// What the mouse and keys do in the Event System window
namespace editor
{
    using engine::Vector2;
    using objects::Link;
    using Stop = objects::EventHistory::Stop;

    namespace
    {
        constexpr float LEAST_ZOOM = 0.25f;
        constexpr float MOST_ZOOM = 2.0f;
        constexpr float ZOOM_STEP = 1.15f;
        constexpr float NEAR_PORT = 10.0f; // Around the middle of one
        constexpr float NEAR_LINE = 6.0f; // In pixels
        constexpr float MOVED = 4.0f; // From how far it's a drag
        constexpr float EDGE = 16.0f; // Where dragging moves all of it along
        constexpr float EDGE_SPEED = 600.0f;
        constexpr const char* LINK_MENU = "##link";
        constexpr const char* BOX_MENU = "##box";
        constexpr const char* EMPTY_MENU = "##empty";
        constexpr const char* START_MENU = "##start";

        float findDistance(ImVec2 from, ImVec2 to)
        {
            const float distance = std::sqrt((to.x - from.x) * (to.x - from.x) + (to.y - from.y) * (to.y - from.y));
            CORE_ASSERT(distance >= 0.0f);
            return distance;
        }

        float findDistance(ImVec2 spot, ImVec2 from, ImVec2 to)
        {
            const ImVec2 way = { to.x - from.x, to.y - from.y };
            const float square = way.x * way.x + way.y * way.y;
            const float along = square > 0.0f ? std::clamp(((spot.x - from.x) * way.x + (spot.y - from.y) * way.y) / square, 0.0f, 1.0f) : 0.0f;
            CORE_ASSERT(along >= 0.0f && along <= 1.0f);
            return findDistance(spot, { from.x + way.x * along, from.y + way.y * along });
        }

        Edits::Ids listObjects(const std::vector<EventChart::Part>& links)
        {
            Edits::Ids ids;
            for (const EventChart::Part& part : links)
            {
                CORE_ASSERT(!part.object.isNone());
                if (std::find(ids.begin(), ids.end(), part.object) == ids.end())
                {
                    ids.push_back(part.object);
                }
            }
            return ids;
        }
    }

    EventsWindow::Hit EventsWindow::findHit(ImVec2 spot) const
    {
        const std::vector<EventChart::Box>& boxes = mChart.getBoxes();
        const float close = NEAR_PORT * mSight.scale;
        for (const EventChart::Line& line : mChart.getLines())
        {
            if (!line.isCode() && isChosen(line))
            {
                const Path path = makePath(line);
                const std::size_t which = (std::size_t)(&line - mChart.getLines().data());
                CORE_ASSERT(path.points.size() > 5);
                if (findDistance(spot, path.points[3]) < close * 0.7f)
                {
                    return { .kind = Hit::Kind::START, .box = line.to.box, .port = line.to.port, .line = which };
                }
                if (findDistance(spot, path.points[path.points.size() - 4]) < close * 0.7f)
                {
                    return { .kind = Hit::Kind::FINISH, .box = line.from.box, .port = line.from.port, .line = which };
                }
            }
        }
        for (std::size_t i = boxes.size(); i > 0; i--) // The last is on top
        {
            const std::size_t which = i - 1;
            const EventChart::Box& box = boxes[which];
            const Vector2 size = ChartShape::findSize(box, measure);
            const ImVec2 low = mSight.show(getPlace(which));
            const ImVec2 high = { low.x + size.x * mSight.scale, low.y + size.y * mSight.scale };
            if (spot.x < low.x - close || spot.x > high.x + close || spot.y < low.y - close || spot.y > high.y + close)
            {
                continue;
            }
            for (std::size_t j = 0; j < box.outs.size() && box.kind != EventChart::Box::Kind::GONE; j++)
            {
                if (findDistance(spot, findPort(which, j, true)) < close)
                {
                    return { .kind = Hit::Kind::OUT, .box = which, .port = j };
                }
            }
            for (std::size_t j = 0; j < box.ins.size() && box.kind != EventChart::Box::Kind::GONE; j++)
            {
                if (findDistance(spot, findPort(which, j, false)) < close)
                {
                    return { .kind = Hit::Kind::IN, .box = which, .port = j };
                }
            }
            if (spot.x >= low.x && spot.x <= high.x && spot.y >= low.y && spot.y <= high.y)
            {
                return { .kind = Hit::Kind::BOX, .box = which };
            }
        }
        return findLine(spot);
    }

    EventsWindow::Hit EventsWindow::findLine(ImVec2 spot) const
    {
        Hit hit;
        float nearest = NEAR_LINE;
        for (std::size_t i = 0; i < mChart.getLines().size(); i++)
        {
            const EventChart::Line& line = mChart.getLines()[i];
            const Path path = makePath(line);
            const float whole = measureSteps(line);
            const bool isOnSteps = whole > 0.0f && std::abs(spot.x - path.middle.x) < whole * mSight.scale * 0.5f && std::abs(spot.y - path.middle.y) < 11.0f * mSight.scale;
            float distance = isOnSteps ? 0.0f : nearest;
            for (std::size_t j = 1; j < path.points.size(); j++)
            {
                distance = std::min(distance, findDistance(spot, path.points[j - 1], path.points[j]));
            }
            if (distance < nearest)
            {
                nearest = distance;
                hit = { .kind = Hit::Kind::LINE, .line = i };
            }
        }
        CORE_ASSERT(nearest <= NEAR_LINE);
        return hit;
    }

    void EventsWindow::useWheel()
    {
        const ImGuiIO& io = ImGui::GetIO();
        if (io.MouseWheel == 0.0f)
        {
            return;
        }
        mIsWhole = false;
        const Vector2 under = mSight.find(io.MousePos);
        const float unit = mSight.scale / mZoom;
        mZoom = std::clamp(mZoom * std::pow(ZOOM_STEP, io.MouseWheel), LEAST_ZOOM, MOST_ZOOM);
        mSight.scale = unit * mZoom;
        mSight.at = { under.x - (io.MousePos.x - mSight.corner.x) / mSight.scale, under.y - (io.MousePos.y - mSight.corner.y) / mSight.scale };
        CORE_ASSERT(unit > 0.0f);
        CORE_ASSERT(mSight.scale > 0.0f);
    }

    void EventsWindow::useMouse(bool isHovered)
    {
        const ImGuiIO& io = ImGui::GetIO();
        const bool isLinking = mDrag.kind == Drag::Kind::TO || mDrag.kind == Drag::Kind::FROM;
        mHovered = (isHovered && mDrag.kind == Drag::Kind::NONE) || isLinking ? findHit(io.MousePos) : Hit();
        if (isHovered && mDrag.kind == Drag::Kind::NONE)
        {
            useWheel();
            if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left) && mHovered.kind == Hit::Kind::LINE && mChart.getLines()[mHovered.line].isCode())
            {
                openCode(mChart.getLines()[mHovered.line]);
                return;
            }
            for (const int button : { 0, 1, 2 })
            {
                if (mDrag.kind == Drag::Kind::NONE && ImGui::IsMouseClicked(button))
                {
                    press(button);
                }
            }
        }
        if (mDrag.kind == Drag::Kind::NONE)
        {
            return;
        }
        CORE_ASSERT(mDrag.button >= 0 && mDrag.button < 3);
        drag();
        if (!ImGui::IsMouseDown(mDrag.button))
        {
            letGo();
            CORE_ASSERT(mDrag.kind == Drag::Kind::NONE);
        }
    }

    bool EventsWindow::takeEnd(const Hit& hit)
    {
        const EventChart::Line* pLine = nullptr;
        if (hit.kind == Hit::Kind::START || hit.kind == Hit::Kind::FINISH)
        {
            CORE_ASSERT(hit.line < mChart.getLines().size());
            pLine = &mChart.getLines()[hit.line];
        }
        else if (hit.kind == Hit::Kind::IN) // The only one that ends there
        {
            const EventChart::End end = { hit.box, hit.port };
            const auto isIt = [&end](const EventChart::Line& line) { return !line.isCode() && line.to == end; };
            const std::vector<EventChart::Line>& lines = mChart.getLines();
            const auto it = std::find_if(lines.begin(), lines.end(), isIt);
            pLine = it != lines.end() && std::count_if(lines.begin(), lines.end(), isIt) == 1 ? &*it : nullptr;
        }
        if (pLine == nullptr)
        {
            return false;
        }
        const EventChart::Box& from = mChart.getBoxes()[pLine->from.box];
        const EventChart::Box& to = mChart.getBoxes()[pLine->to.box];
        const bool isToEvent = to.kind == EventChart::Box::Kind::EVENT;
        const bool isStart = hit.kind == Hit::Kind::START;
        mPending = { .senders = from.kind == EventChart::Box::Kind::OBJECT ? from.objects : Edits::Ids(), .event = pLine->event, .targets = isToEvent ? listObjects(pLine->links) : to.objects, .does = isToEvent ? std::string(objects::ANNOUNCE) : to.ins[pLine->to.port].name, .replaced = pLine->links };
        mDrag.kind = isStart ? Drag::Kind::FROM : Drag::Kind::TO;
        mDrag.hit = isStart ? Hit{ .kind = Hit::Kind::IN, .box = pLine->to.box, .port = pLine->to.port } : Hit{ .kind = Hit::Kind::OUT, .box = pLine->from.box, .port = pLine->from.port };
        CORE_ASSERT(!mPending.replaced.empty());
        return true;
    }

    void EventsWindow::press(int button)
    {
        const ImGuiIO& io = ImGui::GetIO();
        mDrag = { .kind = Drag::Kind::LOOK, .button = button, .start = io.MousePos, .hit = mHovered };
        CORE_ASSERT(button >= 0);
        if (button != 0 || io.KeyAlt)
        {
            return;
        }
        if (mHovered.kind == Hit::Kind::OUT)
        {
            const EventChart::Box& box = mChart.getBoxes()[mHovered.box];
            CORE_ASSERT(mHovered.port < box.outs.size());
            mPending = { .senders = box.objects, .event = box.outs[mHovered.port].name };
            mDrag.kind = Drag::Kind::TO;
            return;
        }
        if (takeEnd(mHovered))
        {
            return;
        }
        const bool isOnBox = mHovered.kind == Hit::Kind::BOX || mHovered.kind == Hit::Kind::IN;
        mDrag.kind = isOnBox ? Drag::Kind::BOXES : Drag::Kind::AREA;
    }

    void EventsWindow::drag()
    {
        const ImGuiIO& io = ImGui::GetIO();
        const bool wasMoved = mDrag.hasMoved;
        mDrag.hasMoved = wasMoved || findDistance(mDrag.start, io.MousePos) > MOVED;
        if (!mDrag.hasMoved)
        {
            return;
        }
        const ImVec2 way = wasMoved ? io.MouseDelta : ImVec2(io.MousePos.x - mDrag.start.x, io.MousePos.y - mDrag.start.y);
        CORE_ASSERT(mSight.scale > 0.0f);
        mIsWhole = false;
        if (mDrag.kind == Drag::Kind::LOOK)
        {
            mSight.at = { mSight.at.x - way.x / mSight.scale, mSight.at.y - way.y / mSight.scale };
            return;
        }
        const bool isOver = mHovered.kind == Hit::Kind::BOX || mHovered.kind == Hit::Kind::IN || mHovered.kind == Hit::Kind::OUT; // Which shouldn't move away then
        Vector2 pan = { 0.0f, 0.0f }; // As it's dragged to an edge
        const ImVec2 end = { mSight.corner.x + mSight.size.x, mSight.corner.y + mSight.size.y };
        pan.x = io.MousePos.x < mSight.corner.x + EDGE ? -1.0f : io.MousePos.x > end.x - EDGE ? 1.0f : 0.0f;
        pan.y = io.MousePos.y < mSight.corner.y + EDGE ? -1.0f : io.MousePos.y > end.y - EDGE ? 1.0f : 0.0f;
        pan = { pan.x * EDGE_SPEED * io.DeltaTime / mSight.scale, pan.y * EDGE_SPEED * io.DeltaTime / mSight.scale };
        pan = isOver ? Vector2{ 0.0f, 0.0f } : pan;
        mSight.at = { mSight.at.x + pan.x, mSight.at.y + pan.y };
        mDrag.start = { mDrag.start.x - pan.x * mSight.scale, mDrag.start.y - pan.y * mSight.scale };
        if (mDrag.kind != Drag::Kind::BOXES)
        {
            return;
        }
        const bool isWithOthers = isChosen(mChart.getBoxes()[mDrag.hit.box]);
        ChartPlaces& places = getPlaces();
        for (std::size_t i = 0; i < mChart.getBoxes().size(); i++)
        {
            const EventChart::Box& box = mChart.getBoxes()[i];
            if (i == mDrag.hit.box || (isWithOthers && isChosen(box)))
            {
                Vector2& place = places[box.key];
                place = { place.x + way.x / mSight.scale + pan.x, place.y + way.y / mSight.scale + pan.y };
            }
        }
        getKept().isByHand = getKept().isByHand || mWish.show != EventChart::Show::CHOSEN;
        CORE_ASSERT(places.size() >= mChart.getBoxes().size());
    }

    void EventsWindow::letGo()
    {
        const Drag done = std::exchange(mDrag, Drag());
        const Hit hit = mHovered;
        mPending.at = mSight.find(ImGui::GetIO().MousePos);
        CORE_ASSERT(done.kind != Drag::Kind::NONE);
        if (!done.hasMoved)
        {
            done.button == 1 ? openMenu(done.hit) : done.button == 0 ? click(done.hit) : (void)0;
            return;
        }
        if (done.kind == Drag::Kind::AREA)
        {
            mDrag.start = done.start;
            chooseArea();
        }
        else if (done.kind == Drag::Kind::TO)
        {
            mPickedFrom = done.hit;
            finishTo(hit);
        }
        else if (done.kind == Drag::Kind::FROM)
        {
            finishFrom(hit);
        }
        CORE_ASSERT(mDrag.kind == Drag::Kind::NONE);
    }

    void EventsWindow::click(const Hit& hit)
    {
        Editor& editor = getEditor();
        const bool isMore = ImGui::GetIO().KeyCtrl || ImGui::GetIO().KeyShift;
        const bool isOnBox = hit.kind == Hit::Kind::BOX || hit.kind == Hit::Kind::IN || hit.kind == Hit::Kind::OUT;
        CORE_ASSERT(!isOnBox || hit.box < mChart.getBoxes().size());
        if (hit.kind == Hit::Kind::START || hit.kind == Hit::Kind::FINISH)
        {
            return; // It's chosen already
        }
        mChosenLinks.clear();
        mChosenText.clear();
        if (hit.kind == Hit::Kind::LINE)
        {
            const EventChart::Line line = mChart.getLines()[hit.line];
            if (!line.isCode())
            {
                chooseLinks(line.links);
                return;
            }
            editor.chooseEvent(line.event);
            mChosenText = line.text;
        }
        else if (isOnBox && mChart.getBoxes()[hit.box].kind == EventChart::Box::Kind::EVENT)
        {
            editor.chooseEvent(mChart.getBoxes()[hit.box].ins.front().name);
        }
        else if (isOnBox)
        {
            const Edits::Ids& own = mChart.getBoxes()[hit.box].objects;
            Edits::Ids ids = isMore ? editor.getChosenEdits().getChosen() : Edits::Ids();
            const bool isTaken = !own.empty() && std::find(ids.begin(), ids.end(), own.front()) != ids.end();
            std::erase_if(ids, [&own](objects::Id id) { return std::find(own.begin(), own.end(), id) != own.end(); });
            if (!isTaken)
            {
                ids.insert(ids.end(), own.begin(), own.end());
            }
            editor.choose(ids);
        }
        else if (!isMore)
        {
            editor.chooseEvent({});
        }
        mOwnChoice = editor.getChosenEdits().getChosen();
        CORE_ASSERT(mChosenLinks.empty());
    }

    void EventsWindow::chooseArea()
    {
        const ImVec2 mouse = ImGui::GetIO().MousePos;
        const Vector2 one = mSight.find(mDrag.start);
        const Vector2 other = mSight.find(mouse);
        Edits::Ids ids = ImGui::GetIO().KeyCtrl || ImGui::GetIO().KeyShift ? getEditor().getChosenEdits().getChosen() : Edits::Ids();
        for (std::size_t i = 0; i < mChart.getBoxes().size(); i++)
        {
            const EventChart::Box& box = mChart.getBoxes()[i];
            const Vector2 place = getPlace(i);
            const Vector2 size = ChartShape::findSize(box, measure);
            const bool isIn = place.x < std::max(one.x, other.x) && place.x + size.x > std::min(one.x, other.x) && place.y < std::max(one.y, other.y) && place.y + size.y > std::min(one.y, other.y);
            for (const objects::Id id : isIn ? box.objects : Edits::Ids())
            {
                if (std::find(ids.begin(), ids.end(), id) == ids.end())
                {
                    ids.push_back(id);
                }
            }
        }
        mChosenLinks.clear();
        mChosenText.clear();
        getEditor().choose(ids);
        mOwnChoice = getEditor().getChosenEdits().getChosen();
        CORE_ASSERT(mOwnChoice->size() <= ids.size());
    }

    void EventsWindow::chooseLinks(const Links& links)
    {
        CORE_ASSERT(!links.empty());
        getEditor().choose(listObjects(links));
        getEditor().showComponent(links.back().component);
        mOwnChoice = getEditor().getChosenEdits().getChosen();
        mChosenLinks = links;
        mChosenText.clear();
        CORE_ASSERT(!mOwnChoice->empty());
    }

    void EventsWindow::openCode(const EventChart::Line& line)
    {
        const EventChart::Port& out = mChart.getBoxes()[line.from.box].outs[line.from.port];
        const EventChart::Port& in = mChart.getBoxes()[line.to.box].ins[line.to.port];
        CORE_ASSERT(line.isCode());
        core::Data given = core::Data::makeGroup();
        given.set("component", in.isHearing ? in.component : out.component);
        given.set("event", line.event);
        given.set("open", true);
        CORE_ASSERT(!line.event.empty());
        getEditor().use("event code", given);
    }

    void EventsWindow::makeLink()
    {
        const bool isSame = mPending.senders == mPending.targets;
        Editor::LinkWish wish = { .senders = mPending.senders, .event = mPending.event, .targets = isSame ? Edits::Ids() : mPending.targets, .does = mPending.does, .replaced = mPending.replaced };
        if (!mPending.replaced.empty())
        {
            wish.steps = getEditor().describeSteps(mPending.replaced.front());
        }
        if (wish.steps.has("with") && mPending.does.empty())
        {
            wish.steps.set("with", std::string());
        }
        const core::Result<Links> made = getEditor().makeLinks(wish);
        if (!made.isOk())
        {
            engine::logWarning("EDITOR: %s", made.getError().c_str());
            return;
        }
        CORE_ASSERT(!made.getValue().empty());
        mNextObject = !wish.targets.empty() ? wish.targets.front() : objects::Id();
        mNextPlace = mPending.at;
        chooseLinks(made.getValue());
        CORE_ASSERT(!mChosenLinks.empty());
    }

    void EventsWindow::announce(const std::string& event)
    {
        CORE_ASSERT(!event.empty());
        if (mPending.senders.empty() && mPending.targets.empty())
        {
            engine::logWarning("EDITOR: an object has to be what announces %s, so link it to that object first", event.c_str());
            return;
        }
        Editor::LinkWish wish = { .senders = mPending.senders, .event = mPending.event, .targets = mPending.senders.empty() ? mPending.targets : Edits::Ids(), .does = std::string(objects::ANNOUNCE), .replaced = mPending.replaced };
        if (!mPending.replaced.empty())
        {
            wish.steps = getEditor().describeSteps(mPending.replaced.front());
        }
        wish.steps.set("with", event);
        const core::Result<Links> made = getEditor().makeLinks(wish);
        if (!made.isOk())
        {
            engine::logWarning("EDITOR: %s", made.getError().c_str());
            return;
        }
        mNextEvent = event;
        mNextPlace = mPending.at;
        chooseLinks(made.getValue());
        CORE_ASSERT(!mChosenLinks.empty());
    }

    void EventsWindow::finishTo(const Hit& hit)
    {
        const bool isOnBox = hit.kind == Hit::Kind::BOX || hit.kind == Hit::Kind::IN || hit.kind == Hit::Kind::OUT;
        CORE_ASSERT(!mPending.event.empty());
        if (!isOnBox)
        {
            mPicker.open(getEditor(), {}, !mPending.senders.empty());
            mPending.targets = {};
            return;
        }
        const EventChart::Box& box = mChart.getBoxes()[hit.box];
        if (box.kind == EventChart::Box::Kind::EVENT)
        {
            announce(box.ins.front().name);
            return;
        }
        if (box.objects.empty())
        {
            return;
        }
        mPending.targets = box.objects;
        if (hit.kind == Hit::Kind::IN && !box.ins[hit.port].isHearing)
        {
            mPending.does = box.ins[hit.port].name;
            makeLink();
            return;
        }
        mPicker.open(getEditor(), box.objects.front(), !mPending.senders.empty());
    }

    void EventsWindow::finishPicked(const ActionPicker::Picked& picked)
    {
        if (!picked.event.empty())
        {
            announce(picked.event);
            return;
        }
        CORE_ASSERT(!picked.object.isNone());
        CORE_ASSERT(!picked.action.empty());
        const bool isOfBox = std::find(mPending.targets.begin(), mPending.targets.end(), picked.object) != mPending.targets.end();
        mPending.targets = isOfBox ? mPending.targets : Edits::Ids{ picked.object };
        mPending.does = picked.action;
        makeLink();
    }

    void EventsWindow::finishFrom(const Hit& hit)
    {
        const bool isOnBox = hit.kind == Hit::Kind::BOX || hit.kind == Hit::Kind::IN || hit.kind == Hit::Kind::OUT;
        if (!isOnBox || mChart.getBoxes()[hit.box].outs.empty())
        {
            return;
        }
        const EventChart::Box& box = mChart.getBoxes()[hit.box];
        const bool isToEvent = mPending.does == objects::ANNOUNCE;
        CORE_ASSERT(hit.kind != Hit::Kind::OUT || hit.port < box.outs.size());
        mPending.senders = box.objects;
        if (hit.kind != Hit::Kind::OUT && box.outs.size() > 1)
        {
            mMenuBox = box;
            mMenu = START_MENU;
            return;
        }
        mPending.event = box.outs[hit.kind == Hit::Kind::OUT ? hit.port : 0].name;
        CORE_ASSERT(!mPending.replaced.empty());
        if (isToEvent)
        {
            announce(getEditor().describeSteps(mPending.replaced.front()).get("with").getText());
            return;
        }
        makeLink();
    }

    void EventsWindow::removeChosen()
    {
        std::vector<Edits::Part> parts;
        for (const EventChart::Part& link : mChosenLinks)
        {
            parts.push_back({ .object = link.object, .component = link.component });
        }
        if (!parts.empty())
        {
            const Edits::Outcome done = getEditor().getEditsWith(parts.front().object).changeParts(parts.size() == 1 ? "Take away a link" : "Take away links", Link::TYPE, parts);
            CORE_ASSERT(done.isOk() || !done.getError().empty());
            mChosenLinks.clear();
            return;
        }
        Kept& kept = getKept(); // Objects only go from the chart, not from the scene
        const std::string event = getEditor().getChosenEvent();
        std::erase(kept.made, event);
        const Edits::Ids& chosen = getEditor().getChosenEdits().getChosen();
        std::erase_if(kept.added, [&chosen](objects::Id id) { return std::find(chosen.begin(), chosen.end(), id) != chosen.end(); });
        CORE_ASSERT(mChosenLinks.empty());
    }

    bool EventsWindow::hasKeys(int shortcut) const
    {
        CORE_ASSERT(shortcut != 0);
        return shortcut == ImGuiKey_Delete || shortcut == ImGuiKey_F;
    }

    void EventsWindow::useKeys()
    {
        if (!ImGui::IsWindowFocused() || ImGui::GetIO().WantTextInput || mDrag.kind != Drag::Kind::NONE)
        {
            return;
        }
        const ImGuiIO& io = ImGui::GetIO();
        CORE_ASSERT(mZoom > 0.0f);
        if (io.KeyCtrl || io.KeyAlt)
        {
            return;
        }
        if (ImGui::IsKeyPressed(ImGuiKey_Delete, false))
        {
            removeChosen();
        }
        if (ImGui::IsKeyPressed(ImGuiKey_F, false))
        {
            lookAtChosen();
        }
        mNeedsLook = mNeedsLook || ImGui::IsKeyPressed(ImGuiKey_A, false);
    }

    void EventsWindow::changeLinks(const std::string& value, const core::Data& to, bool isDragged)
    {
        std::vector<Edits::Part> parts;
        for (const EventChart::Part& link : mMenuLine.has_value() ? mMenuLine->links : Links())
        {
            core::Data values = core::Data::makeGroup();
            values.set(value, to);
            parts.push_back({ .object = link.object, .component = link.component, .values = std::move(values) });
        }
        if (!CORE_ASSERT(!parts.empty()))
        {
            return;
        }
        const Edits::Outcome done = getEditor().getEditsWith(parts.front().object).changeParts("Change a link's " + value, Link::TYPE, parts, isDragged);
        if (!done.isOk())
        {
            engine::logWarning("EDITOR: %s", done.getError().c_str());
        }
        CORE_ASSERT(!value.empty());
    }

    void EventsWindow::openMenu(const Hit& hit)
    {
        mMenuLine.reset();
        mMenuBox.reset();
        mMenuOut.reset();
        const bool isOnLine = hit.kind == Hit::Kind::LINE || hit.kind == Hit::Kind::START || hit.kind == Hit::Kind::FINISH;
        if (isOnLine)
        {
            CORE_ASSERT(hit.line < mChart.getLines().size());
            mMenuLine = mChart.getLines()[hit.line];
            click({ .kind = Hit::Kind::LINE, .line = hit.line });
            mMenu = LINK_MENU;
            return;
        }
        if (hit.kind != Hit::Kind::NONE)
        {
            mMenuBox = mChart.getBoxes()[hit.box];
            mMenuOut = hit.kind == Hit::Kind::OUT && mMenuBox->kind == EventChart::Box::Kind::OBJECT ? std::optional<std::size_t>(hit.port) : std::nullopt;
            if (!isChosen(*mMenuBox))
            {
                click({ .kind = Hit::Kind::BOX, .box = hit.box });
            }
        }
        mMenu = hit.kind != Hit::Kind::NONE ? BOX_MENU : EMPTY_MENU;
        CORE_ASSERT(!mMenu.empty());
    }

    void EventsWindow::drawLinkMenu()
    {
        if (!mMenuLine.has_value() || !ImGui::BeginPopup(LINK_MENU))
        {
            return;
        }
        if (mMenuLine->isCode())
        {
            const auto isIt = [this](const EventChart::Line& line) { return line.text == mMenuLine->text; };
            const auto it = std::find_if(mChart.getLines().begin(), mChart.getLines().end(), isIt);
            if (ImGui::MenuItem("Open the Code") && it != mChart.getLines().end())
            {
                openCode(*it);
            }
            drawPlayItems(listStops(*mMenuLine), "Make It Happen");
            ImGui::EndPopup();
            return;
        }
        const Links links = mMenuLine->links;
        drawLinkSteps(links, !mMenuLine->isOff);
        ImGui::Separator();
        drawPlayItems(listStops(*mMenuLine), "Try It");
        ImGui::Separator();
        if (ImGui::MenuItem("Show in the Inspector"))
        {
            getEditor().show(*getEditor().find("Inspector"));
            getEditor().showComponent(links.back().component);
        }
        if (ImGui::MenuItem("Delete", "Del"))
        {
            mChosenLinks = links;
            removeChosen();
        }
        ImGui::EndPopup();
        CORE_ASSERT(!links.empty());
    }

    void EventsWindow::drawLinkSteps(const Links& links, bool isOn)
    {
        const core::Data steps = getEditor().describeSteps(links.front());
        CORE_ASSERT(!links.front().object.isNone());
        bool isOnce = steps.get("once").getFlag();
        float wait = (float)steps.get("wait").getNumber();
        int every = (int)steps.get("every").getWhole(1);
        if (ImGui::MenuItem("On", nullptr, &isOn))
        {
            changeLinks("on", isOn);
        }
        if (ImGui::MenuItem("Only Once", nullptr, &isOnce))
        {
            changeLinks("once", isOnce);
        }
        ImGui::SetNextItemWidth(90.0f);
        if (ImGui::DragFloat("Wait", &wait, 0.05f, 0.0f, 3600.0f, "%.2f s"))
        {
            changeLinks("wait", (double)std::max(0.0f, wait), true);
        }
        const bool isLetGo = ImGui::IsItemDeactivated();
        ImGui::SetNextItemWidth(90.0f);
        if (ImGui::DragInt("Times each", &every, 0.1f, 1, 1000))
        {
            changeLinks("every", (std::int64_t)std::max(1, every), true);
        }
        if (isLetGo || ImGui::IsItemDeactivated())
        {
            getEditor().getEditsWith(links.front().object).letGo();
        }
        CORE_ASSERT(!links.empty());
    }

    std::vector<Stop> EventsWindow::listStops(const EventChart::Line& line) const
    {
        std::vector<Stop> stops(line.links.size());
        std::transform(line.links.begin(), line.links.end(), stops.begin(), [](const EventChart::Part& link) { return Stop{ .of = link.component }; });
        CORE_ASSERT(line.from.box < mChart.getBoxes().size() || line.isCode());
        const bool isShown = line.from.box < mChart.getBoxes().size();
        return line.isCode() && isShown ? listStops(mChart.getBoxes()[line.from.box], line.from.port) : stops;
    }

    std::vector<Stop> EventsWindow::listStops(const EventChart::Box& box, std::optional<std::size_t> out)
    {
        std::vector<Stop> stops;
        if (box.kind == EventChart::Box::Kind::EVENT)
        {
            CORE_ASSERT(!box.ins.empty());
            stops.push_back({ .event = box.ins.front().name });
        }
        else if (box.kind == EventChart::Box::Kind::OBJECT && out.has_value() && *out < box.outs.size())
        {
            const std::string& event = box.outs[*out].name;
            std::for_each(box.objects.begin(), box.objects.end(), [&stops, &event](objects::Id id) { stops.push_back({ .of = id, .event = event }); });
        }
        CORE_ASSERT(stops.size() <= box.objects.size() + 1);
        return stops;
    }

    bool EventsWindow::hasStop(const std::vector<Stop>& stops) const
    {
        const auto isIt = [this](const Stop& stop) { return getEditor().hasStop(stop); };
        CORE_ASSERT(std::none_of(stops.begin(), stops.end(), [](const Stop& stop) { return stop.of.isNone() && stop.event.empty(); }));
        return std::any_of(stops.begin(), stops.end(), isIt);
    }

    void EventsWindow::drawPlayItems(const std::vector<Stop>& stops, const char* pAct)
    {
        CORE_ASSERT(pAct != nullptr);
        if (stops.empty())
        {
            return;
        }
        const bool isOn = hasStop(stops);
        if (ImGui::MenuItem("Pause the Game When It Happens", nullptr, isOn))
        {
            std::for_each(stops.begin(), stops.end(), [this, isOn](const Stop& stop) { getEditor().setStop(stop, !isOn); });
        }
        if (ImGui::MenuItem(pAct, nullptr, false, getEditor().getPlayer().isPlaying()))
        {
            for (const Stop& stop : stops)
            {
                CORE_ASSERT(!stop.of.isNone() || !stop.event.empty());
                getEditor().act({ .kind = stop.event.empty() ? objects::HandAct::Kind::TRY : objects::HandAct::Kind::TELL, .of = stop.of, .name = stop.event });
            }
        }
    }

    void EventsWindow::drawBoxMenu()
    {
        if (!mMenuBox.has_value() || !ImGui::BeginPopup(BOX_MENU))
        {
            return;
        }
        const EventChart::Box box = *mMenuBox;
        Kept& kept = getKept();
        CORE_ASSERT(!box.key.empty());
        if (box.kind == EventChart::Box::Kind::OBJECT)
        {
            if (ImGui::MenuItem("Show in the Scene"))
            {
                getEditor().use("view frame");
                getEditor().show(*getEditor().find("Scene"));
            }
            const bool isApart = mWish.apart.contains(box.kin);
            if ((isApart || box.objects.size() > 1) && ImGui::MenuItem(isApart ? "Show Alike as One" : "Show Each by Itself"))
            {
                isApart ? (void)mWish.apart.erase(box.kin) : (void)mWish.apart.insert(box.kin);
            }
        }
        const std::vector<Stop> stops = listStops(box, mMenuOut);
        if (!stops.empty())
        {
            ImGui::TextDisabled("%s", stops.front().event.c_str());
            drawPlayItems(stops, "Make It Happen");
            ImGui::Separator();
        }
        const std::string event = box.kind == EventChart::Box::Kind::EVENT ? box.ins.front().name : std::string();
        const bool isAdded = std::any_of(kept.added.begin(), kept.added.end(), [&box](objects::Id id) { return std::find(box.objects.begin(), box.objects.end(), id) != box.objects.end(); });
        const bool isMade = std::find(kept.made.begin(), kept.made.end(), event) != kept.made.end();
        if ((isAdded || isMade) && ImGui::MenuItem("Take off the Chart"))
        {
            std::erase(kept.made, event);
            std::erase_if(kept.added, [&box](objects::Id id) { return std::find(box.objects.begin(), box.objects.end(), id) != box.objects.end(); });
        }
        if (ImGui::MenuItem("Show Only What It Has to Do With", nullptr, false, box.kind != EventChart::Box::Kind::GONE))
        {
            mWish.show = EventChart::Show::CHOSEN;
            mWish.chosen = box.objects;
            mWish.event = event;
            startOver();
        }
        ImGui::EndPopup();
        CORE_ASSERT(mMenuBox.has_value());
    }

    void EventsWindow::drawStartMenu()
    {
        if (!mMenuBox.has_value() || !ImGui::BeginPopup(START_MENU))
        {
            return;
        }
        ImGui::TextDisabled("%s tells of", mMenuBox->title.c_str());
        CORE_ASSERT(!mMenuBox->outs.empty());
        for (const EventChart::Port& port : mMenuBox->outs)
        {
            CORE_ASSERT(!port.name.empty());
            if (ImGui::MenuItem(port.name.c_str()))
            {
                mPending.event = port.name;
                mPending.does == objects::ANNOUNCE ? announce(getEditor().describeSteps(mPending.replaced.front()).get("with").getText()) : makeLink();
            }
        }
        ImGui::EndPopup();
    }

    void EventsWindow::drawPopups()
    {
        if (!mMenu.empty())
        {
            ImGui::OpenPopup(std::exchange(mMenu, std::string()).c_str());
        }
        drawLinkMenu();
        drawBoxMenu();
        drawStartMenu();
        if (ImGui::BeginPopup(EMPTY_MENU))
        {
            if (ImGui::MenuItem("Lay It All out Anew"))
            {
                arrange();
            }
            if (ImGui::MenuItem("See All of It", "A"))
            {
                mNeedsLook = true;
            }
            ImGui::EndPopup();
        }
        const std::optional<ActionPicker::Picked> picked = mPicker.draw();
        if (picked.has_value())
        {
            finishPicked(*picked);
        }
        CORE_ASSERT(mMenu.empty());
        CORE_ASSERT(mSight.scale > 0.0f);
    }

    void EventsWindow::takeDropped()
    {
        if (!ImGui::BeginDragDropTarget())
        {
            return;
        }
        if (ImGui::AcceptDragDropPayload(OBJECT_PAYLOAD) != nullptr)
        {
            const Edits::Ids chosen = getEditor().getChosenEdits().getChosen(); // All that are being dragged
            Vector2 at = mSight.find(ImGui::GetIO().MousePos);
            CORE_ASSERT(!chosen.empty());
            for (const objects::Id id : chosen)
            {
                addObject(id, at);
                at.y += 60.0f;
            }
            getEditor().choose(chosen);
            mOwnChoice = getEditor().getChosenEdits().getChosen();
        }
        ImGui::EndDragDropTarget();
        CORE_ASSERT(mSight.scale > 0.0f);
    }
}
