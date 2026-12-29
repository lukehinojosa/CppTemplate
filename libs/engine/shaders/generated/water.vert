// Made from water.vert.hlsl by tools/build_shaders.py; edit that file instead. aafab66494884f67
uniform mat4 mvp;
uniform vec3 middle;
uniform float spare;

layout(location = 0) in vec4 vertexPosition;
layout(location = 2) in vec3 vertexNormal;
layout(location = 3) in vec4 vertexColor;
out vec4 pass_TEXCOORD0;
out vec3 pass_TEXCOORD1;
out vec4 pass_TEXCOORD2;

void main()
{
    vec4 _48 = mvp * vec4(vertexPosition.xyz, 1.0);
    _48.z = min(_48.z, _48.w);
    pass_TEXCOORD0 = vec4(vertexPosition.xyz + middle, vertexPosition.w);
    pass_TEXCOORD1 = vertexNormal;
    pass_TEXCOORD2 = vertexColor;
    gl_Position = _48;
}
