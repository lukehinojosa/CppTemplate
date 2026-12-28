#pragma once

#include <GLES3/gl31.h>

[[nodiscard]] inline bool hasComputeFunctions()
{
    GLint major = 0;
    GLint minor = 0;
    glGetIntegerv(GL_MAJOR_VERSION, &major);
    glGetIntegerv(GL_MINOR_VERSION, &minor);
    return major > 3 || (major == 3 && minor >= 1);
}

inline constexpr const char* COMPUTE_HEADER = "#version 310 es\nprecision highp float;\nprecision highp int;\nprecision highp sampler2D;\nprecision highp image2D;\n";
