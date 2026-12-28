#include "SandTreads.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <engine/Skeleton.h>

#include "objects/Character.h"
#include "objects/Model.h"
#include "objects/World.h"

namespace objects
{
    using engine::Vector2;
    using engine::Vector3;

    namespace
    {
        constexpr float USUAL_HEIGHT = 1.8f;
        constexpr float USUAL_FOOT = 0.27f;
        constexpr float ON_IT = 0.15f; // Metres from the sand to where someone stands on it
        constexpr float LANDS_AT = 2.0f; // Metres a second

        float findFootLength(const Character& character)
        {
            CORE_ASSERT(character.getHeight() > 0.0f);
            return USUAL_FOOT * character.getHeight() / USUAL_HEIGHT;
        }

        Vector2 findAhead(const Character& character)
        {
            const Vector3 going = character.getVelocity();
            const Vector3 facing = character.getObject().getForward();
            CORE_ASSERT(std::isfinite(going.x + going.z));
            return std::hypot(going.x, going.z) > 0.2f ? Vector2{ going.x, going.z } : Vector2{ facing.x, facing.z };
        }
    }

    SandTreads::Person& SandTreads::findPerson(Id id, Vector3 place)
    {
        const std::vector<Person>::iterator it = std::find_if(mPeople.begin(), mPeople.end(), [id](const Person& person) { return person.id == id; });
        CORE_ASSERT(!id.isNone());
        if (it != mPeople.end())
        {
            it->isThere = true;
            return *it;
        }
        Person& made = mPeople.emplace_back();
        made.id = id;
        made.last = place;
        return made;
    }

    void SandTreads::step(const World& world, engine::LooseSand& sand, Vector3 middle, float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        std::for_each(mPeople.begin(), mPeople.end(), [](Person& person) { person.isThere = false; });
        for (const std::unique_ptr<GameObject>& pObject : world.getObjects())
        {
            const Character* pCharacter = pObject->get<Character>();
            if (pCharacter == nullptr || !pCharacter->isInUse() || pCharacter->seenFrom != SeenFrom::ANYWHERE || pCharacter->getRigidBody() == nullptr)
            {
                continue;
            }
            const Vector3 at = pObject->getWorldPosition() - middle;
            Person& person = findPerson(pObject->getId(), at);
            const bool isOnSand = pCharacter->isOnGround() && sand.isLoose(sand.findPoint(at.x, at.z)) && std::abs(at.y - sand.getHeightAt(at.x, at.z)) < ON_IT;
            Model* pModel = pObject->getInside<Model>();
            if (isOnSand && (pModel == nullptr || !pModel->isOn() || !tread(person, *pModel, *pCharacter, sand, middle, dt)))
            {
                walk(person, *pCharacter, sand, at);
            }
            person.isUp = !pCharacter->isOnGround();
            person.last = at;
        }
        std::erase_if(mPeople, [](const Person& person) { return !person.isThere; });
        CORE_ASSERT(mPeople.size() <= world.getCount());
    }

    void SandTreads::walk(Person& person, const Character& character, engine::LooseSand& sand, Vector3 at)
    {
        constexpr float STRIDE = 0.42f; // From one foot to the other, next to how tall they are
        constexpr float ASIDE = 0.055f;
        constexpr float FURTHEST = 0.5f; // In one step. Anything more was a jump to somewhere else.
        const float tall = character.getHeight();
        const float went = std::hypot(at.x - person.last.x, at.z - person.last.z);
        const Vector2 ahead = findAhead(character);
        const Vector2 way = length(ahead) > 0.0f ? normalize(ahead) : Vector2{ 0.0f, 1.0f };
        const Vector2 aside = Vector2{ way.y, -way.x } * (ASIDE * tall);
        engine::Sole sole = { .middle = { at.x, at.z }, .ahead = way, .length = findFootLength(character) };
        CORE_ASSERT(tall > 0.0f);
        if (person.isUp)
        {
            if (character.getFallSpeed() > LANDS_AT || went > 0.0f)
            {
                sole.deep = 1.0f + std::min(character.getFallSpeed() * 0.15f, 1.5f);
                sole.middle = Vector2{ at.x, at.z } + aside;
                pressSole(sand, sole);
                sole.middle = Vector2{ at.x, at.z } - aside;
                pressSole(sand, sole);
            }
            person.walked = 0.0f;
            return;
        }
        person.walked += went < FURTHEST ? went / (STRIDE * tall * (length(character.getVelocity()) > 4.5f ? 1.6f : 1.0f)) : 0.0f;
        if (person.walked >= 1.0f)
        {
            person.walked = std::fmod(person.walked, 1.0f);
            person.isLeft = !person.isLeft;
            sole.middle = Vector2{ at.x, at.z } + (person.isLeft ? aside : -aside);
            pressSole(sand, sole);
        }
        CORE_ASSERT(person.walked < 1.0f);
    }

    bool SandTreads::tread(Person& person, Model& model, const Character& character, engine::LooseSand& sand, Vector3 middle, float dt)
    {
        constexpr float TOUCHES = 0.03f; // Metres from the sand
        constexpr float LIFTED = 0.06f;
        constexpr float STANDS = 0.3f; // Metres a second
        const engine::Skeleton* pSkeleton = model.getAnimator().getSkeleton();
        if (pSkeleton == nullptr || model.getAnimator().getPlaying().empty())
        {
            return false;
        }
        if (pSkeleton->getId() != mSkeleton)
        {
            mSkeleton = pSkeleton->getId();
            mFeet = findFeet(*pSkeleton);
            mFeet.resize(std::min(mFeet.size(), MOST_FEET));
        }
        const engine::Matrix place = model.getObject().getPlace();
        const float scale = std::abs(model.getObject().getWorldScale().y);
        const Vector3 facing = rotate({ 0.0f, 0.0f, 1.0f }, model.getObject().getWorldTurn()); // As models are made
        CORE_ASSERT(mFeet.size() <= MOST_FEET);
        for (std::size_t i = 0; i < mFeet.size(); i++)
        {
            Foot& foot = person.feet[i];
            const Vector3 at = engine::transform(model.getAnimator().getBonePlace(mFeet[i]).position, place) - middle;
            const float sole = at.y - pSkeleton->getRestInModel(mFeet[i]).position.y * scale;
            const float away = distance(at, foot.last);
            const float over = sole - sand.getHeightAt(at.x, at.z);
            foot.still = away < STANDS * dt ? foot.still + dt : 0.0f;
            foot.last = at;
            if (!foot.isDown && over < TOUCHES && foot.still > 0.03f)
            {
                const engine::Sole print = { .middle = Vector2{ at.x, at.z } + Vector2{ facing.x, facing.z } * (findFootLength(character) * 0.22f), .ahead = { facing.x, facing.z }, .length = findFootLength(character) };
                pressSole(sand, print);
                foot.isDown = true;
            }
            foot.isDown = foot.isDown && over < LIFTED;
        }
        return !mFeet.empty();
    }
}
