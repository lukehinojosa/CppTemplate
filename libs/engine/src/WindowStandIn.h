#pragma once

#include <raylib.h>

// Our addition to raylib, in libs/vendor/raylib/src/rcore_standin.c: part of the window passes for all of it
extern "C"
{
    void ResetWindowStandIn();
    void BeginWindowStandIn(int x, int y, int width, int height, float scale, double frameTime, bool hasKeys, bool hasMouse);
    // What's done elsewhere, after that
    void FocusWindowStandIn();
    void PointWindowStandIn(float x, float y, float movedX, float movedY, float wheelX, float wheelY);
    [[nodiscard]] bool MoveWindowStandInPointer(float x, float y); // False when it's this computer's own mouse
    void HoldWindowStandInButton(int button);
    void HoldWindowStandInKey(int key, bool isRepeated);
    void TypeIntoWindowStandIn(int letter);
    void EndWindowStandIn();
    Vector2 GetWindowStandInCorner();
    float GetWindowStandInScale();
    void KeepWindowOpen(); // After all, when the player has asked to close it
}
