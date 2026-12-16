#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include <core/FixedVector.h>
#include <engine/SpriteSheet.h>
#include <engine/Tilemap.h>

#include "Progress.h"

namespace engine
{
    class Loader;
}

class Hero;

// A level and what's in it: gems, slugs, springs, lanterns, signs and the way out
class Stage
{
public:
    explicit Stage(std::string name) : mName(std::move(name)) {}

    // What happened in a step, for the scene to act on
    struct News
    {
        int gems = 0; // Found just now
        bool isHurt = false;
        bool hasStomped = false;
        bool hasSprung = false;
        bool hasLitLantern = false;
        bool hasReachedDoor = false;
    };

    void prepare(engine::Loader& loader);
    // Puts everything back, except for what's been done already
    void restart(LevelProgress& progress);
    // True after it's been edited, when it starts again
    [[nodiscard]] bool reloadIfEdited(LevelProgress& progress);

    News step(Hero& hero, LevelProgress& progress, float dt);
    void update(double dt);
    void draw(engine::Rectangle seen) const;
    // In front of the hero
    void drawFront(engine::Rectangle seen) const;

    void addPuff(engine::Vector2 place, int count, engine::Color color);

    const engine::Tilemap& getMap() const { return mMap; }
    engine::Vector2 getStart(const LevelProgress& progress) const;
    int getGemCount() const { return mGemCount; }
    // What's on the sign they're at, or null
    const std::string* findSign(engine::Vector2 feet) const;

private:
    enum class Kind
    {
        GEM,
        SLUG,
        SPRING,
        LANTERN,
        SIGN,
        DOOR
    };

    struct Thing
    {
        Kind kind = Kind::GEM;
        engine::Vector2 place{};
        int number = 0; // Among those of its kind
        bool isGone = false;
        float way = -1.0f; // A slug goes
        float seconds = 0.0f; // Until a flat slug is gone
        std::string text; // On a sign
        engine::SpritePlayer sprite;
    };

    struct Puff
    {
        engine::Vector2 place{};
        engine::Vector2 velocity{};
        engine::Color color{};
        float seconds = 0.0f; // Left
    };

    static constexpr std::size_t MOST_PUFFS = 96;

    void add(Kind kind, const engine::MapObject& object, const std::string& motion);
    void touch(Thing& thing, Hero& hero, LevelProgress& progress, News& news);
    void meetSlug(Thing& slug, Hero& hero, News& news);
    void lightLantern(Thing& lantern, LevelProgress& progress, News& news);
    void crawl(Thing& slug, float dt) const;
    [[nodiscard]] bool isHurtful(engine::Rectangle area) const;

    std::string mName;
    engine::Tilemap mMap;
    engine::SpriteSheet mSheet;
    std::vector<Thing> mThings;
    core::FixedVector<Puff, MOST_PUFFS> mPuffs;
    engine::Vector2 mStart{};
    int mGemCount = 0;
    int mGround = -1; // Their layers
    int mPlants = -1;
};
