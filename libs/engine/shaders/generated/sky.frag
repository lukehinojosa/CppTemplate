// Made from sky.frag.hlsl by tools/build_shaders.py; edit that file instead. a5aa6d7fd24555a3
uniform vec3 sunDirection;
uniform vec2 sunHeading;
uniform vec3 zenith;
uniform vec3 horizon;
uniform vec3 below;
uniform vec3 sunsetColor;
uniform float sunsetAmount;
uniform vec3 sunGlow;
uniform float discAmount;
uniform float pictureAmount;
uniform float pictureTurn;
uniform vec3 eye;
uniform float skyPad;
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
uniform vec4 mistAcross;
uniform vec4 mistUpward;
uniform vec4 mistAhead;
uniform vec4 mistTile;
uniform vec3 mistEye;
uniform float mistSpare;

uniform sampler2D texture0;
uniform sampler2D mistMap;

in vec3 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _702;
    do
    {
        vec3 _104 = normalize(pass_TEXCOORD0);
        if (pictureAmount > 0.0)
        {
            vec3 _128 = textureLod(texture0, vec2(((atan(_104.x, -_104.z) * 0.15915493667125701904296875) + 0.5) + pictureTurn, acos(clamp(_104.y, -1.0, 1.0)) * 0.3183098733425140380859375), 0.0).xyz;
            vec3 _136;
            if (discAmount > 0.0)
            {
                _136 = _128;
            }
            else
            {
                _136 = min(_128, vec3(8.0));
            }
            bool _147;
            vec3 _137 = _136 * pictureAmount;
            vec3 _141 = eye + (_104 * 60000.0);
            vec3 _164;
            do
            {
                _147 = mistAhead.w <= 0.0;
                if (_147)
                {
                    _164 = eye;
                    break;
                }
                vec3 _152 = _141 - mistEye;
                _164 = mistEye + (_152 * min(1.0 / max(dot(_152, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
                break;
            } while(false);
            vec3 _237;
            do
            {
                if (fogThickness <= 0.0)
                {
                    _237 = _137;
                    break;
                }
                vec3 _172 = _141 - _164;
                float _179 = sqrt(dot(_172, _172) * dot(sunDirection.xz, sunDirection.xz));
                float _188;
                if (_179 > 9.9999997473787516355514526367188e-05)
                {
                    _188 = clamp(dot(_172.xz, sunDirection.xz) / _179, 0.0, 1.0);
                }
                else
                {
                    _188 = 0.0;
                }
                float _214 = max((_164.y - fogFloor) * fogThinning, -4.0);
                float _217 = max((_141.y - fogFloor) * fogThinning, -4.0);
                float _218 = _217 - _214;
                float _232;
                if (abs(_218) > 0.001000000047497451305389404296875)
                {
                    _232 = (exp(-_214) - exp(-_217)) / _218;
                }
                else
                {
                    _232 = exp(-_214);
                }
                _237 = mix(mix(fogColor, fogSunColor, vec3(_188)) + (fogGlow * pow(clamp(dot(normalize(_172), sunDirection), 0.0, 1.0), 12.0)), _137, vec3(exp(((-fogThickness) * length(_172)) * _232)));
                break;
            } while(false);
            vec3 _370;
            do
            {
                if (_147)
                {
                    _370 = _237;
                    break;
                }
                vec3 _244 = _141 - mistEye;
                float _247 = dot(_244, mistAhead.xyz);
                vec2 _261 = vec2(0.5) + ((vec2(dot(_244, mistAcross.xyz), dot(_244, mistUpward.xyz)) * 0.5) / vec2(max(_247, 9.9999997473787516355514526367188e-05)));
                float _269 = sqrt(clamp(_247 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
                float _272 = floor(_269 + (-0.5));
                float _273 = (_269 - 1.0) - _272;
                float _274 = _272 - 1.0;
                vec4 _299;
                do
                {
                    if (_274 < 0.0)
                    {
                        _299 = vec4(0.0, 0.0, 0.0, 1.0);
                        break;
                    }
                    vec2 _289 = mistTile.xy * 0.5;
                    _299 = textureLod(mistMap, (vec2(_274 - mistTile.z * trunc(_274 / mistTile.z), floor(_274 / mistTile.z)) + clamp(_261, _289, vec2(1.0) - _289)) / mistTile.zw, 0.0);
                    break;
                } while(false);
                float _300 = 0.5 - _273;
                float _306 = min(_272 + 1.0, mistUpward.w - 1.0);
                vec4 _331;
                do
                {
                    if (_306 < 0.0)
                    {
                        _331 = vec4(0.0, 0.0, 0.0, 1.0);
                        break;
                    }
                    vec2 _321 = mistTile.xy * 0.5;
                    _331 = textureLod(mistMap, (vec2(_306 - mistTile.z * trunc(_306 / mistTile.z), floor(_306 / mistTile.z)) + clamp(_261, _321, vec2(1.0) - _321)) / mistTile.zw, 0.0);
                    break;
                } while(false);
                float _332 = 0.5 + _273;
                vec4 _360;
                do
                {
                    if (_272 < 0.0)
                    {
                        _360 = vec4(0.0, 0.0, 0.0, 1.0);
                        break;
                    }
                    vec2 _350 = mistTile.xy * 0.5;
                    _360 = textureLod(mistMap, (vec2(_272 - mistTile.z * trunc(_272 / mistTile.z), floor(_272 / mistTile.z)) + clamp(_261, _350, vec2(1.0) - _350)) / mistTile.zw, 0.0);
                    break;
                } while(false);
                vec4 _365 = ((_299 * ((0.5 * _300) * _300)) + (_360 * (0.75 - (_273 * _273)))) + (_331 * ((0.5 * _332) * _332));
                _370 = (_237 * _365.w) + _365.xyz;
                break;
            } while(false);
            _702 = vec4(max((pow(max(_370, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
            break;
        }
        vec3 _402;
        if (sunsetAmount > 0.0)
        {
            vec2 _387 = _104.xz;
            _402 = mix(horizon, sunsetColor, vec3(sunsetAmount * (0.3499999940395355224609375 + (0.64999997615814208984375 * (max(dot(_387, sunHeading), 0.0) / max(length(_387), 9.9999997473787516355514526367188e-05))))));
        }
        else
        {
            _402 = horizon;
        }
        float _403 = _104.y;
        vec3 _419;
        if (_403 < 0.0)
        {
            _419 = mix(_402, below, vec3(smoothstep(0.0, 0.07999999821186065673828125, -_403)));
        }
        else
        {
            _419 = mix(_402, zenith, vec3(pow(_403, 0.449999988079071044921875)));
        }
        float _422 = dot(_104, sunDirection);
        vec3 _443;
        if (_422 > 0.89999997615814208984375)
        {
            _443 = _419 + (sunGlow * ((((1.0 - smoothstep(0.0199999995529651641845703125, 0.02999999932944774627685546875, sqrt(2.0 * max(1.0 - _422, 0.0)))) * 2.0) * discAmount) + (pow(_422, 64.0) * 0.60000002384185791015625)));
        }
        else
        {
            _443 = _419;
        }
        bool _452;
        if (fogThickness <= 0.0)
        {
            _452 = mistAhead.w > 0.0;
        }
        else
        {
            _452 = true;
        }
        vec3 _697;
        if (_452)
        {
            bool _472;
            vec3 _462 = mix(_443 * vec3(0.077399380505084991455078125), pow(max((_443 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _443));
            vec3 _466 = eye + (_104 * 60000.0);
            vec3 _489;
            do
            {
                _472 = mistAhead.w <= 0.0;
                if (_472)
                {
                    _489 = eye;
                    break;
                }
                vec3 _477 = _466 - mistEye;
                _489 = mistEye + (_477 * min(1.0 / max(dot(_477, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
                break;
            } while(false);
            vec3 _558;
            do
            {
                if (fogThickness <= 0.0)
                {
                    _558 = _462;
                    break;
                }
                vec3 _495 = _466 - _489;
                float _500 = sqrt(dot(_495, _495) * dot(sunDirection.xz, sunDirection.xz));
                float _509;
                if (_500 > 9.9999997473787516355514526367188e-05)
                {
                    _509 = clamp(dot(_495.xz, sunDirection.xz) / _500, 0.0, 1.0);
                }
                else
                {
                    _509 = 0.0;
                }
                float _535 = max((_489.y - fogFloor) * fogThinning, -4.0);
                float _538 = max((_466.y - fogFloor) * fogThinning, -4.0);
                float _539 = _538 - _535;
                float _553;
                if (abs(_539) > 0.001000000047497451305389404296875)
                {
                    _553 = (exp(-_535) - exp(-_538)) / _539;
                }
                else
                {
                    _553 = exp(-_535);
                }
                _558 = mix(mix(fogColor, fogSunColor, vec3(_509)) + (fogGlow * pow(clamp(dot(normalize(_495), sunDirection), 0.0, 1.0), 12.0)), _462, vec3(exp(((-fogThickness) * length(_495)) * _553)));
                break;
            } while(false);
            vec3 _691;
            do
            {
                if (_472)
                {
                    _691 = _558;
                    break;
                }
                vec3 _565 = _466 - mistEye;
                float _568 = dot(_565, mistAhead.xyz);
                vec2 _582 = vec2(0.5) + ((vec2(dot(_565, mistAcross.xyz), dot(_565, mistUpward.xyz)) * 0.5) / vec2(max(_568, 9.9999997473787516355514526367188e-05)));
                float _590 = sqrt(clamp(_568 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
                float _593 = floor(_590 + (-0.5));
                float _594 = (_590 - 1.0) - _593;
                float _595 = _593 - 1.0;
                vec4 _620;
                do
                {
                    if (_595 < 0.0)
                    {
                        _620 = vec4(0.0, 0.0, 0.0, 1.0);
                        break;
                    }
                    vec2 _610 = mistTile.xy * 0.5;
                    _620 = textureLod(mistMap, (vec2(_595 - mistTile.z * trunc(_595 / mistTile.z), floor(_595 / mistTile.z)) + clamp(_582, _610, vec2(1.0) - _610)) / mistTile.zw, 0.0);
                    break;
                } while(false);
                float _621 = 0.5 - _594;
                float _627 = min(_593 + 1.0, mistUpward.w - 1.0);
                vec4 _652;
                do
                {
                    if (_627 < 0.0)
                    {
                        _652 = vec4(0.0, 0.0, 0.0, 1.0);
                        break;
                    }
                    vec2 _642 = mistTile.xy * 0.5;
                    _652 = textureLod(mistMap, (vec2(_627 - mistTile.z * trunc(_627 / mistTile.z), floor(_627 / mistTile.z)) + clamp(_582, _642, vec2(1.0) - _642)) / mistTile.zw, 0.0);
                    break;
                } while(false);
                float _653 = 0.5 + _594;
                vec4 _681;
                do
                {
                    if (_593 < 0.0)
                    {
                        _681 = vec4(0.0, 0.0, 0.0, 1.0);
                        break;
                    }
                    vec2 _671 = mistTile.xy * 0.5;
                    _681 = textureLod(mistMap, (vec2(_593 - mistTile.z * trunc(_593 / mistTile.z), floor(_593 / mistTile.z)) + clamp(_582, _671, vec2(1.0) - _671)) / mistTile.zw, 0.0);
                    break;
                } while(false);
                vec4 _686 = ((_620 * ((0.5 * _621) * _621)) + (_681 * (0.75 - (_594 * _594)))) + (_652 * ((0.5 * _653) * _653));
                _691 = (_558 * _686.w) + _686.xyz;
                break;
            } while(false);
            _697 = max((pow(max(_691, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0));
        }
        else
        {
            _697 = _443;
        }
        _702 = vec4(_697, 1.0);
        break;
    } while(false);
    finalColor = _702;
}
