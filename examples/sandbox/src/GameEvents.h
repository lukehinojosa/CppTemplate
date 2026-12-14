#pragma once

#include <engine/InterfaceEvent.h>
#include <engine/Math.h>

// What the game reacts to, decoupled from which key or button caused it
enum GameEventType : core::EventType
{
    QUIT_GAME = engine::NUM_INTERFACE_EVENT_TYPES,
    RESET_SCENE,
    TOGGLE_PAUSE,
    ADD_UNIT,
    DELETE_UNIT_AT,
    DELETE_ALL_UNITS,
    TOGGLE_LAST_UNIT_ANIMATION,
    FREEZE_UNITS,
    NUM_GAME_EVENT_TYPES
};

// Game events that need a screen position (ADD_UNIT, DELETE_UNIT_AT) carry it here
class UnitPositionEvent : public core::Event
{
public:
    UnitPositionEvent(GameEventType type, engine::Vector2 position) : Event(type), mPosition(position) {}

    engine::Vector2 getPosition() const { return mPosition; }

private:
    engine::Vector2 mPosition;
};
