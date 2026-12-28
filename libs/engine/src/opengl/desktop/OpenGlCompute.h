#pragma once

#include <external/glad.h> // raylib's

// raylib asks for an older OpenGL, but nearly every driver has these all the same
[[nodiscard]] inline bool hasComputeFunctions()
{
    return glDispatchCompute != nullptr && glBindImageTexture != nullptr && glMemoryBarrier != nullptr && glTexStorage2D != nullptr && glDrawArraysIndirect != nullptr;
}

inline constexpr const char* COMPUTE_HEADER = "#version 430\n";
