#include <algorithm>
#include <cmath>

#include <raylib.h>

#include <emscripten/emscripten.h>

#include <core/Assert.h>

#include "../HeadsetDevice.h"
#include "../Platform.h"

// What WebXr.js fills in, as plain numbers so it can write them straight into memory
namespace
{
    struct WebPose
    {
        float position[3];
        float orientation[4];
    };

    struct WebHand
    {
        float isTracked;
        WebPose grip;
        WebPose aim;
        float trigger;
        float squeeze;
        float stick[2];
        float lowerButton;
        float upperButton;
        float stickButton;
    };

    struct WebEye
    {
        WebPose pose;
        float edges[4]; // Left, right, down, up
        float area[4];
    };

    struct WebTimes
    {
        float seconds;
        float shortest;
        float wasRecentred;
    };

    template <typename T>
    constexpr int FLOATS_IN = (int)(sizeof(T) / sizeof(float));
    static_assert(FLOATS_IN<WebHand> == 22 && FLOATS_IN<WebEye> == 15 && FLOATS_IN<WebTimes> == 3, "WebXr.js counts on these");
}

extern "C"
{
    void webXrPrepare();
    int webXrStart(int isStanding, float frameRate);
    void webXrStop();
    int webXrIsRefused();
    int webXrIsRunning();
    float webXrFindFrameRate(float atLeast);
    void webXrAskForFrameRate(float rate);
    int webXrBeginFrame(WebTimes* pTimes, WebPose* pHead, WebHand* pHands, int handSize);
    int webXrOpenEyes(WebEye* pEyes, int eyeSize, float* pSize, float highest, float scale, int samples);
    void webXrRumble(int hand, float strength, float milliseconds);

    // Called from there each time the headset wants a frame
    EMSCRIPTEN_KEEPALIVE void webXrRunFrame()
    {
        engine::platform::runFrame();
    }
}

namespace engine
{
    namespace
    {
        constexpr float PRESSED = 0.5f;

        Pose toPose(const WebPose& pose)
        {
            CORE_ASSERT(std::isfinite(pose.position[0]));
            CORE_ASSERT(std::isfinite(pose.orientation[3]));
            return { { pose.position[0], pose.position[1], pose.position[2] },
                     { pose.orientation[0], pose.orientation[1], pose.orientation[2], pose.orientation[3] } };
        }

        HandController toController(const WebHand& hand, Hand side)
        {
            HandController controller;
            controller.isTracked = hand.isTracked > PRESSED;
            if (!controller.isTracked)
            {
                return controller;
            }
            controller.grip = toPose(hand.grip);
            controller.aim = toPose(hand.aim);
            controller.trigger = std::clamp(hand.trigger, 0.0f, 1.0f);
            controller.squeeze = std::clamp(hand.squeeze, 0.0f, 1.0f);
            controller.stick = { std::clamp(hand.stick[0], -1.0f, 1.0f), std::clamp(hand.stick[1], -1.0f, 1.0f) };
            controller.lowerButton = hand.lowerButton > PRESSED;
            controller.upperButton = hand.upperButton > PRESSED;
            controller.stickButton = hand.stickButton > PRESSED;
            // Browsers keep the menu button for themselves, so pressing the left stick stands in for it
            controller.menuButton = side == Hand::LEFT && controller.stickButton;
            return controller;
        }

        // A headset the browser is running in or streaming to. Until the player presses "Enter VR" on the page, the game
        // runs in the page as usual.
        class WebXrHeadset : public HeadsetDevice
        {
        public:
            ~WebXrHeadset() override { webXrStop(); }
            WebXrHeadset() = default;
            WebXrHeadset(const WebXrHeadset&) = delete;
            WebXrHeadset& operator=(const WebXrHeadset&) = delete;

            [[nodiscard]] bool start(HeadsetOrigin origin, float frameRate) override
            {
                CORE_ASSERT(frameRate >= 0.0f);
                const bool isThere = webXrStart(origin == HeadsetOrigin::STANDING ? 1 : 0, frameRate) != 0;
                if (!isThere)
                {
                    TraceLog(LOG_INFO, "HEADSET: this browser has no VR, or the page isn't on https or localhost");
                }
                return isThere;
            }

            [[nodiscard]] bool isAlive() const override { return webXrIsRefused() == 0; }
            [[nodiscard]] bool isPacing() const override { return webXrIsRunning() != 0; }

            [[nodiscard]] float findFrameRate(float atLeast) const override { return webXrFindFrameRate(atLeast); }
            void askForFrameRate(float rate) override { webXrAskForFrameRate(rate); }

            void beginFrame(HeadsetFrame& frame) override
            {
                WebTimes times{};
                WebPose head{};
                std::array<WebHand, Headset::NUM_HANDS> hands{};
                frame.hands = {};
                frame.isShown = webXrBeginFrame(&times, &head, hands.data(), FLOATS_IN<WebHand>) != 0;
                frame.seconds = (double)times.seconds;
                frame.shortest = (double)times.shortest;
                frame.wasRecentred = times.wasRecentred > PRESSED;
                CORE_ASSERT(frame.seconds >= 0.0);
                CORE_ASSERT(!frame.isShown || isPacing());
                if (!frame.isShown)
                {
                    return;
                }
                frame.head = toPose(head);
                for (std::size_t i = 0; i < hands.size(); i++)
                {
                    frame.hands[i] = toController(hands[i], (Hand)i);
                }
            }

            [[nodiscard]] bool openEyes(HeadsetFrame& frame, const EyeDetail& detail) override
            {
                CORE_ASSERT(frame.isShown);
                CORE_ASSERT(detail.scale > 0.0f && detail.scale <= detail.highest);
                std::array<WebEye, Headset::NUM_EYES> eyes{};
                std::array<float, 2> size{};
                const int framebuffer =
                    webXrOpenEyes(eyes.data(), FLOATS_IN<WebEye>, size.data(), detail.highest, detail.scale, detail.samples);
                if (framebuffer < 0)
                {
                    return false;
                }
                for (std::size_t i = 0; i < eyes.size(); i++)
                {
                    const WebEye& eye = eyes[i];
                    RenderTexture2D target{};
                    target.id = (unsigned int)framebuffer;
                    target.texture.width = (int)size[0];
                    target.texture.height = (int)size[1];
                    frame.eyes[i].target = target;
                    frame.eyes[i].area = { eye.area[0], eye.area[1], eye.area[2], eye.area[3] };
                    frame.eyes[i].pose = toPose(eye.pose);
                    frame.eyes[i].edges = { eye.edges[0], eye.edges[1], eye.edges[2], eye.edges[3] };
                }
                return true;
            }

            // The browser takes the picture by itself, and won't let us copy it into the page
            EyePictures closeEyes(const PlayerSpace&) override { return {}; }
            void endFrame() override {}

            void rumble(Hand hand, float strength, float seconds) override { webXrRumble((int)hand, strength, seconds * 1000.0f); }
        };
    }

    bool hasHeadsetDevice()
    {
        return true;
    }

    std::unique_ptr<HeadsetDevice> makeHeadsetDevice()
    {
        return std::make_unique<WebXrHeadset>();
    }

    void prepareForHeadset()
    {
        webXrPrepare();
    }
}
