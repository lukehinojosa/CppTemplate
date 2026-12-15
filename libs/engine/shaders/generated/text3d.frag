// Made from text3d.frag.hlsl by tools/build_shaders.py; edit that file instead. 8296b6a86a72e4cf
uniform vec4 colDiffuse;
uniform vec2 edgeSize;

uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
in vec4 pass_TEXCOORD1;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _41 = edgeSize / max(fwidth(pass_TEXCOORD0), vec2(9.9999999747524270787835121154785e-07));
    finalColor = vec4(pass_TEXCOORD1.xyz, pass_TEXCOORD1.w * clamp(((texture(texture0, pass_TEXCOORD0).w - 0.5) * max(0.5 * (_41.x + _41.y), 1.0)) + 0.5, 0.0, 1.0)) * colDiffuse;
}
