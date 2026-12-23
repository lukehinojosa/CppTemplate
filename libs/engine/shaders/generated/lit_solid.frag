// Made from lit_solid.frag.hlsl by tools/build_shaders.py; edit that file instead. 7fe07ffcce334340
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
    vec4 _289 = texture(texture0, pass_TEXCOORD1);
    vec3 _306 = vec4(mix(vec3(1.0), (_289 * colDiffuse).xyz, vec3(clamp(pass_TEXCOORD2.w, 0.0, 1.0))) * clamp(pass_TEXCOORD2.xyz, vec3(0.0), vec3(1.0)), 1.0).xyz;
    vec3 _311 = _306 * ((_306 * ((_306 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _316 = normalize(pass_TEXCOORD3);
    vec3 _320 = normalize(viewPos - pass_TEXCOORD0);
    float _333;
    if ((surfaceMaps & 1) != 0)
    {
        _333 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _333 = surfaceNumbers.x;
    }
    float _344;
    if ((surfaceMaps & 4) != 0)
    {
        _344 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _344 = surfaceNumbers.y;
    }
    float _354;
    if ((surfaceMaps & 8) != 0)
    {
        _354 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _354 = 1.0;
    }
    vec3 _406;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _369 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _370 = dFdx(pass_TEXCOORD1);
        vec2 _371 = dFdy(pass_TEXCOORD1);
        vec3 _372 = dFdx(pass_TEXCOORD0);
        vec3 _374 = cross(dFdy(pass_TEXCOORD0), _316);
        vec3 _375 = cross(_316, _372);
        vec3 _380 = (_374 * _370.x) + (_375 * _371.x);
        vec3 _385 = (_374 * _370.y) + (_375 * _371.y);
        float _394 = inversesqrt(max(max(dot(_380, _380), dot(_385, _385)), 9.9999996826552253889678874634872e-21)) * ((dot(_372, _374) < 0.0) ? (-1.0) : 1.0);
        _406 = normalize((((_380 * _394) * _369.x) - ((_385 * _394) * _369.y)) + (_316 * _369.z));
    }
    else
    {
        _406 = _316;
    }
    float _407 = clamp(_344, 0.07999999821186065673828125, 1.0);
    vec3 _408 = dFdx(_406);
    vec3 _409 = dFdy(_406);
    float _414 = _407 * _407;
    float _420 = sqrt(sqrt(clamp((_414 * _414) + min(0.25 * (dot(_408, _408) + dot(_409, _409)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _422 = _311 * (1.0 - _333);
    vec3 _429 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _311, vec3(_333));
    float _431 = max(dot(_406, _320), 0.001000000047497451305389404296875);
    vec3 _432 = pass_TEXCOORD0 - viewPos;
    float _435 = dot(_432, viewForward);
    float _493;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _493 = 1.0;
            break;
        }
        vec2 _450 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _451 = floor(_450);
        vec2 _452 = _450 - _451;
        float _454;
        float _457;
        _454 = 0.0;
        _457 = 0.0;
        for (int _459 = 0; _459 < 4; )
        {
            vec2 _467 = vec2(float(_459 - 2 * (_459 / 2)), float(_459 / 2));
            vec4 _476 = textureLod(nookMap, ((_451 + _467) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _478 = mix(vec2(1.0) - _452, _452, _467);
            float _489 = ((_478.x * _478.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_476.y - _435) / max(_435, 0.100000001490116119384765625)));
            _454 += _489;
            _457 += (_476.x * _489);
            _459++;
            continue;
        }
        _493 = _457 / _454;
        break;
    } while(false);
    bool _495 = (surfaceMaps & 32) != 0;
    float _500;
    if (_495)
    {
        _500 = mix(1.0, _493, 0.5);
    }
    else
    {
        _500 = _493;
    }
    float _501 = min(_354, _500);
    vec3 _502 = _406 * _406;
    bool _504 = _406.x < 0.0;
    float _508 = _502.x;
    bool _511 = _406.y < 0.0;
    float _515 = _502.y;
    bool _519 = _406.z < 0.0;
    float _523 = _502.z;
    vec3 _526 = (((ambientCube[int(_504)] * _508) + (ambientCube[_511 ? 3 : 2] * _515)) + (ambientCube[_519 ? 5 : 4] * _523)).xyz;
    vec3 _567;
    if (_495)
    {
        vec3 _533 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _534 = _316 * _316;
        _567 = ((_533 * _533) * bakedRange) * clamp(_526 / max((((ambientCube[int(_316.x < 0.0)] * _534.x) + (ambientCube[(_316.y < 0.0) ? 3 : 2] * _534.y)) + (ambientCube[(_316.z < 0.0) ? 5 : 4] * _534.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _567 = _526;
    }
    vec3 _571 = _567 * (1.0 + surfaceMoreSky);
    bool _574 = capsuleCount > 0;
    float _703;
    if (_574)
    {
        float _578;
        _578 = 0.0;
        float _579;
        int _581 = 0;
        for (;;)
        {
            bool _589;
            if (_581 < 16)
            {
                _589 = _581 < capsuleCount;
            }
            else
            {
                _589 = false;
            }
            if (_589)
            {
                vec3 _594 = capsuleBodies[_581].xyz - pass_TEXCOORD0;
                if (dot(_594, _594) > (capsuleBodies[_581].w * capsuleBodies[_581].w))
                {
                    _579 = _578;
                    int _582 = _581 + 1;
                    _578 = _579;
                    _581 = _582;
                    continue;
                }
                int _604 = int(capsuleParts[_581].x);
                int _607 = int(capsuleParts[_581].y);
                float _609;
                _609 = _578;
                float _610;
                int _612 = _604;
                for (;;)
                {
                    bool _621;
                    if (_612 < (_604 + _607))
                    {
                        _621 = _612 < 96;
                    }
                    else
                    {
                        _621 = false;
                    }
                    if (_621)
                    {
                        vec3 _631 = ((capsuleFrom[_612].xyz + capsuleTo[_612].xyz) * 0.5) - pass_TEXCOORD0;
                        if (dot(_631, _631) < (capsuleTo[_612].w * capsuleTo[_612].w))
                        {
                            vec3 _640 = capsuleFrom[_612].xyz - pass_TEXCOORD0;
                            vec3 _641 = capsuleTo[_612].xyz - pass_TEXCOORD0;
                            vec3 _642 = _641 - _640;
                            float _644 = max(dot(_642, _642), 9.9999999392252902907785028219223e-09);
                            float _647 = (-dot(_640, _642)) / _644;
                            vec3 _650 = _640 + (_642 * clamp(_647, 0.0, 1.0));
                            float _652 = max(length(_650), capsuleFrom[_612].w);
                            float _657 = inversesqrt(_644);
                            vec3 _658 = _642 * _657;
                            float _660 = max(length(_640), capsuleFrom[_612].w);
                            float _662 = max(length(_641), capsuleFrom[_612].w);
                            float _688 = capsuleTo[_612].w - ((0.5 * _644) * _657);
                            _610 = _609 + ((clamp((((dot(_406, _640) / _660) + (dot(_406, _641) / _662)) + ((2.0 * dot(_406, _650)) / _652)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _652) * _652) / max(_688 * _688, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_612].w * capsuleFrom[_612].w) / (_652 * _652)) + (((0.6366198062896728515625 * capsuleFrom[_612].w) / max(length(_640 + (_642 * _647)), capsuleFrom[_612].w)) * abs((dot(_641, _658) / _662) - (dot(_640, _658) / _660)))));
                        }
                        else
                        {
                            _610 = _609;
                        }
                        _609 = _610;
                        _612++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                _579 = _609;
                int _582 = _581 + 1;
                _578 = _579;
                _581 = _582;
                continue;
            }
            else
            {
                break;
            }
        }
        _703 = _501 * exp(-_578);
    }
    else
    {
        _703 = _501;
    }
    vec3 _705 = reflect(-_320, _406);
    float _709 = clamp((_420 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _711 = min(floor(_709), 4.0);
    vec4 _713;
    _713 = vec4(0.0);
    vec4 _714;
    int _716 = 0;
    for (;;)
    {
        bool _726;
        if (_716 < 4)
        {
            _726 = _716 < roomCount;
        }
        else
        {
            _726 = false;
        }
        if (_726)
        {
            vec3 _735 = roomHigh[_716].xyz - pass_TEXCOORD0;
            vec3 _736 = min(pass_TEXCOORD0 - roomLow[_716].xyz, _735);
            float _742 = min(_736.x, min(_736.y, _736.z)) + 0.0500000007450580596923828125;
            float _747 = clamp(_742 * 2.857142925262451171875, 0.0, 1.0) + ((_742 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_747 <= 0.0)
            {
                _714 = _713;
                int _717 = _716 + 1;
                _713 = _714;
                _716 = _717;
                continue;
            }
            float _751 = _705.x;
            float _758;
            if (_751 < 0.0)
            {
                _758 = min(_751, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _758 = max(_751, 9.9999997473787516355514526367188e-06);
            }
            float _759 = _705.y;
            float _766;
            if (_759 < 0.0)
            {
                _766 = min(_759, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _766 = max(_759, 9.9999997473787516355514526367188e-06);
            }
            float _767 = _705.z;
            float _774;
            if (_767 < 0.0)
            {
                _774 = min(_767, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _774 = max(_767, 9.9999997473787516355514526367188e-06);
            }
            vec3 _775 = vec3(_758, _766, _774);
            vec3 _779 = max((roomLow[_716].xyz - pass_TEXCOORD0) / _775, _735 / _775);
            vec3 _792 = normalize((pass_TEXCOORD0 + (_775 * max(min(_779.x, min(_779.y, _779.z)), 0.0))) - roomPlace[_716].xyz);
            float _794 = exp2(-_711);
            vec2 _797 = vec2(2.0, reflectionRows);
            float _800 = reflectionSize * _794;
            vec3 _810 = _792 / vec3((abs(_792.x) + abs(_792.y)) + abs(_792.z));
            vec2 _817 = vec2((_810.x < 0.0) ? (-1.0) : 1.0, (_810.z < 0.0) ? (-1.0) : 1.0);
            bool _819 = _810.y >= 0.0;
            vec2 _828;
            if (_819)
            {
                _828 = _810.xz;
            }
            else
            {
                _828 = (vec2(1.0) - abs(_810.zx)) * _817;
            }
            float _838 = float(_716);
            float _849 = exp2((-1.0) - _711);
            float _850 = reflectionSize * _849;
            vec2 _859;
            if (_819)
            {
                _859 = _810.xz;
            }
            else
            {
                _859 = (vec2(1.0) - abs(_810.zx)) * _817;
            }
            vec3 _880 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _794), _838) + ((((((_828 * 0.5) + vec2(0.5)) * (_800 - 2.0)) + vec2(1.0)) / vec2(_800)) * _794)) / _797, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _849), _838) + ((((((_859 * 0.5) + vec2(0.5)) * (_850 - 2.0)) + vec2(1.0)) / vec2(_850)) * _849)) / _797, 0.0).xyz, vec3(_709 - _711));
            _714 = _713 + (vec4(_880, 1.0) * _747);
            int _717 = _716 + 1;
            _713 = _714;
            _716 = _717;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _901;
    if (_713.w > 0.0)
    {
        _901 = vec4(_713.xyz / vec3(_713.w), clamp(_713.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _901 = vec4(0.0);
    }
    vec4 _903;
    _903 = vec4(0.0);
    vec4 _904;
    int _906 = 0;
    for (;;)
    {
        bool _916;
        if (_906 < 4)
        {
            _916 = _906 < roomCount;
        }
        else
        {
            _916 = false;
        }
        if (_916)
        {
            vec3 _925 = roomHigh[_906].xyz - pass_TEXCOORD0;
            vec3 _926 = min(pass_TEXCOORD0 - roomLow[_906].xyz, _925);
            float _932 = min(_926.x, min(_926.y, _926.z)) + 0.0500000007450580596923828125;
            float _937 = clamp(_932 * 2.857142925262451171875, 0.0, 1.0) + ((_932 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_937 <= 0.0)
            {
                _904 = _903;
                int _907 = _906 + 1;
                _903 = _904;
                _906 = _907;
                continue;
            }
            float _946;
            if (_504)
            {
                _946 = min(_406.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _946 = max(_406.x, 9.9999997473787516355514526367188e-06);
            }
            float _952;
            if (_511)
            {
                _952 = min(_406.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _952 = max(_406.y, 9.9999997473787516355514526367188e-06);
            }
            float _958;
            if (_519)
            {
                _958 = min(_406.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _958 = max(_406.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _959 = vec3(_946, _952, _958);
            vec3 _963 = max((roomLow[_906].xyz - pass_TEXCOORD0) / _959, _925 / _959);
            vec3 _976 = normalize((pass_TEXCOORD0 + (_959 * max(min(_963.x, min(_963.y, _963.z)), 0.0))) - roomPlace[_906].xyz);
            float _982 = reflectionSize * 0.03125;
            vec3 _992 = _976 / vec3((abs(_976.x) + abs(_976.y)) + abs(_976.z));
            vec2 _1010;
            if (_992.y >= 0.0)
            {
                _1010 = _992.xz;
            }
            else
            {
                _1010 = (vec2(1.0) - abs(_992.zx)) * vec2((_992.x < 0.0) ? (-1.0) : 1.0, (_992.z < 0.0) ? (-1.0) : 1.0);
            }
            _904 = _903 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_906)) + ((((((_1010 * 0.5) + vec2(0.5)) * (_982 - 2.0)) + vec2(1.0)) / vec2(_982)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _937);
            int _907 = _906 + 1;
            _903 = _904;
            _906 = _907;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1047;
    if (_903.w > 0.0)
    {
        _1047 = vec4(_903.xyz / vec3(_903.w), clamp(_903.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1047 = vec4(0.0);
    }
    bool _1050 = skyRow >= 0;
    bool _1056;
    if (_1050)
    {
        _1056 = bakedRange <= 0.0;
    }
    else
    {
        _1056 = false;
    }
    vec3 _1129;
    if (_1056)
    {
        float _1086 = reflectionSize * 0.03125;
        vec3 _1093 = _406 / vec3((abs(_406.x) + abs(_406.y)) + abs(_406.z));
        vec2 _1111;
        if (_1093.y >= 0.0)
        {
            _1111 = _1093.xz;
        }
        else
        {
            _1111 = (vec2(1.0) - abs(_1093.zx)) * vec2((_1093.x < 0.0) ? (-1.0) : 1.0, (_1093.z < 0.0) ? (-1.0) : 1.0);
        }
        _1129 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_1111 * 0.5) + vec2(0.5)) * (_1086 - 2.0)) + vec2(1.0)) / vec2(_1086)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _1080;
        do
        {
            if (bakedRange > 0.0)
            {
                _1080 = _526;
                break;
            }
            _1080 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_406.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _406.y)));
            break;
        } while(false);
        _1129 = _1080;
    }
    float _1138 = clamp(dot(_571, vec3(0.333000004291534423828125)) / max(dot(mix(_1129, _1047.xyz, vec3(_1047.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _1140 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _420) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1141 = _1140.x;
    vec2 _1151 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1141 * _1141, exp2((-9.27999973297119140625) * _431)) * _1141) + _1140.y)) + _1140.zw;
    float _1157 = clamp(50.0 * _429.y, 0.0, 1.0);
    bool _1166;
    if (_1050)
    {
        _1166 = bakedRange <= 0.0;
    }
    else
    {
        _1166 = false;
    }
    vec3 _1308;
    if (_1166)
    {
        float _1221 = exp2(-_711);
        vec2 _1224 = vec2(2.0, reflectionRows);
        float _1227 = reflectionSize * _1221;
        vec3 _1237 = _705 / vec3((abs(_705.x) + abs(_705.y)) + abs(_705.z));
        vec2 _1244 = vec2((_1237.x < 0.0) ? (-1.0) : 1.0, (_1237.z < 0.0) ? (-1.0) : 1.0);
        bool _1246 = _1237.y >= 0.0;
        vec2 _1255;
        if (_1246)
        {
            _1255 = _1237.xz;
        }
        else
        {
            _1255 = (vec2(1.0) - abs(_1237.zx)) * _1244;
        }
        float _1265 = float(skyRow);
        float _1276 = exp2((-1.0) - _711);
        float _1277 = reflectionSize * _1276;
        vec2 _1286;
        if (_1246)
        {
            _1286 = _1237.xz;
        }
        else
        {
            _1286 = (vec2(1.0) - abs(_1237.zx)) * _1244;
        }
        _1308 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1221), _1265) + ((((((_1255 * 0.5) + vec2(0.5)) * (_1227 - 2.0)) + vec2(1.0)) / vec2(_1227)) * _1221)) / _1224, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1276), _1265) + ((((((_1286 * 0.5) + vec2(0.5)) * (_1277 - 2.0)) + vec2(1.0)) / vec2(_1277)) * _1276)) / _1224, 0.0).xyz, vec3(_709 - _711));
    }
    else
    {
        vec3 _1219;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1177 = _705 * _705;
                _1219 = (((ambientCube[int(_705.x < 0.0)] * _1177.x) + (ambientCube[(_705.y < 0.0) ? 3 : 2] * _1177.y)) + (ambientCube[(_705.z < 0.0) ? 5 : 4] * _1177.z)).xyz;
                break;
            }
            float _1206 = _705.y;
            float _1211 = _420 * _420;
            _1219 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1206, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1211, 0.0199999995529651641845703125 + _1211, _1206)));
            break;
        } while(false);
        _1308 = _1219;
    }
    vec3 _1330 = ((_571 * _422) * _703) + ((mix(_1308 * _1138, _901.xyz * mix(1.0, _1138, clamp(_420 * 2.0, 0.0, 1.0)), vec3(_901.w)) * ((_429 * _1151.x) + vec3(_1151.y * _1157))) * clamp((pow(_431 + _703, exp2(((-16.0) * _420) - 1.0)) - 1.0) + _703, 0.0, 1.0));
    vec3 _1362;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1336 = -_406;
        _1362 = _1330 + ((((((ambientCube[int(_1336.x < 0.0)] * _508) + (ambientCube[(_1336.y < 0.0) ? 3 : 2] * _515)) + (ambientCube[(_1336.z < 0.0) ? 5 : 4] * _523)).xyz * surfaceGlow.w) * _422) * _703);
    }
    else
    {
        _1362 = _1330;
    }
    vec3 _1365 = normalize(sunDirection);
    vec3 _2336;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1380;
        int _1384;
        float _2029;
        do
        {
            _1380 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1381 = dFdx(_1380);
            vec3 _1382 = dFdy(_1380);
            _1384 = shadowsEnabled;
            if (_1384 == 0)
            {
                _2029 = 0.0;
                break;
            }
            float _1388 = dot(_316, _1365);
            if (_1388 <= 0.0)
            {
                _2029 = 1.0;
                break;
            }
            if (_1380.z > 1.0)
            {
                _2029 = 0.0;
                break;
            }
            float _1399 = 1.0 - (32.0 * shadowTexel);
            vec2 _1403 = _1380.xy - vec2(0.5);
            vec2 _1408 = abs((_1403 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1412 = max(_1408.x, _1408.y) * 2.0;
            bool _1419;
            if (_1412 >= _1399)
            {
                _1419 = shadowCount > 1;
            }
            else
            {
                _1419 = false;
            }
            float _1433;
            if (_1419)
            {
                vec2 _1428 = abs((_1403 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1433 = max(_1428.x, _1428.y) * 2.0;
            }
            else
            {
                _1433 = _1412;
            }
            bool _1441;
            if (_1433 >= _1399)
            {
                _1441 = shadowCount > 2;
            }
            else
            {
                _1441 = false;
            }
            float _1455;
            if (_1441)
            {
                vec2 _1450 = abs((_1403 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1455 = max(_1450.x, _1450.y) * 2.0;
            }
            else
            {
                _1455 = _1433;
            }
            bool _1463;
            if (_1455 >= _1399)
            {
                _1463 = shadowCount > 3;
            }
            else
            {
                _1463 = false;
            }
            float _1477;
            if (_1463)
            {
                vec2 _1472 = abs((_1403 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1477 = max(_1472.x, _1472.y) * 2.0;
            }
            else
            {
                _1477 = _1455;
            }
            int _1478 = _1463 ? 3 : (_1441 ? 2 : int(_1419));
            if (_1477 >= _1399)
            {
                _2029 = 0.0;
                break;
            }
            float _1487 = _1381.x;
            float _1488 = _1382.y;
            float _1490 = _1381.y;
            float _1491 = _1382.x;
            float _1494 = _1381.z;
            float _1496 = _1382.z;
            float _1512 = min(max(sqrt(1.0 - min(_1388 * _1388, 1.0)) / _1388, ((length(vec2((_1494 * _1488) - (_1490 * _1496), (_1487 * _1496) - (_1494 * _1491))) / max(abs((_1487 * _1488) - (_1490 * _1491)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1516 = bvec3(abs(_1365.y) > 0.9900000095367431640625);
            vec3 _1519 = normalize(cross(vec3(_1516.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1516.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1516.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _1365));
            vec2 _1527 = (vec2(dot(_316, _1519), dot(_316, cross(_1365, _1519))) * 1.5) * clamp(_1512 * 0.25, 0.0, 1.0);
            float _1882;
            if (softShadows != 0)
            {
                float _1881;
                do
                {
                    vec2 _1678 = vec2(float(_1478 - 2 * (_1478 / 2)), float(_1478 / 2));
                    vec2 _1685 = vec3(((_1403 * shadowAreas[_1478].x) + vec2(0.5)) + shadowAreas[_1478].yz, _1380.z).xy + (_1527 * shadowTexel);
                    float _1686 = _1380.z - ((shadowTexelDepth / shadowAreas[_1478].x) * (1.0 + (2.5 * _1512)));
                    vec3 _1689 = vec3(_1685, _1686);
                    float _1692 = tan(sunSize);
                    float _1699 = max(min(9.5 / max(_1692 * shadowAreas[_1478].x, 9.9999999747524270787835121154785e-07), _1686 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _1702 = ((_1699 * _1692) * shadowAreas[_1478].x) * shadowTexel;
                    float _1706 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _1710 = (((_1512 * _1702) / shadowTexel) * shadowTexelDepth) / shadowAreas[_1478].x;
                    vec2 _1714 = _1678 + _1689.xy;
                    float _1722;
                    _1722 = 1.0 - textureLod(shadowMap, vec3(_1714 * shadowSpace, _1686), 0.0);
                    for (int _1725 = 0; _1725 < 8; )
                    {
                        float _1729 = float(_1725);
                        float _1731 = (_1729 + _1706) * 2.3999631404876708984375;
                        vec2 _1738 = vec2(cos(_1731), sin(_1731)) * sqrt((_1729 + 0.5) * 0.125);
                        float _1742 = (-_1710) * length(_1738);
                        _1722 += (1.0 - textureLod(shadowMap, vec3((_1714 + vec3(_1738 * _1702, _1742).xy) * shadowSpace, _1686 + min(_1742, 0.0)), 0.0));
                        _1725++;
                        continue;
                    }
                    bool _1760;
                    if (_1722 >= 0.00999999977648258209228515625)
                    {
                        _1760 = _1722 > 8.9899997711181640625;
                    }
                    else
                    {
                        _1760 = true;
                    }
                    if (_1760)
                    {
                        _1881 = float(_1722 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _1765 = _1381.xy;
                    vec2 _1768 = _1382.xy;
                    vec2 _1771 = abs(_1765 * shadowAreas[_1478].x) + abs(_1768 * shadowAreas[_1478].x);
                    float _1778 = min(1.0, (10.0 * shadowTexel) / max(max(_1771.x, _1771.y), 1.0000000116860974230803549289703e-07));
                    float _1780;
                    _1780 = 0.0;
                    float _1781;
                    for (int _1783 = 0; _1783 < 8; _1780 = _1781, _1783++)
                    {
                        float _1789 = float(_1783);
                        float _1791 = (_1789 + (1.0 - _1706)) * 2.3999631404876708984375;
                        float _1797 = sqrt((_1789 + 0.5) * 0.125);
                        vec2 _1800 = ((vec2(cos(_1791), sin(_1791)) * _1797) * 0.5) * _1778;
                        float _1801 = _1800.x;
                        float _1804 = _1800.y;
                        vec3 _1815 = _1689 + vec3(((_1765 * _1801) * shadowAreas[_1478].x) + ((_1768 * _1804) * shadowAreas[_1478].x), min((_1801 * _1494) + (_1804 * _1496), 0.0));
                        float _1817 = (_1789 + _1706) * 2.3999631404876708984375;
                        vec2 _1824 = (((vec2(cos(_1817), sin(_1817)) * _1797) * _1692) * shadowAreas[_1478].x) * shadowTexel;
                        float _1829;
                        float _1831;
                        _1829 = 1.0;
                        _1831 = 1.0;
                        float _1826 = 0.0;
                        int _1833 = 0;
                        for (; _1833 < (4 + min(softShadows, 0)); )
                        {
                            float _1843 = ((float(_1833) + 0.5) + (0.5 * _1706)) * 0.25;
                            float _1846 = ((_1699 - 1.0) * _1843) * _1843;
                            float _1827 = 1.0 + _1846;
                            vec2 _1847 = _1824 * _1827;
                            float _1849 = ((-1.0) - _1846) * shadowTexelDepth;
                            float _1850 = _1847.x;
                            vec2 _1856 = _1678 + _1815.xy;
                            float _1830 = textureLod(shadowMap, vec3((_1856 + vec3(_1850, _1847.y, _1849).xy) * shadowSpace, _1815.z + min(_1849, 0.0)), 0.0);
                            float _1865 = (-_1826) * shadowTexelDepth;
                            _1826 = _1827;
                            _1829 = _1830;
                            _1831 *= (1.0 - clamp(_1830 - textureLod(shadowMap, vec3((_1856 + vec3(_1850, _1847.y, _1865).xy) * shadowSpace, _1815.z + min(_1865, 0.0)), 0.0), 0.0, 1.0));
                            _1833++;
                            continue;
                        }
                        _1781 = _1780 + (_1831 * _1829);
                    }
                    _1881 = _1780 * 0.125;
                    break;
                } while(false);
                _1882 = _1881;
            }
            else
            {
                vec3 _1548 = vec3(_1381.xy * shadowAreas[_1478].x, _1494);
                vec3 _1553 = vec3(_1382.xy * shadowAreas[_1478].x, _1496);
                float _1563 = shadowTexel * 0.75;
                vec2 _1566 = vec3(((_1403 * shadowAreas[_1478].x) + vec2(0.5)) + shadowAreas[_1478].yz, _1380.z).xy + (_1527 * shadowTexel);
                float _1567 = _1380.z - ((shadowTexelDepth / shadowAreas[_1478].x) * (1.0 + (2.5 * _1512)));
                vec2 _1575 = abs(_1548.xy) + abs(_1553.xy);
                float _1579 = max(max(_1575.x, _1575.y), 1.0000000116860974230803549289703e-07);
                float _1582 = min(1.0, (10.0 * shadowTexel) / _1579);
                float _1583 = 0.560000002384185791015625 * _1582;
                vec3 _1584 = _1548 * _1583;
                float _1585 = 0.189999997615814208984375 * _1582;
                vec3 _1586 = _1548 * _1585;
                vec3 _1587 = _1553 * _1583;
                vec3 _1588 = _1553 * _1585;
                float _1590 = shadowTexel * (-0.75);
                vec3 _1592 = (_1586 + _1587) + vec3(_1590, _1590, 0.0);
                vec2 _1596 = vec2(float(_1478 - 2 * (_1478 / 2)), float(_1478 / 2)) + vec3(_1566, _1567).xy;
                vec3 _1609 = (_1584 - _1588) + vec3(_1563, _1590, 0.0);
                vec3 _1623 = (_1588 - _1584) + vec3(_1590, _1563, 0.0);
                vec3 _1637 = (vec3(_1563, _1563, 0.0) - _1586) - _1587;
                float _1650 = 2.5 * shadowTexel;
                _1882 = clamp(((((((textureLod(shadowMap, vec3((_1596 + _1592.xy) * shadowSpace, _1567 + min(_1592.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1596 + _1609.xy) * shadowSpace, _1567 + min(_1609.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1596 + _1623.xy) * shadowSpace, _1567 + min(_1623.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1596 + _1637.xy) * shadowSpace, _1567 + min(_1637.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1650 / clamp(1.5 * _1579, shadowTexel * 0.3125, _1650), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _1886 = clamp(((_1477 - _1399) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _2027;
            if (_1886 > 0.0)
            {
                int _1890 = _1478 + 1;
                float _2025;
                if (_1890 < shadowCount)
                {
                    vec3 _1911 = vec3(_1381.xy * shadowAreas[_1890].x, _1494);
                    vec3 _1916 = vec3(_1382.xy * shadowAreas[_1890].x, _1496);
                    float _1926 = shadowTexel * 0.75;
                    vec2 _1929 = vec3(((_1403 * shadowAreas[_1890].x) + vec2(0.5)) + shadowAreas[_1890].yz, _1380.z).xy + (_1527 * shadowTexel);
                    float _1930 = _1380.z - ((shadowTexelDepth / shadowAreas[_1890].x) * (1.0 + (2.5 * _1512)));
                    vec2 _1938 = abs(_1911.xy) + abs(_1916.xy);
                    float _1942 = max(max(_1938.x, _1938.y), 1.0000000116860974230803549289703e-07);
                    float _1945 = min(1.0, (10.0 * shadowTexel) / _1942);
                    float _1946 = 0.560000002384185791015625 * _1945;
                    vec3 _1947 = _1911 * _1946;
                    float _1948 = 0.189999997615814208984375 * _1945;
                    vec3 _1949 = _1911 * _1948;
                    vec3 _1950 = _1916 * _1946;
                    vec3 _1951 = _1916 * _1948;
                    float _1953 = shadowTexel * (-0.75);
                    vec3 _1955 = (_1949 + _1950) + vec3(_1953, _1953, 0.0);
                    vec2 _1959 = vec2(float(_1890 - 2 * (_1890 / 2)), float(_1890 / 2)) + vec3(_1929, _1930).xy;
                    vec3 _1972 = (_1947 - _1951) + vec3(_1926, _1953, 0.0);
                    vec3 _1986 = (_1951 - _1947) + vec3(_1953, _1926, 0.0);
                    vec3 _2000 = (vec3(_1926, _1926, 0.0) - _1949) - _1950;
                    float _2013 = 2.5 * shadowTexel;
                    _2025 = clamp(((((((textureLod(shadowMap, vec3((_1959 + _1955.xy) * shadowSpace, _1930 + min(_1955.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1959 + _1972.xy) * shadowSpace, _1930 + min(_1972.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1959 + _1986.xy) * shadowSpace, _1930 + min(_1986.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1959 + _2000.xy) * shadowSpace, _1930 + min(_2000.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2013 / clamp(1.5 * _1942, shadowTexel * 0.3125, _2013), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _2025 = 1.0;
                }
                _2027 = mix(_1882, _2025, _1886);
            }
            else
            {
                _2027 = _1882;
            }
            _2029 = 1.0 - _2027;
            break;
        } while(false);
        float _2030 = 1.0 - _2029;
        float _2071;
        if (softShadows != 0)
        {
            float _2047 = (0.02999999932944774627685546875 * _435) + 0.0199999995529651641845703125;
            bool _2050 = abs(dFdx(_435)) < _2047;
            float _2055 = float(abs(dFdy(_435)) < _2047);
            float _2066 = 2.0;
            float _2067 = 1.0;
            _2071 = ((_2030 + (float(_2050) * (_2030 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_2030))))) + (_2055 * (_2030 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_2030))))) / ((_2050 ? 2.0 : 1.0) + _2055);
        }
        else
        {
            _2071 = _2030;
        }
        bool _2112;
        if (_574)
        {
            bool _2080;
            if (_1384 != 0)
            {
                _2080 = shadowCount == 0;
            }
            else
            {
                _2080 = true;
            }
            bool _2086;
            if (!_2080)
            {
                _2086 = _1380.z > 1.0;
            }
            else
            {
                _2086 = true;
            }
            bool _2111;
            if (!_2086)
            {
                int _2092 = shadowCount - 1;
                vec2 _2101 = abs(((_1380.xy - vec2(0.5)) * shadowAreas[_2092].x) + shadowAreas[_2092].yz);
                _2111 = (max(_2101.x, _2101.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
            }
            else
            {
                _2111 = true;
            }
            _2112 = _2111;
        }
        else
        {
            _2112 = false;
        }
        float _2234;
        if (_2112)
        {
            float _2118 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2120;
            _2120 = 1.0;
            float _2121;
            int _2123 = 0;
            for (;;)
            {
                bool _2131;
                if (_2123 < 16)
                {
                    _2131 = _2123 < capsuleCount;
                }
                else
                {
                    _2131 = false;
                }
                if (_2131)
                {
                    vec3 _2136 = capsuleBodies[_2123].xyz - pass_TEXCOORD0;
                    vec3 _2140 = _2136 - (_1365 * clamp(dot(_2136, _1365), 0.0, 10000.0));
                    if (dot(_2140, _2140) > (capsuleParts[_2123].z * capsuleParts[_2123].z))
                    {
                        _2121 = _2120;
                        int _2124 = _2123 + 1;
                        _2120 = _2121;
                        _2123 = _2124;
                        continue;
                    }
                    int _2150 = int(capsuleParts[_2123].x);
                    int _2153 = int(capsuleParts[_2123].y);
                    float _2155;
                    _2155 = _2120;
                    float _2156;
                    int _2158 = _2150;
                    for (;;)
                    {
                        bool _2167;
                        if (_2158 < (_2150 + _2153))
                        {
                            _2167 = _2158 < 96;
                        }
                        else
                        {
                            _2167 = false;
                        }
                        if (_2167)
                        {
                            float _2232;
                            do
                            {
                                vec3 _2175 = capsuleFrom[_2158].xyz - pass_TEXCOORD0;
                                vec3 _2179 = capsuleTo[_2158].xyz - capsuleFrom[_2158].xyz;
                                float _2181 = max(dot(_2179, _2179), 9.9999999392252902907785028219223e-09);
                                float _2182 = dot(_1365, _2179);
                                float _2184 = dot(_2179, _2175);
                                float _2186 = _2181 - (_2182 * _2182);
                                vec3 _2191 = _2175 + (_2179 * clamp((-_2184) / _2181, 0.0, 1.0));
                                if (dot(_2191, _2191) < ((2.25 * capsuleFrom[_2158].w) * capsuleFrom[_2158].w))
                                {
                                    _2232 = 1.0;
                                    break;
                                }
                                float _2207;
                                if (_2186 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2207 = clamp(((dot(_1365, _2175) * _2181) - (_2182 * _2184)) / _2186, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2207 = 0.0;
                                }
                                vec3 _2213 = _2175 + (_2179 * clamp(((_2182 * _2207) - _2184) / _2181, 0.0, 1.0));
                                float _2215 = clamp(dot(_1365, _2213), 0.0, 10000.0);
                                float _2216 = max(_2215, capsuleFrom[_2158].w);
                                float _2220 = length(_2213 - (_1365 * _2215)) / _2216;
                                float _2221 = capsuleFrom[_2158].w / _2216;
                                _2232 = 1.0 - clamp((min(_2220 + _2221, _2118) - max(_2220 - _2221, -_2118)) / (2.0 * _2118), 0.0, 1.0);
                                break;
                            } while(false);
                            _2156 = _2155 * _2232;
                            _2155 = _2156;
                            _2158++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2121 = _2155;
                    int _2124 = _2123 + 1;
                    _2120 = _2121;
                    _2123 = _2124;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2234 = _2071 * _2120;
        }
        else
        {
            _2234 = _2071;
        }
        float _2280;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2280 = 1.0;
                break;
            }
            vec2 _2257 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2259 = abs(_2257 - vec2(0.5));
            _2280 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2257, 0.0).x, clamp((0.5 - max(_2259.x, _2259.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _2282 = dot(_406, _1365);
        float _2283 = clamp(_2282, 0.0, 1.0);
        vec3 _2285 = normalize(_1365 + _320);
        float _2287 = clamp(dot(_406, _2285), 0.0, 1.0);
        float _2290 = _420 * _420;
        float _2291 = _2290 * _2290;
        float _2295 = (((_2287 * _2291) - _2287) * _2287) + 1.0;
        float _2297 = _2290 / clamp(_2290, 0.0, 1.0);
        float _2303 = 1.0 - _2291;
        _2336 = _1362 + ((((sunColor * _2283) * (_422 + ((_429 + ((vec3(_1157) - _429) * pow(1.0 - clamp(dot(_320, _2285), 0.0, 1.0), 5.0))) * min((((_2291 / (_2295 * _2295)) * _2297) * _2297) * (0.5 / max((_2283 * sqrt(((_431 * _431) * _2303) + _2291)) + (_431 * sqrt(((_2283 * _2283) * _2303) + _2291)), 9.9999997473787516355514526367188e-05)), 64.0)))) + ((sunColor * _422) * (surfaceGlow.w * clamp(-_2282, 0.0, 1.0)))) * (_2234 * _2280));
    }
    else
    {
        _2336 = _1362;
    }
    vec3 _2338;
    _2338 = _2336;
    vec3 _2339;
    int _2341 = 0;
    for (;;)
    {
        bool _2351;
        if (_2341 < 32)
        {
            _2351 = _2341 < lightCount;
        }
        else
        {
            _2351 = false;
        }
        if (_2351)
        {
            int _2363 = int(lightColor[_2341].w);
            int _2364 = _2363 & 3;
            int _2367 = ((_2363 >> 2) & 15) - 1;
            bvec3 _2378 = bvec3((_2363 & 64) != 0);
            vec3 _2379 = vec3(_2378.x ? vec3(0.0).x : _422.x, _2378.y ? vec3(0.0).y : _422.y, _2378.z ? vec3(0.0).z : _422.z);
            vec3 _2850;
            do
            {
                if (_2364 == 2)
                {
                    vec3 _2633;
                    do
                    {
                        vec3 _2387 = lightPlace[_2341].xyz - pass_TEXCOORD0;
                        float _2388 = dot(_2387, lightAim[_2341].xyz);
                        float _2390 = dot(_2387, _2387);
                        bool _2396;
                        if ((-_2388) > 0.0)
                        {
                            _2396 = _2390 > (lightPlace[_2341].w * lightPlace[_2341].w);
                        }
                        else
                        {
                            _2396 = true;
                        }
                        if (_2396)
                        {
                            _2633 = vec3(0.0);
                            break;
                        }
                        vec3 _2403 = normalize(cross(lightAim[_2341].xyz, lightSide[_2341].xyz)) * lightSide[_2341].w;
                        vec3 _2404 = lightPlace[_2341].xyz - lightSide[_2341].xyz;
                        vec3 _2407 = normalize((_2404 - _2403) - pass_TEXCOORD0);
                        vec3 _2408 = lightPlace[_2341].xyz + lightSide[_2341].xyz;
                        vec3 _2411 = normalize((_2408 - _2403) - pass_TEXCOORD0);
                        vec3 _2414 = normalize((_2408 + _2403) - pass_TEXCOORD0);
                        vec3 _2417 = normalize((_2404 + _2403) - pass_TEXCOORD0);
                        float _2419 = dot(_2407, _2411);
                        float _2420 = abs(_2419);
                        float _2428 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2420)) * _2420)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2420) * _2420));
                        float _2439;
                        if (_2419 > 0.0)
                        {
                            _2439 = _2428;
                        }
                        else
                        {
                            _2439 = (0.5 * inversesqrt(max(1.0 - (_2419 * _2419), 1.0000000116860974230803549289703e-07))) - _2428;
                        }
                        float _2442 = dot(_2411, _2414);
                        float _2443 = abs(_2442);
                        float _2451 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2443)) * _2443)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2443) * _2443));
                        float _2462;
                        if (_2442 > 0.0)
                        {
                            _2462 = _2451;
                        }
                        else
                        {
                            _2462 = (0.5 * inversesqrt(max(1.0 - (_2442 * _2442), 1.0000000116860974230803549289703e-07))) - _2451;
                        }
                        float _2466 = dot(_2414, _2417);
                        float _2467 = abs(_2466);
                        float _2475 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2467)) * _2467)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2467) * _2467));
                        float _2486;
                        if (_2466 > 0.0)
                        {
                            _2486 = _2475;
                        }
                        else
                        {
                            _2486 = (0.5 * inversesqrt(max(1.0 - (_2466 * _2466), 1.0000000116860974230803549289703e-07))) - _2475;
                        }
                        float _2490 = dot(_2417, _2407);
                        float _2491 = abs(_2490);
                        float _2499 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2491)) * _2491)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2491) * _2491));
                        float _2510;
                        if (_2490 > 0.0)
                        {
                            _2510 = _2499;
                        }
                        else
                        {
                            _2510 = (0.5 * inversesqrt(max(1.0 - (_2490 * _2490), 1.0000000116860974230803549289703e-07))) - _2499;
                        }
                        vec3 _2512 = (((cross(_2407, _2411) * _2439) + (cross(_2411, _2414) * _2462)) + (cross(_2414, _2417) * _2486)) + (cross(_2417, _2407) * _2510);
                        vec3 _2519;
                        if (dot(_2512, _2387) < 0.0)
                        {
                            _2519 = -_2512;
                        }
                        else
                        {
                            _2519 = _2512;
                        }
                        float _2520 = length(_2519);
                        float _2528 = _2390 / (lightPlace[_2341].w * lightPlace[_2341].w);
                        float _2531 = clamp(1.0 - (_2528 * _2528), 0.0, 1.0);
                        float _2534 = (4.0 * length(lightSide[_2341].xyz)) * lightSide[_2341].w;
                        float _2541 = dot(_705, lightAim[_2341].xyz);
                        float _2548;
                        if (_2541 < (-0.001000000047497451305389404296875))
                        {
                            _2548 = _2388 / _2541;
                        }
                        else
                        {
                            _2548 = sqrt(_2390);
                        }
                        vec3 _2551 = (pass_TEXCOORD0 + (_705 * _2548)) - lightPlace[_2341].xyz;
                        vec3 _2566 = ((lightPlace[_2341].xyz + (lightSide[_2341].xyz * clamp(dot(_2551, lightSide[_2341].xyz) / max(dot(lightSide[_2341].xyz, lightSide[_2341].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_2403 * clamp(dot(_2551, _2403) / max(dot(_2403, _2403), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _2568 = max(length(_2566), 0.001000000047497451305389404296875);
                        vec3 _2570 = vec3(_2568);
                        vec3 _2578 = _2566 / _2570;
                        float _2585 = clamp(dot(_406, _2578), 0.0, 1.0);
                        vec3 _2587 = normalize(_2578 + _320);
                        float _2589 = clamp(dot(_406, _2587), 0.0, 1.0);
                        float _2592 = _420 * _420;
                        float _2593 = _2592 * _2592;
                        float _2597 = (((_2589 * _2593) - _2589) * _2589) + 1.0;
                        float _2600 = _2592 / clamp(_2592 + clamp((sqrt(_2534) * 0.25) / _2568, 0.0, 1.0), 0.0, 1.0);
                        float _2606 = 1.0 - _2593;
                        vec3 _2631 = (((((_2379 * lightColor[_2341].xyz) * max(((_2520 * _2520) + dot(_406, _2519)) / (_2520 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_2534, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_2341].xyz * clamp(dot((-_2566) / _2570, lightAim[_2341].xyz), 0.0, 1.0)) / vec3(max(_2568 * _2568, 0.00999999977648258209228515625))) * _2585) * ((_429 + ((vec3(_1157) - _429) * pow(1.0 - clamp(dot(_320, _2587), 0.0, 1.0), 5.0))) * min((((_2593 / (_2597 * _2597)) * _2600) * _2600) * (0.5 / max((_2585 * sqrt(((_431 * _431) * _2606) + _2593)) + (_431 * sqrt(((_2585 * _2585) * _2606) + _2593)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _2531;
                        _2633 = _2631 * _2531;
                        break;
                    } while(false);
                    _2850 = _2633;
                    break;
                }
                vec3 _2634 = lightPlace[_2341].xyz - pass_TEXCOORD0;
                float _2635 = dot(_2634, _2634);
                bool _2636 = _2364 == 3;
                float _2643;
                if (_2636)
                {
                    _2643 = max(length(lightSide[_2341].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _2643 = 0.0;
                }
                float _2644 = lightPlace[_2341].w + _2643;
                if (_2635 > (_2644 * _2644))
                {
                    _2850 = vec3(0.0);
                    break;
                }
                vec3 _2695;
                float _2696;
                vec3 _2697;
                if (_2636)
                {
                    vec3 _2653 = lightSide[_2341].xyz / vec3(_2643);
                    float _2654 = dot(_2634, _2653);
                    float _2661 = max(sqrt(max(_2635 - (_2654 * _2654), 0.0)), max(lightAim[_2341].w, 0.0500000007450580596923828125));
                    vec3 _2665 = lightPlace[_2341].xyz + (_2653 * clamp(-_2654, -_2643, _2643));
                    vec3 _2666 = _2665 - pass_TEXCOORD0;
                    float _2682 = dot(lightSide[_2341].xyz, _705);
                    _2695 = lightPlace[_2341].xyz + (lightSide[_2341].xyz * clamp(((dot(_705, _2634) * _2682) - dot(_2634, lightSide[_2341].xyz)) / max(dot(lightSide[_2341].xyz, lightSide[_2341].xyz) - (_2682 * _2682), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _2696 = ((atan((_2643 + _2654) / _2661) + atan((_2643 - _2654) / _2661)) / ((2.0 * _2643) * _2661)) * max(dot(_2666, _2666), max(lightAim[_2341].w * lightAim[_2341].w, 0.00999999977648258209228515625));
                    _2697 = _2665;
                }
                else
                {
                    _2695 = lightPlace[_2341].xyz;
                    _2696 = 1.0;
                    _2697 = lightPlace[_2341].xyz;
                }
                vec3 _2698 = _2697 - pass_TEXCOORD0;
                float _2699 = dot(_2698, _2698);
                float _2701 = _2699 / (lightPlace[_2341].w * lightPlace[_2341].w);
                float _2704 = clamp(1.0 - (_2701 * _2701), 0.0, 1.0);
                vec3 _2711 = (lightColor[_2341].xyz * ((_2704 * _2704) / max(_2699, max(lightAim[_2341].w * lightAim[_2341].w, 0.00999999977648258209228515625)))) * _2696;
                vec3 _2714 = _2698 * inversesqrt(max(_2699, 9.9999999747524270787835121154785e-07));
                vec3 _2727;
                if (_2364 == 1)
                {
                    float _2724 = clamp((dot(-_2714, lightAim[_2341].xyz) - lightSide[_2341].x) * lightSide[_2341].y, 0.0, 1.0);
                    _2727 = _2711 * (_2724 * _2724);
                }
                else
                {
                    _2727 = _2711;
                }
                bool _2732;
                if (lightAim[_2341].w <= 0.0)
                {
                    _2732 = _2364 != 3;
                }
                else
                {
                    _2732 = false;
                }
                if (_2732)
                {
                    float _2736 = clamp(dot(_406, _2714), 0.0, 1.0);
                    vec3 _2738 = normalize(_2714 + _320);
                    float _2740 = clamp(dot(_406, _2738), 0.0, 1.0);
                    float _2743 = _420 * _420;
                    float _2744 = _2743 * _2743;
                    float _2748 = (((_2740 * _2744) - _2740) * _2740) + 1.0;
                    float _2750 = _2743 / clamp(_2743, 0.0, 1.0);
                    float _2756 = 1.0 - _2744;
                    _2850 = (_2727 * _2736) * (_2379 + ((_429 + ((vec3(_1157) - _429) * pow(1.0 - clamp(dot(_320, _2738), 0.0, 1.0), 5.0))) * min((((_2744 / (_2748 * _2748)) * _2750) * _2750) * (0.5 / max((_2736 * sqrt(((_431 * _431) * _2756) + _2744)) + (_431 * sqrt(((_2736 * _2736) * _2756) + _2744)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _2781 = _2695 - pass_TEXCOORD0;
                vec3 _2784 = (_705 * dot(_2781, _705)) - _2781;
                vec3 _2791 = _2781 + (_2784 * clamp(lightAim[_2341].w * inversesqrt(max(dot(_2784, _2784), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _2793 = max(length(_2791), 0.001000000047497451305389404296875);
                vec3 _2799 = _2791 / vec3(_2793);
                float _2804 = clamp(dot(_406, _2799), 0.0, 1.0);
                vec3 _2806 = normalize(_2799 + _320);
                float _2808 = clamp(dot(_406, _2806), 0.0, 1.0);
                float _2811 = _420 * _420;
                float _2812 = _2811 * _2811;
                float _2816 = (((_2808 * _2812) - _2808) * _2808) + 1.0;
                float _2819 = _2811 / clamp(_2811 + clamp((lightAim[_2341].w * 0.5) / _2793, 0.0, 1.0), 0.0, 1.0);
                float _2825 = 1.0 - _2812;
                _2850 = ((_2727 * clamp(dot(_406, _2714), 0.0, 1.0)) * _2379) + ((_2727 * _2804) * ((_429 + ((vec3(_1157) - _429) * pow(1.0 - clamp(dot(_320, _2806), 0.0, 1.0), 5.0))) * min((((_2812 / (_2816 * _2816)) * _2819) * _2819) * (0.5 / max((_2804 * sqrt(((_431 * _431) * _2825) + _2812)) + (_431 * sqrt(((_2804 * _2804) * _2825) + _2812)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _2856;
            if (_2367 >= 0)
            {
                _2856 = any(greaterThan(_2850, vec3(0.0)));
            }
            else
            {
                _2856 = false;
            }
            vec3 _3171;
            if (_2856)
            {
                float _3169;
                do
                {
                    vec3 _2996 = pass_TEXCOORD0 - lightPlace[_2341].xyz;
                    float _3005 = ((2.0 * lightShadowPlace[_2367].w) * length(_2996)) / (lightShadowPlace[_2367].z / lightShadowTexel);
                    vec3 _3015 = _2996 + ((_406 * _3005) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_406, -normalize(_2996)), 0.0, 1.0)))));
                    bool _3021;
                    if (_2364 != 0)
                    {
                        _3021 = _2364 == 3;
                    }
                    else
                    {
                        _3021 = true;
                    }
                    vec3 _3099;
                    vec2 _3100;
                    if (_3021)
                    {
                        int _3090;
                        vec3 _3091;
                        do
                        {
                            vec3 _3039 = abs(_3015);
                            float _3040 = _3039.x;
                            float _3041 = _3039.y;
                            bool _3047;
                            if (_3040 >= _3041)
                            {
                                _3047 = _3040 >= _3039.z;
                            }
                            else
                            {
                                _3047 = false;
                            }
                            if (_3047)
                            {
                                bool _3051 = _3015.x > 0.0;
                                float _3059;
                                if (_3051)
                                {
                                    _3059 = _3015.z;
                                }
                                else
                                {
                                    _3059 = -_3015.z;
                                }
                                _3090 = _3051 ? 0 : 1;
                                _3091 = vec3(_3059, _3015.y, _3040);
                                break;
                            }
                            float _3062 = _3039.z;
                            if (_3041 >= _3062)
                            {
                                bool _3067 = _3015.y > 0.0;
                                float _3075;
                                if (_3067)
                                {
                                    _3075 = _3015.x;
                                }
                                else
                                {
                                    _3075 = -_3015.x;
                                }
                                _3090 = _3067 ? 2 : 3;
                                _3091 = vec3(_3075, _3015.z, _3041);
                                break;
                            }
                            bool _3079 = _3015.z > 0.0;
                            float _3087;
                            if (_3079)
                            {
                                _3087 = -_3015.x;
                            }
                            else
                            {
                                _3087 = _3015.x;
                            }
                            _3090 = _3079 ? 4 : 5;
                            _3091 = vec3(_3087, _3015.y, _3062);
                            break;
                        } while(false);
                        _3099 = _3091;
                        _3100 = lightShadowPlace[_2367].xy + (vec2(float(_3090 - 3 * (_3090 / 3)), float(_3090 / 3)) * lightShadowPlace[_2367].z);
                    }
                    else
                    {
                        bvec3 _3028 = bvec3(abs(lightAim[_2341].y) > 0.9900000095367431640625);
                        vec3 _3031 = normalize(cross(lightAim[_2341].xyz, vec3(_3028.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _3028.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _3028.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _3099 = vec3(dot(_3015, _3031), dot(_3015, cross(_3031, lightAim[_2341].xyz)), dot(_3015, lightAim[_2341].xyz));
                        _3100 = lightShadowPlace[_2367].xy;
                    }
                    if (_3099.z <= 0.0500000007450580596923828125)
                    {
                        _3169 = 1.0;
                        break;
                    }
                    vec2 _3110 = ((_3099.xy / vec2(_3099.z * lightShadowPlace[_2367].w)) * 0.5) + vec2(0.5);
                    bool _3118;
                    if (!any(lessThan(_3110, vec2(0.0))))
                    {
                        _3118 = any(greaterThan(_3110, vec2(1.0)));
                    }
                    else
                    {
                        _3118 = true;
                    }
                    if (_3118)
                    {
                        _3169 = 1.0;
                        break;
                    }
                    float _3128 = (lightPlace[_2341].w / (lightPlace[_2341].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_3099.z - (_3005 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _3129 = vec2(lightShadowTexel);
                    vec2 _3130 = _3100 + _3129;
                    vec2 _3133 = (_3100 + vec2(lightShadowPlace[_2367].z)) - _3129;
                    vec2 _3135 = _3100 + (_3110 * lightShadowPlace[_2367].z);
                    float _3136 = lightShadowTexel * 1.7000000476837158203125;
                    float _3144;
                    _3144 = textureLod(lightShadowMap, vec3(clamp(_3135, _3130, _3133), _3128), 0.0) * 1.5;
                    for (int _3147 = 0; _3147 < 8; )
                    {
                        float _3153 = (float(_3147) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _3144 += textureLod(lightShadowMap, vec3(clamp(_3135 + ((vec2(cos(_3153), sin(_3153)) * (((_3147 - 2 * (_3147 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _3136), _3130, _3133), _3128), 0.0);
                        _3147++;
                        continue;
                    }
                    _3169 = _3144 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _3171 = _2850 * _3169;
            }
            else
            {
                bool _2865;
                if ((_2363 >= 128) ? _574 : false)
                {
                    _2865 = any(greaterThan(_2850, vec3(0.0)));
                }
                else
                {
                    _2865 = false;
                }
                vec3 _2991;
                if (_2865)
                {
                    vec3 _2868 = lightPlace[_2341].xyz - pass_TEXCOORD0;
                    float _2870 = max(length(_2868), 0.001000000047497451305389404296875);
                    vec3 _2872 = _2868 / vec3(_2870);
                    float _2875 = max(max(lightAim[_2341].w, 0.0199999995529651641845703125) / _2870, 0.00200000009499490261077880859375);
                    float _2877;
                    _2877 = 1.0;
                    float _2878;
                    int _2880 = 0;
                    for (;;)
                    {
                        bool _2888;
                        if (_2880 < 16)
                        {
                            _2888 = _2880 < capsuleCount;
                        }
                        else
                        {
                            _2888 = false;
                        }
                        if (_2888)
                        {
                            vec3 _2893 = capsuleBodies[_2880].xyz - pass_TEXCOORD0;
                            vec3 _2897 = _2893 - (_2872 * clamp(dot(_2893, _2872), 0.0, _2870));
                            if (dot(_2897, _2897) > (capsuleParts[_2880].z * capsuleParts[_2880].z))
                            {
                                _2878 = _2877;
                                int _2881 = _2880 + 1;
                                _2877 = _2878;
                                _2880 = _2881;
                                continue;
                            }
                            int _2907 = int(capsuleParts[_2880].x);
                            int _2910 = int(capsuleParts[_2880].y);
                            float _2912;
                            _2912 = _2877;
                            float _2913;
                            int _2915 = _2907;
                            for (;;)
                            {
                                bool _2924;
                                if (_2915 < (_2907 + _2910))
                                {
                                    _2924 = _2915 < 96;
                                }
                                else
                                {
                                    _2924 = false;
                                }
                                if (_2924)
                                {
                                    float _2989;
                                    do
                                    {
                                        vec3 _2932 = capsuleFrom[_2915].xyz - pass_TEXCOORD0;
                                        vec3 _2936 = capsuleTo[_2915].xyz - capsuleFrom[_2915].xyz;
                                        float _2938 = max(dot(_2936, _2936), 9.9999999392252902907785028219223e-09);
                                        float _2939 = dot(_2872, _2936);
                                        float _2941 = dot(_2936, _2932);
                                        float _2943 = _2938 - (_2939 * _2939);
                                        vec3 _2948 = _2932 + (_2936 * clamp((-_2941) / _2938, 0.0, 1.0));
                                        if (dot(_2948, _2948) < ((2.25 * capsuleFrom[_2915].w) * capsuleFrom[_2915].w))
                                        {
                                            _2989 = 1.0;
                                            break;
                                        }
                                        float _2964;
                                        if (_2943 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2964 = clamp(((dot(_2872, _2932) * _2938) - (_2939 * _2941)) / _2943, 0.0, _2870);
                                        }
                                        else
                                        {
                                            _2964 = 0.0;
                                        }
                                        vec3 _2970 = _2932 + (_2936 * clamp(((_2939 * _2964) - _2941) / _2938, 0.0, 1.0));
                                        float _2972 = clamp(dot(_2872, _2970), 0.0, _2870);
                                        float _2973 = max(_2972, capsuleFrom[_2915].w);
                                        float _2977 = length(_2970 - (_2872 * _2972)) / _2973;
                                        float _2978 = capsuleFrom[_2915].w / _2973;
                                        _2989 = 1.0 - clamp((min(_2977 + _2978, _2875) - max(_2977 - _2978, -_2875)) / (2.0 * _2875), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2913 = _2912 * _2989;
                                    _2912 = _2913;
                                    _2915++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2878 = _2912;
                            int _2881 = _2880 + 1;
                            _2877 = _2878;
                            _2880 = _2881;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2991 = _2850 * _2877;
                }
                else
                {
                    _2991 = _2850;
                }
                _3171 = _2991;
            }
            _2339 = _2338 + _3171;
            _2338 = _2339;
            _2341++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _3190;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _3183 = texture(texture5, pass_TEXCOORD1).xyz;
        _3190 = surfaceGlow.xyz * (_3183 * ((_3183 * ((_3183 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _3190 = surfaceGlow.xyz;
    }
    vec3 _3194 = (_2338 + _3190) * exposure;
    vec3 _3266;
    do
    {
        if (airHides.y <= 0.0)
        {
            _3266 = _3194;
            break;
        }
        float _3203 = max(length(_432), 0.001000000047497451305389404296875);
        float _3205 = dot(_432, sunDirection) / _3203;
        float _3208 = airAhead * airAhead;
        float _3214 = inversesqrt(max((1.0 + _3208) - ((2.0 * airAhead) * _3205), 9.9999997473787516355514526367188e-05));
        float _3243 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _3246 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _3247 = _3246 - _3243;
        float _3261;
        if (abs(_3247) > 0.001000000047497451305389404296875)
        {
            _3261 = (exp(-_3243) - exp(-_3246)) / _3247;
        }
        else
        {
            _3261 = exp(-_3243);
        }
        _3266 = mix(((airEven * (1.0 + (_3205 * _3205))) + (airForward * ((((1.0 - _3208) * _3214) * _3214) * _3214))) + airAround, _3194, exp((-airHides) * (_3203 * _3261)));
        break;
    } while(false);
    vec3 _3304;
    if (isUnbounded != 0)
    {
        _3304 = _3266;
    }
    else
    {
        vec3 _3303;
        do
        {
            float _3279 = max(_3266.x, max(_3266.y, _3266.z));
            if (_3279 < 0.7599999904632568359375)
            {
                _3303 = _3266;
                break;
            }
            float _3285 = 1.0 - (0.0576000027358531951904296875 / (_3279 + (-0.519999980926513671875)));
            _3303 = mix(mix(vec3(_3285), (_3266 * _3285) / vec3(_3279), vec3(1.0 / ((0.1500000059604644775390625 * (_3279 - _3285)) + 1.0))), mix(_3266, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3266, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3266)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _3304 = _3303;
    }
    bool _3309;
    vec3 _3327;
    do
    {
        _3309 = mistAhead.w <= 0.0;
        if (_3309)
        {
            _3327 = viewPos;
            break;
        }
        vec3 _3314 = pass_TEXCOORD0 - mistEye;
        _3327 = mistEye + (_3314 * min(1.0 / max(dot(_3314, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _3399;
    do
    {
        if (fogThickness <= 0.0)
        {
            _3399 = _3304;
            break;
        }
        vec3 _3335 = pass_TEXCOORD0 - _3327;
        float _3340 = sqrt(dot(_3335, _3335) * dot(sunDirection.xz, sunDirection.xz));
        float _3349;
        if (_3340 > 9.9999997473787516355514526367188e-05)
        {
            _3349 = clamp(dot(_3335.xz, sunDirection.xz) / _3340, 0.0, 1.0);
        }
        else
        {
            _3349 = 0.0;
        }
        float _3376 = max((_3327.y - fogFloor) * fogThinning, -4.0);
        float _3379 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _3380 = _3379 - _3376;
        float _3394;
        if (abs(_3380) > 0.001000000047497451305389404296875)
        {
            _3394 = (exp(-_3376) - exp(-_3379)) / _3380;
        }
        else
        {
            _3394 = exp(-_3376);
        }
        _3399 = mix(mix(fogColor, fogSunColor, vec3(_3349)) + (fogGlow * pow(clamp(dot(normalize(_3335), sunDirection), 0.0, 1.0), 12.0)), _3304, vec3(exp(((-fogThickness) * length(_3335)) * _3394)));
        break;
    } while(false);
    vec3 _3533;
    do
    {
        if (_3309)
        {
            _3533 = _3399;
            break;
        }
        vec3 _3406 = pass_TEXCOORD0 - mistEye;
        float _3410 = dot(_3406, mistAhead.xyz);
        vec2 _3424 = vec2(0.5) + ((vec2(dot(_3406, mistAcross.xyz), dot(_3406, mistUpward.xyz)) * 0.5) / vec2(max(_3410, 9.9999997473787516355514526367188e-05)));
        float _3432 = sqrt(clamp(_3410 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _3435 = floor(_3432 + (-0.5));
        float _3436 = (_3432 - 1.0) - _3435;
        float _3437 = _3435 - 1.0;
        vec4 _3462;
        do
        {
            if (_3437 < 0.0)
            {
                _3462 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3452 = mistTile.xy * 0.5;
            _3462 = textureLod(mistMap, (vec2(_3437 - mistTile.z * trunc(_3437 / mistTile.z), floor(_3437 / mistTile.z)) + clamp(_3424, _3452, vec2(1.0) - _3452)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3463 = 0.5 - _3436;
        float _3469 = min(_3435 + 1.0, mistUpward.w - 1.0);
        vec4 _3494;
        do
        {
            if (_3469 < 0.0)
            {
                _3494 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3484 = mistTile.xy * 0.5;
            _3494 = textureLod(mistMap, (vec2(_3469 - mistTile.z * trunc(_3469 / mistTile.z), floor(_3469 / mistTile.z)) + clamp(_3424, _3484, vec2(1.0) - _3484)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3495 = 0.5 + _3436;
        vec4 _3523;
        do
        {
            if (_3435 < 0.0)
            {
                _3523 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3513 = mistTile.xy * 0.5;
            _3523 = textureLod(mistMap, (vec2(_3435 - mistTile.z * trunc(_3435 / mistTile.z), floor(_3435 / mistTile.z)) + clamp(_3424, _3513, vec2(1.0) - _3513)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _3528 = ((_3462 * ((0.5 * _3463) * _3463)) + (_3523 * (0.75 - (_3436 * _3436)))) + (_3494 * ((0.5 * _3495) * _3495));
        _3533 = (_3399 * _3528.w) + _3528.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_3533, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
