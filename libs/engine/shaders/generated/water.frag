// Made from water.frag.hlsl by tools/build_shaders.py; edit that file instead. 59ae07c2ad3aa7ec
uniform vec3 viewPos;
uniform float exposure;
uniform vec3 sunDirection;
uniform int isUnbounded;
uniform vec3 sunColor;
uniform float clearness;
uniform vec3 waterColor;
uniform int isOnlyNearness;
uniform vec3 skyAbove;
uniform float valuePad2;
uniform vec3 skyLevel;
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

in vec4 pass_TEXCOORD0;
in vec3 pass_TEXCOORD1;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _356;
    do
    {
        if ((pass_TEXCOORD0.w - 9.9999997473787516355514526367188e-05) < 0.0)
        {
            discard;
        }
        if (isOnlyNearness != 0)
        {
            _356 = vec4(0.0);
            break;
        }
        vec3 _98 = normalize(viewPos - pass_TEXCOORD0.xyz);
        vec3 _99 = normalize(pass_TEXCOORD1);
        float _101 = clamp(dot(_99, _98), 0.0, 1.0);
        float _104 = 0.980000019073486328125 * pow(1.0 - _101, 5.0);
        vec3 _107 = reflect(-_98, _99);
        float _137 = exp((-max(pass_TEXCOORD0.w, 0.0)) / (clearness * sqrt(1.0 - ((1.0 - (_101 * _101)) * 0.564971745014190673828125))));
        float _148 = 0.980000019073486328125 - _104;
        float _157 = 1.0 - (_148 * _137);
        vec3 _164 = ((((((waterColor * ((skyAbove * 0.699999988079071044921875) + ((sunColor * clamp(sunDirection.y, 0.0, 1.0)) * 0.3499999940395355224609375))) * _148) * (1.0 - _137)) + (mix(skyLevel, skyAbove, vec3(sqrt(clamp(_107.y, 0.0, 1.0)))) * (0.0199999995529651641845703125 + _104))) / vec3(max(_157, 0.001000000047497451305389404296875))) + ((sunColor * pow(clamp(dot(_107, sunDirection), 0.0, 1.0), 600.0)) * 2.0)) * exposure;
        vec3 _236;
        do
        {
            if (airHides.y <= 0.0)
            {
                _236 = _164;
                break;
            }
            vec3 _173 = pass_TEXCOORD0.xyz - viewPos;
            float _175 = max(length(_173), 0.001000000047497451305389404296875);
            float _177 = dot(_173, sunDirection) / _175;
            float _180 = airAhead * airAhead;
            float _186 = inversesqrt(max((1.0 + _180) - ((2.0 * airAhead) * _177), 9.9999997473787516355514526367188e-05));
            float _213 = max((viewPos.y - airFloor) * airThinning, -4.0);
            float _216 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
            float _217 = _216 - _213;
            float _231;
            if (abs(_217) > 0.001000000047497451305389404296875)
            {
                _231 = (exp(-_213) - exp(-_216)) / _217;
            }
            else
            {
                _231 = exp(-_213);
            }
            _236 = mix(((airEven * (1.0 + (_177 * _177))) + (airForward * ((((1.0 - _180) * _186) * _186) * _186))) + airAround, _164, exp((-airHides) * (_175 * _231)));
            break;
        } while(false);
        vec3 _274;
        if (isUnbounded != 0)
        {
            _274 = _236;
        }
        else
        {
            vec3 _273;
            do
            {
                float _249 = max(_236.x, max(_236.y, _236.z));
                if (_249 < 0.7599999904632568359375)
                {
                    _273 = _236;
                    break;
                }
                float _255 = 1.0 - (0.0576000027358531951904296875 / (_249 + (-0.519999980926513671875)));
                _273 = mix(mix(vec3(_255), (_236 * _255) / vec3(_249), vec3(1.0 / ((0.1500000059604644775390625 * (_249 - _255)) + 1.0))), mix(_236, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_236, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _236)), vec3(0.699999988079071044921875));
                break;
            } while(false);
            _274 = _273;
        }
        vec3 _345;
        do
        {
            if (fogThickness <= 0.0)
            {
                _345 = _274;
                break;
            }
            vec3 _282 = pass_TEXCOORD0.xyz - viewPos;
            float _287 = sqrt(dot(_282, _282) * dot(sunDirection.xz, sunDirection.xz));
            float _296;
            if (_287 > 9.9999997473787516355514526367188e-05)
            {
                _296 = clamp(dot(_282.xz, sunDirection.xz) / _287, 0.0, 1.0);
            }
            else
            {
                _296 = 0.0;
            }
            float _322 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
            float _325 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
            float _326 = _325 - _322;
            float _340;
            if (abs(_326) > 0.001000000047497451305389404296875)
            {
                _340 = (exp(-_322) - exp(-_325)) / _326;
            }
            else
            {
                _340 = exp(-_322);
            }
            _345 = mix(mix(fogColor, fogSunColor, vec3(_296)) + (fogGlow * pow(clamp(dot(normalize(_282), sunDirection), 0.0, 1.0), 12.0)), _274, vec3(exp(((-fogThickness) * length(_282)) * _340)));
            break;
        } while(false);
        _356 = vec4(max((pow(max(_345, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _157 * clamp(pass_TEXCOORD0.w * 249.9999847412109375, 0.0, 1.0));
        break;
    } while(false);
    finalColor = _356;
}
