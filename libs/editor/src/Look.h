#pragma once

#include <imgui.h>

namespace editor
{
    // Darker and plainer than the tools inside games, so the game stands out and more fits
    void styleEditor();

    // For what's playing, and for what went wrong
    constexpr ImVec4 PLAYING_COLOR = { 0.35f, 0.62f, 1.0f, 1.0f };
    constexpr ImVec4 PREFAB_COLOR = { 0.50f, 0.72f, 0.98f, 1.0f }; // For what's from a prefab, and differs from it
    constexpr ImVec4 WARNING_COLOR = { 0.98f, 0.77f, 0.28f, 1.0f };
    constexpr ImVec4 HAPPENED_COLOR = { 0.36f, 0.82f, 0.48f, 1.0f }; // Just now, while the game plays
    constexpr ImVec4 FAILURE_COLOR = { 0.98f, 0.42f, 0.38f, 1.0f };
}
