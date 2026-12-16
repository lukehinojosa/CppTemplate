// Made from shadow_holes.vert.hlsl by tools/build_shaders.py; edit that file instead. 02fd2edbf2eef59b
uniform mat4 mvp;

layout(location = 0) in vec3 vertexPosition;
layout(location = 1) in vec2 vertexTexCoord;
out vec2 pass_TEXCOORD0;

void main()
{
    pass_TEXCOORD0 = vertexTexCoord;
    gl_Position = mvp * vec4(vertexPosition, 1.0);
}
