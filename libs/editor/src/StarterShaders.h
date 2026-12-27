#pragma once

#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace editor
{
    // A shader for a camera to begin with, already converted, so that using or trying one takes no tools
    struct StarterShader
    {
        std::string_view name;
        const char* pHelp = nullptr;
        std::span<const unsigned char> source;
        std::span<const unsigned char> forOpenGL;
        std::span<const unsigned char> forOthers;
    };

    // The first one leaves the picture as it is
    std::span<const StarterShader> listStarterShaders();
    // Null when there's none by that name
    const StarterShader* findStarterShader(std::string_view name);

    // A file that belongs to a project, and what's in it
    struct NewFile
    {
        std::string path;
        std::string text;
    };

    // The shader and what was converted of it, for a path such as assets/shaders/waves.frag.hlsl
    std::vector<NewFile> writeStarter(const StarterShader& starter, const std::string& path);
}
