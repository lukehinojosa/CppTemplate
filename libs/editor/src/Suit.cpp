#include "Suit.h"

#include <algorithm>
#include <vector>

#include <core/Assert.h>
#include <engine/Skeleton.h>
#include <engine/Tools.h>
#include <objects/Body.h>
#include <objects/Character.h>
#include <objects/ComputeShader.h>
#include <objects/Model.h>
#include <objects/Shape.h>
#include <objects/Sprite.h>
#include <objects/Walker.h>
#include <objects/World.h>

#include "editor/FileGuess.h"

namespace editor
{
    using objects::GameObject;

    bool findStandingBox(const GameObject& object, engine::Box& box)
    {
        const objects::Model* pModel = object.get<objects::Model>();
        CORE_ASSERT(!object.getId().isNone());
        return pModel != nullptr ? pModel->findRestingBox(box) : object.findBox(box);
    }

    void suitPicture(const GameObject& object, objects::Component& added, const std::string& view)
    {
        CORE_ASSERT(&added.getObject() == &object);
        if (object.get<objects::Sprite>() != nullptr)
        {
            suitView(added, view);
        }
    }

    void suitView(objects::Component& added, const std::string& view)
    {
        constexpr float HELD = 0.95f; // By the floor, which nothing else does from above
        if (view == "2.5d" || view == "3d" || view == "first-person") // Those stand in a place with depth
        {
            return;
        }
        const objects::SeenFrom seenFrom = view == "top-down" ? objects::SeenFrom::ABOVE : objects::SeenFrom::SIDE;
        CORE_ASSERT(!added.getId().isNone());
        if (objects::Body* pBody = added.as<objects::Body>())
        {
            pBody->seenFrom = seenFrom;
            pBody->drag = seenFrom == objects::SeenFrom::ABOVE ? HELD : pBody->drag;
            pBody->spinDrag = seenFrom == objects::SeenFrom::ABOVE ? HELD : pBody->spinDrag;
        }
        if (objects::Character* pCharacter = added.as<objects::Character>())
        {
            pCharacter->seenFrom = seenFrom;
        }
    }

    void suitAdded(const GameObject& object, objects::Component& added)
    {
        const objects::Sprite* pSprite = object.get<objects::Sprite>();
        CORE_ASSERT(&added.getObject() == &object);
        const objects::Shape* pShape = object.get<objects::Shape>();
        objects::Body* pBody = pShape != nullptr ? added.as<objects::Body>() : nullptr;
        if (pBody != nullptr && (pShape->form == objects::Shape::Form::RAMP || pShape->form == objects::Shape::Form::STAIRS)) // Or nobody could walk up it
        {
            pBody->form = pShape->form == objects::Shape::Form::RAMP ? objects::Body::Form::RAMP : objects::Body::Form::STAIRS;
        }
        if (pBody != nullptr && pShape->form == objects::Shape::Form::ROCK)
        {
            pBody->form = objects::Body::Form::ROCK;
        }
        if (pSprite != nullptr)
        {
            suitPicture(object, added, pSprite->file.empty() ? std::string() : engine::FileChoices::read(pSprite->file).view);
        }
    }

    void setUp(objects::Sprite& sprite, const engine::FileChoices& choices)
    {
        const engine::SpriteSheet* pSheet = sprite.getObject().getWorld().getSheet(sprite.file);
        CORE_ASSERT(!sprite.file.empty());
        sprite.isByFoot = choices.view == "top-down";
        sprite.facesPlayer = choices.view == "2.5d" || choices.view == "3d";
        sprite.isLit = sprite.facesPlayer;
        sprite.move = pSheet != nullptr ? guessMove(*pSheet) : std::string();
        CORE_ASSERT(pSheet != nullptr || sprite.move.empty());
    }

    void setUp(objects::Model& model)
    {
        const engine::Model* pModel = engine::isWindowOpen() ? model.getObject().getWorld().getModel(model.file) : nullptr;
        CORE_ASSERT(!model.file.empty());
        model.move = pModel != nullptr ? guessMove(pModel->getSkeleton()) : std::string();
    }

    void setUp(objects::ComputeShader& shader)
    {
        GameObject& object = shader.getObject();
        CORE_ASSERT(!shader.file.empty());
        shader.suit();
        if (shader.getKind() == engine::SceneShader::Kind::PICTURE && object.get<objects::Shape>() == nullptr)
        {
            objects::Shape& shape = object.add<objects::Shape>();
            shape.form = objects::Shape::Form::PLANE;
            object.setScale({ 2.0f, 1.0f, 2.0f });
        }
        CORE_ASSERT(shader.getKind() != engine::SceneShader::Kind::PICTURE || object.get<objects::Shape>() != nullptr);
    }

    void addBody(GameObject& object, const engine::FileChoices& choices)
    {
        const std::string& body = choices.body;
        CORE_ASSERT(!object.getComponents().empty());
        if (body == "still" || body == "moves")
        {
            objects::Body& added = object.add<objects::Body>();
            added.kind = body == "still" ? objects::Body::Kind::STILL : objects::Body::Kind::MOVES;
            suitPicture(object, added, choices.view);
            return;
        }
        if (body != "walks")
        {
            return;
        }
        objects::Character& walker = object.add<objects::Character>();
        suitPicture(object, walker, choices.view);
        walker.jumpHeight = choices.feel.jumpHeight.value_or(walker.jumpHeight);
        walker.gravity = choices.feel.gravity.value_or(walker.gravity);
        fitWalker(walker);
    }

    void fitWalker(objects::Character& walker)
    {
        engine::Box box;
        const GameObject& object = walker.getObject();
        if (findStandingBox(object, box) && box.highest.y > 0.1f)
        {
            const bool isDrawn = object.get<objects::Sprite>() != nullptr;
            const float wide = box.highest.x - box.lowest.x;
            const float across = isDrawn ? wide * 0.4f : std::min(wide, box.highest.z - box.lowest.z) * 0.5f; // Drawings have arms and hats that stick out
            walker.height = box.highest.y;
            walker.radius = std::clamp(across, walker.height * 0.1f, walker.height * 0.45f);
            walker.stepHeight = std::min(walker.stepHeight, walker.height * 0.25f);
        }
        CORE_ASSERT(walker.radius * 2.0f <= walker.height);
    }

    void addPlayer(GameObject& object, const engine::FileChoices& choices)
    {
        const bool isPlayer = std::find(choices.kinds.begin(), choices.kinds.end(), "player") != choices.kinds.end();
        const std::vector<GameObject*> all = object.getWorld().list();
        CORE_ASSERT(!all.empty());
        if (!isPlayer || object.get<objects::Character>() == nullptr || std::any_of(all.begin(), all.end(), [](const GameObject* pObject) { return pObject->get<objects::Walker>() != nullptr; }))
        {
            return;
        }
        objects::Walker& walker = object.add<objects::Walker>();
        setUp(walker, choices.view);
        walker.walkSpeed = choices.feel.walkSpeed.value_or(walker.walkSpeed);
        walker.runSpeed = walker.walkSpeed * 2.0f;
        CORE_ASSERT(walker.runSpeed >= walker.walkSpeed);
    }

    void setUp(objects::Walker& walker, const std::string& view)
    {
        using View = objects::Walker::View;
        walker.view = view == "3d" ? View::BEHIND : view == "first-person" ? View::EYES : View::ALONG;
        CORE_ASSERT(!walker.getId().isNone());
    }
}
