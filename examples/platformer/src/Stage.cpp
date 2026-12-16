#include "Stage.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <engine/Draw2D.h>
#include <engine/Loader.h>
#include <engine/Tools.h>

#include "Hero.h"
#include "core/Assert.h"

using engine::Color;
using engine::MapObject;
using engine::Rectangle;
using engine::Vector2;

namespace
{
    constexpr float SLUG_SPEED = 18.0f;
    constexpr float STOMP_BOUNCE = 230.0f;
    constexpr float SPRING_BOUNCE = 455.0f;
    constexpr float FLAT_SECONDS = 0.6f;
    constexpr float GEM_LIFT = 2.0f; // Pixels they bob
    constexpr float PUFF_SECONDS = 0.45f;
    constexpr float SIGN_REACH = 26.0f;
    constexpr Color GEM_COLOR = { 150, 240, 250, 255 };
    constexpr Color SLUG_COLOR = { 212, 148, 224, 255 };
    constexpr Color FLAME_COLOR = { 255, 224, 130, 255 };

    Rectangle around(Vector2 feet, float width, float height)
    {
        return { feet.x - width / 2.0f, feet.y - height, width, height };
    }

    bool isTouching(Rectangle a, Rectangle b)
    {
        return a.x < b.x + b.width && b.x < a.x + a.width && a.y < b.y + b.height && b.y < a.y + a.height;
    }
}

void Stage::prepare(engine::Loader& loader)
{
    loader.load(mMap, "assets/platformer/" + mName + ".tmj");
    loader.load(mSheet, "assets/platformer/things.json");
    CORE_ASSERT(!loader.isEmpty());
}

void Stage::add(Kind kind, const MapObject& object, const std::string& motion)
{
    Thing thing;
    CORE_ASSERT(std::isfinite(object.area.x + object.area.y));
    thing.kind = kind;
    thing.place = kind == Kind::SIGN ? Vector2{ object.getMiddle().x, object.area.y + object.area.height } : object.getPosition();
    thing.number = (int)std::count_if(mThings.begin(), mThings.end(), [kind](const Thing& other) { return other.kind == kind; });
    thing.text = "@" + object.properties.get("text").getText();
    thing.sprite = engine::SpritePlayer(mSheet);
    if (!motion.empty())
    {
        thing.sprite.play(motion);
    }
    mThings.push_back(std::move(thing));
    CORE_ASSERT(mThings.back().number >= 0);
}

void Stage::restart(LevelProgress& progress)
{
    mThings.clear();
    mPuffs.clear();
    mGround = mMap.findLayer("ground");
    mPlants = mMap.findLayer("plants");
    mGemCount = 0;
    for (const MapObject& object : mMap.getObjects())
    {
        if (object.kind == "start")
        {
            mStart = object.getPosition();
        }
        else if (object.kind == "gem")
        {
            add(Kind::GEM, object, "gem");
            mGemCount++;
        }
        else if (object.kind == "slug")
        {
            add(Kind::SLUG, object, "slug");
        }
        else if (object.kind == "spring")
        {
            add(Kind::SPRING, object, "spring");
        }
        else if (object.kind == "lantern")
        {
            add(Kind::LANTERN, object, "lantern");
        }
        else if (object.kind == "door")
        {
            add(Kind::DOOR, object, "door");
        }
        else if (object.kind == "sign")
        {
            add(Kind::SIGN, object, "");
        }
    }
    progress.gems.resize((std::size_t)mGemCount);
    for (Thing& thing : mThings)
    {
        thing.isGone = thing.kind == Kind::GEM && progress.gems[(std::size_t)thing.number];
        if (thing.kind == Kind::LANTERN && thing.number == progress.lantern)
        {
            thing.sprite.play("lit");
        }
    }
    CORE_ASSERT(mGround >= 0 && mPlants >= 0);
    CORE_ASSERT(!mThings.empty());
}

bool Stage::reloadIfEdited(LevelProgress& progress)
{
    const bool isNewSheet = mSheet.reloadIfEdited();
    const bool isNewMap = mMap.reloadIfEdited();
    if (isNewSheet || isNewMap)
    {
        restart(progress);
    }
    CORE_ASSERT(progress.gems.size() == (std::size_t)mGemCount);
    return isNewMap;
}

Vector2 Stage::getStart(const LevelProgress& progress) const
{
    const auto it = std::find_if(mThings.begin(), mThings.end(),
                                 [&progress](const Thing& thing) { return thing.kind == Kind::LANTERN && thing.number == progress.lantern; });
    CORE_ASSERT(mMap.getWidth() > 0);
    return it != mThings.end() ? it->place : mStart;
}

const std::string* Stage::findSign(Vector2 feet) const
{
    for (const Thing& thing : mThings)
    {
        if (thing.kind == Kind::SIGN && distance(thing.place, feet) < SIGN_REACH)
        {
            CORE_ASSERT(thing.text.size() > 1);
            return &thing.text;
        }
    }
    return nullptr;
}

bool Stage::isHurtful(Rectangle area) const
{
    // A little smaller than they look, which is kinder
    constexpr float KINDNESS = 4.0f;
    const ai::GridPoint first = mMap.getCell({ area.x + 1.0f, area.y + KINDNESS });
    const ai::GridPoint last = mMap.getCell({ area.x + area.width - 1.0f, area.y + area.height - KINDNESS });
    CORE_ASSERT(mGround >= 0);
    CORE_ASSERT(first.x <= last.x && first.y <= last.y);
    for (int y = first.y; y <= last.y; y++)
    {
        for (int x = first.x; x <= last.x; x++)
        {
            const engine::TileSet::Info* pInfo = mMap.getInfo(mMap.getTile(mGround, x, y));
            if (pInfo != nullptr && pInfo->properties.get("hurts").getFlag())
            {
                return true;
            }
        }
    }
    return false;
}

Stage::News Stage::step(Hero& hero, LevelProgress& progress, float dt)
{
    CORE_ASSERT(dt > 0.0f);
    CORE_ASSERT(progress.gems.size() == (std::size_t)mGemCount);
    News news;
    for (Thing& thing : mThings)
    {
        if (thing.kind == Kind::SLUG)
        {
            crawl(thing, dt);
        }
        if (!thing.isGone && !hero.isHurt())
        {
            touch(thing, hero, progress, news);
        }
    }
    const bool hasFallen = hero.getFeet().y > mMap.getArea().height + 32.0f;
    if (!hero.isHurt() && (news.isHurt || hasFallen || isHurtful(hero.getArea())))
    {
        news.isHurt = true;
        hero.hurt();
    }
    return news;
}

void Stage::crawl(Thing& slug, float dt) const
{
    CORE_ASSERT(slug.kind == Kind::SLUG);
    if (slug.seconds > 0.0f)
    {
        slug.seconds -= dt;
        slug.isGone = slug.seconds <= 0.0f;
        return;
    }
    // Turns round at walls, slopes and edges
    const Vector2 ahead = slug.place + Vector2{ slug.way * (9.0f + SLUG_SPEED * dt), -4.0f };
    const ai::GridPoint cell = mMap.getCell(ahead);
    const engine::TileShape below = mMap.getShape(cell.x, cell.y + 1);
    if (mMap.getShape(cell.x, cell.y).isSolid || !below.isBlock())
    {
        slug.way = -slug.way;
        return;
    }
    slug.place.x += slug.way * SLUG_SPEED * dt;
    CORE_ASSERT(std::isfinite(slug.place.x));
}

void Stage::meetSlug(Thing& slug, Hero& hero, News& news)
{
    if (slug.seconds > 0.0f || !isTouching(around(slug.place, 14.0f, 9.0f), hero.getArea()))
    {
        return;
    }
    if (hero.getVelocity().y > 30.0f && hero.getFeet().y < slug.place.y - 2.0f)
    {
        slug.seconds = FLAT_SECONDS;
        slug.sprite.play("flat");
        hero.bounce(STOMP_BOUNCE);
        news.hasStomped = true;
        addPuff(slug.place, 8, SLUG_COLOR);
        return;
    }
    news.isHurt = true;
    CORE_ASSERT(slug.seconds <= 0.0f);
}

void Stage::lightLantern(Thing& lantern, LevelProgress& progress, News& news)
{
    CORE_ASSERT(lantern.kind == Kind::LANTERN);
    if (progress.lantern == lantern.number)
    {
        return;
    }
    for (Thing& other : mThings)
    {
        if (other.kind == Kind::LANTERN)
        {
            other.sprite.play(other.number == lantern.number ? "lit" : "lantern");
        }
    }
    progress.lantern = lantern.number;
    news.hasLitLantern = true;
    addPuff(lantern.place - Vector2{ 0.0f, 16.0f }, 12, FLAME_COLOR);
    CORE_ASSERT(progress.lantern >= 0);
}

void Stage::touch(Thing& thing, Hero& hero, LevelProgress& progress, News& news)
{
    CORE_ASSERT(!thing.isGone);
    const Rectangle area = hero.getArea();
    switch (thing.kind)
    {
    case Kind::GEM:
        if (isTouching(around(thing.place, 12.0f, 18.0f), area))
        {
            CORE_ASSERT(thing.number < mGemCount);
            thing.isGone = true;
            progress.gems[(std::size_t)thing.number] = true;
            news.gems++;
            addPuff(thing.place - Vector2{ 0.0f, 10.0f }, 10, GEM_COLOR);
        }
        break;
    case Kind::SLUG:
        meetSlug(thing, hero, news);
        break;
    case Kind::SPRING:
        if (hero.getVelocity().y >= 0.0f && isTouching(around(thing.place, 10.0f, 8.0f), area))
        {
            thing.sprite.play("sprung", engine::Playback::ONCE);
            hero.bounce(SPRING_BOUNCE);
            news.hasSprung = true;
        }
        break;
    case Kind::LANTERN:
        if (isTouching(around(thing.place, 12.0f, 20.0f), area))
        {
            lightLantern(thing, progress, news);
        }
        break;
    case Kind::DOOR:
        news.hasReachedDoor = news.hasReachedDoor || (hero.isOnGround() && isTouching(around(thing.place, 4.0f, 20.0f), area));
        break;
    case Kind::SIGN:
        break;
    }
}

void Stage::addPuff(Vector2 place, int count, Color color)
{
    CORE_ASSERT(count >= 0);
    for (int i = 0; i < count && !mPuffs.isFull(); i++)
    {
        const Vector2 velocity = { (float)engine::randomInt(-60, 60), (float)engine::randomInt(-70, 10) };
        const bool isAdded = mPuffs.push({ place, velocity, color, PUFF_SECONDS * (float)engine::randomInt(50, 100) / 100.0f });
        CORE_ASSERT(isAdded);
    }
    CORE_ASSERT(mPuffs.size() <= MOST_PUFFS);
}

void Stage::update(double dt)
{
    CORE_ASSERT(dt >= 0.0);
    mMap.update(dt);
    for (Thing& thing : mThings)
    {
        thing.sprite.update(dt);
        if (thing.kind == Kind::SPRING && thing.sprite.getPlaying() == "sprung" && thing.sprite.isFinished())
        {
            thing.sprite.play("spring");
        }
    }
    std::size_t kept = 0;
    for (std::size_t i = 0; i < mPuffs.size(); i++)
    {
        Puff puff = mPuffs[i];
        puff.seconds -= (float)dt;
        puff.velocity.y += 140.0f * (float)dt;
        puff.place += puff.velocity * (float)dt;
        if (puff.seconds > 0.0f)
        {
            mPuffs[kept] = puff;
            kept++;
        }
    }
    // Bounded: takes one off each time
    while (mPuffs.size() > kept)
    {
        mPuffs.pop();
    }
    CORE_ASSERT(mPuffs.size() == kept);
}

void Stage::draw(Rectangle seen) const
{
    CORE_ASSERT(mGround >= 0);
    for (int i = 0; i < mMap.getLayerCount(); i++)
    {
        mMap.drawLayer(i, seen);
    }
    for (const Thing& thing : mThings)
    {
        if (thing.isGone || thing.kind == Kind::SIGN || std::abs(thing.place.x - seen.x - seen.width / 2.0f) > seen.width / 2.0f + 24.0f)
        {
            continue;
        }
        const float bob = thing.kind == Kind::GEM ? std::sin((float)engine::getTime() * 3.0f + thing.place.x * 0.05f) * GEM_LIFT : 0.0f;
        thing.sprite.draw({ std::round(thing.place.x), std::round(thing.place.y + bob) + 1.0f }, { .isFlipped = thing.kind == Kind::SLUG && thing.way < 0.0f });
    }
    CORE_ASSERT(mPlants >= 0);
}

void Stage::drawFront(Rectangle seen) const
{
    for (const Puff& puff : mPuffs)
    {
        const float size = puff.seconds > PUFF_SECONDS * 0.4f ? 2.0f : 1.0f;
        if (puff.place.x > seen.x - size && puff.place.x < seen.x + seen.width)
        {
            engine::drawRectangle({ std::round(puff.place.x), std::round(puff.place.y), size, size }, puff.color);
        }
    }
    CORE_ASSERT(mPuffs.size() <= MOST_PUFFS);
}
