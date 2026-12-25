#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include <core/Assert.h>

#include "Property.h"

namespace objects
{
    class Component;

    // What can be said about a value that's published, besides its name. All of it is optional.
    struct Publishing
    {
        std::string_view help{};
        double full = 0.0; // What it is when a bar of it is full, such as the most health there can be
        bool isSaved = false; // Kept between runs, and put back before onStart(). Only one thing can save each name.
        std::vector<std::string_view> choices{}; // The names of an enum's, in its order
    };

    // One that a component has published. Use it at once, as it goes when its component does.
    struct NamedValue
    {
        Property property; // Its name, and how to read and change it
        double full = 0.0;
        bool isSaved = false;
        Component* pOwner = nullptr;

        // How much of a bar it fills, from 0 to 1, which is nothing when it's never full
        float getShare() const;
    };

    // What Component::publish() gives its values to. Anything Properties can hold can be published.
    class NamedValues
    {
    public:
        explicit NamedValues(Component& owner) : mpOwner(&owner) {}
        // As with Properties
        NamedValues(Component& owner, core::Snapshot& snapshot) : mpOwner(&owner), mpSnapshot(&snapshot) {}

        // Without a name it isn't published
        template<typename T> void operator()(std::string_view name, T& value, const Publishing& about = {})
        {
            if (name.empty())
            {
                return;
            }
            if (mpSnapshot != nullptr)
            {
                mpSnapshot->add(value);
                return;
            }
            Properties one;
            one(name, value, { .help = about.help, .choices = about.choices });
            CORE_ASSERT(one.getAll().size() == 1);
            mList.push_back({ one.getAll().front(), about.full, about.isSaved, mpOwner });
        }

        const std::vector<NamedValue>& getAll() const& { return mList; }
        const std::vector<NamedValue>& getAll() && = delete; // As with Properties
        const NamedValue* find(std::string_view name) const;

    private:
        Component* mpOwner;
        core::Snapshot* mpSnapshot = nullptr;
        std::vector<NamedValue> mList;
    };

    // As players see it: 5, 2.75, yes, or the text itself. Numbers can have so many digits after the point.
    std::string showValue(const core::Data& value, std::optional<int> digits = {});
}
