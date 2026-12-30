// Made from lit_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. caa4e46c65cd9e73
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
uniform vec4 surfaceWet;
uniform float surfaceWetness;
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
uniform vec4 waterLightPlace;
uniform vec3 waterTakes;
uniform float waterPattern;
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
uniform sampler2D nookMap;
uniform sampler2D waterLightMap;
uniform sampler2D waterPatternMap;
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
in vec3 pass_TEXCOORD6;
in vec3 pass_TEXCOORD7;
in vec2 pass_TEXCOORD8;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _392;
    vec3 _395;
    vec3 _396;
    float _397;
    vec2 _355 = dFdx(pass_TEXCOORD1);
    vec2 _356 = dFdy(pass_TEXCOORD1);
    float _359 = _355.x;
    float _360 = _356.y;
    float _362 = _355.y;
    float _363 = _356.x;
    float _368 = max(sqrt(abs((_359 * _360) - (_362 * _363))), 9.9999999392252902907785028219223e-09);
    float _373 = max(log2(_368 * surfaceRaise.w), 0.0);
    vec2 _380 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_368 * 1.5)))));
    float _385 = fract(52.98291778564453125 * fract(dot(_380 - vec2(4096.0) * trunc(_380 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _389 = floor(max(_373 - 0.5, 0.0) + _385);
    float _823;
    vec3 _824;
    float _825;
    float _826;
    vec2 _827;
    do
    {
        _392 = normalize(pass_TEXCOORD3);
        float _393 = length(pass_TEXCOORD6);
        _395 = sunDirection;
        _396 = normalize(_395);
        _397 = dot(_396, _392);
        float _403 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _393);
        vec3 _405 = pass_TEXCOORD6 / vec3(_393);
        float _406 = dot(_405, _392);
        float _407 = max(_406, 0.119999997317790985107421875);
        float _412 = _403 * mix(1.0, 0.4000000059604644775390625, smoothstep(3.0, 12.0, _393 / sqrt(_407)));
        float _483;
        SPIRV_CROSS_BRANCH
        if (_412 < 1.0)
        {
            vec2 _472;
            do
            {
                if (surfaceDetail.y <= 1.0)
                {
                    _472 = pass_TEXCOORD1;
                    break;
                }
                vec2 _425 = floor(pass_TEXCOORD1);
                vec4 _431 = vec4(_425, _425 + vec2(1.0));
                uvec4 _437 = uvec4(_431 - (floor(_431 / vec4(surfaceDetail.y)) * surfaceDetail.y));
                uvec4 _442 = (_437.xzxz * uvec4(2654435761u)) + (_437.yyww * uvec4(2246822519u));
                uvec4 _445 = (_442 ^ (_442 >> uvec4(15u))) * uvec4(739982445u);
                uint _461 = (2u * ((((_445.x >> 31u) + ((_445.y >> 31u) << 1u)) + ((_445.z >> 31u) << 2u)) + ((_445.w >> 31u) << 3u))) & 31u;
                _472 = ((vec2(float((825968358u >> _461) & 3u), float((259139418u >> _461) & 3u)) + pass_TEXCOORD1) - _425) * 0.25;
                break;
            } while(false);
            _483 = textureLod(texture2, _472, _389).w / max(textureLod(texture2, pass_TEXCOORD1, 20.0).w, 0.0500000007450580596923828125);
        }
        else
        {
            _483 = 1.0;
        }
        float _487 = clamp(1.0 + (1.5 * (_483 - 1.0)), 0.300000011920928955078125, 1.7000000476837158203125);
        float _488 = 1.39999997615814208984375 * _487;
        float _491 = (1.39999997615814208984375 * mix(0.75, 1.10000002384185791015625, clamp(_397, 0.0, 1.0))) * _487;
        if (_403 <= 0.0)
        {
            _823 = _491;
            _824 = vec3(0.0);
            _825 = _488;
            _826 = gl_FragCoord.z;
            _827 = pass_TEXCOORD1;
            break;
        }
        vec3 _495 = dFdx(pass_TEXCOORD0);
        vec3 _496 = dFdy(pass_TEXCOORD0);
        float _499 = surfaceRaise.x * _403;
        vec3 _503 = (_405 - (_392 * _406)) * (_499 / _407);
        float _504 = dot(_495, _495);
        float _505 = dot(_495, _496);
        float _506 = dot(_496, _496);
        float _510 = max((_504 * _506) - (_505 * _505), 1.0000000031710768509710513471353e-30);
        float _511 = dot(_503, _495);
        float _513 = dot(_503, _496);
        vec2 _523 = (_355 * (((_506 * _511) - (_505 * _513)) / _510)) + (_356 * (((_504 * _513) - (_505 * _511)) / _510));
        vec2 _530 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _535 = dot(_530, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _540 = dot(vec2(-_530.y, _530.x), pass_TEXCOORD0.xz);
        vec3 _562 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _535) + (0.100000001490116119384765625 * _540))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _535) - (0.23000000417232513427734375 * _540)) + 1.7000000476837158203125)))));
        vec3 _565 = _562 - (_392 * dot(_562, _392));
        float _566 = dot(_565, _495);
        float _568 = dot(_565, _496);
        vec2 _579 = ((_355 * (((_506 * _566) - (_505 * _568)) / _510)) + (_356 * (((_504 * _568) - (_505 * _566)) / _510))) * _403;
        float _596 = floor(max((0.5 * (max(log2(max(min(length(_355), length(_356)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _373)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _385);
        int _603 = int(max(surfaceBend.w * clamp(2.0 / _393, 0.0, 1.0), 3.0));
        float _608 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _392)) / max(_499, 9.9999997473787516355514526367188e-06), 1.0);
        float _609 = length(_523);
        float _615 = 24.0 / max((_609 + (2.0 * length(_579))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _619 = ((_609 * surfaceDetail.w) / exp2(_596)) * 1.39999997615814208984375;
        float _624 = 0.5 * float((_603 - 1) * (_603 + 2));
        float _629;
        _629 = _608;
        float _627;
        float _631;
        int _633;
        float _635;
        float _692;
        float _693;
        float _694;
        float _626 = _624;
        float _630 = _608;
        int _632 = 0;
        float _634 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_632 < _603)
            {
                vec4 _651 = textureLod(texture1, ((pass_TEXCOORD1 + (_523 * _630)) - ((_579 * _630) * _630)) / vec2(surfaceDetail.y), _596);
                _635 = clamp(sqrt((_629 - _630) * _619) - 1.0, 0.0, 1.0);
                if ((_651.w + ((_651.w * (1.0 - _651.w)) * _635)) >= _630)
                {
                    _692 = _635;
                    _693 = _651.w;
                    _694 = _630;
                    break;
                }
                vec3 _669 = min(max(vec3(_630) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _651.xyz * _615);
                _633 = _632 + 1;
                float _688;
                if (_633 < _603)
                {
                    _688 = max(_630 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_632 + 2) * (0.5 + _385)) / _626, 1.0);
                }
                else
                {
                    _688 = _630;
                }
                _631 = _630 - max(max(_669.x, max(_669.y, _669.z)), _688);
                _627 = _626 - float(_632 + 2);
                _626 = _627;
                _629 = _630;
                _630 = _631;
                _632 = _633;
                _634 = _635;
                continue;
            }
            else
            {
                _692 = _634;
                _693 = 0.0;
                _694 = 0.0;
                break;
            }
        }
        float _699;
        float _701;
        _699 = _693;
        _701 = _694;
        float _696 = _629;
        int _703 = 0;
        SPIRV_CROSS_LOOP
        for (; _703 < 2; )
        {
            float _707 = _696 + _701;
            float _708 = 0.5 * _707;
            vec4 _721 = textureLod(texture1, ((pass_TEXCOORD1 + (_523 * _708)) - ((_579 * _708) * _708)) / vec2(surfaceDetail.y), _596);
            float _722 = _721.w;
            bool _727 = (_722 + ((_722 * (1.0 - _722)) * _692)) >= _708;
            _696 = _727 ? _696 : _708;
            _699 = _727 ? _722 : _699;
            _701 = _727 ? _708 : _701;
            _703++;
            continue;
        }
        vec2 _729 = pass_TEXCOORD1 + (_523 * _701);
        float _730 = min(_699, _701);
        int _732 = max((_603 / 5), 1);
        float _796;
        do
        {
            bool _739;
            if (_397 > 0.0199999995529651641845703125)
            {
                _739 = _730 > 0.980000019073486328125;
            }
            else
            {
                _739 = true;
            }
            if (_739)
            {
                _796 = 1.0;
                break;
            }
            vec3 _743 = _396 - (_392 * _397);
            vec3 _745 = _743 * (surfaceRaise.x / _397);
            float _746 = dot(_745, _495);
            float _748 = dot(_745, _496);
            vec2 _758 = (_355 * (((_506 * _746) - (_505 * _748)) / _510)) + (_356 * (((_504 * _748) - (_505 * _746)) / _510));
            float _764 = min(1.0 - _730, (0.5 * _397) / max(length(_743), 0.00999999977648258209228515625));
            float _766;
            _766 = 0.0;
            SPIRV_CROSS_LOOP
            for (int _769 = 1; _769 <= _732; )
            {
                float _776 = (_764 * float(_769)) / float(_732);
                float _777 = _730 + _776;
                _766 = max(_766, clamp((textureLod(texture1, ((_729 + (_758 * _776)) - ((_579 * _777) * _777)) / vec2(surfaceDetail.y), _596).w - _777) * 3.0, 0.0, 1.0));
                _769++;
                continue;
            }
            _796 = 1.0 - _766;
            break;
        } while(false);
        float _808 = min(((0.5 * (_730 + _701)) * _499) / (_407 * _393), 0.89999997615814208984375);
        float _809 = 0.5 * _808;
        _823 = mix(_491, _796 * mix(surfaceRaise.y, 1.10000002384185791015625, _730), _412);
        _824 = pass_TEXCOORD7 * _809;
        _825 = mix(_488, _730, _412);
        _826 = gl_FragCoord.z + (((_809 / (1.0 - _808)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _827 = _729 - ((_579 * _701) * _701);
        break;
    } while(false);
    vec2 _882;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _882 = _827;
            break;
        }
        vec2 _835 = floor(_827);
        vec4 _841 = vec4(_835, _835 + vec2(1.0));
        uvec4 _847 = uvec4(_841 - (floor(_841 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _852 = (_847.xzxz * uvec4(2654435761u)) + (_847.yyww * uvec4(2246822519u));
        uvec4 _855 = (_852 ^ (_852 >> uvec4(15u))) * uvec4(739982445u);
        uint _871 = (2u * ((((_855.x >> 31u) + ((_855.y >> 31u) << 1u)) + ((_855.z >> 31u) << 2u)) + ((_855.w >> 31u) << 3u))) & 31u;
        _882 = ((vec2(float((825968358u >> _871) & 3u), float((259139418u >> _871) & 3u)) + _827) - _835) * 0.25;
        break;
    } while(false);
    vec4 _886 = textureLod(texture0, _882, _389);
    vec3 _891 = textureLod(texture0, _882, 20.0).xyz;
    vec4 _911 = (vec4(max(_891 + ((_886.xyz - _891) * (1.0 + clamp((_373 - 1.5) * 0.25, 0.0, 1.0))), _891 * 0.300000011920928955078125), _886.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _912 = _911.w;
    if (_912 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _918 = _911.xyz;
    vec3 _923 = _918 * ((_918 * ((_918 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _928 = normalize(pass_TEXCOORD6);
    float _930 = clamp(5.0 - _373, 0.0, 1.0);
    float _943;
    if ((surfaceMaps & 1) != 0)
    {
        _943 = surfaceNumbers.x * textureLod(texture1, _882, _389).x;
    }
    else
    {
        _943 = surfaceNumbers.x;
    }
    bool _949;
    if ((surfaceMaps & 4) != 0)
    {
        _949 = _930 > 0.0;
    }
    else
    {
        _949 = false;
    }
    float _959;
    if (_949)
    {
        _959 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _882, _389).x, _930);
    }
    else
    {
        _959 = surfaceNumbers.y;
    }
    float _969;
    if ((surfaceMaps & 8) != 0)
    {
        _969 = textureLod(texture4, _882, _389).x;
    }
    else
    {
        _969 = 1.0;
    }
    bool _979;
    if ((surfaceMaps & 2) != 0)
    {
        _979 = _930 > 0.0;
    }
    else
    {
        _979 = false;
    }
    vec3 _1024;
    if (_979)
    {
        float _984 = surfaceNumbers.z * _930;
        vec3 _993 = ((textureLod(texture2, _882, _389).xyz * 2.0) - vec3(1.0)) * vec3(_984, _984, 1.0);
        vec3 _994 = dFdx(pass_TEXCOORD0);
        vec3 _996 = cross(dFdy(pass_TEXCOORD0), _392);
        vec3 _997 = cross(_392, _994);
        vec3 _1000 = (_996 * _359) + (_997 * _363);
        vec3 _1003 = (_996 * _362) + (_997 * _360);
        float _1012 = inversesqrt(max(max(dot(_1000, _1000), dot(_1003, _1003)), 9.9999996826552253889678874634872e-21)) * ((dot(_994, _996) < 0.0) ? (-1.0) : 1.0);
        _1024 = normalize((((_1000 * _1012) * _993.x) - ((_1003 * _1012) * _993.y)) + (_392 * _993.z));
    }
    else
    {
        _1024 = _392;
    }
    vec3 _1072;
    float _1073;
    if (surfaceWetness > 0.0)
    {
        vec3 _1030 = pass_TEXCOORD0 * 9.0;
        float _1031 = _1030.x;
        float _1032 = _1030.z;
        float _1040 = _1030.y;
        float _1065 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_1031 + (2.099999904632568359375 * sin(_1032 * 0.699999988079071044921875))) + sin((_1032 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_1031 * 0.800000011920928955078125) + _1040)))) + (0.5 * sin(((_1031 + _1032) * 2.900000095367431640625) + (_1040 * 2.0)))) * 0.01200000010430812835693359375)));
        _1072 = _923 * mix(1.0, 0.5, _1065 * (1.0 - _943));
        _1073 = mix(_959, min(_959, 0.180000007152557373046875), _1065);
    }
    else
    {
        _1072 = _923;
        _1073 = _959;
    }
    float _1074 = clamp(_1073, 0.07999999821186065673828125, 1.0);
    vec3 _1075 = dFdx(_1024);
    vec3 _1076 = dFdy(_1024);
    float _1081 = _1074 * _1074;
    float _1087 = sqrt(sqrt(clamp((_1081 * _1081) + min(0.25 * (dot(_1075, _1075) + dot(_1076, _1076)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1089 = _1072 * (1.0 - _943);
    float _1098 = max(dot(_1024, _928), 0.001000000047497451305389404296875);
    vec3 _1101 = pass_TEXCOORD0 - viewPos;
    float _1104 = dot(_1101, viewForward);
    float _1162;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _1162 = 1.0;
            break;
        }
        vec2 _1119 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _1120 = floor(_1119);
        vec2 _1121 = _1119 - _1120;
        float _1123;
        float _1126;
        _1123 = 0.0;
        _1126 = 0.0;
        for (int _1128 = 0; _1128 < 4; )
        {
            vec2 _1136 = vec2(float(_1128 - 2 * (_1128 / 2)), float(_1128 / 2));
            vec4 _1145 = textureLod(nookMap, ((_1120 + _1136) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _1147 = mix(vec2(1.0) - _1121, _1121, _1136);
            float _1158 = ((_1147.x * _1147.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_1145.y - _1104) / max(_1104, 0.100000001490116119384765625)));
            _1123 += _1158;
            _1126 += (_1145.x * _1158);
            _1128++;
            continue;
        }
        _1162 = _1126 / _1123;
        break;
    } while(false);
    vec2 _1164 = dFdx(pass_TEXCOORD0.xz);
    vec2 _1165 = dFdy(pass_TEXCOORD0.xz);
    vec3 _1325;
    vec3 _1326;
    float _1327;
    do
    {
        vec2 _1174 = (pass_TEXCOORD0.xz - waterLightPlace.xy) * waterLightPlace.z;
        bool _1182;
        if (waterLightPlace.z > 0.0)
        {
            _1182 = any(greaterThan(abs(_1174 - vec2(0.5)), vec2(0.500500023365020751953125)));
        }
        else
        {
            _1182 = true;
        }
        if (_1182)
        {
            _1325 = vec3(1.0);
            _1326 = vec3(1.0);
            _1327 = 1.0;
            break;
        }
        vec4 _1188 = textureLod(waterLightMap, _1174, 0.0);
        float _1190 = _1188.w;
        float _1198 = ((_1188.y / max(_1190, 0.00999999977648258209228515625)) + waterLightPlace.w) - pass_TEXCOORD0.y;
        bool _1203;
        if (_1198 > 0.0)
        {
            _1203 = _1190 < 0.5;
        }
        else
        {
            _1203 = true;
        }
        if (_1203)
        {
            _1325 = vec3(1.0);
            _1326 = vec3(1.0);
            _1327 = 1.0;
            break;
        }
        vec3 _1213 = refract(-normalize(vec3(_396.x, max(_396.y, 0.0500000007450580596923828125), _396.z)), vec3(0.0, 1.0, 0.0), 0.750187575817108154296875);
        float _1215 = _1213.y;
        vec2 _1219 = pass_TEXCOORD0.xz + ((_1213.xz / vec2(_1215)) * _1198);
        vec4 _1237 = textureGrad(waterPatternMap, _1219 * vec2(0.4000000059604644775390625), _1164 * vec2(0.4000000059604644775390625), _1165 * vec2(0.4000000059604644775390625));
        float _1241 = log2(max(_1198 * 0.87999999523162841796875, 0.001000000047497451305389404296875) * 8.3333339691162109375);
        float _1242 = _1241 * 0.666666686534881591796875;
        float _1253 = _1237.w;
        float _1256 = _1237.x;
        float _1264 = log2(max(_1198, 0.001000000047497451305389404296875) * 8.3333339691162109375);
        float _1265 = _1264 * 0.666666686534881591796875;
        float _1286 = log2(max(_1198 * 1.13999998569488525390625, 0.001000000047497451305389404296875) * 8.3333339691162109375);
        float _1287 = _1286 * 0.666666686534881591796875;
        vec3 _1310 = max(mix(vec3(1.0), vec3((dot(_1237, clamp(vec4(1.0) - abs(vec4(_1242) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_1242 - 3.0, 0.0, 1.0) * _1253)) + (clamp(_1241 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _1256, clamp(_1198 * 7.3333339691162109375, 0.0, 1.0))), (dot(_1237, clamp(vec4(1.0) - abs(vec4(_1265) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_1265 - 3.0, 0.0, 1.0) * _1253)) + (clamp(_1264 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _1256, clamp(_1198 * 8.3333339691162109375, 0.0, 1.0))), (dot(_1237, clamp(vec4(1.0) - abs(vec4(_1287) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_1287 - 3.0, 0.0, 1.0) * _1253)) + (clamp(_1286 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _1256, clamp(_1198 * 9.50000095367431640625, 0.0, 1.0)))), vec3(waterPattern)), vec3(0.0));
        _1325 = (_1310 * mix(1.0, textureLod(waterLightMap, clamp((_1219 - waterLightPlace.xy) * waterLightPlace.z, vec2(0.0), vec2(1.0)), 0.0).x, clamp(_1198 * 10.0, 0.0, 1.0))) * exp(waterTakes * (_1198 / _1215));
        _1326 = exp((waterTakes * (-1.2000000476837158203125)) * _1198);
        _1327 = 1.0 - (0.89999997615814208984375 * clamp(_1198 * 100.0, 0.0, 1.0));
        break;
    } while(false);
    vec3 _1328 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1072, vec3(_943)) * _1327;
    bool _1330 = (surfaceMaps & 32) != 0;
    float _1335;
    if (_1330)
    {
        _1335 = mix(1.0, _1162, 0.5);
    }
    else
    {
        _1335 = _1162;
    }
    float _1336 = min(_969 * mix(surfaceRaise.y, 1.0, _825), _1335);
    vec3 _1337 = _1024 * _1024;
    bool _1339 = _1024.x < 0.0;
    float _1343 = _1337.x;
    bool _1346 = _1024.y < 0.0;
    float _1350 = _1337.y;
    bool _1354 = _1024.z < 0.0;
    float _1358 = _1337.z;
    vec3 _1361 = (((ambientCube[int(_1339)] * _1343) + (ambientCube[_1346 ? 3 : 2] * _1350)) + (ambientCube[_1354 ? 5 : 4] * _1358)).xyz;
    vec3 _1402;
    if (_1330)
    {
        vec3 _1368 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1369 = _392 * _392;
        _1402 = ((_1368 * _1368) * bakedRange) * clamp(_1361 / max((((ambientCube[int(_392.x < 0.0)] * _1369.x) + (ambientCube[(_392.y < 0.0) ? 3 : 2] * _1369.y)) + (ambientCube[(_392.z < 0.0) ? 5 : 4] * _1369.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _1402 = _1361;
    }
    bool _1409 = capsuleCount > 0;
    float _1538;
    if (_1409)
    {
        float _1413;
        _1413 = 0.0;
        float _1414;
        int _1416 = 0;
        for (;;)
        {
            bool _1424;
            if (_1416 < 16)
            {
                _1424 = _1416 < capsuleCount;
            }
            else
            {
                _1424 = false;
            }
            if (_1424)
            {
                vec3 _1429 = capsuleBodies[_1416].xyz - pass_TEXCOORD0;
                if (dot(_1429, _1429) > (capsuleBodies[_1416].w * capsuleBodies[_1416].w))
                {
                    _1414 = _1413;
                    int _1417 = _1416 + 1;
                    _1413 = _1414;
                    _1416 = _1417;
                    continue;
                }
                int _1439 = int(capsuleParts[_1416].x);
                int _1442 = int(capsuleParts[_1416].y);
                float _1444;
                _1444 = _1413;
                float _1445;
                int _1447 = _1439;
                for (;;)
                {
                    bool _1456;
                    if (_1447 < (_1439 + _1442))
                    {
                        _1456 = _1447 < 96;
                    }
                    else
                    {
                        _1456 = false;
                    }
                    if (_1456)
                    {
                        vec3 _1466 = ((capsuleFrom[_1447].xyz + capsuleTo[_1447].xyz) * 0.5) - pass_TEXCOORD0;
                        if (dot(_1466, _1466) < (capsuleTo[_1447].w * capsuleTo[_1447].w))
                        {
                            vec3 _1475 = capsuleFrom[_1447].xyz - pass_TEXCOORD0;
                            vec3 _1476 = capsuleTo[_1447].xyz - pass_TEXCOORD0;
                            vec3 _1477 = _1476 - _1475;
                            float _1479 = max(dot(_1477, _1477), 9.9999999392252902907785028219223e-09);
                            float _1482 = (-dot(_1475, _1477)) / _1479;
                            vec3 _1485 = _1475 + (_1477 * clamp(_1482, 0.0, 1.0));
                            float _1487 = max(length(_1485), capsuleFrom[_1447].w);
                            float _1492 = inversesqrt(_1479);
                            vec3 _1493 = _1477 * _1492;
                            float _1495 = max(length(_1475), capsuleFrom[_1447].w);
                            float _1497 = max(length(_1476), capsuleFrom[_1447].w);
                            float _1523 = capsuleTo[_1447].w - ((0.5 * _1479) * _1492);
                            _1445 = _1444 + ((clamp((((dot(_1024, _1475) / _1495) + (dot(_1024, _1476) / _1497)) + ((2.0 * dot(_1024, _1485)) / _1487)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1487) * _1487) / max(_1523 * _1523, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1447].w * capsuleFrom[_1447].w) / (_1487 * _1487)) + (((0.6366198062896728515625 * capsuleFrom[_1447].w) / max(length(_1475 + (_1477 * _1482)), capsuleFrom[_1447].w)) * abs((dot(_1476, _1493) / _1497) - (dot(_1475, _1493) / _1495)))));
                        }
                        else
                        {
                            _1445 = _1444;
                        }
                        _1444 = _1445;
                        _1447++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                _1414 = _1444;
                int _1417 = _1416 + 1;
                _1413 = _1414;
                _1416 = _1417;
                continue;
            }
            else
            {
                break;
            }
        }
        _1538 = _1336 * exp(-_1413);
    }
    else
    {
        _1538 = _1336;
    }
    vec3 _1539 = (_1402 * (1.0 + surfaceMoreSky)) * _1326;
    vec3 _1541 = reflect(-_928, _1024);
    float _1545 = clamp((_1087 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _1547 = min(floor(_1545), 4.0);
    vec4 _1549;
    _1549 = vec4(0.0);
    vec4 _1550;
    int _1552 = 0;
    for (;;)
    {
        bool _1562;
        if (_1552 < 4)
        {
            _1562 = _1552 < roomCount;
        }
        else
        {
            _1562 = false;
        }
        if (_1562)
        {
            vec3 _1571 = roomHigh[_1552].xyz - pass_TEXCOORD0;
            vec3 _1572 = min(pass_TEXCOORD0 - roomLow[_1552].xyz, _1571);
            float _1578 = min(_1572.x, min(_1572.y, _1572.z)) + 0.0500000007450580596923828125;
            float _1583 = clamp(_1578 * 2.857142925262451171875, 0.0, 1.0) + ((_1578 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1583 <= 0.0)
            {
                _1550 = _1549;
                int _1553 = _1552 + 1;
                _1549 = _1550;
                _1552 = _1553;
                continue;
            }
            float _1587 = _1541.x;
            float _1594;
            if (_1587 < 0.0)
            {
                _1594 = min(_1587, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1594 = max(_1587, 9.9999997473787516355514526367188e-06);
            }
            float _1595 = _1541.y;
            float _1602;
            if (_1595 < 0.0)
            {
                _1602 = min(_1595, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1602 = max(_1595, 9.9999997473787516355514526367188e-06);
            }
            float _1603 = _1541.z;
            float _1610;
            if (_1603 < 0.0)
            {
                _1610 = min(_1603, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1610 = max(_1603, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1611 = vec3(_1594, _1602, _1610);
            vec3 _1615 = max((roomLow[_1552].xyz - pass_TEXCOORD0) / _1611, _1571 / _1611);
            vec3 _1628 = normalize((pass_TEXCOORD0 + (_1611 * max(min(_1615.x, min(_1615.y, _1615.z)), 0.0))) - roomPlace[_1552].xyz);
            float _1630 = exp2(-_1547);
            vec2 _1633 = vec2(2.0, reflectionRows);
            float _1636 = reflectionSize * _1630;
            vec3 _1646 = _1628 / vec3((abs(_1628.x) + abs(_1628.y)) + abs(_1628.z));
            vec2 _1653 = vec2((_1646.x < 0.0) ? (-1.0) : 1.0, (_1646.z < 0.0) ? (-1.0) : 1.0);
            bool _1655 = _1646.y >= 0.0;
            vec2 _1664;
            if (_1655)
            {
                _1664 = _1646.xz;
            }
            else
            {
                _1664 = (vec2(1.0) - abs(_1646.zx)) * _1653;
            }
            float _1674 = float(_1552);
            float _1685 = exp2((-1.0) - _1547);
            float _1686 = reflectionSize * _1685;
            vec2 _1695;
            if (_1655)
            {
                _1695 = _1646.xz;
            }
            else
            {
                _1695 = (vec2(1.0) - abs(_1646.zx)) * _1653;
            }
            vec3 _1716 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1630), _1674) + ((((((_1664 * 0.5) + vec2(0.5)) * (_1636 - 2.0)) + vec2(1.0)) / vec2(_1636)) * _1630)) / _1633, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1685), _1674) + ((((((_1695 * 0.5) + vec2(0.5)) * (_1686 - 2.0)) + vec2(1.0)) / vec2(_1686)) * _1685)) / _1633, 0.0).xyz, vec3(_1545 - _1547));
            _1550 = _1549 + (vec4(_1716, 1.0) * _1583);
            int _1553 = _1552 + 1;
            _1549 = _1550;
            _1552 = _1553;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1737;
    if (_1549.w > 0.0)
    {
        _1737 = vec4(_1549.xyz / vec3(_1549.w), clamp(_1549.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1737 = vec4(0.0);
    }
    vec4 _1739;
    _1739 = vec4(0.0);
    vec4 _1740;
    int _1742 = 0;
    for (;;)
    {
        bool _1752;
        if (_1742 < 4)
        {
            _1752 = _1742 < roomCount;
        }
        else
        {
            _1752 = false;
        }
        if (_1752)
        {
            vec3 _1761 = roomHigh[_1742].xyz - pass_TEXCOORD0;
            vec3 _1762 = min(pass_TEXCOORD0 - roomLow[_1742].xyz, _1761);
            float _1768 = min(_1762.x, min(_1762.y, _1762.z)) + 0.0500000007450580596923828125;
            float _1773 = clamp(_1768 * 2.857142925262451171875, 0.0, 1.0) + ((_1768 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1773 <= 0.0)
            {
                _1740 = _1739;
                int _1743 = _1742 + 1;
                _1739 = _1740;
                _1742 = _1743;
                continue;
            }
            float _1782;
            if (_1339)
            {
                _1782 = min(_1024.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1782 = max(_1024.x, 9.9999997473787516355514526367188e-06);
            }
            float _1788;
            if (_1346)
            {
                _1788 = min(_1024.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1788 = max(_1024.y, 9.9999997473787516355514526367188e-06);
            }
            float _1794;
            if (_1354)
            {
                _1794 = min(_1024.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1794 = max(_1024.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1795 = vec3(_1782, _1788, _1794);
            vec3 _1799 = max((roomLow[_1742].xyz - pass_TEXCOORD0) / _1795, _1761 / _1795);
            vec3 _1812 = normalize((pass_TEXCOORD0 + (_1795 * max(min(_1799.x, min(_1799.y, _1799.z)), 0.0))) - roomPlace[_1742].xyz);
            float _1818 = reflectionSize * 0.03125;
            vec3 _1828 = _1812 / vec3((abs(_1812.x) + abs(_1812.y)) + abs(_1812.z));
            vec2 _1846;
            if (_1828.y >= 0.0)
            {
                _1846 = _1828.xz;
            }
            else
            {
                _1846 = (vec2(1.0) - abs(_1828.zx)) * vec2((_1828.x < 0.0) ? (-1.0) : 1.0, (_1828.z < 0.0) ? (-1.0) : 1.0);
            }
            _1740 = _1739 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_1742)) + ((((((_1846 * 0.5) + vec2(0.5)) * (_1818 - 2.0)) + vec2(1.0)) / vec2(_1818)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _1773);
            int _1743 = _1742 + 1;
            _1739 = _1740;
            _1742 = _1743;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1883;
    if (_1739.w > 0.0)
    {
        _1883 = vec4(_1739.xyz / vec3(_1739.w), clamp(_1739.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1883 = vec4(0.0);
    }
    bool _1886 = skyRow >= 0;
    bool _1892;
    if (_1886)
    {
        _1892 = bakedRange <= 0.0;
    }
    else
    {
        _1892 = false;
    }
    vec3 _1965;
    if (_1892)
    {
        float _1922 = reflectionSize * 0.03125;
        vec3 _1929 = _1024 / vec3((abs(_1024.x) + abs(_1024.y)) + abs(_1024.z));
        vec2 _1947;
        if (_1929.y >= 0.0)
        {
            _1947 = _1929.xz;
        }
        else
        {
            _1947 = (vec2(1.0) - abs(_1929.zx)) * vec2((_1929.x < 0.0) ? (-1.0) : 1.0, (_1929.z < 0.0) ? (-1.0) : 1.0);
        }
        _1965 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_1947 * 0.5) + vec2(0.5)) * (_1922 - 2.0)) + vec2(1.0)) / vec2(_1922)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _1916;
        do
        {
            if (bakedRange > 0.0)
            {
                _1916 = _1361;
                break;
            }
            _1916 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1024.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _1024.y)));
            break;
        } while(false);
        _1965 = _1916;
    }
    float _1974 = clamp(dot(_1539, vec3(0.333000004291534423828125)) / max(dot(mix(_1965, _1883.xyz, vec3(_1883.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _1976 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1087) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1977 = _1976.x;
    vec2 _1987 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1977 * _1977, exp2((-9.27999973297119140625) * _1098)) * _1977) + _1976.y)) + _1976.zw;
    float _1993 = clamp(50.0 * _1328.y, 0.0, 1.0);
    bool _2002;
    if (_1886)
    {
        _2002 = bakedRange <= 0.0;
    }
    else
    {
        _2002 = false;
    }
    vec3 _2144;
    if (_2002)
    {
        float _2057 = exp2(-_1547);
        vec2 _2060 = vec2(2.0, reflectionRows);
        float _2063 = reflectionSize * _2057;
        vec3 _2073 = _1541 / vec3((abs(_1541.x) + abs(_1541.y)) + abs(_1541.z));
        vec2 _2080 = vec2((_2073.x < 0.0) ? (-1.0) : 1.0, (_2073.z < 0.0) ? (-1.0) : 1.0);
        bool _2082 = _2073.y >= 0.0;
        vec2 _2091;
        if (_2082)
        {
            _2091 = _2073.xz;
        }
        else
        {
            _2091 = (vec2(1.0) - abs(_2073.zx)) * _2080;
        }
        float _2101 = float(skyRow);
        float _2112 = exp2((-1.0) - _1547);
        float _2113 = reflectionSize * _2112;
        vec2 _2122;
        if (_2082)
        {
            _2122 = _2073.xz;
        }
        else
        {
            _2122 = (vec2(1.0) - abs(_2073.zx)) * _2080;
        }
        _2144 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _2057), _2101) + ((((((_2091 * 0.5) + vec2(0.5)) * (_2063 - 2.0)) + vec2(1.0)) / vec2(_2063)) * _2057)) / _2060, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _2112), _2101) + ((((((_2122 * 0.5) + vec2(0.5)) * (_2113 - 2.0)) + vec2(1.0)) / vec2(_2113)) * _2112)) / _2060, 0.0).xyz, vec3(_1545 - _1547));
    }
    else
    {
        vec3 _2055;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _2013 = _1541 * _1541;
                _2055 = (((ambientCube[int(_1541.x < 0.0)] * _2013.x) + (ambientCube[(_1541.y < 0.0) ? 3 : 2] * _2013.y)) + (ambientCube[(_1541.z < 0.0) ? 5 : 4] * _2013.z)).xyz;
                break;
            }
            float _2042 = _1541.y;
            float _2047 = _1087 * _1087;
            _2055 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_2042, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _2047, 0.0199999995529651641845703125 + _2047, _2042)));
            break;
        } while(false);
        _2144 = _2055;
    }
    vec3 _2166 = ((_1539 * _1089) * _1538) + ((mix(_2144 * _1974, _1737.xyz * mix(1.0, _1974, clamp(_1087 * 2.0, 0.0, 1.0)), vec3(_1737.w)) * ((_1328 * _1987.x) + vec3(_1987.y * _1993))) * clamp((pow(_1098 + _1538, exp2(((-16.0) * _1087) - 1.0)) - 1.0) + _1538, 0.0, 1.0));
    vec3 _2198;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _2172 = -_1024;
        _2198 = _2166 + ((((((ambientCube[int(_2172.x < 0.0)] * _1343) + (ambientCube[(_2172.y < 0.0) ? 3 : 2] * _1350)) + (ambientCube[(_2172.z < 0.0) ? 5 : 4] * _1358)).xyz * surfaceGlow.w) * _1089) * _1538);
    }
    else
    {
        _2198 = _2166;
    }
    vec3 _3172;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _2213;
        int _2218;
        float _2864;
        do
        {
            _2213 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _2214 = dFdx(_2213);
            vec3 _2215 = dFdy(_2213);
            vec3 _2216 = _2213 + _824;
            _2218 = shadowsEnabled;
            if (_2218 == 0)
            {
                _2864 = 0.0;
                break;
            }
            if (_397 <= 0.0)
            {
                _2864 = 1.0;
                break;
            }
            float _2225 = _2216.z;
            if (_2225 > 1.0)
            {
                _2864 = 0.0;
                break;
            }
            float _2232 = 1.0 - (32.0 * shadowTexel);
            vec2 _2236 = _2216.xy - vec2(0.5);
            vec2 _2241 = abs((_2236 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _2245 = max(_2241.x, _2241.y) * 2.0;
            bool _2252;
            if (_2245 >= _2232)
            {
                _2252 = shadowCount > 1;
            }
            else
            {
                _2252 = false;
            }
            float _2266;
            if (_2252)
            {
                vec2 _2261 = abs((_2236 * shadowAreas[1].x) + shadowAreas[1].yz);
                _2266 = max(_2261.x, _2261.y) * 2.0;
            }
            else
            {
                _2266 = _2245;
            }
            bool _2274;
            if (_2266 >= _2232)
            {
                _2274 = shadowCount > 2;
            }
            else
            {
                _2274 = false;
            }
            float _2288;
            if (_2274)
            {
                vec2 _2283 = abs((_2236 * shadowAreas[2].x) + shadowAreas[2].yz);
                _2288 = max(_2283.x, _2283.y) * 2.0;
            }
            else
            {
                _2288 = _2266;
            }
            bool _2296;
            if (_2288 >= _2232)
            {
                _2296 = shadowCount > 3;
            }
            else
            {
                _2296 = false;
            }
            float _2310;
            if (_2296)
            {
                vec2 _2305 = abs((_2236 * shadowAreas[3].x) + shadowAreas[3].yz);
                _2310 = max(_2305.x, _2305.y) * 2.0;
            }
            else
            {
                _2310 = _2288;
            }
            int _2311 = _2296 ? 3 : (_2274 ? 2 : int(_2252));
            if (_2310 >= _2232)
            {
                _2864 = 0.0;
                break;
            }
            float _2320 = _2214.x;
            float _2321 = _2215.y;
            float _2323 = _2214.y;
            float _2324 = _2215.x;
            float _2327 = _2214.z;
            float _2329 = _2215.z;
            float _2345 = min(max(sqrt(1.0 - min(_397 * _397, 1.0)) / _397, ((length(vec2((_2327 * _2321) - (_2323 * _2329), (_2320 * _2329) - (_2327 * _2324))) / max(abs((_2320 * _2321) - (_2323 * _2324)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _2349 = bvec3(abs(_396.y) > 0.9900000095367431640625);
            vec3 _2352 = normalize(cross(vec3(_2349.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _2349.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _2349.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _396));
            vec2 _2360 = (vec2(dot(_392, _2352), dot(_392, cross(_396, _2352))) * 1.5) * clamp(_2345 * 0.25, 0.0, 1.0);
            float _2717;
            if (softShadows != 0)
            {
                float _2716;
                do
                {
                    vec2 _2511 = vec2(float(_2311 - 2 * (_2311 / 2)), float(_2311 / 2));
                    vec2 _2518 = vec3(((_2236 * shadowAreas[_2311].x) + vec2(0.5)) + shadowAreas[_2311].yz, _2225).xy + (_2360 * shadowTexel);
                    float _2519 = _2225 - ((shadowTexelDepth / shadowAreas[_2311].x) * (1.0 + (2.5 * _2345)));
                    vec3 _2522 = vec3(_2518, _2519);
                    float _2525 = tan(sunSize);
                    float _2532 = max(min(9.5 / max(_2525 * shadowAreas[_2311].x, 9.9999999747524270787835121154785e-07), _2519 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _2535 = ((_2532 * _2525) * shadowAreas[_2311].x) * shadowTexel;
                    float _2539 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _2543 = (((_2345 * _2535) / shadowTexel) * shadowTexelDepth) / shadowAreas[_2311].x;
                    vec2 _2547 = _2511 + _2522.xy;
                    float _2555;
                    _2555 = 1.0 - textureLod(shadowMap, vec3(_2547 * shadowSpace, _2519), 0.0);
                    for (int _2558 = 0; _2558 < 8; )
                    {
                        float _2562 = float(_2558);
                        float _2565 = (_2562 * 2.3999631404876708984375) + (_2539 * 6.283185482025146484375);
                        vec2 _2572 = vec2(cos(_2565), sin(_2565)) * sqrt((_2562 + 0.5) * 0.125);
                        vec2 _2573 = _2572 * _2535;
                        float _2576 = (-_2543) * length(_2572);
                        _2555 += (1.0 - textureLod(shadowMap, vec3((_2547 + vec3(_2573, _2576).xy) * shadowSpace, _2519 + min(_2576, 0.0)), 0.0));
                        _2558++;
                        continue;
                    }
                    bool _2594;
                    if (_2555 >= 0.00999999977648258209228515625)
                    {
                        _2594 = _2555 > 8.9899997711181640625;
                    }
                    else
                    {
                        _2594 = true;
                    }
                    if (_2594)
                    {
                        _2716 = float(_2555 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _2599 = _2214.xy;
                    vec2 _2602 = _2215.xy;
                    vec2 _2605 = abs(_2599 * shadowAreas[_2311].x) + abs(_2602 * shadowAreas[_2311].x);
                    float _2612 = min(1.0, (10.0 * shadowTexel) / max(max(_2605.x, _2605.y), 1.0000000116860974230803549289703e-07));
                    float _2614;
                    _2614 = 0.0;
                    float _2615;
                    for (int _2617 = 0; _2617 < 8; _2614 = _2615, _2617++)
                    {
                        float _2623 = float(_2617);
                        float _2624 = _2623 * 2.3999631404876708984375;
                        float _2626 = _2624 + ((1.0 - _2539) * 6.283185482025146484375);
                        float _2632 = sqrt((_2623 + 0.5) * 0.125);
                        vec2 _2635 = ((vec2(cos(_2626), sin(_2626)) * _2632) * 0.5) * _2612;
                        float _2636 = _2635.x;
                        float _2639 = _2635.y;
                        vec3 _2650 = _2522 + vec3(((_2599 * _2636) * shadowAreas[_2311].x) + ((_2602 * _2639) * shadowAreas[_2311].x), min((_2636 * _2327) + (_2639 * _2329), 0.0));
                        float _2652 = _2624 + (_2539 * 6.283185482025146484375);
                        vec2 _2659 = (((vec2(cos(_2652), sin(_2652)) * _2632) * _2525) * shadowAreas[_2311].x) * shadowTexel;
                        float _2664;
                        float _2666;
                        _2664 = 1.0;
                        _2666 = 1.0;
                        float _2661 = 0.0;
                        int _2668 = 0;
                        for (; _2668 < (4 + min(softShadows, 0)); )
                        {
                            float _2678 = ((float(_2668) + 0.5) + (0.5 * _2539)) * 0.25;
                            float _2681 = ((_2532 - 1.0) * _2678) * _2678;
                            float _2662 = 1.0 + _2681;
                            vec2 _2682 = _2659 * _2662;
                            float _2684 = ((-1.0) - _2681) * shadowTexelDepth;
                            float _2685 = _2682.x;
                            vec2 _2691 = _2511 + _2650.xy;
                            float _2665 = textureLod(shadowMap, vec3((_2691 + vec3(_2685, _2682.y, _2684).xy) * shadowSpace, _2650.z + min(_2684, 0.0)), 0.0);
                            float _2700 = (-_2661) * shadowTexelDepth;
                            _2661 = _2662;
                            _2664 = _2665;
                            _2666 *= (1.0 - clamp(_2665 - textureLod(shadowMap, vec3((_2691 + vec3(_2685, _2682.y, _2700).xy) * shadowSpace, _2650.z + min(_2700, 0.0)), 0.0), 0.0, 1.0));
                            _2668++;
                            continue;
                        }
                        _2615 = _2614 + (_2666 * _2664);
                    }
                    _2716 = _2614 * 0.125;
                    break;
                } while(false);
                _2717 = _2716;
            }
            else
            {
                vec3 _2381 = vec3(_2214.xy * shadowAreas[_2311].x, _2327);
                vec3 _2386 = vec3(_2215.xy * shadowAreas[_2311].x, _2329);
                float _2396 = shadowTexel * 0.75;
                vec2 _2399 = vec3(((_2236 * shadowAreas[_2311].x) + vec2(0.5)) + shadowAreas[_2311].yz, _2225).xy + (_2360 * shadowTexel);
                float _2400 = _2225 - ((shadowTexelDepth / shadowAreas[_2311].x) * (1.0 + (2.5 * _2345)));
                vec2 _2408 = abs(_2381.xy) + abs(_2386.xy);
                float _2412 = max(max(_2408.x, _2408.y), 1.0000000116860974230803549289703e-07);
                float _2415 = min(1.0, (10.0 * shadowTexel) / _2412);
                float _2416 = 0.560000002384185791015625 * _2415;
                vec3 _2417 = _2381 * _2416;
                float _2418 = 0.189999997615814208984375 * _2415;
                vec3 _2419 = _2381 * _2418;
                vec3 _2420 = _2386 * _2416;
                vec3 _2421 = _2386 * _2418;
                float _2423 = shadowTexel * (-0.75);
                vec3 _2425 = (_2419 + _2420) + vec3(_2423, _2423, 0.0);
                vec2 _2429 = vec2(float(_2311 - 2 * (_2311 / 2)), float(_2311 / 2)) + vec3(_2399, _2400).xy;
                vec3 _2442 = (_2417 - _2421) + vec3(_2396, _2423, 0.0);
                vec3 _2456 = (_2421 - _2417) + vec3(_2423, _2396, 0.0);
                vec3 _2470 = (vec3(_2396, _2396, 0.0) - _2419) - _2420;
                float _2483 = 2.5 * shadowTexel;
                _2717 = clamp(((((((textureLod(shadowMap, vec3((_2429 + _2425.xy) * shadowSpace, _2400 + min(_2425.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2429 + _2442.xy) * shadowSpace, _2400 + min(_2442.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2429 + _2456.xy) * shadowSpace, _2400 + min(_2456.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2429 + _2470.xy) * shadowSpace, _2400 + min(_2470.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2483 / clamp(1.5 * _2412, shadowTexel * 0.3125, _2483), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _2721 = clamp(((_2310 - _2232) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _2862;
            if (_2721 > 0.0)
            {
                int _2725 = _2311 + 1;
                float _2860;
                if (_2725 < shadowCount)
                {
                    vec3 _2746 = vec3(_2214.xy * shadowAreas[_2725].x, _2327);
                    vec3 _2751 = vec3(_2215.xy * shadowAreas[_2725].x, _2329);
                    float _2761 = shadowTexel * 0.75;
                    vec2 _2764 = vec3(((_2236 * shadowAreas[_2725].x) + vec2(0.5)) + shadowAreas[_2725].yz, _2225).xy + (_2360 * shadowTexel);
                    float _2765 = _2225 - ((shadowTexelDepth / shadowAreas[_2725].x) * (1.0 + (2.5 * _2345)));
                    vec2 _2773 = abs(_2746.xy) + abs(_2751.xy);
                    float _2777 = max(max(_2773.x, _2773.y), 1.0000000116860974230803549289703e-07);
                    float _2780 = min(1.0, (10.0 * shadowTexel) / _2777);
                    float _2781 = 0.560000002384185791015625 * _2780;
                    vec3 _2782 = _2746 * _2781;
                    float _2783 = 0.189999997615814208984375 * _2780;
                    vec3 _2784 = _2746 * _2783;
                    vec3 _2785 = _2751 * _2781;
                    vec3 _2786 = _2751 * _2783;
                    float _2788 = shadowTexel * (-0.75);
                    vec3 _2790 = (_2784 + _2785) + vec3(_2788, _2788, 0.0);
                    vec2 _2794 = vec2(float(_2725 - 2 * (_2725 / 2)), float(_2725 / 2)) + vec3(_2764, _2765).xy;
                    vec3 _2807 = (_2782 - _2786) + vec3(_2761, _2788, 0.0);
                    vec3 _2821 = (_2786 - _2782) + vec3(_2788, _2761, 0.0);
                    vec3 _2835 = (vec3(_2761, _2761, 0.0) - _2784) - _2785;
                    float _2848 = 2.5 * shadowTexel;
                    _2860 = clamp(((((((textureLod(shadowMap, vec3((_2794 + _2790.xy) * shadowSpace, _2765 + min(_2790.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2794 + _2807.xy) * shadowSpace, _2765 + min(_2807.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2794 + _2821.xy) * shadowSpace, _2765 + min(_2821.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2794 + _2835.xy) * shadowSpace, _2765 + min(_2835.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2848 / clamp(1.5 * _2777, shadowTexel * 0.3125, _2848), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _2860 = 1.0;
                }
                _2862 = mix(_2717, _2860, _2721);
            }
            else
            {
                _2862 = _2717;
            }
            _2864 = 1.0 - _2862;
            break;
        } while(false);
        float _2865 = 1.0 - _2864;
        float _2906;
        if (softShadows != 0)
        {
            float _2882 = (0.02999999932944774627685546875 * _1104) + 0.0199999995529651641845703125;
            bool _2885 = abs(dFdx(_1104)) < _2882;
            float _2890 = float(abs(dFdy(_1104)) < _2882);
            float _2901 = 2.0;
            float _2902 = 1.0;
            _2906 = ((_2865 + (float(_2885) * (_2865 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_2865))))) + (_2890 * (_2865 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_2865))))) / ((_2885 ? 2.0 : 1.0) + _2890);
        }
        else
        {
            _2906 = _2865;
        }
        bool _2947;
        if (_1409)
        {
            bool _2915;
            if (_2218 != 0)
            {
                _2915 = shadowCount == 0;
            }
            else
            {
                _2915 = true;
            }
            bool _2921;
            if (!_2915)
            {
                _2921 = _2213.z > 1.0;
            }
            else
            {
                _2921 = true;
            }
            bool _2946;
            if (!_2921)
            {
                int _2927 = shadowCount - 1;
                vec2 _2936 = abs(((_2213.xy - vec2(0.5)) * shadowAreas[_2927].x) + shadowAreas[_2927].yz);
                _2946 = (max(_2936.x, _2936.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
            }
            else
            {
                _2946 = true;
            }
            _2947 = _2946;
        }
        else
        {
            _2947 = false;
        }
        float _3069;
        if (_2947)
        {
            float _2953 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2955;
            _2955 = 1.0;
            float _2956;
            int _2958 = 0;
            for (;;)
            {
                bool _2966;
                if (_2958 < 16)
                {
                    _2966 = _2958 < capsuleCount;
                }
                else
                {
                    _2966 = false;
                }
                if (_2966)
                {
                    vec3 _2971 = capsuleBodies[_2958].xyz - pass_TEXCOORD0;
                    vec3 _2975 = _2971 - (_396 * clamp(dot(_2971, _396), 0.0, 10000.0));
                    if (dot(_2975, _2975) > (capsuleParts[_2958].z * capsuleParts[_2958].z))
                    {
                        _2956 = _2955;
                        int _2959 = _2958 + 1;
                        _2955 = _2956;
                        _2958 = _2959;
                        continue;
                    }
                    int _2985 = int(capsuleParts[_2958].x);
                    int _2988 = int(capsuleParts[_2958].y);
                    float _2990;
                    _2990 = _2955;
                    float _2991;
                    int _2993 = _2985;
                    for (;;)
                    {
                        bool _3002;
                        if (_2993 < (_2985 + _2988))
                        {
                            _3002 = _2993 < 96;
                        }
                        else
                        {
                            _3002 = false;
                        }
                        if (_3002)
                        {
                            float _3067;
                            do
                            {
                                vec3 _3010 = capsuleFrom[_2993].xyz - pass_TEXCOORD0;
                                vec3 _3014 = capsuleTo[_2993].xyz - capsuleFrom[_2993].xyz;
                                float _3016 = max(dot(_3014, _3014), 9.9999999392252902907785028219223e-09);
                                float _3017 = dot(_396, _3014);
                                float _3019 = dot(_3014, _3010);
                                float _3021 = _3016 - (_3017 * _3017);
                                vec3 _3026 = _3010 + (_3014 * clamp((-_3019) / _3016, 0.0, 1.0));
                                if (dot(_3026, _3026) < ((2.25 * capsuleFrom[_2993].w) * capsuleFrom[_2993].w))
                                {
                                    _3067 = 1.0;
                                    break;
                                }
                                float _3042;
                                if (_3021 > 9.9999999392252902907785028219223e-09)
                                {
                                    _3042 = clamp(((dot(_396, _3010) * _3016) - (_3017 * _3019)) / _3021, 0.0, 10000.0);
                                }
                                else
                                {
                                    _3042 = 0.0;
                                }
                                vec3 _3048 = _3010 + (_3014 * clamp(((_3017 * _3042) - _3019) / _3016, 0.0, 1.0));
                                float _3050 = clamp(dot(_396, _3048), 0.0, 10000.0);
                                float _3051 = max(_3050, capsuleFrom[_2993].w);
                                float _3055 = length(_3048 - (_396 * _3050)) / _3051;
                                float _3056 = capsuleFrom[_2993].w / _3051;
                                _3067 = 1.0 - clamp((min(_3055 + _3056, _2953) - max(_3055 - _3056, -_2953)) / (2.0 * _2953), 0.0, 1.0);
                                break;
                            } while(false);
                            _2991 = _2990 * _3067;
                            _2990 = _2991;
                            _2993++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2956 = _2990;
                    int _2959 = _2958 + 1;
                    _2955 = _2956;
                    _2958 = _2959;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _3069 = _2906 * _2955;
        }
        else
        {
            _3069 = _2906;
        }
        float _3114;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _3114 = 1.0;
                break;
            }
            vec2 _3091 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _3093 = abs(_3091 - vec2(0.5));
            _3114 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _3091, 0.0).x, clamp((0.5 - max(_3093.x, _3093.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _3118 = dot(_1024, _396);
        float _3119 = clamp(_3118, 0.0, 1.0);
        vec3 _3121 = normalize(_396 + _928);
        float _3123 = clamp(dot(_1024, _3121), 0.0, 1.0);
        float _3126 = _1087 * _1087;
        float _3127 = _3126 * _3126;
        float _3131 = (((_3123 * _3127) - _3123) * _3123) + 1.0;
        float _3133 = _3126 / clamp(_3126, 0.0, 1.0);
        float _3139 = 1.0 - _3127;
        _3172 = _2198 + ((_1325 * ((_3069 * _3114) * _823)) * (((sunColor * _3119) * (_1089 + ((_1328 + ((vec3(_1993) - _1328) * pow(1.0 - clamp(dot(_928, _3121), 0.0, 1.0), 5.0))) * min((((_3127 / (_3131 * _3131)) * _3133) * _3133) * (0.5 / max((_3119 * sqrt(((_1098 * _1098) * _3139) + _3127)) + (_1098 * sqrt(((_3119 * _3119) * _3139) + _3127)), 9.9999997473787516355514526367188e-05)), 64.0)))) + ((sunColor * _1089) * (surfaceGlow.w * clamp(-_3118, 0.0, 1.0)))));
    }
    else
    {
        _3172 = _2198;
    }
    vec3 _3174;
    _3174 = _3172;
    vec3 _3175;
    int _3177 = 0;
    for (;;)
    {
        bool _3187;
        if (_3177 < 32)
        {
            _3187 = _3177 < lightCount;
        }
        else
        {
            _3187 = false;
        }
        if (_3187)
        {
            int _3199 = int(lightColor[_3177].w);
            int _3200 = _3199 & 3;
            int _3203 = ((_3199 >> 2) & 15) - 1;
            bvec3 _3214 = bvec3((_3199 & 64) != 0);
            vec3 _3215 = vec3(_3214.x ? vec3(0.0).x : _1089.x, _3214.y ? vec3(0.0).y : _1089.y, _3214.z ? vec3(0.0).z : _1089.z);
            vec3 _3686;
            do
            {
                if (_3200 == 2)
                {
                    vec3 _3469;
                    do
                    {
                        vec3 _3223 = lightPlace[_3177].xyz - pass_TEXCOORD0;
                        float _3224 = dot(_3223, lightAim[_3177].xyz);
                        float _3226 = dot(_3223, _3223);
                        bool _3232;
                        if ((-_3224) > 0.0)
                        {
                            _3232 = _3226 > (lightPlace[_3177].w * lightPlace[_3177].w);
                        }
                        else
                        {
                            _3232 = true;
                        }
                        if (_3232)
                        {
                            _3469 = vec3(0.0);
                            break;
                        }
                        vec3 _3239 = normalize(cross(lightAim[_3177].xyz, lightSide[_3177].xyz)) * lightSide[_3177].w;
                        vec3 _3240 = lightPlace[_3177].xyz - lightSide[_3177].xyz;
                        vec3 _3243 = normalize((_3240 - _3239) - pass_TEXCOORD0);
                        vec3 _3244 = lightPlace[_3177].xyz + lightSide[_3177].xyz;
                        vec3 _3247 = normalize((_3244 - _3239) - pass_TEXCOORD0);
                        vec3 _3250 = normalize((_3244 + _3239) - pass_TEXCOORD0);
                        vec3 _3253 = normalize((_3240 + _3239) - pass_TEXCOORD0);
                        float _3255 = dot(_3243, _3247);
                        float _3256 = abs(_3255);
                        float _3264 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _3256)) * _3256)) / (3.41759395599365234375 + ((4.1616725921630859375 + _3256) * _3256));
                        float _3275;
                        if (_3255 > 0.0)
                        {
                            _3275 = _3264;
                        }
                        else
                        {
                            _3275 = (0.5 * inversesqrt(max(1.0 - (_3255 * _3255), 1.0000000116860974230803549289703e-07))) - _3264;
                        }
                        float _3278 = dot(_3247, _3250);
                        float _3279 = abs(_3278);
                        float _3287 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _3279)) * _3279)) / (3.41759395599365234375 + ((4.1616725921630859375 + _3279) * _3279));
                        float _3298;
                        if (_3278 > 0.0)
                        {
                            _3298 = _3287;
                        }
                        else
                        {
                            _3298 = (0.5 * inversesqrt(max(1.0 - (_3278 * _3278), 1.0000000116860974230803549289703e-07))) - _3287;
                        }
                        float _3302 = dot(_3250, _3253);
                        float _3303 = abs(_3302);
                        float _3311 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _3303)) * _3303)) / (3.41759395599365234375 + ((4.1616725921630859375 + _3303) * _3303));
                        float _3322;
                        if (_3302 > 0.0)
                        {
                            _3322 = _3311;
                        }
                        else
                        {
                            _3322 = (0.5 * inversesqrt(max(1.0 - (_3302 * _3302), 1.0000000116860974230803549289703e-07))) - _3311;
                        }
                        float _3326 = dot(_3253, _3243);
                        float _3327 = abs(_3326);
                        float _3335 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _3327)) * _3327)) / (3.41759395599365234375 + ((4.1616725921630859375 + _3327) * _3327));
                        float _3346;
                        if (_3326 > 0.0)
                        {
                            _3346 = _3335;
                        }
                        else
                        {
                            _3346 = (0.5 * inversesqrt(max(1.0 - (_3326 * _3326), 1.0000000116860974230803549289703e-07))) - _3335;
                        }
                        vec3 _3348 = (((cross(_3243, _3247) * _3275) + (cross(_3247, _3250) * _3298)) + (cross(_3250, _3253) * _3322)) + (cross(_3253, _3243) * _3346);
                        vec3 _3355;
                        if (dot(_3348, _3223) < 0.0)
                        {
                            _3355 = -_3348;
                        }
                        else
                        {
                            _3355 = _3348;
                        }
                        float _3356 = length(_3355);
                        float _3364 = _3226 / (lightPlace[_3177].w * lightPlace[_3177].w);
                        float _3367 = clamp(1.0 - (_3364 * _3364), 0.0, 1.0);
                        float _3370 = (4.0 * length(lightSide[_3177].xyz)) * lightSide[_3177].w;
                        float _3377 = dot(_1541, lightAim[_3177].xyz);
                        float _3384;
                        if (_3377 < (-0.001000000047497451305389404296875))
                        {
                            _3384 = _3224 / _3377;
                        }
                        else
                        {
                            _3384 = sqrt(_3226);
                        }
                        vec3 _3387 = (pass_TEXCOORD0 + (_1541 * _3384)) - lightPlace[_3177].xyz;
                        vec3 _3402 = ((lightPlace[_3177].xyz + (lightSide[_3177].xyz * clamp(dot(_3387, lightSide[_3177].xyz) / max(dot(lightSide[_3177].xyz, lightSide[_3177].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_3239 * clamp(dot(_3387, _3239) / max(dot(_3239, _3239), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _3404 = max(length(_3402), 0.001000000047497451305389404296875);
                        vec3 _3406 = vec3(_3404);
                        vec3 _3414 = _3402 / _3406;
                        float _3421 = clamp(dot(_1024, _3414), 0.0, 1.0);
                        vec3 _3423 = normalize(_3414 + _928);
                        float _3425 = clamp(dot(_1024, _3423), 0.0, 1.0);
                        float _3428 = _1087 * _1087;
                        float _3429 = _3428 * _3428;
                        float _3433 = (((_3425 * _3429) - _3425) * _3425) + 1.0;
                        float _3436 = _3428 / clamp(_3428 + clamp((sqrt(_3370) * 0.25) / _3404, 0.0, 1.0), 0.0, 1.0);
                        float _3442 = 1.0 - _3429;
                        vec3 _3467 = (((((_3215 * lightColor[_3177].xyz) * max(((_3356 * _3356) + dot(_1024, _3355)) / (_3356 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_3370, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_3177].xyz * clamp(dot((-_3402) / _3406, lightAim[_3177].xyz), 0.0, 1.0)) / vec3(max(_3404 * _3404, 0.00999999977648258209228515625))) * _3421) * ((_1328 + ((vec3(_1993) - _1328) * pow(1.0 - clamp(dot(_928, _3423), 0.0, 1.0), 5.0))) * min((((_3429 / (_3433 * _3433)) * _3436) * _3436) * (0.5 / max((_3421 * sqrt(((_1098 * _1098) * _3442) + _3429)) + (_1098 * sqrt(((_3421 * _3421) * _3442) + _3429)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _3367;
                        _3469 = _3467 * _3367;
                        break;
                    } while(false);
                    _3686 = _3469;
                    break;
                }
                vec3 _3470 = lightPlace[_3177].xyz - pass_TEXCOORD0;
                float _3471 = dot(_3470, _3470);
                bool _3472 = _3200 == 3;
                float _3479;
                if (_3472)
                {
                    _3479 = max(length(lightSide[_3177].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _3479 = 0.0;
                }
                float _3480 = lightPlace[_3177].w + _3479;
                if (_3471 > (_3480 * _3480))
                {
                    _3686 = vec3(0.0);
                    break;
                }
                vec3 _3531;
                float _3532;
                vec3 _3533;
                if (_3472)
                {
                    vec3 _3489 = lightSide[_3177].xyz / vec3(_3479);
                    float _3490 = dot(_3470, _3489);
                    float _3497 = max(sqrt(max(_3471 - (_3490 * _3490), 0.0)), max(lightAim[_3177].w, 0.0500000007450580596923828125));
                    vec3 _3501 = lightPlace[_3177].xyz + (_3489 * clamp(-_3490, -_3479, _3479));
                    vec3 _3502 = _3501 - pass_TEXCOORD0;
                    float _3518 = dot(lightSide[_3177].xyz, _1541);
                    _3531 = lightPlace[_3177].xyz + (lightSide[_3177].xyz * clamp(((dot(_1541, _3470) * _3518) - dot(_3470, lightSide[_3177].xyz)) / max(dot(lightSide[_3177].xyz, lightSide[_3177].xyz) - (_3518 * _3518), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _3532 = ((atan((_3479 + _3490) / _3497) + atan((_3479 - _3490) / _3497)) / ((2.0 * _3479) * _3497)) * max(dot(_3502, _3502), max(lightAim[_3177].w * lightAim[_3177].w, 0.00999999977648258209228515625));
                    _3533 = _3501;
                }
                else
                {
                    _3531 = lightPlace[_3177].xyz;
                    _3532 = 1.0;
                    _3533 = lightPlace[_3177].xyz;
                }
                vec3 _3534 = _3533 - pass_TEXCOORD0;
                float _3535 = dot(_3534, _3534);
                float _3537 = _3535 / (lightPlace[_3177].w * lightPlace[_3177].w);
                float _3540 = clamp(1.0 - (_3537 * _3537), 0.0, 1.0);
                vec3 _3547 = (lightColor[_3177].xyz * ((_3540 * _3540) / max(_3535, max(lightAim[_3177].w * lightAim[_3177].w, 0.00999999977648258209228515625)))) * _3532;
                vec3 _3550 = _3534 * inversesqrt(max(_3535, 9.9999999747524270787835121154785e-07));
                vec3 _3563;
                if (_3200 == 1)
                {
                    float _3560 = clamp((dot(-_3550, lightAim[_3177].xyz) - lightSide[_3177].x) * lightSide[_3177].y, 0.0, 1.0);
                    _3563 = _3547 * (_3560 * _3560);
                }
                else
                {
                    _3563 = _3547;
                }
                bool _3568;
                if (lightAim[_3177].w <= 0.0)
                {
                    _3568 = _3200 != 3;
                }
                else
                {
                    _3568 = false;
                }
                if (_3568)
                {
                    float _3572 = clamp(dot(_1024, _3550), 0.0, 1.0);
                    vec3 _3574 = normalize(_3550 + _928);
                    float _3576 = clamp(dot(_1024, _3574), 0.0, 1.0);
                    float _3579 = _1087 * _1087;
                    float _3580 = _3579 * _3579;
                    float _3584 = (((_3576 * _3580) - _3576) * _3576) + 1.0;
                    float _3586 = _3579 / clamp(_3579, 0.0, 1.0);
                    float _3592 = 1.0 - _3580;
                    _3686 = (_3563 * _3572) * (_3215 + ((_1328 + ((vec3(_1993) - _1328) * pow(1.0 - clamp(dot(_928, _3574), 0.0, 1.0), 5.0))) * min((((_3580 / (_3584 * _3584)) * _3586) * _3586) * (0.5 / max((_3572 * sqrt(((_1098 * _1098) * _3592) + _3580)) + (_1098 * sqrt(((_3572 * _3572) * _3592) + _3580)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _3617 = _3531 - pass_TEXCOORD0;
                vec3 _3620 = (_1541 * dot(_3617, _1541)) - _3617;
                vec3 _3627 = _3617 + (_3620 * clamp(lightAim[_3177].w * inversesqrt(max(dot(_3620, _3620), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _3629 = max(length(_3627), 0.001000000047497451305389404296875);
                vec3 _3635 = _3627 / vec3(_3629);
                float _3640 = clamp(dot(_1024, _3635), 0.0, 1.0);
                vec3 _3642 = normalize(_3635 + _928);
                float _3644 = clamp(dot(_1024, _3642), 0.0, 1.0);
                float _3647 = _1087 * _1087;
                float _3648 = _3647 * _3647;
                float _3652 = (((_3644 * _3648) - _3644) * _3644) + 1.0;
                float _3655 = _3647 / clamp(_3647 + clamp((lightAim[_3177].w * 0.5) / _3629, 0.0, 1.0), 0.0, 1.0);
                float _3661 = 1.0 - _3648;
                _3686 = ((_3563 * clamp(dot(_1024, _3550), 0.0, 1.0)) * _3215) + ((_3563 * _3640) * ((_1328 + ((vec3(_1993) - _1328) * pow(1.0 - clamp(dot(_928, _3642), 0.0, 1.0), 5.0))) * min((((_3648 / (_3652 * _3652)) * _3655) * _3655) * (0.5 / max((_3640 * sqrt(((_1098 * _1098) * _3661) + _3648)) + (_1098 * sqrt(((_3640 * _3640) * _3661) + _3648)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _3693;
            if (_3203 >= 0)
            {
                _3693 = any(greaterThan(_3686, _3174 * 0.00999999977648258209228515625));
            }
            else
            {
                _3693 = false;
            }
            vec3 _4008;
            if (_3693)
            {
                float _4006;
                do
                {
                    vec3 _3833 = pass_TEXCOORD0 - lightPlace[_3177].xyz;
                    float _3842 = ((2.0 * lightShadowPlace[_3203].w) * length(_3833)) / (lightShadowPlace[_3203].z / lightShadowTexel);
                    vec3 _3852 = _3833 + ((_1024 * _3842) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_1024, -normalize(_3833)), 0.0, 1.0)))));
                    bool _3858;
                    if (_3200 != 0)
                    {
                        _3858 = _3200 == 3;
                    }
                    else
                    {
                        _3858 = true;
                    }
                    vec3 _3936;
                    vec2 _3937;
                    if (_3858)
                    {
                        int _3927;
                        vec3 _3928;
                        do
                        {
                            vec3 _3876 = abs(_3852);
                            float _3877 = _3876.x;
                            float _3878 = _3876.y;
                            bool _3884;
                            if (_3877 >= _3878)
                            {
                                _3884 = _3877 >= _3876.z;
                            }
                            else
                            {
                                _3884 = false;
                            }
                            if (_3884)
                            {
                                bool _3888 = _3852.x > 0.0;
                                float _3896;
                                if (_3888)
                                {
                                    _3896 = _3852.z;
                                }
                                else
                                {
                                    _3896 = -_3852.z;
                                }
                                _3927 = _3888 ? 0 : 1;
                                _3928 = vec3(_3896, _3852.y, _3877);
                                break;
                            }
                            float _3899 = _3876.z;
                            if (_3878 >= _3899)
                            {
                                bool _3904 = _3852.y > 0.0;
                                float _3912;
                                if (_3904)
                                {
                                    _3912 = _3852.x;
                                }
                                else
                                {
                                    _3912 = -_3852.x;
                                }
                                _3927 = _3904 ? 2 : 3;
                                _3928 = vec3(_3912, _3852.z, _3878);
                                break;
                            }
                            bool _3916 = _3852.z > 0.0;
                            float _3924;
                            if (_3916)
                            {
                                _3924 = -_3852.x;
                            }
                            else
                            {
                                _3924 = _3852.x;
                            }
                            _3927 = _3916 ? 4 : 5;
                            _3928 = vec3(_3924, _3852.y, _3899);
                            break;
                        } while(false);
                        _3936 = _3928;
                        _3937 = lightShadowPlace[_3203].xy + (vec2(float(_3927 - 3 * (_3927 / 3)), float(_3927 / 3)) * lightShadowPlace[_3203].z);
                    }
                    else
                    {
                        bvec3 _3865 = bvec3(abs(lightAim[_3177].y) > 0.9900000095367431640625);
                        vec3 _3868 = normalize(cross(lightAim[_3177].xyz, vec3(_3865.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _3865.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _3865.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _3936 = vec3(dot(_3852, _3868), dot(_3852, cross(_3868, lightAim[_3177].xyz)), dot(_3852, lightAim[_3177].xyz));
                        _3937 = lightShadowPlace[_3203].xy;
                    }
                    if (_3936.z <= 0.0500000007450580596923828125)
                    {
                        _4006 = 1.0;
                        break;
                    }
                    vec2 _3947 = ((_3936.xy / vec2(_3936.z * lightShadowPlace[_3203].w)) * 0.5) + vec2(0.5);
                    bool _3955;
                    if (!any(lessThan(_3947, vec2(0.0))))
                    {
                        _3955 = any(greaterThan(_3947, vec2(1.0)));
                    }
                    else
                    {
                        _3955 = true;
                    }
                    if (_3955)
                    {
                        _4006 = 1.0;
                        break;
                    }
                    float _3965 = (lightPlace[_3177].w / (lightPlace[_3177].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_3936.z - (_3842 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _3966 = vec2(lightShadowTexel);
                    vec2 _3967 = _3937 + _3966;
                    vec2 _3970 = (_3937 + vec2(lightShadowPlace[_3203].z)) - _3966;
                    vec2 _3972 = _3937 + (_3947 * lightShadowPlace[_3203].z);
                    float _3973 = lightShadowTexel * 1.7000000476837158203125;
                    float _3981;
                    _3981 = textureLod(lightShadowMap, vec3(clamp(_3972, _3967, _3970), _3965), 0.0) * 1.5;
                    for (int _3984 = 0; _3984 < 8; )
                    {
                        float _3990 = (float(_3984) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _3981 += textureLod(lightShadowMap, vec3(clamp(_3972 + ((vec2(cos(_3990), sin(_3990)) * (((_3984 - 2 * (_3984 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _3973), _3967, _3970), _3965), 0.0);
                        _3984++;
                        continue;
                    }
                    _4006 = _3981 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _4008 = _3686 * _4006;
            }
            else
            {
                bool _3702;
                if ((_3199 >= 128) ? _1409 : false)
                {
                    _3702 = any(greaterThan(_3686, vec3(0.0)));
                }
                else
                {
                    _3702 = false;
                }
                vec3 _3828;
                if (_3702)
                {
                    vec3 _3705 = lightPlace[_3177].xyz - pass_TEXCOORD0;
                    float _3707 = max(length(_3705), 0.001000000047497451305389404296875);
                    vec3 _3709 = _3705 / vec3(_3707);
                    float _3712 = max(max(lightAim[_3177].w, 0.0199999995529651641845703125) / _3707, 0.00200000009499490261077880859375);
                    float _3714;
                    _3714 = 1.0;
                    float _3715;
                    int _3717 = 0;
                    for (;;)
                    {
                        bool _3725;
                        if (_3717 < 16)
                        {
                            _3725 = _3717 < capsuleCount;
                        }
                        else
                        {
                            _3725 = false;
                        }
                        if (_3725)
                        {
                            vec3 _3730 = capsuleBodies[_3717].xyz - pass_TEXCOORD0;
                            vec3 _3734 = _3730 - (_3709 * clamp(dot(_3730, _3709), 0.0, _3707));
                            if (dot(_3734, _3734) > (capsuleParts[_3717].z * capsuleParts[_3717].z))
                            {
                                _3715 = _3714;
                                int _3718 = _3717 + 1;
                                _3714 = _3715;
                                _3717 = _3718;
                                continue;
                            }
                            int _3744 = int(capsuleParts[_3717].x);
                            int _3747 = int(capsuleParts[_3717].y);
                            float _3749;
                            _3749 = _3714;
                            float _3750;
                            int _3752 = _3744;
                            for (;;)
                            {
                                bool _3761;
                                if (_3752 < (_3744 + _3747))
                                {
                                    _3761 = _3752 < 96;
                                }
                                else
                                {
                                    _3761 = false;
                                }
                                if (_3761)
                                {
                                    float _3826;
                                    do
                                    {
                                        vec3 _3769 = capsuleFrom[_3752].xyz - pass_TEXCOORD0;
                                        vec3 _3773 = capsuleTo[_3752].xyz - capsuleFrom[_3752].xyz;
                                        float _3775 = max(dot(_3773, _3773), 9.9999999392252902907785028219223e-09);
                                        float _3776 = dot(_3709, _3773);
                                        float _3778 = dot(_3773, _3769);
                                        float _3780 = _3775 - (_3776 * _3776);
                                        vec3 _3785 = _3769 + (_3773 * clamp((-_3778) / _3775, 0.0, 1.0));
                                        if (dot(_3785, _3785) < ((2.25 * capsuleFrom[_3752].w) * capsuleFrom[_3752].w))
                                        {
                                            _3826 = 1.0;
                                            break;
                                        }
                                        float _3801;
                                        if (_3780 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _3801 = clamp(((dot(_3709, _3769) * _3775) - (_3776 * _3778)) / _3780, 0.0, _3707);
                                        }
                                        else
                                        {
                                            _3801 = 0.0;
                                        }
                                        vec3 _3807 = _3769 + (_3773 * clamp(((_3776 * _3801) - _3778) / _3775, 0.0, 1.0));
                                        float _3809 = clamp(dot(_3709, _3807), 0.0, _3707);
                                        float _3810 = max(_3809, capsuleFrom[_3752].w);
                                        float _3814 = length(_3807 - (_3709 * _3809)) / _3810;
                                        float _3815 = capsuleFrom[_3752].w / _3810;
                                        _3826 = 1.0 - clamp((min(_3814 + _3815, _3712) - max(_3814 - _3815, -_3712)) / (2.0 * _3712), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _3750 = _3749 * _3826;
                                    _3749 = _3750;
                                    _3752++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _3715 = _3749;
                            int _3718 = _3717 + 1;
                            _3714 = _3715;
                            _3717 = _3718;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _3828 = _3686 * _3714;
                }
                else
                {
                    _3828 = _3686;
                }
                _4008 = _3828;
            }
            _3175 = _3174 + _4008;
            _3174 = _3175;
            _3177++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _4027;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _4020 = textureLod(texture5, _882, _389).xyz;
        _4027 = surfaceGlow.xyz * (_4020 * ((_4020 * ((_4020 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _4027 = surfaceGlow.xyz;
    }
    vec3 _4031 = (_3174 + _4027) * exposure;
    vec3 _4103;
    do
    {
        if (airHides.y <= 0.0)
        {
            _4103 = _4031;
            break;
        }
        float _4040 = max(length(_1101), 0.001000000047497451305389404296875);
        float _4042 = dot(_1101, _395) / _4040;
        float _4045 = airAhead * airAhead;
        float _4051 = inversesqrt(max((1.0 + _4045) - ((2.0 * airAhead) * _4042), 9.9999997473787516355514526367188e-05));
        float _4080 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _4083 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _4084 = _4083 - _4080;
        float _4098;
        if (abs(_4084) > 0.001000000047497451305389404296875)
        {
            _4098 = (exp(-_4080) - exp(-_4083)) / _4084;
        }
        else
        {
            _4098 = exp(-_4080);
        }
        _4103 = mix(((airEven * (1.0 + (_4042 * _4042))) + (airForward * ((((1.0 - _4045) * _4051) * _4051) * _4051))) + airAround, _4031, exp((-airHides) * (_4040 * _4098)));
        break;
    } while(false);
    vec3 _4141;
    if (isUnbounded != 0)
    {
        _4141 = _4103;
    }
    else
    {
        vec3 _4140;
        do
        {
            float _4116 = max(_4103.x, max(_4103.y, _4103.z));
            if (_4116 < 0.7599999904632568359375)
            {
                _4140 = _4103;
                break;
            }
            float _4122 = 1.0 - (0.0576000027358531951904296875 / (_4116 + (-0.519999980926513671875)));
            _4140 = mix(mix(vec3(_4122), (_4103 * _4122) / vec3(_4116), vec3(1.0 / ((0.1500000059604644775390625 * (_4116 - _4122)) + 1.0))), mix(_4103, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_4103, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _4103)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _4141 = _4140;
    }
    bool _4146;
    vec3 _4164;
    do
    {
        _4146 = mistAhead.w <= 0.0;
        if (_4146)
        {
            _4164 = viewPos;
            break;
        }
        vec3 _4151 = pass_TEXCOORD0 - mistEye;
        _4164 = mistEye + (_4151 * min(1.0 / max(dot(_4151, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _4236;
    do
    {
        if (fogThickness <= 0.0)
        {
            _4236 = _4141;
            break;
        }
        vec3 _4172 = pass_TEXCOORD0 - _4164;
        float _4177 = sqrt(dot(_4172, _4172) * dot(_395.xz, _395.xz));
        float _4186;
        if (_4177 > 9.9999997473787516355514526367188e-05)
        {
            _4186 = clamp(dot(_4172.xz, _395.xz) / _4177, 0.0, 1.0);
        }
        else
        {
            _4186 = 0.0;
        }
        float _4213 = max((_4164.y - fogFloor) * fogThinning, -4.0);
        float _4216 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _4217 = _4216 - _4213;
        float _4231;
        if (abs(_4217) > 0.001000000047497451305389404296875)
        {
            _4231 = (exp(-_4213) - exp(-_4216)) / _4217;
        }
        else
        {
            _4231 = exp(-_4213);
        }
        _4236 = mix(mix(fogColor, fogSunColor, vec3(_4186)) + (fogGlow * pow(clamp(dot(normalize(_4172), _395), 0.0, 1.0), 12.0)), _4141, vec3(exp(((-fogThickness) * length(_4172)) * _4231)));
        break;
    } while(false);
    vec3 _4370;
    do
    {
        if (_4146)
        {
            _4370 = _4236;
            break;
        }
        vec3 _4243 = pass_TEXCOORD0 - mistEye;
        float _4247 = dot(_4243, mistAhead.xyz);
        vec2 _4261 = vec2(0.5) + ((vec2(dot(_4243, mistAcross.xyz), dot(_4243, mistUpward.xyz)) * 0.5) / vec2(max(_4247, 9.9999997473787516355514526367188e-05)));
        float _4269 = sqrt(clamp(_4247 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _4272 = floor(_4269 + (-0.5));
        float _4273 = (_4269 - 1.0) - _4272;
        float _4274 = _4272 - 1.0;
        vec4 _4299;
        do
        {
            if (_4274 < 0.0)
            {
                _4299 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4289 = mistTile.xy * 0.5;
            _4299 = textureLod(mistMap, (vec2(_4274 - mistTile.z * trunc(_4274 / mistTile.z), floor(_4274 / mistTile.z)) + clamp(_4261, _4289, vec2(1.0) - _4289)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _4300 = 0.5 - _4273;
        float _4306 = min(_4272 + 1.0, mistUpward.w - 1.0);
        vec4 _4331;
        do
        {
            if (_4306 < 0.0)
            {
                _4331 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4321 = mistTile.xy * 0.5;
            _4331 = textureLod(mistMap, (vec2(_4306 - mistTile.z * trunc(_4306 / mistTile.z), floor(_4306 / mistTile.z)) + clamp(_4261, _4321, vec2(1.0) - _4321)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _4332 = 0.5 + _4273;
        vec4 _4360;
        do
        {
            if (_4272 < 0.0)
            {
                _4360 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4350 = mistTile.xy * 0.5;
            _4360 = textureLod(mistMap, (vec2(_4272 - mistTile.z * trunc(_4272 / mistTile.z), floor(_4272 / mistTile.z)) + clamp(_4261, _4350, vec2(1.0) - _4350)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _4365 = ((_4299 * ((0.5 * _4300) * _4300)) + (_4360 * (0.75 - (_4273 * _4273)))) + (_4331 * ((0.5 * _4332) * _4332));
        _4370 = (_4236 * _4365.w) + _4365.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_4370, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _912);
    gl_FragDepth = _826;
}
