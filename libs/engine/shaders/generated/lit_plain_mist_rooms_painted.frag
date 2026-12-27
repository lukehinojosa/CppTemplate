// Made from lit_plain_mist_rooms_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. ae9126d0b3adb49a
vec3 _233;

uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
uniform vec4 paintLayers[5];
uniform vec4 paintLook;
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
uniform sampler2D texture2;
uniform sampler2D texture3;
uniform sampler2D texture4;
uniform sampler2D bakedMap;
uniform sampler2D reflectionMap;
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
    vec3 _253 = normalize(pass_TEXCOORD3);
    vec3 _254 = dFdx(pass_TEXCOORD0);
    vec3 _255 = dFdy(pass_TEXCOORD0);
    vec2 _259 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _261 = _254.xz * paintLook.x;
    vec2 _263 = _255.xz * paintLook.x;
    float _264 = _253.x;
    float _266 = _253.z;
    bool _268 = abs(_264) > abs(_266);
    vec2 _274;
    if (_268)
    {
        _274 = pass_TEXCOORD0.zy;
    }
    else
    {
        _274 = pass_TEXCOORD0.xy;
    }
    vec2 _275 = _274 * paintLook.x;
    vec2 _281;
    if (_268)
    {
        _281 = _254.zy;
    }
    else
    {
        _281 = _254.xy;
    }
    vec2 _282 = _281 * paintLook.x;
    vec2 _288;
    if (_268)
    {
        _288 = _255.zy;
    }
    else
    {
        _288 = _255.xy;
    }
    vec2 _289 = _288 * paintLook.x;
    float _290 = _253.y;
    float _291 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _290);
    float _292 = 1.0 - _291;
    float _293 = _259.x;
    float _295 = _259.y;
    vec2 _302 = vec2((_293 * 0.800000011920928955078125) - (_295 * 0.60000002384185791015625), (_293 * 0.60000002384185791015625) + (_295 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _303 = _261.x;
    float _305 = _261.y;
    vec2 _312 = vec2((_303 * 0.800000011920928955078125) - (_305 * 0.60000002384185791015625), (_303 * 0.60000002384185791015625) + (_305 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _313 = _263.x;
    float _315 = _263.y;
    vec2 _322 = vec2((_313 * 0.800000011920928955078125) - (_315 * 0.60000002384185791015625), (_313 * 0.60000002384185791015625) + (_315 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _244[5];
    _244[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _244[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _244[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _244[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _244[0] = clamp((((1.0 - _244[1]) - _244[2]) - _244[3]) - _244[4], 0.0, 1.0);
    float _350;
    _350 = 0.0;
    vec4 _245[5];
    vec3 _246[5];
    float _351;
    for (int _353 = 0; _353 < 5; _350 = _351, _353++)
    {
        _245[_353] = vec4(0.0);
        _246[_353] = vec3(0.0);
        if (_244[_353] > 0.0040000001899898052215576171875)
        {
            vec4 _404;
            if (_292 < 1.0)
            {
                vec4 _403;
                do
                {
                    if (_353 == 0)
                    {
                        _403 = textureGrad(texture0, _259, _261, _263);
                        break;
                    }
                    if (_353 == 1)
                    {
                        _403 = textureGrad(texture1, _259, _261, _263);
                        break;
                    }
                    if (_353 == 2)
                    {
                        _403 = textureGrad(texture2, _259, _261, _263);
                        break;
                    }
                    if (_353 == 3)
                    {
                        _403 = textureGrad(texture3, _259, _261, _263);
                        break;
                    }
                    _403 = textureGrad(texture4, _259, _261, _263);
                    break;
                } while(false);
                _404 = _403;
            }
            else
            {
                _404 = vec4(0.0);
            }
            vec4 _444;
            if (_292 > 0.0)
            {
                vec4 _443;
                do
                {
                    if (_353 == 0)
                    {
                        _443 = textureGrad(texture0, _275, _282, _289);
                        break;
                    }
                    if (_353 == 1)
                    {
                        _443 = textureGrad(texture1, _275, _282, _289);
                        break;
                    }
                    if (_353 == 2)
                    {
                        _443 = textureGrad(texture2, _275, _282, _289);
                        break;
                    }
                    if (_353 == 3)
                    {
                        _443 = textureGrad(texture3, _275, _282, _289);
                        break;
                    }
                    _443 = textureGrad(texture4, _275, _282, _289);
                    break;
                } while(false);
                _444 = _443;
            }
            else
            {
                _444 = vec4(0.0);
            }
            _245[_353] = mix(_404, _444, vec4(_292));
            vec4 _481;
            do
            {
                if (_353 == 0)
                {
                    _481 = textureGrad(texture0, _302, _312, _322);
                    break;
                }
                if (_353 == 1)
                {
                    _481 = textureGrad(texture1, _302, _312, _322);
                    break;
                }
                if (_353 == 2)
                {
                    _481 = textureGrad(texture2, _302, _312, _322);
                    break;
                }
                if (_353 == 3)
                {
                    _481 = textureGrad(texture3, _302, _312, _322);
                    break;
                }
                _481 = textureGrad(texture4, _302, _312, _322);
                break;
            } while(false);
            _245[_353].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _481.z));
            vec2 _492 = ((_404.xy * 2.0) - vec2(1.0)) * (_291 * 2.0);
            vec2 _497 = ((_444.xy * 2.0) - vec2(1.0)) * (_292 * 2.0);
            vec3 _510;
            if (_268)
            {
                _510 = vec3(0.0, _497.yx);
            }
            else
            {
                _510 = vec3(_497, 0.0);
            }
            _246[_353] = vec3(_492.x, 0.0, _492.y) + _510;
            _351 = max(_350, _245[_353].w + (_244[_353] * 1.60000002384185791015625));
        }
        else
        {
            _351 = _350;
        }
    }
    vec2 _519;
    vec3 _522;
    vec3 _524;
    float _526;
    _519 = vec2(0.0);
    _522 = vec3(0.0);
    _524 = vec3(0.0);
    _526 = 0.0;
    vec2 _520;
    vec3 _523;
    vec3 _525;
    float _527;
    for (int _528 = 0; _528 < 5; _519 = _520, _522 = _523, _524 = _525, _526 = _527, _528++)
    {
        float _547;
        if (_244[_528] > 0.0040000001899898052215576171875)
        {
            _547 = max(((_245[_528].w + (_244[_528] * 1.60000002384185791015625)) - _350) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _547 = 0.0;
        }
        _523 = _522 + (paintLayers[_528].xyz * ((_245[_528].z * 2.0) * _547));
        _525 = _524 + (_246[_528] * _547);
        _520 = _519 + (vec2(paintLayers[_528].w, _245[_528].w) * _547);
        _527 = _526 + _547;
    }
    float _565 = max(_526, 9.9999997473787516355514526367188e-05);
    float _568 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _569 = vec3(_565);
    float _571 = 1.0 - _568;
    vec3 _574 = normalize(_253 - ((_524 / _569) * _571));
    float _583 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _519.y / _565)), 1.0, _568);
    float _592;
    if (_244[0] > 0.0040000001899898052215576171875)
    {
        _592 = 0.5 + _245[0].z;
    }
    else
    {
        _592 = 1.0;
    }
    vec3 _594;
    _594 = vec3(0.0);
    for (int _597 = 0; _597 < 5; )
    {
        _594 += (max((pow(max(paintLayers[_597].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _244[_597]);
        _597++;
        continue;
    }
    vec3 _622 = clamp((pass_TEXCOORD2.xyz - (_594 * _571)) / vec3(max(_568, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _630 = mix(_522 / _569, (_622 * ((_622 * ((_622 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _592, vec3(_568));
    vec3 _636 = normalize(viewPos - pass_TEXCOORD0);
    float _649;
    if ((surfaceMaps & 1) != 0)
    {
        _649 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _649 = surfaceNumbers.x;
    }
    float _650 = clamp(mix(_519.x / _565, 1.0, _568), 0.07999999821186065673828125, 1.0);
    vec3 _651 = dFdx(_574);
    vec3 _652 = dFdy(_574);
    float _657 = _650 * _650;
    float _663 = sqrt(sqrt(clamp((_657 * _657) + min(0.25 * (dot(_651, _651) + dot(_652, _652)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _665 = _630 * (1.0 - _649);
    vec3 _673 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _630, vec3(_649)) * _571;
    vec3 _678 = normalize(sunDirection);
    float _679 = _663 * _663;
    float _680 = max(_679, 0.02999999932944774627685546875);
    vec3 _681 = _574 * _574;
    float _687 = _681.x;
    float _694 = _681.y;
    float _702 = _681.z;
    vec3 _705 = (((ambientCube[int(_574.x < 0.0)] * _687) + (ambientCube[(_574.y < 0.0) ? 3 : 2] * _694)) + (ambientCube[(_574.z < 0.0) ? 5 : 4] * _702)).xyz;
    float _750;
    vec3 _751;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _714 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _719 = _253 * _253;
        vec3 _744 = ((_714 * _714) * bakedRange) * clamp(_705 / max((((ambientCube[int(_264 < 0.0)] * _719.x) + (ambientCube[(_290 < 0.0) ? 3 : 2] * _719.y)) + (ambientCube[(_266 < 0.0) ? 5 : 4] * _719.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _750 = clamp(dot(_744, vec3(0.333000004291534423828125)) / max(dot(_705, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _751 = _744;
    }
    else
    {
        _750 = 1.0;
        _751 = _705;
    }
    vec3 _760 = -_574;
    vec3 _781 = (((ambientCube[int(_760.x < 0.0)] * _687) + (ambientCube[(_760.y < 0.0) ? 3 : 2] * _694)) + (ambientCube[(_760.z < 0.0) ? 5 : 4] * _702)).xyz;
    vec3 _788 = reflect(-_636, _574);
    vec4 _790 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _663) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _791 = _790.x;
    vec2 _801 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_791 * _791, exp2((-9.27999973297119140625) * max(dot(_574, _636), 0.001000000047497451305389404296875))) * _791) + _790.y)) + _790.zw;
    vec3 _1009;
    do
    {
        vec3 _956;
        bool _957;
        int _815 = 0;
        for (;;)
        {
            bool _826;
            if (_815 < 4)
            {
                _826 = _815 < roomCount;
            }
            else
            {
                _826 = false;
            }
            if (_826)
            {
                bool _842;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_815].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _842 = all(lessThan(pass_TEXCOORD0, roomHigh[_815].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _842 = false;
                }
                if (_842)
                {
                    float _849 = _788.x;
                    float _856;
                    if (_849 < 0.0)
                    {
                        _856 = min(_849, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _856 = max(_849, 9.9999997473787516355514526367188e-06);
                    }
                    float _857 = _788.y;
                    float _864;
                    if (_857 < 0.0)
                    {
                        _864 = min(_857, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _864 = max(_857, 9.9999997473787516355514526367188e-06);
                    }
                    float _865 = _788.z;
                    float _872;
                    if (_865 < 0.0)
                    {
                        _872 = min(_865, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _872 = max(_865, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _873 = vec3(_856, _864, _872);
                    vec3 _881 = max((roomLow[_815].xyz - pass_TEXCOORD0) / _873, (roomHigh[_815].xyz - pass_TEXCOORD0) / _873);
                    vec3 _894 = normalize((pass_TEXCOORD0 + (_873 * max(min(_881.x, min(_881.y, _881.z)), 0.0))) - roomPlace[_815].xyz);
                    float _898 = exp2(-floor((clamp((_663 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _904 = reflectionSize * _898;
                    vec3 _914 = _894 / vec3((abs(_894.x) + abs(_894.y)) + abs(_894.z));
                    vec2 _932;
                    if (_914.y >= 0.0)
                    {
                        _932 = _914.xz;
                    }
                    else
                    {
                        _932 = (vec2(1.0) - abs(_914.zx)) * vec2((_914.x < 0.0) ? (-1.0) : 1.0, (_914.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _956 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _898), float(_815)) + ((((((_932 * 0.5) + vec2(0.5)) * (_904 - 2.0)) + vec2(1.0)) / vec2(_904)) * _898)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _750, clamp(_663 * 2.0, 0.0, 1.0));
                    _957 = true;
                    break;
                }
                _815++;
                continue;
            }
            else
            {
                _956 = _233;
                _957 = false;
                break;
            }
        }
        if (_957)
        {
            _1009 = _956;
            break;
        }
        vec3 _1007;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _966 = _788 * _788;
                _1007 = (((ambientCube[int(_788.x < 0.0)] * _966.x) + (ambientCube[(_788.y < 0.0) ? 3 : 2] * _966.y)) + (ambientCube[(_788.z < 0.0) ? 5 : 4] * _966.z)).xyz;
                break;
            }
            float _995 = _788.y;
            _1007 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_995, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _679, 0.0199999995529651641845703125 + _679, _995)));
            break;
        } while(false);
        _1009 = _1007 * _750;
        break;
    } while(false);
    vec3 _1012 = ((((_751 * (1.0 + (surfaceMoreSky + (_568 * paintLook.z)))) + (_781 * (_568 * paintLook.w))) * _665) + (_1009 * ((_673 * _801.x) + vec3(_801.y * clamp(50.0 * _673.y, 0.0, 1.0))))) * _583;
    vec3 _1022;
    if (surfaceGlow.w > 0.0)
    {
        _1022 = _1012 + (((_781 * surfaceGlow.w) * _665) * _583);
    }
    else
    {
        _1022 = _1012;
    }
    vec3 _1350;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1268;
        do
        {
            vec3 _1037 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1038 = dFdx(_1037);
            vec3 _1039 = dFdy(_1037);
            if (shadowsEnabled == 0)
            {
                _1268 = 0.0;
                break;
            }
            float _1045 = dot(_253, _678);
            if (_1045 <= 0.0)
            {
                _1268 = 1.0;
                break;
            }
            float _1049 = _1037.z;
            if (_1049 > 1.0)
            {
                _1268 = 0.0;
                break;
            }
            float _1056 = 1.0 - (32.0 * shadowTexel);
            vec2 _1060 = _1037.xy - vec2(0.5);
            vec2 _1065 = abs((_1060 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1069 = max(_1065.x, _1065.y) * 2.0;
            bool _1076;
            if (_1069 >= _1056)
            {
                _1076 = shadowCount > 1;
            }
            else
            {
                _1076 = false;
            }
            int _1077 = int(_1076);
            bool _1078 = false;
            bool _1079 = true;
            float _1095;
            if (!_1076)
            {
                _1095 = _1069;
            }
            else
            {
                vec2 _1090 = abs((_1060 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1095 = max(_1090.x, _1090.y) * 2.0;
            }
            if (_1095 >= _1056)
            {
                _1268 = 0.0;
                break;
            }
            float _1104 = _1038.x;
            float _1105 = _1039.y;
            float _1107 = _1038.y;
            float _1108 = _1039.x;
            float _1111 = _1038.z;
            float _1113 = _1039.z;
            vec3 _1143 = vec3(_1038.xy * shadowAreas[_1077].x, _1111);
            vec3 _1148 = vec3(_1039.xy * shadowAreas[_1077].x, _1113);
            int _1151 = 0;
            int _1152 = 0;
            float _1158 = shadowTexel * 0.75;
            float _1159 = _1049 - ((shadowTexelDepth / shadowAreas[_1077].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_1045 * _1045, 1.0)) / _1045, ((length(vec2((_1111 * _1105) - (_1107 * _1113), (_1104 * _1113) - (_1111 * _1108))) / max(abs((_1104 * _1105) - (_1107 * _1108)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1165 = abs(_1143.xy) + abs(_1148.xy);
            float _1169 = max(max(_1165.x, _1165.y), 1.0000000116860974230803549289703e-07);
            float _1172 = min(1.0, (10.0 * shadowTexel) / _1169);
            float _1173 = 0.560000002384185791015625 * _1172;
            vec3 _1174 = _1143 * _1173;
            float _1175 = 0.189999997615814208984375 * _1172;
            vec3 _1176 = _1143 * _1175;
            vec3 _1177 = _1148 * _1173;
            vec3 _1178 = _1148 * _1175;
            float _1180 = shadowTexel * (-0.75);
            vec3 _1182 = (_1176 + _1177) + vec3(_1180, _1180, 0.0);
            vec2 _1186 = vec2(float(_1077 - 2 * (_1077 / 2)), 0.0) + vec3(((_1060 * shadowAreas[_1077].x) + vec2(0.5)) + shadowAreas[_1077].yz, _1159).xy;
            vec3 _1199 = (_1174 - _1178) + vec3(_1158, _1180, 0.0);
            vec3 _1213 = (_1178 - _1174) + vec3(_1180, _1158, 0.0);
            vec3 _1227 = (vec3(_1158, _1158, 0.0) - _1176) - _1177;
            float _1240 = 2.5 * shadowTexel;
            float _1251 = clamp(((((((textureLod(shadowMap, vec3((_1186 + _1182.xy) * shadowSpace, _1159 + min(_1182.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1186 + _1199.xy) * shadowSpace, _1159 + min(_1199.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1186 + _1213.xy) * shadowSpace, _1159 + min(_1213.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1186 + _1227.xy) * shadowSpace, _1159 + min(_1227.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1240 / clamp(1.5 * _1169, shadowTexel * 0.3125, _1240), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1252 = 2;
            int _1253 = 1;
            float _1267;
            if ((_1076 ? 2 : 1) < shadowCount)
            {
                _1267 = 1.0 - _1251;
            }
            else
            {
                _1267 = (1.0 - _1251) * clamp((_1056 - _1095) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1268 = _1267;
            break;
        } while(false);
        float _1270 = dot(_574, _678);
        vec3 _1273 = normalize(_678 + _636);
        vec3 _1274 = cross(_574, _1273);
        float _1276 = clamp(dot(_678, _1273), 0.0, 1.0);
        float _1279 = clamp(dot(_574, _1273), 0.0, 1.0) * _680;
        float _1283 = _680 / (dot(_1274, _1274) + (_1279 * _1279));
        float _1346;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1346 = 1.0;
                break;
            }
            vec2 _1323 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1325 = abs(_1323 - vec2(0.5));
            _1346 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1323, 0.0).x, clamp((0.5 - max(_1325.x, _1325.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1350 = _1022 + ((((sunColor * clamp(_1270, 0.0, 1.0)) * (_665 + (_673 * min((_1283 * _1283) / (max(_1276 * _1276, 0.100000001490116119384765625) * ((_680 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _665) * (surfaceGlow.w * clamp(-_1270, 0.0, 1.0)))) * ((1.0 - _1268) * _1346));
    }
    else
    {
        _1350 = _1022;
    }
    vec3 _1352;
    _1352 = _1350;
    vec3 _1353;
    int _1355 = 0;
    for (;;)
    {
        bool _1365;
        if (_1355 < 32)
        {
            _1365 = _1355 < lightCount;
        }
        else
        {
            _1365 = false;
        }
        if (_1365)
        {
            vec3 _1370 = lightPlace[_1355].xyz - pass_TEXCOORD0;
            float _1371 = dot(_1370, _1370);
            float _1374 = lightPlace[_1355].w * lightPlace[_1355].w;
            if (_1371 < _1374)
            {
                int _1386 = int(lightColor[_1355].w) & 3;
                vec3 _1399;
                if (_1386 >= 2)
                {
                    _1399 = _1370 + (lightSide[_1355].xyz * clamp((-dot(_1370, lightSide[_1355].xyz)) / max(dot(lightSide[_1355].xyz, lightSide[_1355].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1399 = _1370;
                }
                float _1400 = dot(_1399, _1399);
                vec3 _1403 = _1399 * inversesqrt(max(_1400, 9.9999999747524270787835121154785e-07));
                float _1404 = _1371 / _1374;
                float _1407 = clamp(1.0 - (_1404 * _1404), 0.0, 1.0);
                float _1413 = (_1407 * _1407) / max(_1400, max(lightAim[_1355].w * lightAim[_1355].w, 0.00999999977648258209228515625));
                float _1437;
                if (_1386 == 1)
                {
                    float _1425 = clamp((dot(-_1403, lightAim[_1355].xyz) - lightSide[_1355].x) * lightSide[_1355].y, 0.0, 1.0);
                    _1437 = _1413 * (_1425 * _1425);
                }
                else
                {
                    float _1436;
                    if (_1386 == 2)
                    {
                        _1436 = _1413 * clamp(-dot(_1403, lightAim[_1355].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1436 = _1413;
                    }
                    _1437 = _1436;
                }
                bvec3 _1446 = bvec3((int(lightColor[_1355].w) & 64) != 0);
                vec3 _1451 = normalize(_1403 + _636);
                vec3 _1452 = cross(_574, _1451);
                float _1454 = clamp(dot(_1403, _1451), 0.0, 1.0);
                float _1457 = clamp(dot(_574, _1451), 0.0, 1.0) * _680;
                float _1461 = _680 / (dot(_1452, _1452) + (_1457 * _1457));
                _1353 = _1352 + ((min(lightColor[_1355].xyz * _1437, vec3(1000.0)) * clamp(dot(_574, _1403), 0.0, 1.0)) * (vec3(_1446.x ? vec3(0.0).x : _665.x, _1446.y ? vec3(0.0).y : _665.y, _1446.z ? vec3(0.0).z : _665.z) + (_673 * min((_1461 * _1461) / (max(_1454 * _1454, 0.100000001490116119384765625) * ((_680 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1353 = _1352;
            }
            _1352 = _1353;
            _1355++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1493;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1486 = texture(texture5, pass_TEXCOORD1).xyz;
        _1493 = surfaceGlow.xyz * (_1486 * ((_1486 * ((_1486 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1493 = surfaceGlow.xyz;
    }
    vec3 _1497 = (_1352 + _1493) * exposure;
    vec3 _1570;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1570 = _1497;
            break;
        }
        vec3 _1505 = pass_TEXCOORD0 - viewPos;
        float _1507 = max(length(_1505), 0.001000000047497451305389404296875);
        float _1509 = dot(_1505, sunDirection) / _1507;
        float _1512 = airAhead * airAhead;
        float _1518 = inversesqrt(max((1.0 + _1512) - ((2.0 * airAhead) * _1509), 9.9999997473787516355514526367188e-05));
        float _1547 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1550 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1551 = _1550 - _1547;
        float _1565;
        if (abs(_1551) > 0.001000000047497451305389404296875)
        {
            _1565 = (exp(-_1547) - exp(-_1550)) / _1551;
        }
        else
        {
            _1565 = exp(-_1547);
        }
        _1570 = mix(((airEven * (1.0 + (_1509 * _1509))) + (airForward * ((((1.0 - _1512) * _1518) * _1518) * _1518))) + airAround, _1497, exp((-airHides) * (_1507 * _1565)));
        break;
    } while(false);
    vec3 _1608;
    if (isUnbounded != 0)
    {
        _1608 = _1570;
    }
    else
    {
        vec3 _1607;
        do
        {
            float _1583 = max(_1570.x, max(_1570.y, _1570.z));
            if (_1583 < 0.7599999904632568359375)
            {
                _1607 = _1570;
                break;
            }
            float _1589 = 1.0 - (0.0576000027358531951904296875 / (_1583 + (-0.519999980926513671875)));
            _1607 = mix(mix(vec3(_1589), (_1570 * _1589) / vec3(_1583), vec3(1.0 / ((0.1500000059604644775390625 * (_1583 - _1589)) + 1.0))), mix(_1570, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1570, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1570)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1608 = _1607;
    }
    bool _1613;
    vec3 _1631;
    do
    {
        _1613 = mistAhead.w <= 0.0;
        if (_1613)
        {
            _1631 = viewPos;
            break;
        }
        vec3 _1618 = pass_TEXCOORD0 - mistEye;
        _1631 = mistEye + (_1618 * min(1.0 / max(dot(_1618, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1703;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1703 = _1608;
            break;
        }
        vec3 _1639 = pass_TEXCOORD0 - _1631;
        float _1644 = sqrt(dot(_1639, _1639) * dot(sunDirection.xz, sunDirection.xz));
        float _1653;
        if (_1644 > 9.9999997473787516355514526367188e-05)
        {
            _1653 = clamp(dot(_1639.xz, sunDirection.xz) / _1644, 0.0, 1.0);
        }
        else
        {
            _1653 = 0.0;
        }
        float _1680 = max((_1631.y - fogFloor) * fogThinning, -4.0);
        float _1683 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1684 = _1683 - _1680;
        float _1698;
        if (abs(_1684) > 0.001000000047497451305389404296875)
        {
            _1698 = (exp(-_1680) - exp(-_1683)) / _1684;
        }
        else
        {
            _1698 = exp(-_1680);
        }
        _1703 = mix(mix(fogColor, fogSunColor, vec3(_1653)) + (fogGlow * pow(clamp(dot(normalize(_1639), sunDirection), 0.0, 1.0), 12.0)), _1608, vec3(exp(((-fogThickness) * length(_1639)) * _1698)));
        break;
    } while(false);
    vec3 _1837;
    do
    {
        if (_1613)
        {
            _1837 = _1703;
            break;
        }
        vec3 _1710 = pass_TEXCOORD0 - mistEye;
        float _1714 = dot(_1710, mistAhead.xyz);
        vec2 _1728 = vec2(0.5) + ((vec2(dot(_1710, mistAcross.xyz), dot(_1710, mistUpward.xyz)) * 0.5) / vec2(max(_1714, 9.9999997473787516355514526367188e-05)));
        float _1736 = sqrt(clamp(_1714 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1739 = floor(_1736 + (-0.5));
        float _1740 = (_1736 - 1.0) - _1739;
        float _1741 = _1739 - 1.0;
        vec4 _1766;
        do
        {
            if (_1741 < 0.0)
            {
                _1766 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1756 = mistTile.xy * 0.5;
            _1766 = textureLod(mistMap, (vec2(_1741 - mistTile.z * trunc(_1741 / mistTile.z), floor(_1741 / mistTile.z)) + clamp(_1728, _1756, vec2(1.0) - _1756)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1767 = 0.5 - _1740;
        float _1773 = min(_1739 + 1.0, mistUpward.w - 1.0);
        vec4 _1798;
        do
        {
            if (_1773 < 0.0)
            {
                _1798 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1788 = mistTile.xy * 0.5;
            _1798 = textureLod(mistMap, (vec2(_1773 - mistTile.z * trunc(_1773 / mistTile.z), floor(_1773 / mistTile.z)) + clamp(_1728, _1788, vec2(1.0) - _1788)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1799 = 0.5 + _1740;
        vec4 _1827;
        do
        {
            if (_1739 < 0.0)
            {
                _1827 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1817 = mistTile.xy * 0.5;
            _1827 = textureLod(mistMap, (vec2(_1739 - mistTile.z * trunc(_1739 / mistTile.z), floor(_1739 / mistTile.z)) + clamp(_1728, _1817, vec2(1.0) - _1817)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1832 = ((_1766 * ((0.5 * _1767) * _1767)) + (_1827 * (0.75 - (_1740 * _1740)))) + (_1798 * ((0.5 * _1799) * _1799));
        _1837 = (_1703 * _1832.w) + _1832.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1837, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
