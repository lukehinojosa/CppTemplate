#pragma once

#include <cstddef>
#include <memory>
#include <optional>
#include <vector>

#include <core/FixedVector.h>
#include <engine/Headset.h>
#include <ui/Canvas.h>

#include "Component.h"

namespace objects
{
    class Element;

    // Something a canvas in the world can be pointed at with
    struct CanvasAim
    {
        engine::Ray ray;
        float reach = 1.0e6f; // Metres
        bool isDown = false;
        float scroll = 0.0f;
        std::optional<engine::Hand> hand{};
    };

    // What the player does to all the canvases in a frame, and the screen those are on
    struct CanvasFrame
    {
        ui::Input input;
        bool isStarting = false; // Escape or Start was pressed
        engine::Vector2 screen{}; // In pixels
        float scale = 1.0f; // Of those for each GUI unit
        core::FixedVector<CanvasAim, 2> aims{};
        const engine::Headset* pHeadset = nullptr; // Only while it's worn
        engine::Vector3 eye{};
        const engine::InputSystem* pSystem = nullptr; // For telling the game what was used. Null when it isn't the real thing.
    };

    // A flat place in the world to draw on, seen from where it faces
    struct Board
    {
        engine::Vector3 middle{};
        engine::Vector3 right{}; // As long as one GUI unit
        engine::Vector3 up{};
        engine::Vector3 out{}; // As long as 1
    };

    // A menu or on-screen display made of the objects inside it: a Panel, a Text, a Button and so on, each laid out as "Menus"
    // in the README says. How they look is up to the Theme. One in the Global scene is there in all of them.
    class Canvas : public Component
    {
    public:
        static constexpr const char* TYPE = "Canvas";

        enum class Place
        {
            SCREEN, // In a headset, on the panel that floats ahead
            WORLD, // Where its object is, seen from the way that's backwards for it, as a camera would see it
            LEFT_WRIST, // Without a headset, on the screen
            RIGHT_WRIST
        };

        bool isShown = true;
        int order = 0; // Those with more are over the others of their scene
        Place place = Place::SCREEN;
        engine::Vector2 area = { 400.0f, 300.0f }; // In GUI units, when it isn't on the screen
        float width = 1.0f; // Of that, in metres
        bool facesPlayer = false; // Whichever way its object does
        bool isMenu = false; // The keyboard and controllers are for the topmost of these, and nothing under it can be used
        bool pauses = false;
        bool closesWithBack = true;
        bool opensWithStart = false;

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onStop() override;
        Canvas* getCanvas() override { return this; }
        [[nodiscard]] bool isLaidOut() const override { return place != Place::WORLD; }
        [[nodiscard]] bool findBox(engine::Box& box) override;
        // Only its shape, for the editor's line around it. World draws the rest.
        void onDraw(const Drawing& drawing) override;

        // They come and go as the theme says
        void show() { isShown = true; }
        void hide() { isShown = false; }
        // For the editor, where a hidden one is seen while something on it is chosen
        void setLookedAt(bool isLookedAt) { mIsLookedAt = isLookedAt; }
        [[nodiscard]] bool isLookedAt() const { return mIsLookedAt; }
        [[nodiscard]] bool isSeen() const { return isShown || mIsLookedAt; }
        [[nodiscard]] bool isOpenMenu() const { return isMenu && isShown && isInUse(); }

        // For what objects don't cover, such as shaking one: getKit()->play(button.getNumber(), ui::Effect::SHAKE). Null while it
        // hasn't been seen.
        ui::Canvas* getKit() const { return mpKit.get(); }

        // The rest is for World, which goes through all of them; see World::useCanvases()
        [[nodiscard]] bool isOnScreen(bool hasHeadset) const { return place == Place::SCREEN || (place != Place::WORLD && !hasHeadset); }
        // Whether any of it can still be seen
        [[nodiscard]] bool isGone() const { return !isSeen() && (mpKit == nullptr || mpKit->isGone()); }
        // Has what its objects are like by now
        void match();
        // With input for only this one
        void update(const ui::Input& input, float dt, engine::Vector2 screen, float scale);
        // As it would be once everything has arrived, for the editor
        void settle(engine::Vector2 screen, float scale);
        // Has its elements do what was asked of them. The object of the button that was clicked, or null.
        GameObject* tell();
        void draw() const;
        void draw(const Board& board, const engine::View& view) const;
        // Nothing for a wrist that can't be seen
        std::optional<Board> findBoard(engine::Vector3 eye, const engine::Headset* pHeadset) const;
        // Where on it that points, in GUI units, and how far off that is
        struct Hit
        {
            engine::Vector2 spot{};
            float distance = 0.0f;
        };
        std::optional<Hit> findHit(const Board& board, const engine::Ray& ray) const;
        // Whose element is seen at a place in pixels, or null
        GameObject* findSeen(engine::Vector2 pixel) const;
        // The place of one of its elements, in pixels
        std::optional<engine::Rectangle> findArea(const GameObject& object) const;

    private:
        // One of its elements, as it was last time
        struct Part
        {
            Id id;
            Element* pElement = nullptr; // Only for as long as match() takes
            int parent = -1; // Its place in the list, or -1
        };
        std::vector<Part> listParts() const;
        [[nodiscard]] bool isSame(const std::vector<Part>& parts) const;
        void rearrange(const std::vector<Part>& parts);
        // Whether what it was made with is still there
        [[nodiscard]] bool isReady() const;

        std::unique_ptr<ui::Canvas> mpKit;
        const ui::Theme* mpTheme = nullptr;
        int mThemeVersion = -1;
        bool mIsLookedAt = false;
        std::vector<Part> mParts;
    };

    // Which canvases of the Global scene a level wants, for as long as it's played
    class Canvases : public Component
    {
    public:
        static constexpr const char* TYPE = "Canvases";

        std::vector<Reference<Canvas>> shown;
        std::vector<Reference<Canvas>> hidden;

        void visit(Properties& values) override;
        void onStart() override;
        void onStop() override;

    private:
        void change(const std::vector<Reference<Canvas>>& canvases, bool isShown);

        struct Before
        {
            Reference<Canvas> canvas;
            bool isShown = false;
        };
        std::vector<Before> mBefore;
    };
}
