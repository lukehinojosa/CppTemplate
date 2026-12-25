#pragma once

#include <concepts>
#include <cstddef>
#include <functional>
#include <memory>
#include <string_view>

#include <core/Data.h>

#include "Id.h"
#include "Property.h"

namespace objects
{
    class World;

    // Something that can happen: any struct with a TYPE, such as "CoinTaken". When it carries anything it has a visit() that
    // lists it, as components do.
    template<typename T>
    concept IsEvent = std::copy_constructible<T> && requires {
        { T::TYPE } -> std::convertible_to<std::string_view>;
    };

    // One that has happened, whatever type it is, and who told of it
    struct Told
    {
        std::string_view name{};
        std::size_t size = 0; // Of its struct
        const void* pEvent = nullptr;
        std::function<std::shared_ptr<const void>()> copy{}; // For when it has to wait
        std::function<core::Data(const void*)> save{}; // What one of those carries, by name
        const World* pWorld = nullptr;
        Id object{}; // None when it wasn't a component
        Id component{};
    };

    // Only good for as long as the event is
    template<IsEvent T> Told makeTold(const T& event)
    {
        Told told;
        told.name = T::TYPE;
        told.size = sizeof(T);
        told.pEvent = &event;
        told.copy = [&event]() -> std::shared_ptr<const void> { return std::make_shared<const T>(event); };
        told.save = []([[maybe_unused]] const void* pEvent) -> core::Data
        {
            Properties values;
            if constexpr (requires(T& any) { any.visit(values); })
            {
                T same = *static_cast<const T*>(pEvent); // As it's only listed for changing
                same.visit(values);
                return values.save();
            }
            return values.save();
        };
        return told;
    }
}
