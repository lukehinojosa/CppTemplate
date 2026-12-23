// Made from raised.vert.hlsl by tools/build_shaders.py; edit that file instead. 85ba46f8dc617399
uniform mat4 mvp;
uniform mat4 matModel;
uniform mat4 matNormal;
uniform mat4 lightViewProj;
uniform mat4 toClip;
uniform vec3 viewPos;
uniform float eyeSide;
uniform vec3 eyeApart;
uniform float eyePad;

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
out vec3 pass_TEXCOORD6;
out vec3 pass_TEXCOORD7;
out vec2 pass_TEXCOORD8;

void main()
{
    vec4 _57 = vec4(vertexPosition, 1.0);
    vec4 _60 = matModel * _57;
    vec3 _61 = _60.xyz;
    vec3 _69 = viewPos + (eyeApart * eyeSide);
    vec3 _88 = _69 - _61;
    vec4 _97 = mvp * _57;
    pass_TEXCOORD0 = _61;
    pass_TEXCOORD1 = vertexTexCoord;
    pass_TEXCOORD2 = vertexColor;
    pass_TEXCOORD3 = normalize((matNormal * vec4(vertexNormal, 0.0)).xyz) * length(vertexNormal);
    pass_TEXCOORD4 = lightViewProj * vec4(_60.xyz, 1.0);
    pass_TEXCOORD5 = vertexTexCoord2;
    pass_TEXCOORD6 = _88;
    pass_TEXCOORD7 = (lightViewProj * vec4(_88, 0.0)).xyz;
    pass_TEXCOORD8 = vec2(_97.w, (toClip * vec4(_69, 1.0)).z);
    gl_Position = _97;
}
