// Made from lit_plain_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. e0b0a27e0dffdba9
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

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
INSIDE in vec4 pass_TEXCOORD2;
INSIDE in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _204 = texture(texture0, pass_TEXCOORD1);
    vec4 _209 = (_204 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _210 = _209.w;
    if (_210 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _216 = _209.xyz;
    vec3 _221 = _216 * ((_216 * ((_216 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _226 = normalize(pass_TEXCOORD3);
    vec3 _230 = normalize(viewPos - pass_TEXCOORD0);
    float _243;
    if ((surfaceMaps & 1) != 0)
    {
        _243 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _243 = surfaceNumbers.x;
    }
    float _254;
    if ((surfaceMaps & 4) != 0)
    {
        _254 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _254 = surfaceNumbers.y;
    }
    float _264;
    if ((surfaceMaps & 8) != 0)
    {
        _264 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _264 = 1.0;
    }
    vec3 _316;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _279 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _280 = dFdx(pass_TEXCOORD0);
        vec2 _282 = dFdx(pass_TEXCOORD1);
        vec2 _283 = dFdy(pass_TEXCOORD1);
        vec3 _284 = cross(dFdy(pass_TEXCOORD0), _226);
        vec3 _285 = cross(_226, _280);
        vec3 _290 = (_284 * _282.x) + (_285 * _283.x);
        vec3 _295 = (_284 * _282.y) + (_285 * _283.y);
        float _304 = inversesqrt(max(max(dot(_290, _290), dot(_295, _295)), 9.9999996826552253889678874634872e-21)) * ((dot(_280, _284) < 0.0) ? (-1.0) : 1.0);
        _316 = normalize((((_290 * _304) * _279.x) - ((_295 * _304) * _279.y)) + (_226 * _279.z));
    }
    else
    {
        _316 = _226;
    }
    float _317 = clamp(_254, 0.07999999821186065673828125, 1.0);
    vec3 _318 = dFdx(_316);
    vec3 _319 = dFdy(_316);
    float _324 = _317 * _317;
    float _330 = sqrt(sqrt(clamp((_324 * _324) + min(0.25 * (dot(_318, _318) + dot(_319, _319)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _332 = _221 * (1.0 - _243);
    vec3 _334 = mix(vec3(0.039999999105930328369140625), _221, vec3(_243));
    vec3 _339 = normalize(sunDirection);
    float _340 = _330 * _330;
    float _341 = max(_340, 0.02999999932944774627685546875);
    vec3 _342 = _316 * _316;
    vec3 _366 = (((ambientCube[int(_316.x < 0.0)] * _342.x) + (ambientCube[(_316.y < 0.0) ? 3 : 2] * _342.y)) + (ambientCube[(_316.z < 0.0) ? 5 : 4] * _342.z)).xyz;
    float _414;
    vec3 _415;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _375 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _380 = _226 * _226;
        vec3 _408 = ((_375 * _375) * bakedRange) * clamp(_366 / max((((ambientCube[int(_226.x < 0.0)] * _380.x) + (ambientCube[(_226.y < 0.0) ? 3 : 2] * _380.y)) + (ambientCube[(_226.z < 0.0) ? 5 : 4] * _380.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _414 = clamp(dot(_408, vec3(0.333000004291534423828125)) / max(dot(_366, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _415 = _408;
    }
    else
    {
        _414 = 1.0;
        _415 = _366;
    }
    vec3 _417 = reflect(-_230, _316);
    vec4 _419 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _330) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _420 = _419.x;
    vec2 _430 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_420 * _420, exp2((-9.27999973297119140625) * max(dot(_316, _230), 0.001000000047497451305389404296875))) * _420) + _419.y)) + _419.zw;
    vec3 _489;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _448 = _417 * _417;
            _489 = (((ambientCube[int(_417.x < 0.0)] * _448.x) + (ambientCube[(_417.y < 0.0) ? 3 : 2] * _448.y)) + (ambientCube[(_417.z < 0.0) ? 5 : 4] * _448.z)).xyz;
            break;
        }
        float _477 = _417.y;
        _489 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_477, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _340, 0.0199999995529651641845703125 + _340, _477)));
        break;
    } while(false);
    vec3 _493 = ((_415 * _332) + ((_489 * _414) * ((_334 * _430.x) + vec3(_430.y * clamp(50.0 * _334.y, 0.0, 1.0))))) * _264;
    vec3 _816;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _503 = normalize(_339 + _230);
        vec3 _504 = cross(_316, _503);
        float _506 = clamp(dot(_339, _503), 0.0, 1.0);
        float _509 = clamp(dot(_316, _503), 0.0, 1.0) * _341;
        float _513 = _341 / (dot(_504, _504) + (_509 * _509));
        float _765;
        do
        {
            vec3 _534 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _535 = dFdx(_534);
            vec3 _536 = dFdy(_534);
            if (shadowsEnabled == 0)
            {
                _765 = 0.0;
                break;
            }
            float _542 = dot(_226, _339);
            if (_542 <= 0.0)
            {
                _765 = 1.0;
                break;
            }
            float _546 = _534.z;
            if (_546 > 1.0)
            {
                _765 = 0.0;
                break;
            }
            float _553 = 1.0 - (20.0 * shadowTexel);
            vec2 _557 = _534.xy - vec2(0.5);
            vec2 _562 = abs((_557 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _566 = max(_562.x, _562.y) * 2.0;
            bool _573;
            if (_566 >= _553)
            {
                _573 = shadowCount > 1;
            }
            else
            {
                _573 = false;
            }
            int _574 = int(_573);
            bool _575 = false;
            bool _576 = true;
            float _592;
            if (!_573)
            {
                _592 = _566;
            }
            else
            {
                vec2 _587 = abs((_557 * shadowAreas[1].x) + shadowAreas[1].yz);
                _592 = max(_587.x, _587.y) * 2.0;
            }
            if (_592 >= _553)
            {
                _765 = 0.0;
                break;
            }
            float _601 = _535.x;
            float _602 = _536.y;
            float _604 = _535.y;
            float _605 = _536.x;
            float _608 = _535.z;
            float _610 = _536.z;
            vec3 _640 = vec3(_535.xy * shadowAreas[_574].x, _608);
            vec3 _645 = vec3(_536.xy * shadowAreas[_574].x, _610);
            int _648 = 0;
            int _649 = 0;
            float _655 = shadowTexel * 0.75;
            float _656 = _546 - ((shadowTexelDepth / shadowAreas[_574].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_542 * _542, 1.0)) / _542, ((length(vec2((_608 * _602) - (_604 * _610), (_601 * _610) - (_608 * _605))) / max(abs((_601 * _602) - (_604 * _605)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _662 = abs(_640.xy) + abs(_645.xy);
            float _666 = max(max(_662.x, _662.y), 1.0000000116860974230803549289703e-07);
            float _669 = min(1.0, (10.0 * shadowTexel) / _666);
            float _670 = 0.560000002384185791015625 * _669;
            vec3 _671 = _640 * _670;
            float _672 = 0.189999997615814208984375 * _669;
            vec3 _673 = _640 * _672;
            vec3 _674 = _645 * _670;
            vec3 _675 = _645 * _672;
            float _677 = shadowTexel * (-0.75);
            vec3 _679 = (_673 + _674) + vec3(_677, _677, 0.0);
            vec2 _683 = vec2(float(_574 - 2 * (_574 / 2)), 0.0) + vec3(((_557 * shadowAreas[_574].x) + vec2(0.5)) + shadowAreas[_574].yz, _656).xy;
            vec3 _696 = (_671 - _675) + vec3(_655, _677, 0.0);
            vec3 _710 = (_675 - _671) + vec3(_677, _655, 0.0);
            vec3 _724 = (vec3(_655, _655, 0.0) - _673) - _674;
            float _737 = 2.5 * shadowTexel;
            float _748 = clamp(((((((textureLod(shadowMap, vec3((_683 + _679.xy) * shadowSpace, _656 + min(_679.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_683 + _696.xy) * shadowSpace, _656 + min(_696.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_683 + _710.xy) * shadowSpace, _656 + min(_710.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_683 + _724.xy) * shadowSpace, _656 + min(_724.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _737 / clamp(1.5 * _666, shadowTexel * 0.3125, _737), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _749 = 2;
            int _750 = 1;
            float _764;
            if ((_573 ? 2 : 1) < shadowCount)
            {
                _764 = 1.0 - _748;
            }
            else
            {
                _764 = (1.0 - _748) * clamp((_553 - _592) * 8.3333339691162109375, 0.0, 1.0);
            }
            _765 = _764;
            break;
        } while(false);
        float _812;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _812 = 1.0;
                break;
            }
            vec2 _789 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _791 = abs(_789 - vec2(0.5));
            _812 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _789, 0.0).x, clamp((0.5 - max(_791.x, _791.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _816 = _493 + (((sunColor * clamp(dot(_316, _339), 0.0, 1.0)) * (_332 + (_334 * min((_513 * _513) / (max(_506 * _506, 0.100000001490116119384765625) * ((_341 * 4.0) + 2.0)), 64.0)))) * ((1.0 - _765) * _812));
    }
    else
    {
        _816 = _493;
    }
    vec3 _818;
    _818 = _816;
    vec3 _819;
    int _821 = 0;
    for (;;)
    {
        bool _831;
        if (_821 < 32)
        {
            _831 = _821 < lightCount;
        }
        else
        {
            _831 = false;
        }
        if (_831)
        {
            vec3 _836 = lightPlace[_821].xyz - pass_TEXCOORD0;
            float _837 = dot(_836, _836);
            float _840 = lightPlace[_821].w * lightPlace[_821].w;
            if (_837 < _840)
            {
                int _851 = int(lightColor[_821].w);
                int _852 = _851 & 3;
                vec3 _865;
                if (_852 >= 2)
                {
                    _865 = _836 + (lightSide[_821].xyz * clamp((-dot(_836, lightSide[_821].xyz)) / max(dot(lightSide[_821].xyz, lightSide[_821].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _865 = _836;
                }
                float _866 = dot(_865, _865);
                vec3 _869 = _865 * inversesqrt(max(_866, 9.9999999747524270787835121154785e-07));
                float _870 = _837 / _840;
                float _873 = clamp(1.0 - (_870 * _870), 0.0, 1.0);
                float _879 = (_873 * _873) / max(_866, max(lightAim[_821].w * lightAim[_821].w, 0.00999999977648258209228515625));
                float _903;
                if (_852 == 1)
                {
                    float _891 = clamp((dot(-_869, lightAim[_821].xyz) - lightSide[_821].x) * lightSide[_821].y, 0.0, 1.0);
                    _903 = _879 * (_891 * _891);
                }
                else
                {
                    float _902;
                    if (_852 == 2)
                    {
                        _902 = _879 * clamp(-dot(_869, lightAim[_821].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _902 = _879;
                    }
                    _903 = _902;
                }
                bvec3 _906 = bvec3((_851 & 64) != 0);
                vec3 _914 = normalize(_869 + _230);
                vec3 _915 = cross(_316, _914);
                float _917 = clamp(dot(_869, _914), 0.0, 1.0);
                float _920 = clamp(dot(_316, _914), 0.0, 1.0) * _341;
                float _924 = _341 / (dot(_915, _915) + (_920 * _920));
                _819 = _818 + ((min(lightColor[_821].xyz * _903, vec3(1000.0)) * clamp(dot(_316, _869), 0.0, 1.0)) * (vec3(_906.x ? vec3(0.0).x : _332.x, _906.y ? vec3(0.0).y : _332.y, _906.z ? vec3(0.0).z : _332.z) + (_334 * min((_924 * _924) / (max(_917 * _917, 0.100000001490116119384765625) * ((_341 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _819 = _818;
            }
            _818 = _819;
            _821++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _956;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _949 = texture(texture5, pass_TEXCOORD1).xyz;
        _956 = surfaceGlow.xyz * (_949 * ((_949 * ((_949 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _956 = surfaceGlow.xyz;
    }
    vec3 _960 = (_818 + _956) * exposure;
    vec3 _1033;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1033 = _960;
            break;
        }
        vec3 _968 = pass_TEXCOORD0 - viewPos;
        float _970 = max(length(_968), 0.001000000047497451305389404296875);
        float _972 = dot(_968, sunDirection) / _970;
        float _975 = airAhead * airAhead;
        float _981 = inversesqrt(max((1.0 + _975) - ((2.0 * airAhead) * _972), 9.9999997473787516355514526367188e-05));
        float _1010 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1013 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1014 = _1013 - _1010;
        float _1028;
        if (abs(_1014) > 0.001000000047497451305389404296875)
        {
            _1028 = (exp(-_1010) - exp(-_1013)) / _1014;
        }
        else
        {
            _1028 = exp(-_1010);
        }
        _1033 = mix(((airEven * (1.0 + (_972 * _972))) + (airForward * ((((1.0 - _975) * _981) * _981) * _981))) + airAround, _960, exp((-airHides) * (_970 * _1028)));
        break;
    } while(false);
    vec3 _1071;
    if (isUnbounded != 0)
    {
        _1071 = _1033;
    }
    else
    {
        vec3 _1070;
        do
        {
            float _1046 = max(_1033.x, max(_1033.y, _1033.z));
            if (_1046 < 0.7599999904632568359375)
            {
                _1070 = _1033;
                break;
            }
            float _1052 = 1.0 - (0.0576000027358531951904296875 / (_1046 + (-0.519999980926513671875)));
            _1070 = mix(mix(vec3(_1052), (_1033 * _1052) / vec3(_1046), vec3(1.0 / ((0.1500000059604644775390625 * (_1046 - _1052)) + 1.0))), mix(_1033, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1033, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1033)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1071 = _1070;
    }
    vec3 _1143;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1143 = _1071;
            break;
        }
        vec3 _1079 = pass_TEXCOORD0 - viewPos;
        float _1084 = sqrt(dot(_1079, _1079) * dot(sunDirection.xz, sunDirection.xz));
        float _1093;
        if (_1084 > 9.9999997473787516355514526367188e-05)
        {
            _1093 = clamp(dot(_1079.xz, sunDirection.xz) / _1084, 0.0, 1.0);
        }
        else
        {
            _1093 = 0.0;
        }
        float _1120 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1123 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1124 = _1123 - _1120;
        float _1138;
        if (abs(_1124) > 0.001000000047497451305389404296875)
        {
            _1138 = (exp(-_1120) - exp(-_1123)) / _1124;
        }
        else
        {
            _1138 = exp(-_1120);
        }
        _1143 = mix(mix(fogColor, fogSunColor, vec3(_1093)) + (fogGlow * pow(clamp(dot(normalize(_1079), sunDirection), 0.0, 1.0), 12.0)), _1071, vec3(exp(((-fogThickness) * length(_1079)) * _1138)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1143, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _210);
}
