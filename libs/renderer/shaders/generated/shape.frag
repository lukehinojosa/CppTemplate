// Made from shape.frag.hlsl by tools/build_shaders.py; edit that file instead. 18be79fb9bee8abe
uniform vec4 colDiffuse;

uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
in vec4 pass_TEXCOORD1;
layout(location = 0) out vec4 finalColor;

void main()
{
    finalColor = (texture(texture0, pass_TEXCOORD0) * colDiffuse) * pass_TEXCOORD1;
}
