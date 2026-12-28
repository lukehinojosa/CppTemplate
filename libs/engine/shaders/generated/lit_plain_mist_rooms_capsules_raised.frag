// Made from lit_plain_mist_rooms_capsules_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. 97e4c8ed8de21e50
#if defined(GL_EXT_control_flow_attributes)
#extension GL_EXT_control_flow_attributes : require
#define SPIRV_CROSS_FLATTEN [[flatten]]
#define SPIRV_CROSS_BRANCH [[dont_flatten]]
#define SPIRV_CROSS_UNROLL [[unroll]]
#define SPIRV_CROSS_LOOP [[dont_unroll]]
#else
#define SPIRV_CROSS_FLATTEN
#define SPIRV_CROSS_BRANCH
#define SPIRV_CROSS_UNROLL
#define SPIRV_CROSS_LOOP
#endif

vec3 _271;

uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
uniform vec4 surfaceRaise;
uniform vec4 surfaceBend;
uniform vec4 surfaceDetail;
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

uniform sampler2D texture2;
uniform sampler2D texture1;
uniform sampler2D texture0;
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
in vec3 pass_TEXCOORD6;
in vec3 pass_TEXCOORD7;
in vec2 pass_TEXCOORD8;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _327;
    vec3 _330;
    vec3 _331;
    float _332;
    vec2 _290 = dFdx(pass_TEXCOORD1);
    vec2 _291 = dFdy(pass_TEXCOORD1);
    float _294 = _290.x;
    float _295 = _291.y;
    float _297 = _290.y;
    float _298 = _291.x;
    float _303 = max(sqrt(abs((_294 * _295) - (_297 * _298))), 9.9999999392252902907785028219223e-09);
    float _308 = max(log2(_303 * surfaceRaise.w), 0.0);
    vec2 _315 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_303 * 1.5)))));
    float _320 = fract(52.98291778564453125 * fract(dot(_315 - vec2(4096.0) * trunc(_315 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _324 = floor(max(_308 - 0.5, 0.0) + _320);
    float _758;
    vec3 _759;
    float _760;
    float _761;
    vec2 _762;
    do
    {
        _327 = normalize(pass_TEXCOORD3);
        float _328 = length(pass_TEXCOORD6);
        _330 = sunDirection;
        _331 = normalize(_330);
        _332 = dot(_331, _327);
        float _338 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _328);
        vec3 _340 = pass_TEXCOORD6 / vec3(_328);
        float _341 = dot(_340, _327);
        float _342 = max(_341, 0.119999997317790985107421875);
        float _347 = _338 * mix(1.0, 0.4000000059604644775390625, smoothstep(3.0, 12.0, _328 / sqrt(_342)));
        float _418;
        SPIRV_CROSS_BRANCH
        if (_347 < 1.0)
        {
            vec2 _407;
            do
            {
                if (surfaceDetail.y <= 1.0)
                {
                    _407 = pass_TEXCOORD1;
                    break;
                }
                vec2 _360 = floor(pass_TEXCOORD1);
                vec4 _366 = vec4(_360, _360 + vec2(1.0));
                uvec4 _372 = uvec4(_366 - (floor(_366 / vec4(surfaceDetail.y)) * surfaceDetail.y));
                uvec4 _377 = (_372.xzxz * uvec4(2654435761u)) + (_372.yyww * uvec4(2246822519u));
                uvec4 _380 = (_377 ^ (_377 >> uvec4(15u))) * uvec4(739982445u);
                uint _396 = (2u * ((((_380.x >> 31u) + ((_380.y >> 31u) << 1u)) + ((_380.z >> 31u) << 2u)) + ((_380.w >> 31u) << 3u))) & 31u;
                _407 = ((vec2(float((825968358u >> _396) & 3u), float((259139418u >> _396) & 3u)) + pass_TEXCOORD1) - _360) * 0.25;
                break;
            } while(false);
            _418 = textureLod(texture2, _407, _324).w / max(textureLod(texture2, pass_TEXCOORD1, 20.0).w, 0.0500000007450580596923828125);
        }
        else
        {
            _418 = 1.0;
        }
        float _422 = clamp(1.0 + (1.5 * (_418 - 1.0)), 0.300000011920928955078125, 1.7000000476837158203125);
        float _423 = 1.39999997615814208984375 * _422;
        float _426 = (1.39999997615814208984375 * mix(0.75, 1.10000002384185791015625, clamp(_332, 0.0, 1.0))) * _422;
        if (_338 <= 0.0)
        {
            _758 = _426;
            _759 = vec3(0.0);
            _760 = _423;
            _761 = gl_FragCoord.z;
            _762 = pass_TEXCOORD1;
            break;
        }
        vec3 _430 = dFdx(pass_TEXCOORD0);
        vec3 _431 = dFdy(pass_TEXCOORD0);
        float _434 = surfaceRaise.x * _338;
        vec3 _438 = (_340 - (_327 * _341)) * (_434 / _342);
        float _439 = dot(_430, _430);
        float _440 = dot(_430, _431);
        float _441 = dot(_431, _431);
        float _445 = max((_439 * _441) - (_440 * _440), 1.0000000031710768509710513471353e-30);
        float _446 = dot(_438, _430);
        float _448 = dot(_438, _431);
        vec2 _458 = (_290 * (((_441 * _446) - (_440 * _448)) / _445)) + (_291 * (((_439 * _448) - (_440 * _446)) / _445));
        vec2 _465 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _470 = dot(_465, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _475 = dot(vec2(-_465.y, _465.x), pass_TEXCOORD0.xz);
        vec3 _497 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _470) + (0.100000001490116119384765625 * _475))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _470) - (0.23000000417232513427734375 * _475)) + 1.7000000476837158203125)))));
        vec3 _500 = _497 - (_327 * dot(_497, _327));
        float _501 = dot(_500, _430);
        float _503 = dot(_500, _431);
        vec2 _514 = ((_290 * (((_441 * _501) - (_440 * _503)) / _445)) + (_291 * (((_439 * _503) - (_440 * _501)) / _445))) * _338;
        float _531 = floor(max((0.5 * (max(log2(max(min(length(_290), length(_291)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _308)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _320);
        int _538 = int(max(surfaceBend.w * clamp(2.0 / _328, 0.0, 1.0), 3.0));
        float _543 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _327)) / max(_434, 9.9999997473787516355514526367188e-06), 1.0);
        float _544 = length(_458);
        float _550 = 24.0 / max((_544 + (2.0 * length(_514))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _554 = ((_544 * surfaceDetail.w) / exp2(_531)) * 1.39999997615814208984375;
        float _559 = 0.5 * float((_538 - 1) * (_538 + 2));
        float _564;
        _564 = _543;
        float _562;
        float _566;
        int _568;
        float _570;
        float _627;
        float _628;
        float _629;
        float _561 = _559;
        float _565 = _543;
        int _567 = 0;
        float _569 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_567 < _538)
            {
                vec4 _586 = textureLod(texture1, ((pass_TEXCOORD1 + (_458 * _565)) - ((_514 * _565) * _565)) / vec2(surfaceDetail.y), _531);
                _570 = clamp(sqrt((_564 - _565) * _554) - 1.0, 0.0, 1.0);
                if ((_586.w + ((_586.w * (1.0 - _586.w)) * _570)) >= _565)
                {
                    _627 = _570;
                    _628 = _586.w;
                    _629 = _565;
                    break;
                }
                vec3 _604 = min(max(vec3(_565) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _586.xyz * _550);
                _568 = _567 + 1;
                float _623;
                if (_568 < _538)
                {
                    _623 = max(_565 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_567 + 2) * (0.5 + _320)) / _561, 1.0);
                }
                else
                {
                    _623 = _565;
                }
                _566 = _565 - max(max(_604.x, max(_604.y, _604.z)), _623);
                _562 = _561 - float(_567 + 2);
                _561 = _562;
                _564 = _565;
                _565 = _566;
                _567 = _568;
                _569 = _570;
                continue;
            }
            else
            {
                _627 = _569;
                _628 = 0.0;
                _629 = 0.0;
                break;
            }
        }
        float _634;
        float _636;
        _634 = _628;
        _636 = _629;
        float _631 = _564;
        int _638 = 0;
        SPIRV_CROSS_LOOP
        for (; _638 < 2; )
        {
            float _642 = _631 + _636;
            float _643 = 0.5 * _642;
            vec4 _656 = textureLod(texture1, ((pass_TEXCOORD1 + (_458 * _643)) - ((_514 * _643) * _643)) / vec2(surfaceDetail.y), _531);
            float _657 = _656.w;
            bool _662 = (_657 + ((_657 * (1.0 - _657)) * _627)) >= _643;
            _631 = _662 ? _631 : _643;
            _634 = _662 ? _657 : _634;
            _636 = _662 ? _643 : _636;
            _638++;
            continue;
        }
        vec2 _664 = pass_TEXCOORD1 + (_458 * _636);
        float _665 = min(_634, _636);
        int _667 = max((_538 / 5), 1);
        float _731;
        do
        {
            bool _674;
            if (_332 > 0.0199999995529651641845703125)
            {
                _674 = _665 > 0.980000019073486328125;
            }
            else
            {
                _674 = true;
            }
            if (_674)
            {
                _731 = 1.0;
                break;
            }
            vec3 _678 = _331 - (_327 * _332);
            vec3 _680 = _678 * (surfaceRaise.x / _332);
            float _681 = dot(_680, _430);
            float _683 = dot(_680, _431);
            vec2 _693 = (_290 * (((_441 * _681) - (_440 * _683)) / _445)) + (_291 * (((_439 * _683) - (_440 * _681)) / _445));
            float _699 = min(1.0 - _665, (0.5 * _332) / max(length(_678), 0.00999999977648258209228515625));
            float _701;
            _701 = 0.0;
            SPIRV_CROSS_LOOP
            for (int _704 = 1; _704 <= _667; )
            {
                float _711 = (_699 * float(_704)) / float(_667);
                float _712 = _665 + _711;
                _701 = max(_701, clamp((textureLod(texture1, ((_664 + (_693 * _711)) - ((_514 * _712) * _712)) / vec2(surfaceDetail.y), _531).w - _712) * 3.0, 0.0, 1.0));
                _704++;
                continue;
            }
            _731 = 1.0 - _701;
            break;
        } while(false);
        float _743 = min(((0.5 * (_665 + _636)) * _434) / (_342 * _328), 0.89999997615814208984375);
        float _744 = 0.5 * _743;
        _758 = mix(_426, _731 * mix(surfaceRaise.y, 1.10000002384185791015625, _665), _347);
        _759 = pass_TEXCOORD7 * _744;
        _760 = mix(_423, _665, _347);
        _761 = gl_FragCoord.z + (((_744 / (1.0 - _743)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _762 = _664 - ((_514 * _636) * _636);
        break;
    } while(false);
    vec2 _817;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _817 = _762;
            break;
        }
        vec2 _770 = floor(_762);
        vec4 _776 = vec4(_770, _770 + vec2(1.0));
        uvec4 _782 = uvec4(_776 - (floor(_776 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _787 = (_782.xzxz * uvec4(2654435761u)) + (_782.yyww * uvec4(2246822519u));
        uvec4 _790 = (_787 ^ (_787 >> uvec4(15u))) * uvec4(739982445u);
        uint _806 = (2u * ((((_790.x >> 31u) + ((_790.y >> 31u) << 1u)) + ((_790.z >> 31u) << 2u)) + ((_790.w >> 31u) << 3u))) & 31u;
        _817 = ((vec2(float((825968358u >> _806) & 3u), float((259139418u >> _806) & 3u)) + _762) - _770) * 0.25;
        break;
    } while(false);
    vec4 _821 = textureLod(texture0, _817, _324);
    vec3 _826 = textureLod(texture0, _817, 20.0).xyz;
    vec4 _846 = (vec4(max(_826 + ((_821.xyz - _826) * (1.0 + clamp((_308 - 1.5) * 0.25, 0.0, 1.0))), _826 * 0.300000011920928955078125), _821.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _847 = _846.xyz;
    vec3 _852 = _847 * ((_847 * ((_847 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _857 = normalize(pass_TEXCOORD6);
    float _859 = clamp(5.0 - _308, 0.0, 1.0);
    float _872;
    if ((surfaceMaps & 1) != 0)
    {
        _872 = surfaceNumbers.x * textureLod(texture1, _817, _324).x;
    }
    else
    {
        _872 = surfaceNumbers.x;
    }
    bool _878;
    if ((surfaceMaps & 4) != 0)
    {
        _878 = _859 > 0.0;
    }
    else
    {
        _878 = false;
    }
    float _888;
    if (_878)
    {
        _888 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _817, _324).x, _859);
    }
    else
    {
        _888 = surfaceNumbers.y;
    }
    float _898;
    if ((surfaceMaps & 8) != 0)
    {
        _898 = textureLod(texture4, _817, _324).x;
    }
    else
    {
        _898 = 1.0;
    }
    bool _908;
    if ((surfaceMaps & 2) != 0)
    {
        _908 = _859 > 0.0;
    }
    else
    {
        _908 = false;
    }
    vec3 _953;
    if (_908)
    {
        float _913 = surfaceNumbers.z * _859;
        vec3 _922 = ((textureLod(texture2, _817, _324).xyz * 2.0) - vec3(1.0)) * vec3(_913, _913, 1.0);
        vec3 _923 = dFdx(pass_TEXCOORD0);
        vec3 _925 = cross(dFdy(pass_TEXCOORD0), _327);
        vec3 _926 = cross(_327, _923);
        vec3 _929 = (_925 * _294) + (_926 * _298);
        vec3 _932 = (_925 * _297) + (_926 * _295);
        float _941 = inversesqrt(max(max(dot(_929, _929), dot(_932, _932)), 9.9999996826552253889678874634872e-21)) * ((dot(_923, _925) < 0.0) ? (-1.0) : 1.0);
        _953 = normalize((((_929 * _941) * _922.x) - ((_932 * _941) * _922.y)) + (_327 * _922.z));
    }
    else
    {
        _953 = _327;
    }
    float _954 = clamp(_888, 0.07999999821186065673828125, 1.0);
    vec3 _955 = dFdx(_953);
    vec3 _956 = dFdy(_953);
    float _961 = _954 * _954;
    float _967 = sqrt(sqrt(clamp((_961 * _961) + min(0.25 * (dot(_955, _955) + dot(_956, _956)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _969 = _852 * (1.0 - _872);
    vec3 _976 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _852, vec3(_872));
    float _979 = _967 * _967;
    float _980 = max(_979, 0.02999999932944774627685546875);
    vec3 _981 = _953 * _953;
    float _987 = _981.x;
    float _994 = _981.y;
    float _1002 = _981.z;
    vec3 _1005 = (((ambientCube[int(_953.x < 0.0)] * _987) + (ambientCube[(_953.y < 0.0) ? 3 : 2] * _994)) + (ambientCube[(_953.z < 0.0) ? 5 : 4] * _1002)).xyz;
    float _1053;
    vec3 _1054;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1014 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1019 = _327 * _327;
        vec3 _1047 = ((_1014 * _1014) * bakedRange) * clamp(_1005 / max((((ambientCube[int(_327.x < 0.0)] * _1019.x) + (ambientCube[(_327.y < 0.0) ? 3 : 2] * _1019.y)) + (ambientCube[(_327.z < 0.0) ? 5 : 4] * _1019.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1053 = clamp(dot(_1047, vec3(0.333000004291534423828125)) / max(dot(_1005, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1054 = _1047;
    }
    else
    {
        _1053 = 1.0;
        _1054 = _1005;
    }
    vec3 _1060 = reflect(-_857, _953);
    vec4 _1062 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _967) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1063 = _1062.x;
    vec2 _1073 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1063 * _1063, exp2((-9.27999973297119140625) * max(dot(_953, _857), 0.001000000047497451305389404296875))) * _1063) + _1062.y)) + _1062.zw;
    float _1084;
    _1084 = 0.0;
    float _1085;
    int _1087 = 0;
    for (;;)
    {
        bool _1097;
        if (_1087 < 16)
        {
            _1097 = _1087 < capsuleCount;
        }
        else
        {
            _1097 = false;
        }
        if (_1097)
        {
            vec3 _1102 = capsuleBodies[_1087].xyz - pass_TEXCOORD0;
            if (dot(_1102, _1102) > (capsuleBodies[_1087].w * capsuleBodies[_1087].w))
            {
                _1085 = _1084;
                int _1088 = _1087 + 1;
                _1084 = _1085;
                _1087 = _1088;
                continue;
            }
            int _1112 = int(capsuleParts[_1087].x);
            int _1115 = int(capsuleParts[_1087].y);
            float _1117;
            _1117 = _1084;
            float _1118;
            int _1120 = _1112;
            for (;;)
            {
                bool _1129;
                if (_1120 < (_1112 + _1115))
                {
                    _1129 = _1120 < 96;
                }
                else
                {
                    _1129 = false;
                }
                if (_1129)
                {
                    vec3 _1139 = ((capsuleFrom[_1120].xyz + capsuleTo[_1120].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1139, _1139) < (capsuleTo[_1120].w * capsuleTo[_1120].w))
                    {
                        vec3 _1148 = capsuleFrom[_1120].xyz - pass_TEXCOORD0;
                        vec3 _1149 = capsuleTo[_1120].xyz - pass_TEXCOORD0;
                        vec3 _1150 = _1149 - _1148;
                        float _1152 = max(dot(_1150, _1150), 9.9999999392252902907785028219223e-09);
                        float _1155 = (-dot(_1148, _1150)) / _1152;
                        vec3 _1158 = _1148 + (_1150 * clamp(_1155, 0.0, 1.0));
                        float _1160 = max(length(_1158), capsuleFrom[_1120].w);
                        float _1165 = inversesqrt(_1152);
                        vec3 _1166 = _1150 * _1165;
                        float _1168 = max(length(_1148), capsuleFrom[_1120].w);
                        float _1170 = max(length(_1149), capsuleFrom[_1120].w);
                        float _1196 = capsuleTo[_1120].w - ((0.5 * _1152) * _1165);
                        _1118 = _1117 + ((clamp((((dot(_953, _1148) / _1168) + (dot(_953, _1149) / _1170)) + ((2.0 * dot(_953, _1158)) / _1160)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1160) * _1160) / max(_1196 * _1196, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1120].w * capsuleFrom[_1120].w) / (_1160 * _1160)) + (((0.6366198062896728515625 * capsuleFrom[_1120].w) / max(length(_1148 + (_1150 * _1155)), capsuleFrom[_1120].w)) * abs((dot(_1149, _1166) / _1170) - (dot(_1148, _1166) / _1168)))));
                    }
                    else
                    {
                        _1118 = _1117;
                    }
                    _1117 = _1118;
                    _1120++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1085 = _1117;
            int _1088 = _1087 + 1;
            _1084 = _1085;
            _1087 = _1088;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1210 = (_898 * mix(surfaceRaise.y, 1.0, _760)) * exp(-_1084);
    vec3 _1409;
    do
    {
        vec3 _1356;
        bool _1357;
        int _1215 = 0;
        for (;;)
        {
            bool _1226;
            if (_1215 < 4)
            {
                _1226 = _1215 < roomCount;
            }
            else
            {
                _1226 = false;
            }
            if (_1226)
            {
                bool _1242;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1215].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1242 = all(lessThan(pass_TEXCOORD0, roomHigh[_1215].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1242 = false;
                }
                if (_1242)
                {
                    float _1249 = _1060.x;
                    float _1256;
                    if (_1249 < 0.0)
                    {
                        _1256 = min(_1249, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1256 = max(_1249, 9.9999997473787516355514526367188e-06);
                    }
                    float _1257 = _1060.y;
                    float _1264;
                    if (_1257 < 0.0)
                    {
                        _1264 = min(_1257, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1264 = max(_1257, 9.9999997473787516355514526367188e-06);
                    }
                    float _1265 = _1060.z;
                    float _1272;
                    if (_1265 < 0.0)
                    {
                        _1272 = min(_1265, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1272 = max(_1265, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1273 = vec3(_1256, _1264, _1272);
                    vec3 _1281 = max((roomLow[_1215].xyz - pass_TEXCOORD0) / _1273, (roomHigh[_1215].xyz - pass_TEXCOORD0) / _1273);
                    vec3 _1294 = normalize((pass_TEXCOORD0 + (_1273 * max(min(_1281.x, min(_1281.y, _1281.z)), 0.0))) - roomPlace[_1215].xyz);
                    float _1298 = exp2(-floor((clamp((_967 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1304 = reflectionSize * _1298;
                    vec3 _1314 = _1294 / vec3((abs(_1294.x) + abs(_1294.y)) + abs(_1294.z));
                    vec2 _1332;
                    if (_1314.y >= 0.0)
                    {
                        _1332 = _1314.xz;
                    }
                    else
                    {
                        _1332 = (vec2(1.0) - abs(_1314.zx)) * vec2((_1314.x < 0.0) ? (-1.0) : 1.0, (_1314.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1356 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1298), float(_1215)) + ((((((_1332 * 0.5) + vec2(0.5)) * (_1304 - 2.0)) + vec2(1.0)) / vec2(_1304)) * _1298)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1053, clamp(_967 * 2.0, 0.0, 1.0));
                    _1357 = true;
                    break;
                }
                _1215++;
                continue;
            }
            else
            {
                _1356 = _271;
                _1357 = false;
                break;
            }
        }
        if (_1357)
        {
            _1409 = _1356;
            break;
        }
        vec3 _1407;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1366 = _1060 * _1060;
                _1407 = (((ambientCube[int(_1060.x < 0.0)] * _1366.x) + (ambientCube[(_1060.y < 0.0) ? 3 : 2] * _1366.y)) + (ambientCube[(_1060.z < 0.0) ? 5 : 4] * _1366.z)).xyz;
                break;
            }
            float _1395 = _1060.y;
            _1407 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1395, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _979, 0.0199999995529651641845703125 + _979, _1395)));
            break;
        } while(false);
        _1409 = _1407 * _1053;
        break;
    } while(false);
    vec3 _1412 = (((_1054 * (1.0 + surfaceMoreSky)) * _969) + (_1409 * ((_976 * _1073.x) + vec3(_1073.y * clamp(50.0 * _976.y, 0.0, 1.0))))) * _1210;
    vec3 _1444;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1418 = -_953;
        _1444 = _1412 + ((((((ambientCube[int(_1418.x < 0.0)] * _987) + (ambientCube[(_1418.y < 0.0) ? 3 : 2] * _994)) + (ambientCube[(_1418.z < 0.0) ? 5 : 4] * _1002)).xyz * surfaceGlow.w) * _969) * _1210);
    }
    else
    {
        _1444 = _1412;
    }
    vec3 _1936;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1459;
        int _1464;
        float _1690;
        do
        {
            _1459 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1460 = dFdx(_1459);
            vec3 _1461 = dFdy(_1459);
            vec3 _1462 = _1459 + _759;
            _1464 = shadowsEnabled;
            if (_1464 == 0)
            {
                _1690 = 0.0;
                break;
            }
            if (_332 <= 0.0)
            {
                _1690 = 1.0;
                break;
            }
            float _1471 = _1462.z;
            if (_1471 > 1.0)
            {
                _1690 = 0.0;
                break;
            }
            float _1478 = 1.0 - (32.0 * shadowTexel);
            vec2 _1482 = _1462.xy - vec2(0.5);
            vec2 _1487 = abs((_1482 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1491 = max(_1487.x, _1487.y) * 2.0;
            bool _1498;
            if (_1491 >= _1478)
            {
                _1498 = shadowCount > 1;
            }
            else
            {
                _1498 = false;
            }
            int _1499 = int(_1498);
            bool _1500 = false;
            bool _1501 = true;
            float _1517;
            if (!_1498)
            {
                _1517 = _1491;
            }
            else
            {
                vec2 _1512 = abs((_1482 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1517 = max(_1512.x, _1512.y) * 2.0;
            }
            if (_1517 >= _1478)
            {
                _1690 = 0.0;
                break;
            }
            float _1526 = _1460.x;
            float _1527 = _1461.y;
            float _1529 = _1460.y;
            float _1530 = _1461.x;
            float _1533 = _1460.z;
            float _1535 = _1461.z;
            vec3 _1565 = vec3(_1460.xy * shadowAreas[_1499].x, _1533);
            vec3 _1570 = vec3(_1461.xy * shadowAreas[_1499].x, _1535);
            int _1573 = 0;
            int _1574 = 0;
            float _1580 = shadowTexel * 0.75;
            float _1581 = _1471 - ((shadowTexelDepth / shadowAreas[_1499].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_332 * _332, 1.0)) / _332, ((length(vec2((_1533 * _1527) - (_1529 * _1535), (_1526 * _1535) - (_1533 * _1530))) / max(abs((_1526 * _1527) - (_1529 * _1530)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1587 = abs(_1565.xy) + abs(_1570.xy);
            float _1591 = max(max(_1587.x, _1587.y), 1.0000000116860974230803549289703e-07);
            float _1594 = min(1.0, (10.0 * shadowTexel) / _1591);
            float _1595 = 0.560000002384185791015625 * _1594;
            vec3 _1596 = _1565 * _1595;
            float _1597 = 0.189999997615814208984375 * _1594;
            vec3 _1598 = _1565 * _1597;
            vec3 _1599 = _1570 * _1595;
            vec3 _1600 = _1570 * _1597;
            float _1602 = shadowTexel * (-0.75);
            vec3 _1604 = (_1598 + _1599) + vec3(_1602, _1602, 0.0);
            vec2 _1608 = vec2(float(_1499 - 2 * (_1499 / 2)), 0.0) + vec3(((_1482 * shadowAreas[_1499].x) + vec2(0.5)) + shadowAreas[_1499].yz, _1581).xy;
            vec3 _1621 = (_1596 - _1600) + vec3(_1580, _1602, 0.0);
            vec3 _1635 = (_1600 - _1596) + vec3(_1602, _1580, 0.0);
            vec3 _1649 = (vec3(_1580, _1580, 0.0) - _1598) - _1599;
            float _1662 = 2.5 * shadowTexel;
            float _1673 = clamp(((((((textureLod(shadowMap, vec3((_1608 + _1604.xy) * shadowSpace, _1581 + min(_1604.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1608 + _1621.xy) * shadowSpace, _1581 + min(_1621.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1608 + _1635.xy) * shadowSpace, _1581 + min(_1635.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1608 + _1649.xy) * shadowSpace, _1581 + min(_1649.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1662 / clamp(1.5 * _1591, shadowTexel * 0.3125, _1662), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1674 = 2;
            int _1675 = 1;
            float _1689;
            if ((_1498 ? 2 : 1) < shadowCount)
            {
                _1689 = 1.0 - _1673;
            }
            else
            {
                _1689 = (1.0 - _1673) * clamp((_1478 - _1517) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1690 = _1689;
            break;
        } while(false);
        float _1691 = 1.0 - _1690;
        bool _1698;
        if (_1464 != 0)
        {
            _1698 = shadowCount == 0;
        }
        else
        {
            _1698 = true;
        }
        bool _1704;
        if (!_1698)
        {
            _1704 = _1459.z > 1.0;
        }
        else
        {
            _1704 = true;
        }
        bool _1729;
        if (!_1704)
        {
            int _1710 = shadowCount - 1;
            vec2 _1719 = abs(((_1459.xy - vec2(0.5)) * shadowAreas[_1710].x) + shadowAreas[_1710].yz);
            _1729 = (max(_1719.x, _1719.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1729 = true;
        }
        float _1853;
        if (_1729)
        {
            float _1735 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1737;
            _1737 = 1.0;
            float _1738;
            int _1740 = 0;
            for (;;)
            {
                bool _1750;
                if (_1740 < 16)
                {
                    _1750 = _1740 < capsuleCount;
                }
                else
                {
                    _1750 = false;
                }
                if (_1750)
                {
                    vec3 _1755 = capsuleBodies[_1740].xyz - pass_TEXCOORD0;
                    vec3 _1759 = _1755 - (_331 * clamp(dot(_1755, _331), 0.0, 10000.0));
                    if (dot(_1759, _1759) > (capsuleParts[_1740].z * capsuleParts[_1740].z))
                    {
                        _1738 = _1737;
                        int _1741 = _1740 + 1;
                        _1737 = _1738;
                        _1740 = _1741;
                        continue;
                    }
                    int _1769 = int(capsuleParts[_1740].x);
                    int _1772 = int(capsuleParts[_1740].y);
                    float _1774;
                    _1774 = _1737;
                    float _1775;
                    int _1777 = _1769;
                    for (;;)
                    {
                        bool _1786;
                        if (_1777 < (_1769 + _1772))
                        {
                            _1786 = _1777 < 96;
                        }
                        else
                        {
                            _1786 = false;
                        }
                        if (_1786)
                        {
                            float _1851;
                            do
                            {
                                vec3 _1794 = capsuleFrom[_1777].xyz - pass_TEXCOORD0;
                                vec3 _1798 = capsuleTo[_1777].xyz - capsuleFrom[_1777].xyz;
                                float _1800 = max(dot(_1798, _1798), 9.9999999392252902907785028219223e-09);
                                float _1801 = dot(_331, _1798);
                                float _1803 = dot(_1798, _1794);
                                float _1805 = _1800 - (_1801 * _1801);
                                vec3 _1810 = _1794 + (_1798 * clamp((-_1803) / _1800, 0.0, 1.0));
                                if (dot(_1810, _1810) < ((2.25 * capsuleFrom[_1777].w) * capsuleFrom[_1777].w))
                                {
                                    _1851 = 1.0;
                                    break;
                                }
                                float _1826;
                                if (_1805 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1826 = clamp(((dot(_331, _1794) * _1800) - (_1801 * _1803)) / _1805, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1826 = 0.0;
                                }
                                vec3 _1832 = _1794 + (_1798 * clamp(((_1801 * _1826) - _1803) / _1800, 0.0, 1.0));
                                float _1834 = clamp(dot(_331, _1832), 0.0, 10000.0);
                                float _1835 = max(_1834, capsuleFrom[_1777].w);
                                float _1839 = length(_1832 - (_331 * _1834)) / _1835;
                                float _1840 = capsuleFrom[_1777].w / _1835;
                                _1851 = 1.0 - clamp((min(_1839 + _1840, _1735) - max(_1839 - _1840, -_1735)) / (2.0 * _1735), 0.0, 1.0);
                                break;
                            } while(false);
                            _1775 = _1774 * _1851;
                            _1774 = _1775;
                            _1777++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1738 = _1774;
                    int _1741 = _1740 + 1;
                    _1737 = _1738;
                    _1740 = _1741;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1853 = _1691 * _1737;
        }
        else
        {
            _1853 = _1691;
        }
        float _1855 = dot(_953, _331);
        vec3 _1858 = normalize(_331 + _857);
        vec3 _1859 = cross(_953, _1858);
        float _1861 = clamp(dot(_331, _1858), 0.0, 1.0);
        float _1864 = clamp(dot(_953, _1858), 0.0, 1.0) * _980;
        float _1868 = _980 / (dot(_1859, _1859) + (_1864 * _1864));
        float _1932;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1932 = 1.0;
                break;
            }
            vec2 _1909 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1911 = abs(_1909 - vec2(0.5));
            _1932 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1909, 0.0).x, clamp((0.5 - max(_1911.x, _1911.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1936 = _1444 + ((((sunColor * clamp(_1855, 0.0, 1.0)) * (_969 + (_976 * min((_1868 * _1868) / (max(_1861 * _1861, 0.100000001490116119384765625) * ((_980 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _969) * (surfaceGlow.w * clamp(-_1855, 0.0, 1.0)))) * ((_1853 * _758) * _1932));
    }
    else
    {
        _1936 = _1444;
    }
    vec3 _1938;
    _1938 = _1936;
    vec3 _1939;
    int _1941 = 0;
    for (;;)
    {
        bool _1951;
        if (_1941 < 32)
        {
            _1951 = _1941 < lightCount;
        }
        else
        {
            _1951 = false;
        }
        if (_1951)
        {
            vec3 _1956 = lightPlace[_1941].xyz - pass_TEXCOORD0;
            float _1957 = dot(_1956, _1956);
            float _1960 = lightPlace[_1941].w * lightPlace[_1941].w;
            if (_1957 < _1960)
            {
                int _1972 = int(lightColor[_1941].w) & 3;
                vec3 _1985;
                if (_1972 >= 2)
                {
                    _1985 = _1956 + (lightSide[_1941].xyz * clamp((-dot(_1956, lightSide[_1941].xyz)) / max(dot(lightSide[_1941].xyz, lightSide[_1941].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1985 = _1956;
                }
                float _1986 = dot(_1985, _1985);
                vec3 _1989 = _1985 * inversesqrt(max(_1986, 9.9999999747524270787835121154785e-07));
                float _1990 = _1957 / _1960;
                float _1993 = clamp(1.0 - (_1990 * _1990), 0.0, 1.0);
                float _1999 = (_1993 * _1993) / max(_1986, max(lightAim[_1941].w * lightAim[_1941].w, 0.00999999977648258209228515625));
                float _2023;
                if (_1972 == 1)
                {
                    float _2011 = clamp((dot(-_1989, lightAim[_1941].xyz) - lightSide[_1941].x) * lightSide[_1941].y, 0.0, 1.0);
                    _2023 = _1999 * (_2011 * _2011);
                }
                else
                {
                    float _2022;
                    if (_1972 == 2)
                    {
                        _2022 = _1999 * clamp(-dot(_1989, lightAim[_1941].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2022 = _1999;
                    }
                    _2023 = _2022;
                }
                bvec3 _2032 = bvec3((int(lightColor[_1941].w) & 64) != 0);
                vec3 _2037 = normalize(_1989 + _857);
                vec3 _2038 = cross(_953, _2037);
                float _2040 = clamp(dot(_1989, _2037), 0.0, 1.0);
                float _2043 = clamp(dot(_953, _2037), 0.0, 1.0) * _980;
                float _2047 = _980 / (dot(_2038, _2038) + (_2043 * _2043));
                vec3 _2059 = (min(lightColor[_1941].xyz * _2023, vec3(1000.0)) * clamp(dot(_953, _1989), 0.0, 1.0)) * (vec3(_2032.x ? vec3(0.0).x : _969.x, _2032.y ? vec3(0.0).y : _969.y, _2032.z ? vec3(0.0).z : _969.z) + (_976 * min((_2047 * _2047) / (max(_2040 * _2040, 0.100000001490116119384765625) * ((_980 * 4.0) + 2.0)), 64.0)));
                bool _2065;
                if (lightColor[_1941].w >= 128.0)
                {
                    _2065 = any(greaterThan(_2059, vec3(0.0)));
                }
                else
                {
                    _2065 = false;
                }
                vec3 _2194;
                if (_2065)
                {
                    float _2069 = max(length(_1956), 0.001000000047497451305389404296875);
                    vec3 _2071 = _1956 / vec3(_2069);
                    float _2076 = max(max(lightAim[_1941].w, 0.0199999995529651641845703125) / _2069, 0.00200000009499490261077880859375);
                    float _2078;
                    _2078 = 1.0;
                    float _2079;
                    int _2081 = 0;
                    for (;;)
                    {
                        bool _2091;
                        if (_2081 < 16)
                        {
                            _2091 = _2081 < capsuleCount;
                        }
                        else
                        {
                            _2091 = false;
                        }
                        if (_2091)
                        {
                            vec3 _2096 = capsuleBodies[_2081].xyz - pass_TEXCOORD0;
                            vec3 _2100 = _2096 - (_2071 * clamp(dot(_2096, _2071), 0.0, _2069));
                            if (dot(_2100, _2100) > (capsuleParts[_2081].z * capsuleParts[_2081].z))
                            {
                                _2079 = _2078;
                                int _2082 = _2081 + 1;
                                _2078 = _2079;
                                _2081 = _2082;
                                continue;
                            }
                            int _2110 = int(capsuleParts[_2081].x);
                            int _2113 = int(capsuleParts[_2081].y);
                            float _2115;
                            _2115 = _2078;
                            float _2116;
                            int _2118 = _2110;
                            for (;;)
                            {
                                bool _2127;
                                if (_2118 < (_2110 + _2113))
                                {
                                    _2127 = _2118 < 96;
                                }
                                else
                                {
                                    _2127 = false;
                                }
                                if (_2127)
                                {
                                    float _2192;
                                    do
                                    {
                                        vec3 _2135 = capsuleFrom[_2118].xyz - pass_TEXCOORD0;
                                        vec3 _2139 = capsuleTo[_2118].xyz - capsuleFrom[_2118].xyz;
                                        float _2141 = max(dot(_2139, _2139), 9.9999999392252902907785028219223e-09);
                                        float _2142 = dot(_2071, _2139);
                                        float _2144 = dot(_2139, _2135);
                                        float _2146 = _2141 - (_2142 * _2142);
                                        vec3 _2151 = _2135 + (_2139 * clamp((-_2144) / _2141, 0.0, 1.0));
                                        if (dot(_2151, _2151) < ((2.25 * capsuleFrom[_2118].w) * capsuleFrom[_2118].w))
                                        {
                                            _2192 = 1.0;
                                            break;
                                        }
                                        float _2167;
                                        if (_2146 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2167 = clamp(((dot(_2071, _2135) * _2141) - (_2142 * _2144)) / _2146, 0.0, _2069);
                                        }
                                        else
                                        {
                                            _2167 = 0.0;
                                        }
                                        vec3 _2173 = _2135 + (_2139 * clamp(((_2142 * _2167) - _2144) / _2141, 0.0, 1.0));
                                        float _2175 = clamp(dot(_2071, _2173), 0.0, _2069);
                                        float _2176 = max(_2175, capsuleFrom[_2118].w);
                                        float _2180 = length(_2173 - (_2071 * _2175)) / _2176;
                                        float _2181 = capsuleFrom[_2118].w / _2176;
                                        _2192 = 1.0 - clamp((min(_2180 + _2181, _2076) - max(_2180 - _2181, -_2076)) / (2.0 * _2076), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2116 = _2115 * _2192;
                                    _2115 = _2116;
                                    _2118++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2079 = _2115;
                            int _2082 = _2081 + 1;
                            _2078 = _2079;
                            _2081 = _2082;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2194 = _2059 * _2078;
                }
                else
                {
                    _2194 = _2059;
                }
                _1939 = _1938 + _2194;
            }
            else
            {
                _1939 = _1938;
            }
            _1938 = _1939;
            _1941++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2214;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2207 = textureLod(texture5, _817, _324).xyz;
        _2214 = surfaceGlow.xyz * (_2207 * ((_2207 * ((_2207 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2214 = surfaceGlow.xyz;
    }
    vec3 _2218 = (_1938 + _2214) * exposure;
    vec3 _2293;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2293 = _2218;
            break;
        }
        vec3 _2228 = pass_TEXCOORD0 - viewPos;
        float _2230 = max(length(_2228), 0.001000000047497451305389404296875);
        float _2232 = dot(_2228, _330) / _2230;
        float _2235 = airAhead * airAhead;
        float _2241 = inversesqrt(max((1.0 + _2235) - ((2.0 * airAhead) * _2232), 9.9999997473787516355514526367188e-05));
        float _2270 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2273 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2274 = _2273 - _2270;
        float _2288;
        if (abs(_2274) > 0.001000000047497451305389404296875)
        {
            _2288 = (exp(-_2270) - exp(-_2273)) / _2274;
        }
        else
        {
            _2288 = exp(-_2270);
        }
        _2293 = mix(((airEven * (1.0 + (_2232 * _2232))) + (airForward * ((((1.0 - _2235) * _2241) * _2241) * _2241))) + airAround, _2218, exp((-airHides) * (_2230 * _2288)));
        break;
    } while(false);
    vec3 _2331;
    if (isUnbounded != 0)
    {
        _2331 = _2293;
    }
    else
    {
        vec3 _2330;
        do
        {
            float _2306 = max(_2293.x, max(_2293.y, _2293.z));
            if (_2306 < 0.7599999904632568359375)
            {
                _2330 = _2293;
                break;
            }
            float _2312 = 1.0 - (0.0576000027358531951904296875 / (_2306 + (-0.519999980926513671875)));
            _2330 = mix(mix(vec3(_2312), (_2293 * _2312) / vec3(_2306), vec3(1.0 / ((0.1500000059604644775390625 * (_2306 - _2312)) + 1.0))), mix(_2293, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2293, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2293)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2331 = _2330;
    }
    bool _2336;
    vec3 _2354;
    do
    {
        _2336 = mistAhead.w <= 0.0;
        if (_2336)
        {
            _2354 = viewPos;
            break;
        }
        vec3 _2341 = pass_TEXCOORD0 - mistEye;
        _2354 = mistEye + (_2341 * min(1.0 / max(dot(_2341, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2426;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2426 = _2331;
            break;
        }
        vec3 _2362 = pass_TEXCOORD0 - _2354;
        float _2367 = sqrt(dot(_2362, _2362) * dot(_330.xz, _330.xz));
        float _2376;
        if (_2367 > 9.9999997473787516355514526367188e-05)
        {
            _2376 = clamp(dot(_2362.xz, _330.xz) / _2367, 0.0, 1.0);
        }
        else
        {
            _2376 = 0.0;
        }
        float _2403 = max((_2354.y - fogFloor) * fogThinning, -4.0);
        float _2406 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2407 = _2406 - _2403;
        float _2421;
        if (abs(_2407) > 0.001000000047497451305389404296875)
        {
            _2421 = (exp(-_2403) - exp(-_2406)) / _2407;
        }
        else
        {
            _2421 = exp(-_2403);
        }
        _2426 = mix(mix(fogColor, fogSunColor, vec3(_2376)) + (fogGlow * pow(clamp(dot(normalize(_2362), _330), 0.0, 1.0), 12.0)), _2331, vec3(exp(((-fogThickness) * length(_2362)) * _2421)));
        break;
    } while(false);
    vec3 _2560;
    do
    {
        if (_2336)
        {
            _2560 = _2426;
            break;
        }
        vec3 _2433 = pass_TEXCOORD0 - mistEye;
        float _2437 = dot(_2433, mistAhead.xyz);
        vec2 _2451 = vec2(0.5) + ((vec2(dot(_2433, mistAcross.xyz), dot(_2433, mistUpward.xyz)) * 0.5) / vec2(max(_2437, 9.9999997473787516355514526367188e-05)));
        float _2459 = sqrt(clamp(_2437 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2462 = floor(_2459 + (-0.5));
        float _2463 = (_2459 - 1.0) - _2462;
        float _2464 = _2462 - 1.0;
        vec4 _2489;
        do
        {
            if (_2464 < 0.0)
            {
                _2489 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2479 = mistTile.xy * 0.5;
            _2489 = textureLod(mistMap, (vec2(_2464 - mistTile.z * trunc(_2464 / mistTile.z), floor(_2464 / mistTile.z)) + clamp(_2451, _2479, vec2(1.0) - _2479)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2490 = 0.5 - _2463;
        float _2496 = min(_2462 + 1.0, mistUpward.w - 1.0);
        vec4 _2521;
        do
        {
            if (_2496 < 0.0)
            {
                _2521 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2511 = mistTile.xy * 0.5;
            _2521 = textureLod(mistMap, (vec2(_2496 - mistTile.z * trunc(_2496 / mistTile.z), floor(_2496 / mistTile.z)) + clamp(_2451, _2511, vec2(1.0) - _2511)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2522 = 0.5 + _2463;
        vec4 _2550;
        do
        {
            if (_2462 < 0.0)
            {
                _2550 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2540 = mistTile.xy * 0.5;
            _2550 = textureLod(mistMap, (vec2(_2462 - mistTile.z * trunc(_2462 / mistTile.z), floor(_2462 / mistTile.z)) + clamp(_2451, _2540, vec2(1.0) - _2540)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2555 = ((_2489 * ((0.5 * _2490) * _2490)) + (_2550 * (0.75 - (_2463 * _2463)))) + (_2521 * ((0.5 * _2522) * _2522));
        _2560 = (_2426 * _2555.w) + _2555.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2560, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _846.w);
    gl_FragDepth = _761;
}
