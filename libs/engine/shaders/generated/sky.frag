// Made from sky.frag.hlsl by tools/build_shaders.py; edit that file instead. 76294bf01a9a5dc6
uniform vec3 sunDirection;
uniform vec3 skyColors[6];

in vec3 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _51 = normalize(pass_TEXCOORD0);
    vec3 _54 = normalize(sunDirection);
    float _55 = _54.y;
    float _56 = smoothstep(-0.1500000059604644775390625, 0.3499999940395355224609375, _55);
    vec3 _67 = vec3(_56);
    vec3 _90 = mix(mix(skyColors[4], skyColors[1], _67), skyColors[2], vec3((clamp(1.0 - (abs(_55) * 3.0), 0.0, 1.0) * smoothstep(-0.20000000298023223876953125, 0.0500000007450580596923828125, _55)) * (0.3499999940395355224609375 + (0.64999997615814208984375 * max(dot(normalize(vec3(_51.x, 0.0, _51.z)), normalize(vec3(_54.x, 0.0, _54.z))), 0.0)))));
    float _91 = _51.y;
    vec3 _108;
    if (_91 < 0.0)
    {
        _108 = mix(_90, skyColors[5] * (0.300000011920928955078125 + (0.699999988079071044921875 * _56)), vec3(smoothstep(0.0, 0.07999999821186065673828125, -_91)));
    }
    else
    {
        _108 = mix(_90, mix(skyColors[3], skyColors[0], _67), vec3(pow(max(_91, 0.0), 0.449999988079071044921875)));
    }
    float _109 = dot(_51, _54);
    finalColor = vec4(_108 + ((vec3(1.0, 0.920000016689300537109375, 0.75) * (((1.0 - smoothstep(0.0199999995529651641845703125, 0.02999999932944774627685546875, acos(clamp(_109, -1.0, 1.0)))) * 2.0) + (pow(max(_109, 0.0), 64.0) * 0.60000002384185791015625))) * smoothstep(-0.0500000007450580596923828125, 0.0199999995529651641845703125, _55)), 1.0);
}
