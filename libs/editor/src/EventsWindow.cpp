#include "EventsWindow.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <utility>

#include <IconsFontAwesome6.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/InputEvents.h>

#include "Icons.h"
#include "Look.h"
#include "Text.h"

namespace editor
{
    using Outcome = core::Result<core::Data>;
    using engine::Vector2;
    using objects::GameObject;

    namespace
    {
        constexpr std::array<const char*, 3> SHOWN = { "linked", "chosen", "all" };
        constexpr std::array<const char*, 3> SHOWN_LABELS = { "What's Linked", "What's Chosen", "Everything" };
        constexpr float REFRESH_SECONDS = 0.25f; // While a game plays
        constexpr float LEAST_ZOOM = 0.25f;
        constexpr float MARGIN = 40.0f;
        constexpr std::size_t MOST_TO_ADD = 14; // Listed at once
        constexpr float LEAST_HISTORY = 90.0f;
        constexpr float LEAST_CHART = 120.0f;

        [[nodiscard]] bool drawSwitch(const char* pIcon, const char* pTip, bool isOn)
        {
            CORE_ASSERT(pIcon != nullptr);
            CORE_ASSERT(pTip != nullptr);
            ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(isOn ? ImGuiCol_ButtonActive : ImGuiCol_Button));
            const bool isClicked = ImGui::Button(pIcon, { 28.0f, 0.0f });
            ImGui::PopStyleColor();
            ImGui::SetItemTooltip("%s", pTip);
            return isClicked;
        }

        core::Data listPorts(const std::vector<EventChart::Port>& ports)
        {
            core::Data all = core::Data::makeList();
            for (const EventChart::Port& port : ports)
            {
                CORE_ASSERT(all.isList());
                all.add(port.name);
            }
            return all;
        }
    }

    EventsWindow::EventsWindow() : Window("Event System", "Event System", "What happens in the game, and what it sets off.")
    {
        mIsEdgeless = true;
        mBeside = "Scene";
    }

    EventChart::Show EventsWindow::readShow(const std::string& name)
    {
        const auto it = std::find(SHOWN.begin(), SHOWN.end(), name);
        CORE_ASSERT(name.empty() || it != SHOWN.end());
        return it != SHOWN.end() ? (EventChart::Show)(it - SHOWN.begin()) : EventChart::Show::LINKED;
    }

    void EventsWindow::onCommands(Commands& commands)
    {
        const auto isOpen = [this]() { return !getEditor().listEdits().empty(); };
        const auto chart = [this](const core::Data& given) -> Outcome { return describe(given.get("show").getText()); };
        const auto tidy = [this](const core::Data& /*given*/) -> Outcome
        {
            getEditor().show(*this);
            refresh();
            arrange();
            return core::Data();
        };
        const auto show = [this](const core::Data& given) -> Outcome { return showNamed(given.get("name").getText()); };
        commands.add({ .name = "event chart",
                       .help = "What the Event System window shows: boxes, and the lines from what tells of events to what does something about them",
                       .run = chart,
                       .arguments = { { "show", "only what's linked, only what has to do with what's chosen, or all that tells of anything", false, Argument::Kind::TEXT, { SHOWN.begin(), SHOWN.end() } } },
                       .canRun = isOpen });
        commands.add({ .name = "event arrange", .help = "Lays the event chart out anew, so that few lines cross", .run = tidy, .canRun = isOpen });
        commands.add({ .name = "event show", .help = "Goes to an event or an object in the Event System window", .run = show, .arguments = { { "name", "the event's, or the object's name, path or id" } }, .canRun = isOpen });
        CORE_ASSERT(commands.find("event chart") != nullptr);
    }

    void EventsWindow::onCodeGoes()
    {
        mChart = {};
        mBuiltFor.clear();
        mDrag = {};
        mHovered = {};
        CORE_ASSERT(mChart.getBoxes().empty());
    }

    std::string EventsWindow::nameScene()
    {
        const OpenScene& scene = getEditor().getScene();
        CORE_ASSERT(getEditor().getProject() != nullptr || !scene.isOpen());
        return scene.getPath().empty() ? std::string("unsaved") : scene.getPath();
    }

    std::string EventsWindow::describeWish()
    {
        const Kept& kept = getKept();
        std::string text = getEditor().describeSearched() + "|" + std::to_string((int)mWish.show) + (mWish.hasGlobal ? "g" : "") + (mWish.hasCode ? "c" : "") + (mWish.hasAnyone ? "a" : "");
        for (const objects::Id id : mWish.show == EventChart::Show::CHOSEN ? mWish.chosen : Edits::Ids())
        {
            text += "+" + objects::writeId(id);
        }
        CORE_ASSERT(!text.empty());
        text += mWish.show == EventChart::Show::CHOSEN ? "+" + mWish.event : std::string();
        for (const std::string& kin : mWish.apart)
        {
            text += "|" + kin;
        }
        return text + "|" + std::to_string(kept.added.size()) + "|" + std::to_string(kept.made.size());
    }

    ChartPlaces& EventsWindow::getPlaces()
    {
        CORE_ASSERT(mWish.show <= EventChart::Show::ALL);
        return mWish.show == EventChart::Show::CHOSEN ? mChosenPlaces : getKept().places;
    }

    void EventsWindow::followChoice()
    {
        const Edits::Ids& chosen = getEditor().getChosenEdits().getChosen();
        const std::string event = getEditor().getChosenEvent();
        if (mOwnChoice.has_value() && *mOwnChoice != chosen)
        {
            mOwnChoice.reset();
            mChosenLinks.clear();
            mChosenText.clear();
        }
        if (mOwnChoice.has_value() || (mWish.chosen == chosen && mWish.event == event) || (chosen.empty() && event.empty()))
        {
            return;
        }
        mWish.chosen = chosen;
        mWish.event = event;
        if (mWish.show == EventChart::Show::CHOSEN)
        {
            mChosenPlaces.clear();
            mBuiltFor.clear();
            mNeedsLook = true;
        }
        CORE_ASSERT(!mWish.chosen.empty() || !mWish.event.empty());
    }

    void EventsWindow::refresh()
    {
        const std::string scene = nameScene();
        if (scene != mScene)
        {
            mScene = scene;
            mNeedsLook = true;
            mBuiltFor.clear();
        }
        followChoice();
        const std::string wanted = describeWish();
        const bool isPlaying = getEditor().getPlayer().isPlaying();
        mAge += ImGui::GetIO().DeltaTime;
        const bool isOld = wanted != mBuiltFor && (!isPlaying || mBuiltFor.empty() || mAge > REFRESH_SECONDS);
        if (!isOld || (mDrag.kind != Drag::Kind::NONE && !mBuiltFor.empty()))
        {
            return;
        }
        mDrag = {};
        Kept& kept = getKept();
        mWish.added = kept.added;
        mWish.made = kept.made;
        mChart = EventChart(getEditor().listSources(), mWish);
        mBuiltFor = wanted;
        mAge = 0.0f;
        mHovered = {};
        ChartPlaces& places = getPlaces();
        for (const EventChart::Box& box : mChart.getBoxes())
        {
            const bool isNext = box.kind == EventChart::Box::Kind::EVENT ? box.key == "event:" + mNextEvent : std::find(box.objects.begin(), box.objects.end(), mNextObject) != box.objects.end();
            if (isNext && !places.contains(box.key))
            {
                places[box.key] = mNextPlace;
            }
        }
        mNextObject = {};
        mNextEvent.clear();
        placeNew(mChart, measure, places);
        const auto isGone = [this](const EventChart::Part& part) { return getEditor().describeSteps(part).getCount() == 0; };
        std::erase_if(mChosenLinks, isGone);
        CORE_ASSERT(places.size() >= mChart.getBoxes().size());
    }

    bool EventsWindow::isThere(objects::Id id) const
    {
        const std::vector<Edits*> all = getEditor().listEdits();
        CORE_ASSERT(!id.isNone());
        return std::any_of(all.begin(), all.end(), [id](const Edits* pEdits) { return findIn(*pEdits->getWorld(), id) != nullptr; });
    }

    void EventsWindow::onUpdate(float dt)
    {
        const bool isPlaying = getEditor().getPlayer().isPlaying();
        CORE_ASSERT(dt >= 0.0f);
        if (isPlaying == mIsCounting)
        {
            return;
        }
        mIsCounting = isPlaying;
        mCounts.forget();
        mCountedFor.clear();
        mRows.clear();
        mRowsVersion = 0;
        const EventChart before(getEditor().listEdited(), { .show = EventChart::Show::ALL }); // As some of it may be gone from the game soon
        mCounts.note(before, [](objects::Id /*id*/) { return true; });
        CORE_ASSERT(mRows.empty());
    }

    void EventsWindow::refreshCounts()
    {
        const objects::EventHistory& history = getEditor().getPlayer().getHistory();
        if (!mIsCounting || (mCountedFor == mBuiltFor && mCountedVersion == history.getVersion() && mCounts.isFor(mChart)))
        {
            return;
        }
        if (mCountedFor != mBuiltFor || !mCounts.isFor(mChart))
        {
            mCounts.note(mChart, [this](objects::Id id) { return isThere(id); });
        }
        mCounts.count(mChart, history);
        mCountedFor = mBuiltFor;
        mCountedVersion = history.getVersion();
        CORE_ASSERT(mCounts.isFor(mChart));
    }

    void EventsWindow::startOver()
    {
        mChosenPlaces.clear();
        if (!getKept().isByHand)
        {
            getKept().places.clear();
        }
        mNextObject = {};
        mNextEvent.clear();
        mBuiltFor.clear();
        mNeedsLook = true;
        refresh();
        CORE_ASSERT(!mBuiltFor.empty());
    }

    Vector2 EventsWindow::getPlace(std::size_t box) const
    {
        CORE_ASSERT(box < mChart.getBoxes().size());
        const auto kept = mKept.find(mScene);
        const ChartPlaces& places = mWish.show == EventChart::Show::CHOSEN || kept == mKept.end() ? mChosenPlaces : kept->second.places;
        const auto it = places.find(mChart.getBoxes()[box].key);
        return CORE_ASSERT(it != places.end()) ? it->second : Vector2{};
    }

    void EventsWindow::arrange()
    {
        ChartPlaces& places = getPlaces();
        places = arrangeChart(mChart, measure);
        getKept().isByHand = getKept().isByHand && mWish.show == EventChart::Show::CHOSEN;
        mNeedsLook = true;
        CORE_ASSERT(places.size() == mChart.getBoxes().size());
    }

    void EventsWindow::look(const std::vector<std::size_t>& boxes, float largest)
    {
        if (boxes.empty() || mSight.size.x <= 0.0f)
        {
            return;
        }
        Vector2 low = getPlace(boxes.front());
        Vector2 high = low;
        for (const std::size_t box : boxes)
        {
            const Vector2 place = getPlace(box);
            const Vector2 size = ChartShape::findSize(mChart.getBoxes()[box], measure);
            low = { std::min(low.x, place.x), std::min(low.y, place.y) };
            high = { std::max(high.x, place.x + size.x), std::max(high.y, place.y + size.y) };
        }
        mIsWhole = false;
        const float unit = mSight.scale / mZoom;
        const Vector2 room = { mSight.size.x / unit, mSight.size.y / unit };
        mZoom = std::clamp(std::min(room.x / (high.x - low.x + MARGIN * 2.0f), room.y / (high.y - low.y + MARGIN * 2.0f)), LEAST_ZOOM, largest);
        mSight.scale = unit * mZoom;
        mSight.at = { (low.x + high.x - room.x / mZoom) * 0.5f, (low.y + high.y - room.y / mZoom) * 0.5f };
        CORE_ASSERT(mSight.scale > 0.0f);
    }

    void EventsWindow::lookAtChosen(bool isOnlyIfHidden)
    {
        std::vector<std::size_t> chosen;
        for (std::size_t i = 0; i < mChart.getBoxes().size(); i++)
        {
            if (isChosen(mChart.getBoxes()[i]))
            {
                chosen.push_back(i);
            }
        }
        for (const EventChart::Line& line : mChart.getLines())
        {
            CORE_ASSERT(line.from.box < mChart.getBoxes().size());
            if (isChosen(line))
            {
                chosen.push_back(line.from.box);
                chosen.push_back(line.to.box);
            }
        }
        const auto isHidden = [this](std::size_t box)
        {
            const Vector2 place = getPlace(box);
            const Vector2 size = ChartShape::findSize(mChart.getBoxes()[box], measure);
            const ImVec2 low = mSight.show(place);
            const ImVec2 high = mSight.show({ place.x + size.x, place.y + size.y });
            return low.x < mSight.corner.x || low.y < mSight.corner.y || high.x > mSight.corner.x + mSight.size.x || high.y > mSight.corner.y + mSight.size.y;
        };
        if (!isOnlyIfHidden || mZoom < 0.5f || std::any_of(chosen.begin(), chosen.end(), isHidden))
        {
            look(chosen, std::max(1.0f, mZoom));
        }
    }

    void EventsWindow::addObject(objects::Id object, Vector2 at)
    {
        CORE_ASSERT(!object.isNone());
        std::vector<objects::Id>& added = getKept().added;
        if (std::find(added.begin(), added.end(), object) == added.end())
        {
            added.push_back(object);
        }
        const auto isIt = [object](const EventChart::Box& box) { return std::find(box.objects.begin(), box.objects.end(), object) != box.objects.end(); };
        mNextObject = std::any_of(mChart.getBoxes().begin(), mChart.getBoxes().end(), isIt) ? objects::Id() : object;
        mNextPlace = at;
        getEditor().choose({ object });
        mOwnChoice = getEditor().getChosenEdits().getChosen();
    }

    void EventsWindow::addEvent(const std::string& event, Vector2 at)
    {
        CORE_ASSERT(!event.empty());
        std::vector<std::string>& made = getKept().made;
        if (std::find(made.begin(), made.end(), event) == made.end())
        {
            made.push_back(event);
        }
        mWish.hasAnyone = true;
        mNextEvent = mChart.findBox("event:" + event) != nullptr ? std::string() : event;
        mNextPlace = at;
        getEditor().chooseEvent(event);
        mOwnChoice = Edits::Ids();
    }

    Outcome EventsWindow::showNamed(const std::string& name)
    {
        refresh();
        const std::vector<Editor::ShownEvent> events = getEditor().listEvents();
        const bool isEvent = mChart.findBox("event:" + name) != nullptr || std::any_of(events.begin(), events.end(), [&name](const Editor::ShownEvent& event) { return event.name == name; }) || objects::isInputEvent(name);
        core::Data data = core::Data::makeGroup();
        const Vector2 middle = mSight.find({ mSight.corner.x + mSight.size.x * 0.5f, mSight.corner.y + mSight.size.y * 0.5f });
        if (isEvent)
        {
            addEvent(name, middle);
            mGoTo = "event:" + name;
            data.set("event", name);
        }
        else
        {
            const core::Result<Edits::Ids> ids = getEditor().findNamed(name);
            if (!ids.isOk())
            {
                return Outcome::failure("there's no event called " + name + ", and " + ids.getError());
            }
            const objects::Id id = ids.getValue().front();
            addObject(id, middle);
            mGoTo = objects::writeId(id);
            data.set("object", getEditor().namePath(*getEditor().getEditsWith(id).find(id)));
        }
        getEditor().show(*this);
        CORE_ASSERT(!mGoTo.empty());
        return data;
    }

    core::Data EventsWindow::describe(const std::string& show)
    {
        refresh();
        EventChart::Wish wish = mWish;
        wish.show = show.empty() ? mWish.show : readShow(show);
        wish.chosen = getEditor().getChosenEdits().getChosen();
        wish.event = getEditor().getChosenEvent();
        const EventChart chart(getEditor().listSources(), wish);
        const std::vector<EventChart::Box>& all = chart.getBoxes();
        core::Data boxes = core::Data::makeList();
        for (const EventChart::Box& box : all)
        {
            constexpr std::array<const char*, 3> KINDS = { "object", "event", "gone" };
            core::Data each = core::Data::makeGroup();
            CORE_ASSERT((std::size_t)box.kind < KINDS.size());
            each.set("kind", KINDS[(std::size_t)box.kind]);
            each.set("name", box.title);
            each.set("count", (std::int64_t)box.objects.size());
            each.set("note", box.note);
            each.set("does", listPorts(box.ins));
            each.set("tells", listPorts(box.outs));
            boxes.add(std::move(each));
        }
        core::Data data = core::Data::makeGroup();
        data.set("boxes", std::move(boxes));
        data.set("lines", describeLines(chart));
        CORE_ASSERT(data.getCount() == 2);
        return data;
    }

    core::Data EventsWindow::describeLines(const EventChart& chart)
    {
        const std::vector<EventChart::Box>& all = chart.getBoxes();
        ChartCounts counts = mCounts;
        counts.note(chart, [this](objects::Id id) { return isThere(id); });
        counts.count(chart, getEditor().getPlayer().getHistory());
        core::Data lines = core::Data::makeList();
        for (const EventChart::Line& line : chart.getLines())
        {
            const ChartCounts::Count& count = counts.getLine((std::size_t)(&line - chart.getLines().data()));
            core::Data each = core::Data::makeGroup();
            each.set("event", line.event);
            each.set("from", all[line.from.box].title);
            each.set("to", all[line.to.box].title);
            each.set("does", all[line.to.box].ins[line.to.port].name);
            each.set("in_code", line.isCode());
            each.set("links", (std::int64_t)line.links.size());
            each.set("says", line.text);
            each.set("problem", line.problem);
            if (mIsCounting)
            {
                each.set("times", count.times);
                each.set("held_back", count.held);
            }
            lines.add(std::move(each));
        }
        CORE_ASSERT(lines.getCount() == chart.getLines().size());
        return lines;
    }

    void EventsWindow::onSave(core::Data& data) const
    {
        data.set("show", SHOWN[(std::size_t)mWish.show]);
        data.set("global", mWish.hasGlobal);
        data.set("code", mWish.hasCode);
        data.set("anyone", mWish.hasAnyone);
        data.set("history", mHasHistory);
        data.set("history_height", (double)mHistoryHeight);
        core::Data scenes = core::Data::makeGroup();
        for (const std::pair<const std::string, Kept>& each : mKept)
        {
            const Kept& kept = each.second;
            if ((!kept.isByHand && kept.added.empty() && kept.made.empty()) || each.first == "unsaved")
            {
                continue;
            }
            core::Data places = core::Data::makeGroup();
            for (const std::pair<const std::string, Vector2>& place : kept.isByHand ? kept.places : ChartPlaces())
            {
                core::Data spot = core::Data::makeList();
                spot.add((double)place.second.x);
                spot.add((double)place.second.y);
                places.set(place.first, std::move(spot));
            }
            core::Data added = core::Data::makeList();
            std::for_each(kept.added.begin(), kept.added.end(), [&added](objects::Id id) { added.add(objects::writeId(id)); });
            core::Data made = core::Data::makeList();
            std::for_each(kept.made.begin(), kept.made.end(), [&made](const std::string& event) { made.add(event); });
            core::Data scene = core::Data::makeGroup();
            scene.set("places", std::move(places));
            scene.set("added", std::move(added));
            scene.set("made", std::move(made));
            scenes.set(each.first, std::move(scene));
        }
        data.set("scenes", std::move(scenes));
        CORE_ASSERT(data.has("scenes"));
    }

    void EventsWindow::onLoad(const core::Data& data)
    {
        const core::Data& scenes = data.get("scenes");
        const std::string show = data.get("show").getText();
        mWish = { .show = std::find(SHOWN.begin(), SHOWN.end(), show) != SHOWN.end() ? readShow(show) : EventChart::Show::LINKED, .hasGlobal = data.get("global").getFlag(true), .hasCode = data.get("code").getFlag(true), .hasAnyone = data.get("anyone").getFlag(true) };
        mHasHistory = data.get("history").getFlag(true);
        mHistoryHeight = std::max(LEAST_HISTORY, (float)data.get("history_height").getNumber(190.0));
        mKept.clear();
        for (std::size_t i = 0; i < scenes.getCount() && scenes.isGroup(); i++)
        {
            Kept& kept = mKept[scenes.getName(i)];
            const core::Data& places = scenes.at(i).get("places");
            for (std::size_t j = 0; j < places.getCount() && places.isGroup(); j++)
            {
                const core::Data& spot = places.at(j);
                if (spot.getCount() == 2)
                {
                    kept.places[places.getName(j)] = { (float)spot.at(0).getNumber(), (float)spot.at(1).getNumber() };
                }
            }
            kept.isByHand = !kept.places.empty();
            const core::Data& added = scenes.at(i).get("added");
            for (std::size_t j = 0; j < added.getCount() && added.isList(); j++)
            {
                kept.added.push_back(objects::readId(added.at(j).getText()));
            }
            const core::Data& made = scenes.at(i).get("made");
            for (std::size_t j = 0; j < made.getCount() && made.isList(); j++)
            {
                kept.made.push_back(made.at(j).getText());
            }
            CORE_ASSERT(kept.isByHand || kept.places.empty());
        }
        mBuiltFor.clear();
        CORE_ASSERT(mBuiltFor.empty());
    }

    bool EventsWindow::isFound(const EventChart::Box& box) const
    {
        if (mSearch.empty())
        {
            return true;
        }
        const auto hasIt = [this](const EventChart::Port& port) { return hasText(port.name, mSearch) || hasText(port.label, mSearch); };
        CORE_ASSERT(!box.key.empty());
        return hasText(box.title, mSearch) || hasText(box.note, mSearch) || std::any_of(box.ins.begin(), box.ins.end(), hasIt) || std::any_of(box.outs.begin(), box.outs.end(), hasIt);
    }

    void EventsWindow::goToFound()
    {
        std::vector<std::size_t> found;
        for (std::size_t i = 0; i < mChart.getBoxes().size(); i++)
        {
            if (isFound(mChart.getBoxes()[i]))
            {
                found.push_back(i);
            }
        }
        if (found.empty())
        {
            return;
        }
        const std::size_t which = found[mFoundPlace++ % found.size()];
        const EventChart::Box& box = mChart.getBoxes()[which];
        CORE_ASSERT(which < mChart.getBoxes().size());
        look({ which }, std::max(1.0f, mZoom));
        click({ .kind = Hit::Kind::BOX, .box = which });
        CORE_ASSERT(mOwnChoice.has_value() || box.objects.empty());
    }

    void EventsWindow::drawBar()
    {
        ImGui::SetCursorPos({ ImGui::GetCursorPosX() + 6.0f, ImGui::GetCursorPosY() + 3.0f });
        if (ImGui::Button(ICON_FA_PLUS))
        {
            mAdding.clear();
            ImGui::OpenPopup("##add");
        }
        ImGui::SetItemTooltip("Show an object here, or make an event for anyone");
        drawAdding();
        ImGui::SameLine();
        ImGui::SetNextItemWidth(std::clamp(ImGui::GetWindowWidth() * 0.18f, 90.0f, 200.0f));
        if (ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Find an event or an object", &mSearch, ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_EscapeClearsAll))
        {
            goToFound();
            ImGui::SetKeyboardFocusHere(-1);
        }
        if (ImGui::IsItemEdited())
        {
            mFoundPlace = 0;
        }
        ImGui::SameLine();
        drawView();
        drawRightOfBar();
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() - 1.0f);
        CORE_ASSERT(mZoom > 0.0f);
    }

    void EventsWindow::drawView()
    {
        const std::array<std::pair<bool*, std::pair<const char*, const char*>>, 3> switches = { { { &mWish.hasGlobal, { ICON_FA_GLOBE, "What's in the Global scene" } }, { &mWish.hasCode, { ICON_FA_CODE, "What's written in C++" } }, { &mWish.hasAnyone, { ICON_FA_BULLHORN, "Events for anyone" } } } };
        bool isNew = false;
        ImGui::SetNextItemWidth(std::clamp(ImGui::GetWindowWidth() * 0.15f, 90.0f, 140.0f));
        CORE_ASSERT((std::size_t)mWish.show < SHOWN_LABELS.size());
        if (ImGui::BeginCombo("##show", SHOWN_LABELS[(std::size_t)mWish.show]))
        {
            for (std::size_t i = 0; i < SHOWN_LABELS.size(); i++)
            {
                if (ImGui::Selectable(SHOWN_LABELS[i], i == (std::size_t)mWish.show))
                {
                    mWish.show = (EventChart::Show)i;
                    isNew = true;
                }
            }
            ImGui::EndCombo();
        }
        for (const std::pair<bool*, std::pair<const char*, const char*>>& each : switches)
        {
            ImGui::SameLine();
            if (drawSwitch(each.second.first, each.second.second, *each.first))
            {
                *each.first = !*each.first;
                isNew = true;
            }
        }
        if (mIsCounting)
        {
            ImGui::SameLine();
            if (drawSwitch(ICON_FA_CLOCK_ROTATE_LEFT, "What has happened, one after the other", mHasHistory))
            {
                mHasHistory = !mHasHistory;
            }
        }
        if (isNew)
        {
            const Edits::Ids& chosen = getEditor().getChosenEdits().getChosen();
            const std::string event = getEditor().getChosenEvent();
            if (!chosen.empty() || !event.empty())
            {
                mWish.chosen = chosen;
                mWish.event = event;
            }
            startOver();
        }
        CORE_ASSERT(switches.size() == 3);
    }

    void EventsWindow::drawRightOfBar()
    {
        constexpr float WIDTH = 132.0f;
        ImGui::SameLine();
        ImGui::SetCursorPosX(std::max(ImGui::GetCursorPosX(), ImGui::GetWindowWidth() - WIDTH));
        if (drawSwitch(ICON_FA_DIAGRAM_PROJECT, "Lay it all out anew", false))
        {
            arrange();
        }
        ImGui::SameLine();
        if (drawSwitch(ICON_FA_EXPAND, "See all of it (A)", false))
        {
            mNeedsLook = true;
        }
        ImGui::SameLine();
        const std::string percent = std::to_string(std::lround(mZoom * 100.0f)) + "%###zoom";
        CORE_ASSERT(mZoom >= LEAST_ZOOM);
        if (ImGui::Button(percent.c_str(), { 52.0f, 0.0f }))
        {
            const Vector2 middle = mSight.find({ mSight.corner.x + mSight.size.x * 0.5f, mSight.corner.y + mSight.size.y * 0.5f });
            mIsWhole = false;
            mSight.scale /= mZoom;
            mZoom = 1.0f;
            mSight.at = { middle.x - mSight.size.x * 0.5f / mSight.scale, middle.y - mSight.size.y * 0.5f / mSight.scale };
        }
        ImGui::SetItemTooltip("Back to its usual size. The mouse wheel makes it larger and smaller.");
        CORE_ASSERT(mSight.scale > 0.0f);
    }

    std::string EventsWindow::pickInput(bool isFirstPicked) const
    {
        std::string picked;
        for (const objects::Connection& input : objects::listInputEvents())
        {
            const std::string name(input.name);
            CORE_ASSERT(!name.empty());
            if (!hasText(name, mAdding))
            {
                continue;
            }
            std::string label = getEventIcon(name);
            label += "  " + name;
            const bool isPicked = ImGui::Selectable(label.c_str());
            ImGui::SetItemTooltip("%s", std::string(input.help).c_str());
            if (picked.empty() && (isPicked || isFirstPicked))
            {
                picked = name;
            }
        }
        CORE_ASSERT(picked.empty() || objects::isInputEvent(picked));
        return picked;
    }

    void EventsWindow::drawAdding()
    {
        ImGui::SetNextWindowSize({ 300.0f, 0.0f });
        if (!ImGui::BeginPopup("##add"))
        {
            return;
        }
        if (ImGui::IsWindowAppearing())
        {
            ImGui::SetKeyboardFocusHere();
        }
        ImGui::SetNextItemWidth(-1.0f);
        const bool isEntered = ImGui::InputTextWithHint("##name", "An object, or a new event", &mAdding, ImGuiInputTextFlags_EnterReturnsTrue);
        const Vector2 middle = mSight.find({ mSight.corner.x + mSight.size.x * 0.4f, mSight.corner.y + mSight.size.y * 0.4f });
        std::size_t count = 0;
        bool isDone = false;
        for (const Edits* pEdits : getEditor().listEdits())
        {
            CORE_ASSERT(pEdits->getWorld() != nullptr);
            for (const GameObject* pObject : pEdits->getWorld()->list())
            {
                if (count >= MOST_TO_ADD || isDone || !hasText(pObject->getName(), mAdding))
                {
                    continue;
                }
                count++;
                ImGui::PushID(objects::writeId(pObject->getId()).c_str());
                const bool isPicked = ImGui::Selectable((std::string(getObjectIcon(*pObject)) + "  " + getEditor().namePath(*pObject) + "###object").c_str());
                ImGui::PopID();
                if (isPicked || (isEntered && count == 1))
                {
                    addObject(pObject->getId(), middle);
                    isDone = true;
                }
            }
        }
        const std::string input = !isDone ? pickInput(isEntered && count == 0) : std::string();
        if (!input.empty())
        {
            addEvent(input, middle);
            isDone = true;
        }
        const std::string event = !objects::isInputEvent(makeEventName(mAdding)) ? makeEventName(mAdding) : std::string();
        if (!event.empty() && !isDone)
        {
            ImGui::Separator();
            if (ImGui::Selectable((ICON_FA_BULLHORN "  New event: " + event + "###event").c_str()) || (isEntered && count == 0))
            {
                addEvent(event, middle);
                isDone = true;
            }
        }
        if (isDone)
        {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
        CORE_ASSERT(count <= MOST_TO_ADD);
    }

    void EventsWindow::onDraw()
    {
        refresh();
        refreshCounts();
        drawBar();
        ImVec2 size = ImGui::GetContentRegionAvail();
        const bool isHistoryDrawn = isHistoryShown() && size.y > LEAST_HISTORY + LEAST_CHART;
        if (isHistoryDrawn)
        {
            mHistoryHeight = std::clamp(mHistoryHeight, LEAST_HISTORY, size.y - LEAST_CHART);
            size.y -= mHistoryHeight;
        }
        if (getEditor().listEdits().empty() || size.x < 1.0f || size.y < 1.0f)
        {
            ImGui::TextDisabled("  There's no scene open");
            return;
        }
        mSight.corner = ImGui::GetCursorScreenPos();
        mNeedsLook = mNeedsLook || (mIsWhole && (size.x != mSight.size.x || size.y != mSight.size.y));
        mSight.size = size;
        mSight.scale = ImGui::GetFontSize() / 15.0f * mZoom; // As the chart is laid out for letters of that size
        ImGui::InvisibleButton("##chart", size, ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonRight | ImGuiButtonFlags_MouseButtonMiddle);
        const bool isHovered = ImGui::IsItemHovered();
        takeDropped();
        if (std::exchange(mNeedsLook, false))
        {
            std::vector<std::size_t> all(mChart.getBoxes().size());
            for (std::size_t i = 0; i < all.size(); i++)
            {
                all[i] = i;
            }
            look(all, 1.0f);
            mIsWhole = true;
        }
        if (!mGoTo.empty() && mBuiltFor == describeWish())
        {
            lookAtChosen(true);
            mGoTo.clear();
        }
        useMouse(isHovered);
        useKeys();
        ImDrawList& list = *ImGui::GetWindowDrawList();
        list.PushClipRect(mSight.corner, { mSight.corner.x + size.x, mSight.corner.y + size.y }, true);
        drawChart(list);
        list.PopClipRect();
        drawPopups();
        if (isHovered && mDrag.kind == Drag::Kind::NONE && !mPicker.isOpen())
        {
            drawTip();
        }
        if (isHistoryDrawn)
        {
            ImGui::SetCursorScreenPos({ mSight.corner.x, mSight.corner.y + size.y });
            drawHistory();
        }
        CORE_ASSERT(mSight.scale > 0.0f);
    }
}
