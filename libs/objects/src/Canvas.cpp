#include "objects/Canvas.h"

#include <algorithm>
#include <cmath>
#include <unordered_map>

#include <core/Assert.h>
#include <engine/Draw3D.h>
#include <engine/Lighting.h>
#include <engine/Mesh.h>
#include <engine/View.h>

#include "objects/Element.h"
#include "objects/World.h"

namespace objects
{
    namespace
    {
        constexpr float LEAST_SIDE = 1.0f; // GUI units
        constexpr float ABOVE_WRIST = 0.05f; // Metres, out of the back of the hand
        constexpr float DOWN_ARM = 0.1f;
        constexpr float NEAREST = 0.05f; // Metres. Any closer needn't be any sharper.
        constexpr float MOST_PIXELS = 16.0f; // For each GUI unit
    }

    void Canvas::visit(Properties& values)
    {
        CORE_ASSERT(place <= Place::RIGHT_WRIST);
        values("shown", isShown, { .help = "To start with" });
        values("order", order, { .help = "Those with more are over the others of their scene" });
        values("place", place, { .help = "On the screen it floats ahead in a headset. A wrist is the screen without one.", .choices = { "screen", "world", "left wrist", "right wrist" } });
        const bool isPlaced = place != Place::SCREEN;
        values("area", area, { .help = "How much room there is on it. The screen has about 1280 across.", .isUsed = isPlaced });
        values("width", width, { .help = "Of all that", .unit = "m", .least = 0.01, .most = 100.0, .isUsed = isPlaced });
        values("facesPlayer", facesPlayer, { .help = "Whichever way its object does, such as for bars over enemies", .isUsed = place == Place::WORLD });
        values("menu", isMenu, { .help = "The keyboard and controllers are for the topmost one, and nothing under it can be used" });
        values("pauses", pauses, { .help = "The level waits while it's open, but not what's Global", .isUsed = isMenu });
        values("closesWithBack", closesWithBack, { .help = "Escape, or a controller's back button", .isUsed = isMenu });
        values("opensWithStart", opensWithStart, { .help = "Escape, or a controller's Start, opens it while no other menu is open", .isUsed = isMenu });
    }

    void Canvas::connect(Events& events)
    {
        events.can("show", [this]() { show(); });
        events.can("hide", [this]() { hide(); });
    }

    void Canvas::onStop()
    {
        if (mpKit != nullptr)
        {
            mpKit->hide(); // As someone may be typing in it
        }
        mpKit.reset();
        mParts.clear();
        CORE_ASSERT(isGone() || isSeen());
    }

    bool Canvas::findBox(engine::Box& box)
    {
        if (place != Place::WORLD)
        {
            return false;
        }
        const float across = width / 2.0f;
        const float up = across * area.y / std::max(area.x, LEAST_SIDE);
        CORE_ASSERT(std::isfinite(up));
        CORE_ASSERT(across >= 0.0f);
        box = { { -across, -up, 0.0f }, { across, up, 0.0f } };
        return true;
    }

    void Canvas::onDraw(const Drawing& drawing)
    {
        engine::Box box;
        if (!drawing.isOutline || !findBox(box))
        {
            return;
        }
        constexpr float THIN = 0.001f; // Metres
        engine::Material material;
        material.pShader = &drawing.lighting.getShader();
        const engine::Vector3 size = box.highest - box.lowest;
        CORE_ASSERT(size.x >= 0.0f && size.y >= 0.0f);
        drawMesh(getWorld().getMesh("box"), engine::makeScale({ size.x, size.y, THIN }) * getObject().getPlace(), material);
    }

    bool Canvas::isReady() const
    {
        return mpKit != nullptr && mpTheme == &getWorld().getTheme();
    }

    std::vector<Canvas::Part> Canvas::listParts() const
    {
        std::vector<Part> parts;
        std::unordered_map<const GameObject*, int> places = { { &getObject(), -1 } }; // Of what each object's children are in
        for (const GameObject* pObject : World::list(getObject()))
        {
            const auto it = pObject != &getObject() ? places.find(pObject->getParent()) : places.end();
            if (it == places.end())
            {
                continue; // The canvas itself, or something on another inside it
            }
            const int parent = it->second;
            Element* pElement = nullptr;
            bool isOther = false;
            for (const std::unique_ptr<Component>& pComponent : pObject->getComponents())
            {
                pElement = pElement == nullptr ? pComponent->getElement() : pElement;
                isOther = isOther || pComponent->getCanvas() != nullptr;
            }
            if (isOther)
            {
                continue;
            }
            places[pObject] = pElement != nullptr ? (int)parts.size() : parent;
            if (pElement != nullptr)
            {
                parts.push_back({ pElement->getId(), pElement, parent });
            }
        }
        CORE_ASSERT(places.size() > parts.size());
        CORE_ASSERT(parts.empty() || parts.front().parent < 0);
        return parts;
    }

    bool Canvas::isSame(const std::vector<Part>& parts) const
    {
        const auto isEqual = [](const Part& one, const Part& other) { return one.id == other.id && one.parent == other.parent; };
        return std::equal(parts.begin(), parts.end(), mParts.begin(), mParts.end(), isEqual);
    }

    void Canvas::rearrange(const std::vector<Part>& parts)
    {
        CORE_ASSERT(mpKit != nullptr);
        std::unordered_map<std::uint64_t, ui::Id> numbers;
        for (std::size_t i = 0; i < mParts.size(); i++)
        {
            numbers[mParts[i].id.value] = (ui::Id)i + 1;
            Object* pGone = getWorld().find(mParts[i].id); // Unless it's one of those below
            Element* pElement = pGone != nullptr ? static_cast<Component*>(pGone)->getElement() : nullptr;
            if (pElement != nullptr)
            {
                pElement->mNumber = ui::ROOT;
            }
        }
        std::vector<ui::Canvas::Spot> spots;
        for (const Part& part : parts)
        {
            const auto it = numbers.find(part.id.value);
            const ui::Id number = it != numbers.end() ? it->second : part.pElement->make(*mpKit);
            spots.push_back({ number, part.parent >= 0 ? spots[(std::size_t)part.parent].id : ui::ROOT });
        }
        mpKit->rearrange(spots);
        for (std::size_t i = 0; i < parts.size(); i++)
        {
            parts[i].pElement->mNumber = (ui::Id)i + 1;
            parts[i].pElement->mIsChanged = parts[i].pElement->mIsChanged || !numbers.contains(parts[i].id.value);
        }
        mParts = parts;
        CORE_ASSERT(mParts.size() == spots.size());
    }

    void Canvas::match()
    {
        ui::Theme& theme = getWorld().getTheme();
        if (mpKit == nullptr || mpTheme != &theme)
        {
            mpKit = std::make_unique<ui::Canvas>(theme);
            mpTheme = &theme;
            mParts.clear();
        }
        const std::vector<Part> parts = listParts();
        if (!isSame(parts))
        {
            rearrange(parts);
        }
        const bool isRestyled = mThemeVersion != theme.getVersion(); // It may have a style now that it hadn't
        mThemeVersion = theme.getVersion();
        for (const Part& part : parts)
        {
            Element& element = *part.pElement;
            CORE_ASSERT(element.mNumber != ui::ROOT);
            if (isRestyled || element.mIsChanged)
            {
                element.apply(*mpKit);
                element.mIsChanged = false;
            }
            const bool hasSomething = element.refresh(*mpKit);
            mpKit->setVisible(element.mNumber, hasSomething && element.isInUse() && element.holds(element.shownWhile));
        }
        if (isSeen() != mpKit->isShown())
        {
            isSeen() ? mpKit->show() : mpKit->hide();
        }
        mpKit->setSounds(getWorld().getServices().pSounds);
        CORE_ASSERT(isReady());
    }

    void Canvas::update(const ui::Input& input, float dt, engine::Vector2 screen, float scale)
    {
        CORE_ASSERT(dt >= 0.0f);
        if (CORE_ASSERT(mpKit != nullptr))
        {
            mpKit->update(input, dt, screen, scale);
        }
    }

    void Canvas::settle(engine::Vector2 screen, float scale)
    {
        CORE_ASSERT(!getWorld().isPlaying());
        match();
        update({}, 1.0f, screen, scale);
    }

    GameObject* Canvas::tell()
    {
        GameObject* pClicked = nullptr;
        CORE_ASSERT(mpKit != nullptr);
        for (const Part& part : mParts)
        {
            Object* pFound = getWorld().find(part.id);
            Element* pElement = pFound != nullptr ? static_cast<Component*>(pFound)->getElement() : nullptr;
            if (pElement == nullptr || pElement->mNumber == ui::ROOT)
            {
                continue;
            }
            pElement->use(*mpKit);
            const bool isButton = mpKit->getKind(pElement->mNumber) == ui::Element::Kind::BUTTON;
            pClicked = isButton && mpKit->isClicked(pElement->mNumber) ? &pElement->getObject() : pClicked;
        }
        CORE_ASSERT(pClicked == nullptr || getObject().holds(*pClicked));
        return pClicked;
    }

    void Canvas::draw() const
    {
        if (isReady())
        {
            mpKit->draw();
        }
    }

    void Canvas::draw(const Board& board, const engine::View& view) const
    {
        const float away = std::max(distance(board.middle, view.position), NEAREST);
        const float seen = std::abs(view.projection.m5) * view.area.height * 0.5f * length(board.up);
        const float pixels = std::clamp(engine::isFlat(view) ? seen : seen / away, 1.0f / MOST_PIXELS, MOST_PIXELS);
        if (!isReady() || !CORE_ASSERT(std::isfinite(pixels)))
        {
            return;
        }
        const engine::Vector3 right = board.right / pixels;
        const engine::Vector3 down = board.up / -pixels;
        const engine::Vector3 corner = board.middle - board.right * (area.x / 2.0f) + board.up * (area.y / 2.0f);
        engine::Matrix toWorld = engine::makeTranslation(corner);
        toWorld.m0 = right.x;
        toWorld.m1 = right.y;
        toWorld.m2 = right.z;
        toWorld.m4 = down.x;
        toWorld.m5 = down.y;
        toWorld.m6 = down.z;
        toWorld.m8 = board.out.x;
        toWorld.m9 = board.out.y;
        toWorld.m10 = board.out.z;
        engine::beginFlat(toWorld);
        mpKit->drawInWorld(pixels);
        engine::endFlat();
        CORE_ASSERT(pixels > 0.0f);
    }

    std::optional<Board> Canvas::findBoard(engine::Vector3 eye, const engine::Headset* pHeadset) const
    {
        const float unit = width / std::max(area.x, LEAST_SIDE);
        CORE_ASSERT(std::isfinite(unit) && unit > 0.0f);
        if (place == Place::WORLD)
        {
            const engine::Matrix& at = getObject().getPlace();
            Board board = { getObject().getWorldPosition(), { at.m0, at.m1, at.m2 }, { at.m4, at.m5, at.m6 }, {} };
            const engine::Vector3 toEye = eye - board.middle;
            const engine::Vector3 across = cross({ 0.0f, 1.0f, 0.0f }, toEye);
            if (facesPlayer && length(across) > 0.0f)
            {
                board.right = normalize(across) * length(board.right);
                board.up = normalize(cross(toEye, across)) * length(board.up);
            }
            board.right = board.right * unit;
            board.up = board.up * unit;
            board.out = normalize(cross(board.right, board.up));
            return board;
        }
        if (pHeadset == nullptr || place == Place::SCREEN)
        {
            return std::nullopt;
        }
        const bool isLeft = place == Place::LEFT_WRIST;
        const engine::HandController& hand = pHeadset->getHand(isLeft ? engine::Hand::LEFT : engine::Hand::RIGHT);
        if (!hand.isTracked)
        {
            return std::nullopt;
        }
        // As a watch is worn. A fist has x across its palm, y towards the elbow and z out past the little finger.
        const float side = isLeft ? -1.0f : 1.0f;
        CORE_ASSERT(isLeft || place == Place::RIGHT_WRIST);
        const auto turn = [&hand](engine::Vector3 way) { return rotate(way, hand.grip.orientation); };
        const engine::Vector3 out = turn({ side, 0.0f, 0.0f });
        const engine::Vector3 arm = turn({ 0.0f, 1.0f, 0.0f });
        return Board{ hand.grip.position + arm * DOWN_ARM + out * ABOVE_WRIST, arm * (side * unit), turn({ 0.0f, 0.0f, 1.0f }) * unit, out };
    }

    std::optional<Canvas::Hit> Canvas::findHit(const Board& board, const engine::Ray& ray) const
    {
        const engine::Vector3 way = normalize(ray.direction);
        const engine::Vector3 from = ray.origin - board.middle;
        const float towards = dot(way, board.out);
        CORE_ASSERT(dot(board.right, board.right) > 0.0f && dot(board.up, board.up) > 0.0f);
        const float above = dot(from, board.out);
        if (towards >= -0.0001f || above <= 0.0f)
        {
            return std::nullopt;
        }
        const float away = -above / towards;
        const engine::Vector3 at = from + way * away;
        const engine::Vector2 spot = { dot(at, board.right) / dot(board.right, board.right) + area.x / 2.0f, area.y / 2.0f - dot(at, board.up) / dot(board.up, board.up) };
        CORE_ASSERT(away >= 0.0f);
        const bool isOn = spot.x >= 0.0f && spot.x <= area.x && spot.y >= 0.0f && spot.y <= area.y;
        return isOn ? std::optional<Hit>({ spot, away }) : std::nullopt;
    }

    GameObject* Canvas::findSeen(engine::Vector2 pixel) const
    {
        const ui::Id number = isReady() ? mpKit->findSeen(pixel) : ui::ROOT;
        CORE_ASSERT(number == ui::ROOT || (std::size_t)number <= mParts.size());
        Object* pFound = number != ui::ROOT ? getWorld().find(mParts[(std::size_t)number - 1].id) : nullptr;
        return pFound != nullptr ? &static_cast<Component*>(pFound)->getObject() : nullptr;
    }

    std::optional<engine::Rectangle> Canvas::findArea(const GameObject& object) const
    {
        for (const std::unique_ptr<Component>& pComponent : object.getComponents())
        {
            const Element* pElement = pComponent->getElement();
            if (pElement != nullptr && pElement->mNumber != ui::ROOT && isReady() && pElement->findCanvas() == this)
            {
                CORE_ASSERT((std::size_t)pElement->mNumber <= mParts.size());
                return mpKit->getSeenArea(pElement->mNumber);
            }
        }
        return std::nullopt;
    }

    void Canvases::visit(Properties& values)
    {
        values("shown", shown, { .help = "Those of the Global scene that are only there in some levels, such as this one" });
        values("hidden", hidden, { .help = "Those of the Global scene that this level is better without" });
        CORE_ASSERT(values.getAll().size() == 2);
    }

    void Canvases::change(const std::vector<Reference<Canvas>>& canvases, bool isShown)
    {
        for (const Reference<Canvas>& canvas : canvases)
        {
            CORE_ASSERT(hasObject());
            if (Canvas* pCanvas = canvas.get(getWorld()))
            {
                mBefore.push_back({ canvas, pCanvas->isShown });
                pCanvas->isShown = isShown;
            }
        }
        CORE_ASSERT(mBefore.size() <= shown.size() + hidden.size());
    }

    void Canvases::onStart()
    {
        mBefore.clear();
        change(shown, true);
        change(hidden, false);
    }

    void Canvases::onStop()
    {
        for (std::size_t i = mBefore.size(); i > 0; i--) // The other way round, as one can be in both
        {
            if (Canvas* pCanvas = mBefore[i - 1].canvas.get(getWorld()))
            {
                pCanvas->isShown = mBefore[i - 1].isShown;
            }
        }
        mBefore.clear();
        CORE_ASSERT(mBefore.empty());
    }
}
