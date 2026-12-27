#pragma once

#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>

#include "Color.h"
#include "Math.h"
#include "Texture.h"

namespace core
{
    class Config;
}

namespace engine
{
    // Each particle gets its own value from between these
    struct ParticleRange
    {
        float low = 0.0f;
        float high = 0.0f;
    };

    // How particles are at some moment of their lives, from 0 for the start to 1 for the end
    struct ParticleColor
    {
        float at = 0.0f;
        Color color = WHITE;
    };

    struct ParticleGrowth
    {
        float at = 0.0f;
        float times = 1.0f; // Its size
    };

    // Where particles start, round the middle of the effect
    enum class ParticlePlace
    {
        BALL, // Anywhere within the radius
        RING, // On the edge of a circle that lies flat
        DISC, // Anywhere in that circle
        BOX
    };

    enum class ParticleWay
    {
        UP, // The effect's own direction
        DOWN,
        OUT // Away from the middle
    };

    // What to do with the frames of a drawing that has several
    enum class ParticleFrames
    {
        LIFE, // They're shown once over its life
        SPEED, // At the speed they were drawn at, round and round
        ANY // Each particle keeps to one of them
    };

    // One kind of particle in an effect. An explosion, say, is a flash, sparks and smoke, each with their own.
    struct ParticleSettings
    {
        std::string name{};
        bool isShown = true;
        std::string picture = "glow"; // One of listUsualPictures(), or a file such as assets/leaf.aseprite
        ParticleFrames frames = ParticleFrames::LIFE;
        bool isGlowing = true; // Brightens what's behind it, like light, rather than covering it
        int burst = 0; // This many at once when it starts
        float rate = 0.0f; // This many a second after that
        float seconds = 1.0f; // How long the rate lasts, for effects that are played rather than started
        float delay = 0.0f;
        ParticleRange life = { 0.5f, 1.0f }; // Seconds
        ParticleRange speed = { 1.0f, 2.0f };
        ParticleRange size = { 0.1f, 0.2f }; // Across
        std::vector<ParticleGrowth> sizes = { {} }; // In the order they come
        std::vector<ParticleColor> colors = { {} };
        ParticlePlace place = ParticlePlace::BALL;
        float radius = 0.0f;
        Vector3 box = { 1.0f, 1.0f, 1.0f }; // How wide, high and deep
        Vector3 offset{}; // From where the effect is, with y along its direction
        ParticleWay way = ParticleWay::UP;
        float spread = 180.0f; // Degrees away from that way they can set off in
        float lift = 0.0f; // Speeds up upwards each second, or falls when below 0
        float drag = 0.0f; // Share of its speed lost each second, roughly
        float swirl = 0.0f; // Metres a second it wanders about at
        float orbit = 0.0f; // Degrees a second it goes round the middle
        float pull = 0.0f; // Speeds up towards the middle each second, or away from it when below 0
        float wind = 0.0f; // How much the wind carries it, from 0 to 1
        float spin = 0.0f; // Most degrees a second, either way
        float stretch = 0.0f; // Seconds of movement it's drawn out along, for sparks
        float bounce = -1.0f; // Share of its speed kept on landing. Below 0 it falls through the floor.
        bool isUpright = false; // A ring or a disc stands like a doorway, which it goes round in as well, rather than lying flat
        bool isCarried = false; // Goes along with an effect that moves, rather than being left behind
        float fadeIn = 0.1f; // Share of its life
        float fadeOut = 0.5f;
        float shade = 0.0f; // How much the surroundings' light dims it, from 0 to 1: smoke wants some and fire none

        // Partway through its life
        Color findColor(float at) const;
        float findGrowth(float at) const;
    };

    // What an effect shines on the things around it
    struct EffectLight
    {
        float strength = 0.0f; // As engine::Light::intensity. 0 is no light.
        Color color = { 255, 176, 96, 255 };
        float reach = 6.0f; // Metres
        float height = 0.4f; // Over the middle of the effect
        float flicker = 0.3f; // From 0 for steady to 1
        float delay = 0.0f;
        float seconds = 0.4f; // It fades over these, unless the effect goes on
    };

    // How an effect looks, which Effects plays by name. The Effect Editor makes files of them.
    struct EffectDesign
    {
        std::vector<ParticleSettings> layers; // Up to Effects::MOST_LAYERS
        EffectLight light{};
        bool startsFull = false; // As if it had been going for a while, such as rain

        static constexpr std::string_view ENDING = ".effect";
        [[nodiscard]] static bool isOne(std::string_view path) { return path.ends_with(ENDING); }

        [[nodiscard]] static core::Result<EffectDesign> load(const std::string& path);
        // Whatever it has that can't be is made to fit
        [[nodiscard]] static core::Result<EffectDesign> readFrom(const core::Data& data);
        core::Data write() const;

        // Whether it's something that goes on, like a fire, rather than something that happens
        [[nodiscard]] bool isLasting() const;
        // Whether it's meant to, such as a fire, rather than for something that happens, such as a cure
        [[nodiscard]] bool isForLasting() const;
        // How long it takes from when it's played until nothing is left of it
        float getSeconds() const;
    };

    // One of a layer's or a light's settings by its name, for files, commands and tools
    template<typename T> struct EffectValue
    {
        using Member = std::variant<int T::*, float T::*, bool T::*, Color T::*, std::string T::*, ParticleRange T::*, Vector3 T::*, std::vector<ParticleColor> T::*, std::vector<ParticleGrowth> T::*,
                                    ParticlePlace T::*, ParticleWay T::*, ParticleFrames T::*>;
        const char* pName = "";
        Member member;
        const char* pHelp = "";
        float least = 0.0f;
        float most = 0.0f;
    };
    std::span<const EffectValue<ParticleSettings>> listParticleValues();
    std::span<const EffectValue<EffectLight>> listLightValues();
    // Null when there's none by that name
    const EffectValue<ParticleSettings>* findParticleValue(std::string_view name);
    const EffectValue<EffectLight>* findLightValue(std::string_view name);

    core::Data readValue(const ParticleSettings& settings, const EffectValue<ParticleSettings>& value);
    core::Data readValue(const EffectLight& light, const EffectValue<EffectLight>& value);
    // From what readValue() gives, or as it's typed: two numbers such as "0.5 1" for a range, and "#ffbe50 #be1905" or
    // "0 #ffbe50, 0.4 #be1905" for colours. Numbers past what's allowed are brought back to it.
    [[nodiscard]] core::Result<bool> setValue(ParticleSettings& settings, const EffectValue<ParticleSettings>& value, const core::Data& given);
    [[nodiscard]] core::Result<bool> setValue(EffectLight& light, const EffectValue<EffectLight>& value, const core::Data& given);

    // Spaced evenly over its life
    std::vector<ParticleColor> spreadColors(std::span<const Color> colors);
    // From its own size to so many times that
    std::vector<ParticleGrowth> growTo(float times);

    // What particles can look like without any file, such as glow and smoke
    std::span<const std::string_view> listUsualPictures();
    // All of those on one, white and as solid as they are, and where one is from 0 to 1 across that. The seed, from 0 to 1,
    // picks between those with several.
    Image drawUsualPictures();
    Rectangle findUsualPicture(std::string_view name, float seed = 0.0f);

    // Those that are always there, by name
    const std::vector<std::string>& listUsualEffects();
    EffectDesign makeUsualEffect(std::string_view name);
    // Those in a settings file, as in examples/playground/config/playground.yaml
    std::vector<std::pair<std::string, EffectDesign>> readEffects(const core::Config& config);
}
