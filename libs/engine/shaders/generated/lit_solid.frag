// Made from lit_solid.frag.hlsl by tools/build_shaders.py; edit that file instead. 5006f275c8a41bab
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
uniform sampler2D nookMap;
uniform sampler2D bakedMap;
uniform sampler2D reflectionMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2DShadow lightShadowMap;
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
    vec4 _290 = texture(texture0, pass_TEXCOORD1);
    vec3 _307 = vec4(mix(vec3(1.0), (_290 * colDiffuse).xyz, vec3(clamp(pass_TEXCOORD2.w, 0.0, 1.0))) * clamp(pass_TEXCOORD2.xyz, vec3(0.0), vec3(1.0)), 1.0).xyz;
    vec3 _312 = _307 * ((_307 * ((_307 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _317 = normalize(pass_TEXCOORD3);
    vec3 _321 = normalize(viewPos - pass_TEXCOORD0);
    float _334;
    if ((surfaceMaps & 1) != 0)
    {
        _334 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _334 = surfaceNumbers.x;
    }
    float _345;
    if ((surfaceMaps & 4) != 0)
    {
        _345 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _345 = surfaceNumbers.y;
    }
    float _355;
    if ((surfaceMaps & 8) != 0)
    {
        _355 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _355 = 1.0;
    }
    vec3 _407;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _370 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _371 = dFdx(pass_TEXCOORD1);
        vec2 _372 = dFdy(pass_TEXCOORD1);
        vec3 _373 = dFdx(pass_TEXCOORD0);
        vec3 _375 = cross(dFdy(pass_TEXCOORD0), _317);
        vec3 _376 = cross(_317, _373);
        vec3 _381 = (_375 * _371.x) + (_376 * _372.x);
        vec3 _386 = (_375 * _371.y) + (_376 * _372.y);
        float _395 = inversesqrt(max(max(dot(_381, _381), dot(_386, _386)), 9.9999996826552253889678874634872e-21)) * ((dot(_373, _375) < 0.0) ? (-1.0) : 1.0);
        _407 = normalize((((_381 * _395) * _370.x) - ((_386 * _395) * _370.y)) + (_317 * _370.z));
    }
    else
    {
        _407 = _317;
    }
    float _408 = clamp(_345, 0.07999999821186065673828125, 1.0);
    vec3 _409 = dFdx(_407);
    vec3 _410 = dFdy(_407);
    float _415 = _408 * _408;
    float _421 = sqrt(sqrt(clamp((_415 * _415) + min(0.25 * (dot(_409, _409) + dot(_410, _410)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _423 = _312 * (1.0 - _334);
    vec3 _430 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _312, vec3(_334));
    float _432 = max(dot(_407, _321), 0.001000000047497451305389404296875);
    vec3 _433 = pass_TEXCOORD0 - viewPos;
    float _436 = dot(_433, viewForward);
    float _494;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _494 = 1.0;
            break;
        }
        vec2 _451 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _452 = floor(_451);
        vec2 _453 = _451 - _452;
        float _455;
        float _458;
        _455 = 0.0;
        _458 = 0.0;
        for (int _460 = 0; _460 < 4; )
        {
            vec2 _468 = vec2(float(_460 - 2 * (_460 / 2)), float(_460 / 2));
            vec4 _477 = textureLod(nookMap, ((_452 + _468) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _479 = mix(vec2(1.0) - _453, _453, _468);
            float _490 = ((_479.x * _479.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_477.y - _436) / max(_436, 0.100000001490116119384765625)));
            _455 += _490;
            _458 += (_477.x * _490);
            _460++;
            continue;
        }
        _494 = _458 / _455;
        break;
    } while(false);
    bool _496 = (surfaceMaps & 32) != 0;
    float _501;
    if (_496)
    {
        _501 = mix(1.0, _494, 0.5);
    }
    else
    {
        _501 = _494;
    }
    float _502 = min(_355, _501);
    vec3 _503 = _407 * _407;
    bool _505 = _407.x < 0.0;
    float _509 = _503.x;
    bool _512 = _407.y < 0.0;
    float _516 = _503.y;
    bool _520 = _407.z < 0.0;
    float _524 = _503.z;
    vec3 _527 = (((ambientCube[int(_505)] * _509) + (ambientCube[_512 ? 3 : 2] * _516)) + (ambientCube[_520 ? 5 : 4] * _524)).xyz;
    vec3 _568;
    if (_496)
    {
        vec3 _534 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _535 = _317 * _317;
        _568 = ((_534 * _534) * bakedRange) * clamp(_527 / max((((ambientCube[int(_317.x < 0.0)] * _535.x) + (ambientCube[(_317.y < 0.0) ? 3 : 2] * _535.y)) + (ambientCube[(_317.z < 0.0) ? 5 : 4] * _535.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _568 = _527;
    }
    vec3 _572 = _568 * (1.0 + surfaceMoreSky);
    bool _575 = capsuleCount > 0;
    float _704;
    if (_575)
    {
        float _579;
        _579 = 0.0;
        float _580;
        int _582 = 0;
        for (;;)
        {
            bool _590;
            if (_582 < 16)
            {
                _590 = _582 < capsuleCount;
            }
            else
            {
                _590 = false;
            }
            if (_590)
            {
                vec3 _595 = capsuleBodies[_582].xyz - pass_TEXCOORD0;
                if (dot(_595, _595) > (capsuleBodies[_582].w * capsuleBodies[_582].w))
                {
                    _580 = _579;
                    int _583 = _582 + 1;
                    _579 = _580;
                    _582 = _583;
                    continue;
                }
                int _605 = int(capsuleParts[_582].x);
                int _608 = int(capsuleParts[_582].y);
                float _610;
                _610 = _579;
                float _611;
                int _613 = _605;
                for (;;)
                {
                    bool _622;
                    if (_613 < (_605 + _608))
                    {
                        _622 = _613 < 96;
                    }
                    else
                    {
                        _622 = false;
                    }
                    if (_622)
                    {
                        vec3 _632 = ((capsuleFrom[_613].xyz + capsuleTo[_613].xyz) * 0.5) - pass_TEXCOORD0;
                        if (dot(_632, _632) < (capsuleTo[_613].w * capsuleTo[_613].w))
                        {
                            vec3 _641 = capsuleFrom[_613].xyz - pass_TEXCOORD0;
                            vec3 _642 = capsuleTo[_613].xyz - pass_TEXCOORD0;
                            vec3 _643 = _642 - _641;
                            float _645 = max(dot(_643, _643), 9.9999999392252902907785028219223e-09);
                            float _648 = (-dot(_641, _643)) / _645;
                            vec3 _651 = _641 + (_643 * clamp(_648, 0.0, 1.0));
                            float _653 = max(length(_651), capsuleFrom[_613].w);
                            float _658 = inversesqrt(_645);
                            vec3 _659 = _643 * _658;
                            float _661 = max(length(_641), capsuleFrom[_613].w);
                            float _663 = max(length(_642), capsuleFrom[_613].w);
                            float _689 = capsuleTo[_613].w - ((0.5 * _645) * _658);
                            _611 = _610 + ((clamp((((dot(_407, _641) / _661) + (dot(_407, _642) / _663)) + ((2.0 * dot(_407, _651)) / _653)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _653) * _653) / max(_689 * _689, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_613].w * capsuleFrom[_613].w) / (_653 * _653)) + (((0.6366198062896728515625 * capsuleFrom[_613].w) / max(length(_641 + (_643 * _648)), capsuleFrom[_613].w)) * abs((dot(_642, _659) / _663) - (dot(_641, _659) / _661)))));
                        }
                        else
                        {
                            _611 = _610;
                        }
                        _610 = _611;
                        _613++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                _580 = _610;
                int _583 = _582 + 1;
                _579 = _580;
                _582 = _583;
                continue;
            }
            else
            {
                break;
            }
        }
        _704 = _502 * exp(-_579);
    }
    else
    {
        _704 = _502;
    }
    vec3 _706 = reflect(-_321, _407);
    float _710 = clamp((_421 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _712 = min(floor(_710), 4.0);
    vec4 _714;
    _714 = vec4(0.0);
    vec4 _715;
    int _717 = 0;
    for (;;)
    {
        bool _727;
        if (_717 < 4)
        {
            _727 = _717 < roomCount;
        }
        else
        {
            _727 = false;
        }
        if (_727)
        {
            vec3 _736 = roomHigh[_717].xyz - pass_TEXCOORD0;
            vec3 _737 = min(pass_TEXCOORD0 - roomLow[_717].xyz, _736);
            float _743 = min(_737.x, min(_737.y, _737.z)) + 0.0500000007450580596923828125;
            float _748 = clamp(_743 * 2.857142925262451171875, 0.0, 1.0) + ((_743 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_748 <= 0.0)
            {
                _715 = _714;
                int _718 = _717 + 1;
                _714 = _715;
                _717 = _718;
                continue;
            }
            float _752 = _706.x;
            float _759;
            if (_752 < 0.0)
            {
                _759 = min(_752, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _759 = max(_752, 9.9999997473787516355514526367188e-06);
            }
            float _760 = _706.y;
            float _767;
            if (_760 < 0.0)
            {
                _767 = min(_760, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _767 = max(_760, 9.9999997473787516355514526367188e-06);
            }
            float _768 = _706.z;
            float _775;
            if (_768 < 0.0)
            {
                _775 = min(_768, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _775 = max(_768, 9.9999997473787516355514526367188e-06);
            }
            vec3 _776 = vec3(_759, _767, _775);
            vec3 _780 = max((roomLow[_717].xyz - pass_TEXCOORD0) / _776, _736 / _776);
            vec3 _793 = normalize((pass_TEXCOORD0 + (_776 * max(min(_780.x, min(_780.y, _780.z)), 0.0))) - roomPlace[_717].xyz);
            float _795 = exp2(-_712);
            vec2 _798 = vec2(2.0, reflectionRows);
            float _801 = reflectionSize * _795;
            vec3 _811 = _793 / vec3((abs(_793.x) + abs(_793.y)) + abs(_793.z));
            vec2 _818 = vec2((_811.x < 0.0) ? (-1.0) : 1.0, (_811.z < 0.0) ? (-1.0) : 1.0);
            bool _820 = _811.y >= 0.0;
            vec2 _829;
            if (_820)
            {
                _829 = _811.xz;
            }
            else
            {
                _829 = (vec2(1.0) - abs(_811.zx)) * _818;
            }
            float _839 = float(_717);
            float _850 = exp2((-1.0) - _712);
            float _851 = reflectionSize * _850;
            vec2 _860;
            if (_820)
            {
                _860 = _811.xz;
            }
            else
            {
                _860 = (vec2(1.0) - abs(_811.zx)) * _818;
            }
            vec3 _881 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _795), _839) + ((((((_829 * 0.5) + vec2(0.5)) * (_801 - 2.0)) + vec2(1.0)) / vec2(_801)) * _795)) / _798, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _850), _839) + ((((((_860 * 0.5) + vec2(0.5)) * (_851 - 2.0)) + vec2(1.0)) / vec2(_851)) * _850)) / _798, 0.0).xyz, vec3(_710 - _712));
            _715 = _714 + (vec4(_881, 1.0) * _748);
            int _718 = _717 + 1;
            _714 = _715;
            _717 = _718;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _902;
    if (_714.w > 0.0)
    {
        _902 = vec4(_714.xyz / vec3(_714.w), clamp(_714.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _902 = vec4(0.0);
    }
    vec4 _904;
    _904 = vec4(0.0);
    vec4 _905;
    int _907 = 0;
    for (;;)
    {
        bool _917;
        if (_907 < 4)
        {
            _917 = _907 < roomCount;
        }
        else
        {
            _917 = false;
        }
        if (_917)
        {
            vec3 _926 = roomHigh[_907].xyz - pass_TEXCOORD0;
            vec3 _927 = min(pass_TEXCOORD0 - roomLow[_907].xyz, _926);
            float _933 = min(_927.x, min(_927.y, _927.z)) + 0.0500000007450580596923828125;
            float _938 = clamp(_933 * 2.857142925262451171875, 0.0, 1.0) + ((_933 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_938 <= 0.0)
            {
                _905 = _904;
                int _908 = _907 + 1;
                _904 = _905;
                _907 = _908;
                continue;
            }
            float _947;
            if (_505)
            {
                _947 = min(_407.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _947 = max(_407.x, 9.9999997473787516355514526367188e-06);
            }
            float _953;
            if (_512)
            {
                _953 = min(_407.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _953 = max(_407.y, 9.9999997473787516355514526367188e-06);
            }
            float _959;
            if (_520)
            {
                _959 = min(_407.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _959 = max(_407.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _960 = vec3(_947, _953, _959);
            vec3 _964 = max((roomLow[_907].xyz - pass_TEXCOORD0) / _960, _926 / _960);
            vec3 _977 = normalize((pass_TEXCOORD0 + (_960 * max(min(_964.x, min(_964.y, _964.z)), 0.0))) - roomPlace[_907].xyz);
            float _983 = reflectionSize * 0.03125;
            vec3 _993 = _977 / vec3((abs(_977.x) + abs(_977.y)) + abs(_977.z));
            vec2 _1011;
            if (_993.y >= 0.0)
            {
                _1011 = _993.xz;
            }
            else
            {
                _1011 = (vec2(1.0) - abs(_993.zx)) * vec2((_993.x < 0.0) ? (-1.0) : 1.0, (_993.z < 0.0) ? (-1.0) : 1.0);
            }
            _905 = _904 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_907)) + ((((((_1011 * 0.5) + vec2(0.5)) * (_983 - 2.0)) + vec2(1.0)) / vec2(_983)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _938);
            int _908 = _907 + 1;
            _904 = _905;
            _907 = _908;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1048;
    if (_904.w > 0.0)
    {
        _1048 = vec4(_904.xyz / vec3(_904.w), clamp(_904.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1048 = vec4(0.0);
    }
    bool _1051 = skyRow >= 0;
    bool _1057;
    if (_1051)
    {
        _1057 = bakedRange <= 0.0;
    }
    else
    {
        _1057 = false;
    }
    vec3 _1130;
    if (_1057)
    {
        float _1087 = reflectionSize * 0.03125;
        vec3 _1094 = _407 / vec3((abs(_407.x) + abs(_407.y)) + abs(_407.z));
        vec2 _1112;
        if (_1094.y >= 0.0)
        {
            _1112 = _1094.xz;
        }
        else
        {
            _1112 = (vec2(1.0) - abs(_1094.zx)) * vec2((_1094.x < 0.0) ? (-1.0) : 1.0, (_1094.z < 0.0) ? (-1.0) : 1.0);
        }
        _1130 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_1112 * 0.5) + vec2(0.5)) * (_1087 - 2.0)) + vec2(1.0)) / vec2(_1087)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _1081;
        do
        {
            if (bakedRange > 0.0)
            {
                _1081 = _527;
                break;
            }
            _1081 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_407.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _407.y)));
            break;
        } while(false);
        _1130 = _1081;
    }
    float _1139 = clamp(dot(_572, vec3(0.333000004291534423828125)) / max(dot(mix(_1130, _1048.xyz, vec3(_1048.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _1141 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _421) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1142 = _1141.x;
    vec2 _1152 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1142 * _1142, exp2((-9.27999973297119140625) * _432)) * _1142) + _1141.y)) + _1141.zw;
    float _1158 = clamp(50.0 * _430.y, 0.0, 1.0);
    bool _1167;
    if (_1051)
    {
        _1167 = bakedRange <= 0.0;
    }
    else
    {
        _1167 = false;
    }
    vec3 _1309;
    if (_1167)
    {
        float _1222 = exp2(-_712);
        vec2 _1225 = vec2(2.0, reflectionRows);
        float _1228 = reflectionSize * _1222;
        vec3 _1238 = _706 / vec3((abs(_706.x) + abs(_706.y)) + abs(_706.z));
        vec2 _1245 = vec2((_1238.x < 0.0) ? (-1.0) : 1.0, (_1238.z < 0.0) ? (-1.0) : 1.0);
        bool _1247 = _1238.y >= 0.0;
        vec2 _1256;
        if (_1247)
        {
            _1256 = _1238.xz;
        }
        else
        {
            _1256 = (vec2(1.0) - abs(_1238.zx)) * _1245;
        }
        float _1266 = float(skyRow);
        float _1277 = exp2((-1.0) - _712);
        float _1278 = reflectionSize * _1277;
        vec2 _1287;
        if (_1247)
        {
            _1287 = _1238.xz;
        }
        else
        {
            _1287 = (vec2(1.0) - abs(_1238.zx)) * _1245;
        }
        _1309 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1222), _1266) + ((((((_1256 * 0.5) + vec2(0.5)) * (_1228 - 2.0)) + vec2(1.0)) / vec2(_1228)) * _1222)) / _1225, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1277), _1266) + ((((((_1287 * 0.5) + vec2(0.5)) * (_1278 - 2.0)) + vec2(1.0)) / vec2(_1278)) * _1277)) / _1225, 0.0).xyz, vec3(_710 - _712));
    }
    else
    {
        vec3 _1220;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1178 = _706 * _706;
                _1220 = (((ambientCube[int(_706.x < 0.0)] * _1178.x) + (ambientCube[(_706.y < 0.0) ? 3 : 2] * _1178.y)) + (ambientCube[(_706.z < 0.0) ? 5 : 4] * _1178.z)).xyz;
                break;
            }
            float _1207 = _706.y;
            float _1212 = _421 * _421;
            _1220 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1207, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1212, 0.0199999995529651641845703125 + _1212, _1207)));
            break;
        } while(false);
        _1309 = _1220;
    }
    vec3 _1331 = ((_572 * _423) * _704) + ((mix(_1309 * _1139, _902.xyz * mix(1.0, _1139, clamp(_421 * 2.0, 0.0, 1.0)), vec3(_902.w)) * ((_430 * _1152.x) + vec3(_1152.y * _1158))) * clamp((pow(_432 + _704, exp2(((-16.0) * _421) - 1.0)) - 1.0) + _704, 0.0, 1.0));
    vec3 _1363;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1337 = -_407;
        _1363 = _1331 + ((((((ambientCube[int(_1337.x < 0.0)] * _509) + (ambientCube[(_1337.y < 0.0) ? 3 : 2] * _516)) + (ambientCube[(_1337.z < 0.0) ? 5 : 4] * _524)).xyz * surfaceGlow.w) * _423) * _704);
    }
    else
    {
        _1363 = _1331;
    }
    vec3 _1366 = normalize(sunDirection);
    vec3 _2339;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1381;
        int _1385;
        float _2032;
        do
        {
            _1381 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1382 = dFdx(_1381);
            vec3 _1383 = dFdy(_1381);
            _1385 = shadowsEnabled;
            if (_1385 == 0)
            {
                _2032 = 0.0;
                break;
            }
            float _1389 = dot(_317, _1366);
            if (_1389 <= 0.0)
            {
                _2032 = 1.0;
                break;
            }
            if (_1381.z > 1.0)
            {
                _2032 = 0.0;
                break;
            }
            float _1400 = 1.0 - (32.0 * shadowTexel);
            vec2 _1404 = _1381.xy - vec2(0.5);
            vec2 _1409 = abs((_1404 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1413 = max(_1409.x, _1409.y) * 2.0;
            bool _1420;
            if (_1413 >= _1400)
            {
                _1420 = shadowCount > 1;
            }
            else
            {
                _1420 = false;
            }
            float _1434;
            if (_1420)
            {
                vec2 _1429 = abs((_1404 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1434 = max(_1429.x, _1429.y) * 2.0;
            }
            else
            {
                _1434 = _1413;
            }
            bool _1442;
            if (_1434 >= _1400)
            {
                _1442 = shadowCount > 2;
            }
            else
            {
                _1442 = false;
            }
            float _1456;
            if (_1442)
            {
                vec2 _1451 = abs((_1404 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1456 = max(_1451.x, _1451.y) * 2.0;
            }
            else
            {
                _1456 = _1434;
            }
            bool _1464;
            if (_1456 >= _1400)
            {
                _1464 = shadowCount > 3;
            }
            else
            {
                _1464 = false;
            }
            float _1478;
            if (_1464)
            {
                vec2 _1473 = abs((_1404 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1478 = max(_1473.x, _1473.y) * 2.0;
            }
            else
            {
                _1478 = _1456;
            }
            int _1479 = _1464 ? 3 : (_1442 ? 2 : int(_1420));
            if (_1478 >= _1400)
            {
                _2032 = 0.0;
                break;
            }
            float _1488 = _1382.x;
            float _1489 = _1383.y;
            float _1491 = _1382.y;
            float _1492 = _1383.x;
            float _1495 = _1382.z;
            float _1497 = _1383.z;
            float _1513 = min(max(sqrt(1.0 - min(_1389 * _1389, 1.0)) / _1389, ((length(vec2((_1495 * _1489) - (_1491 * _1497), (_1488 * _1497) - (_1495 * _1492))) / max(abs((_1488 * _1489) - (_1491 * _1492)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1517 = bvec3(abs(_1366.y) > 0.9900000095367431640625);
            vec3 _1520 = normalize(cross(vec3(_1517.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1517.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1517.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _1366));
            vec2 _1528 = (vec2(dot(_317, _1520), dot(_317, cross(_1366, _1520))) * 1.5) * clamp(_1513 * 0.25, 0.0, 1.0);
            float _1885;
            if (softShadows != 0)
            {
                float _1884;
                do
                {
                    vec2 _1679 = vec2(float(_1479 - 2 * (_1479 / 2)), float(_1479 / 2));
                    vec2 _1686 = vec3(((_1404 * shadowAreas[_1479].x) + vec2(0.5)) + shadowAreas[_1479].yz, _1381.z).xy + (_1528 * shadowTexel);
                    float _1687 = _1381.z - ((shadowTexelDepth / shadowAreas[_1479].x) * (1.0 + (2.5 * _1513)));
                    vec3 _1690 = vec3(_1686, _1687);
                    float _1693 = tan(sunSize);
                    float _1700 = max(min(9.5 / max(_1693 * shadowAreas[_1479].x, 9.9999999747524270787835121154785e-07), _1687 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _1703 = ((_1700 * _1693) * shadowAreas[_1479].x) * shadowTexel;
                    float _1707 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _1711 = (((_1513 * _1703) / shadowTexel) * shadowTexelDepth) / shadowAreas[_1479].x;
                    vec2 _1715 = _1679 + _1690.xy;
                    float _1723;
                    _1723 = 1.0 - textureLod(shadowMap, vec3(_1715 * shadowSpace, _1687), 0.0);
                    for (int _1726 = 0; _1726 < 8; )
                    {
                        float _1730 = float(_1726);
                        float _1733 = (_1730 * 2.3999631404876708984375) + (_1707 * 6.283185482025146484375);
                        vec2 _1740 = vec2(cos(_1733), sin(_1733)) * sqrt((_1730 + 0.5) * 0.125);
                        float _1744 = (-_1711) * length(_1740);
                        _1723 += (1.0 - textureLod(shadowMap, vec3((_1715 + vec3(_1740 * _1703, _1744).xy) * shadowSpace, _1687 + min(_1744, 0.0)), 0.0));
                        _1726++;
                        continue;
                    }
                    bool _1762;
                    if (_1723 >= 0.00999999977648258209228515625)
                    {
                        _1762 = _1723 > 8.9899997711181640625;
                    }
                    else
                    {
                        _1762 = true;
                    }
                    if (_1762)
                    {
                        _1884 = float(_1723 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _1767 = _1382.xy;
                    vec2 _1770 = _1383.xy;
                    vec2 _1773 = abs(_1767 * shadowAreas[_1479].x) + abs(_1770 * shadowAreas[_1479].x);
                    float _1780 = min(1.0, (10.0 * shadowTexel) / max(max(_1773.x, _1773.y), 1.0000000116860974230803549289703e-07));
                    float _1782;
                    _1782 = 0.0;
                    float _1783;
                    for (int _1785 = 0; _1785 < 8; _1782 = _1783, _1785++)
                    {
                        float _1791 = float(_1785);
                        float _1792 = _1791 * 2.3999631404876708984375;
                        float _1794 = _1792 + ((1.0 - _1707) * 6.283185482025146484375);
                        float _1800 = sqrt((_1791 + 0.5) * 0.125);
                        vec2 _1803 = ((vec2(cos(_1794), sin(_1794)) * _1800) * 0.5) * _1780;
                        float _1804 = _1803.x;
                        float _1807 = _1803.y;
                        vec3 _1818 = _1690 + vec3(((_1767 * _1804) * shadowAreas[_1479].x) + ((_1770 * _1807) * shadowAreas[_1479].x), min((_1804 * _1495) + (_1807 * _1497), 0.0));
                        float _1820 = _1792 + (_1707 * 6.283185482025146484375);
                        vec2 _1827 = (((vec2(cos(_1820), sin(_1820)) * _1800) * _1693) * shadowAreas[_1479].x) * shadowTexel;
                        float _1832;
                        float _1834;
                        _1832 = 1.0;
                        _1834 = 1.0;
                        float _1829 = 0.0;
                        int _1836 = 0;
                        for (; _1836 < (4 + min(softShadows, 0)); )
                        {
                            float _1846 = ((float(_1836) + 0.5) + (0.5 * _1707)) * 0.25;
                            float _1849 = ((_1700 - 1.0) * _1846) * _1846;
                            float _1830 = 1.0 + _1849;
                            vec2 _1850 = _1827 * _1830;
                            float _1852 = ((-1.0) - _1849) * shadowTexelDepth;
                            float _1853 = _1850.x;
                            vec2 _1859 = _1679 + _1818.xy;
                            float _1833 = textureLod(shadowMap, vec3((_1859 + vec3(_1853, _1850.y, _1852).xy) * shadowSpace, _1818.z + min(_1852, 0.0)), 0.0);
                            float _1868 = (-_1829) * shadowTexelDepth;
                            _1829 = _1830;
                            _1832 = _1833;
                            _1834 *= (1.0 - clamp(_1833 - textureLod(shadowMap, vec3((_1859 + vec3(_1853, _1850.y, _1868).xy) * shadowSpace, _1818.z + min(_1868, 0.0)), 0.0), 0.0, 1.0));
                            _1836++;
                            continue;
                        }
                        _1783 = _1782 + (_1834 * _1832);
                    }
                    _1884 = _1782 * 0.125;
                    break;
                } while(false);
                _1885 = _1884;
            }
            else
            {
                vec3 _1549 = vec3(_1382.xy * shadowAreas[_1479].x, _1495);
                vec3 _1554 = vec3(_1383.xy * shadowAreas[_1479].x, _1497);
                float _1564 = shadowTexel * 0.75;
                vec2 _1567 = vec3(((_1404 * shadowAreas[_1479].x) + vec2(0.5)) + shadowAreas[_1479].yz, _1381.z).xy + (_1528 * shadowTexel);
                float _1568 = _1381.z - ((shadowTexelDepth / shadowAreas[_1479].x) * (1.0 + (2.5 * _1513)));
                vec2 _1576 = abs(_1549.xy) + abs(_1554.xy);
                float _1580 = max(max(_1576.x, _1576.y), 1.0000000116860974230803549289703e-07);
                float _1583 = min(1.0, (10.0 * shadowTexel) / _1580);
                float _1584 = 0.560000002384185791015625 * _1583;
                vec3 _1585 = _1549 * _1584;
                float _1586 = 0.189999997615814208984375 * _1583;
                vec3 _1587 = _1549 * _1586;
                vec3 _1588 = _1554 * _1584;
                vec3 _1589 = _1554 * _1586;
                float _1591 = shadowTexel * (-0.75);
                vec3 _1593 = (_1587 + _1588) + vec3(_1591, _1591, 0.0);
                vec2 _1597 = vec2(float(_1479 - 2 * (_1479 / 2)), float(_1479 / 2)) + vec3(_1567, _1568).xy;
                vec3 _1610 = (_1585 - _1589) + vec3(_1564, _1591, 0.0);
                vec3 _1624 = (_1589 - _1585) + vec3(_1591, _1564, 0.0);
                vec3 _1638 = (vec3(_1564, _1564, 0.0) - _1587) - _1588;
                float _1651 = 2.5 * shadowTexel;
                _1885 = clamp(((((((textureLod(shadowMap, vec3((_1597 + _1593.xy) * shadowSpace, _1568 + min(_1593.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1597 + _1610.xy) * shadowSpace, _1568 + min(_1610.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1597 + _1624.xy) * shadowSpace, _1568 + min(_1624.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1597 + _1638.xy) * shadowSpace, _1568 + min(_1638.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1651 / clamp(1.5 * _1580, shadowTexel * 0.3125, _1651), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _1889 = clamp(((_1478 - _1400) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _2030;
            if (_1889 > 0.0)
            {
                int _1893 = _1479 + 1;
                float _2028;
                if (_1893 < shadowCount)
                {
                    vec3 _1914 = vec3(_1382.xy * shadowAreas[_1893].x, _1495);
                    vec3 _1919 = vec3(_1383.xy * shadowAreas[_1893].x, _1497);
                    float _1929 = shadowTexel * 0.75;
                    vec2 _1932 = vec3(((_1404 * shadowAreas[_1893].x) + vec2(0.5)) + shadowAreas[_1893].yz, _1381.z).xy + (_1528 * shadowTexel);
                    float _1933 = _1381.z - ((shadowTexelDepth / shadowAreas[_1893].x) * (1.0 + (2.5 * _1513)));
                    vec2 _1941 = abs(_1914.xy) + abs(_1919.xy);
                    float _1945 = max(max(_1941.x, _1941.y), 1.0000000116860974230803549289703e-07);
                    float _1948 = min(1.0, (10.0 * shadowTexel) / _1945);
                    float _1949 = 0.560000002384185791015625 * _1948;
                    vec3 _1950 = _1914 * _1949;
                    float _1951 = 0.189999997615814208984375 * _1948;
                    vec3 _1952 = _1914 * _1951;
                    vec3 _1953 = _1919 * _1949;
                    vec3 _1954 = _1919 * _1951;
                    float _1956 = shadowTexel * (-0.75);
                    vec3 _1958 = (_1952 + _1953) + vec3(_1956, _1956, 0.0);
                    vec2 _1962 = vec2(float(_1893 - 2 * (_1893 / 2)), float(_1893 / 2)) + vec3(_1932, _1933).xy;
                    vec3 _1975 = (_1950 - _1954) + vec3(_1929, _1956, 0.0);
                    vec3 _1989 = (_1954 - _1950) + vec3(_1956, _1929, 0.0);
                    vec3 _2003 = (vec3(_1929, _1929, 0.0) - _1952) - _1953;
                    float _2016 = 2.5 * shadowTexel;
                    _2028 = clamp(((((((textureLod(shadowMap, vec3((_1962 + _1958.xy) * shadowSpace, _1933 + min(_1958.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1962 + _1975.xy) * shadowSpace, _1933 + min(_1975.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1962 + _1989.xy) * shadowSpace, _1933 + min(_1989.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1962 + _2003.xy) * shadowSpace, _1933 + min(_2003.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2016 / clamp(1.5 * _1945, shadowTexel * 0.3125, _2016), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _2028 = 1.0;
                }
                _2030 = mix(_1885, _2028, _1889);
            }
            else
            {
                _2030 = _1885;
            }
            _2032 = 1.0 - _2030;
            break;
        } while(false);
        float _2033 = 1.0 - _2032;
        float _2074;
        if (softShadows != 0)
        {
            float _2050 = (0.02999999932944774627685546875 * _436) + 0.0199999995529651641845703125;
            bool _2053 = abs(dFdx(_436)) < _2050;
            float _2058 = float(abs(dFdy(_436)) < _2050);
            float _2069 = 2.0;
            float _2070 = 1.0;
            _2074 = ((_2033 + (float(_2053) * (_2033 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_2033))))) + (_2058 * (_2033 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_2033))))) / ((_2053 ? 2.0 : 1.0) + _2058);
        }
        else
        {
            _2074 = _2033;
        }
        bool _2115;
        if (_575)
        {
            bool _2083;
            if (_1385 != 0)
            {
                _2083 = shadowCount == 0;
            }
            else
            {
                _2083 = true;
            }
            bool _2089;
            if (!_2083)
            {
                _2089 = _1381.z > 1.0;
            }
            else
            {
                _2089 = true;
            }
            bool _2114;
            if (!_2089)
            {
                int _2095 = shadowCount - 1;
                vec2 _2104 = abs(((_1381.xy - vec2(0.5)) * shadowAreas[_2095].x) + shadowAreas[_2095].yz);
                _2114 = (max(_2104.x, _2104.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
            }
            else
            {
                _2114 = true;
            }
            _2115 = _2114;
        }
        else
        {
            _2115 = false;
        }
        float _2237;
        if (_2115)
        {
            float _2121 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2123;
            _2123 = 1.0;
            float _2124;
            int _2126 = 0;
            for (;;)
            {
                bool _2134;
                if (_2126 < 16)
                {
                    _2134 = _2126 < capsuleCount;
                }
                else
                {
                    _2134 = false;
                }
                if (_2134)
                {
                    vec3 _2139 = capsuleBodies[_2126].xyz - pass_TEXCOORD0;
                    vec3 _2143 = _2139 - (_1366 * clamp(dot(_2139, _1366), 0.0, 10000.0));
                    if (dot(_2143, _2143) > (capsuleParts[_2126].z * capsuleParts[_2126].z))
                    {
                        _2124 = _2123;
                        int _2127 = _2126 + 1;
                        _2123 = _2124;
                        _2126 = _2127;
                        continue;
                    }
                    int _2153 = int(capsuleParts[_2126].x);
                    int _2156 = int(capsuleParts[_2126].y);
                    float _2158;
                    _2158 = _2123;
                    float _2159;
                    int _2161 = _2153;
                    for (;;)
                    {
                        bool _2170;
                        if (_2161 < (_2153 + _2156))
                        {
                            _2170 = _2161 < 96;
                        }
                        else
                        {
                            _2170 = false;
                        }
                        if (_2170)
                        {
                            float _2235;
                            do
                            {
                                vec3 _2178 = capsuleFrom[_2161].xyz - pass_TEXCOORD0;
                                vec3 _2182 = capsuleTo[_2161].xyz - capsuleFrom[_2161].xyz;
                                float _2184 = max(dot(_2182, _2182), 9.9999999392252902907785028219223e-09);
                                float _2185 = dot(_1366, _2182);
                                float _2187 = dot(_2182, _2178);
                                float _2189 = _2184 - (_2185 * _2185);
                                vec3 _2194 = _2178 + (_2182 * clamp((-_2187) / _2184, 0.0, 1.0));
                                if (dot(_2194, _2194) < ((2.25 * capsuleFrom[_2161].w) * capsuleFrom[_2161].w))
                                {
                                    _2235 = 1.0;
                                    break;
                                }
                                float _2210;
                                if (_2189 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2210 = clamp(((dot(_1366, _2178) * _2184) - (_2185 * _2187)) / _2189, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2210 = 0.0;
                                }
                                vec3 _2216 = _2178 + (_2182 * clamp(((_2185 * _2210) - _2187) / _2184, 0.0, 1.0));
                                float _2218 = clamp(dot(_1366, _2216), 0.0, 10000.0);
                                float _2219 = max(_2218, capsuleFrom[_2161].w);
                                float _2223 = length(_2216 - (_1366 * _2218)) / _2219;
                                float _2224 = capsuleFrom[_2161].w / _2219;
                                _2235 = 1.0 - clamp((min(_2223 + _2224, _2121) - max(_2223 - _2224, -_2121)) / (2.0 * _2121), 0.0, 1.0);
                                break;
                            } while(false);
                            _2159 = _2158 * _2235;
                            _2158 = _2159;
                            _2161++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2124 = _2158;
                    int _2127 = _2126 + 1;
                    _2123 = _2124;
                    _2126 = _2127;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2237 = _2074 * _2123;
        }
        else
        {
            _2237 = _2074;
        }
        float _2283;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2283 = 1.0;
                break;
            }
            vec2 _2260 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2262 = abs(_2260 - vec2(0.5));
            _2283 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2260, 0.0).x, clamp((0.5 - max(_2262.x, _2262.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _2285 = dot(_407, _1366);
        float _2286 = clamp(_2285, 0.0, 1.0);
        vec3 _2288 = normalize(_1366 + _321);
        float _2290 = clamp(dot(_407, _2288), 0.0, 1.0);
        float _2293 = _421 * _421;
        float _2294 = _2293 * _2293;
        float _2298 = (((_2290 * _2294) - _2290) * _2290) + 1.0;
        float _2300 = _2293 / clamp(_2293, 0.0, 1.0);
        float _2306 = 1.0 - _2294;
        _2339 = _1363 + ((((sunColor * _2286) * (_423 + ((_430 + ((vec3(_1158) - _430) * pow(1.0 - clamp(dot(_321, _2288), 0.0, 1.0), 5.0))) * min((((_2294 / (_2298 * _2298)) * _2300) * _2300) * (0.5 / max((_2286 * sqrt(((_432 * _432) * _2306) + _2294)) + (_432 * sqrt(((_2286 * _2286) * _2306) + _2294)), 9.9999997473787516355514526367188e-05)), 64.0)))) + ((sunColor * _423) * (surfaceGlow.w * clamp(-_2285, 0.0, 1.0)))) * (_2237 * _2283));
    }
    else
    {
        _2339 = _1363;
    }
    vec3 _2341;
    _2341 = _2339;
    vec3 _2342;
    int _2344 = 0;
    for (;;)
    {
        bool _2354;
        if (_2344 < 32)
        {
            _2354 = _2344 < lightCount;
        }
        else
        {
            _2354 = false;
        }
        if (_2354)
        {
            int _2366 = int(lightColor[_2344].w);
            int _2367 = _2366 & 3;
            int _2370 = ((_2366 >> 2) & 15) - 1;
            bvec3 _2381 = bvec3((_2366 & 64) != 0);
            vec3 _2382 = vec3(_2381.x ? vec3(0.0).x : _423.x, _2381.y ? vec3(0.0).y : _423.y, _2381.z ? vec3(0.0).z : _423.z);
            vec3 _2853;
            do
            {
                if (_2367 == 2)
                {
                    vec3 _2636;
                    do
                    {
                        vec3 _2390 = lightPlace[_2344].xyz - pass_TEXCOORD0;
                        float _2391 = dot(_2390, lightAim[_2344].xyz);
                        float _2393 = dot(_2390, _2390);
                        bool _2399;
                        if ((-_2391) > 0.0)
                        {
                            _2399 = _2393 > (lightPlace[_2344].w * lightPlace[_2344].w);
                        }
                        else
                        {
                            _2399 = true;
                        }
                        if (_2399)
                        {
                            _2636 = vec3(0.0);
                            break;
                        }
                        vec3 _2406 = normalize(cross(lightAim[_2344].xyz, lightSide[_2344].xyz)) * lightSide[_2344].w;
                        vec3 _2407 = lightPlace[_2344].xyz - lightSide[_2344].xyz;
                        vec3 _2410 = normalize((_2407 - _2406) - pass_TEXCOORD0);
                        vec3 _2411 = lightPlace[_2344].xyz + lightSide[_2344].xyz;
                        vec3 _2414 = normalize((_2411 - _2406) - pass_TEXCOORD0);
                        vec3 _2417 = normalize((_2411 + _2406) - pass_TEXCOORD0);
                        vec3 _2420 = normalize((_2407 + _2406) - pass_TEXCOORD0);
                        float _2422 = dot(_2410, _2414);
                        float _2423 = abs(_2422);
                        float _2431 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2423)) * _2423)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2423) * _2423));
                        float _2442;
                        if (_2422 > 0.0)
                        {
                            _2442 = _2431;
                        }
                        else
                        {
                            _2442 = (0.5 * inversesqrt(max(1.0 - (_2422 * _2422), 1.0000000116860974230803549289703e-07))) - _2431;
                        }
                        float _2445 = dot(_2414, _2417);
                        float _2446 = abs(_2445);
                        float _2454 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2446)) * _2446)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2446) * _2446));
                        float _2465;
                        if (_2445 > 0.0)
                        {
                            _2465 = _2454;
                        }
                        else
                        {
                            _2465 = (0.5 * inversesqrt(max(1.0 - (_2445 * _2445), 1.0000000116860974230803549289703e-07))) - _2454;
                        }
                        float _2469 = dot(_2417, _2420);
                        float _2470 = abs(_2469);
                        float _2478 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2470)) * _2470)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2470) * _2470));
                        float _2489;
                        if (_2469 > 0.0)
                        {
                            _2489 = _2478;
                        }
                        else
                        {
                            _2489 = (0.5 * inversesqrt(max(1.0 - (_2469 * _2469), 1.0000000116860974230803549289703e-07))) - _2478;
                        }
                        float _2493 = dot(_2420, _2410);
                        float _2494 = abs(_2493);
                        float _2502 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2494)) * _2494)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2494) * _2494));
                        float _2513;
                        if (_2493 > 0.0)
                        {
                            _2513 = _2502;
                        }
                        else
                        {
                            _2513 = (0.5 * inversesqrt(max(1.0 - (_2493 * _2493), 1.0000000116860974230803549289703e-07))) - _2502;
                        }
                        vec3 _2515 = (((cross(_2410, _2414) * _2442) + (cross(_2414, _2417) * _2465)) + (cross(_2417, _2420) * _2489)) + (cross(_2420, _2410) * _2513);
                        vec3 _2522;
                        if (dot(_2515, _2390) < 0.0)
                        {
                            _2522 = -_2515;
                        }
                        else
                        {
                            _2522 = _2515;
                        }
                        float _2523 = length(_2522);
                        float _2531 = _2393 / (lightPlace[_2344].w * lightPlace[_2344].w);
                        float _2534 = clamp(1.0 - (_2531 * _2531), 0.0, 1.0);
                        float _2537 = (4.0 * length(lightSide[_2344].xyz)) * lightSide[_2344].w;
                        float _2544 = dot(_706, lightAim[_2344].xyz);
                        float _2551;
                        if (_2544 < (-0.001000000047497451305389404296875))
                        {
                            _2551 = _2391 / _2544;
                        }
                        else
                        {
                            _2551 = sqrt(_2393);
                        }
                        vec3 _2554 = (pass_TEXCOORD0 + (_706 * _2551)) - lightPlace[_2344].xyz;
                        vec3 _2569 = ((lightPlace[_2344].xyz + (lightSide[_2344].xyz * clamp(dot(_2554, lightSide[_2344].xyz) / max(dot(lightSide[_2344].xyz, lightSide[_2344].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_2406 * clamp(dot(_2554, _2406) / max(dot(_2406, _2406), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _2571 = max(length(_2569), 0.001000000047497451305389404296875);
                        vec3 _2573 = vec3(_2571);
                        vec3 _2581 = _2569 / _2573;
                        float _2588 = clamp(dot(_407, _2581), 0.0, 1.0);
                        vec3 _2590 = normalize(_2581 + _321);
                        float _2592 = clamp(dot(_407, _2590), 0.0, 1.0);
                        float _2595 = _421 * _421;
                        float _2596 = _2595 * _2595;
                        float _2600 = (((_2592 * _2596) - _2592) * _2592) + 1.0;
                        float _2603 = _2595 / clamp(_2595 + clamp((sqrt(_2537) * 0.25) / _2571, 0.0, 1.0), 0.0, 1.0);
                        float _2609 = 1.0 - _2596;
                        vec3 _2634 = (((((_2382 * lightColor[_2344].xyz) * max(((_2523 * _2523) + dot(_407, _2522)) / (_2523 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_2537, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_2344].xyz * clamp(dot((-_2569) / _2573, lightAim[_2344].xyz), 0.0, 1.0)) / vec3(max(_2571 * _2571, 0.00999999977648258209228515625))) * _2588) * ((_430 + ((vec3(_1158) - _430) * pow(1.0 - clamp(dot(_321, _2590), 0.0, 1.0), 5.0))) * min((((_2596 / (_2600 * _2600)) * _2603) * _2603) * (0.5 / max((_2588 * sqrt(((_432 * _432) * _2609) + _2596)) + (_432 * sqrt(((_2588 * _2588) * _2609) + _2596)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _2534;
                        _2636 = _2634 * _2534;
                        break;
                    } while(false);
                    _2853 = _2636;
                    break;
                }
                vec3 _2637 = lightPlace[_2344].xyz - pass_TEXCOORD0;
                float _2638 = dot(_2637, _2637);
                bool _2639 = _2367 == 3;
                float _2646;
                if (_2639)
                {
                    _2646 = max(length(lightSide[_2344].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _2646 = 0.0;
                }
                float _2647 = lightPlace[_2344].w + _2646;
                if (_2638 > (_2647 * _2647))
                {
                    _2853 = vec3(0.0);
                    break;
                }
                vec3 _2698;
                float _2699;
                vec3 _2700;
                if (_2639)
                {
                    vec3 _2656 = lightSide[_2344].xyz / vec3(_2646);
                    float _2657 = dot(_2637, _2656);
                    float _2664 = max(sqrt(max(_2638 - (_2657 * _2657), 0.0)), max(lightAim[_2344].w, 0.0500000007450580596923828125));
                    vec3 _2668 = lightPlace[_2344].xyz + (_2656 * clamp(-_2657, -_2646, _2646));
                    vec3 _2669 = _2668 - pass_TEXCOORD0;
                    float _2685 = dot(lightSide[_2344].xyz, _706);
                    _2698 = lightPlace[_2344].xyz + (lightSide[_2344].xyz * clamp(((dot(_706, _2637) * _2685) - dot(_2637, lightSide[_2344].xyz)) / max(dot(lightSide[_2344].xyz, lightSide[_2344].xyz) - (_2685 * _2685), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _2699 = ((atan((_2646 + _2657) / _2664) + atan((_2646 - _2657) / _2664)) / ((2.0 * _2646) * _2664)) * max(dot(_2669, _2669), max(lightAim[_2344].w * lightAim[_2344].w, 0.00999999977648258209228515625));
                    _2700 = _2668;
                }
                else
                {
                    _2698 = lightPlace[_2344].xyz;
                    _2699 = 1.0;
                    _2700 = lightPlace[_2344].xyz;
                }
                vec3 _2701 = _2700 - pass_TEXCOORD0;
                float _2702 = dot(_2701, _2701);
                float _2704 = _2702 / (lightPlace[_2344].w * lightPlace[_2344].w);
                float _2707 = clamp(1.0 - (_2704 * _2704), 0.0, 1.0);
                vec3 _2714 = (lightColor[_2344].xyz * ((_2707 * _2707) / max(_2702, max(lightAim[_2344].w * lightAim[_2344].w, 0.00999999977648258209228515625)))) * _2699;
                vec3 _2717 = _2701 * inversesqrt(max(_2702, 9.9999999747524270787835121154785e-07));
                vec3 _2730;
                if (_2367 == 1)
                {
                    float _2727 = clamp((dot(-_2717, lightAim[_2344].xyz) - lightSide[_2344].x) * lightSide[_2344].y, 0.0, 1.0);
                    _2730 = _2714 * (_2727 * _2727);
                }
                else
                {
                    _2730 = _2714;
                }
                bool _2735;
                if (lightAim[_2344].w <= 0.0)
                {
                    _2735 = _2367 != 3;
                }
                else
                {
                    _2735 = false;
                }
                if (_2735)
                {
                    float _2739 = clamp(dot(_407, _2717), 0.0, 1.0);
                    vec3 _2741 = normalize(_2717 + _321);
                    float _2743 = clamp(dot(_407, _2741), 0.0, 1.0);
                    float _2746 = _421 * _421;
                    float _2747 = _2746 * _2746;
                    float _2751 = (((_2743 * _2747) - _2743) * _2743) + 1.0;
                    float _2753 = _2746 / clamp(_2746, 0.0, 1.0);
                    float _2759 = 1.0 - _2747;
                    _2853 = (_2730 * _2739) * (_2382 + ((_430 + ((vec3(_1158) - _430) * pow(1.0 - clamp(dot(_321, _2741), 0.0, 1.0), 5.0))) * min((((_2747 / (_2751 * _2751)) * _2753) * _2753) * (0.5 / max((_2739 * sqrt(((_432 * _432) * _2759) + _2747)) + (_432 * sqrt(((_2739 * _2739) * _2759) + _2747)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _2784 = _2698 - pass_TEXCOORD0;
                vec3 _2787 = (_706 * dot(_2784, _706)) - _2784;
                vec3 _2794 = _2784 + (_2787 * clamp(lightAim[_2344].w * inversesqrt(max(dot(_2787, _2787), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _2796 = max(length(_2794), 0.001000000047497451305389404296875);
                vec3 _2802 = _2794 / vec3(_2796);
                float _2807 = clamp(dot(_407, _2802), 0.0, 1.0);
                vec3 _2809 = normalize(_2802 + _321);
                float _2811 = clamp(dot(_407, _2809), 0.0, 1.0);
                float _2814 = _421 * _421;
                float _2815 = _2814 * _2814;
                float _2819 = (((_2811 * _2815) - _2811) * _2811) + 1.0;
                float _2822 = _2814 / clamp(_2814 + clamp((lightAim[_2344].w * 0.5) / _2796, 0.0, 1.0), 0.0, 1.0);
                float _2828 = 1.0 - _2815;
                _2853 = ((_2730 * clamp(dot(_407, _2717), 0.0, 1.0)) * _2382) + ((_2730 * _2807) * ((_430 + ((vec3(_1158) - _430) * pow(1.0 - clamp(dot(_321, _2809), 0.0, 1.0), 5.0))) * min((((_2815 / (_2819 * _2819)) * _2822) * _2822) * (0.5 / max((_2807 * sqrt(((_432 * _432) * _2828) + _2815)) + (_432 * sqrt(((_2807 * _2807) * _2828) + _2815)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _2860;
            if (_2370 >= 0)
            {
                _2860 = any(greaterThan(_2853, _2341 * 0.00999999977648258209228515625));
            }
            else
            {
                _2860 = false;
            }
            vec3 _3175;
            if (_2860)
            {
                float _3173;
                do
                {
                    vec3 _3000 = pass_TEXCOORD0 - lightPlace[_2344].xyz;
                    float _3009 = ((2.0 * lightShadowPlace[_2370].w) * length(_3000)) / (lightShadowPlace[_2370].z / lightShadowTexel);
                    vec3 _3019 = _3000 + ((_407 * _3009) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_407, -normalize(_3000)), 0.0, 1.0)))));
                    bool _3025;
                    if (_2367 != 0)
                    {
                        _3025 = _2367 == 3;
                    }
                    else
                    {
                        _3025 = true;
                    }
                    vec3 _3103;
                    vec2 _3104;
                    if (_3025)
                    {
                        int _3094;
                        vec3 _3095;
                        do
                        {
                            vec3 _3043 = abs(_3019);
                            float _3044 = _3043.x;
                            float _3045 = _3043.y;
                            bool _3051;
                            if (_3044 >= _3045)
                            {
                                _3051 = _3044 >= _3043.z;
                            }
                            else
                            {
                                _3051 = false;
                            }
                            if (_3051)
                            {
                                bool _3055 = _3019.x > 0.0;
                                float _3063;
                                if (_3055)
                                {
                                    _3063 = _3019.z;
                                }
                                else
                                {
                                    _3063 = -_3019.z;
                                }
                                _3094 = _3055 ? 0 : 1;
                                _3095 = vec3(_3063, _3019.y, _3044);
                                break;
                            }
                            float _3066 = _3043.z;
                            if (_3045 >= _3066)
                            {
                                bool _3071 = _3019.y > 0.0;
                                float _3079;
                                if (_3071)
                                {
                                    _3079 = _3019.x;
                                }
                                else
                                {
                                    _3079 = -_3019.x;
                                }
                                _3094 = _3071 ? 2 : 3;
                                _3095 = vec3(_3079, _3019.z, _3045);
                                break;
                            }
                            bool _3083 = _3019.z > 0.0;
                            float _3091;
                            if (_3083)
                            {
                                _3091 = -_3019.x;
                            }
                            else
                            {
                                _3091 = _3019.x;
                            }
                            _3094 = _3083 ? 4 : 5;
                            _3095 = vec3(_3091, _3019.y, _3066);
                            break;
                        } while(false);
                        _3103 = _3095;
                        _3104 = lightShadowPlace[_2370].xy + (vec2(float(_3094 - 3 * (_3094 / 3)), float(_3094 / 3)) * lightShadowPlace[_2370].z);
                    }
                    else
                    {
                        bvec3 _3032 = bvec3(abs(lightAim[_2344].y) > 0.9900000095367431640625);
                        vec3 _3035 = normalize(cross(lightAim[_2344].xyz, vec3(_3032.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _3032.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _3032.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _3103 = vec3(dot(_3019, _3035), dot(_3019, cross(_3035, lightAim[_2344].xyz)), dot(_3019, lightAim[_2344].xyz));
                        _3104 = lightShadowPlace[_2370].xy;
                    }
                    if (_3103.z <= 0.0500000007450580596923828125)
                    {
                        _3173 = 1.0;
                        break;
                    }
                    vec2 _3114 = ((_3103.xy / vec2(_3103.z * lightShadowPlace[_2370].w)) * 0.5) + vec2(0.5);
                    bool _3122;
                    if (!any(lessThan(_3114, vec2(0.0))))
                    {
                        _3122 = any(greaterThan(_3114, vec2(1.0)));
                    }
                    else
                    {
                        _3122 = true;
                    }
                    if (_3122)
                    {
                        _3173 = 1.0;
                        break;
                    }
                    float _3132 = (lightPlace[_2344].w / (lightPlace[_2344].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_3103.z - (_3009 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _3133 = vec2(lightShadowTexel);
                    vec2 _3134 = _3104 + _3133;
                    vec2 _3137 = (_3104 + vec2(lightShadowPlace[_2370].z)) - _3133;
                    vec2 _3139 = _3104 + (_3114 * lightShadowPlace[_2370].z);
                    float _3140 = lightShadowTexel * 1.7000000476837158203125;
                    float _3148;
                    _3148 = textureLod(lightShadowMap, vec3(clamp(_3139, _3134, _3137), _3132), 0.0) * 1.5;
                    for (int _3151 = 0; _3151 < 8; )
                    {
                        float _3157 = (float(_3151) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _3148 += textureLod(lightShadowMap, vec3(clamp(_3139 + ((vec2(cos(_3157), sin(_3157)) * (((_3151 - 2 * (_3151 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _3140), _3134, _3137), _3132), 0.0);
                        _3151++;
                        continue;
                    }
                    _3173 = _3148 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _3175 = _2853 * _3173;
            }
            else
            {
                bool _2869;
                if ((_2366 >= 128) ? _575 : false)
                {
                    _2869 = any(greaterThan(_2853, vec3(0.0)));
                }
                else
                {
                    _2869 = false;
                }
                vec3 _2995;
                if (_2869)
                {
                    vec3 _2872 = lightPlace[_2344].xyz - pass_TEXCOORD0;
                    float _2874 = max(length(_2872), 0.001000000047497451305389404296875);
                    vec3 _2876 = _2872 / vec3(_2874);
                    float _2879 = max(max(lightAim[_2344].w, 0.0199999995529651641845703125) / _2874, 0.00200000009499490261077880859375);
                    float _2881;
                    _2881 = 1.0;
                    float _2882;
                    int _2884 = 0;
                    for (;;)
                    {
                        bool _2892;
                        if (_2884 < 16)
                        {
                            _2892 = _2884 < capsuleCount;
                        }
                        else
                        {
                            _2892 = false;
                        }
                        if (_2892)
                        {
                            vec3 _2897 = capsuleBodies[_2884].xyz - pass_TEXCOORD0;
                            vec3 _2901 = _2897 - (_2876 * clamp(dot(_2897, _2876), 0.0, _2874));
                            if (dot(_2901, _2901) > (capsuleParts[_2884].z * capsuleParts[_2884].z))
                            {
                                _2882 = _2881;
                                int _2885 = _2884 + 1;
                                _2881 = _2882;
                                _2884 = _2885;
                                continue;
                            }
                            int _2911 = int(capsuleParts[_2884].x);
                            int _2914 = int(capsuleParts[_2884].y);
                            float _2916;
                            _2916 = _2881;
                            float _2917;
                            int _2919 = _2911;
                            for (;;)
                            {
                                bool _2928;
                                if (_2919 < (_2911 + _2914))
                                {
                                    _2928 = _2919 < 96;
                                }
                                else
                                {
                                    _2928 = false;
                                }
                                if (_2928)
                                {
                                    float _2993;
                                    do
                                    {
                                        vec3 _2936 = capsuleFrom[_2919].xyz - pass_TEXCOORD0;
                                        vec3 _2940 = capsuleTo[_2919].xyz - capsuleFrom[_2919].xyz;
                                        float _2942 = max(dot(_2940, _2940), 9.9999999392252902907785028219223e-09);
                                        float _2943 = dot(_2876, _2940);
                                        float _2945 = dot(_2940, _2936);
                                        float _2947 = _2942 - (_2943 * _2943);
                                        vec3 _2952 = _2936 + (_2940 * clamp((-_2945) / _2942, 0.0, 1.0));
                                        if (dot(_2952, _2952) < ((2.25 * capsuleFrom[_2919].w) * capsuleFrom[_2919].w))
                                        {
                                            _2993 = 1.0;
                                            break;
                                        }
                                        float _2968;
                                        if (_2947 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2968 = clamp(((dot(_2876, _2936) * _2942) - (_2943 * _2945)) / _2947, 0.0, _2874);
                                        }
                                        else
                                        {
                                            _2968 = 0.0;
                                        }
                                        vec3 _2974 = _2936 + (_2940 * clamp(((_2943 * _2968) - _2945) / _2942, 0.0, 1.0));
                                        float _2976 = clamp(dot(_2876, _2974), 0.0, _2874);
                                        float _2977 = max(_2976, capsuleFrom[_2919].w);
                                        float _2981 = length(_2974 - (_2876 * _2976)) / _2977;
                                        float _2982 = capsuleFrom[_2919].w / _2977;
                                        _2993 = 1.0 - clamp((min(_2981 + _2982, _2879) - max(_2981 - _2982, -_2879)) / (2.0 * _2879), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2917 = _2916 * _2993;
                                    _2916 = _2917;
                                    _2919++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2882 = _2916;
                            int _2885 = _2884 + 1;
                            _2881 = _2882;
                            _2884 = _2885;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2995 = _2853 * _2881;
                }
                else
                {
                    _2995 = _2853;
                }
                _3175 = _2995;
            }
            _2342 = _2341 + _3175;
            _2341 = _2342;
            _2344++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _3194;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _3187 = texture(texture5, pass_TEXCOORD1).xyz;
        _3194 = surfaceGlow.xyz * (_3187 * ((_3187 * ((_3187 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _3194 = surfaceGlow.xyz;
    }
    vec3 _3198 = (_2341 + _3194) * exposure;
    vec3 _3270;
    do
    {
        if (airHides.y <= 0.0)
        {
            _3270 = _3198;
            break;
        }
        float _3207 = max(length(_433), 0.001000000047497451305389404296875);
        float _3209 = dot(_433, sunDirection) / _3207;
        float _3212 = airAhead * airAhead;
        float _3218 = inversesqrt(max((1.0 + _3212) - ((2.0 * airAhead) * _3209), 9.9999997473787516355514526367188e-05));
        float _3247 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _3250 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _3251 = _3250 - _3247;
        float _3265;
        if (abs(_3251) > 0.001000000047497451305389404296875)
        {
            _3265 = (exp(-_3247) - exp(-_3250)) / _3251;
        }
        else
        {
            _3265 = exp(-_3247);
        }
        _3270 = mix(((airEven * (1.0 + (_3209 * _3209))) + (airForward * ((((1.0 - _3212) * _3218) * _3218) * _3218))) + airAround, _3198, exp((-airHides) * (_3207 * _3265)));
        break;
    } while(false);
    vec3 _3308;
    if (isUnbounded != 0)
    {
        _3308 = _3270;
    }
    else
    {
        vec3 _3307;
        do
        {
            float _3283 = max(_3270.x, max(_3270.y, _3270.z));
            if (_3283 < 0.7599999904632568359375)
            {
                _3307 = _3270;
                break;
            }
            float _3289 = 1.0 - (0.0576000027358531951904296875 / (_3283 + (-0.519999980926513671875)));
            _3307 = mix(mix(vec3(_3289), (_3270 * _3289) / vec3(_3283), vec3(1.0 / ((0.1500000059604644775390625 * (_3283 - _3289)) + 1.0))), mix(_3270, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3270, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3270)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _3308 = _3307;
    }
    bool _3313;
    vec3 _3331;
    do
    {
        _3313 = mistAhead.w <= 0.0;
        if (_3313)
        {
            _3331 = viewPos;
            break;
        }
        vec3 _3318 = pass_TEXCOORD0 - mistEye;
        _3331 = mistEye + (_3318 * min(1.0 / max(dot(_3318, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _3403;
    do
    {
        if (fogThickness <= 0.0)
        {
            _3403 = _3308;
            break;
        }
        vec3 _3339 = pass_TEXCOORD0 - _3331;
        float _3344 = sqrt(dot(_3339, _3339) * dot(sunDirection.xz, sunDirection.xz));
        float _3353;
        if (_3344 > 9.9999997473787516355514526367188e-05)
        {
            _3353 = clamp(dot(_3339.xz, sunDirection.xz) / _3344, 0.0, 1.0);
        }
        else
        {
            _3353 = 0.0;
        }
        float _3380 = max((_3331.y - fogFloor) * fogThinning, -4.0);
        float _3383 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _3384 = _3383 - _3380;
        float _3398;
        if (abs(_3384) > 0.001000000047497451305389404296875)
        {
            _3398 = (exp(-_3380) - exp(-_3383)) / _3384;
        }
        else
        {
            _3398 = exp(-_3380);
        }
        _3403 = mix(mix(fogColor, fogSunColor, vec3(_3353)) + (fogGlow * pow(clamp(dot(normalize(_3339), sunDirection), 0.0, 1.0), 12.0)), _3308, vec3(exp(((-fogThickness) * length(_3339)) * _3398)));
        break;
    } while(false);
    vec3 _3537;
    do
    {
        if (_3313)
        {
            _3537 = _3403;
            break;
        }
        vec3 _3410 = pass_TEXCOORD0 - mistEye;
        float _3414 = dot(_3410, mistAhead.xyz);
        vec2 _3428 = vec2(0.5) + ((vec2(dot(_3410, mistAcross.xyz), dot(_3410, mistUpward.xyz)) * 0.5) / vec2(max(_3414, 9.9999997473787516355514526367188e-05)));
        float _3436 = sqrt(clamp(_3414 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _3439 = floor(_3436 + (-0.5));
        float _3440 = (_3436 - 1.0) - _3439;
        float _3441 = _3439 - 1.0;
        vec4 _3466;
        do
        {
            if (_3441 < 0.0)
            {
                _3466 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3456 = mistTile.xy * 0.5;
            _3466 = textureLod(mistMap, (vec2(_3441 - mistTile.z * trunc(_3441 / mistTile.z), floor(_3441 / mistTile.z)) + clamp(_3428, _3456, vec2(1.0) - _3456)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3467 = 0.5 - _3440;
        float _3473 = min(_3439 + 1.0, mistUpward.w - 1.0);
        vec4 _3498;
        do
        {
            if (_3473 < 0.0)
            {
                _3498 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3488 = mistTile.xy * 0.5;
            _3498 = textureLod(mistMap, (vec2(_3473 - mistTile.z * trunc(_3473 / mistTile.z), floor(_3473 / mistTile.z)) + clamp(_3428, _3488, vec2(1.0) - _3488)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3499 = 0.5 + _3440;
        vec4 _3527;
        do
        {
            if (_3439 < 0.0)
            {
                _3527 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3517 = mistTile.xy * 0.5;
            _3527 = textureLod(mistMap, (vec2(_3439 - mistTile.z * trunc(_3439 / mistTile.z), floor(_3439 / mistTile.z)) + clamp(_3428, _3517, vec2(1.0) - _3517)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _3532 = ((_3466 * ((0.5 * _3467) * _3467)) + (_3527 * (0.75 - (_3440 * _3440)))) + (_3498 * ((0.5 * _3499) * _3499));
        _3537 = (_3403 * _3532.w) + _3532.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_3537, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
