#pragma once

#include <array>
#include <cstddef>
#include <string>
#include <vector>

#include <engine/Shader.h>
#include <engine/TextureHandle.h>

#include "Look.h"
#include "Motion.h"
#include "Painter.h"
#include "Space.h"

namespace ui
{
    // An element's number in its Canvas
    using Id = int;
    constexpr Id ROOT = 0; // The whole screen, which everything else is inside

    // Which way the things in a box go
    enum class Flow
    {
        COLUMN, // One under another, each as wide as the box
        ROW, // Side by side
        STACK // Each where its own anchor says, over those before it
    };

    // Where something in a stack goes, such as anything put straight on the screen
    enum class Anchor
    {
        TOP_LEFT,
        TOP,
        TOP_RIGHT,
        LEFT,
        MIDDLE,
        RIGHT,
        BOTTOM_LEFT,
        BOTTOM,
        BOTTOM_RIGHT,
        FILL // All of it
    };

    struct Range
    {
        float low = 0.0f;
        float high = 1.0f;
        float step = 0.1f;
        int decimals = 0; // To show
        std::string unit{}; // Shown after the number
    };

    // Pictures in one image that make an animation, in rows from the top left
    struct Frames
    {
        int columns = 1;
        int rows = 1;
        int count = 1;
        float perSecond = 10.0f;
    };

    // What can be animated with Canvas::animate()
    enum class Property
    {
        SHIFT_X, // In GUI units, from where it would be
        SHIFT_Y,
        SCALE,
        TURN, // In degrees, clockwise
        OPACITY,
        VALUE // Of a slider or bar
    };

    // One thing on a Canvas, which looks after it. Games change it through that.
    struct Element
    {
        enum class Kind
        {
            BOX,
            TEXT,
            IMAGE,
            BUTTON,
            SLIDER,
            SWITCH,
            PICKER,
            TEXT_BOX,
            BAR
        };

        Kind kind = Kind::BOX;
        Id parent = ROOT;
        int style = 0;
        std::string text;
        std::string sound; // Empty for the theme's

        Flow flow = Flow::COLUMN;
        Anchor anchor = Anchor::TOP_LEFT;
        Vector2 offset{};
        Vector2 size{}; // 0 for as much as it needs
        float share = 0.0f; // Of the room left over in its row or column
        float gap = -1.0f; // Less than 0 for the style's

        Range range;
        float value = 0.0f;
        float shownValue = 0.0f; // Follows the value smoothly
        float trail = 0.0f; // Follows that, slowly
        std::vector<std::string> options;
        std::string valueText; // What a slider shows, or what's in a text box
        std::string hint; // Shown in a text box while it's empty
        std::size_t mostLetters = 0;
        bool isSecret = false;

        engine::TextureHandle texture{};
        float slice = 0.0f;
        float sliceSize = 0.0f;
        Frames frames;
        engine::Shader* pShader = nullptr;

        bool isVisible = true;
        bool isEnabled = true;
        bool isOn = false;
        bool isScrolling = false;
        bool hasOwnIdle = false;
        bool hasOwnMoves = false;
        IdleMotion idle;
        Move enter;
        Move leave;

        float presence = 0.0f; // From gone to arrived
        float delay = 0.0f; // Before it starts arriving
        // How far into each state it is
        float hover = 0.0f;
        float press = 0.0f;
        float off = 0.0f; // Disabled
        float on = 0.0f;
        Pose pose; // Set by the game
        Effect effect = Effect::NONE;
        float effectTime = 0.0f;
        float scroll = 0.0f;
        float wantedScroll = 0.0f;

        // Worked out every frame
        Vector2 textSize{};
        int measuredVersion = -1;
        float measuredWidth = 0.0f;
        Vector2 inside{}; // Room the things in it need
        Vector2 wanted{};
        float shares = 0.0f; // Between the things in it
        int numInside = 0;
        float cursor = 0.0f;
        float perShare = 0.0f;
        Rectangle area{};
        Rectangle clip = EVERYWHERE;
        Space space;
        bool isThere = false; // Takes up room, as it and everything it's in is yet to leave
        bool isLive = false; // Shown and enabled, along with everything it's in
    };
}
