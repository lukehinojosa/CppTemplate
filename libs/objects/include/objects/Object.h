#pragma once

#include <cstdint>
#include <string>
#include <string_view>

#include <core/Data.h>
#include <core/Trackable.h>

namespace objects
{
    class Properties;
    class World;

    // What something is known by for as long as it lasts, in files as well. It stays the same when it's renamed or moved.
    struct Id
    {
        std::uint64_t value = 0; // 0 is none

        [[nodiscard]] bool isNone() const { return value == 0; }
        friend bool operator==(Id, Id) = default;
    };

    // As files have it, such as "3f09a1c4be27", and back again. None when it isn't one.
    std::string writeId(Id id);
    Id readId(std::string_view text);

    // Anything in a World: a GameObject, or one of the components it's made of. Each has an Id, a name, and values it lists
    // once in visit(), which is all that scene files, the editor's Inspector, undo and the command line need to know of it.
    class Object : public core::Trackable
    {
    public:
        virtual ~Object() = default;
        Object(const Object&) = delete;
        Object& operator=(const Object&) = delete;

        Id getId() const { return mId; }
        virtual const std::string& getName() const = 0;
        // Such as "GameObject" or "Light", which is TYPE in its class
        const std::string& getType() const { return mType; }
        // Only once it's in one
        World& getWorld() const;

        // This as one of its own kind, or null when it's another
        template<typename T> [[nodiscard]] T* as() { return mType == T::TYPE ? static_cast<T*>(this) : nullptr; }

        // Lists what's kept: values("speed", speed, { .help = "Turns a second" }); See Property.h for what they can be.
        virtual void visit(Properties& /*values*/) {}
        // After any of them have been set from outside, such as by a file or the Inspector
        virtual void onChanged() {}

        // All of those by name, and back again. What's missing or makes no sense keeps the value it has.
        virtual core::Data save();
        virtual void load(const core::Data& data);

    protected:
        Object() = default;

        std::string mType;

    private:
        friend class GameObject;
        friend class World;

        Id mId;
        World* mpWorld = nullptr;
    };
}
