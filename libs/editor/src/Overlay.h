#pragma once

#include <imgui.h>

#include <engine/Mesh.h>

#include "editor/SceneSight.h"

namespace editor
{
    // Lines and signs over a picture of the scene, by places in the world. They're as thick however far off they are, and
    // nothing hides them.
    class Overlay
    {
    public:
        // Draws only inside of the sight's area
        Overlay(ImDrawList& list, const SceneSight& sight);
        ~Overlay();
        Overlay(const Overlay&) = delete;
        Overlay& operator=(const Overlay&) = delete;

        void line(engine::Vector3 from, engine::Vector3 to, ImU32 color, float width = 1.5f);
        // With a point at the end that's this long, in units of the picture
        void arrow(engine::Vector3 from, engine::Vector3 to, ImU32 color, float width, float point);
        // Of the half that's nearer to the eye, or all of it
        void circle(engine::Vector3 middle, engine::Vector3 axis, float radius, ImU32 color, float width = 1.5f, bool isHalf = false);
        void sphere(engine::Vector3 middle, float radius, ImU32 color, float width = 1.5f);
        // Each time around the axis from a way that's one long
        void slice(engine::Vector3 middle, engine::Vector3 axis, engine::Vector3 from, float degrees, float radius, ImU32 color);
        void box(const engine::Box& box, const engine::Matrix& place, ImU32 color, float width = 1.5f);
        void patch(const std::array<engine::Vector3, 4>& corners, ImU32 fill, ImU32 edge);
        void square(engine::Vector3 middle, float size, ImU32 color);

        const SceneSight& getSight() const { return mSight; }
        ImDrawList& getList() { return mList; }

    private:
        ImDrawList& mList;
        const SceneSight& mSight;
    };

    // One picture unit as ImGui has them
    inline ImVec2 toGui(engine::Vector2 spot) { return { spot.x, spot.y }; }
}
