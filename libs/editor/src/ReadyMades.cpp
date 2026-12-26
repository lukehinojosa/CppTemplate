#include "editor/ReadyMades.h"

#include <algorithm>
#include <array>
#include <cctype>

#include <core/Assert.h>
#include <objects/Body.h>
#include <objects/Character.h>
#include <objects/Checkpoint.h>
#include <objects/Door.h>
#include <objects/Goal.h>
#include <objects/Health.h>
#include <objects/Movers.h>
#include <objects/Patrol.h>
#include <objects/Pickup.h>
#include <objects/StandIn.h>
#include <objects/Talker.h>
#include <objects/Walker.h>

#include "Suit.h"
#include "ThingEdits.h"

namespace editor
{
    using engine::Color;
    using engine::Vector3;
    using objects::GameObject;
    using Form = objects::Shape::Form;

    namespace
    {
        constexpr Color GOLD = { 245, 196, 66, 255 };
        constexpr Color RED = { 225, 70, 90, 255 };
        constexpr Color WOOD = { 150, 110, 80, 255 };
        constexpr Color STONE = { 150, 156, 166, 255 };
        constexpr Color PURPLE = { 160, 90, 170, 255 };
        constexpr Color GREEN = { 90, 190, 110, 255 };
        constexpr Color DARK = { 40, 40, 48, 255 };

        // How the game is seen
        [[nodiscard]] bool isAbove(const std::string& view)
        {
            CORE_ASSERT(view.size() < 100);
            return view == "top-down";
        }

        [[nodiscard]] bool isDeep(const std::string& view)
        {
            CORE_ASSERT(view.size() < 100);
            return view == "2.5d" || view == "3d" || view == "first-person";
        }

        // How far up its middle is, where the ground is at the object itself. Seen from above that's its middle.
        float lift(const std::string& view, float height)
        {
            CORE_ASSERT(height >= 0.0f);
            return isAbove(view) ? 0.0f : height;
        }

        GameObject& startLooks(GameObject& root)
        {
            root.add<objects::StandIn>().role = objects::StandIn::Role::LOOKS;
            CORE_ASSERT(root.getChildren().empty());
            return addStandIn(root);
        }

        void addSolid(GameObject& root, const std::string& view, Vector3 size, float middle)
        {
            objects::Body& body = root.add<objects::Body>();
            body.kind = objects::Body::Kind::STILL;
            body.fits = false; // Until it looks like something itself
            body.size = size;
            body.middle = { 0.0f, middle, 0.0f };
            CORE_ASSERT(size.x > 0.0f && size.y > 0.0f && size.z > 0.0f);
            suitView(body, view);
        }

        void turnRound(GameObject& root, const std::string& view)
        {
            CORE_ASSERT(root.get<objects::Spinner>() == nullptr);
            if (isDeep(view)) // Anywhere else it's only ever seen from one side
            {
                root.add<objects::Spinner>().speed = { 0.0f, 120.0f, 0.0f };
            }
        }

        void makeCoin(GameObject& root, const std::string& view)
        {
            GameObject& looks = startLooks(root);
            const float up = lift(view, 0.6f);
            addShape(looks, "Coin", Form::CYLINDER, { 0.0f, up, 0.0f }, { 0.5f, 0.08f, 0.5f }, GOLD).setAngles({ 90.0f, 0.0f, 0.0f });
            addShape(looks, "Middle", Form::BOX, { 0.0f, up, 0.0f }, { 0.08f, 0.24f, 0.11f }, { 255, 232, 150, 255 });
            root.add<objects::Pickup>();
            turnRound(root, view);
            CORE_ASSERT(root.get<objects::Pickup>()->counts == "coins");
        }

        void makeKey(GameObject& root, const std::string& view)
        {
            GameObject& looks = startLooks(root);
            const float up = lift(view, 0.6f);
            addShape(looks, "Ring", Form::CYLINDER, { -0.2f, up, 0.0f }, { 0.28f, 0.08f, 0.28f }, GOLD).setAngles({ 90.0f, 0.0f, 0.0f });
            addShape(looks, "Hole", Form::CYLINDER, { -0.2f, up, 0.0f }, { 0.13f, 0.09f, 0.13f }, DARK).setAngles({ 90.0f, 0.0f, 0.0f });
            addShape(looks, "Stem", Form::BOX, { 0.12f, up, 0.0f }, { 0.4f, 0.07f, 0.07f }, GOLD);
            addShape(looks, "Tooth", Form::BOX, { 0.28f, up - 0.08f, 0.0f }, { 0.06f, 0.12f, 0.07f }, GOLD);
            addShape(looks, "Other Tooth", Form::BOX, { 0.17f, up - 0.07f, 0.0f }, { 0.06f, 0.1f, 0.07f }, GOLD);
            root.add<objects::Pickup>().counts = "key";
            turnRound(root, view);
            CORE_ASSERT(looks.getChildren().size() == 5);
        }

        void makeHeart(GameObject& root, const std::string& view)
        {
            GameObject& looks = startLooks(root);
            const float up = lift(view, 0.6f);
            addShape(looks, "Left", Form::BALL, { -0.12f, up + 0.08f, 0.0f }, { 0.28f, 0.28f, 0.2f }, RED);
            addShape(looks, "Right", Form::BALL, { 0.12f, up + 0.08f, 0.0f }, { 0.28f, 0.28f, 0.2f }, RED);
            addShape(looks, "Point", Form::CONE, { 0.0f, up - 0.11f, 0.0f }, { 0.48f, 0.32f, 0.2f }, RED).setAngles({ 180.0f, 0.0f, 0.0f });
            objects::Pickup& pickup = root.add<objects::Pickup>();
            pickup.counts.clear();
            pickup.heals = 1.0f;
            turnRound(root, view);
            CORE_ASSERT(pickup.counts.empty());
        }

        // Across the way they come, whichever way that is
        void makeDoor(GameObject& root, const std::string& view)
        {
            GameObject& looks = startLooks(root);
            const Vector3 size = isAbove(view) ? Vector3{ 1.4f, 0.35f, 0.6f } : isDeep(view) ? Vector3{ 1.2f, 2.2f, 0.15f } : Vector3{ 0.3f, 2.2f, 1.0f };
            const float up = lift(view, size.y * 0.5f);
            const Vector3 knob = isAbove(view) ? Vector3{ 0.5f, 0.0f, 0.33f } : isDeep(view) ? Vector3{ 0.45f, up - 0.05f, 0.0f } : Vector3{ 0.0f, up - 0.05f, 0.52f };
            addShape(looks, "Door", Form::BOX, { 0.0f, up, 0.0f }, size, WOOD);
            addShape(looks, "Knob", Form::BALL, knob, { 0.12f, 0.12f, isDeep(view) ? 0.3f : 0.12f }, GOLD);
            addSolid(root, view, size, up);
            objects::Door& door = root.add<objects::Door>();
            suitDoor(door, view);
            CORE_ASSERT(root.get<objects::Body>() != nullptr);
        }

        void walkAbout(GameObject& root, const std::string& view, float height, float radius)
        {
            putBody(root, "walks", view);
            objects::Character& character = *root.get<objects::Character>();
            character.height = height;
            character.radius = radius;
            character.stepHeight = std::min(character.stepHeight, height * 0.25f);
            CORE_ASSERT(radius * 2.0f <= height);
        }

        void makeEnemy(GameObject& root, const std::string& view)
        {
            GameObject& looks = startLooks(root);
            const float up = lift(view, 0.4f);
            addShape(looks, "Body", Form::BALL, { 0.0f, up, 0.0f }, { 0.85f, 0.8f, 0.85f }, PURPLE);
            const Vector3 eye = isAbove(view) ? Vector3{ 0.17f, 0.12f, 0.36f } : Vector3{ 0.17f, up + 0.12f, -0.36f };
            addShape(looks, "Left Eye", Form::BALL, { -eye.x, eye.y, eye.z }, { 0.16f, 0.2f, 0.12f }, engine::WHITE);
            addShape(looks, "Right Eye", Form::BALL, eye, { 0.16f, 0.2f, 0.12f }, engine::WHITE);
            walkAbout(root, view, 0.82f, 0.4f);
            (void)putBehaviour(root, objects::Patrol::TYPE, view, { "character" }); // There's no reason it couldn't
            root.get<objects::Patrol>()->travel = { 3.0f, 0.0f, 0.0f };
            root.add<objects::Harm>();
            objects::Health& health = root.add<objects::Health>();
            health.most = 1.0f;
            health.isHurtFromAbove = !isAbove(view);
            CORE_ASSERT(root.get<objects::Walker>() != nullptr);
        }

        void makeHero(GameObject& root, const std::string& view)
        {
            root.add<objects::StandIn>().role = objects::StandIn::Role::LOOKS;
            addPerson(root);
            putControls(root, true, view);
            root.add<objects::Health>();
            CORE_ASSERT(root.get<objects::Walker>() != nullptr);
        }

        void makeVillager(GameObject& root, const std::string& view)
        {
            root.add<objects::StandIn>().role = objects::StandIn::Role::LOOKS;
            addPerson(root);
            putBody(root, "walks", view);
            root.add<objects::Talker>().says = { "Hello! Lovely day, isn't it?" };
            CORE_ASSERT(root.get<objects::Character>() != nullptr);
        }

        void makeSpikes(GameObject& root, const std::string& view)
        {
            constexpr int COUNT = 3;
            GameObject& looks = startLooks(root);
            for (int i = 0; i < COUNT; i++)
            {
                addShape(looks, "Spike", Form::CONE, { (float)(i - 1) * 0.34f, lift(view, 0.25f), 0.0f }, { 0.34f, 0.5f, 0.34f }, STONE);
            }
            root.add<objects::Harm>();
            CORE_ASSERT(looks.getChildren().size() == COUNT);
        }

        void makePlatform(GameObject& root, const std::string& view)
        {
            GameObject& looks = startLooks(root);
            const Vector3 size = { 2.0f, isAbove(view) ? 1.4f : 0.3f, isDeep(view) ? 2.0f : 1.0f };
            addShape(looks, "Platform", Form::BOX, { 0.0f, lift(view, size.y * 0.5f), 0.0f }, size, STONE);
            addSolid(root, view, size, lift(view, size.y * 0.5f));
            root.get<objects::Body>()->kind = objects::Body::Kind::CARRIED;
            root.add<objects::Mover>().travel = { 4.0f, 0.0f, 0.0f };
            CORE_ASSERT(root.get<objects::Mover>() != nullptr);
        }

        void addFlag(GameObject& root, const std::string& view, float height, Color color)
        {
            GameObject& looks = startLooks(root);
            const float up = lift(view, height * 0.5f);
            CORE_ASSERT(height > 0.5f);
            addShape(looks, "Pole", Form::CYLINDER, { 0.0f, up, 0.0f }, { 0.09f, height, 0.09f }, STONE);
            addShape(looks, "Flag", Form::BOX, { 0.34f, up + height * 0.5f - 0.24f, 0.0f }, { 0.6f, 0.4f, 0.05f }, color);
        }

        void makeCheckpoint(GameObject& root, const std::string& view)
        {
            addFlag(root, view, 1.5f, STONE);
            root.add<objects::Checkpoint>();
            CORE_ASSERT(!root.getChildren().empty());
        }

        void makeGoal(GameObject& root, const std::string& view)
        {
            addFlag(root, view, 2.6f, GREEN);
            addShape(*root.getChildren().front(), "Top", Form::BALL, { 0.0f, lift(view, 1.3f) + 1.35f, 0.0f }, { 0.22f, 0.22f, 0.22f }, GOLD);
            root.add<objects::Goal>();
            CORE_ASSERT(root.getChildren().size() == 1);
        }
    }

    std::span<const ReadyMade> getReadyMades()
    {
        static const std::array<ReadyMade, 11> ALL = { {
            { "hero", "Hero", "Somebody to play, with some health", "player", makeHero },
            { "coin", "Coin", "Counted when it's picked up", "interactable", makeCoin },
            { "key", "Key", "For a door that needs one", "interactable", makeKey },
            { "heart", "Heart", "Gives back some health", "interactable", makeHeart },
            { "door", "Door", "Opens for whoever comes near, or has the key", "interactable", makeDoor },
            { "enemy", "Enemy", "Walks there and back, and hurts who it touches", "character", makeEnemy },
            { "villager", "Villager", "Says something, and can want something", "character", makeVillager },
            { "spikes", "Spikes", "Hurt whoever touches them", "environment", makeSpikes },
            { "platform", "Platform", "Goes there and back, with whoever stands on it", "environment", makePlatform },
            { "checkpoint", "Checkpoint", "Where the player goes back to from then on", "interactable", makeCheckpoint },
            { "goal", "Goal", "The level is won here", "interactable", makeGoal },
        } };
        CORE_ASSERT(!ALL.empty());
        return ALL;
    }

    const ReadyMade* findReadyMade(std::string_view name)
    {
        const auto isLetter = [](char a, char b) { return std::tolower((unsigned char)a) == std::tolower((unsigned char)b); };
        const std::span<const ReadyMade> all = getReadyMades();
        const auto it = std::find_if(all.begin(), all.end(), [name, &isLetter](const ReadyMade& each) { return std::equal(each.name.begin(), each.name.end(), name.begin(), name.end(), isLetter); });
        CORE_ASSERT(it == all.end() || it->make != nullptr);
        return it != all.end() ? &*it : nullptr;
    }
}
