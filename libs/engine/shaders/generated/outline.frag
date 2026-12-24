// Made from outline.frag.hlsl by tools/build_shaders.py; edit that file instead. aad6e2d975068b6e
uniform vec4 color;
uniform vec2 texel;
uniform float width;

uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    float _43;
    _43 = 0.0;
    for (int _46 = 0; _46 < 16; )
    {
        float _51 = float(_46) * 0.3926990926265716552734375;
        vec2 _60 = (vec2(cos(_51), sin(_51)) * texel) * width;
        _43 += (float(textureLod(texture0, pass_TEXCOORD0 + _60, 0.0).x < 1.0) + float(textureLod(texture0, pass_TEXCOORD0 + (_60 * 0.5), 0.0).x < 1.0));
        _46++;
        continue;
    }
    bool _85 = textureLod(texture0, pass_TEXCOORD0, 0.0).x < 1.0;
    float _87 = 0.0;
    float _88 = 1.0;
    finalColor = vec4(color.xyz, color.w * mix(clamp(((1.0 - (_43 * 0.03125)) * 3.0) - 0.3499999940395355224609375, 0.0, 1.0), clamp(_43 * 0.15625, 0.0, 1.0), _85 ? 0.0 : 1.0));
}
