// Made from lit_plain_mist.frag.hlsl by tools/build_shaders.py; edit that file instead. ffa4f9b77a2f312b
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
    vec3 _224 = _223.xyz;
    vec3 _229 = _224 * ((_224 * ((_224 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _234 = normalize(pass_TEXCOORD3);
    vec3 _238 = normalize(viewPos - pass_TEXCOORD0);
    float _251;
    if ((surfaceMaps & 1) != 0)
    {
        _251 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _251 = surfaceNumbers.x;
    }
    float _262;
    if ((surfaceMaps & 4) != 0)
    {
        _262 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _262 = surfaceNumbers.y;
    }
    float _272;
    if ((surfaceMaps & 8) != 0)
    {
        _272 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _272 = 1.0;
    }
    vec3 _324;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _287 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _288 = dFdx(pass_TEXCOORD1);
        vec2 _289 = dFdy(pass_TEXCOORD1);
        vec3 _290 = dFdx(pass_TEXCOORD0);
        vec3 _292 = cross(dFdy(pass_TEXCOORD0), _234);
        vec3 _293 = cross(_234, _290);
        vec3 _298 = (_292 * _288.x) + (_293 * _289.x);
        vec3 _303 = (_292 * _288.y) + (_293 * _289.y);
        float _312 = inversesqrt(max(max(dot(_298, _298), dot(_303, _303)), 9.9999996826552253889678874634872e-21)) * ((dot(_290, _292) < 0.0) ? (-1.0) : 1.0);
        _324 = normalize((((_298 * _312) * _287.x) - ((_303 * _312) * _287.y)) + (_234 * _287.z));
    }
    else
    {
        _324 = _234;
    }
    float _325 = clamp(_262, 0.07999999821186065673828125, 1.0);
    vec3 _326 = dFdx(_324);
    vec3 _327 = dFdy(_324);
    float _332 = _325 * _325;
    float _338 = sqrt(sqrt(clamp((_332 * _332) + min(0.25 * (dot(_326, _326) + dot(_327, _327)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _340 = _229 * (1.0 - _251);
    vec3 _347 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _229, vec3(_251));
    vec3 _352 = normalize(sunDirection);
    float _353 = _338 * _338;
    float _354 = max(_353, 0.02999999932944774627685546875);
    vec3 _355 = _324 * _324;
    float _361 = _355.x;
    float _368 = _355.y;
    float _376 = _355.z;
    vec3 _379 = (((ambientCube[int(_324.x < 0.0)] * _361) + (ambientCube[(_324.y < 0.0) ? 3 : 2] * _368)) + (ambientCube[(_324.z < 0.0) ? 5 : 4] * _376)).xyz;
    float _427;
    vec3 _428;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _388 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _393 = _234 * _234;
        vec3 _421 = ((_388 * _388) * bakedRange) * clamp(_379 / max((((ambientCube[int(_234.x < 0.0)] * _393.x) + (ambientCube[(_234.y < 0.0) ? 3 : 2] * _393.y)) + (ambientCube[(_234.z < 0.0) ? 5 : 4] * _393.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _427 = clamp(dot(_421, vec3(0.333000004291534423828125)) / max(dot(_379, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _428 = _421;
    }
    else
    {
        _427 = 1.0;
        _428 = _379;
    }
    vec3 _434 = reflect(-_238, _324);
    vec4 _436 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _338) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _437 = _436.x;
    vec2 _447 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_437 * _437, exp2((-9.27999973297119140625) * max(dot(_324, _238), 0.001000000047497451305389404296875))) * _437) + _436.y)) + _436.zw;
    vec3 _506;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _465 = _434 * _434;
            _506 = (((ambientCube[int(_434.x < 0.0)] * _465.x) + (ambientCube[(_434.y < 0.0) ? 3 : 2] * _465.y)) + (ambientCube[(_434.z < 0.0) ? 5 : 4] * _465.z)).xyz;
            break;
        }
        float _494 = _434.y;
        _506 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_494, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _353, 0.0199999995529651641845703125 + _353, _494)));
        break;
    } while(false);
    vec3 _510 = (((_428 * (1.0 + surfaceMoreSky)) * _340) + ((_506 * _427) * ((_347 * _447.x) + vec3(_447.y * clamp(50.0 * _347.y, 0.0, 1.0))))) * _272;
    vec3 _542;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _516 = -_324;
        _542 = _510 + ((((((ambientCube[int(_516.x < 0.0)] * _361) + (ambientCube[(_516.y < 0.0) ? 3 : 2] * _368)) + (ambientCube[(_516.z < 0.0) ? 5 : 4] * _376)).xyz * surfaceGlow.w) * _340) * _272);
    }
    else
    {
        _542 = _510;
    }
    vec3 _871;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _788;
        do
        {
            vec3 _557 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _558 = dFdx(_557);
            vec3 _559 = dFdy(_557);
            if (shadowsEnabled == 0)
            {
                _788 = 0.0;
                break;
            }
            float _565 = dot(_234, _352);
            if (_565 <= 0.0)
            {
                _788 = 1.0;
                break;
            }
            float _569 = _557.z;
            if (_569 > 1.0)
            {
                _788 = 0.0;
                break;
            }
            float _576 = 1.0 - (32.0 * shadowTexel);
            vec2 _580 = _557.xy - vec2(0.5);
            vec2 _585 = abs((_580 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _589 = max(_585.x, _585.y) * 2.0;
            bool _596;
            if (_589 >= _576)
            {
                _596 = shadowCount > 1;
            }
            else
            {
                _596 = false;
            }
            int _597 = int(_596);
            bool _598 = false;
            bool _599 = true;
            float _615;
            if (!_596)
            {
                _615 = _589;
            }
            else
            {
                vec2 _610 = abs((_580 * shadowAreas[1].x) + shadowAreas[1].yz);
                _615 = max(_610.x, _610.y) * 2.0;
            }
            if (_615 >= _576)
            {
                _788 = 0.0;
                break;
            }
            float _624 = _558.x;
            float _625 = _559.y;
            float _627 = _558.y;
            float _628 = _559.x;
            float _631 = _558.z;
            float _633 = _559.z;
            vec3 _663 = vec3(_558.xy * shadowAreas[_597].x, _631);
            vec3 _668 = vec3(_559.xy * shadowAreas[_597].x, _633);
            int _671 = 0;
            int _672 = 0;
            float _678 = shadowTexel * 0.75;
            float _679 = _569 - ((shadowTexelDepth / shadowAreas[_597].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_565 * _565, 1.0)) / _565, ((length(vec2((_631 * _625) - (_627 * _633), (_624 * _633) - (_631 * _628))) / max(abs((_624 * _625) - (_627 * _628)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _685 = abs(_663.xy) + abs(_668.xy);
            float _689 = max(max(_685.x, _685.y), 1.0000000116860974230803549289703e-07);
            float _692 = min(1.0, (10.0 * shadowTexel) / _689);
            float _693 = 0.560000002384185791015625 * _692;
            vec3 _694 = _663 * _693;
            float _695 = 0.189999997615814208984375 * _692;
            vec3 _696 = _663 * _695;
            vec3 _697 = _668 * _693;
            vec3 _698 = _668 * _695;
            float _700 = shadowTexel * (-0.75);
            vec3 _702 = (_696 + _697) + vec3(_700, _700, 0.0);
            vec2 _706 = vec2(float(_597 - 2 * (_597 / 2)), 0.0) + vec3(((_580 * shadowAreas[_597].x) + vec2(0.5)) + shadowAreas[_597].yz, _679).xy;
            vec3 _719 = (_694 - _698) + vec3(_678, _700, 0.0);
            vec3 _733 = (_698 - _694) + vec3(_700, _678, 0.0);
            vec3 _747 = (vec3(_678, _678, 0.0) - _696) - _697;
            float _760 = 2.5 * shadowTexel;
            float _771 = clamp(((((((textureLod(shadowMap, vec3((_706 + _702.xy) * shadowSpace, _679 + min(_702.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_706 + _719.xy) * shadowSpace, _679 + min(_719.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_706 + _733.xy) * shadowSpace, _679 + min(_733.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_706 + _747.xy) * shadowSpace, _679 + min(_747.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _760 / clamp(1.5 * _689, shadowTexel * 0.3125, _760), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _772 = 2;
            int _773 = 1;
            float _787;
            if ((_596 ? 2 : 1) < shadowCount)
            {
                _787 = 1.0 - _771;
            }
            else
            {
                _787 = (1.0 - _771) * clamp((_576 - _615) * 8.3333339691162109375, 0.0, 1.0);
            }
            _788 = _787;
            break;
        } while(false);
        float _790 = dot(_324, _352);
        vec3 _793 = normalize(_352 + _238);
        vec3 _794 = cross(_324, _793);
        float _796 = clamp(dot(_352, _793), 0.0, 1.0);
        float _799 = clamp(dot(_324, _793), 0.0, 1.0) * _354;
        float _803 = _354 / (dot(_794, _794) + (_799 * _799));
        float _867;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _867 = 1.0;
                break;
            }
            vec2 _844 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _846 = abs(_844 - vec2(0.5));
            _867 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _844, 0.0).x, clamp((0.5 - max(_846.x, _846.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _871 = _542 + ((((sunColor * clamp(_790, 0.0, 1.0)) * (_340 + (_347 * min((_803 * _803) / (max(_796 * _796, 0.100000001490116119384765625) * ((_354 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _340) * (surfaceGlow.w * clamp(-_790, 0.0, 1.0)))) * ((1.0 - _788) * _867));
    }
    else
    {
        _871 = _542;
    }
    vec3 _873;
    _873 = _871;
    vec3 _874;
    int _876 = 0;
    for (;;)
    {
        bool _886;
        if (_876 < 32)
        {
            _886 = _876 < lightCount;
        }
        else
        {
            _886 = false;
        }
        if (_886)
        {
            vec3 _891 = lightPlace[_876].xyz - pass_TEXCOORD0;
            float _892 = dot(_891, _891);
            float _895 = lightPlace[_876].w * lightPlace[_876].w;
            if (_892 < _895)
            {
                int _907 = int(lightColor[_876].w) & 3;
                vec3 _920;
                if (_907 >= 2)
                {
                    _920 = _891 + (lightSide[_876].xyz * clamp((-dot(_891, lightSide[_876].xyz)) / max(dot(lightSide[_876].xyz, lightSide[_876].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _920 = _891;
                }
                float _921 = dot(_920, _920);
                vec3 _924 = _920 * inversesqrt(max(_921, 9.9999999747524270787835121154785e-07));
                float _925 = _892 / _895;
                float _928 = clamp(1.0 - (_925 * _925), 0.0, 1.0);
                float _934 = (_928 * _928) / max(_921, max(lightAim[_876].w * lightAim[_876].w, 0.00999999977648258209228515625));
                float _958;
                if (_907 == 1)
                {
                    float _946 = clamp((dot(-_924, lightAim[_876].xyz) - lightSide[_876].x) * lightSide[_876].y, 0.0, 1.0);
                    _958 = _934 * (_946 * _946);
                }
                else
                {
                    float _957;
                    if (_907 == 2)
                    {
                        _957 = _934 * clamp(-dot(_924, lightAim[_876].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _957 = _934;
                    }
                    _958 = _957;
                }
                bvec3 _967 = bvec3((int(lightColor[_876].w) & 64) != 0);
                vec3 _972 = normalize(_924 + _238);
                vec3 _973 = cross(_324, _972);
                float _975 = clamp(dot(_924, _972), 0.0, 1.0);
                float _978 = clamp(dot(_324, _972), 0.0, 1.0) * _354;
                float _982 = _354 / (dot(_973, _973) + (_978 * _978));
                _874 = _873 + ((min(lightColor[_876].xyz * _958, vec3(1000.0)) * clamp(dot(_324, _924), 0.0, 1.0)) * (vec3(_967.x ? vec3(0.0).x : _340.x, _967.y ? vec3(0.0).y : _340.y, _967.z ? vec3(0.0).z : _340.z) + (_347 * min((_982 * _982) / (max(_975 * _975, 0.100000001490116119384765625) * ((_354 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _874 = _873;
            }
            _873 = _874;
            _876++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1014;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1007 = texture(texture5, pass_TEXCOORD1).xyz;
        _1014 = surfaceGlow.xyz * (_1007 * ((_1007 * ((_1007 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1014 = surfaceGlow.xyz;
    }
    vec3 _1018 = (_873 + _1014) * exposure;
    vec3 _1091;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1091 = _1018;
            break;
        }
        vec3 _1026 = pass_TEXCOORD0 - viewPos;
        float _1028 = max(length(_1026), 0.001000000047497451305389404296875);
        float _1030 = dot(_1026, sunDirection) / _1028;
        float _1033 = airAhead * airAhead;
        float _1039 = inversesqrt(max((1.0 + _1033) - ((2.0 * airAhead) * _1030), 9.9999997473787516355514526367188e-05));
        float _1068 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1071 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1072 = _1071 - _1068;
        float _1086;
        if (abs(_1072) > 0.001000000047497451305389404296875)
        {
            _1086 = (exp(-_1068) - exp(-_1071)) / _1072;
        }
        else
        {
            _1086 = exp(-_1068);
        }
        _1091 = mix(((airEven * (1.0 + (_1030 * _1030))) + (airForward * ((((1.0 - _1033) * _1039) * _1039) * _1039))) + airAround, _1018, exp((-airHides) * (_1028 * _1086)));
        break;
    } while(false);
    vec3 _1129;
    if (isUnbounded != 0)
    {
        _1129 = _1091;
    }
    else
    {
        vec3 _1128;
        do
        {
            float _1104 = max(_1091.x, max(_1091.y, _1091.z));
            if (_1104 < 0.7599999904632568359375)
            {
                _1128 = _1091;
                break;
            }
            float _1110 = 1.0 - (0.0576000027358531951904296875 / (_1104 + (-0.519999980926513671875)));
            _1128 = mix(mix(vec3(_1110), (_1091 * _1110) / vec3(_1104), vec3(1.0 / ((0.1500000059604644775390625 * (_1104 - _1110)) + 1.0))), mix(_1091, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1091, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1091)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1129 = _1128;
    }
    bool _1134;
    vec3 _1152;
    do
    {
        _1134 = mistAhead.w <= 0.0;
        if (_1134)
        {
            _1152 = viewPos;
            break;
        }
        vec3 _1139 = pass_TEXCOORD0 - mistEye;
        _1152 = mistEye + (_1139 * min(1.0 / max(dot(_1139, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1224;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1224 = _1129;
            break;
        }
        vec3 _1160 = pass_TEXCOORD0 - _1152;
        float _1165 = sqrt(dot(_1160, _1160) * dot(sunDirection.xz, sunDirection.xz));
        float _1174;
        if (_1165 > 9.9999997473787516355514526367188e-05)
        {
            _1174 = clamp(dot(_1160.xz, sunDirection.xz) / _1165, 0.0, 1.0);
        }
        else
        {
            _1174 = 0.0;
        }
        float _1201 = max((_1152.y - fogFloor) * fogThinning, -4.0);
        float _1204 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1205 = _1204 - _1201;
        float _1219;
        if (abs(_1205) > 0.001000000047497451305389404296875)
        {
            _1219 = (exp(-_1201) - exp(-_1204)) / _1205;
        }
        else
        {
            _1219 = exp(-_1201);
        }
        _1224 = mix(mix(fogColor, fogSunColor, vec3(_1174)) + (fogGlow * pow(clamp(dot(normalize(_1160), sunDirection), 0.0, 1.0), 12.0)), _1129, vec3(exp(((-fogThickness) * length(_1160)) * _1219)));
        break;
    } while(false);
    vec3 _1358;
    do
    {
        if (_1134)
        {
            _1358 = _1224;
            break;
        }
        vec3 _1231 = pass_TEXCOORD0 - mistEye;
        float _1235 = dot(_1231, mistAhead.xyz);
        vec2 _1249 = vec2(0.5) + ((vec2(dot(_1231, mistAcross.xyz), dot(_1231, mistUpward.xyz)) * 0.5) / vec2(max(_1235, 9.9999997473787516355514526367188e-05)));
        float _1257 = sqrt(clamp(_1235 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1260 = floor(_1257 + (-0.5));
        float _1261 = (_1257 - 1.0) - _1260;
        float _1262 = _1260 - 1.0;
        vec4 _1287;
        do
        {
            if (_1262 < 0.0)
            {
                _1287 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1277 = mistTile.xy * 0.5;
            _1287 = textureLod(mistMap, (vec2(_1262 - mistTile.z * trunc(_1262 / mistTile.z), floor(_1262 / mistTile.z)) + clamp(_1249, _1277, vec2(1.0) - _1277)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1288 = 0.5 - _1261;
        float _1294 = min(_1260 + 1.0, mistUpward.w - 1.0);
        vec4 _1319;
        do
        {
            if (_1294 < 0.0)
            {
                _1319 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1309 = mistTile.xy * 0.5;
            _1319 = textureLod(mistMap, (vec2(_1294 - mistTile.z * trunc(_1294 / mistTile.z), floor(_1294 / mistTile.z)) + clamp(_1249, _1309, vec2(1.0) - _1309)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1320 = 0.5 + _1261;
        vec4 _1348;
        do
        {
            if (_1260 < 0.0)
            {
                _1348 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1338 = mistTile.xy * 0.5;
            _1348 = textureLod(mistMap, (vec2(_1260 - mistTile.z * trunc(_1260 / mistTile.z), floor(_1260 / mistTile.z)) + clamp(_1249, _1338, vec2(1.0) - _1338)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1353 = ((_1287 * ((0.5 * _1288) * _1288)) + (_1348 * (0.75 - (_1261 * _1261)))) + (_1319 * ((0.5 * _1320) * _1320));
        _1358 = (_1224 * _1353.w) + _1353.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1358, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _223.w);
}
