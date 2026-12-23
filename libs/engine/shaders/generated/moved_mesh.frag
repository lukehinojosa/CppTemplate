// Made from moved_mesh.frag.hlsl by tools/build_shaders.py; edit that file instead. 33688206b8d0e3aa
uniform vec2 texel;

uniform sampler2D texture0;

in vec3 pass_TEXCOORD0;
in vec3 pass_TEXCOORD1;
layout(location = 0) out vec4 finalColor;

void main()
{
    if (gl_FragCoord.z > (textureLod(texture0, gl_FragCoord.xy * texel, 0.0).x + 1.9999999494757503271102905273438e-05))
    {
        discard;
    }
    finalColor = vec4(((pass_TEXCOORD1.xy / vec2(max(pass_TEXCOORD1.z, 9.9999997473787516355514526367188e-05))) - (pass_TEXCOORD0.xy / vec2(pass_TEXCOORD0.z))) * 0.5, 0.0, 1.0);
}
