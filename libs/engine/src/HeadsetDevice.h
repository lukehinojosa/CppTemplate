#pragma once

#include <array>
#include <memory>

#include <raylib.h>

#include "engine/Headset.h"

namespace engine
{
    struct HeadsetEye
    {
        RenderTexture2D target{}; // To draw into; only its id and size mean anything
        Rectangle area{}; // This eye's part of it, in pixels from the top left
        int rowsFromTop = 0; // As in View
        Pose pose;
        ViewEdges edges;
    };

    // Everything a headset says about a frame. Poses are in the player's own space.
    struct HeadsetFrame
    {
        bool isShown = false;
        bool wasRecentred = false; // The player's space has moved since the last one
        double seconds = 0.0; // Since the last one
        double shortest = 0.0; // How long the screens show each picture for
        double lead = 0.0; // From when the frame began until it's seen, give or take a steady amount
        int screens = 1; // How many pictures they show for each of our frames, the rest being made by the headset
        double ownSeconds = 0.0; // What the headset's software needs of the graphics card for each picture, or 0 when it doesn't say
        double gpuSeconds = 0.0; // What the graphics card has needed lately, or 0 when there's nothing new to say
        Pose head;
        std::array<HeadsetEye, Headset::NUM_EYES> eyes{};
        bool areEyesTogether = false; // In one target, to be drawn at once
        std::array<HandController, Headset::NUM_HANDS> hands{};
    };

    // What the engine asks of a kind of headset. The calls come in this order each frame, and all but start() may be
    // made when there's nothing to do. makeHeadsetDevice() is in one file per kind, and only one is built.
    class HeadsetDevice
    {
    public:
        HeadsetDevice() = default;
        virtual ~HeadsetDevice() = default;
        HeadsetDevice(const HeadsetDevice&) = delete;
        HeadsetDevice& operator=(const HeadsetDevice&) = delete;

        // The frame rate is a wish, which some kinds leave to their own software; 0 for none
        [[nodiscard]] virtual bool start(HeadsetOrigin origin, float frameRate) = 0;
        // False once the headset has gone for good and should be let go of
        [[nodiscard]] virtual bool isAlive() const = 0;
        [[nodiscard]] virtual bool isPacing() const = 0;

        // For kinds that let the game choose: the lowest rate from this one up, or 0 if there's none
        [[nodiscard]] virtual float findFrameRate(float) const { return 0.0f; }
        virtual void askForFrameRate(float) {}

        // For kinds that can make every other frame by themselves, from the next openEyes()
        virtual void setFillsFrames(bool) {}
        [[nodiscard]] virtual bool canFillFrames() const { return false; }

        // How many times the usual resolution it can be drawn at each way
        [[nodiscard]] virtual float getSharpest() const { return 1.0f; }

        virtual void beginFrame(HeadsetFrame& frame) = 0;
        // Somewhere to draw the menus' panel by itself, where the headset can then show it at its screens' full
        // sharpness. Comes before openEyes(). False when it has to be drawn along with the world.
        [[nodiscard]] virtual bool openPanel(int, int, PanelTarget&) { return false; }
        // In the player's own space. The eyes' pictures need a hole there for it to show through.
        virtual void placePanel(const PanelDrawn&) {}

        // For kinds that can say where the eyes are before there's something to draw them into, which openEyes() then keeps
        // to. Each area is the size the headset asks for. False when it can't.
        [[nodiscard]] virtual bool findEyes(HeadsetFrame&) { return false; }

        // Reads where the eyes are as late as possible, and gets something to draw them into
        [[nodiscard]] virtual bool openEyes(HeadsetFrame& frame, const EyeDetail& detail) = 0;
        // The eyes' pictures, or empty ones if they can't be shown anywhere else. The space is where the player's own was in
        // the world for this frame.
        virtual EyePictures closeEyes(const PlayerSpace& space) = 0;
        virtual void endFrame() = 0;
        virtual void rumble(Hand hand, float strength, float seconds) = 0;
    };

    [[nodiscard]] bool hasHeadsetDevice();
    // Null when this build has no VR
    [[nodiscard]] std::unique_ptr<HeadsetDevice> makeHeadsetDevice();

    // Comes before the window opens, when the game means to start in VR
    void prepareForHeadset();
}
