// Made from mist_blur.frag.hlsl by tools/build_shaders.py; edit that file instead. ddd71b05c3f7f114
uniform vec4 mistAcross;
uniform vec4 mistUpward;
uniform vec4 mistAhead;
uniform vec4 mistTile;
uniform vec3 mistEye;
uniform float mistSpare;
uniform vec2 cellTile;
uniform vec2 blurPad;

uniform sampler2D mistSum;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _52 = floor((pass_TEXCOORD0 * mistTile.zw) / mistTile.xy);
    vec2 _55 = floor((_52 * mistTile.xy) + vec2(9.9999997473787516355514526367188e-05));
    vec2 _59 = ((_52 - (_55 / mistTile.xy)) + vec2(0.5)) * mistTile.xy;
    vec2 _62 = cellTile * 1.2999999523162841796875;
    vec4 _64;
    _64 = vec4(0.0);
    for (int _67 = 0; _67 < 9; )
    {
        vec2 _77 = vec2(float((_67 - 3 * (_67 / 3)) - 1), float((_67 / 3) - 1));
        vec2 _80 = vec2(0.36000001430511474609375) - (abs(_77) * 0.039999999105930328369140625);
        vec2 _83 = cellTile * 0.5;
        _64 += (textureLod(mistSum, (_55 + clamp(_59 + (_77 * _62), _83, vec2(1.0) - _83)) / mistTile.zw, 0.0) * (_80.x * _80.y));
        _67++;
        continue;
    }
    finalColor = _64;
}
