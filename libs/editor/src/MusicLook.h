#pragma once

#include <imgui.h>

namespace editor
{
    constexpr ImVec4 PRESSED_COLOR = { 0.20f, 0.42f, 0.74f, 1.0f };

    // Each instrument has a color of its own
    ImU32 getInstrumentColor(int instrument, float strength = 1.0f);

    // One that stays pressed
    [[nodiscard]] bool drawToggle(const char* pLabel, bool isOn, const char* pHelp);
    void drawHelp(const char* pHelp);

    // A slider that says what it's for inside. True while it's changed.
    [[nodiscard]] bool drawSlider(const char* pName, const char* pLabel, float& value, float low, float high, const char* pHelp, bool isPercent = true);
}
