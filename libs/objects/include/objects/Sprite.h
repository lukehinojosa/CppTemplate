#pragma once

#include <string>
#include <vector>

#include <engine/Color.h>
#include <engine/SpritePainter.h>
#include <engine/SpriteSheet.h>

#include "Component.h"

namespace objects
{
    // Shows a picture or a drawing from a file, which stands in the world. However many objects show the same one, it's only
    // read once.
    class Sprite : public Component
    {
    public:
        static constexpr const char* TYPE = "Sprite";

        enum class Origin
        {
            FOOT, // It stands on its object's place, by the lowest thing drawn in it
            MIDDLE
        };

        std::string file; // Such as "assets/hero.aseprite"
        engine::Color tint = engine::WHITE;
        bool isFlipped = false; // Faces the other way
        Origin origin = Origin::FOOT;
        int layer = 0; // Those with higher ones are over the others, whatever their places
        bool isByFoot = false; // Those further down are in front, as when things are seen from above
        bool facesPlayer = false; // Turns about its foot, as if it were round
        bool isLit = false;
        bool castsShadow = true;
        // One of the file's moves, which it does while the game plays, or none to hold still. Whether it goes round is kept
        // with the file.
        std::string move;
        float moveSpeed = 1.0f;

        // As in Model
        void play(const std::string& name, bool isHeld = false);
        const std::string& getPlaying() const { return mPlayer.getPlaying(); }
        [[nodiscard]] bool isFinished() const { return mIsDone; }
        // For a still picture of one, in place of what it does
        void showMove(const std::string& name, float seconds);
        // From the left of what's drawn in it to the right, and from the bottom to the top, in metres before it's stretched. None
        // while there's nothing to show.
        engine::Vector2 getSize();

        // In the order they're drawn, so what's in front comes last
        struct Order
        {
            int layer = 0;
            float away = 0.0f; // The other way round, as is the next
            float foot = 0.0f;

            [[nodiscard]] bool isBefore(const Order& other) const;
        };
        // For someone who looks that way
        Order findOrder(engine::Vector3 forward) const;
        // World does this after everything solid
        void paint(const Drawing& drawing, engine::SpritePainter& painter);

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onPrepare(engine::Loader& loader) override;
        void onUpdate(float dt) override;
        void onLightAround(engine::Lighting& lighting, engine::Vector3 eye) override;
        void onDraw(const Drawing& drawing) override;
        [[nodiscard]] bool findBox(engine::Box& box) override;
        engine::RayHit castRay(const engine::Ray& ray) override;

        std::vector<std::string> listMoves() const;
        // Those in all of them, or only in one
        std::vector<std::string> listMarks(const std::string& only = {}) const;

    private:
        // Null when it can't be shown
        const engine::SpriteSheet* findSheet() const;
        // When it holds still, and which one its size goes by
        int findRest(const engine::SpriteSheet& sheet) const;
        int findFrame(const engine::SpriteSheet& sheet) const;
        // The part of a whole frame that's at its object, counted from the bottom left in pixels
        engine::Vector2 findOrigin(const engine::SpriteSheet& sheet) const;
        // Turned to the player if it's to be
        engine::Matrix findTurned() const;
        engine::Matrix findPlace(const engine::SpriteSheet& sheet) const;
        void animate(const engine::SpriteSheet& sheet, float dt);

        engine::SpritePlayer mPlayer;
        std::string mAsked; // What play() was given last
        std::string mShown;
        float mShownSeconds = 0.0f;
        engine::Vector3 mEye{}; // The player's
        bool mIsHeld = false;
        bool mIsDone = false;
        bool mIsGoing = false;
    };
}
