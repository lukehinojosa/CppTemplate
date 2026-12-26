#pragma once

#include <functional>
#include <string>
#include <string_view>
#include <vector>

// What a Sound or an Effect goes off with by itself: a move that its object does, such as "jump", or a mark in one, such as
// "footstep". Both are known by their names, so what the object looks like can change without either of them.
namespace objects
{
    class Events;
    class GameObject;

    // Whether they're the same but for capitals and what's between the words, so that "Foot Step" is "footstep"
    [[nodiscard]] bool isSameName(std::string_view one, std::string_view other);

    // Whoever does the moves that something is for: the Walker it's part of, or else the nearest object it's on or inside that
    // has a Model or a Sprite
    GameObject& findDoer(GameObject& object);
    // Whether something told by one object is also about another, as it's part of the same one that moves
    [[nodiscard]] bool isPartOf(const GameObject* pTeller, GameObject& object);
    // The names there are to choose from, with those that anyone who walks about has
    std::vector<std::string> listCues(GameObject& object);

    // For connect(): plays with that move or mark, and stops with the next move if it should only last as long
    void hearCue(Events& events, GameObject& object, const std::string& when, const std::function<void()>& play, const std::function<void()>& stop);
}
