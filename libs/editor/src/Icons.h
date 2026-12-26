#pragma once

#include <string>
#include <string_view>

#include <imgui.h>

namespace objects
{
    class GameObject;
}

namespace editor
{
    // By the first of its components that has one
    const char* getObjectIcon(const objects::GameObject& object);
    // What the player does with looks like that, and all others are alike
    const char* getEventIcon(std::string_view event);

    struct FileIcon
    {
        const char* pIcon = nullptr;
        ImU32 color = 0;
    };

    // By how its name ends
    FileIcon getFileIcon(const std::string& path, bool isFolder);
}
