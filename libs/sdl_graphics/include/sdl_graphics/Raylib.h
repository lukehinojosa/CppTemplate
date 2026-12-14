#pragma once

// What raylib's window code calls instead of OpenGL. raylib is written in C, so this has to work there too.
#include <stdbool.h>

struct SDL_Window;

#ifdef __cplusplus
extern "C"
{
#endif

bool SdlGraphicsOpen(struct SDL_Window* pWindow, int samples);
void SdlGraphicsPresent(void);
void SdlGraphicsSetSwapInterval(int interval); // 0 to not wait for the screen, as with SDL_GL_SetSwapInterval

#ifdef __cplusplus
}
#endif

// What raylib looks for in a shader, which rlgl.h only says where it's also built
#define RL_DEFAULT_SHADER_ATTRIB_NAME_POSITION "vertexPosition"
#define RL_DEFAULT_SHADER_ATTRIB_NAME_TEXCOORD "vertexTexCoord"
#define RL_DEFAULT_SHADER_ATTRIB_NAME_TEXCOORD2 "vertexTexCoord2"
#define RL_DEFAULT_SHADER_ATTRIB_NAME_NORMAL "vertexNormal"
#define RL_DEFAULT_SHADER_ATTRIB_NAME_TANGENT "vertexTangent"
#define RL_DEFAULT_SHADER_ATTRIB_NAME_COLOR "vertexColor"
#define RL_DEFAULT_SHADER_ATTRIB_NAME_BONEINDICES "vertexBoneIndices"
#define RL_DEFAULT_SHADER_ATTRIB_NAME_BONEWEIGHTS "vertexBoneWeights"
#define RL_DEFAULT_SHADER_ATTRIB_NAME_INSTANCETRANSFORM "instanceTransform"
#define RL_DEFAULT_SHADER_UNIFORM_NAME_MVP "mvp"
#define RL_DEFAULT_SHADER_UNIFORM_NAME_VIEW "matView"
#define RL_DEFAULT_SHADER_UNIFORM_NAME_PROJECTION "matProjection"
#define RL_DEFAULT_SHADER_UNIFORM_NAME_MODEL "matModel"
#define RL_DEFAULT_SHADER_UNIFORM_NAME_NORMAL "matNormal"
#define RL_DEFAULT_SHADER_UNIFORM_NAME_BONEMATRICES "boneMatrices"
#define RL_DEFAULT_SHADER_UNIFORM_NAME_COLOR "colDiffuse"
#define RL_DEFAULT_SHADER_SAMPLER2D_NAME_TEXTURE0 "texture0"
#define RL_DEFAULT_SHADER_SAMPLER2D_NAME_TEXTURE1 "texture1"
#define RL_DEFAULT_SHADER_SAMPLER2D_NAME_TEXTURE2 "texture2"
