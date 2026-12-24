#pragma once

#include <string>

#include <objects/GameObject.h>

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
        void drawComponent(Edits& edits, objects::GameObject& object, objects::Component& component);
        void drawComponentMenu(const objects::Component& component, const std::string& name);
        // Those of the object, or of the component with that name
        void drawValues(Edits& edits, objects::GameObject& object, const std::string& component);
        void drawValue(Edits& edits, const objects::Property& property, const Address& address, const objects::World& world);
        void drawAdding(Edits& edits);
        void drawFacts(objects::GameObject& object) const;
        // Whether they all have the same value there
        [[nodiscard]] static bool isSameForAll(const Edits& edits, const Address& address, const core::Data& value);
        std::vector<std::string> findFilesFor(std::string_view endings) const;

        Detail mDetail;
        ValueEditor mValues;
        std::string mSearch; // For a component to add
        std::string mRemoved; // A component that was asked to go, once everything is drawn
        std::string mShifted;
        int mShiftedBy = 0;
    };
}
