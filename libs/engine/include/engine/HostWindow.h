#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Texture.h"

namespace engine
{
    class GuiWindows;

    // The window of a program that runs games inside itself, such as the editor, with an ImGui of its own that has room
    // for windows docked to one another. Everything in it is drawn with ImGui, between beginFrame() and endFrame(). On a
    // computer those windows can be dragged out of it too, such as onto another monitor.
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
            bool makesVideo = false; // See graphics::makeVideo()
        };

        HostWindow();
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

        // Whether each frame waits for the screen, as it does unless something else says when they start, such as a headset
        void setWaiting(bool isWaiting);

        void beginFrame();
        // If it's given somewhere to put one, with a picture of all that the window shows
        void endFrame(Image* pPicture = nullptr);
        // What a window that was dragged out showed last, by the ID of its ImGui viewport. Nothing for those still inside.
        Image readWindow(unsigned int viewport) const;

        // Files and folders that were dropped on it from other programs since this was last asked
        std::vector<std::string> takeDropped();
        // Shows the computer's own window for choosing files. It goes on meanwhile, and takeChosen() has them afterwards.
        // They're those with one of the endings, such as "png;wav", but it can be told to show all the others too.
        void chooseFiles(const std::string& label, const std::string& endings);
        std::vector<std::string> takeChosen();
        // Opens a file or folder with whatever program the computer has for it
        [[nodiscard]] static bool openOutside(const std::string& path);

        // Hides the mouse and keeps it where it is while it turns a camera or such, so the edge of the screen doesn't stop it.
        // ImGui then sees it stay still.
        void holdMouse(bool isHeld);
        [[nodiscard]] bool isMouseHeld() const { return mIsMouseHeld; }
        // How far it has been moved since the last frame, while it's held
        Vector2 getHeldMovement() const { return mHeldMovement; }

        // Window pixels for each of ImGui's units, which goes by how large Windows has everything
        float getScale() const { return mScale; }
        // Goes up whenever a file that's in use was saved, and once it's been loaded again
        int countReloads() const;
        // Of its corner on the desktop, in ImGui's units, which count from there. Zero until it's open.
        Vector2 getCorner() const;

    private:
        std::unique_ptr<GuiWindows> mpWindows;
        bool mIsOpen = false;
        bool mIsMouseHeld = false;
        bool mIsWaiting = true;
        Vector2 mHeldMovement{};
        float mScale = 1.0f;
    };
}
