#include "InputTranslator.h"
#include "GameEvents.h"

#include <core/EventSystem.h>

#include "core/Assert.h"

InputTranslator::InputTranslator()
{
    if (!CORE_ASSERT(core::EventSystem::getInstance() != nullptr))
    {
        return;
    }
    core::EventSystem* pEventSystem = core::EventSystem::getInstance();
    pEventSystem->addListener(engine::KEYBOARD_EVENT, this);
    pEventSystem->addListener(engine::MOUSE_EVENT, this);
}

void InputTranslator::handleEvent(const core::Event& theEvent)
{
    if (theEvent.getType() == engine::MOUSE_EVENT)
    {
        handleMouse(static_cast<const engine::MouseEvent&>(theEvent));
    }
    else if (theEvent.getType() == engine::KEYBOARD_EVENT)
    {
        handleKey(static_cast<const engine::KeyboardEvent&>(theEvent));
    }
}

void InputTranslator::handleMouse(const engine::MouseEvent& theEvent) const
{
    CORE_ASSERT((int)theEvent.getButton() >= 0);
    core::EventSystem* pEventSystem = core::EventSystem::getInstance();
    if (!CORE_ASSERT(pEventSystem != nullptr) || theEvent.getAction() != engine::InputAction::PRESSED)
    {
        return;
    }
    if (theEvent.getButton() == engine::MouseButton::LEFT)
    {
        pEventSystem->fireEvent(UnitPositionEvent(ADD_UNIT, theEvent.getPosition()));
    }
    else if (theEvent.getButton() == engine::MouseButton::MIDDLE)
    {
        pEventSystem->fireEvent(UnitPositionEvent(DELETE_UNIT_AT, theEvent.getPosition()));
    }
}

void InputTranslator::handleKey(const engine::KeyboardEvent& theEvent) const
{
    core::EventSystem* pEventSystem = core::EventSystem::getInstance();
    if (!CORE_ASSERT(pEventSystem != nullptr) || theEvent.getAction() != engine::InputAction::PRESSED)
    {
        return;
    }
    switch (theEvent.getKey())
    {
    case engine::Key::ESCAPE:
        pEventSystem->fireEvent(core::Event(QUIT_GAME));
        break;
    case engine::Key::R:
        pEventSystem->fireEvent(core::Event(RESET_SCENE));
        break;
    case engine::Key::SPACE:
        pEventSystem->fireEvent(core::Event(TOGGLE_PAUSE));
        break;
    case engine::Key::ENTER:
        pEventSystem->fireEvent(core::Event(TOGGLE_LAST_UNIT_ANIMATION));
        break;
    case engine::Key::F:
        pEventSystem->fireEvent(core::Event(FREEZE_UNITS));
        break;
    case engine::Key::BACKSPACE:
        pEventSystem->fireEvent(core::Event(DELETE_ALL_UNITS));
        break;
    default:
        break;
    }
}
