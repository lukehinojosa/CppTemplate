// Made from water_drops.frag.hlsl by tools/build_shaders.py; edit that file instead. 724444a40a859eec
uniform vec3 viewPos;
uniform float exposure;
uniform vec3 sunColor;
uniform int isUnbounded;
uniform vec3 skyAbove;
uniform float valuePad1;
uniform vec3 skyLevel;
uniform float valuePad2;
uniform vec3 sunDirection;
uniform float valuePad3;
uniform vec3 fogColor;
uniform float fogThickness;
uniform vec3 fogSunColor;
uniform float fogThinning;
uniform vec3 fogGlow;
uniform float fogFloor;
uniform vec3 airHides;
uniform float airThinning;
uniform vec3 airEven;
uniform float airFloor;
uniform vec3 airForward;
uniform float airAhead;
uniform vec3 airAround;
uniform float airSpare;

uniform sampler2D texture0;

in vec4 pass_TEXCOORD0;
in vec4 pass_TEXCOORD1;
in vec3 pass_TEXCOORD2;
in vec3 pass_TEXCOORD3;
layout(location = 0) out vec4 finalColor;

void main()
{
    float _101 = dot(pass_TEXCOORD1.xy, pass_TEXCOORD1.xy);
    bool _104 = pass_TEXCOORD1.z > 0.5;
    float _111 = 1.0 - _101;
    float _161;
    if (_104)
    {
        float _133 = pass_TEXCOORD1.w * 6.0;
        float _134 = cos(_133);
        float _136 = sin(_133);
        vec4 _146 = texture(texture0, vec2(fract(pass_TEXCOORD1.w * 17.0), fract(pass_TEXCOORD1.w * 91.0)) + (vec2((pass_TEXCOORD1.x * _134) - (pass_TEXCOORD1.y * _136), (pass_TEXCOORD1.x * _136) + (pass_TEXCOORD1.y * _134)) * 0.0500000007450580596923828125));
        float _147 = _146.x;
        _161 = ((smoothstep(_147 - 0.1500000059604644775390625, _147 + 0.550000011920928955078125, _111 * (0.3499999940395355224609375 + (0.64999997615814208984375 * pass_TEXCOORD0.w))) * clamp(_111 * 1.5, 0.0, 1.0)) * clamp(pass_TEXCOORD0.w * 1.39999997615814208984375, 0.0, 1.0)) * 0.699999988079071044921875;
    }
    else
    {
        _161 = (pass_TEXCOORD0.w * (1.0 - smoothstep(0.699999988079071044921875, 1.0, _101))) * mix(0.5, 0.949999988079071044921875, _101);
    }
    if ((_161 - 0.0040000001899898052215576171875) < 0.0)
    {
        discard;
    }
    vec3 _190;
    if (_104)
    {
        _190 = (skyAbove * 0.75) + (sunColor * 0.4000000059604644775390625);
    }
    else
    {
        _190 = (mix(skyAbove, skyLevel, vec3((normalize(((pass_TEXCOORD2 * pass_TEXCOORD1.x) + (pass_TEXCOORD3 * pass_TEXCOORD1.y)) + (cross(pass_TEXCOORD2, pass_TEXCOORD3) * sqrt(max(_111, 0.0)))).y * 0.5) + 0.5)) * 0.800000011920928955078125) + (sunColor * 0.1500000059604644775390625);
    }
    vec3 _193 = _190 * exposure;
    vec3 _270;
    do
    {
        if (airHides.y <= 0.0)
        {
            _270 = _193;
            break;
        }
        vec3 _204 = pass_TEXCOORD0.xyz - viewPos;
        float _206 = max(length(_204), 0.001000000047497451305389404296875);
        float _210 = dot(_204, sunDirection) / _206;
        float _213 = airAhead * airAhead;
        float _219 = inversesqrt(max((1.0 + _213) - ((2.0 * airAhead) * _210), 9.9999997473787516355514526367188e-05));
        float _247 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _250 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _251 = _250 - _247;
        float _265;
        if (abs(_251) > 0.001000000047497451305389404296875)
        {
            _265 = (exp(-_247) - exp(-_250)) / _251;
        }
        else
        {
            _265 = exp(-_247);
        }
        _270 = mix(((airEven * (1.0 + (_210 * _210))) + (airForward * ((((1.0 - _213) * _219) * _219) * _219))) + airAround, _193, exp((-airHides) * (_206 * _265)));
        break;
    } while(false);
    vec3 _308;
    if (isUnbounded != 0)
    {
        _308 = _270;
    }
    else
    {
        vec3 _307;
        do
        {
            float _283 = max(_270.x, max(_270.y, _270.z));
            if (_283 < 0.7599999904632568359375)
            {
                _307 = _270;
                break;
            }
            float _289 = 1.0 - (0.0576000027358531951904296875 / (_283 + (-0.519999980926513671875)));
            _307 = mix(mix(vec3(_289), (_270 * _289) / vec3(_283), vec3(1.0 / ((0.1500000059604644775390625 * (_283 - _289)) + 1.0))), mix(_270, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_270, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _270)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _308 = _307;
    }
    vec3 _381;
    do
    {
        if (fogThickness <= 0.0)
        {
            _381 = _308;
            break;
        }
        vec3 _316 = pass_TEXCOORD0.xyz - viewPos;
        float _323 = sqrt(dot(_316, _316) * dot(sunDirection.xz, sunDirection.xz));
        float _332;
        if (_323 > 9.9999997473787516355514526367188e-05)
        {
            _332 = clamp(dot(_316.xz, sunDirection.xz) / _323, 0.0, 1.0);
        }
        else
        {
            _332 = 0.0;
        }
        float _358 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _361 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _362 = _361 - _358;
        float _376;
        if (abs(_362) > 0.001000000047497451305389404296875)
        {
            _376 = (exp(-_358) - exp(-_361)) / _362;
        }
        else
        {
            _376 = exp(-_358);
        }
        _381 = mix(mix(fogColor, fogSunColor, vec3(_332)) + (fogGlow * pow(clamp(dot(normalize(_316), sunDirection), 0.0, 1.0), 12.0)), _308, vec3(exp(((-fogThickness) * length(_316)) * _376)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_381, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _161);
}
