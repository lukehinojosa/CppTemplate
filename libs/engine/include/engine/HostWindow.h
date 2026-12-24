#pragma once

#include <string>

#include "Texture.h"

namespace engine
{
    // The window of a program that runs games inside itself, such as the editor, with an ImGui of its own that has room
    // for windows docked to one another. Everything in it is drawn with ImGui, between beginFrame() and endFrame().
    class HostWindow
    {
    public:
        struct Settings
        {
            std::string title;
            std::string version = "1.0"; // For crash reports
            int width = 1600;
            int height = 900;
            bool isMaximized = true;
        };

        HostWindow() = default;
        ~HostWindow();
        HostWindow(const HostWindow&) = delete;
        HostWindow& operator=(const HostWindow&) = delete;

        [[nodiscard]] bool open(const Settings& settings);
        void close();
        void setTitle(const std::string& title);
        // Whether the player has asked for that
        [[nodiscard]] bool isClosing() const;
        // Forgets that they did, such as to ask them about something first
        void stayOpen();

        void beginFrame();
        // If it's given somewhere to put one, with a picture of all that the window shows
        void endFrame(Image* pPicture = nullptr);

        // Hides the mouse and keeps it where it is while it turns a camera or such, so the edge of the screen doesn't stop it.
        // ImGui then sees it stay still.
        void holdMouse(bool isHeld);
        [[nodiscard]] bool isMouseHeld() const { return mIsMouseHeld; }
        // How far it has been moved since the last frame, while it's held
        Vector2 getHeldMovement() const { return mHeldMovement; }

        // Window pixels for each of ImGui's units, which goes by how large Windows has everything
        float getScale() const { return mScale; }

    private:
        bool mIsOpen = false;
        bool mIsMouseHeld = false;
        Vector2 mHeldMovement{};
        float mScale = 1.0f;
    };
}
