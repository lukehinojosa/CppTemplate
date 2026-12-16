// Made from ui.vert.hlsl by tools/build_shaders.py; edit that file instead. e8acbe17b6efd10e
uniform mat4 mvp;

layout(location = 0) in vec3 vertexPosition;
layout(location = 1) in vec2 vertexTexCoord;
layout(location = 2) in vec3 vertexNormal;
layout(location = 3) in vec4 vertexColor;
out vec2 pass_TEXCOORD0;
out vec3 pass_TEXCOORD1;
out float pass_TEXCOORD2;
out vec4 pass_TEXCOORD3;

void main()
{
    pass_TEXCOORD0 = vertexTexCoord;
    pass_TEXCOORD1 = vertexNormal;
    pass_TEXCOORD2 = vertexPosition.z;
    pass_TEXCOORD3 = vertexColor;
    gl_Position = mvp * vec4(vertexPosition.xy, 0.0, 1.0);
}
