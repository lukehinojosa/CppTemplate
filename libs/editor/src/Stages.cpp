#include "editor/Stages.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <filesystem>
#include <optional>

#include <core/Assert.h>
#include <engine/Conversions.h>
#include <engine/Storage.h>
#include <engine/TileSheet.h>
#include <objects/Body.h>
#include <objects/Camera.h>
#include <objects/Canvas.h>
#include <objects/Character.h>
#include <objects/Element.h>
#include <objects/Model.h>
#include <objects/Patrol.h>
#include <objects/Sprite.h>
#include <objects/StandIn.h>
#include <objects/Talker.h>
#include <objects/Tiles.h>
#include <objects/Walker.h>
#include <objects/World.h>

#include "Files.h"
#include "editor/Edits.h"

namespace editor
{
    using objects::GameObject;
    using objects::StandIn;
    using objects::Walker;
    using objects::World;

    namespace
    {
        using Role = StandIn::Role;

        struct Usual
        {
            const char* pName;
            const char* pLabel;
            const char* pHelp;
            const char* pFile;
        };

        constexpr std::string_view IN_HEADSET = "vr";
        constexpr std::array<Usual, 7> USUAL = { {
            { "side", "Side", "Seen from the side, as in a platformer", "side.scene" },
            { "top-down", "Top-down", "Seen from above, as in many role-playing games", "top-down.scene" },
            { "2.5d", "2.5D", "A place with depth, seen from one side of it", "2.5d.scene" },
            { "3d", "3D", "Seen from behind whoever is played, who can look around", "3d.scene" },
            { "first-person", "First person", "Seen through the player's eyes. What's small enough is held in a hand.", "first-person.scene" },
            { "vr", "VR", "Standing beside it in a headset, or holding it", "first-person.scene" },
            { "looking", "Just looking", "Only to look at it from every side", "looking.scene" },
        } };

        constexpr std::array<FallWord, 3> FALLS = { { { "floaty", 10.0f }, { "usual", 20.0f }, { "heavy", 35.0f } } };

        [[nodiscard]] bool isAmong(const std::vector<std::string>& all, std::string_view one)
        {
            return std::find(all.begin(), all.end(), one) != all.end();
        }

        std::string lower(std::string_view text)
        {
            std::string small(text);
            std::transform(small.begin(), small.end(), small.begin(), [](char letter) { return (char)std::tolower((unsigned char)letter); });
            CORE_ASSERT(small.size() == text.size());
            return small;
        }

        // What a stage is like, before its stand-in goes
        struct Playing
        {
            objects::SeenFrom seenFrom = objects::SeenFrom::ANYWHERE;
            std::optional<Walker::View> view{}; // None when nobody walks about
            float distance = 0.0f;
        };

        Playing findPlaying(const World& world)
        {
            Playing playing;
            const objects::Character* pCharacter = world.findComponent<objects::Character>();
            const Walker* pWalker = world.findComponent<Walker>();
            if (pCharacter != nullptr)
            {
                playing.seenFrom = pCharacter->seenFrom;
            }
            if (pWalker != nullptr)
            {
                playing.view = pWalker->view;
                playing.distance = pWalker->distance;
            }
            CORE_ASSERT(playing.distance >= 0.0f);
            return playing;
        }

        // As it's called when it's chosen for a file
        std::string findView(const Playing& playing)
        {
            const bool isAlong = playing.view == Walker::View::ALONG || playing.view == Walker::View::STAYS;
            CORE_ASSERT(playing.seenFrom <= objects::SeenFrom::ABOVE);
            return playing.seenFrom == objects::SeenFrom::SIDE ? "side" : playing.seenFrom == objects::SeenFrom::ABOVE ? "top-down" : isAlong ? "2.5d" : "3d";
        }

        GameObject* findPlace(const World& world, Role role)
        {
            const std::vector<GameObject*> all = world.list();
            const auto it = std::find_if(all.begin(), all.end(), [role](const GameObject* pObject) { return pObject->get<StandIn>() != nullptr && pObject->get<StandIn>()->role == role; });
            CORE_ASSERT(it == all.end() || *it != nullptr);
            return it != all.end() ? *it : nullptr;
        }

        // Where its feet are, or the bottom of whatever is seen of it
        engine::Vector3 findGround(const GameObject& place)
        {
            engine::Box box;
            engine::Vector3 ground = place.getWorldPosition();
            const objects::Character* pCharacter = place.get<objects::Character>();
            if (pCharacter == nullptr && place.findBox(box))
            {
                ground.y += box.lowest.y * place.getScale().y;
            }
            CORE_ASSERT(std::isfinite(ground.y));
            return ground;
        }

        constexpr float HELD = 0.6f; // Metres. Anything longer stands in front of the player, or is shown smaller in their hand.
        constexpr float FITS = 0.35f; // As large as that

        // How far it is across the longest way, or nought when that isn't known here
        float findLongest(const std::string& path)
        {
            World world;
            Edits edits;
            edits.setWorld(&world);
            const core::Result<objects::Id> added = edits.addFile(path);
            engine::Box box;
            const GameObject* pAdded = added.isOk() ? edits.find(added.getValue()) : nullptr;
            const bool isSeen = pAdded != nullptr && pAdded->findBox(box);
            const engine::Vector3 size = isSeen ? box.highest - box.lowest : engine::Vector3{};
            CORE_ASSERT(size.x >= 0.0f && size.y >= 0.0f && size.z >= 0.0f);
            return std::max({ size.x, size.y, size.z });
        }

        // How someone who is in a prefab already is seen
        std::optional<objects::SeenFrom> findSomeone(const std::string& path)
        {
            World world;
            const GameObject* pMade = path.ends_with(".prefab") ? world.addPrefab(path) : nullptr;
            const objects::Character* pCharacter = pMade != nullptr ? pMade->get<objects::Character>() : nullptr;
            CORE_ASSERT(pMade == nullptr || !path.empty());
            return pCharacter != nullptr ? std::optional(pCharacter->seenFrom) : std::nullopt;
        }

        // Whether it does something about the player, who has to be someone else then
        [[nodiscard]] bool isMet(const std::string& path)
        {
            World world;
            const GameObject* pMade = path.ends_with(".prefab") ? world.addPrefab(path) : nullptr;
            CORE_ASSERT(pMade == nullptr || !path.empty());
            return pMade != nullptr && (pMade->get<objects::Patrol>() != nullptr || pMade->get<objects::Talker>() != nullptr);
        }

        GameObject* choosePlace(const World& world, const std::string& path, const engine::FileChoices& choices)
        {
            GameObject* pPlayer = findPlace(world, Role::PLAYER);
            GameObject* pThing = findPlace(world, Role::THING);
            GameObject* pHand = findPlace(world, Role::HAND);
            const bool isSomeone = isAmong(choices.kinds, "character") || isAmong(choices.kinds, "player") || choices.body == "walks" || findSomeone(path).has_value();
            const bool isEyes = findPlaying(world).view == Walker::View::EYES; // Who that is can't be seen
            CORE_ASSERT(!path.empty());
            if (pPlayer != nullptr && ((isSomeone && !isEyes && (pThing == nullptr || !isMet(path))) || (pThing == nullptr && pHand == nullptr)))
            {
                return pPlayer;
            }
            const float longest = pHand != nullptr && isAmong(choices.kinds, "interactable") ? findLongest(path) : 0.0f;
            const bool isHeld = !isSomeone && (choices.view == "first-person" || (longest > 0.0f && longest < HELD));
            return pHand != nullptr && (isHeld || pThing == nullptr) ? pHand : pThing;
        }

        // A game's own scripts already have the player move theirs
        [[nodiscard]] bool hasOwnControls(const GameObject& object)
        {
            const auto isOther = [](const std::unique_ptr<objects::Component>& pComponent)
            {
                const objects::ComponentType* pType = objects::findComponentType(pComponent->getType());
                return pType == nullptr || !pType->isUsual;
            };
            CORE_ASSERT(object.getComponents().size() < 1000);
            return std::any_of(object.getComponents().begin(), object.getComponents().end(), isOther);
        }

        void makePlayed(GameObject& object, const Playing& playing, const engine::FileChoices& choices)
        {
            objects::Character& character = object.get<objects::Character>() != nullptr ? *object.get<objects::Character>() : object.add<objects::Character>();
            character.seenFrom = playing.seenFrom;
            Walker* pWalker = object.get<Walker>();
            if (pWalker == nullptr && !hasOwnControls(object))
            {
                pWalker = &object.add<Walker>();
                pWalker->walkSpeed = choices.feel.walkSpeed.value_or(pWalker->walkSpeed);
                pWalker->runSpeed = pWalker->walkSpeed * 2.0f;
            }
            if (pWalker != nullptr && playing.view == Walker::View::BEHIND && object.get<objects::Model>() != nullptr)
            {
                object.setTurn(engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, engine::toRadians(180.0f))); // Models are made facing whoever looks
            }
            if (pWalker != nullptr)
            {
                pWalker->view = playing.view.value_or(pWalker->view);
                pWalker->distance = playing.distance > 0.0f ? playing.distance : pWalker->distance;
            }
            CORE_ASSERT(object.get<objects::Character>() != nullptr);
        }

        void lookAt(const World& world, objects::Id from, const GameObject& to)
        {
            for (const GameObject* pObject : world.list())
            {
                objects::LookRound* pLook = pObject->get<objects::LookRound>();
                if (pLook != nullptr && pLook->around.id == from)
                {
                    pLook->around = to;
                }
            }
            CORE_ASSERT(!to.getId().isNone());
        }

        // On a canvas over the stage, as it's for one
        core::Result<bool> showOnScreen(World& world, Edits& edits, const std::string& path)
        {
            GameObject& screen = world.add("Screen");
            screen.add<objects::Canvas>();
            if (GameObject* pPlace = findPlace(world, Role::THING))
            {
                world.remove(*pPlace);
            }
            const core::Result<objects::Id> added = edits.addFile(path, screen.getId());
            const GameObject* pAdded = added.isOk() ? edits.find(added.getValue()) : nullptr;
            CORE_ASSERT(added.isOk() == (pAdded != nullptr));
            if (objects::Picture* pPicture = pAdded != nullptr ? pAdded->get<objects::Picture>() : nullptr)
            {
                pPicture->anchor = ui::Anchor::MIDDLE;
            }
            return added.isOk() ? core::Result<bool>(true) : core::Result<bool>::failure(added.getError());
        }

        core::Result<bool> holdIn(World& world, Edits& edits, GameObject& hand, const std::string& path)
        {
            for (GameObject* pChild : std::vector<GameObject*>(hand.getChildren().begin(), hand.getChildren().end()))
            {
                world.remove(*pChild);
            }
            const core::Result<objects::Id> added = edits.addFile(path, hand.getId());
            const GameObject* pAdded = added.isOk() ? edits.find(added.getValue()) : nullptr;
            CORE_ASSERT(added.isOk() == (pAdded != nullptr));
            if (objects::Body* pBody = pAdded != nullptr ? pAdded->get<objects::Body>() : nullptr)
            {
                pBody->getObject().remove(*pBody); // It goes where the hand does, through anything
            }
            const float longest = pAdded != nullptr ? findLongest(path) : 0.0f;
            if (longest > HELD)
            {
                const float share = FITS / longest;
                edits.find(added.getValue())->setScale({ share, share, share });
            }
            return added.isOk() ? core::Result<bool>(true) : core::Result<bool>::failure(added.getError());
        }

        // Some of a layer that hasn't been painted, to see its tiles by: something that joins, or else all there are
        void paintSample(objects::Tiles& layer)
        {
            constexpr std::array<std::string_view, 3> SHAPE = { "...##...", "..####..", "########" };
            engine::TileSheet sheet;
            if (!layer.getCells().isEmpty() || !sheet.read(layer.file))
            {
                return;
            }
            const std::vector<engine::TileJoin>& joins = sheet.getChoices().joins;
            const int across = joins.empty() ? sheet.getColumns() : (int)SHAPE.front().size();
            const int down = joins.empty() ? sheet.getRows() : (int)SHAPE.size();
            for (int i = 0; i < across * down; i++)
            {
                const engine::TilePlace place = { i % across, i / across };
                const bool isIn = joins.empty() ? sheet.isDrawn(place) : SHAPE[(std::size_t)place.row][(std::size_t)place.column] == '#';
                isIn ? layer.setTile({ place.column - across / 2, down - 1 - place.row }, joins.empty() ? place.write() : joins.front().name) : void();
            }
            CORE_ASSERT(across > 0 && down > 0);
        }

        core::Result<bool> replace(World& world, Edits& edits, GameObject& place, const std::string& path, const engine::FileChoices& choices)
        {
            using Done = core::Result<bool>;
            const Playing playing = findPlaying(world);
            const bool isPlayer = place.get<StandIn>()->role == Role::PLAYER;
            const engine::Vector3 ground = findGround(place);
            const objects::Id before = place.getId();
            edits.setView(findView(playing), isPlayer ? "walks" : "");
            world.remove(place); // First, as only one of them can be the player
            const core::Result<objects::Id> added = edits.addFile(path, {}, World::AT_END, ground);
            GameObject* pAdded = added.isOk() ? edits.find(added.getValue()) : nullptr;
            if (pAdded == nullptr)
            {
                return Done::failure(added.getError());
            }
            if (isPlayer)
            {
                makePlayed(*pAdded, playing, choices);
            }
            objects::Body* pBody = pAdded->get<objects::Body>();
            objects::Character* pCharacter = pAdded->get<objects::Character>();
            if (!playing.view.has_value()) // There's nothing to stand on where it's only looked at
            {
                Walker* pWalker = pAdded->get<Walker>();
                pWalker != nullptr ? pAdded->remove(*pWalker) : void();
                pCharacter != nullptr ? pAdded->remove(*pCharacter) : void();
                pBody != nullptr ? pAdded->remove(*pBody) : void();
                pBody = nullptr;
                pCharacter = nullptr;
            }
            if (pBody != nullptr)
            {
                pBody->seenFrom = playing.seenFrom;
            }
            if (pCharacter != nullptr)
            {
                pCharacter->seenFrom = playing.seenFrom;
            }
            if (objects::Sprite* pSprite = pAdded->get<objects::Sprite>())
            {
                pSprite->isLit = pSprite->isLit && playing.view.has_value(); // As it was drawn, when it's only looked at
            }
            lookAt(world, before, *pAdded);
            CORE_ASSERT(findPlace(world, isPlayer ? Role::PLAYER : Role::HAND) == nullptr || !isPlayer);
            return true;
        }
    }

    std::vector<StageView> listStages(const std::string& folder, const std::string& projectFolder)
    {
        std::vector<StageView> stages;
        stages.reserve(USUAL.size());
        for (const Usual& usual : USUAL)
        {
            stages.push_back({ .name = usual.pName, .label = usual.pLabel, .help = usual.pHelp, .file = folder + "/" + usual.pFile, .isInHeadset = usual.pName == IN_HEADSET });
        }
        const std::string assets = projectFolder + "/assets";
        const std::vector<std::string> scenes = projectFolder.empty() ? std::vector<std::string>() : findFiles(assets, ".scene");
        stages.reserve(stages.size() + scenes.size());
        for (const std::string& scene : scenes)
        {
            const std::string file = std::string(assets).append("/").append(scene);
            if (readWhole(file).find("\"StandIn\"") != std::string::npos)
            {
                const std::string name = std::filesystem::path(scene).stem().string();
                stages.push_back({ .name = name, .label = name, .help = "Your own, in assets/" + scene, .file = file, .isOwn = true });
            }
        }
        CORE_ASSERT(stages.size() >= USUAL.size());
        return stages;
    }

    const StageView* findStage(std::span<const StageView> stages, std::string_view name)
    {
        const std::string wanted = lower(name);
        const auto it = std::find_if(stages.begin(), stages.end(), [&wanted](const StageView& stage) { return lower(stage.name) == wanted || lower(stage.label) == wanted; });
        CORE_ASSERT(it == stages.end() || !it->file.empty());
        return it != stages.end() ? &*it : nullptr;
    }

    std::string guessStage(const engine::FileChoices& choices, const std::string& path)
    {
        const std::optional<objects::SeenFrom> someone = findSomeone(path);
        if (someone.has_value())
        {
            return *someone == objects::SeenFrom::SIDE ? "side" : *someone == objects::SeenFrom::ABOVE ? "top-down" : "3d";
        }
        constexpr std::array<std::string_view, 5> WALKED = { "side", "top-down", "2.5d", "3d", "first-person" };
        const bool isWalked = std::find(WALKED.begin(), WALKED.end(), choices.view) != WALKED.end();
        CORE_ASSERT(findStage(listStages("stages", ""), "looking") != nullptr);
        return isWalked && !isAmong(choices.kinds, "ui") ? choices.view : "looking";
    }

    core::Result<core::Data> setStage(const core::Data& stage, const std::string& path, const engine::FileChoices& choices)
    {
        using Set = core::Result<core::Data>;
        World world;
        const core::Result<bool> loaded = world.load(stage);
        if (!loaded.isOk() || path.empty())
        {
            return loaded.isOk() ? Set(world.save()) : Set::failure(loaded.getError());
        }
        Edits edits;
        edits.setWorld(&world);
        const std::string problem = edits.findProblem(path);
        const std::optional<Edits::Start> start = path.ends_with(".prefab") ? std::nullopt : makeStart(path);
        const bool isHeard = start.has_value() && start->components.front() == "Sound";
        if (!problem.empty() || isHeard)
        {
            return Set::failure(isHeard ? path + " is a sound, so there's nothing of it to see on a stage" : problem);
        }
        GameObject* pPlace = choosePlace(world, path, choices);
        if (pPlace == nullptr)
        {
            return Set::failure("that scene has no place for it, which is any object with a StandIn");
        }
        const bool isForScreen = start.has_value() && start->components.front() == "Picture";
        const bool isHeld = pPlace->get<StandIn>()->role == Role::HAND;
        const core::Result<bool> done = isForScreen ? showOnScreen(world, edits, path) : isHeld ? holdIn(world, edits, *pPlace, path) : replace(world, edits, *pPlace, path, choices);
        for (const GameObject* pObject : world.list())
        {
            objects::Tiles* pTiles = pObject->get<objects::Tiles>();
            pTiles != nullptr && pTiles->file == path ? paintSample(*pTiles) : void();
        }
        CORE_ASSERT(done.isOk() || !done.getError().empty());
        return done.isOk() ? Set(world.save()) : Set::failure(done.getError());
    }

    Walker* findPlayed(const World& world, const std::string& path)
    {
        Walker* pWalker = world.findComponent<Walker>();
        const objects::Model* pModel = pWalker != nullptr ? pWalker->getObject().get<objects::Model>() : nullptr;
        const objects::Sprite* pSprite = pWalker != nullptr ? pWalker->getObject().get<objects::Sprite>() : nullptr;
        const bool isIt = (pModel != nullptr && pModel->file == path) || (pSprite != nullptr && pSprite->file == path) || (pWalker != nullptr && pWalker->getObject().getPrefab() == path);
        CORE_ASSERT(!path.empty());
        return isIt ? pWalker : nullptr;
    }

    std::span<const FallWord> getFallWords()
    {
        return FALLS;
    }

    const FallWord& findFallWord(float gravity)
    {
        CORE_ASSERT(gravity > 0.0f);
        const auto isNearer = [gravity](const FallWord& a, const FallWord& b) { return std::abs(a.gravity - gravity) < std::abs(b.gravity - gravity); };
        return *std::min_element(FALLS.begin(), FALLS.end(), isNearer);
    }
}
