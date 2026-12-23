// Made from lit.vert.hlsl by tools/build_shaders.py; edit that file instead. ced08f7e9905cdbc
uniform mat4 mvp;
uniform mat4 matModel;
uniform mat4 matNormal;
uniform mat4 lightViewProj;

layout(location = 0) in vec3 vertexPosition;
layout(location = 1) in vec2 vertexTexCoord;
layout(location = 2) in vec3 vertexNormal;
layout(location = 3) in vec4 vertexColor;
layout(location = 5) in vec2 vertexTexCoord2;
out vec3 pass_TEXCOORD0;
out vec2 pass_TEXCOORD1;
centroid out vec4 pass_TEXCOORD2;
centroid out vec3 pass_TEXCOORD3;
out vec4 pass_TEXCOORD4;
out vec2 pass_TEXCOORD5;

void main()
{
    vec4 _48 = vec4(vertexPosition, 1.0);
    vec4 _51 = matModel * _48;
    pass_TEXCOORD0 = _51.xyz;
    pass_TEXCOORD1 = vertexTexCoord;
    pass_TEXCOORD2 = vertexColor;
    pass_TEXCOORD3 = normalize((matNormal * vec4(vertexNormal, 0.0)).xyz) * length(vertexNormal);
    pass_TEXCOORD4 = lightViewProj * _51;
    pass_TEXCOORD5 = vertexTexCoord2;
    gl_Position = mvp * _48;
}
