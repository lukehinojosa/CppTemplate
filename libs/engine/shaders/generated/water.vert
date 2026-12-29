// Made from water.vert.hlsl by tools/build_shaders.py; edit that file instead. b1352404b8f8f437
uniform mat4 mvp;
uniform vec3 middle;
uniform float spare;

layout(location = 0) in vec4 vertexPosition;
layout(location = 1) in vec4 vertexTexCoord;
layout(location = 2) in vec3 vertexNormal;
layout(location = 3) in vec4 vertexColor;
out vec4 pass_TEXCOORD0;
out vec3 pass_TEXCOORD1;
out vec4 pass_TEXCOORD2;
out vec4 pass_TEXCOORD3;

void main()
{
    vec4 _51 = mvp * vec4(vertexPosition.xyz, 1.0);
    _51.z = min(_51.z, _51.w);
    pass_TEXCOORD0 = vec4(vertexPosition.xyz + middle, vertexPosition.w);
    pass_TEXCOORD1 = vertexNormal;
    pass_TEXCOORD2 = vertexColor;
    pass_TEXCOORD3 = vertexTexCoord;
    gl_Position = _51;
}
