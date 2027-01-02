#pragma once

#include <engine/Camera.h>
#include <engine/Color.h>
#include <engine/ScreenLook.h>
#include <engine/Texture.h>
#include <engine/WatchedFiles.h>

#include "Component.h"
#include "Reference.h"

namespace engine
{
    class Nooks;
}

namespace objects
{
    // Where the player sees from: where its object is, facing where that faces. With several, the first that's in use counts.
    // It also has how the picture looks, one effect at a time. Those don't count in a headset, nor with
    // engine::Quality::hasScreenEffects off. A CameraShader beside it changes the picture in a way of the game's own.
    class Camera : public Component
    {
    public:
        static constexpr const char* TYPE = "Camera";
        static constexpr const char* HELP = "Where the player sees from, and how the picture looks";

        bool isFlat = false; // Nothing looks smaller further off, as in 2D games. It also sees what's behind it then.
        float height = 10.0f; // How much of the world it sees when it's flat, from top to bottom
        engine::Color background = { 58, 68, 92, 255 }; // Behind everything when it's flat, as there's no sky then
        float fieldOfView = 0.0f; // Degrees from top to bottom, or 0 for what the player chose

        // Each effect is a switch with what it goes by, in the terms of engine::ScreenLook
        float exposure = 1.0f;
        bool hasAutoExposure = false;
        engine::Adapting adapting = { .seconds = 1.0f };
        engine::ToneMapping tone = engine::ToneMapping::NEUTRAL;
        bool hasBloom = true;
        float bloom = 0.35f;
        float bloomFrom = 0.9f;
        bool hasDarkCorners = true;
        float darkCornersReach = 1.2f; // Metres

        bool hasColors = false;
        float contrast = 1.0f;
        float saturation = 1.0f;
        float warmth = 0.0f;
        engine::Color tint = engine::WHITE;
        std::string colorTable; // The path of a file for engine::readColorTable()
        float colorTableAmount = 1.0f;

        bool hasFocus = false;
        Reference<GameObject> focusOn; // In place of a distance
        engine::Focus focus = { .blur = 0.4f };
        bool hasMotionBlur = false;
        float motionBlur = 0.5f;
        float motionBlurFrom = 3.0f; // Metres
        bool hasVignette = false;
        float vignette = 0.5f;
        bool hasFringes = false;
        float fringes = 0.4f;
        bool hasBend = false;
        float bend = 0.3f;
        bool hasWaterOnLens = true; // For a few seconds after it comes out of Water

        bool hasSharpening = false;
        float sharpening = 0.5f;
        bool hasGrain = false;
        float grain = 0.3f;
        bool hasLines = false;
        engine::DrawnLines lines = { .width = 2.0f };
        bool hasPixels = false;
        float pixelSize = 4.0f;
        bool hasFewColors = false;
        int colorSteps = 8;

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onStart() override;
        void onUpdate(float dt) override;
        // Puts the game's there
        void aim(engine::Camera3D& camera) const;
        // Puts its object where that one is, such as for a script that follows someone
        void follow(const engine::Camera3D& camera) const;

        // Whether any effect goes by how far off things are
        [[nodiscard]] bool needsDistances() const;
        // Whether some effect goes on changing a picture that's standing still
        [[nodiscard]] bool isMoving() const;
        // How the picture is to look now. The distances are for that view, from the lighting that draws it.
        engine::ScreenLook makeLook(const engine::Nooks* pDistances);

        // Its effects by the names they have in scenes, such as "vignette"
        std::vector<std::string> listEffects();
        void setEffect(const std::string& name, bool isOn);

    private:
        void listLight(Properties& values);
        void listColors(Properties& values);
        void listLens(Properties& values);
        void listFinish(Properties& values);
        const engine::TextureHandle& getColorTable();

        // Whether water still runs down the lens, or dries on it
        [[nodiscard]] bool isWet() const;

        bool mIsUnder = false; // Water
        float mUnderFor = 0.0f; // Seconds
        float mSinceWater = -1.0f; // Seconds since it came out, or below 0 for never
        float mWaterShows = 0.0f; // On the lens, from 0 to 1
        engine::Texture mTable;
        std::string mTableFile; // What that's from
        engine::WatchedFiles mTableWatched;
    };
}
