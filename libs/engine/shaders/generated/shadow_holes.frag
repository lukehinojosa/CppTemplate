// Made from shadow_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 186f5731dcd9ed26
uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;

uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;

void main()
{
    if (((texture(texture0, pass_TEXCOORD0).w * colDiffuse.w) - surfaceNumbers.w) < 0.0)
    {
        discard;
    }
}
