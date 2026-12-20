#pragma once

#include <array>
#include <memory>
#include <vector>

#include "Camera.h"
#include "Color.h"
#include "Math.h"
#include "Mesh.h"

namespace engine
{
    class Animator;
    class Font3D;
    class Lighting;
    struct Light;
    class Skeleton;
    struct View;

    struct GizmoStyle
    {
        float seconds = 0.0f; // How long it stays, on top of the frame or fixed step it's asked for in
        bool isOnTop = false; // Seen through everything
        float width = 1.5f; // Of its lines, in pixels
    };

    // Lines and labels in the 3D world for seeing what the game is thinking, such as where a ray went or how big a
    // trigger is. Ask for them from anywhere, in any hook, as Game draws them after the scene. They cost next to nothing
    // while hidden, so they can stay in the code.
    class Gizmos
    {
    public:
        static constexpr std::size_t MOST_LINES = 60000; // Any more are left out
        static constexpr std::size_t MOST_LABELS = 500;

        Gizmos();
        ~Gizmos();
        Gizmos(const Gizmos&) = delete;
        Gizmos& operator=(const Gizmos&) = delete;

        // Hidden at first
        void setShown(bool isShown);
        [[nodiscard]] bool isShown() const { return mIsShown; }

        void line(Vector3 from, Vector3 to, Color color, GizmoStyle style = {});
        void arrow(Vector3 from, Vector3 to, Color color, GizmoStyle style = {});
        // A little star on a spot
        void point(Vector3 place, float size, Color color, GizmoStyle style = {});
        void circle(Vector3 center, Vector3 axis, float radius, Color color, GizmoStyle style = {});
        void sphere(Vector3 center, float radius, Color color, GizmoStyle style = {});
        // From the middle of one round end to the other
        void capsule(Vector3 bottom, Vector3 top, float radius, Color color, GizmoStyle style = {});
        void box(const Box& box, Color color, GizmoStyle style = {});
        // The same box, moved and turned
        void box(const Box& box, const Matrix& transform, Color color, GizmoStyle style = {});
        // Red for x, green for y and blue for z
        void axes(const Matrix& transform, float size, GizmoStyle style = {});
        // Up to 63 letters, facing whoever is looking and the same size however far away
        void label(Vector3 place, const char* pText, Color color, GizmoStyle style = {});

        // What another camera sees, out to a distance
        void view(const Camera3D& camera, float aspect, float distance, Color color, GizmoStyle style = {});
        // Where the lights are and how far they reach, and which way the sun shines past a spot
        void lights(const Lighting& lighting, Vector3 around, GizmoStyle style = {});
        void bones(const Skeleton& skeleton, const Animator& animator, const Matrix& transform, Color color, GizmoStyle style = {});

        std::size_t countLines() const { return mLines.size(); }

        // The rest is for Game. What's asked for in a fixed step stays until the next one, so it doesn't flicker when
        // some frames have none.
        void beginFrame(double seconds);
        // See GameConfig::originReach; Game does this
        void moveOrigin(Vector3 by);
        void beginStep();
        void endSteps() { mIsInStep = false; }
        void draw(const View& view);
        void unload();

    private:
        void outline(const Light& light, GizmoStyle style);

        struct Life
        {
            double until = 0.0;
            bool isFromStep = false;
        };

        struct Line
        {
            Vector3 from{};
            Vector3 to{};
            Color color{};
            float width = 1.0f;
            bool isOnTop = false;
            Life life;
        };

        struct Label
        {
            std::array<char, 64> text{};
            Vector3 place{};
            Color color{};
            bool isOnTop = false;
            Life life;
        };

        Life makeLife(const GizmoStyle& style) const { return { mTime + (double)style.seconds, mIsInStep }; }
        void drawLines(const View& view, bool areOnTop) const;
        void drawLabels(const View& view, bool areOnTop);
        // Keeps only those asked for during steps, or only the rest, that still have time left
        void removeOld(bool isFromStep);
        // An arc from `from` round towards `towards`, both unit length
        void arc(Vector3 center, Vector3 from, Vector3 towards, float radius, float angle, const Line& look);
        Line makeLook(Color color, const GizmoStyle& style) const;
        void add(Vector3 from, Vector3 to, const Line& look);

        std::vector<Line> mLines;
        std::vector<Label> mLabels;
        std::unique_ptr<Font3D> mpFont; // Loaded for the first label
        double mTime = 0.0;
        bool mIsShown = false;
        bool mIsInStep = false;
        bool mIsFull = false; // Only reported once
    };
}
