// Made from lens_blur.frag.hlsl by tools/build_shaders.py; edit that file instead. 7d4f5a15a90d0aec
uniform vec2 reach;
uniform float reachPixels;

uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _50 = textureLod(texture0, pass_TEXCOORD0, 0.0);
    float _57 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) * 6.283185482025146484375;
    float _60;
    float _63;
    vec3 _65;
    _60 = 0.0;
    _63 = 1.0;
    _65 = _50.xyz;
    float _61;
    float _64;
    vec3 _66;
    for (int _67 = 0; _67 < 64; _60 = _61, _63 = _64, _65 = _66, _67++)
    {
        float _72 = float(_67);
        float _75 = sqrt((_72 + 0.5) * 0.015625);
        float _77 = (_72 * 2.3999631404876708984375) + _57;
        vec4 _89 = textureLod(texture0, pass_TEXCOORD0 + ((vec2(cos(_77), sin(_77)) * _75) * reach), 0.0);
        float _90 = _89.w;
        float _91 = _50.w;
        float _101;
        if (_90 > _91)
        {
            _101 = min(abs(_90), max(abs(_91), 0.0));
        }
        else
        {
            _101 = abs(_90);
        }
        float _106 = smoothstep(-1.0, 1.0, (_101 - _75) * reachPixels);
        _66 = _65 + mix(_65 / vec3(_63), _89.xyz, vec3(_106));
        _64 = _63 + 1.0;
        _61 = _60 + ((_90 < 0.0) ? _106 : 0.0);
    }
    finalColor = vec4(_65 / vec3(_63), clamp(_60 * 0.046875, 0.0, 1.0));
}
