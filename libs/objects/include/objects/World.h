#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>
#include <cyclone/cyclone.h>
#include <engine/Camera.h>
#include <engine/GroundPictures.h>
#include <engine/RockShapes.h>
#include <engine/Mesh.h>
#include <engine/Model.h>
#include <engine/ModelChoices.h>
#include <engine/Press.h>

#include "GameObject.h"
#include "Moment.h"

namespace engine
{
    class AudioManager;
    class Bindings;
    class Blockers;
    class Effects;
    class Gizmos;
    class Headset;
    class InputSystem;
    class SavedValues;
    class SceneManager;
    class SoundBank;
    class SpritePainter;
    class SpriteSheet;
    class TileSheet;
}

namespace ui
{
    class Theme;
}

namespace objects
{
    struct CanvasFrame;
    struct InputFrame;
    struct KeptObject;
    struct KeptWorld;
    class SceneWriter;
    class Solid;
    struct Prefab;
    struct PrefabStore;

    // What the game around a world has for its components. Any of them can be null, as they are in the editor's own scene.
    struct Services
    {
        engine::AudioManager* pAudio = nullptr;
        engine::InputSystem* pInput = nullptr;
        engine::Headset* pHeadset = nullptr;
        engine::SceneManager* pScenes = nullptr;
        engine::Camera3D* pCamera = nullptr;
        engine::Gizmos* pGizmos = nullptr;
        engine::Effects* pEffects = nullptr;
        engine::SoundBank* pSounds = nullptr; // Those in the game's settings, by name
        engine::SavedValues* pSaved = nullptr; // What's remembered between runs
        engine::Bindings* pBindings = nullptr; // Which keys and buttons do what. In the editor it's there without the game, too.
    };

    // Every GameObject of a scene, with the physics they share. It's what a .scene file holds. WorldScene runs one as one of
    // a game's scenes; a game can also have one of its own and call these itself.
    class World
    {
    public:
        World();
        ~World();
        World(const World&) = delete;
        World& operator=(const World&) = delete;

        GameObject& add(const std::string& name, GameObject* pParent = nullptr);
        // With everything inside it: at once, or once the step that's being taken is over
        void remove(GameObject& object);
        void clear();

        enum class Keep
        {
            OWN_PLACE, // Its position and turn, which are then counted from somewhere else
            WORLD_PLACE // Where it is, though it can't always keep its shape inside something stretched
        };
        // Puts it inside another, or null for none, before the child with that number, or last when there's none. False when
        // it would be inside itself.
        [[nodiscard]] bool move(GameObject& object, GameObject* pParent, Keep keep = Keep::WORLD_PLACE, std::size_t place = AT_END);
        static constexpr std::size_t AT_END = (std::size_t)-1;
        // Which of its parent's children it is, or of those that aren't inside any
        std::size_t findPlace(const GameObject& object) const;

        // The first by a name or a path, or null
        GameObject* find(std::string_view name) const;
        // All of them by a name such as Lamp, a path such as Barn/Lamp, or an Id such as #3f09a1c4be27
        std::vector<GameObject*> findAll(std::string_view name) const;
        Object* find(Id id) const;
        // The first component of a kind that's in use, or null. When there's none here it looks in the Global scene.
        template<typename T> [[nodiscard]] T* findComponent() const { return static_cast<T*>(findUsed(T::TYPE)); }

        // Those that aren't inside another
        std::span<GameObject* const> getRoots() const { return mRoots; }
        std::size_t getCount() const { return mObjects.size(); }
        // As a list reads: each one, then what's inside it, then the next. Of everything, or only of one and what's inside.
        std::vector<GameObject*> list() const;
        // The same in no order, for looking through them often
        std::span<const std::unique_ptr<GameObject>> getObjects() const { return mObjects; }
        static std::vector<GameObject*> list(GameObject& from);

        core::Data save() const;
        // In place of what's there. Fails with the reason, leaving it as it was.
        [[nodiscard]] core::Result<bool> load(const core::Data& data);
        [[nodiscard]] core::Result<bool> loadFile(const std::string& path);
        // The one it was read from last, or empty
        const std::string& getFile() const { return mFile; }
        // For one that's filled some other way, such as from a game that runs somewhere else
        void setFile(const std::string& path) { mFile = path; }
        // One of them, with its components but not what's inside it
        static core::Data describe(GameObject& object);
        // Makes one from that, or puts the one with that Id back to how it was then
        GameObject* restore(const core::Data& data, std::size_t place = AT_END);
        // Another like it, with everything inside it, right after it
        GameObject& copy(GameObject& object);

        // In WorldPrefabs.cpp. A prefab is a file with an object and all that's inside it, for making as many as are wanted. In
        // a scene each instance only keeps what was changed in it, so a change to the file is in all of them.
        // Null when the file can't be read. It's read once.
        GameObject* addPrefab(const std::string& path, GameObject* pParent = nullptr);
        // The outermost object of the instance that one came with, which can be itself, or null when it isn't from a prefab
        GameObject* findInstance(const GameObject& object) const;
        // What it's like in its prefab, as describe() has it, or nothing when it isn't from one
        core::Data findOriginal(const GameObject& object) const;
        // Its Id in the file of its prefab, or a component's, or none when it isn't from one
        Id findOriginalId(Object& object) const;
        // A value from an instance as the file would have it, where nothing outside can be pointed at
        core::Data convertValue(const GameObject& instance, const core::Data& value) const;
        // What was changed in an instance, and what was added inside it, as scene files have it
        core::Data describeChanges(GameObject& instance) const;
        // Whether anything is, apart from its name and where it is, which each instance has its own of
        [[nodiscard]] bool isChanged(GameObject& instance) const;
        // What a file would have in it to make this object a prefab, or to put what was changed in an instance in its own
        core::Data makePrefab(GameObject& object) const;
        // Has it be an instance of a file with that in it
        void linkPrefab(GameObject& object, const std::string& path);
        // Has it stay as it is whatever happens to its prefab
        void unlinkPrefab(GameObject& object);
        // Puts an instance back to how its prefab has it, but for its name and where it is. Null when that can't be read.
        GameObject* resetPrefab(GameObject& instance);
        // All that its objects are from, with those inside other prefabs
        std::vector<std::string> listPrefabs() const;
        // Reads what its objects are from: any that hasn't been, or all of it again without changing the objects
        void readPrefabs();
        void readPrefabsAgain();
        // Reads them again after they've been changed, and has that in every instance. Each object is a new one with the same Id.
        // Descriptions kept elsewhere, such as for undoing, can get the same change.
        void reloadPrefabs(const std::vector<core::Data*>& kept = {});

        // The Global scene goes on while others come and go. What's in those can point at what's in it and is drawn along with it,
        // but not the other way round, as nothing in it can count on them being there. Null when there's none.
        World* getGlobal() const { return mpGlobal; }
        // Not while it plays
        void setGlobal(World* pGlobal);
        // In front of the name of an object there, for telling which it is: "Global:Score"
        static constexpr std::string_view GLOBAL_NAME = objects::GLOBAL_NAME;
        // For the Global scene: the one that's being played along with it, or null between two of them
        World* getLevel() const { return !mLevels.empty() ? mLevels.back() : nullptr; }

        // In WorldValues.cpp. While it plays, what components publish by name, wherever they are: in the scene on top, one that's
        // paused under it, or the Global one. Whoever asks gets the same one. None while nothing that's on publishes it.
        std::optional<NamedValue> findValue(std::string_view name) const;
        // Only what it is: getValue("coins").getWhole(), or getValue("coins.full") for what a bar of it is full at
        core::Data getValue(std::string_view name) const;
        // False when there's none, or it can't be that. Its component has onChanged() called.
        [[nodiscard]] bool setValue(std::string_view name, const core::Data& value) const;
        // Text with values in it: "{coins} of {coins.full}", or "{speed:1} m/s" for a digit after the point. Nothing while any of
        // them has none, so it can be hidden.
        std::optional<std::string> fillText(std::string_view pattern) const;
        // The same, with those in a group before any that are published
        std::optional<std::string> fillText(std::string_view pattern, const core::Data& first) const;
        // Everything that is or would be published, each name once. Also in the editor, where nothing plays.
        std::vector<NamedValue> listValues() const;
        // For showing what it will be like before anything plays: the same as findValue() and fillText() while it does, and
        // otherwise what values start as. Any that are missing stay in the text as they're written.
        std::optional<NamedValue> findStartValue(std::string_view name) const;
        std::string fillStartText(std::string_view pattern) const;
        // For a component that has other names for its values from now on
        void notePublished(Component& component);

        // In WorldEvents.cpp. While it plays, has everything that hears of an event do what it does about it: in the same scene,
        // and in the Global one. One that's told of there is also heard in the scene on top. Components have a tell() of their own,
        // which says it was them. One told of while others are being passed on waits for those, and one from onStart() waits until
        // all that start along with it have.
        template<IsEvent T> void tell(const T& event) { tell(makeTold(event), nullptr); }
        // Has a component do something it lists in connect(), or turnOn, turnOff or toggle, which all of them can. False when
        // there's no such thing, it's off or hasn't started, or the value isn't what that takes.
        [[nodiscard]] bool act(Component& component, std::string_view action, const core::Data& value = {});
        // By what listActions() calls it, such as "Sound.play", or "turnOff" for the object itself, with what it takes as text.
        // Fails when there's no such thing, and gives false when it's only off or hasn't started.
        [[nodiscard]] core::Result<bool> act(GameObject& object, std::string_view action, const std::string& with = {});
        // For a component that hears of other events from now on
        void noteConnected(Component& component);
        // Has an object tell of an event that's only known by its name. When something in code hears or tells of one by that
        // name it's that, with its usual values.
        void announce(GameObject& from, std::string_view event);
        // The same from nobody
        void announce(std::string_view event) { announce(Id(), event); }

        // Everything starts before the next step, and what's added later before its own first one
        void start();
        void stop();
        [[nodiscard]] bool isPlaying() const { return mIsPlaying; }
        void fixedUpdate(float dt);
        // With how far between the last two fixed steps it is, from 0 to 1
        void update(float dt, float alpha);

        // In WorldMoments.cpp. All of it as it is now, between two steps. It's quicker with the last one, to share with. A
        // Rewinder keeps the last while of a world.
        Moment keepMoment(const Moment* pLast = nullptr);
        // Back to one from this same run: things that have gone since are there again, and those that have come are not. Then
        // it can be played on from there. What a script goes by and doesn't list anywhere stays as it is now; see
        // Component::onKeep().
        void goTo(const Moment& moment);
        // What its fixed steps add up to since it started, less what it went back
        double getPlayedSeconds() const { return mPlayedSeconds; }
        // How many times it has started, which tells one run from another
        int getStarts() const { return mStarts; }

        void prepare(engine::Loader& loader) const;
        void light(engine::Lighting& lighting, engine::Vector3 eye, const LeftOut* pLeftOut = nullptr) const;
        void draw(const Drawing& drawing) const;
        // Only one of them, without what's inside it
        static void draw(const GameObject& object, const Drawing& drawing);
        void drawLast(const Drawing& drawing) const;
        // Before those, with the lighting ready but for its shadows
        void drawSoon(const Showing& showing, const LeftOut* pLeftOut = nullptr) const;
        void draw2D() const;
        // The same number until what hides things behind it has changed; see Component::findBlocking()
        std::uint64_t findBlocking() const;
        void addBlockers(engine::Blockers& blockers) const;
        // In WorldCanvases.cpp. update() calls it, for this scene and for those that play along with it when it's the Global one.
        // The pointer is for the topmost canvas under it, and nothing under a menu that's open can be used.
        void useCanvases(const CanvasFrame& frame, float dt);
        // In InputEvents.cpp. update() calls it after that, for the same scenes.
        void tellInput(const InputFrame& input);
        // Those that the game has, such as "jump"
        std::vector<std::string> listControls() const;
        // The topmost that's open, in this scene or any that plays along with it, or null
        Canvas* findOpenMenu();
        // While a menu that asks for it is open, components aren't updated. Those in the Global scene still are.
        [[nodiscard]] bool isPaused() const { return mIsPaused; }
        // Those on the screen, from the lowest. For the editor they're put as they will be on a screen this large.
        void drawCanvases() const;
        void settleCanvases(engine::Vector2 screen, float scale) const;
        // Its own, from the lowest
        std::vector<Canvas*> listCanvases() const;
        // The object seen there in pixels, on a canvas that's on the screen, or null
        GameObject* findOnCanvas(engine::Vector2 pixel) const;
        // Where that is for an object on one, or nothing
        std::optional<engine::Rectangle> findCanvasArea(const GameObject& object) const;
        // The Theme in this scene, or else in the Global one, or else a plain one
        ui::Theme& getTheme();

        // Before the window closes, as this empties it and lets go of what's on the graphics card
        void unload();

        struct Met
        {
            GameObject* pObject = nullptr;
            engine::RayHit hit;
        };
        // What's seen along a line, nearest first, with each object once
        std::vector<Met> castRay(const engine::Ray& ray) const;

        // Gravity and everything with a Body
        cyclone::World& getPhysics() { return mPhysics; }
        const cyclone::World& getPhysics() const { return mPhysics; }
        // Whose that is, or null when it's something the game added itself
        GameObject* findOwner(const cyclone::Collider& collider) const;
        GameObject* findOwner(const cyclone::RigidBody& body) const;
        // For what makes something solid: has it called every step from onStart() to onStop(), and says what in the physics is its
        void addSolid(Solid& solid, const cyclone::Collider* pCollider = nullptr, const cyclone::RigidBody* pBody = nullptr);
        // The same for one with several
        void addSolid(Solid& solid, std::span<const std::unique_ptr<cyclone::Collider>> colliders, const cyclone::RigidBody* pBody);
        // One more of a solid that was added
        void addCollider(Solid& solid, const cyclone::Collider& collider);
        // What something met that the physics knows nothing of, such as sand. Not while it's too slow to count.
        void tellLanding(const cyclone::RigidBody& body, GameObject& on, engine::Vector3 point, float speed);
        // Out of the physics too
        void removeCollider(const cyclone::Collider& collider);
        void removeSolid(const Solid& solid);
        // The Id of the component something in the physics belongs to, and back again. None, or null, when there isn't one.
        Id findSolid(const cyclone::Collider* pCollider) const;
        cyclone::Collider* findCollider(Id solid) const;
        // Before taking a collider out of the physics: tells what it was touching, as the physics says nothing of that
        void tellGone(const cyclone::Collider& collider);
        const Services& getServices() const { return mServices; }
        void setServices(const Services& services) { mServices = services; }

        // Read once, however many objects show it. Null when it couldn't be.
        const engine::Model* getModel(const std::string& path);
        // Only one that has been read already
        const engine::Model* findModel(const std::string& path) const;
        // Has a model's surfaces look otherwise until it's read again, such as while someone is choosing how
        void wearSurfaces(const std::string& path, std::span<const engine::SurfaceChoices> surfaces);
        // Has one that couldn't be read be tried again, such as once its file is there
        void retryModel(const std::string& path);
        void prepareModel(const std::string& path, engine::Loader& loader);
        // The same for the pictures and drawings that sprites show, which have a size and moves even without a window
        const engine::SpriteSheet* getSheet(const std::string& path);
        const engine::SpriteSheet* findSheet(const std::string& path) const;
        void retrySheet(const std::string& path);
        void prepareSheet(const std::string& path, engine::Loader& loader);
        // And for the pictures that levels are painted with. Null while it isn't cut into tiles.
        const engine::TileSheet* getTiles(const std::string& path);
        void retryTiles(const std::string& path);
        void prepareTiles(const std::string& path, engine::Loader& loader);
        // What painted ground looks like from up close. The first time takes a moment, unless a Loader does it. Null until
        // that's done.
        const engine::GroundPictures* getGroundPictures();
        void prepareGroundPictures(engine::Loader& loader);
        // Reads those that were edited again. Once a frame, by whoever draws it.
        void followSheets() const;
        // The same for simple shapes: each is a metre across, about its middle
        const engine::Mesh& getMesh(std::string_view shape);
        struct Rock
        {
            engine::RockSides sides;
            engine::Box box;
        };
        // One without a window, as solid things have it
        const Rock& getRockSides(std::uint32_t seed);
        const engine::RockPictures& getRockPictures();

        // Goes up when anything in it is changed from outside, or by a file
        int getVersion() const { return mVersion; }
        void noteChange() { mVersion++; }

    private:
        static void sortSprites(std::vector<Met>& met, engine::Vector3 forward);

        friend class Component;
        friend class GameObject;
        friend class SceneWriter;

        GameObject& make(Id id);
        Id makeId() const;
        void note(Object& object, Id id);
        void link(GameObject& object, GameObject* pParent, std::size_t place);
        void unlink(GameObject& object);
        std::vector<GameObject*>& getSiblings(GameObject* pParent) { return pParent != nullptr ? pParent->mChildren : mRoots; }
        void restoreComponents(GameObject& object, const core::Data& list);

        // Adds what a scene file has, once its prefabs have been read
        void fill(const core::Data& objects);
        GameObject* addInstance(const core::Data& entry, std::size_t place);
        GameObject& holdPlace(const core::Data& entry, std::size_t place);
        void putChildrenInOrder(const core::Data& entry);
        // Those in the paths and any they need in turn
        void readPrefabs(const std::vector<std::string>& paths);
        void keepPrefab(const std::string& path, const core::Data& objects);
        const Prefab& getPrefab(const std::string& path) const;
        // Gives what was made from the prefabs before what the ones now have
        void renew(core::Data& description, const PrefabStore& before, const std::map<std::uint64_t, std::string>& instances) const;
        // What one is in the prefab of an instance it would be part of, or null
        static const core::Data* findPart(const Prefab& prefab, const GameObject& instance, const GameObject& object);
        Component* findOwn(std::string_view type) const;
        // Or else what's Global
        Component* findUsed(std::string_view type) const;

        // While components are being called nothing can go, so it waits until they have been
        void startNew();
        void startOwn();
        std::vector<Component*> findUnstarted() const;
        void beginLevel(World& level);
        void endLevel(World& level);
        void sweep();
        void stopGoing();
        // Those with values to find by name: the scenes that are played, from the top, and then the Global one
        std::vector<const World*> listWorlds() const;
        std::optional<NamedValue> findOwnValue(std::string_view name) const;
        void forgetPublished(const Component& component);
        // Who hears what
        void noteListening(Component& component);
        void noteAllListening();
        void forgetListening(const Component& component);
        void checkListed(Component& component, std::string_view name);
        void tell(const Told& told, Component* pFrom);
        void announce(Id from, std::string_view event);
        // The Global scene, or this one when there's none. What's being told is kept there, as they share it.
        World& getFirst() { return mpGlobal != nullptr ? *mpGlobal : *this; }
        void addWaiting(const Told& told, World& from);
        void tellWaiting();
        void tellNow(const Told& told);
        void tellOwn(const Told& told, bool isToLinks);
        // Puts what's marked as saved where it's remembered
        void keepValues() const;
        void keepValues(Component& component) const;
        static std::string fillWith(std::string_view pattern, const std::function<std::optional<NamedValue>(std::string_view)>& find, bool& isWhole);
        void readInput(float dt);
        // The highest scene is a menu that isn't made of objects
        [[nodiscard]] bool isCovered() const;
        void tellPress(const engine::Press& press);
        void tellRelease(const engine::Press& press);
        void tellGamepads(const std::vector<int>& gamepads);
        struct HeldControl
        {
            std::string control;
            engine::Press press; // What it's down with, which is no key when it's something else
            bool isTold = false; // Not when a menu had it
        };
        void holdControl(const std::string& control, const engine::Press& press, bool isTaken);
        void releaseControls(const std::function<bool(const HeldControl&)>& isUp);
        // Those of Bindings::setHeld()
        void tellOtherControls(const InputFrame& input);
        // This one and those that play along with it, from what's drawn first
        std::vector<World*> listDrawn();
        // All of theirs, from the topmost
        std::vector<Canvas*> listTopmost();
        void openWithStart();
        // Null unless it's being used
        const engine::Headset* findWornHeadset() const;
        static void tellClicked(GameObject& button, const Canvas& canvas);
        // Those that aren't on the screen, from the furthest
        void drawPlacedCanvases(const Drawing& drawing) const;
        // From what's furthest back to what's in front
        void drawSprites(const Drawing& drawing) const;
        Moment::Shared keepRest(const Moment* pLast) const;
        void removeOthers(const KeptWorld& kept);
        void makeMissing(const KeptWorld& kept);
        void putPlaces(const KeptWorld& kept);
        // Those that weren't the same
        std::vector<Id> putValues(const KeptWorld& kept);
        void startKept(const KeptWorld& kept);
        void putOwn(const KeptWorld& kept, bool isForSolids);
        void putPhysics(const KeptWorld& kept);
        Component* findKept(Id id) const;
        void tellTouches();
        void tellKnocks();
        void tellKnock(const cyclone::RigidBody& body, const Knock& knock) const;
        void tellKnock(const cyclone::Contact& contact) const;
        // What's still at a place, which a contact doesn't say
        GameObject* findStillAt(const cyclone::Vector3& point) const;
        void tellTouch(cyclone::Collider* pOne, cyclone::Collider* pOther, Touch touch) const;
        // The same as events
        void tellInside(const cyclone::Collider& trigger, const cyclone::Collider& other, Touch touch) const;
        // Each component that's in use
        template<typename Do> void forEach(Do act) const
        {
            for (std::size_t i = 0; i < mObjects.size(); i++) // By number, as they can add more
            {
                GameObject& object = *mObjects[i];
                if (object.mComponents.empty() || object.mIsGoing)
                {
                    continue;
                }
                const bool isUsed = object.isInUse();
                for (std::size_t j = 0; j < object.mComponents.size(); j++)
                {
                    Component& component = *object.mComponents[j];
                    if ((isUsed ? component.isOn() : component.isInUse()) && !component.mIsGoing)
                    {
                        act(component);
                    }
                }
            }
        }

        // What's Global comes first
        template<typename Do> void forAll(Do act) const
        {
            if (mpGlobal != nullptr)
            {
                mpGlobal->forEach(act);
            }
            forEach(act);
        }

        std::vector<std::unique_ptr<GameObject>> mObjects;
        std::vector<GameObject*> mRoots;
        std::unordered_map<std::uint64_t, Object*> mById;
        cyclone::World mPhysics;
        std::vector<Solid*> mSolids;
        std::unordered_map<const cyclone::Collider*, Solid*> mOwners;
        std::unordered_map<const cyclone::RigidBody*, Solid*> mBodies;
        Services mServices;
        std::map<std::string, std::unique_ptr<engine::Model>, std::less<>> mModels;
        std::map<std::string, engine::Mesh, std::less<>> mMeshes;
        std::map<std::string, std::unique_ptr<engine::SpriteSheet>, std::less<>> mSheets;
        std::map<std::string, std::unique_ptr<engine::TileSheet>, std::less<>> mTileSheets;
        std::unique_ptr<engine::GroundPictures> mpGroundPictures;
        std::unique_ptr<engine::RockPictures> mpRockPictures;
        std::map<std::uint32_t, Rock> mRocks;
        std::unique_ptr<engine::SpritePainter> mpPainter;
        std::shared_ptr<PrefabStore> mpPrefabs;
        std::unique_ptr<ui::Theme> mpPlainTheme; // Only once one is needed
        World* mpGlobal = nullptr;
        std::vector<World*> mLevels; // That play along with this one, when it's the Global scene. The last is on top.
        std::map<std::string, std::vector<Id>, std::less<>> mPublished; // Who does, by name. The first in use counts.
        float mSinceKept = 0.0f; // Seconds
        std::map<std::string, std::vector<Id>, std::less<>> mListening; // Who does, by the name of an event
        std::map<std::string, std::set<std::string, std::less<>>, std::less<>> mTellers; // What each type of component has told of
        struct Waiting
        {
            Told told;
            std::shared_ptr<const void> pKept;
            int round = 0; // How many others led to it
            World* pFrom = nullptr;
        };
        std::vector<Waiting> mWaiting;
        std::map<std::string, Told, std::less<>> mAnnounced; // What those told of by name alone are
        std::set<std::string, std::less<>> mCircles; // Events that went on and on, each only said once
        int mRound = 0; // Of what's being told
        int mStarting = 0; // Scenes, whose events wait
        bool mIsTelling = false;
        std::string mFile;
        int mVersion = 0;
        int mCalls = 0; // Of components, that are being made right now
        int mStarts = 0;
        double mPlayedSeconds = 0.0;
        bool mIsGoingBack = false; // To a moment, so nothing that happens is told to components
        bool mIsPlaying = false;
        bool mHasBegun = false; // And the Global scene knows
        bool mHasNew = false;
        bool mHasGoing = false;
        bool mIsPaused = false;
        struct Laser
        {
            engine::Ray ray;
            float length = 0.0f;
        };
        std::optional<Laser> mLaser; // From a hand to the canvas it points at
        bool mHasFreedMouse = false; // For a menu, so it's locked again after
        std::vector<engine::Press> mHeld; // That were told of and haven't come up
        std::vector<HeldControl> mHeldControls;
        std::vector<int> mGamepads; // The same for those that are connected
    };

    // The prefabs named in what a scene file has in it, each once
    std::vector<std::string> findPrefabs(const core::Data& objects);

    // A scene or prefab file as data. One that's open in the editor comes from there, with changes that haven't been saved.
    core::Result<core::Data> readScene(const std::string& path);
    // For the editor: what readScene() gives for a path from now on, or nothing to go back to the file
    void setOpenScene(const std::string& path, const core::Data& data);
}
