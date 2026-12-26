#include "objects/Sprite.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <tuple>

#include <core/Assert.h>
#include <core/Snapshot.h>
#include <engine/FileChoices.h>
#include <engine/Lighting.h>

#include "objects/Cue.h"
#include "objects/UsualEvents.h"
#include "objects/Walker.h"
#include "objects/World.h"

namespace objects
{
    using engine::SpriteSheet;
    using engine::Vector2;
    using engine::Vector3;

    void Sprite::visit(Properties& values)
    {
        const bool canMove = !move.empty() || listMoves().size() > 1;
        values("file", file, { .files = engine::PICTURE_ENDINGS });
        values("tint", tint, { .help = "Multiplies its own colours" });
        values("flipped", isFlipped, { .help = "Faces the other way" });
        values("origin", origin, { .help = "What of it is where its object is. The foot is the lowest thing drawn.", .choices = { "foot", "middle" } });
        values("layer", layer, { .help = "Those with higher ones are over the others, whatever their places", .least = -1000.0, .most = 1000.0 });
        values("byFoot", isByFoot, { .help = "Those further down are in front, as when things are seen from above" });
        values("facesPlayer", facesPlayer, { .help = "Always turns towards whoever is looking, for one that stands among 3D things" });
        values("lit", isLit, { .help = "Lamps and the sun light it, rather than it being in its own colours" });
        values("castsShadow", castsShadow);
        values("move", move, { .help = "What it does while the game plays, or none to hold still", .suggest = [this]() { return listMoves(); }, .isUsed = canMove });
        values("moveSpeed", moveSpeed, { .help = "2 is twice as fast, and 0 holds still", .least = 0.0, .most = 5.0, .isUsed = canMove });
    }

    void Sprite::connect(Events& events)
    {
        events.tells<Began>("When it goes on to another");
        events.tells<Finished>("At the end of a move that doesn't go round");
        events.tells<Reached>("At a mark in a move, such as a footstep");
        events.can<std::string>("play", [this](const std::string& name) { play(name); }, { .help = "One of its moves", .suggest = [this]() { return listMoves(); } });
        events.can("flip", [this]() { isFlipped = !isFlipped; }, "Has it face the other way");
    }

    void Sprite::onKeep(core::Snapshot& snapshot)
    {
        const SpriteSheet* pSheet = snapshot.isPuttingBack() ? findSheet() : nullptr;
        if (pSheet != nullptr && mPlayer.getSheet() != pSheet)
        {
            mPlayer = engine::SpritePlayer(*pSheet);
        }
        snapshot(mPlayer, mAsked, mIsHeld, mIsDone, mIsGoing);
        CORE_ASSERT(moveSpeed >= 0.0f);
    }

    std::vector<std::string> Sprite::listMoves() const
    {
        std::vector<std::string> names;
        const SpriteSheet* pSheet = hasObject() ? getWorld().findSheet(file) : nullptr;
        for (int i = 0; pSheet != nullptr && i < pSheet->getMotionCount(); i++)
        {
            names.push_back(pSheet->getMotion(i).name);
        }
        CORE_ASSERT(pSheet != nullptr || names.empty());
        return names;
    }

    std::vector<std::string> Sprite::listMarks(const std::string& only) const
    {
        std::vector<std::string> names;
        const SpriteSheet* pSheet = hasObject() ? getWorld().findSheet(file) : nullptr;
        for (int i = 0; pSheet != nullptr && i < pSheet->getMotionCount(); i++)
        {
            const std::vector<engine::AnimationEvent>& marks = pSheet->getMotion(i).marks;
            const std::size_t count = only.empty() || pSheet->getMotion(i).name == only ? marks.size() : 0;
            for (std::size_t j = 0; j < count; j++)
            {
                if (std::find(names.begin(), names.end(), marks[j].name) == names.end())
                {
                    names.push_back(marks[j].name);
                }
            }
        }
        CORE_ASSERT(pSheet != nullptr || names.empty());
        return names;
    }

    const SpriteSheet* Sprite::findSheet() const
    {
        const SpriteSheet* pSheet = getWorld().getSheet(file);
        CORE_ASSERT(pSheet == nullptr || pSheet->getMotionCount() > 0);
        return pSheet;
    }

    int Sprite::findRest(const SpriteSheet& sheet) const
    {
        const int motion = std::max(0, sheet.findMotion(move));
        CORE_ASSERT(motion < sheet.getMotionCount());
        return sheet.getMotion(motion).frames.front();
    }

    int Sprite::findFrame(const SpriteSheet& sheet) const
    {
        const int shown = mShown.empty() ? -1 : sheet.findMotion(mShown);
        const int playing = mIsGoing && mPlayer.getSheet() == &sheet ? mPlayer.getFrame() : -1;
        const int frame = shown >= 0 ? sheet.getMotion(shown).frames[sheet.findStep(shown, mShownSeconds)] : playing;
        CORE_ASSERT(frame < sheet.getFrameCount());
        return frame >= 0 ? frame : findRest(sheet);
    }

    Vector2 Sprite::findOrigin(const SpriteSheet& sheet) const
    {
        const Vector2 size = sheet.getSize();
        const engine::Rectangle& seen = sheet.getFrame(findRest(sheet)).seen;
        const float lowest = seen.height > 0.0f ? size.y - seen.y - seen.height : 0.0f;
        CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
        return { size.x * 0.5f, origin == Origin::FOOT ? lowest : size.y * 0.5f };
    }

    Vector2 Sprite::getSize()
    {
        engine::Box box;
        const bool isSeen = findBox(box);
        CORE_ASSERT(!isSeen || box.lowest.x <= box.highest.x);
        return isSeen ? Vector2{ box.highest.x - box.lowest.x, box.highest.y - box.lowest.y } : Vector2{};
    }

    engine::Matrix Sprite::findTurned() const
    {
        engine::Matrix place = getObject().getPlace();
        const Vector3 toEye = mEye - getObject().getWorldPosition();
        const Vector3 across = cross({ 0.0f, 1.0f, 0.0f }, toEye);
        if (!facesPlayer || length(across) < 0.001f)
        {
            return place;
        }
        const Vector3 right = normalize(across) * length(Vector3{ place.m0, place.m1, place.m2 });
        const Vector3 up = { 0.0f, length(Vector3{ place.m4, place.m5, place.m6 }), 0.0f };
        const Vector3 out = normalize(cross(right, up)) * length(Vector3{ place.m8, place.m9, place.m10 });
        place.m0 = right.x;
        place.m1 = right.y;
        place.m2 = right.z;
        place.m4 = up.x;
        place.m5 = up.y;
        place.m6 = up.z;
        place.m8 = out.x;
        place.m9 = out.y;
        place.m10 = out.z;
        CORE_ASSERT(std::isfinite(out.x + out.y + out.z));
        return place;
    }

    engine::Matrix Sprite::findPlace(const SpriteSheet& sheet) const
    {
        const float pixel = 1.0f / sheet.getPixelsPerMetre();
        const Vector2 from = findOrigin(sheet);
        CORE_ASSERT(std::isfinite(pixel) && pixel > 0.0f);
        return engine::makeTranslation({ -from.x, -from.y, 0.0f }) * engine::makeScale({ isFlipped ? -pixel : pixel, pixel, pixel }) * findTurned();
    }

    void Sprite::play(const std::string& name, bool isHeld)
    {
        CORE_ASSERT(mShown.empty()); // Then it holds still
        mAsked = name;
        mIsHeld = isHeld;
        mIsDone = false;
    }

    void Sprite::showMove(const std::string& name, float seconds)
    {
        CORE_ASSERT(std::isfinite(seconds));
        mShown = name;
        mShownSeconds = seconds;
    }

    void Sprite::animate(const SpriteSheet& sheet, float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        if (mPlayer.getSheet() != &sheet)
        {
            mPlayer = engine::SpritePlayer(sheet);
        }
        const std::string wanted = mAsked.empty() ? move : mAsked;
        const std::string before = mIsDone ? std::string() : mPlayer.getPlaying();
        const int motion = sheet.findMotion(wanted);
        mIsGoing = true;
        if (!wanted.empty() && (!mIsDone || wanted != mPlayer.getPlaying()))
        {
            mIsDone = false;
            mPlayer.play(wanted, motion >= 0 && sheet.getMotion(motion).goesRound ? engine::Playback::LOOP : engine::Playback::ONCE);
        }
        mPlayer.setSpeed(moveSpeed);
        mPlayer.update((double)dt);
        const std::string playing = mPlayer.getPlaying();
        const std::vector<std::string> marks = mPlayer.getEvents(); // As hearing of one can start another
        const bool isAtEnd = !mIsDone && !playing.empty() && mPlayer.isFinished();
        if (isAtEnd)
        {
            mIsDone = true;
            mAsked = move.empty() || mIsHeld ? mAsked : std::string();
        }
        if (playing != before && !playing.empty() && !isAtEnd && !mIsDone && findDoer(getObject()).get<Walker>() == nullptr)
        {
            tell(Began{ .move = playing });
        }
        for (const std::string& mark : marks)
        {
            tell(Reached{ .mark = mark, .move = playing });
        }
        if (isAtEnd)
        {
            tell(Finished{ .move = playing });
        }
        CORE_ASSERT(mPlayer.getSheet() != nullptr);
    }

    void Sprite::onPrepare(engine::Loader& loader)
    {
        getWorld().prepareSheet(file, loader);
    }

    void Sprite::onUpdate(float dt)
    {
        if (const SpriteSheet* pSheet = findSheet())
        {
            animate(*pSheet, dt);
        }
    }

    void Sprite::onLightAround(engine::Lighting& /*lighting*/, Vector3 eye)
    {
        mEye = eye;
    }

    bool Sprite::findBox(engine::Box& box)
    {
        const SpriteSheet* pSheet = findSheet();
        if (pSheet == nullptr)
        {
            return false;
        }
        const engine::Rectangle& drawn = pSheet->getFrame(findRest(*pSheet)).seen;
        const Vector2 size = pSheet->getSize();
        const engine::Rectangle seen = drawn.width > 0.0f ? drawn : engine::Rectangle{ 0.0f, 0.0f, size.x, size.y };
        const Vector2 from = findOrigin(*pSheet);
        const float metre = pSheet->getPixelsPerMetre();
        const float left = (seen.x - from.x) / metre;
        const float right = (seen.x + seen.width - from.x) / metre;
        box.lowest = { isFlipped ? -right : left, (size.y - seen.y - seen.height - from.y) / metre, 0.0f };
        box.highest = { isFlipped ? -left : right, (size.y - seen.y - from.y) / metre, 0.0f };
        CORE_ASSERT(box.lowest.x <= box.highest.x);
        CORE_ASSERT(box.lowest.y <= box.highest.y);
        return true;
    }

    engine::RayHit Sprite::castRay(const engine::Ray& ray)
    {
        const SpriteSheet* pSheet = findSheet();
        engine::RayHit hit;
        if (pSheet == nullptr)
        {
            return hit;
        }
        const engine::Matrix place = findPlace(*pSheet);
        const Vector3 right = { place.m0, place.m1, place.m2 };
        const Vector3 up = { place.m4, place.m5, place.m6 };
        const Vector3 corner = { place.m12, place.m13, place.m14 };
        const Vector3 out = cross(right, up);
        const Vector3 way = normalize(ray.direction);
        const float into = dot(way, out);
        const float whole = dot(out, out);
        const float away = into != 0.0f ? dot(corner - ray.origin, out) / into : -1.0f;
        if (whole <= 0.0f || !std::isfinite(away) || away < 0.0f)
        {
            return hit;
        }
        const Vector3 point = ray.origin + way * away;
        const Vector3 along = point - corner;
        const Vector2 pixel = { dot(cross(along, up), out) / whole, pSheet->getSize().y - dot(cross(right, along), out) / whole };
        CORE_ASSERT(std::isfinite(pixel.x) && std::isfinite(pixel.y));
        hit.isHit = pSheet->isSolidAt(findFrame(*pSheet), pixel);
        hit.distance = away;
        hit.point = point;
        hit.normal = normalize(into < 0.0f ? out : -out);
        return hit;
    }

    void Sprite::onDraw(const Drawing& drawing)
    {
        const bool isWanted = drawing.isOutline || (castsShadow && drawing.lighting.isCasting());
        const SpriteSheet* pSheet = isWanted ? findSheet() : nullptr;
        engine::Box box;
        if (pSheet == nullptr || !pSheet->getTexture().isLoaded())
        {
            return;
        }
        box.highest = { pSheet->getSize().x, pSheet->getSize().y, 0.0f };
        const engine::Matrix place = findPlace(*pSheet);
        CORE_ASSERT(box.highest.x > 0.0f);
        if (drawing.canSee(box, place))
        {
            engine::SpritePainter::draw({ pSheet, findFrame(*pSheet), place, tint }, drawing.lighting);
        }
    }

    Sprite::Order Sprite::findOrder(Vector3 forward) const
    {
        constexpr float STEPS = 1000.0f; // In each metre, so that tiny differences don't have them swap places
        const Vector3 position = getObject().getWorldPosition();
        CORE_ASSERT(std::isfinite(position.x + position.y + position.z));
        return { .layer = layer, .away = std::round(dot(position, forward) * STEPS), .foot = isByFoot ? std::round(position.y * STEPS) : std::numeric_limits<float>::max() };
    }

    bool Sprite::Order::isBefore(const Order& other) const
    {
        CORE_ASSERT(std::isfinite(away) && std::isfinite(other.away));
        return std::tuple(layer, -away, -foot) < std::tuple(other.layer, -other.away, -other.foot);
    }

    void Sprite::paint(const Drawing& drawing, engine::SpritePainter& painter)
    {
        const SpriteSheet* pSheet = findSheet();
        if (pSheet == nullptr || !pSheet->getTexture().isLoaded())
        {
            return;
        }
        engine::Box box;
        box.highest = { pSheet->getSize().x, pSheet->getSize().y, 0.0f };
        const engine::SpritePainter::Job job = { pSheet, findFrame(*pSheet), findPlace(*pSheet), tint };
        if (!drawing.canSee(box, job.place))
        {
            return;
        }
        CORE_ASSERT(!drawing.lighting.isCasting());
        CORE_ASSERT(job.frame >= 0);
        if (isLit || drawing.lighting.isShowingPart())
        {
            engine::SpritePainter::draw(job, drawing.lighting);
            return;
        }
        painter.draw(job);
    }
}
