// Made from lit.frag.hlsl by tools/build_shaders.py; edit that file instead. a78f8b111d30f972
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
    vec4 _291 = texture(texture0, pass_TEXCOORD1);
    vec4 _296 = (_291 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _297 = _296.w;
    if (_297 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _303 = _296.xyz;
    vec3 _308 = _303 * ((_303 * ((_303 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _313 = normalize(pass_TEXCOORD3);
    vec3 _317 = normalize(viewPos - pass_TEXCOORD0);
    float _330;
    if ((surfaceMaps & 1) != 0)
    {
        _330 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _330 = surfaceNumbers.x;
    }
    float _341;
    if ((surfaceMaps & 4) != 0)
    {
        _341 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _341 = surfaceNumbers.y;
    }
    float _351;
    if ((surfaceMaps & 8) != 0)
    {
        _351 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _351 = 1.0;
    }
    vec3 _403;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _366 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _367 = dFdx(pass_TEXCOORD1);
        vec2 _368 = dFdy(pass_TEXCOORD1);
        vec3 _369 = dFdx(pass_TEXCOORD0);
        vec3 _371 = cross(dFdy(pass_TEXCOORD0), _313);
        vec3 _372 = cross(_313, _369);
        vec3 _377 = (_371 * _367.x) + (_372 * _368.x);
        vec3 _382 = (_371 * _367.y) + (_372 * _368.y);
        float _391 = inversesqrt(max(max(dot(_377, _377), dot(_382, _382)), 9.9999996826552253889678874634872e-21)) * ((dot(_369, _371) < 0.0) ? (-1.0) : 1.0);
        _403 = normalize((((_377 * _391) * _366.x) - ((_382 * _391) * _366.y)) + (_313 * _366.z));
    }
    else
    {
        _403 = _313;
    }
    float _404 = clamp(_341, 0.07999999821186065673828125, 1.0);
    vec3 _405 = dFdx(_403);
    vec3 _406 = dFdy(_403);
    float _411 = _404 * _404;
    float _417 = sqrt(sqrt(clamp((_411 * _411) + min(0.25 * (dot(_405, _405) + dot(_406, _406)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _419 = _308 * (1.0 - _330);
    vec3 _426 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _308, vec3(_330));
    float _428 = max(dot(_403, _317), 0.001000000047497451305389404296875);
    vec3 _429 = pass_TEXCOORD0 - viewPos;
    float _432 = dot(_429, viewForward);
    float _490;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _490 = 1.0;
            break;
        }
        vec2 _447 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _448 = floor(_447);
        vec2 _449 = _447 - _448;
        float _451;
        float _454;
        _451 = 0.0;
        _454 = 0.0;
        for (int _456 = 0; _456 < 4; )
        {
            vec2 _464 = vec2(float(_456 - 2 * (_456 / 2)), float(_456 / 2));
            vec4 _473 = textureLod(nookMap, ((_448 + _464) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _475 = mix(vec2(1.0) - _449, _449, _464);
            float _486 = ((_475.x * _475.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_473.y - _432) / max(_432, 0.100000001490116119384765625)));
            _451 += _486;
            _454 += (_473.x * _486);
            _456++;
            continue;
        }
        _490 = _454 / _451;
        break;
    } while(false);
    bool _492 = (surfaceMaps & 32) != 0;
    float _497;
    if (_492)
    {
        _497 = mix(1.0, _490, 0.5);
    }
    else
    {
        _497 = _490;
    }
    float _498 = min(_351, _497);
    vec3 _499 = _403 * _403;
    bool _501 = _403.x < 0.0;
    float _505 = _499.x;
    bool _508 = _403.y < 0.0;
    float _512 = _499.y;
    bool _516 = _403.z < 0.0;
    float _520 = _499.z;
    vec3 _523 = (((ambientCube[int(_501)] * _505) + (ambientCube[_508 ? 3 : 2] * _512)) + (ambientCube[_516 ? 5 : 4] * _520)).xyz;
    vec3 _564;
    if (_492)
    {
        vec3 _530 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _531 = _313 * _313;
        _564 = ((_530 * _530) * bakedRange) * clamp(_523 / max((((ambientCube[int(_313.x < 0.0)] * _531.x) + (ambientCube[(_313.y < 0.0) ? 3 : 2] * _531.y)) + (ambientCube[(_313.z < 0.0) ? 5 : 4] * _531.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _564 = _523;
    }
    vec3 _568 = _564 * (1.0 + surfaceMoreSky);
    bool _571 = capsuleCount > 0;
    float _700;
    if (_571)
    {
        float _575;
        _575 = 0.0;
        float _576;
        int _578 = 0;
        for (;;)
        {
            bool _586;
            if (_578 < 16)
            {
                _586 = _578 < capsuleCount;
            }
            else
            {
                _586 = false;
            }
            if (_586)
            {
                vec3 _591 = capsuleBodies[_578].xyz - pass_TEXCOORD0;
                if (dot(_591, _591) > (capsuleBodies[_578].w * capsuleBodies[_578].w))
                {
                    _576 = _575;
                    int _579 = _578 + 1;
                    _575 = _576;
                    _578 = _579;
                    continue;
                }
                int _601 = int(capsuleParts[_578].x);
                int _604 = int(capsuleParts[_578].y);
                float _606;
                _606 = _575;
                float _607;
                int _609 = _601;
                for (;;)
                {
                    bool _618;
                    if (_609 < (_601 + _604))
                    {
                        _618 = _609 < 96;
                    }
                    else
                    {
                        _618 = false;
                    }
                    if (_618)
                    {
                        vec3 _628 = ((capsuleFrom[_609].xyz + capsuleTo[_609].xyz) * 0.5) - pass_TEXCOORD0;
                        if (dot(_628, _628) < (capsuleTo[_609].w * capsuleTo[_609].w))
                        {
                            vec3 _637 = capsuleFrom[_609].xyz - pass_TEXCOORD0;
                            vec3 _638 = capsuleTo[_609].xyz - pass_TEXCOORD0;
                            vec3 _639 = _638 - _637;
                            float _641 = max(dot(_639, _639), 9.9999999392252902907785028219223e-09);
                            float _644 = (-dot(_637, _639)) / _641;
                            vec3 _647 = _637 + (_639 * clamp(_644, 0.0, 1.0));
                            float _649 = max(length(_647), capsuleFrom[_609].w);
                            float _654 = inversesqrt(_641);
                            vec3 _655 = _639 * _654;
                            float _657 = max(length(_637), capsuleFrom[_609].w);
                            float _659 = max(length(_638), capsuleFrom[_609].w);
                            float _685 = capsuleTo[_609].w - ((0.5 * _641) * _654);
                            _607 = _606 + ((clamp((((dot(_403, _637) / _657) + (dot(_403, _638) / _659)) + ((2.0 * dot(_403, _647)) / _649)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _649) * _649) / max(_685 * _685, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_609].w * capsuleFrom[_609].w) / (_649 * _649)) + (((0.6366198062896728515625 * capsuleFrom[_609].w) / max(length(_637 + (_639 * _644)), capsuleFrom[_609].w)) * abs((dot(_638, _655) / _659) - (dot(_637, _655) / _657)))));
                        }
                        else
                        {
                            _607 = _606;
                        }
                        _606 = _607;
                        _609++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                _576 = _606;
                int _579 = _578 + 1;
                _575 = _576;
                _578 = _579;
                continue;
            }
            else
            {
                break;
            }
        }
        _700 = _498 * exp(-_575);
    }
    else
    {
        _700 = _498;
    }
    vec3 _702 = reflect(-_317, _403);
    float _706 = clamp((_417 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _708 = min(floor(_706), 4.0);
    vec4 _710;
    _710 = vec4(0.0);
    vec4 _711;
    int _713 = 0;
    for (;;)
    {
        bool _723;
        if (_713 < 4)
        {
            _723 = _713 < roomCount;
        }
        else
        {
            _723 = false;
        }
        if (_723)
        {
            vec3 _732 = roomHigh[_713].xyz - pass_TEXCOORD0;
            vec3 _733 = min(pass_TEXCOORD0 - roomLow[_713].xyz, _732);
            float _739 = min(_733.x, min(_733.y, _733.z)) + 0.0500000007450580596923828125;
            float _744 = clamp(_739 * 2.857142925262451171875, 0.0, 1.0) + ((_739 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_744 <= 0.0)
            {
                _711 = _710;
                int _714 = _713 + 1;
                _710 = _711;
                _713 = _714;
                continue;
            }
            float _748 = _702.x;
            float _755;
            if (_748 < 0.0)
            {
                _755 = min(_748, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _755 = max(_748, 9.9999997473787516355514526367188e-06);
            }
            float _756 = _702.y;
            float _763;
            if (_756 < 0.0)
            {
                _763 = min(_756, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _763 = max(_756, 9.9999997473787516355514526367188e-06);
            }
            float _764 = _702.z;
            float _771;
            if (_764 < 0.0)
            {
                _771 = min(_764, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _771 = max(_764, 9.9999997473787516355514526367188e-06);
            }
            vec3 _772 = vec3(_755, _763, _771);
            vec3 _776 = max((roomLow[_713].xyz - pass_TEXCOORD0) / _772, _732 / _772);
            vec3 _789 = normalize((pass_TEXCOORD0 + (_772 * max(min(_776.x, min(_776.y, _776.z)), 0.0))) - roomPlace[_713].xyz);
            float _791 = exp2(-_708);
            vec2 _794 = vec2(2.0, reflectionRows);
            float _797 = reflectionSize * _791;
            vec3 _807 = _789 / vec3((abs(_789.x) + abs(_789.y)) + abs(_789.z));
            vec2 _814 = vec2((_807.x < 0.0) ? (-1.0) : 1.0, (_807.z < 0.0) ? (-1.0) : 1.0);
            bool _816 = _807.y >= 0.0;
            vec2 _825;
            if (_816)
            {
                _825 = _807.xz;
            }
            else
            {
                _825 = (vec2(1.0) - abs(_807.zx)) * _814;
            }
            float _835 = float(_713);
            float _846 = exp2((-1.0) - _708);
            float _847 = reflectionSize * _846;
            vec2 _856;
            if (_816)
            {
                _856 = _807.xz;
            }
            else
            {
                _856 = (vec2(1.0) - abs(_807.zx)) * _814;
            }
            vec3 _877 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _791), _835) + ((((((_825 * 0.5) + vec2(0.5)) * (_797 - 2.0)) + vec2(1.0)) / vec2(_797)) * _791)) / _794, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _846), _835) + ((((((_856 * 0.5) + vec2(0.5)) * (_847 - 2.0)) + vec2(1.0)) / vec2(_847)) * _846)) / _794, 0.0).xyz, vec3(_706 - _708));
            _711 = _710 + (vec4(_877, 1.0) * _744);
            int _714 = _713 + 1;
            _710 = _711;
            _713 = _714;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _898;
    if (_710.w > 0.0)
    {
        _898 = vec4(_710.xyz / vec3(_710.w), clamp(_710.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _898 = vec4(0.0);
    }
    vec4 _900;
    _900 = vec4(0.0);
    vec4 _901;
    int _903 = 0;
    for (;;)
    {
        bool _913;
        if (_903 < 4)
        {
            _913 = _903 < roomCount;
        }
        else
        {
            _913 = false;
        }
        if (_913)
        {
            vec3 _922 = roomHigh[_903].xyz - pass_TEXCOORD0;
            vec3 _923 = min(pass_TEXCOORD0 - roomLow[_903].xyz, _922);
            float _929 = min(_923.x, min(_923.y, _923.z)) + 0.0500000007450580596923828125;
            float _934 = clamp(_929 * 2.857142925262451171875, 0.0, 1.0) + ((_929 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_934 <= 0.0)
            {
                _901 = _900;
                int _904 = _903 + 1;
                _900 = _901;
                _903 = _904;
                continue;
            }
            float _943;
            if (_501)
            {
                _943 = min(_403.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _943 = max(_403.x, 9.9999997473787516355514526367188e-06);
            }
            float _949;
            if (_508)
            {
                _949 = min(_403.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _949 = max(_403.y, 9.9999997473787516355514526367188e-06);
            }
            float _955;
            if (_516)
            {
                _955 = min(_403.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _955 = max(_403.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _956 = vec3(_943, _949, _955);
            vec3 _960 = max((roomLow[_903].xyz - pass_TEXCOORD0) / _956, _922 / _956);
            vec3 _973 = normalize((pass_TEXCOORD0 + (_956 * max(min(_960.x, min(_960.y, _960.z)), 0.0))) - roomPlace[_903].xyz);
            float _979 = reflectionSize * 0.03125;
            vec3 _989 = _973 / vec3((abs(_973.x) + abs(_973.y)) + abs(_973.z));
            vec2 _1007;
            if (_989.y >= 0.0)
            {
                _1007 = _989.xz;
            }
            else
            {
                _1007 = (vec2(1.0) - abs(_989.zx)) * vec2((_989.x < 0.0) ? (-1.0) : 1.0, (_989.z < 0.0) ? (-1.0) : 1.0);
            }
            _901 = _900 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_903)) + ((((((_1007 * 0.5) + vec2(0.5)) * (_979 - 2.0)) + vec2(1.0)) / vec2(_979)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _934);
            int _904 = _903 + 1;
            _900 = _901;
            _903 = _904;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1044;
    if (_900.w > 0.0)
    {
        _1044 = vec4(_900.xyz / vec3(_900.w), clamp(_900.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1044 = vec4(0.0);
    }
    bool _1047 = skyRow >= 0;
    bool _1053;
    if (_1047)
    {
        _1053 = bakedRange <= 0.0;
    }
    else
    {
        _1053 = false;
    }
    vec3 _1126;
    if (_1053)
    {
        float _1083 = reflectionSize * 0.03125;
        vec3 _1090 = _403 / vec3((abs(_403.x) + abs(_403.y)) + abs(_403.z));
        vec2 _1108;
        if (_1090.y >= 0.0)
        {
            _1108 = _1090.xz;
        }
        else
        {
            _1108 = (vec2(1.0) - abs(_1090.zx)) * vec2((_1090.x < 0.0) ? (-1.0) : 1.0, (_1090.z < 0.0) ? (-1.0) : 1.0);
        }
        _1126 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_1108 * 0.5) + vec2(0.5)) * (_1083 - 2.0)) + vec2(1.0)) / vec2(_1083)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _1077;
        do
        {
            if (bakedRange > 0.0)
            {
                _1077 = _523;
                break;
            }
            _1077 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_403.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _403.y)));
            break;
        } while(false);
        _1126 = _1077;
    }
    float _1135 = clamp(dot(_568, vec3(0.333000004291534423828125)) / max(dot(mix(_1126, _1044.xyz, vec3(_1044.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _1137 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _417) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1138 = _1137.x;
    vec2 _1148 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1138 * _1138, exp2((-9.27999973297119140625) * _428)) * _1138) + _1137.y)) + _1137.zw;
    float _1154 = clamp(50.0 * _426.y, 0.0, 1.0);
    bool _1163;
    if (_1047)
    {
        _1163 = bakedRange <= 0.0;
    }
    else
    {
        _1163 = false;
    }
    vec3 _1305;
    if (_1163)
    {
        float _1218 = exp2(-_708);
        vec2 _1221 = vec2(2.0, reflectionRows);
        float _1224 = reflectionSize * _1218;
        vec3 _1234 = _702 / vec3((abs(_702.x) + abs(_702.y)) + abs(_702.z));
        vec2 _1241 = vec2((_1234.x < 0.0) ? (-1.0) : 1.0, (_1234.z < 0.0) ? (-1.0) : 1.0);
        bool _1243 = _1234.y >= 0.0;
        vec2 _1252;
        if (_1243)
        {
            _1252 = _1234.xz;
        }
        else
        {
            _1252 = (vec2(1.0) - abs(_1234.zx)) * _1241;
        }
        float _1262 = float(skyRow);
        float _1273 = exp2((-1.0) - _708);
        float _1274 = reflectionSize * _1273;
        vec2 _1283;
        if (_1243)
        {
            _1283 = _1234.xz;
        }
        else
        {
            _1283 = (vec2(1.0) - abs(_1234.zx)) * _1241;
        }
        _1305 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1218), _1262) + ((((((_1252 * 0.5) + vec2(0.5)) * (_1224 - 2.0)) + vec2(1.0)) / vec2(_1224)) * _1218)) / _1221, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1273), _1262) + ((((((_1283 * 0.5) + vec2(0.5)) * (_1274 - 2.0)) + vec2(1.0)) / vec2(_1274)) * _1273)) / _1221, 0.0).xyz, vec3(_706 - _708));
    }
    else
    {
        vec3 _1216;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1174 = _702 * _702;
                _1216 = (((ambientCube[int(_702.x < 0.0)] * _1174.x) + (ambientCube[(_702.y < 0.0) ? 3 : 2] * _1174.y)) + (ambientCube[(_702.z < 0.0) ? 5 : 4] * _1174.z)).xyz;
                break;
            }
            float _1203 = _702.y;
            float _1208 = _417 * _417;
            _1216 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1203, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1208, 0.0199999995529651641845703125 + _1208, _1203)));
            break;
        } while(false);
        _1305 = _1216;
    }
    vec3 _1327 = ((_568 * _419) * _700) + ((mix(_1305 * _1135, _898.xyz * mix(1.0, _1135, clamp(_417 * 2.0, 0.0, 1.0)), vec3(_898.w)) * ((_426 * _1148.x) + vec3(_1148.y * _1154))) * clamp((pow(_428 + _700, exp2(((-16.0) * _417) - 1.0)) - 1.0) + _700, 0.0, 1.0));
    vec3 _1359;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1333 = -_403;
        _1359 = _1327 + ((((((ambientCube[int(_1333.x < 0.0)] * _505) + (ambientCube[(_1333.y < 0.0) ? 3 : 2] * _512)) + (ambientCube[(_1333.z < 0.0) ? 5 : 4] * _520)).xyz * surfaceGlow.w) * _419) * _700);
    }
    else
    {
        _1359 = _1327;
    }
    vec3 _1362 = normalize(sunDirection);
    vec3 _2335;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1377;
        int _1381;
        float _2028;
        do
        {
            _1377 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1378 = dFdx(_1377);
            vec3 _1379 = dFdy(_1377);
            _1381 = shadowsEnabled;
            if (_1381 == 0)
            {
                _2028 = 0.0;
                break;
            }
            float _1385 = dot(_313, _1362);
            if (_1385 <= 0.0)
            {
                _2028 = 1.0;
                break;
            }
            if (_1377.z > 1.0)
            {
                _2028 = 0.0;
                break;
            }
            float _1396 = 1.0 - (32.0 * shadowTexel);
            vec2 _1400 = _1377.xy - vec2(0.5);
            vec2 _1405 = abs((_1400 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1409 = max(_1405.x, _1405.y) * 2.0;
            bool _1416;
            if (_1409 >= _1396)
            {
                _1416 = shadowCount > 1;
            }
            else
            {
                _1416 = false;
            }
            float _1430;
            if (_1416)
            {
                vec2 _1425 = abs((_1400 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1430 = max(_1425.x, _1425.y) * 2.0;
            }
            else
            {
                _1430 = _1409;
            }
            bool _1438;
            if (_1430 >= _1396)
            {
                _1438 = shadowCount > 2;
            }
            else
            {
                _1438 = false;
            }
            float _1452;
            if (_1438)
            {
                vec2 _1447 = abs((_1400 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1452 = max(_1447.x, _1447.y) * 2.0;
            }
            else
            {
                _1452 = _1430;
            }
            bool _1460;
            if (_1452 >= _1396)
            {
                _1460 = shadowCount > 3;
            }
            else
            {
                _1460 = false;
            }
            float _1474;
            if (_1460)
            {
                vec2 _1469 = abs((_1400 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1474 = max(_1469.x, _1469.y) * 2.0;
            }
            else
            {
                _1474 = _1452;
            }
            int _1475 = _1460 ? 3 : (_1438 ? 2 : int(_1416));
            if (_1474 >= _1396)
            {
                _2028 = 0.0;
                break;
            }
            float _1484 = _1378.x;
            float _1485 = _1379.y;
            float _1487 = _1378.y;
            float _1488 = _1379.x;
            float _1491 = _1378.z;
            float _1493 = _1379.z;
            float _1509 = min(max(sqrt(1.0 - min(_1385 * _1385, 1.0)) / _1385, ((length(vec2((_1491 * _1485) - (_1487 * _1493), (_1484 * _1493) - (_1491 * _1488))) / max(abs((_1484 * _1485) - (_1487 * _1488)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1513 = bvec3(abs(_1362.y) > 0.9900000095367431640625);
            vec3 _1516 = normalize(cross(vec3(_1513.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1513.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1513.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _1362));
            vec2 _1524 = (vec2(dot(_313, _1516), dot(_313, cross(_1362, _1516))) * 1.5) * clamp(_1509 * 0.25, 0.0, 1.0);
            float _1881;
            if (softShadows != 0)
            {
                float _1880;
                do
                {
                    vec2 _1675 = vec2(float(_1475 - 2 * (_1475 / 2)), float(_1475 / 2));
                    vec2 _1682 = vec3(((_1400 * shadowAreas[_1475].x) + vec2(0.5)) + shadowAreas[_1475].yz, _1377.z).xy + (_1524 * shadowTexel);
                    float _1683 = _1377.z - ((shadowTexelDepth / shadowAreas[_1475].x) * (1.0 + (2.5 * _1509)));
                    vec3 _1686 = vec3(_1682, _1683);
                    float _1689 = tan(sunSize);
                    float _1696 = max(min(9.5 / max(_1689 * shadowAreas[_1475].x, 9.9999999747524270787835121154785e-07), _1683 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _1699 = ((_1696 * _1689) * shadowAreas[_1475].x) * shadowTexel;
                    float _1703 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _1707 = (((_1509 * _1699) / shadowTexel) * shadowTexelDepth) / shadowAreas[_1475].x;
                    vec2 _1711 = _1675 + _1686.xy;
                    float _1719;
                    _1719 = 1.0 - textureLod(shadowMap, vec3(_1711 * shadowSpace, _1683), 0.0);
                    for (int _1722 = 0; _1722 < 8; )
                    {
                        float _1726 = float(_1722);
                        float _1729 = (_1726 * 2.3999631404876708984375) + (_1703 * 6.283185482025146484375);
                        vec2 _1736 = vec2(cos(_1729), sin(_1729)) * sqrt((_1726 + 0.5) * 0.125);
                        float _1740 = (-_1707) * length(_1736);
                        _1719 += (1.0 - textureLod(shadowMap, vec3((_1711 + vec3(_1736 * _1699, _1740).xy) * shadowSpace, _1683 + min(_1740, 0.0)), 0.0));
                        _1722++;
                        continue;
                    }
                    bool _1758;
                    if (_1719 >= 0.00999999977648258209228515625)
                    {
                        _1758 = _1719 > 8.9899997711181640625;
                    }
                    else
                    {
                        _1758 = true;
                    }
                    if (_1758)
                    {
                        _1880 = float(_1719 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _1763 = _1378.xy;
                    vec2 _1766 = _1379.xy;
                    vec2 _1769 = abs(_1763 * shadowAreas[_1475].x) + abs(_1766 * shadowAreas[_1475].x);
                    float _1776 = min(1.0, (10.0 * shadowTexel) / max(max(_1769.x, _1769.y), 1.0000000116860974230803549289703e-07));
                    float _1778;
                    _1778 = 0.0;
                    float _1779;
                    for (int _1781 = 0; _1781 < 8; _1778 = _1779, _1781++)
                    {
                        float _1787 = float(_1781);
                        float _1788 = _1787 * 2.3999631404876708984375;
                        float _1790 = _1788 + ((1.0 - _1703) * 6.283185482025146484375);
                        float _1796 = sqrt((_1787 + 0.5) * 0.125);
                        vec2 _1799 = ((vec2(cos(_1790), sin(_1790)) * _1796) * 0.5) * _1776;
                        float _1800 = _1799.x;
                        float _1803 = _1799.y;
                        vec3 _1814 = _1686 + vec3(((_1763 * _1800) * shadowAreas[_1475].x) + ((_1766 * _1803) * shadowAreas[_1475].x), min((_1800 * _1491) + (_1803 * _1493), 0.0));
                        float _1816 = _1788 + (_1703 * 6.283185482025146484375);
                        vec2 _1823 = (((vec2(cos(_1816), sin(_1816)) * _1796) * _1689) * shadowAreas[_1475].x) * shadowTexel;
                        float _1828;
                        float _1830;
                        _1828 = 1.0;
                        _1830 = 1.0;
                        float _1825 = 0.0;
                        int _1832 = 0;
                        for (; _1832 < (4 + min(softShadows, 0)); )
                        {
                            float _1842 = ((float(_1832) + 0.5) + (0.5 * _1703)) * 0.25;
                            float _1845 = ((_1696 - 1.0) * _1842) * _1842;
                            float _1826 = 1.0 + _1845;
                            vec2 _1846 = _1823 * _1826;
                            float _1848 = ((-1.0) - _1845) * shadowTexelDepth;
                            float _1849 = _1846.x;
                            vec2 _1855 = _1675 + _1814.xy;
                            float _1829 = textureLod(shadowMap, vec3((_1855 + vec3(_1849, _1846.y, _1848).xy) * shadowSpace, _1814.z + min(_1848, 0.0)), 0.0);
                            float _1864 = (-_1825) * shadowTexelDepth;
                            _1825 = _1826;
                            _1828 = _1829;
                            _1830 *= (1.0 - clamp(_1829 - textureLod(shadowMap, vec3((_1855 + vec3(_1849, _1846.y, _1864).xy) * shadowSpace, _1814.z + min(_1864, 0.0)), 0.0), 0.0, 1.0));
                            _1832++;
                            continue;
                        }
                        _1779 = _1778 + (_1830 * _1828);
                    }
                    _1880 = _1778 * 0.125;
                    break;
                } while(false);
                _1881 = _1880;
            }
            else
            {
                vec3 _1545 = vec3(_1378.xy * shadowAreas[_1475].x, _1491);
                vec3 _1550 = vec3(_1379.xy * shadowAreas[_1475].x, _1493);
                float _1560 = shadowTexel * 0.75;
                vec2 _1563 = vec3(((_1400 * shadowAreas[_1475].x) + vec2(0.5)) + shadowAreas[_1475].yz, _1377.z).xy + (_1524 * shadowTexel);
                float _1564 = _1377.z - ((shadowTexelDepth / shadowAreas[_1475].x) * (1.0 + (2.5 * _1509)));
                vec2 _1572 = abs(_1545.xy) + abs(_1550.xy);
                float _1576 = max(max(_1572.x, _1572.y), 1.0000000116860974230803549289703e-07);
                float _1579 = min(1.0, (10.0 * shadowTexel) / _1576);
                float _1580 = 0.560000002384185791015625 * _1579;
                vec3 _1581 = _1545 * _1580;
                float _1582 = 0.189999997615814208984375 * _1579;
                vec3 _1583 = _1545 * _1582;
                vec3 _1584 = _1550 * _1580;
                vec3 _1585 = _1550 * _1582;
                float _1587 = shadowTexel * (-0.75);
                vec3 _1589 = (_1583 + _1584) + vec3(_1587, _1587, 0.0);
                vec2 _1593 = vec2(float(_1475 - 2 * (_1475 / 2)), float(_1475 / 2)) + vec3(_1563, _1564).xy;
                vec3 _1606 = (_1581 - _1585) + vec3(_1560, _1587, 0.0);
                vec3 _1620 = (_1585 - _1581) + vec3(_1587, _1560, 0.0);
                vec3 _1634 = (vec3(_1560, _1560, 0.0) - _1583) - _1584;
                float _1647 = 2.5 * shadowTexel;
                _1881 = clamp(((((((textureLod(shadowMap, vec3((_1593 + _1589.xy) * shadowSpace, _1564 + min(_1589.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1593 + _1606.xy) * shadowSpace, _1564 + min(_1606.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1593 + _1620.xy) * shadowSpace, _1564 + min(_1620.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1593 + _1634.xy) * shadowSpace, _1564 + min(_1634.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1647 / clamp(1.5 * _1576, shadowTexel * 0.3125, _1647), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _1885 = clamp(((_1474 - _1396) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _2026;
            if (_1885 > 0.0)
            {
                int _1889 = _1475 + 1;
                float _2024;
                if (_1889 < shadowCount)
                {
                    vec3 _1910 = vec3(_1378.xy * shadowAreas[_1889].x, _1491);
                    vec3 _1915 = vec3(_1379.xy * shadowAreas[_1889].x, _1493);
                    float _1925 = shadowTexel * 0.75;
                    vec2 _1928 = vec3(((_1400 * shadowAreas[_1889].x) + vec2(0.5)) + shadowAreas[_1889].yz, _1377.z).xy + (_1524 * shadowTexel);
                    float _1929 = _1377.z - ((shadowTexelDepth / shadowAreas[_1889].x) * (1.0 + (2.5 * _1509)));
                    vec2 _1937 = abs(_1910.xy) + abs(_1915.xy);
                    float _1941 = max(max(_1937.x, _1937.y), 1.0000000116860974230803549289703e-07);
                    float _1944 = min(1.0, (10.0 * shadowTexel) / _1941);
                    float _1945 = 0.560000002384185791015625 * _1944;
                    vec3 _1946 = _1910 * _1945;
                    float _1947 = 0.189999997615814208984375 * _1944;
                    vec3 _1948 = _1910 * _1947;
                    vec3 _1949 = _1915 * _1945;
                    vec3 _1950 = _1915 * _1947;
                    float _1952 = shadowTexel * (-0.75);
                    vec3 _1954 = (_1948 + _1949) + vec3(_1952, _1952, 0.0);
                    vec2 _1958 = vec2(float(_1889 - 2 * (_1889 / 2)), float(_1889 / 2)) + vec3(_1928, _1929).xy;
                    vec3 _1971 = (_1946 - _1950) + vec3(_1925, _1952, 0.0);
                    vec3 _1985 = (_1950 - _1946) + vec3(_1952, _1925, 0.0);
                    vec3 _1999 = (vec3(_1925, _1925, 0.0) - _1948) - _1949;
                    float _2012 = 2.5 * shadowTexel;
                    _2024 = clamp(((((((textureLod(shadowMap, vec3((_1958 + _1954.xy) * shadowSpace, _1929 + min(_1954.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1958 + _1971.xy) * shadowSpace, _1929 + min(_1971.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1958 + _1985.xy) * shadowSpace, _1929 + min(_1985.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1958 + _1999.xy) * shadowSpace, _1929 + min(_1999.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2012 / clamp(1.5 * _1941, shadowTexel * 0.3125, _2012), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _2024 = 1.0;
                }
                _2026 = mix(_1881, _2024, _1885);
            }
            else
            {
                _2026 = _1881;
            }
            _2028 = 1.0 - _2026;
            break;
        } while(false);
        float _2029 = 1.0 - _2028;
        float _2070;
        if (softShadows != 0)
        {
            float _2046 = (0.02999999932944774627685546875 * _432) + 0.0199999995529651641845703125;
            bool _2049 = abs(dFdx(_432)) < _2046;
            float _2054 = float(abs(dFdy(_432)) < _2046);
            float _2065 = 2.0;
            float _2066 = 1.0;
            _2070 = ((_2029 + (float(_2049) * (_2029 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_2029))))) + (_2054 * (_2029 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_2029))))) / ((_2049 ? 2.0 : 1.0) + _2054);
        }
        else
        {
            _2070 = _2029;
        }
        bool _2111;
        if (_571)
        {
            bool _2079;
            if (_1381 != 0)
            {
                _2079 = shadowCount == 0;
            }
            else
            {
                _2079 = true;
            }
            bool _2085;
            if (!_2079)
            {
                _2085 = _1377.z > 1.0;
            }
            else
            {
                _2085 = true;
            }
            bool _2110;
            if (!_2085)
            {
                int _2091 = shadowCount - 1;
                vec2 _2100 = abs(((_1377.xy - vec2(0.5)) * shadowAreas[_2091].x) + shadowAreas[_2091].yz);
                _2110 = (max(_2100.x, _2100.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
            }
            else
            {
                _2110 = true;
            }
            _2111 = _2110;
        }
        else
        {
            _2111 = false;
        }
        float _2233;
        if (_2111)
        {
            float _2117 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2119;
            _2119 = 1.0;
            float _2120;
            int _2122 = 0;
            for (;;)
            {
                bool _2130;
                if (_2122 < 16)
                {
                    _2130 = _2122 < capsuleCount;
                }
                else
                {
                    _2130 = false;
                }
                if (_2130)
                {
                    vec3 _2135 = capsuleBodies[_2122].xyz - pass_TEXCOORD0;
                    vec3 _2139 = _2135 - (_1362 * clamp(dot(_2135, _1362), 0.0, 10000.0));
                    if (dot(_2139, _2139) > (capsuleParts[_2122].z * capsuleParts[_2122].z))
                    {
                        _2120 = _2119;
                        int _2123 = _2122 + 1;
                        _2119 = _2120;
                        _2122 = _2123;
                        continue;
                    }
                    int _2149 = int(capsuleParts[_2122].x);
                    int _2152 = int(capsuleParts[_2122].y);
                    float _2154;
                    _2154 = _2119;
                    float _2155;
                    int _2157 = _2149;
                    for (;;)
                    {
                        bool _2166;
                        if (_2157 < (_2149 + _2152))
                        {
                            _2166 = _2157 < 96;
                        }
                        else
                        {
                            _2166 = false;
                        }
                        if (_2166)
                        {
                            float _2231;
                            do
                            {
                                vec3 _2174 = capsuleFrom[_2157].xyz - pass_TEXCOORD0;
                                vec3 _2178 = capsuleTo[_2157].xyz - capsuleFrom[_2157].xyz;
                                float _2180 = max(dot(_2178, _2178), 9.9999999392252902907785028219223e-09);
                                float _2181 = dot(_1362, _2178);
                                float _2183 = dot(_2178, _2174);
                                float _2185 = _2180 - (_2181 * _2181);
                                vec3 _2190 = _2174 + (_2178 * clamp((-_2183) / _2180, 0.0, 1.0));
                                if (dot(_2190, _2190) < ((2.25 * capsuleFrom[_2157].w) * capsuleFrom[_2157].w))
                                {
                                    _2231 = 1.0;
                                    break;
                                }
                                float _2206;
                                if (_2185 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2206 = clamp(((dot(_1362, _2174) * _2180) - (_2181 * _2183)) / _2185, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2206 = 0.0;
                                }
                                vec3 _2212 = _2174 + (_2178 * clamp(((_2181 * _2206) - _2183) / _2180, 0.0, 1.0));
                                float _2214 = clamp(dot(_1362, _2212), 0.0, 10000.0);
                                float _2215 = max(_2214, capsuleFrom[_2157].w);
                                float _2219 = length(_2212 - (_1362 * _2214)) / _2215;
                                float _2220 = capsuleFrom[_2157].w / _2215;
                                _2231 = 1.0 - clamp((min(_2219 + _2220, _2117) - max(_2219 - _2220, -_2117)) / (2.0 * _2117), 0.0, 1.0);
                                break;
                            } while(false);
                            _2155 = _2154 * _2231;
                            _2154 = _2155;
                            _2157++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2120 = _2154;
                    int _2123 = _2122 + 1;
                    _2119 = _2120;
                    _2122 = _2123;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2233 = _2070 * _2119;
        }
        else
        {
            _2233 = _2070;
        }
        float _2279;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2279 = 1.0;
                break;
            }
            vec2 _2256 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2258 = abs(_2256 - vec2(0.5));
            _2279 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2256, 0.0).x, clamp((0.5 - max(_2258.x, _2258.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _2281 = dot(_403, _1362);
        float _2282 = clamp(_2281, 0.0, 1.0);
        vec3 _2284 = normalize(_1362 + _317);
        float _2286 = clamp(dot(_403, _2284), 0.0, 1.0);
        float _2289 = _417 * _417;
        float _2290 = _2289 * _2289;
        float _2294 = (((_2286 * _2290) - _2286) * _2286) + 1.0;
        float _2296 = _2289 / clamp(_2289, 0.0, 1.0);
        float _2302 = 1.0 - _2290;
        _2335 = _1359 + ((((sunColor * _2282) * (_419 + ((_426 + ((vec3(_1154) - _426) * pow(1.0 - clamp(dot(_317, _2284), 0.0, 1.0), 5.0))) * min((((_2290 / (_2294 * _2294)) * _2296) * _2296) * (0.5 / max((_2282 * sqrt(((_428 * _428) * _2302) + _2290)) + (_428 * sqrt(((_2282 * _2282) * _2302) + _2290)), 9.9999997473787516355514526367188e-05)), 64.0)))) + ((sunColor * _419) * (surfaceGlow.w * clamp(-_2281, 0.0, 1.0)))) * (_2233 * _2279));
    }
    else
    {
        _2335 = _1359;
    }
    vec3 _2337;
    _2337 = _2335;
    vec3 _2338;
    int _2340 = 0;
    for (;;)
    {
        bool _2350;
        if (_2340 < 32)
        {
            _2350 = _2340 < lightCount;
        }
        else
        {
            _2350 = false;
        }
        if (_2350)
        {
            int _2362 = int(lightColor[_2340].w);
            int _2363 = _2362 & 3;
            int _2366 = ((_2362 >> 2) & 15) - 1;
            bvec3 _2377 = bvec3((_2362 & 64) != 0);
            vec3 _2378 = vec3(_2377.x ? vec3(0.0).x : _419.x, _2377.y ? vec3(0.0).y : _419.y, _2377.z ? vec3(0.0).z : _419.z);
            vec3 _2849;
            do
            {
                if (_2363 == 2)
                {
                    vec3 _2632;
                    do
                    {
                        vec3 _2386 = lightPlace[_2340].xyz - pass_TEXCOORD0;
                        float _2387 = dot(_2386, lightAim[_2340].xyz);
                        float _2389 = dot(_2386, _2386);
                        bool _2395;
                        if ((-_2387) > 0.0)
                        {
                            _2395 = _2389 > (lightPlace[_2340].w * lightPlace[_2340].w);
                        }
                        else
                        {
                            _2395 = true;
                        }
                        if (_2395)
                        {
                            _2632 = vec3(0.0);
                            break;
                        }
                        vec3 _2402 = normalize(cross(lightAim[_2340].xyz, lightSide[_2340].xyz)) * lightSide[_2340].w;
                        vec3 _2403 = lightPlace[_2340].xyz - lightSide[_2340].xyz;
                        vec3 _2406 = normalize((_2403 - _2402) - pass_TEXCOORD0);
                        vec3 _2407 = lightPlace[_2340].xyz + lightSide[_2340].xyz;
                        vec3 _2410 = normalize((_2407 - _2402) - pass_TEXCOORD0);
                        vec3 _2413 = normalize((_2407 + _2402) - pass_TEXCOORD0);
                        vec3 _2416 = normalize((_2403 + _2402) - pass_TEXCOORD0);
                        float _2418 = dot(_2406, _2410);
                        float _2419 = abs(_2418);
                        float _2427 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2419)) * _2419)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2419) * _2419));
                        float _2438;
                        if (_2418 > 0.0)
                        {
                            _2438 = _2427;
                        }
                        else
                        {
                            _2438 = (0.5 * inversesqrt(max(1.0 - (_2418 * _2418), 1.0000000116860974230803549289703e-07))) - _2427;
                        }
                        float _2441 = dot(_2410, _2413);
                        float _2442 = abs(_2441);
                        float _2450 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2442)) * _2442)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2442) * _2442));
                        float _2461;
                        if (_2441 > 0.0)
                        {
                            _2461 = _2450;
                        }
                        else
                        {
                            _2461 = (0.5 * inversesqrt(max(1.0 - (_2441 * _2441), 1.0000000116860974230803549289703e-07))) - _2450;
                        }
                        float _2465 = dot(_2413, _2416);
                        float _2466 = abs(_2465);
                        float _2474 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2466)) * _2466)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2466) * _2466));
                        float _2485;
                        if (_2465 > 0.0)
                        {
                            _2485 = _2474;
                        }
                        else
                        {
                            _2485 = (0.5 * inversesqrt(max(1.0 - (_2465 * _2465), 1.0000000116860974230803549289703e-07))) - _2474;
                        }
                        float _2489 = dot(_2416, _2406);
                        float _2490 = abs(_2489);
                        float _2498 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2490)) * _2490)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2490) * _2490));
                        float _2509;
                        if (_2489 > 0.0)
                        {
                            _2509 = _2498;
                        }
                        else
                        {
                            _2509 = (0.5 * inversesqrt(max(1.0 - (_2489 * _2489), 1.0000000116860974230803549289703e-07))) - _2498;
                        }
                        vec3 _2511 = (((cross(_2406, _2410) * _2438) + (cross(_2410, _2413) * _2461)) + (cross(_2413, _2416) * _2485)) + (cross(_2416, _2406) * _2509);
                        vec3 _2518;
                        if (dot(_2511, _2386) < 0.0)
                        {
                            _2518 = -_2511;
                        }
                        else
                        {
                            _2518 = _2511;
                        }
                        float _2519 = length(_2518);
                        float _2527 = _2389 / (lightPlace[_2340].w * lightPlace[_2340].w);
                        float _2530 = clamp(1.0 - (_2527 * _2527), 0.0, 1.0);
                        float _2533 = (4.0 * length(lightSide[_2340].xyz)) * lightSide[_2340].w;
                        float _2540 = dot(_702, lightAim[_2340].xyz);
                        float _2547;
                        if (_2540 < (-0.001000000047497451305389404296875))
                        {
                            _2547 = _2387 / _2540;
                        }
                        else
                        {
                            _2547 = sqrt(_2389);
                        }
                        vec3 _2550 = (pass_TEXCOORD0 + (_702 * _2547)) - lightPlace[_2340].xyz;
                        vec3 _2565 = ((lightPlace[_2340].xyz + (lightSide[_2340].xyz * clamp(dot(_2550, lightSide[_2340].xyz) / max(dot(lightSide[_2340].xyz, lightSide[_2340].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_2402 * clamp(dot(_2550, _2402) / max(dot(_2402, _2402), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _2567 = max(length(_2565), 0.001000000047497451305389404296875);
                        vec3 _2569 = vec3(_2567);
                        vec3 _2577 = _2565 / _2569;
                        float _2584 = clamp(dot(_403, _2577), 0.0, 1.0);
                        vec3 _2586 = normalize(_2577 + _317);
                        float _2588 = clamp(dot(_403, _2586), 0.0, 1.0);
                        float _2591 = _417 * _417;
                        float _2592 = _2591 * _2591;
                        float _2596 = (((_2588 * _2592) - _2588) * _2588) + 1.0;
                        float _2599 = _2591 / clamp(_2591 + clamp((sqrt(_2533) * 0.25) / _2567, 0.0, 1.0), 0.0, 1.0);
                        float _2605 = 1.0 - _2592;
                        vec3 _2630 = (((((_2378 * lightColor[_2340].xyz) * max(((_2519 * _2519) + dot(_403, _2518)) / (_2519 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_2533, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_2340].xyz * clamp(dot((-_2565) / _2569, lightAim[_2340].xyz), 0.0, 1.0)) / vec3(max(_2567 * _2567, 0.00999999977648258209228515625))) * _2584) * ((_426 + ((vec3(_1154) - _426) * pow(1.0 - clamp(dot(_317, _2586), 0.0, 1.0), 5.0))) * min((((_2592 / (_2596 * _2596)) * _2599) * _2599) * (0.5 / max((_2584 * sqrt(((_428 * _428) * _2605) + _2592)) + (_428 * sqrt(((_2584 * _2584) * _2605) + _2592)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _2530;
                        _2632 = _2630 * _2530;
                        break;
                    } while(false);
                    _2849 = _2632;
                    break;
                }
                vec3 _2633 = lightPlace[_2340].xyz - pass_TEXCOORD0;
                float _2634 = dot(_2633, _2633);
                bool _2635 = _2363 == 3;
                float _2642;
                if (_2635)
                {
                    _2642 = max(length(lightSide[_2340].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _2642 = 0.0;
                }
                float _2643 = lightPlace[_2340].w + _2642;
                if (_2634 > (_2643 * _2643))
                {
                    _2849 = vec3(0.0);
                    break;
                }
                vec3 _2694;
                float _2695;
                vec3 _2696;
                if (_2635)
                {
                    vec3 _2652 = lightSide[_2340].xyz / vec3(_2642);
                    float _2653 = dot(_2633, _2652);
                    float _2660 = max(sqrt(max(_2634 - (_2653 * _2653), 0.0)), max(lightAim[_2340].w, 0.0500000007450580596923828125));
                    vec3 _2664 = lightPlace[_2340].xyz + (_2652 * clamp(-_2653, -_2642, _2642));
                    vec3 _2665 = _2664 - pass_TEXCOORD0;
                    float _2681 = dot(lightSide[_2340].xyz, _702);
                    _2694 = lightPlace[_2340].xyz + (lightSide[_2340].xyz * clamp(((dot(_702, _2633) * _2681) - dot(_2633, lightSide[_2340].xyz)) / max(dot(lightSide[_2340].xyz, lightSide[_2340].xyz) - (_2681 * _2681), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _2695 = ((atan((_2642 + _2653) / _2660) + atan((_2642 - _2653) / _2660)) / ((2.0 * _2642) * _2660)) * max(dot(_2665, _2665), max(lightAim[_2340].w * lightAim[_2340].w, 0.00999999977648258209228515625));
                    _2696 = _2664;
                }
                else
                {
                    _2694 = lightPlace[_2340].xyz;
                    _2695 = 1.0;
                    _2696 = lightPlace[_2340].xyz;
                }
                vec3 _2697 = _2696 - pass_TEXCOORD0;
                float _2698 = dot(_2697, _2697);
                float _2700 = _2698 / (lightPlace[_2340].w * lightPlace[_2340].w);
                float _2703 = clamp(1.0 - (_2700 * _2700), 0.0, 1.0);
                vec3 _2710 = (lightColor[_2340].xyz * ((_2703 * _2703) / max(_2698, max(lightAim[_2340].w * lightAim[_2340].w, 0.00999999977648258209228515625)))) * _2695;
                vec3 _2713 = _2697 * inversesqrt(max(_2698, 9.9999999747524270787835121154785e-07));
                vec3 _2726;
                if (_2363 == 1)
                {
                    float _2723 = clamp((dot(-_2713, lightAim[_2340].xyz) - lightSide[_2340].x) * lightSide[_2340].y, 0.0, 1.0);
                    _2726 = _2710 * (_2723 * _2723);
                }
                else
                {
                    _2726 = _2710;
                }
                bool _2731;
                if (lightAim[_2340].w <= 0.0)
                {
                    _2731 = _2363 != 3;
                }
                else
                {
                    _2731 = false;
                }
                if (_2731)
                {
                    float _2735 = clamp(dot(_403, _2713), 0.0, 1.0);
                    vec3 _2737 = normalize(_2713 + _317);
                    float _2739 = clamp(dot(_403, _2737), 0.0, 1.0);
                    float _2742 = _417 * _417;
                    float _2743 = _2742 * _2742;
                    float _2747 = (((_2739 * _2743) - _2739) * _2739) + 1.0;
                    float _2749 = _2742 / clamp(_2742, 0.0, 1.0);
                    float _2755 = 1.0 - _2743;
                    _2849 = (_2726 * _2735) * (_2378 + ((_426 + ((vec3(_1154) - _426) * pow(1.0 - clamp(dot(_317, _2737), 0.0, 1.0), 5.0))) * min((((_2743 / (_2747 * _2747)) * _2749) * _2749) * (0.5 / max((_2735 * sqrt(((_428 * _428) * _2755) + _2743)) + (_428 * sqrt(((_2735 * _2735) * _2755) + _2743)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _2780 = _2694 - pass_TEXCOORD0;
                vec3 _2783 = (_702 * dot(_2780, _702)) - _2780;
                vec3 _2790 = _2780 + (_2783 * clamp(lightAim[_2340].w * inversesqrt(max(dot(_2783, _2783), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _2792 = max(length(_2790), 0.001000000047497451305389404296875);
                vec3 _2798 = _2790 / vec3(_2792);
                float _2803 = clamp(dot(_403, _2798), 0.0, 1.0);
                vec3 _2805 = normalize(_2798 + _317);
                float _2807 = clamp(dot(_403, _2805), 0.0, 1.0);
                float _2810 = _417 * _417;
                float _2811 = _2810 * _2810;
                float _2815 = (((_2807 * _2811) - _2807) * _2807) + 1.0;
                float _2818 = _2810 / clamp(_2810 + clamp((lightAim[_2340].w * 0.5) / _2792, 0.0, 1.0), 0.0, 1.0);
                float _2824 = 1.0 - _2811;
                _2849 = ((_2726 * clamp(dot(_403, _2713), 0.0, 1.0)) * _2378) + ((_2726 * _2803) * ((_426 + ((vec3(_1154) - _426) * pow(1.0 - clamp(dot(_317, _2805), 0.0, 1.0), 5.0))) * min((((_2811 / (_2815 * _2815)) * _2818) * _2818) * (0.5 / max((_2803 * sqrt(((_428 * _428) * _2824) + _2811)) + (_428 * sqrt(((_2803 * _2803) * _2824) + _2811)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _2856;
            if (_2366 >= 0)
            {
                _2856 = any(greaterThan(_2849, _2337 * 0.00999999977648258209228515625));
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
                    vec3 _2996 = pass_TEXCOORD0 - lightPlace[_2340].xyz;
                    float _3005 = ((2.0 * lightShadowPlace[_2366].w) * length(_2996)) / (lightShadowPlace[_2366].z / lightShadowTexel);
                    vec3 _3015 = _2996 + ((_403 * _3005) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_403, -normalize(_2996)), 0.0, 1.0)))));
                    bool _3021;
                    if (_2363 != 0)
                    {
                        _3021 = _2363 == 3;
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
                        _3100 = lightShadowPlace[_2366].xy + (vec2(float(_3090 - 3 * (_3090 / 3)), float(_3090 / 3)) * lightShadowPlace[_2366].z);
                    }
                    else
                    {
                        bvec3 _3028 = bvec3(abs(lightAim[_2340].y) > 0.9900000095367431640625);
                        vec3 _3031 = normalize(cross(lightAim[_2340].xyz, vec3(_3028.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _3028.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _3028.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _3099 = vec3(dot(_3015, _3031), dot(_3015, cross(_3031, lightAim[_2340].xyz)), dot(_3015, lightAim[_2340].xyz));
                        _3100 = lightShadowPlace[_2366].xy;
                    }
                    if (_3099.z <= 0.0500000007450580596923828125)
                    {
                        _3169 = 1.0;
                        break;
                    }
                    vec2 _3110 = ((_3099.xy / vec2(_3099.z * lightShadowPlace[_2366].w)) * 0.5) + vec2(0.5);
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
                    float _3128 = (lightPlace[_2340].w / (lightPlace[_2340].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_3099.z - (_3005 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _3129 = vec2(lightShadowTexel);
                    vec2 _3130 = _3100 + _3129;
                    vec2 _3133 = (_3100 + vec2(lightShadowPlace[_2366].z)) - _3129;
                    vec2 _3135 = _3100 + (_3110 * lightShadowPlace[_2366].z);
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
                _3171 = _2849 * _3169;
            }
            else
            {
                bool _2865;
                if ((_2362 >= 128) ? _571 : false)
                {
                    _2865 = any(greaterThan(_2849, vec3(0.0)));
                }
                else
                {
                    _2865 = false;
                }
                vec3 _2991;
                if (_2865)
                {
                    vec3 _2868 = lightPlace[_2340].xyz - pass_TEXCOORD0;
                    float _2870 = max(length(_2868), 0.001000000047497451305389404296875);
                    vec3 _2872 = _2868 / vec3(_2870);
                    float _2875 = max(max(lightAim[_2340].w, 0.0199999995529651641845703125) / _2870, 0.00200000009499490261077880859375);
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
                    _2991 = _2849 * _2877;
                }
                else
                {
                    _2991 = _2849;
                }
                _3171 = _2991;
            }
            _2338 = _2337 + _3171;
            _2337 = _2338;
            _2340++;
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
    vec3 _3194 = (_2337 + _3190) * exposure;
    vec3 _3266;
    do
    {
        if (airHides.y <= 0.0)
        {
            _3266 = _3194;
            break;
        }
        float _3203 = max(length(_429), 0.001000000047497451305389404296875);
        float _3205 = dot(_429, sunDirection) / _3203;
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
    finalColor = vec4(max((pow(max(_3533, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _297);
}
