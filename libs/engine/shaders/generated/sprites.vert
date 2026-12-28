// Made from sprites.vert.hlsl by tools/build_shaders.py; edit that file instead. b965ece7f9836c95
const vec2 _47[6] = vec2[](vec2(-1.0, 1.0), vec2(-1.0), vec2(1.0, -1.0), vec2(-1.0, 1.0), vec2(1.0, -1.0), vec2(1.0));

uniform mat4 mvp;
uniform vec4 eye;

layout(location = 0) in vec4 vertexPosition;
layout(location = 1) in vec4 vertexTexCoord;
layout(location = 2) in vec3 vertexNormal;
layout(location = 3) in vec4 vertexColor;
out vec2 pass_TEXCOORD0;
out vec4 pass_TEXCOORD1;

void main()
{
    pass_TEXCOORD0 = vertexTexCoord.xy + (vertexTexCoord.zw * vec2((_47[uint(gl_VertexID)].x * 0.5) + 0.5, 0.5 - (_47[uint(gl_VertexID)].y * 0.5)));
    pass_TEXCOORD1 = vertexColor;
    gl_Position = mvp * vec4((vertexPosition.xyz + (vertexNormal * _47[uint(gl_VertexID)].x)) + ((cross(normalize(eye.xyz - (vertexPosition.xyz * eye.w)), vertexNormal * inversesqrt(max(dot(vertexNormal, vertexNormal), 9.9999999600419720025001879548654e-13))) * vertexPosition.w) * _47[uint(gl_VertexID)].y), 1.0);
}
