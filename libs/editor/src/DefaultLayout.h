#pragma once

struct ImVec2;

namespace editor
{
    // Puts the editor's own windows where they are at first: what's in the scene on the left, the scene above the game in
    // the middle, then columns for the project's files, the console and the inspector
    void arrangeWindows(unsigned int dockSpace, const ImVec2& size);
}
