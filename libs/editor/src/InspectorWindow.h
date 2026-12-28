#pragma once

#include <string>

#include <objects/EventHistory.h>
#include <objects/GameObject.h>
#include <objects/Link.h>

#include "ActionPicker.h"
#include "ValueEditor.h"
#include "editor/Address.h"
#include "editor/Edits.h"
#include "editor/Window.h"

namespace editor
{
    // The values of what's chosen in the Hierarchy, and of each component it has. With several chosen, a change is made to
    // all of them that have that value.
    class InspectorWindow : public Window
    {
    public:
        enum class Detail
        {
            USUAL,
            ALL // With Ids, and values that decide nothing as things are
        };

        InspectorWindow(const std::string& title, Detail detail);

        void onDraw() override;

    private:
        void drawHeader(Edits& edits, objects::GameObject& object);
        // What it's from, when that's a prefab, and what can be done about it
        void drawPrefab(objects::GameObject& object);
        // For a value that isn't what the prefab has
        void drawChangeMenu(const Address& address);
        // Has mOriginal be for that object
        void readOriginal(const Edits& edits, objects::GameObject& object);
        void drawComponent(Edits& edits, objects::GameObject& object, objects::Component& component);
        // What a shader can begin with, or why nothing is seen of it
        void drawShader(objects::Component& component, const std::string& name);
        void drawComponentMenu(const objects::Component& component, const std::string& name);
        // Those of the object, or of the component with that name
        void drawValues(Edits& edits, objects::GameObject& object, const std::string& component);
        void drawValue(Edits& edits, const objects::Property& property, const Address& address, objects::GameObject& object);
        void drawAdding(Edits& edits);
        // In InspectorEvents.cpp. What it tells of and hears, and the links to it from other objects.
        void drawEvents(Edits& edits, objects::GameObject& object);
        // One that it tells of, with a button to link it to something
        void drawTold(Edits& edits, const objects::Connection& told);
        // An event that's chosen instead of an object, with all that tells of it and hears it
        void drawChosenEvent(const std::string& event);
        // Makes a link of what was picked for the event that asked for it
        void linkPicked();
        // Short enough for its title
        static std::string nameLink(const objects::Link& link);
        // Above a link's values: all that it does in words, and why it can't if it can't
        void drawLink(const objects::Link& link);
        // To pause the game when that happens, and to have it happen
        void drawPlayRow(const objects::EventHistory::Stop& stop);
        // Whether a value has any use there, besides what it says itself
        [[nodiscard]] static bool isShown(const objects::Object& listed, const objects::Property& property);
        void drawFacts(objects::GameObject& object) const;
        // Whether they all have the same value there
        [[nodiscard]] static bool isSameForAll(const Edits& edits, const Address& address, const core::Data& value);

        // What the chosen object is like in its prefab
        struct Original
        {
            objects::Id id{};
            const objects::World* pWorld = nullptr;
            int version = -1; // Of that
            core::Data data; // Nothing when it isn't from one
            bool isChanged = false; // Anything in the whole instance
        };

        Detail mDetail;
        Original mOriginal;
        std::string mCommand; // That was asked for, once everything is drawn
        core::Data mGiven;
        ValueEditor mValues;
        ActionPicker mPicker; // For what's to be done about an event
        std::string mPickedFor; // Which
        std::string mSearch; // For a component to add
        std::string mRemoved; // A component that was asked to go, once everything is drawn
        std::string mShifted;
        int mShiftedBy = 0;
    };
}
