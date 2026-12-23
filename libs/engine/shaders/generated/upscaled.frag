// Made from upscaled.frag.hlsl by tools/build_shaders.py; edit that file instead. 792d254a2810c886
uniform vec2 toDepths;

uniform sampler2D texture0;
uniform sampler2D depths;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    finalColor = vec4(textureLod(texture0, pass_TEXCOORD0, 0.0).xyz, 1.0);
    gl_FragDepth = textureLod(depths, pass_TEXCOORD0 * toDepths, 0.0).x;
}
