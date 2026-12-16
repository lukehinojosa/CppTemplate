// Made from lit_plain_rooms.frag.hlsl by tools/build_shaders.py; edit that file instead. 25d4da8a0e1b1ee6
vec3 _174;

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
uniform vec2 roomPad;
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
uniform float openPad0;
uniform vec3 openLevel;
uniform float openPad1;
uniform vec3 openBelow;
uniform float openPad2;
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
uniform sampler2D reflectionMap;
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
    vec4 _192 = texture(texture0, pass_TEXCOORD1);
    vec4 _196 = (_192 * colDiffuse) * pass_TEXCOORD2;
    vec3 _197 = _196.xyz;
    vec3 _202 = _197 * ((_197 * ((_197 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _207 = normalize(pass_TEXCOORD3);
    vec3 _211 = normalize(viewPos - pass_TEXCOORD0);
    float _224;
    if ((surfaceMaps & 1) != 0)
    {
        _224 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _224 = surfaceNumbers.x;
    }
    float _235;
    if ((surfaceMaps & 4) != 0)
    {
        _235 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _235 = surfaceNumbers.y;
    }
    float _245;
    if ((surfaceMaps & 8) != 0)
    {
        _245 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _245 = 1.0;
    }
    vec3 _297;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _260 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _261 = dFdx(pass_TEXCOORD0);
        vec2 _263 = dFdx(pass_TEXCOORD1);
        vec2 _264 = dFdy(pass_TEXCOORD1);
        vec3 _265 = cross(dFdy(pass_TEXCOORD0), _207);
        vec3 _266 = cross(_207, _261);
        vec3 _271 = (_265 * _263.x) + (_266 * _264.x);
        vec3 _276 = (_265 * _263.y) + (_266 * _264.y);
        float _285 = inversesqrt(max(max(dot(_271, _271), dot(_276, _276)), 9.9999996826552253889678874634872e-21)) * ((dot(_261, _265) < 0.0) ? (-1.0) : 1.0);
        _297 = normalize((((_271 * _285) * _260.x) - ((_276 * _285) * _260.y)) + (_207 * _260.z));
    }
    else
    {
        _297 = _207;
    }
    float _298 = clamp(_235, 0.07999999821186065673828125, 1.0);
    vec3 _299 = dFdx(_297);
    vec3 _300 = dFdy(_297);
    float _305 = _298 * _298;
    float _311 = sqrt(sqrt(clamp((_305 * _305) + min(0.25 * (dot(_299, _299) + dot(_300, _300)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _313 = _202 * (1.0 - _224);
    vec3 _315 = mix(vec3(0.039999999105930328369140625), _202, vec3(_224));
    vec3 _320 = normalize(sunDirection);
    float _321 = _311 * _311;
    float _322 = max(_321, 0.02999999932944774627685546875);
    vec3 _323 = _297 * _297;
    vec3 _347 = (((ambientCube[int(_297.x < 0.0)] * _323.x) + (ambientCube[(_297.y < 0.0) ? 3 : 2] * _323.y)) + (ambientCube[(_297.z < 0.0) ? 5 : 4] * _323.z)).xyz;
    float _395;
    vec3 _396;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _356 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _361 = _207 * _207;
        vec3 _389 = ((_356 * _356) * bakedRange) * clamp(_347 / max((((ambientCube[int(_207.x < 0.0)] * _361.x) + (ambientCube[(_207.y < 0.0) ? 3 : 2] * _361.y)) + (ambientCube[(_207.z < 0.0) ? 5 : 4] * _361.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _395 = clamp(dot(_389, vec3(0.333000004291534423828125)) / max(dot(_347, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _396 = _389;
    }
    else
    {
        _395 = 1.0;
        _396 = _347;
    }
    vec3 _398 = reflect(-_211, _297);
    vec4 _400 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _311) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _401 = _400.x;
    vec2 _411 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_401 * _401, exp2((-9.27999973297119140625) * max(dot(_297, _211), 0.001000000047497451305389404296875))) * _401) + _400.y)) + _400.zw;
    vec3 _620;
    do
    {
        vec3 _567;
        bool _568;
        int _425 = 0;
        for (;;)
        {
            bool _436;
            if (_425 < 4)
            {
                _436 = _425 < roomCount;
            }
            else
            {
                _436 = false;
            }
            if (_436)
            {
                bool _452;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_425].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _452 = all(lessThan(pass_TEXCOORD0, roomHigh[_425].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _452 = false;
                }
                if (_452)
                {
                    float _459 = _398.x;
                    float _466;
                    if (_459 < 0.0)
                    {
                        _466 = min(_459, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _466 = max(_459, 9.9999997473787516355514526367188e-06);
                    }
                    float _467 = _398.y;
                    float _474;
                    if (_467 < 0.0)
                    {
                        _474 = min(_467, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _474 = max(_467, 9.9999997473787516355514526367188e-06);
                    }
                    float _475 = _398.z;
                    float _482;
                    if (_475 < 0.0)
                    {
                        _482 = min(_475, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _482 = max(_475, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _483 = vec3(_466, _474, _482);
                    vec3 _491 = max((roomLow[_425].xyz - pass_TEXCOORD0) / _483, (roomHigh[_425].xyz - pass_TEXCOORD0) / _483);
                    vec3 _504 = normalize((pass_TEXCOORD0 + (_483 * max(min(_491.x, min(_491.y, _491.z)), 0.0))) - roomPlace[_425].xyz);
                    float _508 = exp2(-floor((clamp((_311 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _515 = reflectionSize * _508;
                    vec3 _525 = _504 / vec3((abs(_504.x) + abs(_504.y)) + abs(_504.z));
                    vec2 _543;
                    if (_525.y >= 0.0)
                    {
                        _543 = _525.xz;
                    }
                    else
                    {
                        _543 = (vec2(1.0) - abs(_525.zx)) * vec2((_525.x < 0.0) ? (-1.0) : 1.0, (_525.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _567 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _508), float(_425)) + ((((((_543 * 0.5) + vec2(0.5)) * (_515 - 2.0)) + vec2(1.0)) / vec2(_515)) * _508)) / vec2(2.0, float(roomCount)), 0.0).xyz * mix(1.0, _395, clamp(_311 * 2.0, 0.0, 1.0));
                    _568 = true;
                    break;
                }
                _425++;
                continue;
            }
            else
            {
                _567 = _174;
                _568 = false;
                break;
            }
        }
        if (_568)
        {
            _620 = _567;
            break;
        }
        vec3 _618;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _577 = _398 * _398;
                _618 = (((ambientCube[int(_398.x < 0.0)] * _577.x) + (ambientCube[(_398.y < 0.0) ? 3 : 2] * _577.y)) + (ambientCube[(_398.z < 0.0) ? 5 : 4] * _577.z)).xyz;
                break;
            }
            float _606 = _398.y;
            _618 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_606, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _321, 0.0199999995529651641845703125 + _321, _606)));
            break;
        } while(false);
        _620 = _618 * _395;
        break;
    } while(false);
    vec3 _623 = ((_396 * _313) + (_620 * ((_315 * _411.x) + vec3(_411.y * clamp(50.0 * _315.y, 0.0, 1.0))))) * _245;
    vec3 _800;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _633 = normalize(_320 + _211);
        vec3 _634 = cross(_297, _633);
        float _636 = clamp(dot(_320, _633), 0.0, 1.0);
        float _639 = clamp(dot(_297, _633), 0.0, 1.0) * _322;
        float _643 = _322 / (dot(_634, _634) + (_639 * _639));
        float _796;
        do
        {
            vec3 _664 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _665 = dFdx(_664);
            vec3 _666 = dFdy(_664);
            if (shadowsEnabled == 0)
            {
                _796 = 0.0;
                break;
            }
            float _672 = dot(_207, _320);
            if (_672 <= 0.0)
            {
                _796 = 1.0;
                break;
            }
            float _676 = _664.z;
            bool _683;
            if (_676 <= 1.0)
            {
                _683 = any(lessThan(_664.xy, vec2(0.0)));
            }
            else
            {
                _683 = true;
            }
            bool _690;
            if (!_683)
            {
                _690 = any(greaterThan(_664.xy, vec2(1.0)));
            }
            else
            {
                _690 = true;
            }
            if (_690)
            {
                _796 = 0.0;
                break;
            }
            float _704 = _676 - (shadowTexelDepth * (1.0 + (2.5 * min(sqrt(1.0 - min(_672 * _672, 1.0)) / _672, 8.0))));
            float _707 = shadowTexel * 0.75;
            vec2 _715 = abs(_665.xy) + abs(_666.xy);
            float _719 = max(max(_715.x, _715.y), 1.0000000116860974230803549289703e-07);
            float _722 = min(1.0, (10.0 * shadowTexel) / _719);
            float _723 = 0.560000002384185791015625 * _722;
            vec3 _724 = _665 * _723;
            float _725 = 0.189999997615814208984375 * _722;
            vec3 _726 = _665 * _725;
            vec3 _727 = _666 * _723;
            vec3 _728 = _666 * _725;
            float _730 = shadowTexel * (-0.75);
            vec3 _732 = (_726 + _727) + vec3(_730, _730, 0.0);
            vec2 _735 = vec3(_664.xy, _704).xy;
            vec3 _745 = (_724 - _728) + vec3(_707, _730, 0.0);
            vec3 _758 = (_728 - _724) + vec3(_730, _707, 0.0);
            vec3 _771 = (vec3(_707, _707, 0.0) - _726) - _727;
            float _783 = 2.5 * shadowTexel;
            _796 = 1.0 - clamp(((((((texture(shadowMap, vec3(_735 + _732.xy, _704 + min(_732.z, 0.0))) + texture(shadowMap, vec3(_735 + _745.xy, _704 + min(_745.z, 0.0)))) + texture(shadowMap, vec3(_735 + _758.xy, _704 + min(_758.z, 0.0)))) + texture(shadowMap, vec3(_735 + _771.xy, _704 + min(_771.z, 0.0)))) * 0.25) - 0.5) * mix(1.0, _783 / clamp(1.5 * _719, shadowTexel * 0.3125, _783), shadowSharpness)) + 0.5, 0.0, 1.0);
            break;
        } while(false);
        _800 = _623 + (((sunColor * clamp(dot(_297, _320), 0.0, 1.0)) * (_313 + (_315 * min((_643 * _643) / (max(_636 * _636, 0.100000001490116119384765625) * ((_322 * 4.0) + 2.0)), 64.0)))) * (1.0 - _796));
    }
    else
    {
        _800 = _623;
    }
    vec3 _802;
    _802 = _800;
    vec3 _803;
    int _805 = 0;
    for (;;)
    {
        bool _815;
        if (_805 < 32)
        {
            _815 = _805 < lightCount;
        }
        else
        {
            _815 = false;
        }
        if (_815)
        {
            vec3 _820 = lightPlace[_805].xyz - pass_TEXCOORD0;
            float _821 = dot(_820, _820);
            float _824 = lightPlace[_805].w * lightPlace[_805].w;
            if (_821 < _824)
            {
                int _835 = int(lightColor[_805].w);
                int _836 = _835 & 3;
                vec3 _849;
                if (_836 >= 2)
                {
                    _849 = _820 + (lightSide[_805].xyz * clamp((-dot(_820, lightSide[_805].xyz)) / max(dot(lightSide[_805].xyz, lightSide[_805].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _849 = _820;
                }
                float _850 = dot(_849, _849);
                vec3 _853 = _849 * inversesqrt(max(_850, 9.9999999747524270787835121154785e-07));
                float _854 = _821 / _824;
                float _857 = clamp(1.0 - (_854 * _854), 0.0, 1.0);
                float _863 = (_857 * _857) / max(_850, max(lightAim[_805].w * lightAim[_805].w, 0.00999999977648258209228515625));
                float _887;
                if (_836 == 1)
                {
                    float _875 = clamp((dot(-_853, lightAim[_805].xyz) - lightSide[_805].x) * lightSide[_805].y, 0.0, 1.0);
                    _887 = _863 * (_875 * _875);
                }
                else
                {
                    float _886;
                    if (_836 == 2)
                    {
                        _886 = _863 * clamp(-dot(_853, lightAim[_805].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _886 = _863;
                    }
                    _887 = _886;
                }
                bvec3 _890 = bvec3((_835 & 64) != 0);
                vec3 _898 = normalize(_853 + _211);
                vec3 _899 = cross(_297, _898);
                float _901 = clamp(dot(_853, _898), 0.0, 1.0);
                float _904 = clamp(dot(_297, _898), 0.0, 1.0) * _322;
                float _908 = _322 / (dot(_899, _899) + (_904 * _904));
                _803 = _802 + ((min(lightColor[_805].xyz * _887, vec3(1000.0)) * clamp(dot(_297, _853), 0.0, 1.0)) * (vec3(_890.x ? vec3(0.0).x : _313.x, _890.y ? vec3(0.0).y : _313.y, _890.z ? vec3(0.0).z : _313.z) + (_315 * min((_908 * _908) / (max(_901 * _901, 0.100000001490116119384765625) * ((_322 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _803 = _802;
            }
            _802 = _803;
            _805++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _940;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _933 = texture(texture5, pass_TEXCOORD1).xyz;
        _940 = surfaceGlow.xyz * (_933 * ((_933 * ((_933 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _940 = surfaceGlow.xyz;
    }
    vec3 _944 = (_802 + _940) * exposure;
    vec3 _982;
    if (isUnbounded != 0)
    {
        _982 = _944;
    }
    else
    {
        vec3 _981;
        do
        {
            float _957 = max(_944.x, max(_944.y, _944.z));
            if (_957 < 0.7599999904632568359375)
            {
                _981 = _944;
                break;
            }
            float _963 = 1.0 - (0.0576000027358531951904296875 / (_957 + (-0.519999980926513671875)));
            _981 = mix(mix(vec3(_963), (_944 * _963) / vec3(_957), vec3(1.0 / ((0.1500000059604644775390625 * (_957 - _963)) + 1.0))), mix(_944, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_944, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _944)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _982 = _981;
    }
    finalColor = vec4(max((pow(max(_982, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _196.w);
}
