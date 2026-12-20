// Made from lit_plain_mist.frag.hlsl by tools/build_shaders.py; edit that file instead. d291a3c4cb7ec9f6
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
INSIDE in vec4 pass_TEXCOORD2;
INSIDE in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _213 = texture(texture0, pass_TEXCOORD1);
    vec4 _218 = (_213 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _219 = _218.xyz;
    vec3 _224 = _219 * ((_219 * ((_219 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _229 = normalize(pass_TEXCOORD3);
    vec3 _233 = normalize(viewPos - pass_TEXCOORD0);
    float _246;
    if ((surfaceMaps & 1) != 0)
    {
        _246 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _246 = surfaceNumbers.x;
    }
    float _257;
    if ((surfaceMaps & 4) != 0)
    {
        _257 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _257 = surfaceNumbers.y;
    }
    float _267;
    if ((surfaceMaps & 8) != 0)
    {
        _267 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _267 = 1.0;
    }
    vec3 _319;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _282 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _283 = dFdx(pass_TEXCOORD0);
        vec2 _285 = dFdx(pass_TEXCOORD1);
        vec2 _286 = dFdy(pass_TEXCOORD1);
        vec3 _287 = cross(dFdy(pass_TEXCOORD0), _229);
        vec3 _288 = cross(_229, _283);
        vec3 _293 = (_287 * _285.x) + (_288 * _286.x);
        vec3 _298 = (_287 * _285.y) + (_288 * _286.y);
        float _307 = inversesqrt(max(max(dot(_293, _293), dot(_298, _298)), 9.9999996826552253889678874634872e-21)) * ((dot(_283, _287) < 0.0) ? (-1.0) : 1.0);
        _319 = normalize((((_293 * _307) * _282.x) - ((_298 * _307) * _282.y)) + (_229 * _282.z));
    }
    else
    {
        _319 = _229;
    }
    float _320 = clamp(_257, 0.07999999821186065673828125, 1.0);
    vec3 _321 = dFdx(_319);
    vec3 _322 = dFdy(_319);
    float _327 = _320 * _320;
    float _333 = sqrt(sqrt(clamp((_327 * _327) + min(0.25 * (dot(_321, _321) + dot(_322, _322)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _335 = _224 * (1.0 - _246);
    vec3 _337 = mix(vec3(0.039999999105930328369140625), _224, vec3(_246));
    vec3 _342 = normalize(sunDirection);
    float _343 = _333 * _333;
    float _344 = max(_343, 0.02999999932944774627685546875);
    vec3 _345 = _319 * _319;
    vec3 _369 = (((ambientCube[int(_319.x < 0.0)] * _345.x) + (ambientCube[(_319.y < 0.0) ? 3 : 2] * _345.y)) + (ambientCube[(_319.z < 0.0) ? 5 : 4] * _345.z)).xyz;
    float _417;
    vec3 _418;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _378 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _383 = _229 * _229;
        vec3 _411 = ((_378 * _378) * bakedRange) * clamp(_369 / max((((ambientCube[int(_229.x < 0.0)] * _383.x) + (ambientCube[(_229.y < 0.0) ? 3 : 2] * _383.y)) + (ambientCube[(_229.z < 0.0) ? 5 : 4] * _383.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _417 = clamp(dot(_411, vec3(0.333000004291534423828125)) / max(dot(_369, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _418 = _411;
    }
    else
    {
        _417 = 1.0;
        _418 = _369;
    }
    vec3 _420 = reflect(-_233, _319);
    vec4 _422 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _333) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _423 = _422.x;
    vec2 _433 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_423 * _423, exp2((-9.27999973297119140625) * max(dot(_319, _233), 0.001000000047497451305389404296875))) * _423) + _422.y)) + _422.zw;
    vec3 _492;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _451 = _420 * _420;
            _492 = (((ambientCube[int(_420.x < 0.0)] * _451.x) + (ambientCube[(_420.y < 0.0) ? 3 : 2] * _451.y)) + (ambientCube[(_420.z < 0.0) ? 5 : 4] * _451.z)).xyz;
            break;
        }
        float _480 = _420.y;
        _492 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_480, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _343, 0.0199999995529651641845703125 + _343, _480)));
        break;
    } while(false);
    vec3 _496 = ((_418 * _335) + ((_492 * _417) * ((_337 * _433.x) + vec3(_433.y * clamp(50.0 * _337.y, 0.0, 1.0))))) * _267;
    vec3 _819;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _506 = normalize(_342 + _233);
        vec3 _507 = cross(_319, _506);
        float _509 = clamp(dot(_342, _506), 0.0, 1.0);
        float _512 = clamp(dot(_319, _506), 0.0, 1.0) * _344;
        float _516 = _344 / (dot(_507, _507) + (_512 * _512));
        float _768;
        do
        {
            vec3 _537 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _538 = dFdx(_537);
            vec3 _539 = dFdy(_537);
            if (shadowsEnabled == 0)
            {
                _768 = 0.0;
                break;
            }
            float _545 = dot(_229, _342);
            if (_545 <= 0.0)
            {
                _768 = 1.0;
                break;
            }
            float _549 = _537.z;
            if (_549 > 1.0)
            {
                _768 = 0.0;
                break;
            }
            float _556 = 1.0 - (20.0 * shadowTexel);
            vec2 _560 = _537.xy - vec2(0.5);
            vec2 _565 = abs((_560 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _569 = max(_565.x, _565.y) * 2.0;
            bool _576;
            if (_569 >= _556)
            {
                _576 = shadowCount > 1;
            }
            else
            {
                _576 = false;
            }
            int _577 = int(_576);
            bool _578 = false;
            bool _579 = true;
            float _595;
            if (!_576)
            {
                _595 = _569;
            }
            else
            {
                vec2 _590 = abs((_560 * shadowAreas[1].x) + shadowAreas[1].yz);
                _595 = max(_590.x, _590.y) * 2.0;
            }
            if (_595 >= _556)
            {
                _768 = 0.0;
                break;
            }
            float _604 = _538.x;
            float _605 = _539.y;
            float _607 = _538.y;
            float _608 = _539.x;
            float _611 = _538.z;
            float _613 = _539.z;
            vec3 _643 = vec3(_538.xy * shadowAreas[_577].x, _611);
            vec3 _648 = vec3(_539.xy * shadowAreas[_577].x, _613);
            int _651 = 0;
            int _652 = 0;
            float _658 = shadowTexel * 0.75;
            float _659 = _549 - ((shadowTexelDepth / shadowAreas[_577].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_545 * _545, 1.0)) / _545, ((length(vec2((_611 * _605) - (_607 * _613), (_604 * _613) - (_611 * _608))) / max(abs((_604 * _605) - (_607 * _608)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _665 = abs(_643.xy) + abs(_648.xy);
            float _669 = max(max(_665.x, _665.y), 1.0000000116860974230803549289703e-07);
            float _672 = min(1.0, (10.0 * shadowTexel) / _669);
            float _673 = 0.560000002384185791015625 * _672;
            vec3 _674 = _643 * _673;
            float _675 = 0.189999997615814208984375 * _672;
            vec3 _676 = _643 * _675;
            vec3 _677 = _648 * _673;
            vec3 _678 = _648 * _675;
            float _680 = shadowTexel * (-0.75);
            vec3 _682 = (_676 + _677) + vec3(_680, _680, 0.0);
            vec2 _686 = vec2(float(_577 - 2 * (_577 / 2)), 0.0) + vec3(((_560 * shadowAreas[_577].x) + vec2(0.5)) + shadowAreas[_577].yz, _659).xy;
            vec3 _699 = (_674 - _678) + vec3(_658, _680, 0.0);
            vec3 _713 = (_678 - _674) + vec3(_680, _658, 0.0);
            vec3 _727 = (vec3(_658, _658, 0.0) - _676) - _677;
            float _740 = 2.5 * shadowTexel;
            float _751 = clamp(((((((textureLod(shadowMap, vec3((_686 + _682.xy) * shadowSpace, _659 + min(_682.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_686 + _699.xy) * shadowSpace, _659 + min(_699.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_686 + _713.xy) * shadowSpace, _659 + min(_713.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_686 + _727.xy) * shadowSpace, _659 + min(_727.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _740 / clamp(1.5 * _669, shadowTexel * 0.3125, _740), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _752 = 2;
            int _753 = 1;
            float _767;
            if ((_576 ? 2 : 1) < shadowCount)
            {
                _767 = 1.0 - _751;
            }
            else
            {
                _767 = (1.0 - _751) * clamp((_556 - _595) * 8.3333339691162109375, 0.0, 1.0);
            }
            _768 = _767;
            break;
        } while(false);
        float _815;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _815 = 1.0;
                break;
            }
            vec2 _792 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _794 = abs(_792 - vec2(0.5));
            _815 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _792, 0.0).x, clamp((0.5 - max(_794.x, _794.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _819 = _496 + (((sunColor * clamp(dot(_319, _342), 0.0, 1.0)) * (_335 + (_337 * min((_516 * _516) / (max(_509 * _509, 0.100000001490116119384765625) * ((_344 * 4.0) + 2.0)), 64.0)))) * ((1.0 - _768) * _815));
    }
    else
    {
        _819 = _496;
    }
    vec3 _821;
    _821 = _819;
    vec3 _822;
    int _824 = 0;
    for (;;)
    {
        bool _834;
        if (_824 < 32)
        {
            _834 = _824 < lightCount;
        }
        else
        {
            _834 = false;
        }
        if (_834)
        {
            vec3 _839 = lightPlace[_824].xyz - pass_TEXCOORD0;
            float _840 = dot(_839, _839);
            float _843 = lightPlace[_824].w * lightPlace[_824].w;
            if (_840 < _843)
            {
                int _854 = int(lightColor[_824].w);
                int _855 = _854 & 3;
                vec3 _868;
                if (_855 >= 2)
                {
                    _868 = _839 + (lightSide[_824].xyz * clamp((-dot(_839, lightSide[_824].xyz)) / max(dot(lightSide[_824].xyz, lightSide[_824].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _868 = _839;
                }
                float _869 = dot(_868, _868);
                vec3 _872 = _868 * inversesqrt(max(_869, 9.9999999747524270787835121154785e-07));
                float _873 = _840 / _843;
                float _876 = clamp(1.0 - (_873 * _873), 0.0, 1.0);
                float _882 = (_876 * _876) / max(_869, max(lightAim[_824].w * lightAim[_824].w, 0.00999999977648258209228515625));
                float _906;
                if (_855 == 1)
                {
                    float _894 = clamp((dot(-_872, lightAim[_824].xyz) - lightSide[_824].x) * lightSide[_824].y, 0.0, 1.0);
                    _906 = _882 * (_894 * _894);
                }
                else
                {
                    float _905;
                    if (_855 == 2)
                    {
                        _905 = _882 * clamp(-dot(_872, lightAim[_824].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _905 = _882;
                    }
                    _906 = _905;
                }
                bvec3 _909 = bvec3((_854 & 64) != 0);
                vec3 _917 = normalize(_872 + _233);
                vec3 _918 = cross(_319, _917);
                float _920 = clamp(dot(_872, _917), 0.0, 1.0);
                float _923 = clamp(dot(_319, _917), 0.0, 1.0) * _344;
                float _927 = _344 / (dot(_918, _918) + (_923 * _923));
                _822 = _821 + ((min(lightColor[_824].xyz * _906, vec3(1000.0)) * clamp(dot(_319, _872), 0.0, 1.0)) * (vec3(_909.x ? vec3(0.0).x : _335.x, _909.y ? vec3(0.0).y : _335.y, _909.z ? vec3(0.0).z : _335.z) + (_337 * min((_927 * _927) / (max(_920 * _920, 0.100000001490116119384765625) * ((_344 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _822 = _821;
            }
            _821 = _822;
            _824++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _959;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _952 = texture(texture5, pass_TEXCOORD1).xyz;
        _959 = surfaceGlow.xyz * (_952 * ((_952 * ((_952 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _959 = surfaceGlow.xyz;
    }
    vec3 _963 = (_821 + _959) * exposure;
    vec3 _1036;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1036 = _963;
            break;
        }
        vec3 _971 = pass_TEXCOORD0 - viewPos;
        float _973 = max(length(_971), 0.001000000047497451305389404296875);
        float _975 = dot(_971, sunDirection) / _973;
        float _978 = airAhead * airAhead;
        float _984 = inversesqrt(max((1.0 + _978) - ((2.0 * airAhead) * _975), 9.9999997473787516355514526367188e-05));
        float _1013 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1016 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1017 = _1016 - _1013;
        float _1031;
        if (abs(_1017) > 0.001000000047497451305389404296875)
        {
            _1031 = (exp(-_1013) - exp(-_1016)) / _1017;
        }
        else
        {
            _1031 = exp(-_1013);
        }
        _1036 = mix(((airEven * (1.0 + (_975 * _975))) + (airForward * ((((1.0 - _978) * _984) * _984) * _984))) + airAround, _963, exp((-airHides) * (_973 * _1031)));
        break;
    } while(false);
    vec3 _1074;
    if (isUnbounded != 0)
    {
        _1074 = _1036;
    }
    else
    {
        vec3 _1073;
        do
        {
            float _1049 = max(_1036.x, max(_1036.y, _1036.z));
            if (_1049 < 0.7599999904632568359375)
            {
                _1073 = _1036;
                break;
            }
            float _1055 = 1.0 - (0.0576000027358531951904296875 / (_1049 + (-0.519999980926513671875)));
            _1073 = mix(mix(vec3(_1055), (_1036 * _1055) / vec3(_1049), vec3(1.0 / ((0.1500000059604644775390625 * (_1049 - _1055)) + 1.0))), mix(_1036, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1036, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1036)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1074 = _1073;
    }
    bool _1079;
    vec3 _1097;
    do
    {
        _1079 = mistAhead.w <= 0.0;
        if (_1079)
        {
            _1097 = viewPos;
            break;
        }
        vec3 _1084 = pass_TEXCOORD0 - mistEye;
        _1097 = mistEye + (_1084 * min(1.0 / max(dot(_1084, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1169;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1169 = _1074;
            break;
        }
        vec3 _1105 = pass_TEXCOORD0 - _1097;
        float _1110 = sqrt(dot(_1105, _1105) * dot(sunDirection.xz, sunDirection.xz));
        float _1119;
        if (_1110 > 9.9999997473787516355514526367188e-05)
        {
            _1119 = clamp(dot(_1105.xz, sunDirection.xz) / _1110, 0.0, 1.0);
        }
        else
        {
            _1119 = 0.0;
        }
        float _1146 = max((_1097.y - fogFloor) * fogThinning, -4.0);
        float _1149 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1150 = _1149 - _1146;
        float _1164;
        if (abs(_1150) > 0.001000000047497451305389404296875)
        {
            _1164 = (exp(-_1146) - exp(-_1149)) / _1150;
        }
        else
        {
            _1164 = exp(-_1146);
        }
        _1169 = mix(mix(fogColor, fogSunColor, vec3(_1119)) + (fogGlow * pow(clamp(dot(normalize(_1105), sunDirection), 0.0, 1.0), 12.0)), _1074, vec3(exp(((-fogThickness) * length(_1105)) * _1164)));
        break;
    } while(false);
    vec3 _1303;
    do
    {
        if (_1079)
        {
            _1303 = _1169;
            break;
        }
        vec3 _1176 = pass_TEXCOORD0 - mistEye;
        float _1180 = dot(_1176, mistAhead.xyz);
        vec2 _1194 = vec2(0.5) + ((vec2(dot(_1176, mistAcross.xyz), dot(_1176, mistUpward.xyz)) * 0.5) / vec2(max(_1180, 9.9999997473787516355514526367188e-05)));
        float _1202 = sqrt(clamp(_1180 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1205 = floor(_1202 + (-0.5));
        float _1206 = (_1202 - 1.0) - _1205;
        float _1207 = _1205 - 1.0;
        vec4 _1232;
        do
        {
            if (_1207 < 0.0)
            {
                _1232 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1222 = mistTile.xy * 0.5;
            _1232 = textureLod(mistMap, (vec2(_1207 - mistTile.z * trunc(_1207 / mistTile.z), floor(_1207 / mistTile.z)) + clamp(_1194, _1222, vec2(1.0) - _1222)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1233 = 0.5 - _1206;
        float _1239 = min(_1205 + 1.0, mistUpward.w - 1.0);
        vec4 _1264;
        do
        {
            if (_1239 < 0.0)
            {
                _1264 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1254 = mistTile.xy * 0.5;
            _1264 = textureLod(mistMap, (vec2(_1239 - mistTile.z * trunc(_1239 / mistTile.z), floor(_1239 / mistTile.z)) + clamp(_1194, _1254, vec2(1.0) - _1254)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1265 = 0.5 + _1206;
        vec4 _1293;
        do
        {
            if (_1205 < 0.0)
            {
                _1293 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1283 = mistTile.xy * 0.5;
            _1293 = textureLod(mistMap, (vec2(_1205 - mistTile.z * trunc(_1205 / mistTile.z), floor(_1205 / mistTile.z)) + clamp(_1194, _1283, vec2(1.0) - _1283)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1298 = ((_1232 * ((0.5 * _1233) * _1233)) + (_1293 * (0.75 - (_1206 * _1206)))) + (_1264 * ((0.5 * _1265) * _1265));
        _1303 = (_1169 * _1298.w) + _1298.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1303, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _218.w);
}
