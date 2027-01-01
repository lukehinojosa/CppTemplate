#pragma once

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <engine/Mesh.h>
#include <engine/Picking.h>

#include "Events.h"
#include "NamedValues.h"
#include "Object.h"
#include "Property.h"

namespace engine
{
    class Blockers;
    class Frustum;
    class Lighting;
    class Loader;
    struct Quality;
    struct View;
}

namespace objects
{
    class Canvas;
    class Element;
    class Flat;
    class GameObject;
    class Usable;
    class World;
    struct Action;

    // Which objects to do without, such as for a picture of only some of them. What's inside one is asked about by itself.
    using LeftOut = std::function<bool(const GameObject& object)>;

    // For drawing with
    struct Drawing
    {
        const engine::Lighting& lighting;
        const engine::Frustum* pSeen = nullptr; // What can be seen, by whoever or whatever light it's for
        const engine::View* pView = nullptr; // Null while it's only for shadows and such
        bool isOutline = false; // Only its shape counts, for the line around what's chosen in the editor
        const LeftOut* pLeftOut = nullptr; // Null for none

        // Whether any of a box might be, once the matrix has placed it in the world
        [[nodiscard]] bool canSee(const engine::Box& box, const engine::Matrix& place) const;
    };

    // For getting ready to be drawn
    struct Showing
    {
        engine::Lighting& lighting;
        const engine::Quality& quality;
        const engine::View& main; // As Game::getMainView() and getWholeView()
        const engine::View& whole;
        bool isAside = false; // Another window shows the same world, and is the one that matters
    };

    enum class Touch
    {
        ENTERED,
        LEFT
    };

    // Two things running into each other
    struct Knock
    {
        GameObject* pOther = nullptr; // Null when it isn't part of any object
        engine::Vector3 point{};
        engine::Vector3 normal{}; // Straight out of the other one
        float speed = 0.0f; // How fast they came together, in metres a second
    };

    // In Actions.h
    std::vector<Action> listActions(GameObject& object);

    // One thing a GameObject is or does, such as a light, or a script of the game's own. Make a class from this with a TYPE
    // and add it with AddComponent; then scene files and the editor know it by that name. See "Objects" in the README.
    class Component : public Object
    {
    public:
        // The name of the object it's on
        const std::string& getName() const override;
        GameObject& getObject() const;
        // Not yet when it was only made to see what its values are
        [[nodiscard]] bool hasObject() const { return mpObject != nullptr; }
        // Off, it does nothing and isn't drawn
        [[nodiscard]] bool isOn() const { return mIsOn; }
        void setOn(bool isOn);
        // Whether it's on, and so are its object and everything that's inside
        [[nodiscard]] bool isInUse() const;

        // Lists what others can show and change by name alone, as visit() lists what's kept in files: values("health", mHealth,
        // { .full = 100.0, .isSaved = true }); See World::findValue(). When a name changes while it plays, call notePublished().
        virtual void publish(NamedValues& /*values*/) {}
        // Lists what else it goes by while it plays, so that all of it is put back when the game is rewound: snapshot(mWaited,
        // mStart); Anything but pointers, as those things may be made again. What visit() and publish() list is kept anyway.
        virtual void onKeep(core::Snapshot& /*snapshot*/) {}
        // Lists the events it tells of and hears, and what it can be told to do: events.tells<Opened>(); events.on<CoinTaken>(
        // [this](const CoinTaken& taken) { mWorth += taken.worth; }); events.can("open", [this]() { open(); }); The same ones each
        // time, as it's asked again for each event. See Events.h, and "Events" in the README.
        virtual void connect(Events& /*events*/) {}

        // Only while the game plays, so never in the editor's own scene. Once, before its first step, when all the others are there.
        virtual void onStart() {}
        // Once, before it goes or the game stops, if it was started
        virtual void onStop() {}
        virtual void onFixedUpdate(float /*dt*/) {}
        virtual void onUpdate(float /*dt*/) {}
        // When something comes into or out of a Body that's a trigger, for the components on both
        virtual void onTouch(GameObject& /*other*/, Touch /*touch*/) {}
        // When something solid runs into the Body or Character beside it, or it into that. Not for resting on each other.
        virtual void onKnock(const Knock& /*knock*/) {}
        // When it stands in Water, or a wave runs up it, a few times a second: how high the surface is there in the world
        virtual void onSoak(float /*height*/) {}
        // Not for what's so large that finding out where water reaches on it takes a while, and does nothing then
        [[nodiscard]] virtual bool canSoak() const { return true; }
        // When a Button is clicked that's beside it, or inside its object, up to the Canvas
        virtual void onClick(GameObject& /*button*/) {}
        // For those in the Global scene: as another scene starts, with all its objects there but none of them started, and before
        // it goes
        virtual void onLevelStart(World& /*level*/) {}
        virtual void onLevelEnd(World& /*level*/) {}
        // Over everything, such as how many lives are left. It isn't seen in a headset.
        virtual void onDraw2D() {}

        // These also happen in the editor, where nothing has started. As a scene is loaded, to have files read in the
        // background:
        virtual void onPrepare(engine::Loader& /*loader*/) {}
        // Each frame, to put lights in, and then for what goes by all of them, such as a sky
        virtual void onLight(engine::Lighting& /*lighting*/) {}
        virtual void onLightAround(engine::Lighting& /*lighting*/, engine::Vector3 /*eye*/) {}
        // After those, for what takes some work before any picture is drawn, such as making meshes again
        virtual void onDrawSoon(const Showing& /*showing*/) {}
        // For each picture that's needed, shadows too. Solid things first, then what goes behind or over them.
        virtual void onDraw(const Drawing& /*drawing*/) {}
        virtual void onDrawLast(const Drawing& /*drawing*/) {}
        // After those too, for see-through things that everything else is under or behind, such as water
        virtual void onDrawOver(const Drawing& /*drawing*/) {}
        // For big things that never move, which hide what's behind them so that needn't be drawn: any number that changes when
        // they do, or 0 for hiding nothing. After it has changed they're asked for again.
        virtual std::uint64_t findBlocking() { return 0; }
        virtual void addBlockers(engine::Blockers& /*blockers*/) {}

        // How large it is, in its object's own space. False when there's nothing to see.
        [[nodiscard]] virtual bool findBox(engine::Box& /*box*/) { return false; }
        // Where a line in the world first meets what's seen of it, such as to choose it by clicking. It goes by the box unless
        // this says otherwise.
        virtual engine::RayHit castRay(const engine::Ray& ray);
        // Whether it's a Solid, with something in the physics
        [[nodiscard]] virtual bool isSolid() const { return false; }
        // Itself, for a Canvas and for what's on one
        virtual Canvas* getCanvas() { return nullptr; }
        virtual Element* getElement() { return nullptr; }
        // For what's drawn in order with sprites
        virtual Flat* getFlat() { return nullptr; }
        // And for what the player can go up to and use
        virtual Usable* getUsable() { return nullptr; }
        // Whether something else says where it's seen, so where its object is decides nothing
        [[nodiscard]] virtual bool isLaidOut() const { return false; }
        // Whether the code for it is missing, and this only keeps its values
        [[nodiscard]] virtual bool isMissing() const { return false; }
        // Whether it goes on while its own object is off, as something has to be there to turn that on
        [[nodiscard]] virtual bool isForWhileOff() const { return false; }

    protected:
        // Says that something happened, for whoever hears of it: tell(CoinTaken{ .worth = 1 }); See World::tell().
        template<IsEvent T> void tell(const T& event) { tellAll(makeTold(event)); }

    private:
        friend class GameObject;
        friend class World;
        friend std::vector<Action> listActions(GameObject& object);

        // In WorldEvents.cpp
        void tellAll(const Told& told);
        // What any of them can be told to do
        void connectUsual(Events& events);

        GameObject* mpObject = nullptr;
        bool mIsOn = true;
        bool mHasStarted = false;
        bool mIsGoing = false;
        bool mIsPublishing = false;
        bool mIsListening = false;
    };

    // A kind of component that objects can be given by its name
    struct ComponentType
    {
        std::string name;
        std::function<std::unique_ptr<Component>()> make;
        std::string help{}; // What one does, in a few words, for whoever chooses between them
        bool isUsual = false; // The engine's, and not only this game's
    };

    // Its help is a HELP of its own, if it has one: static constexpr const char* HELP = "Turns round and round";
    template<typename T> ComponentType makeComponentType()
    {
        ComponentType type = { T::TYPE, []() -> std::unique_ptr<Component> { return std::make_unique<T>(); } };
        if constexpr (requires { T::HELP; })
        {
            type.help = T::HELP;
        }
        return type;
    }

    // Every kind there is: the usual ones, then the game's own
    const std::vector<ComponentType>& getComponentTypes();
    const ComponentType* findComponentType(std::string_view name);
    // Refused when there's one by that name
    void addComponentType(ComponentType type);
    // For the editor, which changes the game's code while it runs: takes away all but the first few
    std::vector<ComponentType> takeComponentTypes(std::size_t kept);

    // Adds a kind of component by being in one of the game's files: const objects::AddComponent<Spinner> ADDED;
    template<typename T> class AddComponent
    {
    public:
        AddComponent()
        {
            addComponentType(makeComponentType<T>());
        }
    };
}
