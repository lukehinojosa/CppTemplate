// Made from lit_plain.frag.hlsl by tools/build_shaders.py; edit that file instead. e9119e05d424c7fc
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
INSIDE in vec4 pass_TEXCOORD2;
INSIDE in vec3 pass_TEXCOORD3;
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
        vec3 _278 = dFdx(pass_TEXCOORD0);
        vec2 _280 = dFdx(pass_TEXCOORD1);
        vec2 _281 = dFdy(pass_TEXCOORD1);
        vec3 _282 = cross(dFdy(pass_TEXCOORD0), _224);
        vec3 _283 = cross(_224, _278);
        vec3 _288 = (_282 * _280.x) + (_283 * _281.x);
        vec3 _293 = (_282 * _280.y) + (_283 * _281.y);
        float _302 = inversesqrt(max(max(dot(_288, _288), dot(_293, _293)), 9.9999996826552253889678874634872e-21)) * ((dot(_278, _282) < 0.0) ? (-1.0) : 1.0);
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
    vec3 _332 = mix(vec3(0.039999999105930328369140625), _219, vec3(_241));
    vec3 _337 = normalize(sunDirection);
    float _338 = _328 * _328;
    float _339 = max(_338, 0.02999999932944774627685546875);
    vec3 _340 = _314 * _314;
    vec3 _364 = (((ambientCube[int(_314.x < 0.0)] * _340.x) + (ambientCube[(_314.y < 0.0) ? 3 : 2] * _340.y)) + (ambientCube[(_314.z < 0.0) ? 5 : 4] * _340.z)).xyz;
    float _412;
    vec3 _413;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _373 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _378 = _224 * _224;
        vec3 _406 = ((_373 * _373) * bakedRange) * clamp(_364 / max((((ambientCube[int(_224.x < 0.0)] * _378.x) + (ambientCube[(_224.y < 0.0) ? 3 : 2] * _378.y)) + (ambientCube[(_224.z < 0.0) ? 5 : 4] * _378.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _412 = clamp(dot(_406, vec3(0.333000004291534423828125)) / max(dot(_364, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _413 = _406;
    }
    else
    {
        _412 = 1.0;
        _413 = _364;
    }
    vec3 _415 = reflect(-_228, _314);
    vec4 _417 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _328) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _418 = _417.x;
    vec2 _428 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_418 * _418, exp2((-9.27999973297119140625) * max(dot(_314, _228), 0.001000000047497451305389404296875))) * _418) + _417.y)) + _417.zw;
    vec3 _487;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _446 = _415 * _415;
            _487 = (((ambientCube[int(_415.x < 0.0)] * _446.x) + (ambientCube[(_415.y < 0.0) ? 3 : 2] * _446.y)) + (ambientCube[(_415.z < 0.0) ? 5 : 4] * _446.z)).xyz;
            break;
        }
        float _475 = _415.y;
        _487 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_475, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _338, 0.0199999995529651641845703125 + _338, _475)));
        break;
    } while(false);
    vec3 _491 = ((_413 * _330) + ((_487 * _412) * ((_332 * _428.x) + vec3(_428.y * clamp(50.0 * _332.y, 0.0, 1.0))))) * _262;
    vec3 _814;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _737;
        do
        {
            vec3 _506 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _507 = dFdx(_506);
            vec3 _508 = dFdy(_506);
            if (shadowsEnabled == 0)
            {
                _737 = 0.0;
                break;
            }
            float _514 = dot(_224, _337);
            if (_514 <= 0.0)
            {
                _737 = 1.0;
                break;
            }
            float _518 = _506.z;
            if (_518 > 1.0)
            {
                _737 = 0.0;
                break;
            }
            float _525 = 1.0 - (32.0 * shadowTexel);
            vec2 _529 = _506.xy - vec2(0.5);
            vec2 _534 = abs((_529 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _538 = max(_534.x, _534.y) * 2.0;
            bool _545;
            if (_538 >= _525)
            {
                _545 = shadowCount > 1;
            }
            else
            {
                _545 = false;
            }
            int _546 = int(_545);
            bool _547 = false;
            bool _548 = true;
            float _564;
            if (!_545)
            {
                _564 = _538;
            }
            else
            {
                vec2 _559 = abs((_529 * shadowAreas[1].x) + shadowAreas[1].yz);
                _564 = max(_559.x, _559.y) * 2.0;
            }
            if (_564 >= _525)
            {
                _737 = 0.0;
                break;
            }
            float _573 = _507.x;
            float _574 = _508.y;
            float _576 = _507.y;
            float _577 = _508.x;
            float _580 = _507.z;
            float _582 = _508.z;
            vec3 _612 = vec3(_507.xy * shadowAreas[_546].x, _580);
            vec3 _617 = vec3(_508.xy * shadowAreas[_546].x, _582);
            int _620 = 0;
            int _621 = 0;
            float _627 = shadowTexel * 0.75;
            float _628 = _518 - ((shadowTexelDepth / shadowAreas[_546].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_514 * _514, 1.0)) / _514, ((length(vec2((_580 * _574) - (_576 * _582), (_573 * _582) - (_580 * _577))) / max(abs((_573 * _574) - (_576 * _577)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _634 = abs(_612.xy) + abs(_617.xy);
            float _638 = max(max(_634.x, _634.y), 1.0000000116860974230803549289703e-07);
            float _641 = min(1.0, (10.0 * shadowTexel) / _638);
            float _642 = 0.560000002384185791015625 * _641;
            vec3 _643 = _612 * _642;
            float _644 = 0.189999997615814208984375 * _641;
            vec3 _645 = _612 * _644;
            vec3 _646 = _617 * _642;
            vec3 _647 = _617 * _644;
            float _649 = shadowTexel * (-0.75);
            vec3 _651 = (_645 + _646) + vec3(_649, _649, 0.0);
            vec2 _655 = vec2(float(_546 - 2 * (_546 / 2)), 0.0) + vec3(((_529 * shadowAreas[_546].x) + vec2(0.5)) + shadowAreas[_546].yz, _628).xy;
            vec3 _668 = (_643 - _647) + vec3(_627, _649, 0.0);
            vec3 _682 = (_647 - _643) + vec3(_649, _627, 0.0);
            vec3 _696 = (vec3(_627, _627, 0.0) - _645) - _646;
            float _709 = 2.5 * shadowTexel;
            float _720 = clamp(((((((textureLod(shadowMap, vec3((_655 + _651.xy) * shadowSpace, _628 + min(_651.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_655 + _668.xy) * shadowSpace, _628 + min(_668.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_655 + _682.xy) * shadowSpace, _628 + min(_682.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_655 + _696.xy) * shadowSpace, _628 + min(_696.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _709 / clamp(1.5 * _638, shadowTexel * 0.3125, _709), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _721 = 2;
            int _722 = 1;
            float _736;
            if ((_545 ? 2 : 1) < shadowCount)
            {
                _736 = 1.0 - _720;
            }
            else
            {
                _736 = (1.0 - _720) * clamp((_525 - _564) * 8.3333339691162109375, 0.0, 1.0);
            }
            _737 = _736;
            break;
        } while(false);
        vec3 _742 = normalize(_337 + _228);
        vec3 _743 = cross(_314, _742);
        float _745 = clamp(dot(_337, _742), 0.0, 1.0);
        float _748 = clamp(dot(_314, _742), 0.0, 1.0) * _339;
        float _752 = _339 / (dot(_743, _743) + (_748 * _748));
        float _810;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _810 = 1.0;
                break;
            }
            vec2 _787 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _789 = abs(_787 - vec2(0.5));
            _810 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _787, 0.0).x, clamp((0.5 - max(_789.x, _789.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _814 = _491 + (((sunColor * clamp(dot(_314, _337), 0.0, 1.0)) * (_330 + (_332 * min((_752 * _752) / (max(_745 * _745, 0.100000001490116119384765625) * ((_339 * 4.0) + 2.0)), 64.0)))) * ((1.0 - _737) * _810));
    }
    else
    {
        _814 = _491;
    }
    vec3 _816;
    _816 = _814;
    vec3 _817;
    int _819 = 0;
    for (;;)
    {
        bool _829;
        if (_819 < 32)
        {
            _829 = _819 < lightCount;
        }
        else
        {
            _829 = false;
        }
        if (_829)
        {
            vec3 _834 = lightPlace[_819].xyz - pass_TEXCOORD0;
            float _835 = dot(_834, _834);
            float _838 = lightPlace[_819].w * lightPlace[_819].w;
            if (_835 < _838)
            {
                int _849 = int(lightColor[_819].w);
                int _850 = _849 & 3;
                vec3 _863;
                if (_850 >= 2)
                {
                    _863 = _834 + (lightSide[_819].xyz * clamp((-dot(_834, lightSide[_819].xyz)) / max(dot(lightSide[_819].xyz, lightSide[_819].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _863 = _834;
                }
                float _864 = dot(_863, _863);
                vec3 _867 = _863 * inversesqrt(max(_864, 9.9999999747524270787835121154785e-07));
                float _868 = _835 / _838;
                float _871 = clamp(1.0 - (_868 * _868), 0.0, 1.0);
                float _877 = (_871 * _871) / max(_864, max(lightAim[_819].w * lightAim[_819].w, 0.00999999977648258209228515625));
                float _901;
                if (_850 == 1)
                {
                    float _889 = clamp((dot(-_867, lightAim[_819].xyz) - lightSide[_819].x) * lightSide[_819].y, 0.0, 1.0);
                    _901 = _877 * (_889 * _889);
                }
                else
                {
                    float _900;
                    if (_850 == 2)
                    {
                        _900 = _877 * clamp(-dot(_867, lightAim[_819].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _900 = _877;
                    }
                    _901 = _900;
                }
                bvec3 _904 = bvec3((_849 & 64) != 0);
                vec3 _912 = normalize(_867 + _228);
                vec3 _913 = cross(_314, _912);
                float _915 = clamp(dot(_867, _912), 0.0, 1.0);
                float _918 = clamp(dot(_314, _912), 0.0, 1.0) * _339;
                float _922 = _339 / (dot(_913, _913) + (_918 * _918));
                _817 = _816 + ((min(lightColor[_819].xyz * _901, vec3(1000.0)) * clamp(dot(_314, _867), 0.0, 1.0)) * (vec3(_904.x ? vec3(0.0).x : _330.x, _904.y ? vec3(0.0).y : _330.y, _904.z ? vec3(0.0).z : _330.z) + (_332 * min((_922 * _922) / (max(_915 * _915, 0.100000001490116119384765625) * ((_339 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _817 = _816;
            }
            _816 = _817;
            _819++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _954;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _947 = texture(texture5, pass_TEXCOORD1).xyz;
        _954 = surfaceGlow.xyz * (_947 * ((_947 * ((_947 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _954 = surfaceGlow.xyz;
    }
    vec3 _958 = (_816 + _954) * exposure;
    vec3 _1031;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1031 = _958;
            break;
        }
        vec3 _966 = pass_TEXCOORD0 - viewPos;
        float _968 = max(length(_966), 0.001000000047497451305389404296875);
        float _970 = dot(_966, sunDirection) / _968;
        float _973 = airAhead * airAhead;
        float _979 = inversesqrt(max((1.0 + _973) - ((2.0 * airAhead) * _970), 9.9999997473787516355514526367188e-05));
        float _1008 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1011 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1012 = _1011 - _1008;
        float _1026;
        if (abs(_1012) > 0.001000000047497451305389404296875)
        {
            _1026 = (exp(-_1008) - exp(-_1011)) / _1012;
        }
        else
        {
            _1026 = exp(-_1008);
        }
        _1031 = mix(((airEven * (1.0 + (_970 * _970))) + (airForward * ((((1.0 - _973) * _979) * _979) * _979))) + airAround, _958, exp((-airHides) * (_968 * _1026)));
        break;
    } while(false);
    vec3 _1069;
    if (isUnbounded != 0)
    {
        _1069 = _1031;
    }
    else
    {
        vec3 _1068;
        do
        {
            float _1044 = max(_1031.x, max(_1031.y, _1031.z));
            if (_1044 < 0.7599999904632568359375)
            {
                _1068 = _1031;
                break;
            }
            float _1050 = 1.0 - (0.0576000027358531951904296875 / (_1044 + (-0.519999980926513671875)));
            _1068 = mix(mix(vec3(_1050), (_1031 * _1050) / vec3(_1044), vec3(1.0 / ((0.1500000059604644775390625 * (_1044 - _1050)) + 1.0))), mix(_1031, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1031, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1031)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1069 = _1068;
    }
    vec3 _1141;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1141 = _1069;
            break;
        }
        vec3 _1077 = pass_TEXCOORD0 - viewPos;
        float _1082 = sqrt(dot(_1077, _1077) * dot(sunDirection.xz, sunDirection.xz));
        float _1091;
        if (_1082 > 9.9999997473787516355514526367188e-05)
        {
            _1091 = clamp(dot(_1077.xz, sunDirection.xz) / _1082, 0.0, 1.0);
        }
        else
        {
            _1091 = 0.0;
        }
        float _1118 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1121 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1122 = _1121 - _1118;
        float _1136;
        if (abs(_1122) > 0.001000000047497451305389404296875)
        {
            _1136 = (exp(-_1118) - exp(-_1121)) / _1122;
        }
        else
        {
            _1136 = exp(-_1118);
        }
        _1141 = mix(mix(fogColor, fogSunColor, vec3(_1091)) + (fogGlow * pow(clamp(dot(normalize(_1077), sunDirection), 0.0, 1.0), 12.0)), _1069, vec3(exp(((-fogThickness) * length(_1077)) * _1136)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1141, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _213.w);
}
