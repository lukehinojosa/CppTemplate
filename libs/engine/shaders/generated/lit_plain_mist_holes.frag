// Made from lit_plain_mist_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 0c38711c28440d43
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
uniform sampler2D mistMap;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _218 = texture(texture0, pass_TEXCOORD1);
    vec4 _223 = (_218 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _224 = _223.w;
    if (_224 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _230 = _223.xyz;
    vec3 _235 = _230 * ((_230 * ((_230 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _240 = normalize(pass_TEXCOORD3);
    vec3 _244 = normalize(viewPos - pass_TEXCOORD0);
    float _257;
    if ((surfaceMaps & 1) != 0)
    {
        _257 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _257 = surfaceNumbers.x;
    }
    float _268;
    if ((surfaceMaps & 4) != 0)
    {
        _268 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _268 = surfaceNumbers.y;
    }
    float _278;
    if ((surfaceMaps & 8) != 0)
    {
        _278 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _278 = 1.0;
    }
    vec3 _330;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _293 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _294 = dFdx(pass_TEXCOORD1);
        vec2 _295 = dFdy(pass_TEXCOORD1);
        vec3 _296 = dFdx(pass_TEXCOORD0);
        vec3 _298 = cross(dFdy(pass_TEXCOORD0), _240);
        vec3 _299 = cross(_240, _296);
        vec3 _304 = (_298 * _294.x) + (_299 * _295.x);
        vec3 _309 = (_298 * _294.y) + (_299 * _295.y);
        float _318 = inversesqrt(max(max(dot(_304, _304), dot(_309, _309)), 9.9999996826552253889678874634872e-21)) * ((dot(_296, _298) < 0.0) ? (-1.0) : 1.0);
        _330 = normalize((((_304 * _318) * _293.x) - ((_309 * _318) * _293.y)) + (_240 * _293.z));
    }
    else
    {
        _330 = _240;
    }
    float _331 = clamp(_268, 0.07999999821186065673828125, 1.0);
    vec3 _332 = dFdx(_330);
    vec3 _333 = dFdy(_330);
    float _338 = _331 * _331;
    float _344 = sqrt(sqrt(clamp((_338 * _338) + min(0.25 * (dot(_332, _332) + dot(_333, _333)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _346 = _235 * (1.0 - _257);
    vec3 _353 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _235, vec3(_257));
    vec3 _358 = normalize(sunDirection);
    float _359 = _344 * _344;
    float _360 = max(_359, 0.02999999932944774627685546875);
    vec3 _361 = _330 * _330;
    float _367 = _361.x;
    float _374 = _361.y;
    float _382 = _361.z;
    vec3 _385 = (((ambientCube[int(_330.x < 0.0)] * _367) + (ambientCube[(_330.y < 0.0) ? 3 : 2] * _374)) + (ambientCube[(_330.z < 0.0) ? 5 : 4] * _382)).xyz;
    float _433;
    vec3 _434;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _394 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _399 = _240 * _240;
        vec3 _427 = ((_394 * _394) * bakedRange) * clamp(_385 / max((((ambientCube[int(_240.x < 0.0)] * _399.x) + (ambientCube[(_240.y < 0.0) ? 3 : 2] * _399.y)) + (ambientCube[(_240.z < 0.0) ? 5 : 4] * _399.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _433 = clamp(dot(_427, vec3(0.333000004291534423828125)) / max(dot(_385, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _434 = _427;
    }
    else
    {
        _433 = 1.0;
        _434 = _385;
    }
    vec3 _440 = reflect(-_244, _330);
    vec4 _442 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _344) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _443 = _442.x;
    vec2 _453 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_443 * _443, exp2((-9.27999973297119140625) * max(dot(_330, _244), 0.001000000047497451305389404296875))) * _443) + _442.y)) + _442.zw;
    vec3 _512;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _471 = _440 * _440;
            _512 = (((ambientCube[int(_440.x < 0.0)] * _471.x) + (ambientCube[(_440.y < 0.0) ? 3 : 2] * _471.y)) + (ambientCube[(_440.z < 0.0) ? 5 : 4] * _471.z)).xyz;
            break;
        }
        float _500 = _440.y;
        _512 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_500, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _359, 0.0199999995529651641845703125 + _359, _500)));
        break;
    } while(false);
    vec3 _516 = (((_434 * (1.0 + surfaceMoreSky)) * _346) + ((_512 * _433) * ((_353 * _453.x) + vec3(_453.y * clamp(50.0 * _353.y, 0.0, 1.0))))) * _278;
    vec3 _548;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _522 = -_330;
        _548 = _516 + ((((((ambientCube[int(_522.x < 0.0)] * _367) + (ambientCube[(_522.y < 0.0) ? 3 : 2] * _374)) + (ambientCube[(_522.z < 0.0) ? 5 : 4] * _382)).xyz * surfaceGlow.w) * _346) * _278);
    }
    else
    {
        _548 = _516;
    }
    vec3 _877;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _794;
        do
        {
            vec3 _563 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _564 = dFdx(_563);
            vec3 _565 = dFdy(_563);
            if (shadowsEnabled == 0)
            {
                _794 = 0.0;
                break;
            }
            float _571 = dot(_240, _358);
            if (_571 <= 0.0)
            {
                _794 = 1.0;
                break;
            }
            float _575 = _563.z;
            if (_575 > 1.0)
            {
                _794 = 0.0;
                break;
            }
            float _582 = 1.0 - (32.0 * shadowTexel);
            vec2 _586 = _563.xy - vec2(0.5);
            vec2 _591 = abs((_586 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _595 = max(_591.x, _591.y) * 2.0;
            bool _602;
            if (_595 >= _582)
            {
                _602 = shadowCount > 1;
            }
            else
            {
                _602 = false;
            }
            int _603 = int(_602);
            bool _604 = false;
            bool _605 = true;
            float _621;
            if (!_602)
            {
                _621 = _595;
            }
            else
            {
                vec2 _616 = abs((_586 * shadowAreas[1].x) + shadowAreas[1].yz);
                _621 = max(_616.x, _616.y) * 2.0;
            }
            if (_621 >= _582)
            {
                _794 = 0.0;
                break;
            }
            float _630 = _564.x;
            float _631 = _565.y;
            float _633 = _564.y;
            float _634 = _565.x;
            float _637 = _564.z;
            float _639 = _565.z;
            vec3 _669 = vec3(_564.xy * shadowAreas[_603].x, _637);
            vec3 _674 = vec3(_565.xy * shadowAreas[_603].x, _639);
            int _677 = 0;
            int _678 = 0;
            float _684 = shadowTexel * 0.75;
            float _685 = _575 - ((shadowTexelDepth / shadowAreas[_603].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_571 * _571, 1.0)) / _571, ((length(vec2((_637 * _631) - (_633 * _639), (_630 * _639) - (_637 * _634))) / max(abs((_630 * _631) - (_633 * _634)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _691 = abs(_669.xy) + abs(_674.xy);
            float _695 = max(max(_691.x, _691.y), 1.0000000116860974230803549289703e-07);
            float _698 = min(1.0, (10.0 * shadowTexel) / _695);
            float _699 = 0.560000002384185791015625 * _698;
            vec3 _700 = _669 * _699;
            float _701 = 0.189999997615814208984375 * _698;
            vec3 _702 = _669 * _701;
            vec3 _703 = _674 * _699;
            vec3 _704 = _674 * _701;
            float _706 = shadowTexel * (-0.75);
            vec3 _708 = (_702 + _703) + vec3(_706, _706, 0.0);
            vec2 _712 = vec2(float(_603 - 2 * (_603 / 2)), 0.0) + vec3(((_586 * shadowAreas[_603].x) + vec2(0.5)) + shadowAreas[_603].yz, _685).xy;
            vec3 _725 = (_700 - _704) + vec3(_684, _706, 0.0);
            vec3 _739 = (_704 - _700) + vec3(_706, _684, 0.0);
            vec3 _753 = (vec3(_684, _684, 0.0) - _702) - _703;
            float _766 = 2.5 * shadowTexel;
            float _777 = clamp(((((((textureLod(shadowMap, vec3((_712 + _708.xy) * shadowSpace, _685 + min(_708.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_712 + _725.xy) * shadowSpace, _685 + min(_725.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_712 + _739.xy) * shadowSpace, _685 + min(_739.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_712 + _753.xy) * shadowSpace, _685 + min(_753.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _766 / clamp(1.5 * _695, shadowTexel * 0.3125, _766), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _778 = 2;
            int _779 = 1;
            float _793;
            if ((_602 ? 2 : 1) < shadowCount)
            {
                _793 = 1.0 - _777;
            }
            else
            {
                _793 = (1.0 - _777) * clamp((_582 - _621) * 8.3333339691162109375, 0.0, 1.0);
            }
            _794 = _793;
            break;
        } while(false);
        float _796 = dot(_330, _358);
        vec3 _799 = normalize(_358 + _244);
        vec3 _800 = cross(_330, _799);
        float _802 = clamp(dot(_358, _799), 0.0, 1.0);
        float _805 = clamp(dot(_330, _799), 0.0, 1.0) * _360;
        float _809 = _360 / (dot(_800, _800) + (_805 * _805));
        float _873;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _873 = 1.0;
                break;
            }
            vec2 _850 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _852 = abs(_850 - vec2(0.5));
            _873 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _850, 0.0).x, clamp((0.5 - max(_852.x, _852.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _877 = _548 + ((((sunColor * clamp(_796, 0.0, 1.0)) * (_346 + (_353 * min((_809 * _809) / (max(_802 * _802, 0.100000001490116119384765625) * ((_360 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _346) * (surfaceGlow.w * clamp(-_796, 0.0, 1.0)))) * ((1.0 - _794) * _873));
    }
    else
    {
        _877 = _548;
    }
    vec3 _879;
    _879 = _877;
    vec3 _880;
    int _882 = 0;
    for (;;)
    {
        bool _892;
        if (_882 < 32)
        {
            _892 = _882 < lightCount;
        }
        else
        {
            _892 = false;
        }
        if (_892)
        {
            vec3 _897 = lightPlace[_882].xyz - pass_TEXCOORD0;
            float _898 = dot(_897, _897);
            float _901 = lightPlace[_882].w * lightPlace[_882].w;
            if (_898 < _901)
            {
                int _913 = int(lightColor[_882].w) & 3;
                vec3 _926;
                if (_913 >= 2)
                {
                    _926 = _897 + (lightSide[_882].xyz * clamp((-dot(_897, lightSide[_882].xyz)) / max(dot(lightSide[_882].xyz, lightSide[_882].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _926 = _897;
                }
                float _927 = dot(_926, _926);
                vec3 _930 = _926 * inversesqrt(max(_927, 9.9999999747524270787835121154785e-07));
                float _931 = _898 / _901;
                float _934 = clamp(1.0 - (_931 * _931), 0.0, 1.0);
                float _940 = (_934 * _934) / max(_927, max(lightAim[_882].w * lightAim[_882].w, 0.00999999977648258209228515625));
                float _964;
                if (_913 == 1)
                {
                    float _952 = clamp((dot(-_930, lightAim[_882].xyz) - lightSide[_882].x) * lightSide[_882].y, 0.0, 1.0);
                    _964 = _940 * (_952 * _952);
                }
                else
                {
                    float _963;
                    if (_913 == 2)
                    {
                        _963 = _940 * clamp(-dot(_930, lightAim[_882].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _963 = _940;
                    }
                    _964 = _963;
                }
                bvec3 _973 = bvec3((int(lightColor[_882].w) & 64) != 0);
                vec3 _978 = normalize(_930 + _244);
                vec3 _979 = cross(_330, _978);
                float _981 = clamp(dot(_930, _978), 0.0, 1.0);
                float _984 = clamp(dot(_330, _978), 0.0, 1.0) * _360;
                float _988 = _360 / (dot(_979, _979) + (_984 * _984));
                _880 = _879 + ((min(lightColor[_882].xyz * _964, vec3(1000.0)) * clamp(dot(_330, _930), 0.0, 1.0)) * (vec3(_973.x ? vec3(0.0).x : _346.x, _973.y ? vec3(0.0).y : _346.y, _973.z ? vec3(0.0).z : _346.z) + (_353 * min((_988 * _988) / (max(_981 * _981, 0.100000001490116119384765625) * ((_360 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _880 = _879;
            }
            _879 = _880;
            _882++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1020;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1013 = texture(texture5, pass_TEXCOORD1).xyz;
        _1020 = surfaceGlow.xyz * (_1013 * ((_1013 * ((_1013 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1020 = surfaceGlow.xyz;
    }
    vec3 _1024 = (_879 + _1020) * exposure;
    vec3 _1097;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1097 = _1024;
            break;
        }
        vec3 _1032 = pass_TEXCOORD0 - viewPos;
        float _1034 = max(length(_1032), 0.001000000047497451305389404296875);
        float _1036 = dot(_1032, sunDirection) / _1034;
        float _1039 = airAhead * airAhead;
        float _1045 = inversesqrt(max((1.0 + _1039) - ((2.0 * airAhead) * _1036), 9.9999997473787516355514526367188e-05));
        float _1074 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1077 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1078 = _1077 - _1074;
        float _1092;
        if (abs(_1078) > 0.001000000047497451305389404296875)
        {
            _1092 = (exp(-_1074) - exp(-_1077)) / _1078;
        }
        else
        {
            _1092 = exp(-_1074);
        }
        _1097 = mix(((airEven * (1.0 + (_1036 * _1036))) + (airForward * ((((1.0 - _1039) * _1045) * _1045) * _1045))) + airAround, _1024, exp((-airHides) * (_1034 * _1092)));
        break;
    } while(false);
    vec3 _1135;
    if (isUnbounded != 0)
    {
        _1135 = _1097;
    }
    else
    {
        vec3 _1134;
        do
        {
            float _1110 = max(_1097.x, max(_1097.y, _1097.z));
            if (_1110 < 0.7599999904632568359375)
            {
                _1134 = _1097;
                break;
            }
            float _1116 = 1.0 - (0.0576000027358531951904296875 / (_1110 + (-0.519999980926513671875)));
            _1134 = mix(mix(vec3(_1116), (_1097 * _1116) / vec3(_1110), vec3(1.0 / ((0.1500000059604644775390625 * (_1110 - _1116)) + 1.0))), mix(_1097, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1097, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1097)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1135 = _1134;
    }
    bool _1140;
    vec3 _1158;
    do
    {
        _1140 = mistAhead.w <= 0.0;
        if (_1140)
        {
            _1158 = viewPos;
            break;
        }
        vec3 _1145 = pass_TEXCOORD0 - mistEye;
        _1158 = mistEye + (_1145 * min(1.0 / max(dot(_1145, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1230;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1230 = _1135;
            break;
        }
        vec3 _1166 = pass_TEXCOORD0 - _1158;
        float _1171 = sqrt(dot(_1166, _1166) * dot(sunDirection.xz, sunDirection.xz));
        float _1180;
        if (_1171 > 9.9999997473787516355514526367188e-05)
        {
            _1180 = clamp(dot(_1166.xz, sunDirection.xz) / _1171, 0.0, 1.0);
        }
        else
        {
            _1180 = 0.0;
        }
        float _1207 = max((_1158.y - fogFloor) * fogThinning, -4.0);
        float _1210 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1211 = _1210 - _1207;
        float _1225;
        if (abs(_1211) > 0.001000000047497451305389404296875)
        {
            _1225 = (exp(-_1207) - exp(-_1210)) / _1211;
        }
        else
        {
            _1225 = exp(-_1207);
        }
        _1230 = mix(mix(fogColor, fogSunColor, vec3(_1180)) + (fogGlow * pow(clamp(dot(normalize(_1166), sunDirection), 0.0, 1.0), 12.0)), _1135, vec3(exp(((-fogThickness) * length(_1166)) * _1225)));
        break;
    } while(false);
    vec3 _1364;
    do
    {
        if (_1140)
        {
            _1364 = _1230;
            break;
        }
        vec3 _1237 = pass_TEXCOORD0 - mistEye;
        float _1241 = dot(_1237, mistAhead.xyz);
        vec2 _1255 = vec2(0.5) + ((vec2(dot(_1237, mistAcross.xyz), dot(_1237, mistUpward.xyz)) * 0.5) / vec2(max(_1241, 9.9999997473787516355514526367188e-05)));
        float _1263 = sqrt(clamp(_1241 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1266 = floor(_1263 + (-0.5));
        float _1267 = (_1263 - 1.0) - _1266;
        float _1268 = _1266 - 1.0;
        vec4 _1293;
        do
        {
            if (_1268 < 0.0)
            {
                _1293 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1283 = mistTile.xy * 0.5;
            _1293 = textureLod(mistMap, (vec2(_1268 - mistTile.z * trunc(_1268 / mistTile.z), floor(_1268 / mistTile.z)) + clamp(_1255, _1283, vec2(1.0) - _1283)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1294 = 0.5 - _1267;
        float _1300 = min(_1266 + 1.0, mistUpward.w - 1.0);
        vec4 _1325;
        do
        {
            if (_1300 < 0.0)
            {
                _1325 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1315 = mistTile.xy * 0.5;
            _1325 = textureLod(mistMap, (vec2(_1300 - mistTile.z * trunc(_1300 / mistTile.z), floor(_1300 / mistTile.z)) + clamp(_1255, _1315, vec2(1.0) - _1315)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1326 = 0.5 + _1267;
        vec4 _1354;
        do
        {
            if (_1266 < 0.0)
            {
                _1354 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1344 = mistTile.xy * 0.5;
            _1354 = textureLod(mistMap, (vec2(_1266 - mistTile.z * trunc(_1266 / mistTile.z), floor(_1266 / mistTile.z)) + clamp(_1255, _1344, vec2(1.0) - _1344)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1359 = ((_1293 * ((0.5 * _1294) * _1294)) + (_1354 * (0.75 - (_1267 * _1267)))) + (_1325 * ((0.5 * _1326) * _1326));
        _1364 = (_1230 * _1359.w) + _1359.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1364, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _224);
}
