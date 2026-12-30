#pragma once

#include <string>

#include <engine/HostedGame.h>
#include <engine/Math.h>

#include "editor/Window.h"

struct ImVec2;

namespace objects
{
    class GameObject;
}

namespace editor
{
    class Player;

    // Shows the game as the player will see it, and passes on what's done over it
    class GameWindow : public Window
    {
    public:
        GameWindow();

        void onDraw() override;
        void onCommands(Commands& commands) override;
        void onSave(core::Data& data) const override;
        void onLoad(const core::Data& data) override;

        // Where it was the last time it was drawn, and what's for the game right now
        const engine::GameArea& getArea() const { return mArea; }
        // What it's to be shown on elsewhere, such as a phone, decides how large its picture is. Nought for only this window.
        void setAskedSize(int width, int height);
        // What's pressed goes to the game from now on
        void takeInput();
        // It no longer does, and a locked mouse is let go of, until the game is clicked
        void releaseInput();
        // Before each frame, as it isn't drawn while another tab covers it
        void forgetInput();

    private:
        void drawBar(Player& player);
        void drawShapeChoice();
        void drawEyeChoice(const Player& player);
        std::string describeNothing(const Player& player); // In place of a picture
        void drawPicture(const Player& player);
        // Instead of a picture while there's no game: what's being waited for, or the projects to choose from
        void drawChoices();
        // Goes back and forth through what a held game did
        void useStrip(const Player& player, const ImVec2& from, const ImVec2& to);
        // Before it plays, what's on canvases can be chosen and dragged
        void useCanvases(const ImVec2& from, const ImVec2& to);
        void dragElement(const objects::GameObject& chosen, engine::Vector2 by);
        void addEyeCommands(Commands& commands);
        void drawFacts(const Player& player, const ImVec2& corner) const;
        // How large the game's picture is in a space of this many pixels
        void fitPicture(float width, float height);

        engine::GameArea mArea;
        int mShape = 0; // Of those in the .cpp
        int mAskedWidth = 0;
        int mAskedHeight = 0;
        bool mShowsFacts = false;
        bool mIsReleased = true;
    };
}
