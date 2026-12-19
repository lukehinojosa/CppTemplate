// Made from lit_plain_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 4dc226110c031339
uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
uniform vec3 viewPos;
uniform int surfaceMaps;
uniform vec3 viewForward;
uniform float exposure;
uniform int isUnbounded;
uniform int shadowsEnabled;
uniform float shadowTexel;
uniform float shadowSharpness;
uniform vec4 nookPlace;
uniform vec2 nookTexel;
uniform float shadowTexelDepth;
uniform float lightShadowTexel;
uniform vec4 rayPlace;
uniform vec2 raySize;
uniform vec2 rayPad;
uniform int roomCount;
uniform float reflectionSize;
uniform float reflectionRows;
uniform int skyRow;
uniform vec4 roomPlace[4];
uniform vec4 roomLow[4];
uniform vec4 roomHigh[4];
uniform vec4 lightShadowPlace[8];
uniform vec4 ambientCube[6];
uniform vec3 sunDirection;
uniform float sunSize;
uniform vec3 sunColor;
uniform float bakedRange;
uniform vec3 skyAbove;
uniform int lightCount;
uniform vec3 skyLevel;
uniform int rayParts;
uniform vec3 skyBelow;
uniform float raySeed;
uniform vec3 openAbove;
uniform float openAmount;
uniform vec3 openLevel;
uniform float openPad1;
uniform vec3 openBelow;
uniform float openPad2;
uniform vec3 fogColor;
uniform float fogThickness;
uniform vec3 fogSunColor;
uniform float fogThinning;
uniform vec3 fogGlow;
uniform float fogFloor;
uniform vec4 lightPlace[32];
uniform vec4 lightColor[32];
uniform vec4 lightAim[32];
uniform vec4 lightSide[32];

uniform sampler2D texture0;
uniform sampler2D texture1;
uniform sampler2D texture3;
uniform sampler2D texture4;
uniform sampler2D texture2;
uniform sampler2D bakedMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D texture5;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
in vec4 pass_TEXCOORD2;
in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _185 = texture(texture0, pass_TEXCOORD1);
    vec4 _189 = (_185 * colDiffuse) * pass_TEXCOORD2;
    float _190 = _189.w;
    if (_190 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _196 = _189.xyz;
    vec3 _201 = _196 * ((_196 * ((_196 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _206 = normalize(pass_TEXCOORD3);
    vec3 _210 = normalize(viewPos - pass_TEXCOORD0);
    float _223;
    if ((surfaceMaps & 1) != 0)
    {
        _223 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _223 = surfaceNumbers.x;
    }
    float _234;
    if ((surfaceMaps & 4) != 0)
    {
        _234 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _234 = surfaceNumbers.y;
    }
    float _244;
    if ((surfaceMaps & 8) != 0)
    {
        _244 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _244 = 1.0;
    }
    vec3 _296;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _259 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _260 = dFdx(pass_TEXCOORD0);
        vec2 _262 = dFdx(pass_TEXCOORD1);
        vec2 _263 = dFdy(pass_TEXCOORD1);
        vec3 _264 = cross(dFdy(pass_TEXCOORD0), _206);
        vec3 _265 = cross(_206, _260);
        vec3 _270 = (_264 * _262.x) + (_265 * _263.x);
        vec3 _275 = (_264 * _262.y) + (_265 * _263.y);
        float _284 = inversesqrt(max(max(dot(_270, _270), dot(_275, _275)), 9.9999996826552253889678874634872e-21)) * ((dot(_260, _264) < 0.0) ? (-1.0) : 1.0);
        _296 = normalize((((_270 * _284) * _259.x) - ((_275 * _284) * _259.y)) + (_206 * _259.z));
    }
    else
    {
        _296 = _206;
    }
    float _297 = clamp(_234, 0.07999999821186065673828125, 1.0);
    vec3 _298 = dFdx(_296);
    vec3 _299 = dFdy(_296);
    float _304 = _297 * _297;
    float _310 = sqrt(sqrt(clamp((_304 * _304) + min(0.25 * (dot(_298, _298) + dot(_299, _299)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _312 = _201 * (1.0 - _223);
    vec3 _314 = mix(vec3(0.039999999105930328369140625), _201, vec3(_223));
    vec3 _319 = normalize(sunDirection);
    float _320 = _310 * _310;
    float _321 = max(_320, 0.02999999932944774627685546875);
    vec3 _322 = _296 * _296;
    vec3 _346 = (((ambientCube[int(_296.x < 0.0)] * _322.x) + (ambientCube[(_296.y < 0.0) ? 3 : 2] * _322.y)) + (ambientCube[(_296.z < 0.0) ? 5 : 4] * _322.z)).xyz;
    float _394;
    vec3 _395;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _355 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _360 = _206 * _206;
        vec3 _388 = ((_355 * _355) * bakedRange) * clamp(_346 / max((((ambientCube[int(_206.x < 0.0)] * _360.x) + (ambientCube[(_206.y < 0.0) ? 3 : 2] * _360.y)) + (ambientCube[(_206.z < 0.0) ? 5 : 4] * _360.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _394 = clamp(dot(_388, vec3(0.333000004291534423828125)) / max(dot(_346, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _395 = _388;
    }
    else
    {
        _394 = 1.0;
        _395 = _346;
    }
    vec3 _397 = reflect(-_210, _296);
    vec4 _399 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _310) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _400 = _399.x;
    vec2 _410 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_400 * _400, exp2((-9.27999973297119140625) * max(dot(_296, _210), 0.001000000047497451305389404296875))) * _400) + _399.y)) + _399.zw;
    vec3 _469;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _428 = _397 * _397;
            _469 = (((ambientCube[int(_397.x < 0.0)] * _428.x) + (ambientCube[(_397.y < 0.0) ? 3 : 2] * _428.y)) + (ambientCube[(_397.z < 0.0) ? 5 : 4] * _428.z)).xyz;
            break;
        }
        float _457 = _397.y;
        _469 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_457, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _320, 0.0199999995529651641845703125 + _320, _457)));
        break;
    } while(false);
    vec3 _473 = ((_395 * _312) + ((_469 * _394) * ((_314 * _410.x) + vec3(_410.y * clamp(50.0 * _314.y, 0.0, 1.0))))) * _244;
    vec3 _650;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _483 = normalize(_319 + _210);
        vec3 _484 = cross(_296, _483);
        float _486 = clamp(dot(_319, _483), 0.0, 1.0);
        float _489 = clamp(dot(_296, _483), 0.0, 1.0) * _321;
        float _493 = _321 / (dot(_484, _484) + (_489 * _489));
        float _646;
        do
        {
            vec3 _514 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _515 = dFdx(_514);
            vec3 _516 = dFdy(_514);
            if (shadowsEnabled == 0)
            {
                _646 = 0.0;
                break;
            }
            float _522 = dot(_206, _319);
            if (_522 <= 0.0)
            {
                _646 = 1.0;
                break;
            }
            float _526 = _514.z;
            bool _533;
            if (_526 <= 1.0)
            {
                _533 = any(lessThan(_514.xy, vec2(0.0)));
            }
            else
            {
                _533 = true;
            }
            bool _540;
            if (!_533)
            {
                _540 = any(greaterThan(_514.xy, vec2(1.0)));
            }
            else
            {
                _540 = true;
            }
            if (_540)
            {
                _646 = 0.0;
                break;
            }
            float _554 = _526 - (shadowTexelDepth * (1.0 + (2.5 * min(sqrt(1.0 - min(_522 * _522, 1.0)) / _522, 8.0))));
            float _557 = shadowTexel * 0.75;
            vec2 _565 = abs(_515.xy) + abs(_516.xy);
            float _569 = max(max(_565.x, _565.y), 1.0000000116860974230803549289703e-07);
            float _572 = min(1.0, (10.0 * shadowTexel) / _569);
            float _573 = 0.560000002384185791015625 * _572;
            vec3 _574 = _515 * _573;
            float _575 = 0.189999997615814208984375 * _572;
            vec3 _576 = _515 * _575;
            vec3 _577 = _516 * _573;
            vec3 _578 = _516 * _575;
            float _580 = shadowTexel * (-0.75);
            vec3 _582 = (_576 + _577) + vec3(_580, _580, 0.0);
            vec2 _585 = vec3(_514.xy, _554).xy;
            vec3 _595 = (_574 - _578) + vec3(_557, _580, 0.0);
            vec3 _608 = (_578 - _574) + vec3(_580, _557, 0.0);
            vec3 _621 = (vec3(_557, _557, 0.0) - _576) - _577;
            float _633 = 2.5 * shadowTexel;
            _646 = 1.0 - clamp(((((((texture(shadowMap, vec3(_585 + _582.xy, _554 + min(_582.z, 0.0))) + texture(shadowMap, vec3(_585 + _595.xy, _554 + min(_595.z, 0.0)))) + texture(shadowMap, vec3(_585 + _608.xy, _554 + min(_608.z, 0.0)))) + texture(shadowMap, vec3(_585 + _621.xy, _554 + min(_621.z, 0.0)))) * 0.25) - 0.5) * mix(1.0, _633 / clamp(1.5 * _569, shadowTexel * 0.3125, _633), shadowSharpness)) + 0.5, 0.0, 1.0);
            break;
        } while(false);
        _650 = _473 + (((sunColor * clamp(dot(_296, _319), 0.0, 1.0)) * (_312 + (_314 * min((_493 * _493) / (max(_486 * _486, 0.100000001490116119384765625) * ((_321 * 4.0) + 2.0)), 64.0)))) * (1.0 - _646));
    }
    else
    {
        _650 = _473;
    }
    vec3 _652;
    _652 = _650;
    vec3 _653;
    int _655 = 0;
    for (;;)
    {
        bool _665;
        if (_655 < 32)
        {
            _665 = _655 < lightCount;
        }
        else
        {
            _665 = false;
        }
        if (_665)
        {
            vec3 _670 = lightPlace[_655].xyz - pass_TEXCOORD0;
            float _671 = dot(_670, _670);
            float _674 = lightPlace[_655].w * lightPlace[_655].w;
            if (_671 < _674)
            {
                int _685 = int(lightColor[_655].w);
                int _686 = _685 & 3;
                vec3 _699;
                if (_686 >= 2)
                {
                    _699 = _670 + (lightSide[_655].xyz * clamp((-dot(_670, lightSide[_655].xyz)) / max(dot(lightSide[_655].xyz, lightSide[_655].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _699 = _670;
                }
                float _700 = dot(_699, _699);
                vec3 _703 = _699 * inversesqrt(max(_700, 9.9999999747524270787835121154785e-07));
                float _704 = _671 / _674;
                float _707 = clamp(1.0 - (_704 * _704), 0.0, 1.0);
                float _713 = (_707 * _707) / max(_700, max(lightAim[_655].w * lightAim[_655].w, 0.00999999977648258209228515625));
                float _737;
                if (_686 == 1)
                {
                    float _725 = clamp((dot(-_703, lightAim[_655].xyz) - lightSide[_655].x) * lightSide[_655].y, 0.0, 1.0);
                    _737 = _713 * (_725 * _725);
                }
                else
                {
                    float _736;
                    if (_686 == 2)
                    {
                        _736 = _713 * clamp(-dot(_703, lightAim[_655].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _736 = _713;
                    }
                    _737 = _736;
                }
                bvec3 _740 = bvec3((_685 & 64) != 0);
                vec3 _748 = normalize(_703 + _210);
                vec3 _749 = cross(_296, _748);
                float _751 = clamp(dot(_703, _748), 0.0, 1.0);
                float _754 = clamp(dot(_296, _748), 0.0, 1.0) * _321;
                float _758 = _321 / (dot(_749, _749) + (_754 * _754));
                _653 = _652 + ((min(lightColor[_655].xyz * _737, vec3(1000.0)) * clamp(dot(_296, _703), 0.0, 1.0)) * (vec3(_740.x ? vec3(0.0).x : _312.x, _740.y ? vec3(0.0).y : _312.y, _740.z ? vec3(0.0).z : _312.z) + (_314 * min((_758 * _758) / (max(_751 * _751, 0.100000001490116119384765625) * ((_321 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _653 = _652;
            }
            _652 = _653;
            _655++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _790;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _783 = texture(texture5, pass_TEXCOORD1).xyz;
        _790 = surfaceGlow.xyz * (_783 * ((_783 * ((_783 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _790 = surfaceGlow.xyz;
    }
    vec3 _794 = (_652 + _790) * exposure;
    vec3 _832;
    if (isUnbounded != 0)
    {
        _832 = _794;
    }
    else
    {
        vec3 _831;
        do
        {
            float _807 = max(_794.x, max(_794.y, _794.z));
            if (_807 < 0.7599999904632568359375)
            {
                _831 = _794;
                break;
            }
            float _813 = 1.0 - (0.0576000027358531951904296875 / (_807 + (-0.519999980926513671875)));
            _831 = mix(mix(vec3(_813), (_794 * _813) / vec3(_807), vec3(1.0 / ((0.1500000059604644775390625 * (_807 - _813)) + 1.0))), mix(_794, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_794, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _794)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _832 = _831;
    }
    vec3 _904;
    do
    {
        if (fogThickness <= 0.0)
        {
            _904 = _832;
            break;
        }
        vec3 _840 = pass_TEXCOORD0 - viewPos;
        vec2 _841 = _840.xz;
        float _846 = sqrt(dot(_841, _841) * dot(sunDirection.xz, sunDirection.xz));
        float _854;
        if (_846 > 9.9999997473787516355514526367188e-05)
        {
            _854 = clamp(dot(_841, sunDirection.xz) / _846, 0.0, 1.0);
        }
        else
        {
            _854 = 0.0;
        }
        float _876 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _881 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _882 = _881 - _876;
        float _896;
        if (abs(_882) > 0.001000000047497451305389404296875)
        {
            _896 = (exp(-_876) - exp(-_881)) / _882;
        }
        else
        {
            _896 = exp(-_876);
        }
        _904 = mix(mix(fogColor, fogSunColor, vec3(_854)) + (fogGlow * pow(clamp(dot(normalize(_840), sunDirection), 0.0, 1.0), 12.0)), _832, vec3(exp(((-fogThickness) * length(_840)) * _896)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_904, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _190);
}
