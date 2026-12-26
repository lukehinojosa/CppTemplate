#include "InspectorWindow.h"

#include <algorithm>
#include <string>
#include <vector>

#include <IconsFontAwesome6.h>
#include <imgui.h>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/Actions.h>
#include <objects/InputEvents.h>
#include <objects/Link.h>

#include "Icons.h"
#include "Look.h"
#include "editor/Editor.h"

// What the Inspector shows of an object's events and links
namespace editor
{
    using objects::Connection;
    using objects::GameObject;
    using objects::Link;

    namespace
    {
        // What its components hear by themselves, as its links are shown with their values
        std::vector<Connection> listHeard(const GameObject& object)
        {
            std::vector<Connection> all;
            for (const std::unique_ptr<objects::Component>& pComponent : object.getComponents())
            {
                CORE_ASSERT(pComponent != nullptr);
                objects::Events events(*pComponent);
                pComponent->connect(events);
                const auto isHeard = [&pComponent](const Connection& connection) { return connection.kind == Connection::Kind::HEARS && pComponent->getType() != Link::TYPE; };
                std::copy_if(events.getAll().begin(), events.getAll().end(), std::back_inserter(all), isHeard);
            }
            return all;
        }

        std::string describeHeard(const Connection& heard, const objects::World& world)
        {
            CORE_ASSERT(!heard.name.empty());
            const objects::Object* pFrom = heard.isFromOne ? findIn(world, heard.from) : nullptr;
            return "Hears " + std::string(heard.name) + (!heard.isFromOne ? " anywhere" : pFrom != nullptr ? " at " + pFrom->getName() : ", but from none yet");
        }
    }

    bool InspectorWindow::isShown(const objects::Object& listed, const objects::Property& property)
    {
        CORE_ASSERT(!property.name.empty());
        if (listed.getType() != Link::TYPE || property.name != "with" || !property.hints.isUsed)
        {
            return property.hints.isUsed;
        }
        const Link& link = static_cast<const Link&>(listed);
        GameObject* pTarget = link.findTarget();
        const std::vector<objects::Action> actions = pTarget != nullptr ? objects::listActions(*pTarget) : std::vector<objects::Action>();
        return !link.with.empty() || std::any_of(actions.begin(), actions.end(), [&link](const objects::Action& action) { return action.name == link.does && action.takes.has_value(); });
    }

    std::string InspectorWindow::nameLink(const Link& link)
    {
        const GameObject* pTarget = link.findTarget();
        CORE_ASSERT(link.getType() == Link::TYPE);
        if (link.event.empty())
        {
            return "Link";
        }
        const std::string target = pTarget != nullptr && pTarget != &link.getObject() ? pTarget->getName() + " " : std::string();
        return link.event + (link.does.empty() ? std::string() : ": " + target + link.does);
    }

    void InspectorWindow::drawLink(const Link& link)
    {
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
        ImGui::TextWrapped("%s", link.describe().c_str());
        ImGui::PopStyleColor();
        const std::string problem = link.findProblem();
        CORE_ASSERT(link.hasObject());
        if (!problem.empty())
        {
            ImGui::PushStyleColor(ImGuiCol_Text, WARNING_COLOR);
            ImGui::TextWrapped("%s", problem.c_str());
            ImGui::PopStyleColor();
        }
        drawPlayRow({ .of = link.getId() });
    }

    void InspectorWindow::drawPlayRow(const objects::EventHistory::Stop& stop)
    {
        const bool isLink = stop.event.empty();
        const bool isPlaying = getEditor().getPlayer().isPlaying();
        bool isOn = getEditor().hasStop(stop);
        CORE_ASSERT(!isLink || !stop.of.isNone());
        ImGui::BeginDisabled(!isPlaying);
        if (ImGui::Button(isLink ? ICON_FA_PLAY "  Try It" : ICON_FA_PLAY "  Make It Happen"))
        {
            getEditor().act({ .kind = isLink ? objects::HandAct::Kind::TRY : objects::HandAct::Kind::TELL, .of = stop.of, .name = stop.event });
        }
        ImGui::EndDisabled();
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip | ImGuiHoveredFlags_AllowWhenDisabled))
        {
            ImGui::SetTooltip("%s", !isPlaying ? "Once the game plays" : isLink ? "Does what it's for right now, whatever is on the way there" : "With what it usually carries, from nobody in particular");
        }
        if (isLink) // Or there may be no room beside it
        {
            ImGui::SameLine();
        }
        if (ImGui::Checkbox("Pause the game when it happens", &isOn))
        {
            getEditor().setStop(stop, isOn);
        }
        CORE_ASSERT(getEditor().hasStop(stop) == isOn);
    }

    void InspectorWindow::linkPicked()
    {
        const std::optional<ActionPicker::Picked> picked = mPicker.draw();
        if (!picked.has_value())
        {
            return;
        }
        const Edits::Ids senders = getEditor().getChosenEdits().getChosen(); // None when it's the event that's chosen
        const bool isAnnounced = !picked->event.empty();
        CORE_ASSERT(!mPickedFor.empty());
        CORE_ASSERT(isAnnounced || !picked->object.isNone());
        const bool isEachItself = isAnnounced || senders == Edits::Ids{ picked->object };
        Editor::LinkWish wish = { .senders = senders, .event = mPickedFor, .targets = isEachItself ? Edits::Ids() : Edits::Ids{ picked->object }, .does = isAnnounced ? std::string(objects::ANNOUNCE) : picked->action };
        wish.steps.set("with", picked->event);
        const core::Result<std::vector<EventChart::Part>> made = getEditor().makeLinks(wish);
        if (!made.isOk())
        {
            engine::logWarning("EDITOR: %s", made.getError().c_str());
            return;
        }
        if (!senders.empty())
        {
            getEditor().showComponent(made.getValue().back().component);
        }
    }

    void InspectorWindow::drawChosenEvent(const std::string& event)
    {
        const std::vector<Editor::ShownEvent> all = getEditor().listEvents();
        const auto it = std::find_if(all.begin(), all.end(), [&event](const Editor::ShownEvent& each) { return each.name == event; });
        const Editor::ShownEvent shown = it != all.end() ? *it : Editor::ShownEvent{ .name = event };
        const std::vector<Editor::ShownEvent::End>& ends = shown.ends;
        CORE_ASSERT(!event.empty());
        ImGui::AlignTextToFramePadding();
        ImGui::Text("%s  %s", getEventIcon(event), event.c_str());
        std::string carried;
        for (const objects::Property& value : shown.listCarried())
        {
            carried += (carried.empty() ? "" : ", ") + std::string(value.name);
        }
        ImGui::TextDisabled("%s", carried.empty() ? "An event, for whoever hears it" : ("An event that carries " + carried).c_str());
        drawPlayRow({ .event = event });
        objects::Id chosen;
        for (const Connection::Kind kind : { Connection::Kind::TELLS, Connection::Kind::HEARS })
        {
            const bool isTold = kind == Connection::Kind::TELLS;
            ImGui::Spacing();
            ImGui::SeparatorText(isTold ? "Told by" : "Heard by");
            bool isAny = false;
            for (const Editor::ShownEvent::End& end : ends)
            {
                const GameObject* pObject = getEditor().getEditsWith(end.object).find(end.object);
                if (end.connection.kind != kind || pObject == nullptr)
                {
                    continue;
                }
                isAny = true;
                ImGui::PushID(objects::writeId(end.component).c_str());
                const std::string text = getEditor().namePath(*pObject) + (end.connection.help.empty() ? "" : ": " + std::string(end.connection.help));
                chosen = ImGui::Selectable(text.c_str()) ? end.object : chosen;
                ImGui::SetItemTooltip("%s", end.type == Link::TYPE ? "By a link. Click to choose it." : ("In the code of " + end.type + ". Click to choose it.").c_str());
                ImGui::PopID();
            }
            if (!isAny)
            {
                ImGui::TextDisabled("%s", isTold && objects::isInputEvent(event) ? "The player" : isTold ? "Nobody yet. Drag a line to it in the chart, or have a link announce it." : "Nobody yet");
            }
        }
        ImGui::Spacing();
        if (ImGui::Button(ICON_FA_PLUS "  Add a Listener###listener", { -1.0f, 0.0f }))
        {
            mPickedFor = event;
            mPicker.open(getEditor(), {}, false);
        }
        if (!chosen.isNone())
        {
            getEditor().choose({ chosen });
        }
        CORE_ASSERT(!ends.empty() || chosen.isNone());
    }

    void InspectorWindow::drawTold(Edits& edits, const Connection& told)
    {
        const std::string name(told.name);
        CORE_ASSERT(!name.empty());
        ImGui::PushID(name.c_str());
        std::string carried;
        for (const objects::Property& value : told.values)
        {
            carried += (carried.empty() ? " with " : ", ") + std::string(value.name);
        }
        if (ImGui::Button(ICON_FA_PLUS "###link", { ImGui::GetFrameHeight(), 0.0f }))
        {
            CORE_ASSERT(!edits.getChosen().empty());
            mPickedFor = name;
            mPicker.open(getEditor(), {}, true);
        }
        ImGui::SetItemTooltip("Have something done when it happens");
        ImGui::SameLine();
        ImGui::AlignTextToFramePadding();
        ImGui::Text("Tells of %s", name.c_str());
        if (!told.help.empty())
        {
            ImGui::SetItemTooltip("%s", std::string(told.help).c_str());
        }
        ImGui::SameLine(0.0f, 0.0f);
        ImGui::TextDisabled("%s", carried.c_str());
        ImGui::PopID();
    }

    void InspectorWindow::drawEvents(Edits& edits, GameObject& object)
    {
        CORE_ASSERT(edits.getWorld() == &object.getWorld());
        const std::vector<Connection> told = objects::listTold(object);
        const std::vector<Connection> heard = listHeard(object);
        const std::vector<Link*> links = getEditor().listLinksTo(object);
        if (told.empty() && heard.empty() && links.empty())
        {
            return;
        }
        ImGui::Spacing();
        if (!ImGui::CollapsingHeader("Events", ImGuiTreeNodeFlags_DefaultOpen))
        {
            return;
        }
        for (const Connection& each : told)
        {
            drawTold(edits, each);
        }
        for (const Connection& each : heard)
        {
            ImGui::TextUnformatted(describeHeard(each, object.getWorld()).c_str());
            ImGui::SetItemTooltip("%s%sIn its code", std::string(each.help).c_str(), each.help.empty() ? "" : "\n");
        }
        objects::Id chosen;
        for (const Link* pLink : links)
        {
            CORE_ASSERT(pLink != nullptr);
            ImGui::PushID(objects::writeId(pLink->getId()).c_str());
            const std::string text = "Does " + (pLink->does.empty() ? "nothing yet" : pLink->does) + " on " + (pLink->event.empty() ? "nothing yet" : pLink->event) + " (" + pLink->getName() + ")";
            chosen = ImGui::Selectable(text.c_str()) ? pLink->getObject().getId() : chosen;
            ImGui::SetItemTooltip("%s\nA link of %s. Click to choose that.", pLink->describe().c_str(), pLink->getName().c_str());
            ImGui::PopID();
        }
        if (!chosen.isNone())
        {
            getEditor().choose({ chosen });
        }
    }
}
