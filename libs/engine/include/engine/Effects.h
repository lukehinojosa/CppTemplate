#pragma once

#include <array>
#include <functional>
#include <map>
#include <memory>
#include <random>
#include <string>
#include <vector>

#include "Color.h"
#include "EffectDesign.h"
#include "Fog.h"
#include "Light.h"
#include "Math.h"
#include "SpriteSheet.h"
#include "Texture.h"
#include "WatchedFiles.h"

namespace core
{
    class Config;
    class Snapshot;
}

namespace engine
{
    class Crowds;
    class Wind;
    struct CrowdStep;
    struct View;

    struct EffectHandle
    {
        unsigned int id = 0; // 0 is none
    };

    // Sparks, smoke, fire and the like, played by name. That can be a file from the Effect Editor, such as
    // "assets/effects/campfire.effect", which is read when it's first needed and again when it's edited. Others come from a
    // settings file or from addEffect(), and dust, sparks, smoke, fire, explosion and pickup are always there.
    //
    // Layers with a thousand particles or more at once are moved, sorted and drawn by the graphics card, which can have
    // hundreds of thousands. Where it can't, as in browsers, there are fewer of them.
    class Effects
    {
    public:
        static constexpr std::size_t MOST_LAYERS = 6; // In one effect
        static constexpr std::size_t MOST_SOURCES = 64; // Effects going on at once
        // Below 0 the floor is nowhere near
        using FindFloor = std::function<float(Vector3 place)>;

        // Any more particles than this at once are left out, but for those the graphics card moves
        explicit Effects(std::size_t mostParticles = 4000);
        ~Effects();
        Effects(const Effects&) = delete;
        Effects& operator=(const Effects&) = delete;

        // After the window opens. The file lists layers under each effect; examples/playground/config/playground.yaml shows
        // how. Pictures come from the folder.
        void load(const core::Config& config, const std::string& assets = "assets");
        void load();
        void unload();
        // Only the looks, to see an edit at once
        void readSettings(const core::Config& config);
        // Replaces any effect by that name
        void addEffect(const std::string& name, const EffectDesign& design);
        void addEffect(const std::string& name, const std::vector<ParticleSettings>& layers) { addEffect(name, EffectDesign{ .layers = layers }); }
        [[nodiscard]] bool hasEffect(const std::string& name) const { return mEffects.contains(name); }
        // Reads one that's a file, so playing it later doesn't hold anything up. False when there's none by that name.
        [[nodiscard]] bool prepare(const std::string& name);

        // Whether one goes on once it's started, rather than being over by itself
        [[nodiscard]] bool isLasting(const std::string& name) const { return mEffects.contains(name) && mEffects.find(name)->second.design.isLasting(); }

        // Once, from a place towards a direction. The scale is for its size and speed. It can be moved until it's over.
        EffectHandle play(const std::string& name, Vector3 place, Vector3 direction = { 0.0f, 1.0f, 0.0f }, float scale = 1.0f);
        // Goes on until it's stopped, such as a torch. Holding on to the handle of a finished one is harmless.
        EffectHandle start(const std::string& name, Vector3 place, Vector3 direction = { 0.0f, 1.0f, 0.0f }, float scale = 1.0f);
        // The same for one that's turned as an object is, which matters for a box and for what stands upright
        EffectHandle playTurned(const std::string& name, Vector3 place, Quaternion turn, float scale = 1.0f) { return { begin(name, place, turn, scale, false) }; }
        EffectHandle startTurned(const std::string& name, Vector3 place, Quaternion turn, float scale = 1.0f) { return { begin(name, place, turn, scale, true) }; }
        void move(EffectHandle handle, Vector3 place);
        void move(EffectHandle handle, Vector3 place, Vector3 direction);
        void moveTurned(EffectHandle handle, Vector3 place, Quaternion turn);
        // What's already in the air lives on
        void stop(EffectHandle handle);
        void clear();
        [[nodiscard]] bool isOver(EffectHandle handle) const; // But for what's still in the air

        // What falling particles land on: how high the floor is under a place. It's asked once for each effect, or each
        // frame for one that moves, so a ray down through the physics world is fine.
        void setFloor(FindFloor findFloor) { mFindFloor = std::move(findFloor); }
        // The light around, for particles with shade
        void setSurroundings(Color light) { mSurroundings = light; }

        // What carries particles that have some of ParticleSettings::wind, or null for none. It has to outlive this.
        void setWind(const Wind* pWind) { mpWind = pWind; }
        // The same as Lighting has, so they fade into it too. The sun's direction points towards it.
        void setFog(const Fog& fog, Vector3 sunDirection)
        {
            mFog = fog;
            mSunDirection = sunDirection;
        }

        // See Game::onOriginMoved()
        void moveOrigin(Vector3 by);
        // Once a frame
        void update(float dt);
        // What they shine on the things around them, in onRenderOffscreen() before the shadows
        void addLights(std::vector<Light>& lights) const;
        // After everything solid, in onDraw3D(). Without those further off than the reach, when there is one.
        void draw(const View& view, float reach = 0.0f);
        // Everything that's in the air, and what goes on, to be put back as it was
        void keep(core::Snapshot& snapshot);
        // Not those the graphics card moves
        std::size_t countParticles() const { return mParticles.size(); }
        // Only roughly
        std::size_t countOnCard() const;
        // Where each one is, such as for a test
        Vector3 getParticle(std::size_t index) const { return mParticles[index].place; }
        // How far across one is now
        float getSize(std::size_t index) const { return mParticles[index].size * mParticles[index].pSettings->findGrowth(mParticles[index].age / mParticles[index].life); }

    private:
        struct Effect
        {
            EffectDesign design;
            std::string file{}; // Empty when it isn't from one of its own
            WatchedFiles watched{};
        };

        struct Particle
        {
            Vector3 place{};
            Vector3 velocity{};
            Vector3 middle{}; // Of the effect, as it set off
            Vector3 axis{ 0.0f, 1.0f, 0.0f };
            float age = 0.0f;
            float life = 1.0f;
            float size = 0.1f;
            float angle = 0.0f;
            float spin = 0.0f;
            float seed = 0.0f;
            float floor = 0.0f;
            unsigned int source = 0;
            const ParticleSettings* pSettings = nullptr;
        };

        struct Source
        {
            unsigned int id = 0;
            const Effect* pEffect = nullptr;
            Vector3 place{};
            Vector3 last{}; // Where it was a frame ago, so a fast one leaves no gaps
            Quaternion turn = identity();
            float scale = 1.0f;
            float age = 0.0f;
            float floor = 0.0f;
            float seed = 0.0f;
            float stopped = -1.0f; // How long ago it was, while its light goes out
            bool isLasting = false;
            bool hasMoved = false;
            std::array<float, MOST_LAYERS> owed{}; // Parts of a particle left over from earlier frames
        };

        struct Place
        {
            float distance = 0.0f;
            std::size_t particle = 0;
        };

        const Effect* findEffect(const std::string& name);
        unsigned int begin(const std::string& name, Vector3 place, Quaternion turn, float scale, bool isLasting);
        static Quaternion turnTo(Vector3 direction);
        // Has it go on for a while at once
        void fill(Source& source);
        [[nodiscard]] bool feed(Source& source, float dt);
        void feedLayers(Source& source, float dt, bool isOnlyCrowds);
        // How many of one layer to start: all at once, and spread over the way it went
        void start(const Source& source, const ParticleSettings& layer, int bursts, int steady);
        // Has those the graphics card moves catch up with one that has been put back
        void refill(const Source& source);
        void showCrowd(const CrowdStep& step);
        [[nodiscard]] bool isCrowd(const ParticleSettings& layer) const;
        // Of what's asked for, as there's only room for so many
        float getShare(const ParticleSettings& layer) const;
        void carry(const Source& source);
        void emit(const Source& source, const ParticleSettings& settings, float share);
        [[nodiscard]] bool moveParticle(Particle& particle, float dt) const;
        void readEdited();
        void loadPictures(const EffectDesign& design);

        // In EffectDrawing.cpp
        Color findColor(const Particle& particle, float nearness) const;
        Color fadeColor(Color color, Vector3 place, Vector3 eye) const;
        void drawParticle(const View& view, const Particle& particle, float distance) const;
        void drawPicture(const Particle& particle, Vector3 right, Vector3 up, Color color) const;
        float pick(ParticleRange range);

        std::map<std::string, Effect> mEffects;
        std::map<std::string, SpriteSheet> mPictures; // Those from files, by name
        std::string mFolder; // Of pictures that don't say where they are
        Texture mUsual; // Every built-in picture on one texture
        std::unique_ptr<Crowds> mpCrowds; // Null until something has that many, and where there are no compute shaders
        std::vector<Particle> mParticles;
        std::vector<Source> mSources;
        std::vector<Place> mOrder; // Furthest first, kept so drawing doesn't allocate
        FindFloor mFindFloor;
        Color mSurroundings = WHITE;
        const Wind* mpWind = nullptr;
        Fog mFog;
        Vector3 mSunDirection = { 0.0f, 1.0f, 0.0f };
        std::minstd_rand mRandom{ 7 };
        std::size_t mMost;
        unsigned int mNextId = 1;
        bool mIsFlat = false; // The view being drawn
        int mLooks = 0; // Goes up when any effect is replaced, which those in the air point at
        float mTime = 0.0f;
    };
}
