// Made from lit_plain_capsules_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 3bdbf9c6a9152a7a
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
uniform sampler2D texture2;
uniform sampler2D texture3;
uniform sampler2D texture4;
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
    vec3 _243 = normalize(pass_TEXCOORD3);
    vec3 _244 = dFdx(pass_TEXCOORD0);
    vec3 _245 = dFdy(pass_TEXCOORD0);
    vec2 _249 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _251 = _244.xz * paintLook.x;
    vec2 _253 = _245.xz * paintLook.x;
    float _254 = _243.x;
    float _256 = _243.z;
    bool _258 = abs(_254) > abs(_256);
    vec2 _264;
    if (_258)
    {
        _264 = pass_TEXCOORD0.zy;
    }
    else
    {
        _264 = pass_TEXCOORD0.xy;
    }
    vec2 _265 = _264 * paintLook.x;
    vec2 _271;
    if (_258)
    {
        _271 = _244.zy;
    }
    else
    {
        _271 = _244.xy;
    }
    vec2 _272 = _271 * paintLook.x;
    vec2 _278;
    if (_258)
    {
        _278 = _245.zy;
    }
    else
    {
        _278 = _245.xy;
    }
    vec2 _279 = _278 * paintLook.x;
    float _280 = _243.y;
    float _281 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _280);
    float _282 = 1.0 - _281;
    float _283 = _249.x;
    float _285 = _249.y;
    vec2 _292 = vec2((_283 * 0.800000011920928955078125) - (_285 * 0.60000002384185791015625), (_283 * 0.60000002384185791015625) + (_285 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _293 = _251.x;
    float _295 = _251.y;
    vec2 _302 = vec2((_293 * 0.800000011920928955078125) - (_295 * 0.60000002384185791015625), (_293 * 0.60000002384185791015625) + (_295 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _303 = _253.x;
    float _305 = _253.y;
    vec2 _312 = vec2((_303 * 0.800000011920928955078125) - (_305 * 0.60000002384185791015625), (_303 * 0.60000002384185791015625) + (_305 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _234[5];
    _234[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _234[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _234[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _234[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _234[0] = clamp((((1.0 - _234[1]) - _234[2]) - _234[3]) - _234[4], 0.0, 1.0);
    float _340;
    _340 = 0.0;
    vec4 _235[5];
    vec3 _236[5];
    float _341;
    for (int _343 = 0; _343 < 5; _340 = _341, _343++)
    {
        _235[_343] = vec4(0.0);
        _236[_343] = vec3(0.0);
        if (_234[_343] > 0.0040000001899898052215576171875)
        {
            vec4 _394;
            if (_282 < 1.0)
            {
                vec4 _393;
                do
                {
                    if (_343 == 0)
                    {
                        _393 = textureGrad(texture0, _249, _251, _253);
                        break;
                    }
                    if (_343 == 1)
                    {
                        _393 = textureGrad(texture1, _249, _251, _253);
                        break;
                    }
                    if (_343 == 2)
                    {
                        _393 = textureGrad(texture2, _249, _251, _253);
                        break;
                    }
                    if (_343 == 3)
                    {
                        _393 = textureGrad(texture3, _249, _251, _253);
                        break;
                    }
                    _393 = textureGrad(texture4, _249, _251, _253);
                    break;
                } while(false);
                _394 = _393;
            }
            else
            {
                _394 = vec4(0.0);
            }
            vec4 _434;
            if (_282 > 0.0)
            {
                vec4 _433;
                do
                {
                    if (_343 == 0)
                    {
                        _433 = textureGrad(texture0, _265, _272, _279);
                        break;
                    }
                    if (_343 == 1)
                    {
                        _433 = textureGrad(texture1, _265, _272, _279);
                        break;
                    }
                    if (_343 == 2)
                    {
                        _433 = textureGrad(texture2, _265, _272, _279);
                        break;
                    }
                    if (_343 == 3)
                    {
                        _433 = textureGrad(texture3, _265, _272, _279);
                        break;
                    }
                    _433 = textureGrad(texture4, _265, _272, _279);
                    break;
                } while(false);
                _434 = _433;
            }
            else
            {
                _434 = vec4(0.0);
            }
            _235[_343] = mix(_394, _434, vec4(_282));
            vec4 _471;
            do
            {
                if (_343 == 0)
                {
                    _471 = textureGrad(texture0, _292, _302, _312);
                    break;
                }
                if (_343 == 1)
                {
                    _471 = textureGrad(texture1, _292, _302, _312);
                    break;
                }
                if (_343 == 2)
                {
                    _471 = textureGrad(texture2, _292, _302, _312);
                    break;
                }
                if (_343 == 3)
                {
                    _471 = textureGrad(texture3, _292, _302, _312);
                    break;
                }
                _471 = textureGrad(texture4, _292, _302, _312);
                break;
            } while(false);
            _235[_343].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _471.z));
            vec2 _482 = ((_394.xy * 2.0) - vec2(1.0)) * (_281 * 2.0);
            vec2 _487 = ((_434.xy * 2.0) - vec2(1.0)) * (_282 * 2.0);
            vec3 _500;
            if (_258)
            {
                _500 = vec3(0.0, _487.yx);
            }
            else
            {
                _500 = vec3(_487, 0.0);
            }
            _236[_343] = vec3(_482.x, 0.0, _482.y) + _500;
            _341 = max(_340, _235[_343].w + (_234[_343] * 1.60000002384185791015625));
        }
        else
        {
            _341 = _340;
        }
    }
    vec2 _509;
    vec3 _512;
    vec3 _514;
    float _516;
    _509 = vec2(0.0);
    _512 = vec3(0.0);
    _514 = vec3(0.0);
    _516 = 0.0;
    vec2 _510;
    vec3 _513;
    vec3 _515;
    float _517;
    for (int _518 = 0; _518 < 5; _509 = _510, _512 = _513, _514 = _515, _516 = _517, _518++)
    {
        float _537;
        if (_234[_518] > 0.0040000001899898052215576171875)
        {
            _537 = max(((_235[_518].w + (_234[_518] * 1.60000002384185791015625)) - _340) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _537 = 0.0;
        }
        _513 = _512 + (paintLayers[_518].xyz * ((_235[_518].z * 2.0) * _537));
        _515 = _514 + (_236[_518] * _537);
        _510 = _509 + (vec2(paintLayers[_518].w, _235[_518].w) * _537);
        _517 = _516 + _537;
    }
    float _555 = max(_516, 9.9999997473787516355514526367188e-05);
    float _558 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _559 = vec3(_555);
    float _561 = 1.0 - _558;
    vec3 _564 = normalize(_243 - ((_514 / _559) * _561));
    float _582;
    if (_234[0] > 0.0040000001899898052215576171875)
    {
        _582 = 0.5 + _235[0].z;
    }
    else
    {
        _582 = 1.0;
    }
    vec3 _584;
    _584 = vec3(0.0);
    for (int _587 = 0; _587 < 5; )
    {
        _584 += (max((pow(max(paintLayers[_587].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _234[_587]);
        _587++;
        continue;
    }
    vec3 _612 = clamp((pass_TEXCOORD2.xyz - (_584 * _561)) / vec3(max(_558, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _620 = mix(_512 / _559, (_612 * ((_612 * ((_612 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _582, vec3(_558));
    vec3 _626 = normalize(viewPos - pass_TEXCOORD0);
    float _639;
    if ((surfaceMaps & 1) != 0)
    {
        _639 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _639 = surfaceNumbers.x;
    }
    float _640 = clamp(mix(_509.x / _555, 1.0, _558), 0.07999999821186065673828125, 1.0);
    vec3 _641 = dFdx(_564);
    vec3 _642 = dFdy(_564);
    float _647 = _640 * _640;
    float _653 = sqrt(sqrt(clamp((_647 * _647) + min(0.25 * (dot(_641, _641) + dot(_642, _642)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _655 = _620 * (1.0 - _639);
    vec3 _663 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _620, vec3(_639)) * _561;
    vec3 _668 = normalize(sunDirection);
    float _669 = _653 * _653;
    float _670 = max(_669, 0.02999999932944774627685546875);
    vec3 _671 = _564 * _564;
    float _677 = _671.x;
    float _684 = _671.y;
    float _692 = _671.z;
    vec3 _695 = (((ambientCube[int(_564.x < 0.0)] * _677) + (ambientCube[(_564.y < 0.0) ? 3 : 2] * _684)) + (ambientCube[(_564.z < 0.0) ? 5 : 4] * _692)).xyz;
    float _740;
    vec3 _741;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _704 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _709 = _243 * _243;
        vec3 _734 = ((_704 * _704) * bakedRange) * clamp(_695 / max((((ambientCube[int(_254 < 0.0)] * _709.x) + (ambientCube[(_280 < 0.0) ? 3 : 2] * _709.y)) + (ambientCube[(_256 < 0.0) ? 5 : 4] * _709.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _740 = clamp(dot(_734, vec3(0.333000004291534423828125)) / max(dot(_695, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _741 = _734;
    }
    else
    {
        _740 = 1.0;
        _741 = _695;
    }
    vec3 _750 = -_564;
    vec3 _771 = (((ambientCube[int(_750.x < 0.0)] * _677) + (ambientCube[(_750.y < 0.0) ? 3 : 2] * _684)) + (ambientCube[(_750.z < 0.0) ? 5 : 4] * _692)).xyz;
    vec3 _778 = reflect(-_626, _564);
    vec4 _780 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _653) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _781 = _780.x;
    vec2 _791 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_781 * _781, exp2((-9.27999973297119140625) * max(dot(_564, _626), 0.001000000047497451305389404296875))) * _781) + _780.y)) + _780.zw;
    float _802;
    _802 = 0.0;
    float _803;
    int _805 = 0;
    for (;;)
    {
        bool _815;
        if (_805 < 16)
        {
            _815 = _805 < capsuleCount;
        }
        else
        {
            _815 = false;
        }
        if (_815)
        {
            vec3 _820 = capsuleBodies[_805].xyz - pass_TEXCOORD0;
            if (dot(_820, _820) > (capsuleBodies[_805].w * capsuleBodies[_805].w))
            {
                _803 = _802;
                int _806 = _805 + 1;
                _802 = _803;
                _805 = _806;
                continue;
            }
            int _830 = int(capsuleParts[_805].x);
            int _833 = int(capsuleParts[_805].y);
            float _835;
            _835 = _802;
            float _836;
            int _838 = _830;
            for (;;)
            {
                bool _847;
                if (_838 < (_830 + _833))
                {
                    _847 = _838 < 96;
                }
                else
                {
                    _847 = false;
                }
                if (_847)
                {
                    vec3 _857 = ((capsuleFrom[_838].xyz + capsuleTo[_838].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_857, _857) < (capsuleTo[_838].w * capsuleTo[_838].w))
                    {
                        vec3 _866 = capsuleFrom[_838].xyz - pass_TEXCOORD0;
                        vec3 _867 = capsuleTo[_838].xyz - pass_TEXCOORD0;
                        vec3 _868 = _867 - _866;
                        float _870 = max(dot(_868, _868), 9.9999999392252902907785028219223e-09);
                        float _873 = (-dot(_866, _868)) / _870;
                        vec3 _876 = _866 + (_868 * clamp(_873, 0.0, 1.0));
                        float _878 = max(length(_876), capsuleFrom[_838].w);
                        float _883 = inversesqrt(_870);
                        vec3 _884 = _868 * _883;
                        float _886 = max(length(_866), capsuleFrom[_838].w);
                        float _888 = max(length(_867), capsuleFrom[_838].w);
                        float _914 = capsuleTo[_838].w - ((0.5 * _870) * _883);
                        _836 = _835 + ((clamp((((dot(_564, _866) / _886) + (dot(_564, _867) / _888)) + ((2.0 * dot(_564, _876)) / _878)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _878) * _878) / max(_914 * _914, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_838].w * capsuleFrom[_838].w) / (_878 * _878)) + (((0.6366198062896728515625 * capsuleFrom[_838].w) / max(length(_866 + (_868 * _873)), capsuleFrom[_838].w)) * abs((dot(_867, _884) / _888) - (dot(_866, _884) / _886)))));
                    }
                    else
                    {
                        _836 = _835;
                    }
                    _835 = _836;
                    _838++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _803 = _835;
            int _806 = _805 + 1;
            _802 = _803;
            _805 = _806;
            continue;
        }
        else
        {
            break;
        }
    }
    float _928 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _509.y / _555)), 1.0, _558) * exp(-_802);
    vec3 _978;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _937 = _778 * _778;
            _978 = (((ambientCube[int(_778.x < 0.0)] * _937.x) + (ambientCube[(_778.y < 0.0) ? 3 : 2] * _937.y)) + (ambientCube[(_778.z < 0.0) ? 5 : 4] * _937.z)).xyz;
            break;
        }
        float _966 = _778.y;
        _978 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_966, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _669, 0.0199999995529651641845703125 + _669, _966)));
        break;
    } while(false);
    vec3 _982 = ((((_741 * (1.0 + (surfaceMoreSky + (_558 * paintLook.z)))) + (_771 * (_558 * paintLook.w))) * _655) + ((_978 * _740) * ((_663 * _791.x) + vec3(_791.y * clamp(50.0 * _663.y, 0.0, 1.0))))) * _928;
    vec3 _992;
    if (surfaceGlow.w > 0.0)
    {
        _992 = _982 + (((_771 * surfaceGlow.w) * _655) * _928);
    }
    else
    {
        _992 = _982;
    }
    vec3 _1482;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1007;
        int _1011;
        float _1238;
        do
        {
            _1007 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1008 = dFdx(_1007);
            vec3 _1009 = dFdy(_1007);
            _1011 = shadowsEnabled;
            if (_1011 == 0)
            {
                _1238 = 0.0;
                break;
            }
            float _1015 = dot(_243, _668);
            if (_1015 <= 0.0)
            {
                _1238 = 1.0;
                break;
            }
            if (_1007.z > 1.0)
            {
                _1238 = 0.0;
                break;
            }
            float _1026 = 1.0 - (32.0 * shadowTexel);
            vec2 _1030 = _1007.xy - vec2(0.5);
            vec2 _1035 = abs((_1030 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1039 = max(_1035.x, _1035.y) * 2.0;
            bool _1046;
            if (_1039 >= _1026)
            {
                _1046 = shadowCount > 1;
            }
            else
            {
                _1046 = false;
            }
            int _1047 = int(_1046);
            bool _1048 = false;
            bool _1049 = true;
            float _1065;
            if (!_1046)
            {
                _1065 = _1039;
            }
            else
            {
                vec2 _1060 = abs((_1030 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1065 = max(_1060.x, _1060.y) * 2.0;
            }
            if (_1065 >= _1026)
            {
                _1238 = 0.0;
                break;
            }
            float _1074 = _1008.x;
            float _1075 = _1009.y;
            float _1077 = _1008.y;
            float _1078 = _1009.x;
            float _1081 = _1008.z;
            float _1083 = _1009.z;
            vec3 _1113 = vec3(_1008.xy * shadowAreas[_1047].x, _1081);
            vec3 _1118 = vec3(_1009.xy * shadowAreas[_1047].x, _1083);
            int _1121 = 0;
            int _1122 = 0;
            float _1128 = shadowTexel * 0.75;
            float _1129 = _1007.z - ((shadowTexelDepth / shadowAreas[_1047].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_1015 * _1015, 1.0)) / _1015, ((length(vec2((_1081 * _1075) - (_1077 * _1083), (_1074 * _1083) - (_1081 * _1078))) / max(abs((_1074 * _1075) - (_1077 * _1078)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1135 = abs(_1113.xy) + abs(_1118.xy);
            float _1139 = max(max(_1135.x, _1135.y), 1.0000000116860974230803549289703e-07);
            float _1142 = min(1.0, (10.0 * shadowTexel) / _1139);
            float _1143 = 0.560000002384185791015625 * _1142;
            vec3 _1144 = _1113 * _1143;
            float _1145 = 0.189999997615814208984375 * _1142;
            vec3 _1146 = _1113 * _1145;
            vec3 _1147 = _1118 * _1143;
            vec3 _1148 = _1118 * _1145;
            float _1150 = shadowTexel * (-0.75);
            vec3 _1152 = (_1146 + _1147) + vec3(_1150, _1150, 0.0);
            vec2 _1156 = vec2(float(_1047 - 2 * (_1047 / 2)), 0.0) + vec3(((_1030 * shadowAreas[_1047].x) + vec2(0.5)) + shadowAreas[_1047].yz, _1129).xy;
            vec3 _1169 = (_1144 - _1148) + vec3(_1128, _1150, 0.0);
            vec3 _1183 = (_1148 - _1144) + vec3(_1150, _1128, 0.0);
            vec3 _1197 = (vec3(_1128, _1128, 0.0) - _1146) - _1147;
            float _1210 = 2.5 * shadowTexel;
            float _1221 = clamp(((((((textureLod(shadowMap, vec3((_1156 + _1152.xy) * shadowSpace, _1129 + min(_1152.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1156 + _1169.xy) * shadowSpace, _1129 + min(_1169.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1156 + _1183.xy) * shadowSpace, _1129 + min(_1183.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1156 + _1197.xy) * shadowSpace, _1129 + min(_1197.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1210 / clamp(1.5 * _1139, shadowTexel * 0.3125, _1210), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1222 = 2;
            int _1223 = 1;
            float _1237;
            if ((_1046 ? 2 : 1) < shadowCount)
            {
                _1237 = 1.0 - _1221;
            }
            else
            {
                _1237 = (1.0 - _1221) * clamp((_1026 - _1065) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1238 = _1237;
            break;
        } while(false);
        float _1239 = 1.0 - _1238;
        bool _1246;
        if (_1011 != 0)
        {
            _1246 = shadowCount == 0;
        }
        else
        {
            _1246 = true;
        }
        bool _1252;
        if (!_1246)
        {
            _1252 = _1007.z > 1.0;
        }
        else
        {
            _1252 = true;
        }
        bool _1277;
        if (!_1252)
        {
            int _1258 = shadowCount - 1;
            vec2 _1267 = abs(((_1007.xy - vec2(0.5)) * shadowAreas[_1258].x) + shadowAreas[_1258].yz);
            _1277 = (max(_1267.x, _1267.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1277 = true;
        }
        float _1401;
        if (_1277)
        {
            float _1283 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1285;
            _1285 = 1.0;
            float _1286;
            int _1288 = 0;
            for (;;)
            {
                bool _1298;
                if (_1288 < 16)
                {
                    _1298 = _1288 < capsuleCount;
                }
                else
                {
                    _1298 = false;
                }
                if (_1298)
                {
                    vec3 _1303 = capsuleBodies[_1288].xyz - pass_TEXCOORD0;
                    vec3 _1307 = _1303 - (_668 * clamp(dot(_1303, _668), 0.0, 10000.0));
                    if (dot(_1307, _1307) > (capsuleParts[_1288].z * capsuleParts[_1288].z))
                    {
                        _1286 = _1285;
                        int _1289 = _1288 + 1;
                        _1285 = _1286;
                        _1288 = _1289;
                        continue;
                    }
                    int _1317 = int(capsuleParts[_1288].x);
                    int _1320 = int(capsuleParts[_1288].y);
                    float _1322;
                    _1322 = _1285;
                    float _1323;
                    int _1325 = _1317;
                    for (;;)
                    {
                        bool _1334;
                        if (_1325 < (_1317 + _1320))
                        {
                            _1334 = _1325 < 96;
                        }
                        else
                        {
                            _1334 = false;
                        }
                        if (_1334)
                        {
                            float _1399;
                            do
                            {
                                vec3 _1342 = capsuleFrom[_1325].xyz - pass_TEXCOORD0;
                                vec3 _1346 = capsuleTo[_1325].xyz - capsuleFrom[_1325].xyz;
                                float _1348 = max(dot(_1346, _1346), 9.9999999392252902907785028219223e-09);
                                float _1349 = dot(_668, _1346);
                                float _1351 = dot(_1346, _1342);
                                float _1353 = _1348 - (_1349 * _1349);
                                vec3 _1358 = _1342 + (_1346 * clamp((-_1351) / _1348, 0.0, 1.0));
                                if (dot(_1358, _1358) < ((2.25 * capsuleFrom[_1325].w) * capsuleFrom[_1325].w))
                                {
                                    _1399 = 1.0;
                                    break;
                                }
                                float _1374;
                                if (_1353 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1374 = clamp(((dot(_668, _1342) * _1348) - (_1349 * _1351)) / _1353, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1374 = 0.0;
                                }
                                vec3 _1380 = _1342 + (_1346 * clamp(((_1349 * _1374) - _1351) / _1348, 0.0, 1.0));
                                float _1382 = clamp(dot(_668, _1380), 0.0, 10000.0);
                                float _1383 = max(_1382, capsuleFrom[_1325].w);
                                float _1387 = length(_1380 - (_668 * _1382)) / _1383;
                                float _1388 = capsuleFrom[_1325].w / _1383;
                                _1399 = 1.0 - clamp((min(_1387 + _1388, _1283) - max(_1387 - _1388, -_1283)) / (2.0 * _1283), 0.0, 1.0);
                                break;
                            } while(false);
                            _1323 = _1322 * _1399;
                            _1322 = _1323;
                            _1325++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1286 = _1322;
                    int _1289 = _1288 + 1;
                    _1285 = _1286;
                    _1288 = _1289;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1401 = _1239 * _1285;
        }
        else
        {
            _1401 = _1239;
        }
        float _1402 = dot(_564, _668);
        vec3 _1405 = normalize(_668 + _626);
        vec3 _1406 = cross(_564, _1405);
        float _1408 = clamp(dot(_668, _1405), 0.0, 1.0);
        float _1411 = clamp(dot(_564, _1405), 0.0, 1.0) * _670;
        float _1415 = _670 / (dot(_1406, _1406) + (_1411 * _1411));
        float _1478;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1478 = 1.0;
                break;
            }
            vec2 _1455 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1457 = abs(_1455 - vec2(0.5));
            _1478 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1455, 0.0).x, clamp((0.5 - max(_1457.x, _1457.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1482 = _992 + ((((sunColor * clamp(_1402, 0.0, 1.0)) * (_655 + (_663 * min((_1415 * _1415) / (max(_1408 * _1408, 0.100000001490116119384765625) * ((_670 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _655) * (surfaceGlow.w * clamp(-_1402, 0.0, 1.0)))) * (_1401 * _1478));
    }
    else
    {
        _1482 = _992;
    }
    vec3 _1484;
    _1484 = _1482;
    vec3 _1485;
    int _1487 = 0;
    for (;;)
    {
        bool _1497;
        if (_1487 < 32)
        {
            _1497 = _1487 < lightCount;
        }
        else
        {
            _1497 = false;
        }
        if (_1497)
        {
            vec3 _1502 = lightPlace[_1487].xyz - pass_TEXCOORD0;
            float _1503 = dot(_1502, _1502);
            float _1506 = lightPlace[_1487].w * lightPlace[_1487].w;
            if (_1503 < _1506)
            {
                int _1518 = int(lightColor[_1487].w) & 3;
                vec3 _1531;
                if (_1518 >= 2)
                {
                    _1531 = _1502 + (lightSide[_1487].xyz * clamp((-dot(_1502, lightSide[_1487].xyz)) / max(dot(lightSide[_1487].xyz, lightSide[_1487].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1531 = _1502;
                }
                float _1532 = dot(_1531, _1531);
                vec3 _1535 = _1531 * inversesqrt(max(_1532, 9.9999999747524270787835121154785e-07));
                float _1536 = _1503 / _1506;
                float _1539 = clamp(1.0 - (_1536 * _1536), 0.0, 1.0);
                float _1545 = (_1539 * _1539) / max(_1532, max(lightAim[_1487].w * lightAim[_1487].w, 0.00999999977648258209228515625));
                float _1569;
                if (_1518 == 1)
                {
                    float _1557 = clamp((dot(-_1535, lightAim[_1487].xyz) - lightSide[_1487].x) * lightSide[_1487].y, 0.0, 1.0);
                    _1569 = _1545 * (_1557 * _1557);
                }
                else
                {
                    float _1568;
                    if (_1518 == 2)
                    {
                        _1568 = _1545 * clamp(-dot(_1535, lightAim[_1487].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1568 = _1545;
                    }
                    _1569 = _1568;
                }
                bvec3 _1578 = bvec3((int(lightColor[_1487].w) & 64) != 0);
                vec3 _1583 = normalize(_1535 + _626);
                vec3 _1584 = cross(_564, _1583);
                float _1586 = clamp(dot(_1535, _1583), 0.0, 1.0);
                float _1589 = clamp(dot(_564, _1583), 0.0, 1.0) * _670;
                float _1593 = _670 / (dot(_1584, _1584) + (_1589 * _1589));
                vec3 _1605 = (min(lightColor[_1487].xyz * _1569, vec3(1000.0)) * clamp(dot(_564, _1535), 0.0, 1.0)) * (vec3(_1578.x ? vec3(0.0).x : _655.x, _1578.y ? vec3(0.0).y : _655.y, _1578.z ? vec3(0.0).z : _655.z) + (_663 * min((_1593 * _1593) / (max(_1586 * _1586, 0.100000001490116119384765625) * ((_670 * 4.0) + 2.0)), 64.0)));
                bool _1611;
                if (lightColor[_1487].w >= 128.0)
                {
                    _1611 = any(greaterThan(_1605, vec3(0.0)));
                }
                else
                {
                    _1611 = false;
                }
                vec3 _1740;
                if (_1611)
                {
                    float _1615 = max(length(_1502), 0.001000000047497451305389404296875);
                    vec3 _1617 = _1502 / vec3(_1615);
                    float _1622 = max(max(lightAim[_1487].w, 0.0199999995529651641845703125) / _1615, 0.00200000009499490261077880859375);
                    float _1624;
                    _1624 = 1.0;
                    float _1625;
                    int _1627 = 0;
                    for (;;)
                    {
                        bool _1637;
                        if (_1627 < 16)
                        {
                            _1637 = _1627 < capsuleCount;
                        }
                        else
                        {
                            _1637 = false;
                        }
                        if (_1637)
                        {
                            vec3 _1642 = capsuleBodies[_1627].xyz - pass_TEXCOORD0;
                            vec3 _1646 = _1642 - (_1617 * clamp(dot(_1642, _1617), 0.0, _1615));
                            if (dot(_1646, _1646) > (capsuleParts[_1627].z * capsuleParts[_1627].z))
                            {
                                _1625 = _1624;
                                int _1628 = _1627 + 1;
                                _1624 = _1625;
                                _1627 = _1628;
                                continue;
                            }
                            int _1656 = int(capsuleParts[_1627].x);
                            int _1659 = int(capsuleParts[_1627].y);
                            float _1661;
                            _1661 = _1624;
                            float _1662;
                            int _1664 = _1656;
                            for (;;)
                            {
                                bool _1673;
                                if (_1664 < (_1656 + _1659))
                                {
                                    _1673 = _1664 < 96;
                                }
                                else
                                {
                                    _1673 = false;
                                }
                                if (_1673)
                                {
                                    float _1738;
                                    do
                                    {
                                        vec3 _1681 = capsuleFrom[_1664].xyz - pass_TEXCOORD0;
                                        vec3 _1685 = capsuleTo[_1664].xyz - capsuleFrom[_1664].xyz;
                                        float _1687 = max(dot(_1685, _1685), 9.9999999392252902907785028219223e-09);
                                        float _1688 = dot(_1617, _1685);
                                        float _1690 = dot(_1685, _1681);
                                        float _1692 = _1687 - (_1688 * _1688);
                                        vec3 _1697 = _1681 + (_1685 * clamp((-_1690) / _1687, 0.0, 1.0));
                                        if (dot(_1697, _1697) < ((2.25 * capsuleFrom[_1664].w) * capsuleFrom[_1664].w))
                                        {
                                            _1738 = 1.0;
                                            break;
                                        }
                                        float _1713;
                                        if (_1692 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1713 = clamp(((dot(_1617, _1681) * _1687) - (_1688 * _1690)) / _1692, 0.0, _1615);
                                        }
                                        else
                                        {
                                            _1713 = 0.0;
                                        }
                                        vec3 _1719 = _1681 + (_1685 * clamp(((_1688 * _1713) - _1690) / _1687, 0.0, 1.0));
                                        float _1721 = clamp(dot(_1617, _1719), 0.0, _1615);
                                        float _1722 = max(_1721, capsuleFrom[_1664].w);
                                        float _1726 = length(_1719 - (_1617 * _1721)) / _1722;
                                        float _1727 = capsuleFrom[_1664].w / _1722;
                                        _1738 = 1.0 - clamp((min(_1726 + _1727, _1622) - max(_1726 - _1727, -_1622)) / (2.0 * _1622), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1662 = _1661 * _1738;
                                    _1661 = _1662;
                                    _1664++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1625 = _1661;
                            int _1628 = _1627 + 1;
                            _1624 = _1625;
                            _1627 = _1628;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1740 = _1605 * _1624;
                }
                else
                {
                    _1740 = _1605;
                }
                _1485 = _1484 + _1740;
            }
            else
            {
                _1485 = _1484;
            }
            _1484 = _1485;
            _1487++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1760;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1753 = texture(texture5, pass_TEXCOORD1).xyz;
        _1760 = surfaceGlow.xyz * (_1753 * ((_1753 * ((_1753 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1760 = surfaceGlow.xyz;
    }
    vec3 _1764 = (_1484 + _1760) * exposure;
    vec3 _1837;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1837 = _1764;
            break;
        }
        vec3 _1772 = pass_TEXCOORD0 - viewPos;
        float _1774 = max(length(_1772), 0.001000000047497451305389404296875);
        float _1776 = dot(_1772, sunDirection) / _1774;
        float _1779 = airAhead * airAhead;
        float _1785 = inversesqrt(max((1.0 + _1779) - ((2.0 * airAhead) * _1776), 9.9999997473787516355514526367188e-05));
        float _1814 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1817 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1818 = _1817 - _1814;
        float _1832;
        if (abs(_1818) > 0.001000000047497451305389404296875)
        {
            _1832 = (exp(-_1814) - exp(-_1817)) / _1818;
        }
        else
        {
            _1832 = exp(-_1814);
        }
        _1837 = mix(((airEven * (1.0 + (_1776 * _1776))) + (airForward * ((((1.0 - _1779) * _1785) * _1785) * _1785))) + airAround, _1764, exp((-airHides) * (_1774 * _1832)));
        break;
    } while(false);
    vec3 _1875;
    if (isUnbounded != 0)
    {
        _1875 = _1837;
    }
    else
    {
        vec3 _1874;
        do
        {
            float _1850 = max(_1837.x, max(_1837.y, _1837.z));
            if (_1850 < 0.7599999904632568359375)
            {
                _1874 = _1837;
                break;
            }
            float _1856 = 1.0 - (0.0576000027358531951904296875 / (_1850 + (-0.519999980926513671875)));
            _1874 = mix(mix(vec3(_1856), (_1837 * _1856) / vec3(_1850), vec3(1.0 / ((0.1500000059604644775390625 * (_1850 - _1856)) + 1.0))), mix(_1837, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1837, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1837)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1875 = _1874;
    }
    vec3 _1947;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1947 = _1875;
            break;
        }
        vec3 _1883 = pass_TEXCOORD0 - viewPos;
        float _1888 = sqrt(dot(_1883, _1883) * dot(sunDirection.xz, sunDirection.xz));
        float _1897;
        if (_1888 > 9.9999997473787516355514526367188e-05)
        {
            _1897 = clamp(dot(_1883.xz, sunDirection.xz) / _1888, 0.0, 1.0);
        }
        else
        {
            _1897 = 0.0;
        }
        float _1924 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1927 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1928 = _1927 - _1924;
        float _1942;
        if (abs(_1928) > 0.001000000047497451305389404296875)
        {
            _1942 = (exp(-_1924) - exp(-_1927)) / _1928;
        }
        else
        {
            _1942 = exp(-_1924);
        }
        _1947 = mix(mix(fogColor, fogSunColor, vec3(_1897)) + (fogGlow * pow(clamp(dot(normalize(_1883), sunDirection), 0.0, 1.0), 12.0)), _1875, vec3(exp(((-fogThickness) * length(_1883)) * _1942)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1947, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
