#pragma once

#include <string>
#include <string_view>

#include <core/Data.h>
#include <core/Result.h>
#include <objects/GameObject.h>

namespace editor
{
    // One value of an object, as commands name it: "position", "position.x", "Light.intensity", or "Light:2.intensity" for
    // the second light it has
    struct Address
    {
        std::string component; // Such as "Light" or "Light:2", or empty for the object's own
        std::string value;
        int axis = -1; // Of a vector: 0 for x, 1 for y and 2 for z, or -1 for all of it
    };

    // Where one of those leads
    struct Place
    {
        objects::Object* pObject = nullptr; // The object, or the component
        objects::Property property;
        int axis = -1;
    };

    // What it lists in visit(), and whether it's on when it's a component
    objects::Properties listValues(objects::Object& object);
    // Sets those that are given by their names, as those are listed
    void setValues(objects::Object& object, const core::Data& values);

    objects::Component* findComponent(const objects::GameObject& object, std::string_view name);
    // The other way round, such as "Light" for the first and "Light:2" for the second
    std::string nameComponent(const objects::Component& component);

    core::Result<Address> readAddress(const objects::GameObject& object, std::string_view text);
    std::string writeAddress(const Address& address);
    core::Result<Place> findPlace(objects::GameObject& object, const Address& address);
    // What it is in the object's prefab. Nothing when it isn't from one, or that has no such component.
    core::Data findOriginalValue(objects::GameObject& object, const Address& address);
    // The same, when what the object is like there is known already; see World::findOriginal()
    core::Data findOriginalValue(objects::GameObject& object, const core::Data& original, const Address& address);
}
