#include "InspectorWindow.h"

#include <algorithm>
#include <string>
#include <vector>

#include <IconsFontAwesome6.h>
#include <imgui.h>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/Actions.h>
#include <objects/Link.h>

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
    }

    void InspectorWindow::drawTold(Edits& edits, const Connection& told) const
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
            core::Data values = core::Data::makeGroup();
            values.set("event", name);
            const Edits::Outcome added = edits.addComponent(edits.getChosen(), Link::TYPE, values);
            if (!added.isOk())
            {
                engine::logWarning("EDITOR: %s", added.getError().c_str());
            }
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
