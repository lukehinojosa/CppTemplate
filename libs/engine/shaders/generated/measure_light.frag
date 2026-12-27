// Made from measure_light.frag.hlsl by tools/build_shaders.py; edit that file instead. 0c0c480297801580
uniform vec2 whole;
uniform float least;
uniform float most;
uniform float share;

uniform sampler2D texture0;
uniform sampler2D beforeMap;

layout(location = 0) out vec4 finalColor;

void main()
{
    float _63;
    float _66;
    _63 = 0.0;
    _66 = 0.0;
    for (int _68 = 0; _68 < 336; )
    {
        vec2 _80 = vec2((float(_68 - 24 * (_68 / 24)) + 0.5) * 0.0416666679084300994873046875, (float(_68 / 24) + 0.5) * 0.071428574621677398681640625);
        vec3 _89 = min(textureLod(texture0, _80 * whole, 0.0).xyz, vec3(24.0));
        vec2 _98 = (_80 * 2.0) - vec2(1.0);
        float _101 = exp(-dot(_98, _98));
        _63 += _101;
        _66 += (log2(clamp(dot(mix(_89 * vec3(0.077399380505084991455078125), pow(max((_89 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _89)), vec3(0.2125999927520751953125, 0.715200006961822509765625, 0.072200000286102294921875)), 0.00200000009499490261077880859375, 16.0)) * _101);
        _68++;
        continue;
    }
    float _113 = clamp(0.20000000298023223876953125 / exp2(_66 / _63), least, most);
    float _126;
    if (share < 1.0)
    {
        _126 = mix(textureLod(beforeMap, vec2(0.5), 0.0).x, _113, share);
    }
    else
    {
        _126 = _113;
    }
    finalColor = vec4(_126, 0.0, 0.0, 1.0);
}
