// Made from mist_sum.frag.hlsl by tools/build_shaders.py; edit that file instead. 9f9fd4941b72348c
uniform vec4 mistAcross;
uniform vec4 mistUpward;
uniform vec4 mistAhead;
uniform vec4 mistTile;
uniform vec3 mistEye;
uniform float mistSpare;
uniform vec3 mistCorner;
uniform float sumPad1;
uniform vec3 mistRight;
uniform float sumPad2;
uniform vec3 mistUp;
uniform float sumPad3;

uniform sampler2D mistCells;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _52 = floor((pass_TEXCOORD0 * mistTile.zw) / mistTile.xy);
    vec2 _55 = floor((_52 * mistTile.xy) + vec2(9.9999997473787516355514526367188e-05));
    vec2 _59 = ((_52 - (_55 / mistTile.xy)) + vec2(0.5)) * mistTile.xy;
    float _65 = (_55.y * mistTile.z) + _55.x;
    float _81 = length((mistCorner + (mistRight * _59.x)) + (mistUp * _59.y)) / mistAcross.w;
    vec3 _83;
    float _86;
    _83 = vec3(0.0);
    _86 = 1.0;
    vec3 _84;
    float _87;
    float _89;
    float _88 = 0.0;
    int _90 = 0;
    for (; _90 < 64; _83 = _84, _86 = _87, _88 = _89, _90++)
    {
        float _95 = float(_90);
        if (_95 > _65)
        {
            break;
        }
        vec4 _108 = textureLod(mistCells, (vec2(_95 - mistTile.z * trunc(_95 / mistTile.z), floor(_95 / mistTile.z)) + _59) / mistTile.zw, 0.0);
        float _112 = (_95 + 1.0) / mistUpward.w;
        _89 = _112 * _112;
        float _113 = _108.w;
        float _118 = exp(((-_113) * (_89 - _88)) * _81);
        _84 = _83 + ((_108.xyz / vec3(max(_113, 1.0000000116860974230803549289703e-07))) * (_86 * (1.0 - _118)));
        _87 = _86 * _118;
    }
    finalColor = vec4(_83, _86);
}
