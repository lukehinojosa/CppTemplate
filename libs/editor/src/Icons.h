#pragma once

#include <string>

#include <imgui.h>

namespace objects
{
    class GameObject;
}

namespace editor
{
    // By the first of its components that has one
    const char* getObjectIcon(const objects::GameObject& object);

    struct FileIcon
    {
        const char* pIcon = nullptr;
        ImU32 color = 0;
    };

    // By how its name ends
    FileIcon getFileIcon(const std::string& path, bool isFolder);
}
