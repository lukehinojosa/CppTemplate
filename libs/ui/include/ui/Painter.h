#pragma once

#include <array>

#include <core/FixedVector.h>
#include <engine/Draw2D.h>
#include <engine/Font.h>
#include <engine/Shader.h>
#include <engine/TextureHandle.h>

#include "Look.h"
#include "Space.h"
#include "Text.h"

namespace ui
{
    // A picture for a shape to be filled with. With a slice, the corners keep their size while the middle stretches.
    struct Picture
    {
        engine::TextureHandle texture{};
        Rectangle part{}; // In its own pixels; all of it when empty
        float slice = 0.0f; // How far in from each side the corners go, in its own pixels
        float sliceSize = 0.0f; // How large to draw them, in GUI units; as many as slice when it's 0
    };

    struct Box
    {
        Rectangle area{};
        Corners corners{};
        Color from = engine::WHITE;
        Color to = engine::WHITE;
        float angle = 90.0f; // Which way it goes from one colour to the other
    };

    // Draws crisp shapes, pictures and text at any size, in GUI units. A Canvas has its own; make one to draw by hand.
    class Painter
    {
    public:
        // Everything goes between these, in onDraw2D()
        // On the screen edges line up with its pixels, which something in the world has none of
        void begin(float pixelsPerUnit, bool isOnScreen = true);
        void end();

        // Nothing is drawn outside this until it's changed back to EVERYWHERE
        void setClip(const Rectangle& clip) { mClip = clip; }

        void drawBox(const Space& space, const Box& box, const Picture* pPicture = nullptr);
        // Inside the edges
        void drawBorder(const Space& space, const Box& box, float width);
        // As soft as this, spreading as far out as it does in
        void drawShadow(const Space& space, const Box& box, float softness);
        // A band of light across it, from 0 when it's yet to arrive to 1 when it's gone
        void drawSheen(const Space& space, const Box& box, float place, Color color);
        // With a shader of the game's own, whose fragment part includes ui.hlsli. It's given time in seconds, and the
        // size in pixels and scale (pixels for each GUI unit), if it has uniforms by those names.
        void drawWithShader(const Space& space, const Box& box, const Picture* pPicture, engine::Shader& shader, float time);

        // In the middle from top to bottom
        struct TextLook
        {
            Color color = engine::WHITE;
            float extra = 0.0f; // How much fatter the letters are
            Vector2 shift{};
        };
        void drawText(const engine::Font3D& font, const TextSpec& spec, const Space& space, const Rectangle& area, const char* pText,
                      const TextLook& look, float mostWidth = 0.0f);

        // A vertex shader to go with the game's own fragment one
        static const char* getVertexShader();

    private:
        // A shape in pixels, before it's turned
        struct Placed
        {
            Rectangle area{};
            Vector2 turn{ 1.0f, 0.0f };
            Vector2 move{};
            float scale = 1.0f; // Pixels for each GUI unit
        };

        // Where the shape is cut along one side, and where that is in the picture
        struct Cut
        {
            float at = 0.0f;
            float place = 0.0f;
        };
        using Cuts = core::FixedVector<Cut, 6>;

        struct Shape
        {
            Placed placed;
            Cuts across;
            Cuts down;
            std::array<float, 4> radii{}; // In the same order as Corners
            float kind = 0.0f;
            float opacity = 1.0f;
            engine::TextureHandle texture{};
        };

        Placed place(const Space& space, const Rectangle& area) const;
        Shape makeShape(const Space& space, const Box& box, const Picture* pPicture, float room) const;
        static Cuts makeCuts(float low, float high, const Cut& slice, const Cut& ends, float room);
        void emit(const Shape& shape, const Box& box) const;
        void emitCell(const Shape& shape, const Box& box, const std::array<Cut, 2>& across, const std::array<Cut, 2>& down) const;
        // Leaves out whatever is past the clip. False when that's all of it.
        [[nodiscard]] static bool trim(std::array<Cut, 2>& cell, float low, float high);
        void drawLine(const engine::Font3D& font, const TextSpec& spec, const Placed& placed, const TextLine& line, const TextLook& look) const;
        void drawLetter(const engine::Font3D& font, int number, const Placed& placed, Vector2 start, const TextLook& look) const;
        // The clip as a shape sees it, before it's moved. All there is for something turned, which drawCut() clips.
        Rectangle getClip(const Placed& placed) const;
        using Corners4 = std::array<engine::ShaderCorner, 4>;
        void drawCut(const engine::TextureHandle& texture, const Corners4& corners, const Placed& placed) const;

        std::shared_ptr<engine::Shader> mpShader; // All of them have the same one
        Rectangle mClip = EVERYWHERE;
        float mPixels = 1.0f; // For each GUI unit
        bool mIsOnScreen = true;
        bool mIsDrawing = false;
    };
}
