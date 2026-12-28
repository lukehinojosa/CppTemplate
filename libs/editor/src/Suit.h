#pragma once

#include <string>

#include <engine/FileChoices.h>
#include <engine/Model.h>

namespace objects
{
    class Character;
    class Component;
    class ComputeShader;
    class GameObject;
    class Model;
    class Sprite;
    class Walker;
}

// What goes with how something looks: how a drawing is shown, what there is to bump into, and who walks about as it
namespace editor
{
    // Of somebody it's as they stand, as they'd be put too high by what their legs could reach
    [[nodiscard]] bool findStandingBox(const objects::GameObject& object, engine::Box& box);
    // Where a picture is seen from is also where what's solid about it is
    void suitPicture(const objects::GameObject& object, objects::Component& added, const std::string& view);
    void suitView(objects::Component& added, const std::string& view); // Whatever it looks like
    // The same for a component that's added by hand
    void suitAdded(const objects::GameObject& object, objects::Component& added);
    // How a drawing is shown, going by where it's to be seen, and what it does at first
    void setUp(objects::Sprite& sprite, const engine::FileChoices& choices);
    void setUp(objects::Model& model);
    // Something to paint on, for one that paints
    void setUp(objects::ComputeShader& shader);
    // What was chosen for a model or a drawing to have to bump into, as large as it is
    void addBody(objects::GameObject& object, const engine::FileChoices& choices);
    // Has somebody be as large as they look
    void fitWalker(objects::Character& walker);
    // Has the player walk about as it, when it's meant for that and nobody else is there yet
    void addPlayer(objects::GameObject& object, const engine::FileChoices& choices);
    // Where the player sees them from
    void setUp(objects::Walker& walker, const std::string& view);
}
