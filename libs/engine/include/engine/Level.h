#pragma once

#include <memory>
#include <string>
#include <vector>

#include <acoustics/Space.h>
#include <cyclone/cyclone.h>

#include "BakedLight.h"
#include "Lighting.h"
#include "Math.h"
#include "Mesh.h"
#include "Picking.h"
#include "WatchedFiles.h"

namespace core
{
    class Snapshot;
}

namespace engine
{
    class Blockers;
    class Frustum;
    class Model;

    // One object from a level file, with the custom properties it was given in Blender
    struct LevelObject
    {
        struct Property
        {
            std::string name;
            std::string text;
        };

        std::string name;
        std::string kind; // The property called kind: whatever the game goes by, such as "spawn" or "door"
        std::vector<Property> properties;
        Matrix start{}; // Where it was placed, without its scale
        Matrix place{}; // Where to draw it now; see setPlace()
        Box box{}; // In its own space, at its full size
        int owner = -1; // The moving object it's fixed to, if any
        bool isHidden = false;
        bool isTrigger = false;
        bool isLamp = false; // Its glow stands for a light of the level's, so it lights nothing by itself
        bool isUnreflected = false; // Left out of rooms' reflections, such as a mirror that would see itself
        // Null for what never moves. Attach joints or forces to it as to any other.
        std::unique_ptr<cyclone::RigidBody> pBody;
        std::unique_ptr<cyclone::Collider> pCollider; // Null for plain scenery, which shares one for the whole level

        [[nodiscard]] bool has(const std::string& property) const { return find(property) != nullptr; }
        // The fallback when it hasn't got the property
        float getNumber(const std::string& property, float fallback) const;
        std::string getText(const std::string& property, const std::string& fallback) const;
        [[nodiscard]] bool getFlag(const std::string& property, bool fallback) const;
        // Three numbers the way Blender has them, turned into the game's directions, where y is up
        Vector3 getVector(const std::string& property, Vector3 fallback) const;

        // Draws it somewhere else, such as a coin that spins. Only for what has no body, and what's solid stays put.
        void setPlace(const Matrix& newPlace)
        {
            place = newPlace;
            hasLeft = true;
        }
        Vector3 getPosition() const { return { place.m12, place.m13, place.m14 }; }
        Vector3 getStart() const { return { start.m12, start.m13, start.m14 }; }
        // The way its front faces, which in Blender is along -y
        Vector3 getForward() const { return { place.m8, place.m9, place.m10 }; }

    private:
        friend class Level;
        [[nodiscard]] const std::string* find(const std::string& property) const;

        Matrix toOwn{}; // From where it started to its own space
        Matrix toOwner{}; // From its own space to its owner's
        Vector3 middle{}; // Of its mass, in its own space
        Vector3 lastPosition{};
        Vector3 nextPosition{};
        Quaternion lastTurn{};
        Quaternion nextTurn{};
        bool isCarried = false; // In this step
        bool hasLeft = false; // Where it started
    };

    // A place made in Blender and saved as .glb, with what's solid, what moves and where the lights are. Objects are
    // told apart by their custom properties; see "Levels" in the README. It has to outlive the physics world's use of it.
    class Level
    {
    public:
        Level();
        ~Level();
        Level(const Level&) = delete;
        Level& operator=(const Level&) = delete;

        // Replaces what was there, so take that out of the world first. Before the window opens only what can't be seen
        // is loaded, such as for tests. False when the file can't be read.
        [[nodiscard]] bool load(const std::string& path);
        // The same in two parts, for a Loader: any thread can read it, then the main one calls finish() until it gives true
        [[nodiscard]] bool read(const std::string& path);
        [[nodiscard]] bool finish();
        void unload();
        // Whether its file has been edited since it was loaded. The game has things of its own in a level, so loading it
        // again is up to the game, such as by starting the scene again.
        [[nodiscard]] bool hasBeenEdited() { return mFiles.haveChanged(); }

        void addTo(cyclone::World& world);
        void removeFrom(cyclone::World& world);
        // Has sounds bounce off it and be held back by it, following whatever moves; see "Walls and echoes" in the README
        void addTo(acoustics::Space& space);
        // Has its walls hide what's behind them, for Lighting::blockers. Only plain scenery does, with nothing that has a kind
        // or could move, so leave it where it is and showing.
        void addTo(Blockers& blockers) const;
        // Takes out what it put in, and leaves anything else there
        void leave(acoustics::Space& space);
        // Once a fixed step, after runPhysics()
        void afterStep();
        // Once a frame, with onUpdate()'s alpha: works out where moving things are between steps
        void update(float alpha);
        // How its loose things move, to be put back as it was
        void keep(core::Snapshot& snapshot);

        // Takes an object with the property "moves" to a place, along with whoever stands on it. Call it every fixed step,
        // before moving characters and runPhysics(), as without it the object stays where it is.
        void carry(LevelObject& object, Vector3 position, Quaternion turn, float fixedDt);
        // The turn it started with, for carry()
        static Quaternion getStartTurn(const LevelObject& object);

        // Everything, or only what a view can see, with the lighting's own shader
        void draw(const Lighting& lighting, const Frustum* pSeen = nullptr) const;
        // Puts the level's lights in, replacing the ones there, and its sun and baked light when it has them
        void setUpLights(Lighting& lighting) const;
        // The same beside the lights that are there
        void addLights(Lighting& lighting) const;

        // Where a line first meets what's seen of it, as it was made. Hits nothing before the window opens.
        RayHit cast(const Ray& ray) const;

        std::vector<LevelObject>& getObjects() { return mObjects; }
        // The first by this name, or null
        LevelObject* find(const std::string& name);
        std::vector<LevelObject*> findKind(const std::string& kind);
        // Whose this is, or null when it's plain scenery or from outside the level
        LevelObject* findOwner(const cyclone::Collider& collider);

        const cyclone::MeshCollider& getScenery() const { return mScenery; }
        Box getBox() const { return mBox; }
        const std::vector<Light>& getLights() const { return mLights; }
        // Those with the property "room", for Lighting::renderReflections()
        const std::vector<Room>& getRooms() const { return mRooms; }
        const BakedLight& getBakedLight() const { return mBakedLight; }

    private:
        class Reader; // Makes all this from a file

        // Part of the model that belongs to an object
        struct Part
        {
            int object = 0;
            Vector3 middle{}; // In its object's own space
            float radius = 0.0f;
            bool hasBakedPlaces = false; // On the picture of the baked light
        };

        struct Seen
        {
            float order = 0.0f;
            std::size_t part = 0;
        };

        // Something sound meets: one object, or everything of one material that never moves
        struct SoundSolid
        {
            std::shared_ptr<const acoustics::Shape> pShape;
            acoustics::Material material = acoustics::Material::PLASTER;
            int object = -1; // Below 0 for what never moves
            std::size_t number = 0; // In the space
        };

        void placeBodies();
        void moveSounds();
        void measure();
        // Leaves what can be seen in mSeen. The nearest come first, so less is lit only to be covered up.
        void sortSeen(const Lighting& lighting, const Frustum* pSeen) const;

        std::vector<LevelObject> mObjects;
        std::vector<Part> mParts; // One for each of the model's, in the same order
        mutable std::vector<Seen> mSeen; // Only while drawing, and kept so that drawing needn't make room for it
        std::vector<Light> mLights;
        std::vector<Room> mRooms;
        SunLight mSun;
        BakedLight mBakedLight;
        bool mHasSun = false;
        std::vector<SoundSolid> mSolids;
        acoustics::Space* mpSpace = nullptr;
        cyclone::MeshCollider mScenery;
        Box mBox;
        WatchedFiles mFiles;
        std::unique_ptr<Model> mpModel;
    };
}
