// Made from backdrop.frag.hlsl by tools/build_shaders.py; edit that file instead. 91a12778fb54c91a
uniform vec2 size;
uniform float time;
uniform vec3 glowA;
uniform vec3 glowB;

in vec2 pass_TEXCOORD0;
in vec3 pass_TEXCOORD1;
in float pass_TEXCOORD2;
in vec4 pass_TEXCOORD3;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _77 = vec2((pass_TEXCOORD0.x * size.x) / size.y, pass_TEXCOORD0.y);
    float _78 = size.x / size.y;
    float _92 = length(_77 - vec2(_78 * (0.25 + (0.119999997317790985107421875 * sin(time * 0.20999999344348907470703125))), 0.20000000298023223876953125 + (0.1500000059604644775390625 * cos(time * 0.17000000178813934326171875))));
    float _107 = length(_77 - vec2(_78 * (0.800000011920928955078125 + (0.100000001490116119384765625 * cos(time * 0.12999999523162841796875))), 0.800000011920928955078125 + (0.119999997317790985107421875 * sin(time * 0.189999997615814208984375))));
    float _122 = length(_77 - vec2(_78 * (0.60000002384185791015625 + (0.20000000298023223876953125 * sin(time * 0.10999999940395355224609375))), 0.3499999940395355224609375 + (0.20000000298023223876953125 * sin(time * 0.1500000059604644775390625))));
    float _125 = exp((_122 * _122) * (-10.0));
    float _182;
    do
    {
        float _163 = (length(max(pass_TEXCOORD1.xy, vec2(0.0))) + min(max(pass_TEXCOORD1.x, pass_TEXCOORD1.y), 0.0)) - pass_TEXCOORD1.z;
        float _164 = 0.5 - _163;
        float _165 = clamp(_164, 0.0, 1.0);
        if (pass_TEXCOORD2 < 0.0)
        {
            _182 = 1.0 - smoothstep(pass_TEXCOORD2, -pass_TEXCOORD2, _163);
            break;
        }
        bool _176;
        if (pass_TEXCOORD2 > 0.0)
        {
            _176 = pass_TEXCOORD2 < 1000.0;
        }
        else
        {
            _176 = false;
        }
        if (_176)
        {
            _182 = _165 - clamp(_164 - pass_TEXCOORD2, 0.0, 1.0);
            break;
        }
        _182 = _165;
        break;
    } while(false);
    finalColor = vec4(((pass_TEXCOORD3.xyz + (glowA * ((exp((_92 * _92) * (-4.4444446563720703125)) * 0.4199999868869781494140625) + (_125 * 0.14000000059604644775390625)))) + (glowB * ((exp((_107 * _107) * (-3.4602072238922119140625)) * 0.4000000059604644775390625) + (_125 * 0.100000001490116119384765625)))) + vec3((fract(52.979999542236328125 * fract(dot(pass_TEXCOORD0 * size, vec2(0.06710000336170196533203125, 0.0058400002308189868927001953125)))) - 0.5) * 0.0039215688593685626983642578125), pass_TEXCOORD3.w * _182);
}
