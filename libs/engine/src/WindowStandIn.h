#pragma once

#include <raylib.h>

// Our addition to raylib, in libs/vendor/raylib/src/rcore_standin.c: part of the window passes for all of it
extern "C"
{
    void ResetWindowStandIn();
    void BeginWindowStandIn(int x, int y, int width, int height, float scale, double frameTime, bool hasKeys, bool hasMouse);
    void PointWindowStandIn(float x, float y, bool isDown);
    void EndWindowStandIn();
    Vector2 GetWindowStandInCorner();
    float GetWindowStandInScale();
    void KeepWindowOpen(); // After all, when the player has asked to close it
}
