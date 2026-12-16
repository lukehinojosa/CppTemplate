// Made from sky.frag.hlsl by tools/build_shaders.py; edit that file instead. d33a129ffe51849f
uniform vec3 sunDirection;
uniform vec2 sunHeading;
uniform vec3 zenith;
uniform vec3 horizon;
uniform vec3 below;
uniform vec3 sunsetColor;
uniform float sunsetAmount;
uniform vec3 sunGlow;

in vec3 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _44 = normalize(pass_TEXCOORD0);
    vec3 _67;
    if (sunsetAmount > 0.0)
    {
        vec2 _52 = _44.xz;
        _67 = mix(horizon, sunsetColor, vec3(sunsetAmount * (0.3499999940395355224609375 + (0.64999997615814208984375 * (max(dot(_52, sunHeading), 0.0) / max(length(_52), 9.9999997473787516355514526367188e-05))))));
    }
    else
    {
        _67 = horizon;
    }
    float _68 = _44.y;
    vec3 _84;
    if (_68 < 0.0)
    {
        _84 = mix(_67, below, vec3(smoothstep(0.0, 0.07999999821186065673828125, -_68)));
    }
    else
    {
        _84 = mix(_67, zenith, vec3(pow(_68, 0.449999988079071044921875)));
    }
    float _87 = dot(_44, sunDirection);
    vec3 _105;
    if (_87 > 0.89999997615814208984375)
    {
        _105 = _84 + (sunGlow * (((1.0 - smoothstep(0.0199999995529651641845703125, 0.02999999932944774627685546875, sqrt(2.0 * max(1.0 - _87, 0.0)))) * 2.0) + (pow(_87, 64.0) * 0.60000002384185791015625)));
    }
    else
    {
        _105 = _84;
    }
    finalColor = vec4(_105, 1.0);
}
