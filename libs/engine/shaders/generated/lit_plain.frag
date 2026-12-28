// Made from lit_plain.frag.hlsl by tools/build_shaders.py; edit that file instead. f2c8e7ff25c136da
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
uniform vec2 shadowSpace;
uniform vec4 shadowAreas[4];
uniform int shadowCount;
uniform int softShadows;
uniform int roomCount;
uniform float reflectionSize;
uniform float reflectionRows;
uniform int skyRow;
uniform float surfaceDullness;
uniform float surfaceMoreSky;
uniform vec4 roomPlace[4];
uniform vec4 roomLow[4];
uniform vec4 roomHigh[4];
uniform vec4 lightShadowPlace[8];
uniform vec4 cloudShadePlace;
uniform vec4 cloudShadeLook;
uniform vec4 capsuleFrom[96];
uniform vec4 capsuleTo[96];
uniform vec4 capsuleBodies[16];
uniform vec4 capsuleParts[16];
uniform int capsuleCount;
uniform vec3 patchCentre;
uniform float patchCell;
uniform vec4 mistAcross;
uniform vec4 mistUpward;
uniform vec4 mistAhead;
uniform vec4 mistTile;
uniform vec3 mistEye;
uniform float mistSpare;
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
uniform vec3 airHides;
uniform float airThinning;
uniform vec3 airEven;
uniform float airFloor;
uniform vec3 airForward;
uniform float airAhead;
uniform vec3 airAround;
uniform float airSpare;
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
uniform sampler2D cloudShadeMap;
uniform sampler2D texture5;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _208 = texture(texture0, pass_TEXCOORD1);
    vec4 _213 = (_208 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _214 = _213.xyz;
    vec3 _219 = _214 * ((_214 * ((_214 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _224 = normalize(pass_TEXCOORD3);
    vec3 _228 = normalize(viewPos - pass_TEXCOORD0);
    float _241;
    if ((surfaceMaps & 1) != 0)
    {
        _241 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _241 = surfaceNumbers.x;
    }
    float _252;
    if ((surfaceMaps & 4) != 0)
    {
        _252 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _252 = surfaceNumbers.y;
    }
    float _262;
    if ((surfaceMaps & 8) != 0)
    {
        _262 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _262 = 1.0;
    }
    vec3 _314;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _277 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _278 = dFdx(pass_TEXCOORD1);
        vec2 _279 = dFdy(pass_TEXCOORD1);
        vec3 _280 = dFdx(pass_TEXCOORD0);
        vec3 _282 = cross(dFdy(pass_TEXCOORD0), _224);
        vec3 _283 = cross(_224, _280);
        vec3 _288 = (_282 * _278.x) + (_283 * _279.x);
        vec3 _293 = (_282 * _278.y) + (_283 * _279.y);
        float _302 = inversesqrt(max(max(dot(_288, _288), dot(_293, _293)), 9.9999996826552253889678874634872e-21)) * ((dot(_280, _282) < 0.0) ? (-1.0) : 1.0);
        _314 = normalize((((_288 * _302) * _277.x) - ((_293 * _302) * _277.y)) + (_224 * _277.z));
    }
    else
    {
        _314 = _224;
    }
    float _315 = clamp(_252, 0.07999999821186065673828125, 1.0);
    vec3 _316 = dFdx(_314);
    vec3 _317 = dFdy(_314);
    float _322 = _315 * _315;
    float _328 = sqrt(sqrt(clamp((_322 * _322) + min(0.25 * (dot(_316, _316) + dot(_317, _317)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _330 = _219 * (1.0 - _241);
    vec3 _337 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _219, vec3(_241));
    vec3 _342 = normalize(sunDirection);
    float _343 = _328 * _328;
    float _344 = max(_343, 0.02999999932944774627685546875);
    vec3 _345 = _314 * _314;
    float _351 = _345.x;
    float _358 = _345.y;
    float _366 = _345.z;
    vec3 _369 = (((ambientCube[int(_314.x < 0.0)] * _351) + (ambientCube[(_314.y < 0.0) ? 3 : 2] * _358)) + (ambientCube[(_314.z < 0.0) ? 5 : 4] * _366)).xyz;
    float _417;
    vec3 _418;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _378 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _383 = _224 * _224;
        vec3 _411 = ((_378 * _378) * bakedRange) * clamp(_369 / max((((ambientCube[int(_224.x < 0.0)] * _383.x) + (ambientCube[(_224.y < 0.0) ? 3 : 2] * _383.y)) + (ambientCube[(_224.z < 0.0) ? 5 : 4] * _383.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _417 = clamp(dot(_411, vec3(0.333000004291534423828125)) / max(dot(_369, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _418 = _411;
    }
    else
    {
        _417 = 1.0;
        _418 = _369;
    }
    vec3 _424 = reflect(-_228, _314);
    vec4 _426 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _328) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _427 = _426.x;
    vec2 _437 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_427 * _427, exp2((-9.27999973297119140625) * max(dot(_314, _228), 0.001000000047497451305389404296875))) * _427) + _426.y)) + _426.zw;
    vec3 _496;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _455 = _424 * _424;
            _496 = (((ambientCube[int(_424.x < 0.0)] * _455.x) + (ambientCube[(_424.y < 0.0) ? 3 : 2] * _455.y)) + (ambientCube[(_424.z < 0.0) ? 5 : 4] * _455.z)).xyz;
            break;
        }
        float _484 = _424.y;
        _496 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_484, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _343, 0.0199999995529651641845703125 + _343, _484)));
        break;
    } while(false);
    vec3 _500 = (((_418 * (1.0 + surfaceMoreSky)) * _330) + ((_496 * _417) * ((_337 * _437.x) + vec3(_437.y * clamp(50.0 * _337.y, 0.0, 1.0))))) * _262;
    vec3 _532;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _506 = -_314;
        _532 = _500 + ((((((ambientCube[int(_506.x < 0.0)] * _351) + (ambientCube[(_506.y < 0.0) ? 3 : 2] * _358)) + (ambientCube[(_506.z < 0.0) ? 5 : 4] * _366)).xyz * surfaceGlow.w) * _330) * _262);
    }
    else
    {
        _532 = _500;
    }
    vec3 _861;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _778;
        do
        {
            vec3 _547 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _548 = dFdx(_547);
            vec3 _549 = dFdy(_547);
            if (shadowsEnabled == 0)
            {
                _778 = 0.0;
                break;
            }
            float _555 = dot(_224, _342);
            if (_555 <= 0.0)
            {
                _778 = 1.0;
                break;
            }
            float _559 = _547.z;
            if (_559 > 1.0)
            {
                _778 = 0.0;
                break;
            }
            float _566 = 1.0 - (32.0 * shadowTexel);
            vec2 _570 = _547.xy - vec2(0.5);
            vec2 _575 = abs((_570 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _579 = max(_575.x, _575.y) * 2.0;
            bool _586;
            if (_579 >= _566)
            {
                _586 = shadowCount > 1;
            }
            else
            {
                _586 = false;
            }
            int _587 = int(_586);
            bool _588 = false;
            bool _589 = true;
            float _605;
            if (!_586)
            {
                _605 = _579;
            }
            else
            {
                vec2 _600 = abs((_570 * shadowAreas[1].x) + shadowAreas[1].yz);
                _605 = max(_600.x, _600.y) * 2.0;
            }
            if (_605 >= _566)
            {
                _778 = 0.0;
                break;
            }
            float _614 = _548.x;
            float _615 = _549.y;
            float _617 = _548.y;
            float _618 = _549.x;
            float _621 = _548.z;
            float _623 = _549.z;
            vec3 _653 = vec3(_548.xy * shadowAreas[_587].x, _621);
            vec3 _658 = vec3(_549.xy * shadowAreas[_587].x, _623);
            int _661 = 0;
            int _662 = 0;
            float _668 = shadowTexel * 0.75;
            float _669 = _559 - ((shadowTexelDepth / shadowAreas[_587].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_555 * _555, 1.0)) / _555, ((length(vec2((_621 * _615) - (_617 * _623), (_614 * _623) - (_621 * _618))) / max(abs((_614 * _615) - (_617 * _618)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _675 = abs(_653.xy) + abs(_658.xy);
            float _679 = max(max(_675.x, _675.y), 1.0000000116860974230803549289703e-07);
            float _682 = min(1.0, (10.0 * shadowTexel) / _679);
            float _683 = 0.560000002384185791015625 * _682;
            vec3 _684 = _653 * _683;
            float _685 = 0.189999997615814208984375 * _682;
            vec3 _686 = _653 * _685;
            vec3 _687 = _658 * _683;
            vec3 _688 = _658 * _685;
            float _690 = shadowTexel * (-0.75);
            vec3 _692 = (_686 + _687) + vec3(_690, _690, 0.0);
            vec2 _696 = vec2(float(_587 - 2 * (_587 / 2)), 0.0) + vec3(((_570 * shadowAreas[_587].x) + vec2(0.5)) + shadowAreas[_587].yz, _669).xy;
            vec3 _709 = (_684 - _688) + vec3(_668, _690, 0.0);
            vec3 _723 = (_688 - _684) + vec3(_690, _668, 0.0);
            vec3 _737 = (vec3(_668, _668, 0.0) - _686) - _687;
            float _750 = 2.5 * shadowTexel;
            float _761 = clamp(((((((textureLod(shadowMap, vec3((_696 + _692.xy) * shadowSpace, _669 + min(_692.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_696 + _709.xy) * shadowSpace, _669 + min(_709.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_696 + _723.xy) * shadowSpace, _669 + min(_723.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_696 + _737.xy) * shadowSpace, _669 + min(_737.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _750 / clamp(1.5 * _679, shadowTexel * 0.3125, _750), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _762 = 2;
            int _763 = 1;
            float _777;
            if ((_586 ? 2 : 1) < shadowCount)
            {
                _777 = 1.0 - _761;
            }
            else
            {
                _777 = (1.0 - _761) * clamp((_566 - _605) * 8.3333339691162109375, 0.0, 1.0);
            }
            _778 = _777;
            break;
        } while(false);
        float _780 = dot(_314, _342);
        vec3 _783 = normalize(_342 + _228);
        vec3 _784 = cross(_314, _783);
        float _786 = clamp(dot(_342, _783), 0.0, 1.0);
        float _789 = clamp(dot(_314, _783), 0.0, 1.0) * _344;
        float _793 = _344 / (dot(_784, _784) + (_789 * _789));
        float _857;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _857 = 1.0;
                break;
            }
            vec2 _834 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _836 = abs(_834 - vec2(0.5));
            _857 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _834, 0.0).x, clamp((0.5 - max(_836.x, _836.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _861 = _532 + ((((sunColor * clamp(_780, 0.0, 1.0)) * (_330 + (_337 * min((_793 * _793) / (max(_786 * _786, 0.100000001490116119384765625) * ((_344 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _330) * (surfaceGlow.w * clamp(-_780, 0.0, 1.0)))) * ((1.0 - _778) * _857));
    }
    else
    {
        _861 = _532;
    }
    vec3 _863;
    _863 = _861;
    vec3 _864;
    int _866 = 0;
    for (;;)
    {
        bool _876;
        if (_866 < 32)
        {
            _876 = _866 < lightCount;
        }
        else
        {
            _876 = false;
        }
        if (_876)
        {
            vec3 _881 = lightPlace[_866].xyz - pass_TEXCOORD0;
            float _882 = dot(_881, _881);
            float _885 = lightPlace[_866].w * lightPlace[_866].w;
            if (_882 < _885)
            {
                int _897 = int(lightColor[_866].w) & 3;
                vec3 _910;
                if (_897 >= 2)
                {
                    _910 = _881 + (lightSide[_866].xyz * clamp((-dot(_881, lightSide[_866].xyz)) / max(dot(lightSide[_866].xyz, lightSide[_866].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _910 = _881;
                }
                float _911 = dot(_910, _910);
                vec3 _914 = _910 * inversesqrt(max(_911, 9.9999999747524270787835121154785e-07));
                float _915 = _882 / _885;
                float _918 = clamp(1.0 - (_915 * _915), 0.0, 1.0);
                float _924 = (_918 * _918) / max(_911, max(lightAim[_866].w * lightAim[_866].w, 0.00999999977648258209228515625));
                float _948;
                if (_897 == 1)
                {
                    float _936 = clamp((dot(-_914, lightAim[_866].xyz) - lightSide[_866].x) * lightSide[_866].y, 0.0, 1.0);
                    _948 = _924 * (_936 * _936);
                }
                else
                {
                    float _947;
                    if (_897 == 2)
                    {
                        _947 = _924 * clamp(-dot(_914, lightAim[_866].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _947 = _924;
                    }
                    _948 = _947;
                }
                bvec3 _957 = bvec3((int(lightColor[_866].w) & 64) != 0);
                vec3 _962 = normalize(_914 + _228);
                vec3 _963 = cross(_314, _962);
                float _965 = clamp(dot(_914, _962), 0.0, 1.0);
                float _968 = clamp(dot(_314, _962), 0.0, 1.0) * _344;
                float _972 = _344 / (dot(_963, _963) + (_968 * _968));
                _864 = _863 + ((min(lightColor[_866].xyz * _948, vec3(1000.0)) * clamp(dot(_314, _914), 0.0, 1.0)) * (vec3(_957.x ? vec3(0.0).x : _330.x, _957.y ? vec3(0.0).y : _330.y, _957.z ? vec3(0.0).z : _330.z) + (_337 * min((_972 * _972) / (max(_965 * _965, 0.100000001490116119384765625) * ((_344 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _864 = _863;
            }
            _863 = _864;
            _866++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1004;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _997 = texture(texture5, pass_TEXCOORD1).xyz;
        _1004 = surfaceGlow.xyz * (_997 * ((_997 * ((_997 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1004 = surfaceGlow.xyz;
    }
    vec3 _1008 = (_863 + _1004) * exposure;
    vec3 _1081;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1081 = _1008;
            break;
        }
        vec3 _1016 = pass_TEXCOORD0 - viewPos;
        float _1018 = max(length(_1016), 0.001000000047497451305389404296875);
        float _1020 = dot(_1016, sunDirection) / _1018;
        float _1023 = airAhead * airAhead;
        float _1029 = inversesqrt(max((1.0 + _1023) - ((2.0 * airAhead) * _1020), 9.9999997473787516355514526367188e-05));
        float _1058 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1061 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1062 = _1061 - _1058;
        float _1076;
        if (abs(_1062) > 0.001000000047497451305389404296875)
        {
            _1076 = (exp(-_1058) - exp(-_1061)) / _1062;
        }
        else
        {
            _1076 = exp(-_1058);
        }
        _1081 = mix(((airEven * (1.0 + (_1020 * _1020))) + (airForward * ((((1.0 - _1023) * _1029) * _1029) * _1029))) + airAround, _1008, exp((-airHides) * (_1018 * _1076)));
        break;
    } while(false);
    vec3 _1119;
    if (isUnbounded != 0)
    {
        _1119 = _1081;
    }
    else
    {
        vec3 _1118;
        do
        {
            float _1094 = max(_1081.x, max(_1081.y, _1081.z));
            if (_1094 < 0.7599999904632568359375)
            {
                _1118 = _1081;
                break;
            }
            float _1100 = 1.0 - (0.0576000027358531951904296875 / (_1094 + (-0.519999980926513671875)));
            _1118 = mix(mix(vec3(_1100), (_1081 * _1100) / vec3(_1094), vec3(1.0 / ((0.1500000059604644775390625 * (_1094 - _1100)) + 1.0))), mix(_1081, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1081, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1081)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1119 = _1118;
    }
    vec3 _1191;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1191 = _1119;
            break;
        }
        vec3 _1127 = pass_TEXCOORD0 - viewPos;
        float _1132 = sqrt(dot(_1127, _1127) * dot(sunDirection.xz, sunDirection.xz));
        float _1141;
        if (_1132 > 9.9999997473787516355514526367188e-05)
        {
            _1141 = clamp(dot(_1127.xz, sunDirection.xz) / _1132, 0.0, 1.0);
        }
        else
        {
            _1141 = 0.0;
        }
        float _1168 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1171 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1172 = _1171 - _1168;
        float _1186;
        if (abs(_1172) > 0.001000000047497451305389404296875)
        {
            _1186 = (exp(-_1168) - exp(-_1171)) / _1172;
        }
        else
        {
            _1186 = exp(-_1168);
        }
        _1191 = mix(mix(fogColor, fogSunColor, vec3(_1141)) + (fogGlow * pow(clamp(dot(normalize(_1127), sunDirection), 0.0, 1.0), 12.0)), _1119, vec3(exp(((-fogThickness) * length(_1127)) * _1186)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1191, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _213.w);
}
