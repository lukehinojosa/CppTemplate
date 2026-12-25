#pragma once

#include <array>
#include <functional>
#include <map>
#include <random>
#include <string>
#include <vector>

#include "Color.h"
#include "Fog.h"
#include "Math.h"
#include "Texture.h"

namespace core
{
    class Config;
    class Snapshot;
}

namespace engine
{
    class Wind;
    struct View;

    // Each particle gets its own value from between these
    struct ParticleRange
    {
        float low = 0.0f;
        float high = 0.0f;
    };

    // One kind of particle in an effect. An explosion, say, is a flash, sparks and smoke, each with their own.
    struct ParticleSettings
    {
        std::string picture = "glow"; // glow, dot, spark, ring or smoke, or a picture file
        bool isGlowing = true; // Brightens what's behind it, like light, rather than covering it
        int burst = 0; // This many at once when it starts
        float rate = 0.0f; // This many a second after that
        float seconds = 1.0f; // How long the rate lasts, for effects that are played rather than started
        float delay = 0.0f;
        ParticleRange life = { 0.5f, 1.0f }; // Seconds
        ParticleRange speed = { 1.0f, 2.0f };
        ParticleRange size = { 0.1f, 0.2f }; // Across
        float grow = 1.0f; // How many times its size it is by the end
        float spread = 180.0f; // Degrees away from the effect's direction they can set off in
        float radius = 0.0f; // They start within this far of the effect
        float lift = 0.0f; // Speeds up upwards each second, or falls when below 0
        float drag = 0.0f; // Share of its speed lost each second, roughly
        float swirl = 0.0f; // Metres a second it wanders about at
        float wind = 0.0f; // How much the wind carries it, from 0 to 1
        float spin = 0.0f; // Most degrees a second, either way
        float stretch = 0.0f; // Seconds of movement it's drawn out along, for sparks
        float bounce = -1.0f; // Share of its speed kept on landing. Below 0 it falls through the floor.
        float fadeIn = 0.1f; // Share of its life
        float fadeOut = 0.5f;
        float shade = 0.0f; // How much the surroundings' light dims it, from 0 to 1: smoke wants some and fire none
        std::array<Color, 3> colors = { WHITE, WHITE, WHITE }; // At its start, middle and end
    };

    struct EffectHandle
    {
        unsigned int id = 0; // 0 is none
    };

    // Sparks, smoke, fire and the like, played by name. Their looks come from a settings file that can be read again
    // while the game runs, or from addEffect(). Some ready to use are always there: dust, sparks, smoke, fire,
    // explosion and pickup.
    class Effects
    {
    public:
        static constexpr std::size_t MOST_LAYERS = 6; // In one effect
        static constexpr std::size_t MOST_SOURCES = 64; // Effects going on at once
        // Below 0 the floor is nowhere near
        using FindFloor = std::function<float(Vector3 place)>;

        // Any more particles than this at once are left out
        explicit Effects(std::size_t mostParticles = 4000);

        // After the window opens. The file lists layers under each effect; examples/playground/config/playground.yaml shows
        // how. Pictures come from the folder.
        void load(const core::Config& config, const std::string& assets = "assets");
        void load();
        void unload();
        // Only the looks, to see an edit at once
        void readSettings(const core::Config& config);
        // Replaces any effect by that name
        void addEffect(const std::string& name, const std::vector<ParticleSettings>& layers);
        [[nodiscard]] bool hasEffect(const std::string& name) const { return mEffects.contains(name); }

        // Once, from a place towards a direction. The scale is for its size and speed.
        void play(const std::string& name, Vector3 place, Vector3 direction = { 0.0f, 1.0f, 0.0f }, float scale = 1.0f);
        // Goes on until it's stopped, such as a torch. Holding on to the handle of a finished one is harmless.
        EffectHandle start(const std::string& name, Vector3 place, Vector3 direction = { 0.0f, 1.0f, 0.0f }, float scale = 1.0f);
        void move(EffectHandle handle, Vector3 place);
        // What's already in the air lives on
        void stop(EffectHandle handle);
        void clear();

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
        // After everything solid, in onDraw3D()
        void draw(const View& view);
        // Everything that's in the air, and what goes on, to be put back as it was
        void keep(core::Snapshot& snapshot);
        std::size_t countParticles() const { return mParticles.size(); }
        // Where each one is, such as for a test
        Vector3 getParticle(std::size_t index) const { return mParticles[index].place; }

    private:
        struct Effect
        {
            std::vector<ParticleSettings> layers;
        };

        struct Particle
        {
            Vector3 place{};
            Vector3 velocity{};
            float age = 0.0f;
            float life = 1.0f;
            float size = 0.1f;
            float angle = 0.0f;
            float spin = 0.0f;
            float seed = 0.0f;
            float floor = 0.0f;
            const ParticleSettings* pSettings = nullptr;
        };

        struct Source
        {
            unsigned int id = 0;
            const Effect* pEffect = nullptr;
            Vector3 place{};
            Vector3 last{}; // Where it was a frame ago, so a fast one leaves no gaps
            Vector3 direction{};
            float scale = 1.0f;
            float age = 0.0f;
            float floor = 0.0f;
            bool isLasting = false;
            bool hasMoved = false;
            std::array<float, MOST_LAYERS> owed{}; // Parts of a particle left over from earlier frames
        };

        struct Place
        {
            float distance = 0.0f;
            std::size_t particle = 0;
        };

        unsigned int begin(const std::string& name, Vector3 place, Vector3 direction, float scale, bool isLasting);
        [[nodiscard]] bool feed(Source& source, float dt);
        void emit(const Source& source, const ParticleSettings& settings, float share);
        [[nodiscard]] bool moveParticle(Particle& particle, float dt) const;
        Color findColor(const Particle& particle, float nearness) const;
        Color fadeColor(Color color, Vector3 place, Vector3 eye) const;
        void drawParticle(const View& view, const Particle& particle, float distance) const;
        void loadPictures(const std::string& assets);
        float pick(ParticleRange range);

        std::map<std::string, Effect> mEffects;
        std::map<std::string, Texture> mPictures; // Those from files, by name
        Texture mUsual; // Every built-in picture on one texture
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
        int mLooks = 0; // Goes up when any effect is replaced, which those in the air point at
        float mTime = 0.0f;
    };

    // A colour written as #rrggbb or #rrggbbaa, or the fallback when it isn't one
    Color readColor(const std::string& text, Color fallback);
}
