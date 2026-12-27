// Made from lit_plain_capsules_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. c1ab4beefeb12b2b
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
    vec3 _242 = normalize(pass_TEXCOORD3);
    vec3 _243 = dFdx(pass_TEXCOORD0);
    vec3 _244 = dFdy(pass_TEXCOORD0);
    vec2 _248 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _250 = _243.xz * paintLook.x;
    vec2 _252 = _244.xz * paintLook.x;
    float _253 = _242.x;
    float _255 = _242.z;
    bool _257 = abs(_253) > abs(_255);
    vec2 _263;
    if (_257)
    {
        _263 = pass_TEXCOORD0.zy;
    }
    else
    {
        _263 = pass_TEXCOORD0.xy;
    }
    vec2 _264 = _263 * paintLook.x;
    vec2 _270;
    if (_257)
    {
        _270 = _243.zy;
    }
    else
    {
        _270 = _243.xy;
    }
    vec2 _271 = _270 * paintLook.x;
    vec2 _277;
    if (_257)
    {
        _277 = _244.zy;
    }
    else
    {
        _277 = _244.xy;
    }
    vec2 _278 = _277 * paintLook.x;
    float _279 = _242.y;
    float _280 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _279);
    float _281 = 1.0 - _280;
    float _282 = _248.x;
    float _284 = _248.y;
    vec2 _291 = vec2((_282 * 0.800000011920928955078125) - (_284 * 0.60000002384185791015625), (_282 * 0.60000002384185791015625) + (_284 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _292 = _250.x;
    float _294 = _250.y;
    vec2 _301 = vec2((_292 * 0.800000011920928955078125) - (_294 * 0.60000002384185791015625), (_292 * 0.60000002384185791015625) + (_294 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _302 = _252.x;
    float _304 = _252.y;
    vec2 _311 = vec2((_302 * 0.800000011920928955078125) - (_304 * 0.60000002384185791015625), (_302 * 0.60000002384185791015625) + (_304 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _233[5];
    _233[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _233[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _233[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _233[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _233[0] = clamp((((1.0 - _233[1]) - _233[2]) - _233[3]) - _233[4], 0.0, 1.0);
    float _339;
    _339 = 0.0;
    vec4 _234[5];
    vec3 _235[5];
    float _340;
    for (int _342 = 0; _342 < 5; _339 = _340, _342++)
    {
        _234[_342] = vec4(0.0);
        _235[_342] = vec3(0.0);
        if (_233[_342] > 0.0040000001899898052215576171875)
        {
            vec4 _393;
            if (_281 < 1.0)
            {
                vec4 _392;
                do
                {
                    if (_342 == 0)
                    {
                        _392 = textureGrad(texture0, _248, _250, _252);
                        break;
                    }
                    if (_342 == 1)
                    {
                        _392 = textureGrad(texture1, _248, _250, _252);
                        break;
                    }
                    if (_342 == 2)
                    {
                        _392 = textureGrad(texture2, _248, _250, _252);
                        break;
                    }
                    if (_342 == 3)
                    {
                        _392 = textureGrad(texture3, _248, _250, _252);
                        break;
                    }
                    _392 = textureGrad(texture4, _248, _250, _252);
                    break;
                } while(false);
                _393 = _392;
            }
            else
            {
                _393 = vec4(0.0);
            }
            vec4 _433;
            if (_281 > 0.0)
            {
                vec4 _432;
                do
                {
                    if (_342 == 0)
                    {
                        _432 = textureGrad(texture0, _264, _271, _278);
                        break;
                    }
                    if (_342 == 1)
                    {
                        _432 = textureGrad(texture1, _264, _271, _278);
                        break;
                    }
                    if (_342 == 2)
                    {
                        _432 = textureGrad(texture2, _264, _271, _278);
                        break;
                    }
                    if (_342 == 3)
                    {
                        _432 = textureGrad(texture3, _264, _271, _278);
                        break;
                    }
                    _432 = textureGrad(texture4, _264, _271, _278);
                    break;
                } while(false);
                _433 = _432;
            }
            else
            {
                _433 = vec4(0.0);
            }
            _234[_342] = mix(_393, _433, vec4(_281));
            vec4 _470;
            do
            {
                if (_342 == 0)
                {
                    _470 = textureGrad(texture0, _291, _301, _311);
                    break;
                }
                if (_342 == 1)
                {
                    _470 = textureGrad(texture1, _291, _301, _311);
                    break;
                }
                if (_342 == 2)
                {
                    _470 = textureGrad(texture2, _291, _301, _311);
                    break;
                }
                if (_342 == 3)
                {
                    _470 = textureGrad(texture3, _291, _301, _311);
                    break;
                }
                _470 = textureGrad(texture4, _291, _301, _311);
                break;
            } while(false);
            _234[_342].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _470.z));
            vec2 _481 = ((_393.xy * 2.0) - vec2(1.0)) * (_280 * 2.0);
            vec2 _486 = ((_433.xy * 2.0) - vec2(1.0)) * (_281 * 2.0);
            vec3 _499;
            if (_257)
            {
                _499 = vec3(0.0, _486.yx);
            }
            else
            {
                _499 = vec3(_486, 0.0);
            }
            _235[_342] = vec3(_481.x, 0.0, _481.y) + _499;
            _340 = max(_339, _234[_342].w + (_233[_342] * 1.60000002384185791015625));
        }
        else
        {
            _340 = _339;
        }
    }
    vec2 _508;
    vec3 _511;
    vec3 _513;
    float _515;
    _508 = vec2(0.0);
    _511 = vec3(0.0);
    _513 = vec3(0.0);
    _515 = 0.0;
    vec2 _509;
    vec3 _512;
    vec3 _514;
    float _516;
    for (int _517 = 0; _517 < 5; _508 = _509, _511 = _512, _513 = _514, _515 = _516, _517++)
    {
        float _536;
        if (_233[_517] > 0.0040000001899898052215576171875)
        {
            _536 = max(((_234[_517].w + (_233[_517] * 1.60000002384185791015625)) - _339) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _536 = 0.0;
        }
        _512 = _511 + (paintLayers[_517].xyz * ((_234[_517].z * 2.0) * _536));
        _514 = _513 + (_235[_517] * _536);
        _509 = _508 + (vec2(paintLayers[_517].w, _234[_517].w) * _536);
        _516 = _515 + _536;
    }
    float _554 = max(_515, 9.9999997473787516355514526367188e-05);
    float _557 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _558 = vec3(_554);
    float _560 = 1.0 - _557;
    vec3 _563 = normalize(_242 - ((_513 / _558) * _560));
    float _581;
    if (_233[0] > 0.0040000001899898052215576171875)
    {
        _581 = 0.5 + _234[0].z;
    }
    else
    {
        _581 = 1.0;
    }
    vec3 _583;
    _583 = vec3(0.0);
    for (int _586 = 0; _586 < 5; )
    {
        _583 += (max((pow(max(paintLayers[_586].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _233[_586]);
        _586++;
        continue;
    }
    vec3 _611 = clamp((pass_TEXCOORD2.xyz - (_583 * _560)) / vec3(max(_557, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _619 = mix(_511 / _558, (_611 * ((_611 * ((_611 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _581, vec3(_557));
    vec3 _625 = normalize(viewPos - pass_TEXCOORD0);
    float _638;
    if ((surfaceMaps & 1) != 0)
    {
        _638 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _638 = surfaceNumbers.x;
    }
    float _639 = clamp(mix(_508.x / _554, 1.0, _557), 0.07999999821186065673828125, 1.0);
    vec3 _640 = dFdx(_563);
    vec3 _641 = dFdy(_563);
    float _646 = _639 * _639;
    float _652 = sqrt(sqrt(clamp((_646 * _646) + min(0.25 * (dot(_640, _640) + dot(_641, _641)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _654 = _619 * (1.0 - _638);
    vec3 _662 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _619, vec3(_638)) * _560;
    vec3 _667 = normalize(sunDirection);
    float _668 = _652 * _652;
    float _669 = max(_668, 0.02999999932944774627685546875);
    vec3 _670 = _563 * _563;
    float _676 = _670.x;
    float _683 = _670.y;
    float _691 = _670.z;
    vec3 _694 = (((ambientCube[int(_563.x < 0.0)] * _676) + (ambientCube[(_563.y < 0.0) ? 3 : 2] * _683)) + (ambientCube[(_563.z < 0.0) ? 5 : 4] * _691)).xyz;
    float _739;
    vec3 _740;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _703 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _708 = _242 * _242;
        vec3 _733 = ((_703 * _703) * bakedRange) * clamp(_694 / max((((ambientCube[int(_253 < 0.0)] * _708.x) + (ambientCube[(_279 < 0.0) ? 3 : 2] * _708.y)) + (ambientCube[(_255 < 0.0) ? 5 : 4] * _708.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _739 = clamp(dot(_733, vec3(0.333000004291534423828125)) / max(dot(_694, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _740 = _733;
    }
    else
    {
        _739 = 1.0;
        _740 = _694;
    }
    vec3 _749 = -_563;
    vec3 _770 = (((ambientCube[int(_749.x < 0.0)] * _676) + (ambientCube[(_749.y < 0.0) ? 3 : 2] * _683)) + (ambientCube[(_749.z < 0.0) ? 5 : 4] * _691)).xyz;
    vec3 _777 = reflect(-_625, _563);
    vec4 _779 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _652) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _780 = _779.x;
    vec2 _790 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_780 * _780, exp2((-9.27999973297119140625) * max(dot(_563, _625), 0.001000000047497451305389404296875))) * _780) + _779.y)) + _779.zw;
    float _801;
    _801 = 0.0;
    float _802;
    int _804 = 0;
    for (;;)
    {
        bool _814;
        if (_804 < 16)
        {
            _814 = _804 < capsuleCount;
        }
        else
        {
            _814 = false;
        }
        if (_814)
        {
            vec3 _819 = capsuleBodies[_804].xyz - pass_TEXCOORD0;
            if (dot(_819, _819) > (capsuleBodies[_804].w * capsuleBodies[_804].w))
            {
                _802 = _801;
                int _805 = _804 + 1;
                _801 = _802;
                _804 = _805;
                continue;
            }
            int _829 = int(capsuleParts[_804].x);
            int _832 = int(capsuleParts[_804].y);
            float _834;
            _834 = _801;
            float _835;
            int _837 = _829;
            for (;;)
            {
                bool _846;
                if (_837 < (_829 + _832))
                {
                    _846 = _837 < 96;
                }
                else
                {
                    _846 = false;
                }
                if (_846)
                {
                    vec3 _856 = ((capsuleFrom[_837].xyz + capsuleTo[_837].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_856, _856) < (capsuleTo[_837].w * capsuleTo[_837].w))
                    {
                        vec3 _865 = capsuleFrom[_837].xyz - pass_TEXCOORD0;
                        vec3 _866 = capsuleTo[_837].xyz - pass_TEXCOORD0;
                        vec3 _867 = _866 - _865;
                        float _869 = max(dot(_867, _867), 9.9999999392252902907785028219223e-09);
                        float _872 = (-dot(_865, _867)) / _869;
                        vec3 _875 = _865 + (_867 * clamp(_872, 0.0, 1.0));
                        float _877 = max(length(_875), capsuleFrom[_837].w);
                        float _882 = inversesqrt(_869);
                        vec3 _883 = _867 * _882;
                        float _885 = max(length(_865), capsuleFrom[_837].w);
                        float _887 = max(length(_866), capsuleFrom[_837].w);
                        float _913 = capsuleTo[_837].w - ((0.5 * _869) * _882);
                        _835 = _834 + ((clamp((((dot(_563, _865) / _885) + (dot(_563, _866) / _887)) + ((2.0 * dot(_563, _875)) / _877)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _877) * _877) / max(_913 * _913, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_837].w * capsuleFrom[_837].w) / (_877 * _877)) + (((0.6366198062896728515625 * capsuleFrom[_837].w) / max(length(_865 + (_867 * _872)), capsuleFrom[_837].w)) * abs((dot(_866, _883) / _887) - (dot(_865, _883) / _885)))));
                    }
                    else
                    {
                        _835 = _834;
                    }
                    _834 = _835;
                    _837++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _802 = _834;
            int _805 = _804 + 1;
            _801 = _802;
            _804 = _805;
            continue;
        }
        else
        {
            break;
        }
    }
    float _927 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _508.y / _554)), 1.0, _557) * exp(-_801);
    vec3 _977;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _936 = _777 * _777;
            _977 = (((ambientCube[int(_777.x < 0.0)] * _936.x) + (ambientCube[(_777.y < 0.0) ? 3 : 2] * _936.y)) + (ambientCube[(_777.z < 0.0) ? 5 : 4] * _936.z)).xyz;
            break;
        }
        float _965 = _777.y;
        _977 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_965, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _668, 0.0199999995529651641845703125 + _668, _965)));
        break;
    } while(false);
    vec3 _981 = ((((_740 * (1.0 + (surfaceMoreSky + (_557 * paintLook.z)))) + (_770 * (_557 * paintLook.w))) * _654) + ((_977 * _739) * ((_662 * _790.x) + vec3(_790.y * clamp(50.0 * _662.y, 0.0, 1.0))))) * _927;
    vec3 _991;
    if (surfaceGlow.w > 0.0)
    {
        _991 = _981 + (((_770 * surfaceGlow.w) * _654) * _927);
    }
    else
    {
        _991 = _981;
    }
    vec3 _1481;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1006;
        int _1010;
        float _1237;
        do
        {
            _1006 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1007 = dFdx(_1006);
            vec3 _1008 = dFdy(_1006);
            _1010 = shadowsEnabled;
            if (_1010 == 0)
            {
                _1237 = 0.0;
                break;
            }
            float _1014 = dot(_242, _667);
            if (_1014 <= 0.0)
            {
                _1237 = 1.0;
                break;
            }
            if (_1006.z > 1.0)
            {
                _1237 = 0.0;
                break;
            }
            float _1025 = 1.0 - (32.0 * shadowTexel);
            vec2 _1029 = _1006.xy - vec2(0.5);
            vec2 _1034 = abs((_1029 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1038 = max(_1034.x, _1034.y) * 2.0;
            bool _1045;
            if (_1038 >= _1025)
            {
                _1045 = shadowCount > 1;
            }
            else
            {
                _1045 = false;
            }
            int _1046 = int(_1045);
            bool _1047 = false;
            bool _1048 = true;
            float _1064;
            if (!_1045)
            {
                _1064 = _1038;
            }
            else
            {
                vec2 _1059 = abs((_1029 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1064 = max(_1059.x, _1059.y) * 2.0;
            }
            if (_1064 >= _1025)
            {
                _1237 = 0.0;
                break;
            }
            float _1073 = _1007.x;
            float _1074 = _1008.y;
            float _1076 = _1007.y;
            float _1077 = _1008.x;
            float _1080 = _1007.z;
            float _1082 = _1008.z;
            vec3 _1112 = vec3(_1007.xy * shadowAreas[_1046].x, _1080);
            vec3 _1117 = vec3(_1008.xy * shadowAreas[_1046].x, _1082);
            int _1120 = 0;
            int _1121 = 0;
            float _1127 = shadowTexel * 0.75;
            float _1128 = _1006.z - ((shadowTexelDepth / shadowAreas[_1046].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_1014 * _1014, 1.0)) / _1014, ((length(vec2((_1080 * _1074) - (_1076 * _1082), (_1073 * _1082) - (_1080 * _1077))) / max(abs((_1073 * _1074) - (_1076 * _1077)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1134 = abs(_1112.xy) + abs(_1117.xy);
            float _1138 = max(max(_1134.x, _1134.y), 1.0000000116860974230803549289703e-07);
            float _1141 = min(1.0, (10.0 * shadowTexel) / _1138);
            float _1142 = 0.560000002384185791015625 * _1141;
            vec3 _1143 = _1112 * _1142;
            float _1144 = 0.189999997615814208984375 * _1141;
            vec3 _1145 = _1112 * _1144;
            vec3 _1146 = _1117 * _1142;
            vec3 _1147 = _1117 * _1144;
            float _1149 = shadowTexel * (-0.75);
            vec3 _1151 = (_1145 + _1146) + vec3(_1149, _1149, 0.0);
            vec2 _1155 = vec2(float(_1046 - 2 * (_1046 / 2)), 0.0) + vec3(((_1029 * shadowAreas[_1046].x) + vec2(0.5)) + shadowAreas[_1046].yz, _1128).xy;
            vec3 _1168 = (_1143 - _1147) + vec3(_1127, _1149, 0.0);
            vec3 _1182 = (_1147 - _1143) + vec3(_1149, _1127, 0.0);
            vec3 _1196 = (vec3(_1127, _1127, 0.0) - _1145) - _1146;
            float _1209 = 2.5 * shadowTexel;
            float _1220 = clamp(((((((textureLod(shadowMap, vec3((_1155 + _1151.xy) * shadowSpace, _1128 + min(_1151.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1155 + _1168.xy) * shadowSpace, _1128 + min(_1168.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1155 + _1182.xy) * shadowSpace, _1128 + min(_1182.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1155 + _1196.xy) * shadowSpace, _1128 + min(_1196.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1209 / clamp(1.5 * _1138, shadowTexel * 0.3125, _1209), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1221 = 2;
            int _1222 = 1;
            float _1236;
            if ((_1045 ? 2 : 1) < shadowCount)
            {
                _1236 = 1.0 - _1220;
            }
            else
            {
                _1236 = (1.0 - _1220) * clamp((_1025 - _1064) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1237 = _1236;
            break;
        } while(false);
        float _1238 = 1.0 - _1237;
        bool _1245;
        if (_1010 != 0)
        {
            _1245 = shadowCount == 0;
        }
        else
        {
            _1245 = true;
        }
        bool _1251;
        if (!_1245)
        {
            _1251 = _1006.z > 1.0;
        }
        else
        {
            _1251 = true;
        }
        bool _1276;
        if (!_1251)
        {
            int _1257 = shadowCount - 1;
            vec2 _1266 = abs(((_1006.xy - vec2(0.5)) * shadowAreas[_1257].x) + shadowAreas[_1257].yz);
            _1276 = (max(_1266.x, _1266.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1276 = true;
        }
        float _1400;
        if (_1276)
        {
            float _1282 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1284;
            _1284 = 1.0;
            float _1285;
            int _1287 = 0;
            for (;;)
            {
                bool _1297;
                if (_1287 < 16)
                {
                    _1297 = _1287 < capsuleCount;
                }
                else
                {
                    _1297 = false;
                }
                if (_1297)
                {
                    vec3 _1302 = capsuleBodies[_1287].xyz - pass_TEXCOORD0;
                    vec3 _1306 = _1302 - (_667 * clamp(dot(_1302, _667), 0.0, 10000.0));
                    if (dot(_1306, _1306) > (capsuleParts[_1287].z * capsuleParts[_1287].z))
                    {
                        _1285 = _1284;
                        int _1288 = _1287 + 1;
                        _1284 = _1285;
                        _1287 = _1288;
                        continue;
                    }
                    int _1316 = int(capsuleParts[_1287].x);
                    int _1319 = int(capsuleParts[_1287].y);
                    float _1321;
                    _1321 = _1284;
                    float _1322;
                    int _1324 = _1316;
                    for (;;)
                    {
                        bool _1333;
                        if (_1324 < (_1316 + _1319))
                        {
                            _1333 = _1324 < 96;
                        }
                        else
                        {
                            _1333 = false;
                        }
                        if (_1333)
                        {
                            float _1398;
                            do
                            {
                                vec3 _1341 = capsuleFrom[_1324].xyz - pass_TEXCOORD0;
                                vec3 _1345 = capsuleTo[_1324].xyz - capsuleFrom[_1324].xyz;
                                float _1347 = max(dot(_1345, _1345), 9.9999999392252902907785028219223e-09);
                                float _1348 = dot(_667, _1345);
                                float _1350 = dot(_1345, _1341);
                                float _1352 = _1347 - (_1348 * _1348);
                                vec3 _1357 = _1341 + (_1345 * clamp((-_1350) / _1347, 0.0, 1.0));
                                if (dot(_1357, _1357) < ((2.25 * capsuleFrom[_1324].w) * capsuleFrom[_1324].w))
                                {
                                    _1398 = 1.0;
                                    break;
                                }
                                float _1373;
                                if (_1352 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1373 = clamp(((dot(_667, _1341) * _1347) - (_1348 * _1350)) / _1352, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1373 = 0.0;
                                }
                                vec3 _1379 = _1341 + (_1345 * clamp(((_1348 * _1373) - _1350) / _1347, 0.0, 1.0));
                                float _1381 = clamp(dot(_667, _1379), 0.0, 10000.0);
                                float _1382 = max(_1381, capsuleFrom[_1324].w);
                                float _1386 = length(_1379 - (_667 * _1381)) / _1382;
                                float _1387 = capsuleFrom[_1324].w / _1382;
                                _1398 = 1.0 - clamp((min(_1386 + _1387, _1282) - max(_1386 - _1387, -_1282)) / (2.0 * _1282), 0.0, 1.0);
                                break;
                            } while(false);
                            _1322 = _1321 * _1398;
                            _1321 = _1322;
                            _1324++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1285 = _1321;
                    int _1288 = _1287 + 1;
                    _1284 = _1285;
                    _1287 = _1288;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1400 = _1238 * _1284;
        }
        else
        {
            _1400 = _1238;
        }
        float _1401 = dot(_563, _667);
        vec3 _1404 = normalize(_667 + _625);
        vec3 _1405 = cross(_563, _1404);
        float _1407 = clamp(dot(_667, _1404), 0.0, 1.0);
        float _1410 = clamp(dot(_563, _1404), 0.0, 1.0) * _669;
        float _1414 = _669 / (dot(_1405, _1405) + (_1410 * _1410));
        float _1477;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1477 = 1.0;
                break;
            }
            vec2 _1454 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1456 = abs(_1454 - vec2(0.5));
            _1477 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1454, 0.0).x, clamp((0.5 - max(_1456.x, _1456.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1481 = _991 + ((((sunColor * clamp(_1401, 0.0, 1.0)) * (_654 + (_662 * min((_1414 * _1414) / (max(_1407 * _1407, 0.100000001490116119384765625) * ((_669 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _654) * (surfaceGlow.w * clamp(-_1401, 0.0, 1.0)))) * (_1400 * _1477));
    }
    else
    {
        _1481 = _991;
    }
    vec3 _1483;
    _1483 = _1481;
    vec3 _1484;
    int _1486 = 0;
    for (;;)
    {
        bool _1496;
        if (_1486 < 32)
        {
            _1496 = _1486 < lightCount;
        }
        else
        {
            _1496 = false;
        }
        if (_1496)
        {
            vec3 _1501 = lightPlace[_1486].xyz - pass_TEXCOORD0;
            float _1502 = dot(_1501, _1501);
            float _1505 = lightPlace[_1486].w * lightPlace[_1486].w;
            if (_1502 < _1505)
            {
                int _1517 = int(lightColor[_1486].w) & 3;
                vec3 _1530;
                if (_1517 >= 2)
                {
                    _1530 = _1501 + (lightSide[_1486].xyz * clamp((-dot(_1501, lightSide[_1486].xyz)) / max(dot(lightSide[_1486].xyz, lightSide[_1486].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1530 = _1501;
                }
                float _1531 = dot(_1530, _1530);
                vec3 _1534 = _1530 * inversesqrt(max(_1531, 9.9999999747524270787835121154785e-07));
                float _1535 = _1502 / _1505;
                float _1538 = clamp(1.0 - (_1535 * _1535), 0.0, 1.0);
                float _1544 = (_1538 * _1538) / max(_1531, max(lightAim[_1486].w * lightAim[_1486].w, 0.00999999977648258209228515625));
                float _1568;
                if (_1517 == 1)
                {
                    float _1556 = clamp((dot(-_1534, lightAim[_1486].xyz) - lightSide[_1486].x) * lightSide[_1486].y, 0.0, 1.0);
                    _1568 = _1544 * (_1556 * _1556);
                }
                else
                {
                    float _1567;
                    if (_1517 == 2)
                    {
                        _1567 = _1544 * clamp(-dot(_1534, lightAim[_1486].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1567 = _1544;
                    }
                    _1568 = _1567;
                }
                bvec3 _1577 = bvec3((int(lightColor[_1486].w) & 64) != 0);
                vec3 _1582 = normalize(_1534 + _625);
                vec3 _1583 = cross(_563, _1582);
                float _1585 = clamp(dot(_1534, _1582), 0.0, 1.0);
                float _1588 = clamp(dot(_563, _1582), 0.0, 1.0) * _669;
                float _1592 = _669 / (dot(_1583, _1583) + (_1588 * _1588));
                vec3 _1604 = (min(lightColor[_1486].xyz * _1568, vec3(1000.0)) * clamp(dot(_563, _1534), 0.0, 1.0)) * (vec3(_1577.x ? vec3(0.0).x : _654.x, _1577.y ? vec3(0.0).y : _654.y, _1577.z ? vec3(0.0).z : _654.z) + (_662 * min((_1592 * _1592) / (max(_1585 * _1585, 0.100000001490116119384765625) * ((_669 * 4.0) + 2.0)), 64.0)));
                bool _1610;
                if (lightColor[_1486].w >= 128.0)
                {
                    _1610 = any(greaterThan(_1604, vec3(0.0)));
                }
                else
                {
                    _1610 = false;
                }
                vec3 _1739;
                if (_1610)
                {
                    float _1614 = max(length(_1501), 0.001000000047497451305389404296875);
                    vec3 _1616 = _1501 / vec3(_1614);
                    float _1621 = max(max(lightAim[_1486].w, 0.0199999995529651641845703125) / _1614, 0.00200000009499490261077880859375);
                    float _1623;
                    _1623 = 1.0;
                    float _1624;
                    int _1626 = 0;
                    for (;;)
                    {
                        bool _1636;
                        if (_1626 < 16)
                        {
                            _1636 = _1626 < capsuleCount;
                        }
                        else
                        {
                            _1636 = false;
                        }
                        if (_1636)
                        {
                            vec3 _1641 = capsuleBodies[_1626].xyz - pass_TEXCOORD0;
                            vec3 _1645 = _1641 - (_1616 * clamp(dot(_1641, _1616), 0.0, _1614));
                            if (dot(_1645, _1645) > (capsuleParts[_1626].z * capsuleParts[_1626].z))
                            {
                                _1624 = _1623;
                                int _1627 = _1626 + 1;
                                _1623 = _1624;
                                _1626 = _1627;
                                continue;
                            }
                            int _1655 = int(capsuleParts[_1626].x);
                            int _1658 = int(capsuleParts[_1626].y);
                            float _1660;
                            _1660 = _1623;
                            float _1661;
                            int _1663 = _1655;
                            for (;;)
                            {
                                bool _1672;
                                if (_1663 < (_1655 + _1658))
                                {
                                    _1672 = _1663 < 96;
                                }
                                else
                                {
                                    _1672 = false;
                                }
                                if (_1672)
                                {
                                    float _1737;
                                    do
                                    {
                                        vec3 _1680 = capsuleFrom[_1663].xyz - pass_TEXCOORD0;
                                        vec3 _1684 = capsuleTo[_1663].xyz - capsuleFrom[_1663].xyz;
                                        float _1686 = max(dot(_1684, _1684), 9.9999999392252902907785028219223e-09);
                                        float _1687 = dot(_1616, _1684);
                                        float _1689 = dot(_1684, _1680);
                                        float _1691 = _1686 - (_1687 * _1687);
                                        vec3 _1696 = _1680 + (_1684 * clamp((-_1689) / _1686, 0.0, 1.0));
                                        if (dot(_1696, _1696) < ((2.25 * capsuleFrom[_1663].w) * capsuleFrom[_1663].w))
                                        {
                                            _1737 = 1.0;
                                            break;
                                        }
                                        float _1712;
                                        if (_1691 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1712 = clamp(((dot(_1616, _1680) * _1686) - (_1687 * _1689)) / _1691, 0.0, _1614);
                                        }
                                        else
                                        {
                                            _1712 = 0.0;
                                        }
                                        vec3 _1718 = _1680 + (_1684 * clamp(((_1687 * _1712) - _1689) / _1686, 0.0, 1.0));
                                        float _1720 = clamp(dot(_1616, _1718), 0.0, _1614);
                                        float _1721 = max(_1720, capsuleFrom[_1663].w);
                                        float _1725 = length(_1718 - (_1616 * _1720)) / _1721;
                                        float _1726 = capsuleFrom[_1663].w / _1721;
                                        _1737 = 1.0 - clamp((min(_1725 + _1726, _1621) - max(_1725 - _1726, -_1621)) / (2.0 * _1621), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1661 = _1660 * _1737;
                                    _1660 = _1661;
                                    _1663++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1624 = _1660;
                            int _1627 = _1626 + 1;
                            _1623 = _1624;
                            _1626 = _1627;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1739 = _1604 * _1623;
                }
                else
                {
                    _1739 = _1604;
                }
                _1484 = _1483 + _1739;
            }
            else
            {
                _1484 = _1483;
            }
            _1483 = _1484;
            _1486++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1759;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1752 = texture(texture5, pass_TEXCOORD1).xyz;
        _1759 = surfaceGlow.xyz * (_1752 * ((_1752 * ((_1752 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1759 = surfaceGlow.xyz;
    }
    vec3 _1763 = (_1483 + _1759) * exposure;
    vec3 _1836;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1836 = _1763;
            break;
        }
        vec3 _1771 = pass_TEXCOORD0 - viewPos;
        float _1773 = max(length(_1771), 0.001000000047497451305389404296875);
        float _1775 = dot(_1771, sunDirection) / _1773;
        float _1778 = airAhead * airAhead;
        float _1784 = inversesqrt(max((1.0 + _1778) - ((2.0 * airAhead) * _1775), 9.9999997473787516355514526367188e-05));
        float _1813 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1816 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1817 = _1816 - _1813;
        float _1831;
        if (abs(_1817) > 0.001000000047497451305389404296875)
        {
            _1831 = (exp(-_1813) - exp(-_1816)) / _1817;
        }
        else
        {
            _1831 = exp(-_1813);
        }
        _1836 = mix(((airEven * (1.0 + (_1775 * _1775))) + (airForward * ((((1.0 - _1778) * _1784) * _1784) * _1784))) + airAround, _1763, exp((-airHides) * (_1773 * _1831)));
        break;
    } while(false);
    vec3 _1874;
    if (isUnbounded != 0)
    {
        _1874 = _1836;
    }
    else
    {
        vec3 _1873;
        do
        {
            float _1849 = max(_1836.x, max(_1836.y, _1836.z));
            if (_1849 < 0.7599999904632568359375)
            {
                _1873 = _1836;
                break;
            }
            float _1855 = 1.0 - (0.0576000027358531951904296875 / (_1849 + (-0.519999980926513671875)));
            _1873 = mix(mix(vec3(_1855), (_1836 * _1855) / vec3(_1849), vec3(1.0 / ((0.1500000059604644775390625 * (_1849 - _1855)) + 1.0))), mix(_1836, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1836, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1836)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1874 = _1873;
    }
    vec3 _1946;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1946 = _1874;
            break;
        }
        vec3 _1882 = pass_TEXCOORD0 - viewPos;
        float _1887 = sqrt(dot(_1882, _1882) * dot(sunDirection.xz, sunDirection.xz));
        float _1896;
        if (_1887 > 9.9999997473787516355514526367188e-05)
        {
            _1896 = clamp(dot(_1882.xz, sunDirection.xz) / _1887, 0.0, 1.0);
        }
        else
        {
            _1896 = 0.0;
        }
        float _1923 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1926 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1927 = _1926 - _1923;
        float _1941;
        if (abs(_1927) > 0.001000000047497451305389404296875)
        {
            _1941 = (exp(-_1923) - exp(-_1926)) / _1927;
        }
        else
        {
            _1941 = exp(-_1923);
        }
        _1946 = mix(mix(fogColor, fogSunColor, vec3(_1896)) + (fogGlow * pow(clamp(dot(normalize(_1882), sunDirection), 0.0, 1.0), 12.0)), _1874, vec3(exp(((-fogThickness) * length(_1882)) * _1941)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1946, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
