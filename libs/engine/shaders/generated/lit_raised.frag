// Made from lit_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. f458b4bcab2d4eee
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
uniform vec4 waterLightPlaces[4];
uniform vec4 waterTiles[4];
uniform vec4 waterTakes[4];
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
    vec3 _393;
    vec3 _396;
    vec3 _397;
    float _398;
    vec2 _356 = dFdx(pass_TEXCOORD1);
    vec2 _357 = dFdy(pass_TEXCOORD1);
    float _360 = _356.x;
    float _361 = _357.y;
    float _363 = _356.y;
    float _364 = _357.x;
    float _369 = max(sqrt(abs((_360 * _361) - (_363 * _364))), 9.9999999392252902907785028219223e-09);
    float _374 = max(log2(_369 * surfaceRaise.w), 0.0);
    vec2 _381 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_369 * 1.5)))));
    float _386 = fract(52.98291778564453125 * fract(dot(_381 - vec2(4096.0) * trunc(_381 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _390 = floor(max(_374 - 0.5, 0.0) + _386);
    float _824;
    vec3 _825;
    float _826;
    float _827;
    vec2 _828;
    do
    {
        _393 = normalize(pass_TEXCOORD3);
        float _394 = length(pass_TEXCOORD6);
        _396 = sunDirection;
        _397 = normalize(_396);
        _398 = dot(_397, _393);
        float _404 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _394);
        vec3 _406 = pass_TEXCOORD6 / vec3(_394);
        float _407 = dot(_406, _393);
        float _408 = max(_407, 0.119999997317790985107421875);
        float _413 = _404 * mix(1.0, 0.4000000059604644775390625, smoothstep(3.0, 12.0, _394 / sqrt(_408)));
        float _484;
        SPIRV_CROSS_BRANCH
        if (_413 < 1.0)
        {
            vec2 _473;
            do
            {
                if (surfaceDetail.y <= 1.0)
                {
                    _473 = pass_TEXCOORD1;
                    break;
                }
                vec2 _426 = floor(pass_TEXCOORD1);
                vec4 _432 = vec4(_426, _426 + vec2(1.0));
                uvec4 _438 = uvec4(_432 - (floor(_432 / vec4(surfaceDetail.y)) * surfaceDetail.y));
                uvec4 _443 = (_438.xzxz * uvec4(2654435761u)) + (_438.yyww * uvec4(2246822519u));
                uvec4 _446 = (_443 ^ (_443 >> uvec4(15u))) * uvec4(739982445u);
                uint _462 = (2u * ((((_446.x >> 31u) + ((_446.y >> 31u) << 1u)) + ((_446.z >> 31u) << 2u)) + ((_446.w >> 31u) << 3u))) & 31u;
                _473 = ((vec2(float((825968358u >> _462) & 3u), float((259139418u >> _462) & 3u)) + pass_TEXCOORD1) - _426) * 0.25;
                break;
            } while(false);
            _484 = textureLod(texture2, _473, _390).w / max(textureLod(texture2, pass_TEXCOORD1, 20.0).w, 0.0500000007450580596923828125);
        }
        else
        {
            _484 = 1.0;
        }
        float _488 = clamp(1.0 + (1.5 * (_484 - 1.0)), 0.300000011920928955078125, 1.7000000476837158203125);
        float _489 = 1.39999997615814208984375 * _488;
        float _492 = (1.39999997615814208984375 * mix(0.75, 1.10000002384185791015625, clamp(_398, 0.0, 1.0))) * _488;
        if (_404 <= 0.0)
        {
            _824 = _492;
            _825 = vec3(0.0);
            _826 = _489;
            _827 = gl_FragCoord.z;
            _828 = pass_TEXCOORD1;
            break;
        }
        vec3 _496 = dFdx(pass_TEXCOORD0);
        vec3 _497 = dFdy(pass_TEXCOORD0);
        float _500 = surfaceRaise.x * _404;
        vec3 _504 = (_406 - (_393 * _407)) * (_500 / _408);
        float _505 = dot(_496, _496);
        float _506 = dot(_496, _497);
        float _507 = dot(_497, _497);
        float _511 = max((_505 * _507) - (_506 * _506), 1.0000000031710768509710513471353e-30);
        float _512 = dot(_504, _496);
        float _514 = dot(_504, _497);
        vec2 _524 = (_356 * (((_507 * _512) - (_506 * _514)) / _511)) + (_357 * (((_505 * _514) - (_506 * _512)) / _511));
        vec2 _531 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _536 = dot(_531, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _541 = dot(vec2(-_531.y, _531.x), pass_TEXCOORD0.xz);
        vec3 _563 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _536) + (0.100000001490116119384765625 * _541))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _536) - (0.23000000417232513427734375 * _541)) + 1.7000000476837158203125)))));
        vec3 _566 = _563 - (_393 * dot(_563, _393));
        float _567 = dot(_566, _496);
        float _569 = dot(_566, _497);
        vec2 _580 = ((_356 * (((_507 * _567) - (_506 * _569)) / _511)) + (_357 * (((_505 * _569) - (_506 * _567)) / _511))) * _404;
        float _597 = floor(max((0.5 * (max(log2(max(min(length(_356), length(_357)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _374)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _386);
        int _604 = int(max(surfaceBend.w * clamp(2.0 / _394, 0.0, 1.0), 3.0));
        float _609 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _393)) / max(_500, 9.9999997473787516355514526367188e-06), 1.0);
        float _610 = length(_524);
        float _616 = 24.0 / max((_610 + (2.0 * length(_580))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _620 = ((_610 * surfaceDetail.w) / exp2(_597)) * 1.39999997615814208984375;
        float _625 = 0.5 * float((_604 - 1) * (_604 + 2));
        float _630;
        _630 = _609;
        float _628;
        float _632;
        int _634;
        float _636;
        float _693;
        float _694;
        float _695;
        float _627 = _625;
        float _631 = _609;
        int _633 = 0;
        float _635 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_633 < _604)
            {
                vec4 _652 = textureLod(texture1, ((pass_TEXCOORD1 + (_524 * _631)) - ((_580 * _631) * _631)) / vec2(surfaceDetail.y), _597);
                _636 = clamp(sqrt((_630 - _631) * _620) - 1.0, 0.0, 1.0);
                if ((_652.w + ((_652.w * (1.0 - _652.w)) * _636)) >= _631)
                {
                    _693 = _636;
                    _694 = _652.w;
                    _695 = _631;
                    break;
                }
                vec3 _670 = min(max(vec3(_631) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _652.xyz * _616);
                _634 = _633 + 1;
                float _689;
                if (_634 < _604)
                {
                    _689 = max(_631 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_633 + 2) * (0.5 + _386)) / _627, 1.0);
                }
                else
                {
                    _689 = _631;
                }
                _632 = _631 - max(max(_670.x, max(_670.y, _670.z)), _689);
                _628 = _627 - float(_633 + 2);
                _627 = _628;
                _630 = _631;
                _631 = _632;
                _633 = _634;
                _635 = _636;
                continue;
            }
            else
            {
                _693 = _635;
                _694 = 0.0;
                _695 = 0.0;
                break;
            }
        }
        float _700;
        float _702;
        _700 = _694;
        _702 = _695;
        float _697 = _630;
        int _704 = 0;
        SPIRV_CROSS_LOOP
        for (; _704 < 2; )
        {
            float _708 = _697 + _702;
            float _709 = 0.5 * _708;
            vec4 _722 = textureLod(texture1, ((pass_TEXCOORD1 + (_524 * _709)) - ((_580 * _709) * _709)) / vec2(surfaceDetail.y), _597);
            float _723 = _722.w;
            bool _728 = (_723 + ((_723 * (1.0 - _723)) * _693)) >= _709;
            _697 = _728 ? _697 : _709;
            _700 = _728 ? _723 : _700;
            _702 = _728 ? _709 : _702;
            _704++;
            continue;
        }
        vec2 _730 = pass_TEXCOORD1 + (_524 * _702);
        float _731 = min(_700, _702);
        int _733 = max((_604 / 5), 1);
        float _797;
        do
        {
            bool _740;
            if (_398 > 0.0199999995529651641845703125)
            {
                _740 = _731 > 0.980000019073486328125;
            }
            else
            {
                _740 = true;
            }
            if (_740)
            {
                _797 = 1.0;
                break;
            }
            vec3 _744 = _397 - (_393 * _398);
            vec3 _746 = _744 * (surfaceRaise.x / _398);
            float _747 = dot(_746, _496);
            float _749 = dot(_746, _497);
            vec2 _759 = (_356 * (((_507 * _747) - (_506 * _749)) / _511)) + (_357 * (((_505 * _749) - (_506 * _747)) / _511));
            float _765 = min(1.0 - _731, (0.5 * _398) / max(length(_744), 0.00999999977648258209228515625));
            float _767;
            _767 = 0.0;
            SPIRV_CROSS_LOOP
            for (int _770 = 1; _770 <= _733; )
            {
                float _777 = (_765 * float(_770)) / float(_733);
                float _778 = _731 + _777;
                _767 = max(_767, clamp((textureLod(texture1, ((_730 + (_759 * _777)) - ((_580 * _778) * _778)) / vec2(surfaceDetail.y), _597).w - _778) * 3.0, 0.0, 1.0));
                _770++;
                continue;
            }
            _797 = 1.0 - _767;
            break;
        } while(false);
        float _809 = min(((0.5 * (_731 + _702)) * _500) / (_408 * _394), 0.89999997615814208984375);
        float _810 = 0.5 * _809;
        _824 = mix(_492, _797 * mix(surfaceRaise.y, 1.10000002384185791015625, _731), _413);
        _825 = pass_TEXCOORD7 * _810;
        _826 = mix(_489, _731, _413);
        _827 = gl_FragCoord.z + (((_810 / (1.0 - _809)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _828 = _730 - ((_580 * _702) * _702);
        break;
    } while(false);
    vec2 _883;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _883 = _828;
            break;
        }
        vec2 _836 = floor(_828);
        vec4 _842 = vec4(_836, _836 + vec2(1.0));
        uvec4 _848 = uvec4(_842 - (floor(_842 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _853 = (_848.xzxz * uvec4(2654435761u)) + (_848.yyww * uvec4(2246822519u));
        uvec4 _856 = (_853 ^ (_853 >> uvec4(15u))) * uvec4(739982445u);
        uint _872 = (2u * ((((_856.x >> 31u) + ((_856.y >> 31u) << 1u)) + ((_856.z >> 31u) << 2u)) + ((_856.w >> 31u) << 3u))) & 31u;
        _883 = ((vec2(float((825968358u >> _872) & 3u), float((259139418u >> _872) & 3u)) + _828) - _836) * 0.25;
        break;
    } while(false);
    vec4 _887 = textureLod(texture0, _883, _390);
    vec3 _892 = textureLod(texture0, _883, 20.0).xyz;
    vec4 _912 = (vec4(max(_892 + ((_887.xyz - _892) * (1.0 + clamp((_374 - 1.5) * 0.25, 0.0, 1.0))), _892 * 0.300000011920928955078125), _887.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _913 = _912.w;
    if (_913 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _919 = _912.xyz;
    vec3 _924 = _919 * ((_919 * ((_919 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _929 = normalize(pass_TEXCOORD6);
    float _931 = clamp(5.0 - _374, 0.0, 1.0);
    float _944;
    if ((surfaceMaps & 1) != 0)
    {
        _944 = surfaceNumbers.x * textureLod(texture1, _883, _390).x;
    }
    else
    {
        _944 = surfaceNumbers.x;
    }
    bool _950;
    if ((surfaceMaps & 4) != 0)
    {
        _950 = _931 > 0.0;
    }
    else
    {
        _950 = false;
    }
    float _960;
    if (_950)
    {
        _960 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _883, _390).x, _931);
    }
    else
    {
        _960 = surfaceNumbers.y;
    }
    float _970;
    if ((surfaceMaps & 8) != 0)
    {
        _970 = textureLod(texture4, _883, _390).x;
    }
    else
    {
        _970 = 1.0;
    }
    bool _980;
    if ((surfaceMaps & 2) != 0)
    {
        _980 = _931 > 0.0;
    }
    else
    {
        _980 = false;
    }
    vec3 _1025;
    if (_980)
    {
        float _985 = surfaceNumbers.z * _931;
        vec3 _994 = ((textureLod(texture2, _883, _390).xyz * 2.0) - vec3(1.0)) * vec3(_985, _985, 1.0);
        vec3 _995 = dFdx(pass_TEXCOORD0);
        vec3 _997 = cross(dFdy(pass_TEXCOORD0), _393);
        vec3 _998 = cross(_393, _995);
        vec3 _1001 = (_997 * _360) + (_998 * _364);
        vec3 _1004 = (_997 * _363) + (_998 * _361);
        float _1013 = inversesqrt(max(max(dot(_1001, _1001), dot(_1004, _1004)), 9.9999996826552253889678874634872e-21)) * ((dot(_995, _997) < 0.0) ? (-1.0) : 1.0);
        _1025 = normalize((((_1001 * _1013) * _994.x) - ((_1004 * _1013) * _994.y)) + (_393 * _994.z));
    }
    else
    {
        _1025 = _393;
    }
    vec3 _1073;
    float _1074;
    if (surfaceWetness > 0.0)
    {
        vec3 _1031 = pass_TEXCOORD0 * 9.0;
        float _1032 = _1031.x;
        float _1033 = _1031.z;
        float _1041 = _1031.y;
        float _1066 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_1032 + (2.099999904632568359375 * sin(_1033 * 0.699999988079071044921875))) + sin((_1033 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_1032 * 0.800000011920928955078125) + _1041)))) + (0.5 * sin(((_1032 + _1033) * 2.900000095367431640625) + (_1041 * 2.0)))) * 0.01200000010430812835693359375)));
        _1073 = _924 * mix(1.0, 0.5, _1066 * (1.0 - _944));
        _1074 = mix(_960, min(_960, 0.180000007152557373046875), _1066);
    }
    else
    {
        _1073 = _924;
        _1074 = _960;
    }
    float _1075 = clamp(_1074, 0.07999999821186065673828125, 1.0);
    vec3 _1076 = dFdx(_1025);
    vec3 _1077 = dFdy(_1025);
    float _1082 = _1075 * _1075;
    float _1088 = sqrt(sqrt(clamp((_1082 * _1082) + min(0.25 * (dot(_1076, _1076) + dot(_1077, _1077)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1090 = _1073 * (1.0 - _944);
    float _1099 = max(dot(_1025, _929), 0.001000000047497451305389404296875);
    vec3 _1102 = pass_TEXCOORD0 - viewPos;
    float _1105 = dot(_1102, viewForward);
    float _1163;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _1163 = 1.0;
            break;
        }
        vec2 _1120 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _1121 = floor(_1120);
        vec2 _1122 = _1120 - _1121;
        float _1124;
        float _1127;
        _1124 = 0.0;
        _1127 = 0.0;
        for (int _1129 = 0; _1129 < 4; )
        {
            vec2 _1137 = vec2(float(_1129 - 2 * (_1129 / 2)), float(_1129 / 2));
            vec4 _1146 = textureLod(nookMap, ((_1121 + _1137) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _1148 = mix(vec2(1.0) - _1122, _1122, _1137);
            float _1159 = ((_1148.x * _1148.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_1146.y - _1105) / max(_1105, 0.100000001490116119384765625)));
            _1124 += _1159;
            _1127 += (_1146.x * _1159);
            _1129++;
            continue;
        }
        _1163 = _1127 / _1124;
        break;
    } while(false);
    vec2 _1165 = dFdx(pass_TEXCOORD0.xz);
    vec2 _1166 = dFdy(pass_TEXCOORD0.xz);
    vec3 _1399;
    vec3 _1400;
    float _1401;
    do
    {
        vec4 _1170;
        vec4 _1173;
        int _1175;
        float _1177;
        float _1179;
        float _1181;
        _1170 = vec4(0.0);
        _1173 = vec4(0.0);
        _1175 = 0;
        _1177 = 0.0;
        _1179 = 0.0;
        _1181 = 1.0;
        vec4 _1171;
        vec4 _1174;
        int _1176;
        float _1178;
        float _1180;
        float _1182;
        for (int _1183 = 0; _1183 < 4; _1170 = _1171, _1173 = _1174, _1175 = _1176, _1177 = _1178, _1179 = _1180, _1181 = _1182, _1183++)
        {
            bool _1195;
            if (waterLightPlaces[_1183].z > 0.0)
            {
                _1195 = _1181 < 0.00999999977648258209228515625;
            }
            else
            {
                _1195 = true;
            }
            if (_1195)
            {
                break;
            }
            vec2 _1200 = (pass_TEXCOORD0.xz - waterLightPlaces[_1183].xy) * waterLightPlaces[_1183].z;
            if (all(lessThanEqual(abs(_1200 - vec2(0.5)), vec2(0.500500023365020751953125))))
            {
                vec4 _1221 = textureLod(waterLightMap, waterTiles[_1183].xy + clamp(_1200 * waterTiles[_1183].z, vec2(waterTiles[_1183].w), vec2(waterTiles[_1183].z - waterTiles[_1183].w)), 0.0);
                float _1222 = _1221.w;
                float _1234;
                if (_1222 >= 0.5)
                {
                    _1234 = ((_1221.y / _1222) + waterLightPlaces[_1183].w) - pass_TEXCOORD0.y;
                }
                else
                {
                    _1234 = 0.0;
                }
                float _1246;
                if (_1234 > 0.0)
                {
                    _1246 = (_1181 * clamp(_1221.z / _1222, 0.0, 1.0)) * clamp(_1234 * 12.0, 0.0, 1.0);
                }
                else
                {
                    _1246 = 0.0;
                }
                bool _1254 = _1246 > _1177;
                bvec4 _1255 = bvec4(_1254);
                _1171 = vec4(_1255.x ? waterLightPlaces[_1183].x : _1170.x, _1255.y ? waterLightPlaces[_1183].y : _1170.y, _1255.z ? waterLightPlaces[_1183].z : _1170.z, _1255.w ? waterLightPlaces[_1183].w : _1170.w);
                _1174 = _1173 + (waterTakes[_1183] * _1246);
                _1176 = _1254 ? _1183 : _1175;
                _1178 = max(_1177, _1246);
                _1180 = _1179 + (_1234 * _1246);
                _1182 = _1181 - _1246;
            }
            else
            {
                _1171 = _1170;
                _1174 = _1173;
                _1176 = _1175;
                _1178 = _1177;
                _1180 = _1179;
                _1182 = _1181;
            }
        }
        bool _1263;
        if (_1179 > 0.0)
        {
            _1263 = _1177 <= 0.0;
        }
        else
        {
            _1263 = true;
        }
        if (_1263)
        {
            _1399 = vec3(1.0);
            _1400 = vec3(1.0);
            _1401 = 1.0;
            break;
        }
        vec4 _1268 = _1173 / vec4(1.0 - _1181);
        vec3 _1276 = refract(-normalize(vec3(_397.x, max(_397.y, 0.0500000007450580596923828125), _397.z)), vec3(0.0, 1.0, 0.0), 0.750187575817108154296875);
        float _1278 = _1276.y;
        vec2 _1282 = pass_TEXCOORD0.xz + ((_1276.xz / vec2(_1278)) * _1179);
        vec4 _1313 = textureGrad(waterPatternMap, _1282 * vec2(0.4000000059604644775390625), _1165 * vec2(0.4000000059604644775390625), _1166 * vec2(0.4000000059604644775390625));
        float _1317 = log2(max(_1179 * 0.87999999523162841796875, 0.001000000047497451305389404296875) * 8.3333339691162109375);
        float _1318 = _1317 * 0.666666686534881591796875;
        float _1329 = _1313.w;
        float _1332 = _1313.x;
        float _1340 = log2(max(_1179, 0.001000000047497451305389404296875) * 8.3333339691162109375);
        float _1341 = _1340 * 0.666666686534881591796875;
        float _1362 = log2(max(_1179 * 1.13999998569488525390625, 0.001000000047497451305389404296875) * 8.3333339691162109375);
        float _1363 = _1362 * 0.666666686534881591796875;
        vec3 _1385 = max(mix(vec3(1.0), vec3((dot(_1313, clamp(vec4(1.0) - abs(vec4(_1318) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_1318 - 3.0, 0.0, 1.0) * _1329)) + (clamp(_1317 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _1332, clamp(_1179 * 7.3333339691162109375, 0.0, 1.0))), (dot(_1313, clamp(vec4(1.0) - abs(vec4(_1341) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_1341 - 3.0, 0.0, 1.0) * _1329)) + (clamp(_1340 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _1332, clamp(_1179 * 8.3333339691162109375, 0.0, 1.0))), (dot(_1313, clamp(vec4(1.0) - abs(vec4(_1363) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_1363 - 3.0, 0.0, 1.0) * _1329)) + (clamp(_1362 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _1332, clamp(_1179 * 9.50000095367431640625, 0.0, 1.0)))), vec3(_1268.w)), vec3(0.0));
        vec3 _1387 = _1268.xyz;
        _1399 = (_1385 * mix(1.0, textureLod(waterLightMap, waterTiles[_1175].xy + clamp(clamp((_1282 - _1170.xy) * _1170.z, vec2(0.0), vec2(1.0)) * waterTiles[_1175].z, vec2(waterTiles[_1175].w), vec2(waterTiles[_1175].z - waterTiles[_1175].w)), 0.0).x, clamp(_1179 * 10.0, 0.0, 1.0))) * exp(_1387 * (_1179 / _1278));
        _1400 = exp((_1387 * (-1.2000000476837158203125)) * _1179);
        _1401 = 1.0 - (0.89999997615814208984375 * clamp(_1179 * 100.0, 0.0, 1.0));
        break;
    } while(false);
    vec3 _1402 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1073, vec3(_944)) * _1401;
    bool _1404 = (surfaceMaps & 32) != 0;
    float _1409;
    if (_1404)
    {
        _1409 = mix(1.0, _1163, 0.5);
    }
    else
    {
        _1409 = _1163;
    }
    float _1410 = min(_970 * mix(surfaceRaise.y, 1.0, _826), _1409);
    vec3 _1411 = _1025 * _1025;
    bool _1413 = _1025.x < 0.0;
    float _1417 = _1411.x;
    bool _1420 = _1025.y < 0.0;
    float _1424 = _1411.y;
    bool _1428 = _1025.z < 0.0;
    float _1432 = _1411.z;
    vec3 _1435 = (((ambientCube[int(_1413)] * _1417) + (ambientCube[_1420 ? 3 : 2] * _1424)) + (ambientCube[_1428 ? 5 : 4] * _1432)).xyz;
    vec3 _1476;
    if (_1404)
    {
        vec3 _1442 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1443 = _393 * _393;
        _1476 = ((_1442 * _1442) * bakedRange) * clamp(_1435 / max((((ambientCube[int(_393.x < 0.0)] * _1443.x) + (ambientCube[(_393.y < 0.0) ? 3 : 2] * _1443.y)) + (ambientCube[(_393.z < 0.0) ? 5 : 4] * _1443.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _1476 = _1435;
    }
    bool _1483 = capsuleCount > 0;
    float _1612;
    if (_1483)
    {
        float _1487;
        _1487 = 0.0;
        float _1488;
        int _1490 = 0;
        for (;;)
        {
            bool _1498;
            if (_1490 < 16)
            {
                _1498 = _1490 < capsuleCount;
            }
            else
            {
                _1498 = false;
            }
            if (_1498)
            {
                vec3 _1503 = capsuleBodies[_1490].xyz - pass_TEXCOORD0;
                if (dot(_1503, _1503) > (capsuleBodies[_1490].w * capsuleBodies[_1490].w))
                {
                    _1488 = _1487;
                    int _1491 = _1490 + 1;
                    _1487 = _1488;
                    _1490 = _1491;
                    continue;
                }
                int _1513 = int(capsuleParts[_1490].x);
                int _1516 = int(capsuleParts[_1490].y);
                float _1518;
                _1518 = _1487;
                float _1519;
                int _1521 = _1513;
                for (;;)
                {
                    bool _1530;
                    if (_1521 < (_1513 + _1516))
                    {
                        _1530 = _1521 < 96;
                    }
                    else
                    {
                        _1530 = false;
                    }
                    if (_1530)
                    {
                        vec3 _1540 = ((capsuleFrom[_1521].xyz + capsuleTo[_1521].xyz) * 0.5) - pass_TEXCOORD0;
                        if (dot(_1540, _1540) < (capsuleTo[_1521].w * capsuleTo[_1521].w))
                        {
                            vec3 _1549 = capsuleFrom[_1521].xyz - pass_TEXCOORD0;
                            vec3 _1550 = capsuleTo[_1521].xyz - pass_TEXCOORD0;
                            vec3 _1551 = _1550 - _1549;
                            float _1553 = max(dot(_1551, _1551), 9.9999999392252902907785028219223e-09);
                            float _1556 = (-dot(_1549, _1551)) / _1553;
                            vec3 _1559 = _1549 + (_1551 * clamp(_1556, 0.0, 1.0));
                            float _1561 = max(length(_1559), capsuleFrom[_1521].w);
                            float _1566 = inversesqrt(_1553);
                            vec3 _1567 = _1551 * _1566;
                            float _1569 = max(length(_1549), capsuleFrom[_1521].w);
                            float _1571 = max(length(_1550), capsuleFrom[_1521].w);
                            float _1597 = capsuleTo[_1521].w - ((0.5 * _1553) * _1566);
                            _1519 = _1518 + ((clamp((((dot(_1025, _1549) / _1569) + (dot(_1025, _1550) / _1571)) + ((2.0 * dot(_1025, _1559)) / _1561)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1561) * _1561) / max(_1597 * _1597, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1521].w * capsuleFrom[_1521].w) / (_1561 * _1561)) + (((0.6366198062896728515625 * capsuleFrom[_1521].w) / max(length(_1549 + (_1551 * _1556)), capsuleFrom[_1521].w)) * abs((dot(_1550, _1567) / _1571) - (dot(_1549, _1567) / _1569)))));
                        }
                        else
                        {
                            _1519 = _1518;
                        }
                        _1518 = _1519;
                        _1521++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                _1488 = _1518;
                int _1491 = _1490 + 1;
                _1487 = _1488;
                _1490 = _1491;
                continue;
            }
            else
            {
                break;
            }
        }
        _1612 = _1410 * exp(-_1487);
    }
    else
    {
        _1612 = _1410;
    }
    vec3 _1613 = (_1476 * (1.0 + surfaceMoreSky)) * _1400;
    vec3 _1615 = reflect(-_929, _1025);
    float _1619 = clamp((_1088 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _1621 = min(floor(_1619), 4.0);
    vec4 _1623;
    _1623 = vec4(0.0);
    vec4 _1624;
    int _1626 = 0;
    for (;;)
    {
        bool _1636;
        if (_1626 < 4)
        {
            _1636 = _1626 < roomCount;
        }
        else
        {
            _1636 = false;
        }
        if (_1636)
        {
            vec3 _1645 = roomHigh[_1626].xyz - pass_TEXCOORD0;
            vec3 _1646 = min(pass_TEXCOORD0 - roomLow[_1626].xyz, _1645);
            float _1652 = min(_1646.x, min(_1646.y, _1646.z)) + 0.0500000007450580596923828125;
            float _1657 = clamp(_1652 * 2.857142925262451171875, 0.0, 1.0) + ((_1652 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1657 <= 0.0)
            {
                _1624 = _1623;
                int _1627 = _1626 + 1;
                _1623 = _1624;
                _1626 = _1627;
                continue;
            }
            float _1661 = _1615.x;
            float _1668;
            if (_1661 < 0.0)
            {
                _1668 = min(_1661, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1668 = max(_1661, 9.9999997473787516355514526367188e-06);
            }
            float _1669 = _1615.y;
            float _1676;
            if (_1669 < 0.0)
            {
                _1676 = min(_1669, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1676 = max(_1669, 9.9999997473787516355514526367188e-06);
            }
            float _1677 = _1615.z;
            float _1684;
            if (_1677 < 0.0)
            {
                _1684 = min(_1677, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1684 = max(_1677, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1685 = vec3(_1668, _1676, _1684);
            vec3 _1689 = max((roomLow[_1626].xyz - pass_TEXCOORD0) / _1685, _1645 / _1685);
            vec3 _1702 = normalize((pass_TEXCOORD0 + (_1685 * max(min(_1689.x, min(_1689.y, _1689.z)), 0.0))) - roomPlace[_1626].xyz);
            float _1704 = exp2(-_1621);
            vec2 _1707 = vec2(2.0, reflectionRows);
            float _1710 = reflectionSize * _1704;
            vec3 _1720 = _1702 / vec3((abs(_1702.x) + abs(_1702.y)) + abs(_1702.z));
            vec2 _1727 = vec2((_1720.x < 0.0) ? (-1.0) : 1.0, (_1720.z < 0.0) ? (-1.0) : 1.0);
            bool _1729 = _1720.y >= 0.0;
            vec2 _1738;
            if (_1729)
            {
                _1738 = _1720.xz;
            }
            else
            {
                _1738 = (vec2(1.0) - abs(_1720.zx)) * _1727;
            }
            float _1748 = float(_1626);
            float _1759 = exp2((-1.0) - _1621);
            float _1760 = reflectionSize * _1759;
            vec2 _1769;
            if (_1729)
            {
                _1769 = _1720.xz;
            }
            else
            {
                _1769 = (vec2(1.0) - abs(_1720.zx)) * _1727;
            }
            vec3 _1790 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1704), _1748) + ((((((_1738 * 0.5) + vec2(0.5)) * (_1710 - 2.0)) + vec2(1.0)) / vec2(_1710)) * _1704)) / _1707, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1759), _1748) + ((((((_1769 * 0.5) + vec2(0.5)) * (_1760 - 2.0)) + vec2(1.0)) / vec2(_1760)) * _1759)) / _1707, 0.0).xyz, vec3(_1619 - _1621));
            _1624 = _1623 + (vec4(_1790, 1.0) * _1657);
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
    vec4 _1811;
    if (_1623.w > 0.0)
    {
        _1811 = vec4(_1623.xyz / vec3(_1623.w), clamp(_1623.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1811 = vec4(0.0);
    }
    vec4 _1813;
    _1813 = vec4(0.0);
    vec4 _1814;
    int _1816 = 0;
    for (;;)
    {
        bool _1826;
        if (_1816 < 4)
        {
            _1826 = _1816 < roomCount;
        }
        else
        {
            _1826 = false;
        }
        if (_1826)
        {
            vec3 _1835 = roomHigh[_1816].xyz - pass_TEXCOORD0;
            vec3 _1836 = min(pass_TEXCOORD0 - roomLow[_1816].xyz, _1835);
            float _1842 = min(_1836.x, min(_1836.y, _1836.z)) + 0.0500000007450580596923828125;
            float _1847 = clamp(_1842 * 2.857142925262451171875, 0.0, 1.0) + ((_1842 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1847 <= 0.0)
            {
                _1814 = _1813;
                int _1817 = _1816 + 1;
                _1813 = _1814;
                _1816 = _1817;
                continue;
            }
            float _1856;
            if (_1413)
            {
                _1856 = min(_1025.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1856 = max(_1025.x, 9.9999997473787516355514526367188e-06);
            }
            float _1862;
            if (_1420)
            {
                _1862 = min(_1025.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1862 = max(_1025.y, 9.9999997473787516355514526367188e-06);
            }
            float _1868;
            if (_1428)
            {
                _1868 = min(_1025.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1868 = max(_1025.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1869 = vec3(_1856, _1862, _1868);
            vec3 _1873 = max((roomLow[_1816].xyz - pass_TEXCOORD0) / _1869, _1835 / _1869);
            vec3 _1886 = normalize((pass_TEXCOORD0 + (_1869 * max(min(_1873.x, min(_1873.y, _1873.z)), 0.0))) - roomPlace[_1816].xyz);
            float _1892 = reflectionSize * 0.03125;
            vec3 _1902 = _1886 / vec3((abs(_1886.x) + abs(_1886.y)) + abs(_1886.z));
            vec2 _1920;
            if (_1902.y >= 0.0)
            {
                _1920 = _1902.xz;
            }
            else
            {
                _1920 = (vec2(1.0) - abs(_1902.zx)) * vec2((_1902.x < 0.0) ? (-1.0) : 1.0, (_1902.z < 0.0) ? (-1.0) : 1.0);
            }
            _1814 = _1813 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_1816)) + ((((((_1920 * 0.5) + vec2(0.5)) * (_1892 - 2.0)) + vec2(1.0)) / vec2(_1892)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _1847);
            int _1817 = _1816 + 1;
            _1813 = _1814;
            _1816 = _1817;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1957;
    if (_1813.w > 0.0)
    {
        _1957 = vec4(_1813.xyz / vec3(_1813.w), clamp(_1813.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1957 = vec4(0.0);
    }
    bool _1960 = skyRow >= 0;
    bool _1966;
    if (_1960)
    {
        _1966 = bakedRange <= 0.0;
    }
    else
    {
        _1966 = false;
    }
    vec3 _2039;
    if (_1966)
    {
        float _1996 = reflectionSize * 0.03125;
        vec3 _2003 = _1025 / vec3((abs(_1025.x) + abs(_1025.y)) + abs(_1025.z));
        vec2 _2021;
        if (_2003.y >= 0.0)
        {
            _2021 = _2003.xz;
        }
        else
        {
            _2021 = (vec2(1.0) - abs(_2003.zx)) * vec2((_2003.x < 0.0) ? (-1.0) : 1.0, (_2003.z < 0.0) ? (-1.0) : 1.0);
        }
        _2039 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_2021 * 0.5) + vec2(0.5)) * (_1996 - 2.0)) + vec2(1.0)) / vec2(_1996)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _1990;
        do
        {
            if (bakedRange > 0.0)
            {
                _1990 = _1435;
                break;
            }
            _1990 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1025.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _1025.y)));
            break;
        } while(false);
        _2039 = _1990;
    }
    float _2048 = clamp(dot(_1613, vec3(0.333000004291534423828125)) / max(dot(mix(_2039, _1957.xyz, vec3(_1957.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _2050 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1088) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _2051 = _2050.x;
    vec2 _2061 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_2051 * _2051, exp2((-9.27999973297119140625) * _1099)) * _2051) + _2050.y)) + _2050.zw;
    float _2067 = clamp(50.0 * _1402.y, 0.0, 1.0);
    bool _2076;
    if (_1960)
    {
        _2076 = bakedRange <= 0.0;
    }
    else
    {
        _2076 = false;
    }
    vec3 _2218;
    if (_2076)
    {
        float _2131 = exp2(-_1621);
        vec2 _2134 = vec2(2.0, reflectionRows);
        float _2137 = reflectionSize * _2131;
        vec3 _2147 = _1615 / vec3((abs(_1615.x) + abs(_1615.y)) + abs(_1615.z));
        vec2 _2154 = vec2((_2147.x < 0.0) ? (-1.0) : 1.0, (_2147.z < 0.0) ? (-1.0) : 1.0);
        bool _2156 = _2147.y >= 0.0;
        vec2 _2165;
        if (_2156)
        {
            _2165 = _2147.xz;
        }
        else
        {
            _2165 = (vec2(1.0) - abs(_2147.zx)) * _2154;
        }
        float _2175 = float(skyRow);
        float _2186 = exp2((-1.0) - _1621);
        float _2187 = reflectionSize * _2186;
        vec2 _2196;
        if (_2156)
        {
            _2196 = _2147.xz;
        }
        else
        {
            _2196 = (vec2(1.0) - abs(_2147.zx)) * _2154;
        }
        _2218 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _2131), _2175) + ((((((_2165 * 0.5) + vec2(0.5)) * (_2137 - 2.0)) + vec2(1.0)) / vec2(_2137)) * _2131)) / _2134, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _2186), _2175) + ((((((_2196 * 0.5) + vec2(0.5)) * (_2187 - 2.0)) + vec2(1.0)) / vec2(_2187)) * _2186)) / _2134, 0.0).xyz, vec3(_1619 - _1621));
    }
    else
    {
        vec3 _2129;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _2087 = _1615 * _1615;
                _2129 = (((ambientCube[int(_1615.x < 0.0)] * _2087.x) + (ambientCube[(_1615.y < 0.0) ? 3 : 2] * _2087.y)) + (ambientCube[(_1615.z < 0.0) ? 5 : 4] * _2087.z)).xyz;
                break;
            }
            float _2116 = _1615.y;
            float _2121 = _1088 * _1088;
            _2129 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_2116, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _2121, 0.0199999995529651641845703125 + _2121, _2116)));
            break;
        } while(false);
        _2218 = _2129;
    }
    vec3 _2240 = ((_1613 * _1090) * _1612) + ((mix(_2218 * _2048, _1811.xyz * mix(1.0, _2048, clamp(_1088 * 2.0, 0.0, 1.0)), vec3(_1811.w)) * ((_1402 * _2061.x) + vec3(_2061.y * _2067))) * clamp((pow(_1099 + _1612, exp2(((-16.0) * _1088) - 1.0)) - 1.0) + _1612, 0.0, 1.0));
    vec3 _2272;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _2246 = -_1025;
        _2272 = _2240 + ((((((ambientCube[int(_2246.x < 0.0)] * _1417) + (ambientCube[(_2246.y < 0.0) ? 3 : 2] * _1424)) + (ambientCube[(_2246.z < 0.0) ? 5 : 4] * _1432)).xyz * surfaceGlow.w) * _1090) * _1612);
    }
    else
    {
        _2272 = _2240;
    }
    vec3 _3246;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _2287;
        int _2292;
        float _2938;
        do
        {
            _2287 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _2288 = dFdx(_2287);
            vec3 _2289 = dFdy(_2287);
            vec3 _2290 = _2287 + _825;
            _2292 = shadowsEnabled;
            if (_2292 == 0)
            {
                _2938 = 0.0;
                break;
            }
            if (_398 <= 0.0)
            {
                _2938 = 1.0;
                break;
            }
            float _2299 = _2290.z;
            if (_2299 > 1.0)
            {
                _2938 = 0.0;
                break;
            }
            float _2306 = 1.0 - (32.0 * shadowTexel);
            vec2 _2310 = _2290.xy - vec2(0.5);
            vec2 _2315 = abs((_2310 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _2319 = max(_2315.x, _2315.y) * 2.0;
            bool _2326;
            if (_2319 >= _2306)
            {
                _2326 = shadowCount > 1;
            }
            else
            {
                _2326 = false;
            }
            float _2340;
            if (_2326)
            {
                vec2 _2335 = abs((_2310 * shadowAreas[1].x) + shadowAreas[1].yz);
                _2340 = max(_2335.x, _2335.y) * 2.0;
            }
            else
            {
                _2340 = _2319;
            }
            bool _2348;
            if (_2340 >= _2306)
            {
                _2348 = shadowCount > 2;
            }
            else
            {
                _2348 = false;
            }
            float _2362;
            if (_2348)
            {
                vec2 _2357 = abs((_2310 * shadowAreas[2].x) + shadowAreas[2].yz);
                _2362 = max(_2357.x, _2357.y) * 2.0;
            }
            else
            {
                _2362 = _2340;
            }
            bool _2370;
            if (_2362 >= _2306)
            {
                _2370 = shadowCount > 3;
            }
            else
            {
                _2370 = false;
            }
            float _2384;
            if (_2370)
            {
                vec2 _2379 = abs((_2310 * shadowAreas[3].x) + shadowAreas[3].yz);
                _2384 = max(_2379.x, _2379.y) * 2.0;
            }
            else
            {
                _2384 = _2362;
            }
            int _2385 = _2370 ? 3 : (_2348 ? 2 : int(_2326));
            if (_2384 >= _2306)
            {
                _2938 = 0.0;
                break;
            }
            float _2394 = _2288.x;
            float _2395 = _2289.y;
            float _2397 = _2288.y;
            float _2398 = _2289.x;
            float _2401 = _2288.z;
            float _2403 = _2289.z;
            float _2419 = min(max(sqrt(1.0 - min(_398 * _398, 1.0)) / _398, ((length(vec2((_2401 * _2395) - (_2397 * _2403), (_2394 * _2403) - (_2401 * _2398))) / max(abs((_2394 * _2395) - (_2397 * _2398)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _2423 = bvec3(abs(_397.y) > 0.9900000095367431640625);
            vec3 _2426 = normalize(cross(vec3(_2423.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _2423.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _2423.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _397));
            vec2 _2434 = (vec2(dot(_393, _2426), dot(_393, cross(_397, _2426))) * 1.5) * clamp(_2419 * 0.25, 0.0, 1.0);
            float _2791;
            if (softShadows != 0)
            {
                float _2790;
                do
                {
                    vec2 _2585 = vec2(float(_2385 - 2 * (_2385 / 2)), float(_2385 / 2));
                    vec2 _2592 = vec3(((_2310 * shadowAreas[_2385].x) + vec2(0.5)) + shadowAreas[_2385].yz, _2299).xy + (_2434 * shadowTexel);
                    float _2593 = _2299 - ((shadowTexelDepth / shadowAreas[_2385].x) * (1.0 + (2.5 * _2419)));
                    vec3 _2596 = vec3(_2592, _2593);
                    float _2599 = tan(sunSize);
                    float _2606 = max(min(9.5 / max(_2599 * shadowAreas[_2385].x, 9.9999999747524270787835121154785e-07), _2593 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _2609 = ((_2606 * _2599) * shadowAreas[_2385].x) * shadowTexel;
                    float _2613 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _2617 = (((_2419 * _2609) / shadowTexel) * shadowTexelDepth) / shadowAreas[_2385].x;
                    vec2 _2621 = _2585 + _2596.xy;
                    float _2629;
                    _2629 = 1.0 - textureLod(shadowMap, vec3(_2621 * shadowSpace, _2593), 0.0);
                    for (int _2632 = 0; _2632 < 8; )
                    {
                        float _2636 = float(_2632);
                        float _2639 = (_2636 * 2.3999631404876708984375) + (_2613 * 6.283185482025146484375);
                        vec2 _2646 = vec2(cos(_2639), sin(_2639)) * sqrt((_2636 + 0.5) * 0.125);
                        vec2 _2647 = _2646 * _2609;
                        float _2650 = (-_2617) * length(_2646);
                        _2629 += (1.0 - textureLod(shadowMap, vec3((_2621 + vec3(_2647, _2650).xy) * shadowSpace, _2593 + min(_2650, 0.0)), 0.0));
                        _2632++;
                        continue;
                    }
                    bool _2668;
                    if (_2629 >= 0.00999999977648258209228515625)
                    {
                        _2668 = _2629 > 8.9899997711181640625;
                    }
                    else
                    {
                        _2668 = true;
                    }
                    if (_2668)
                    {
                        _2790 = float(_2629 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _2673 = _2288.xy;
                    vec2 _2676 = _2289.xy;
                    vec2 _2679 = abs(_2673 * shadowAreas[_2385].x) + abs(_2676 * shadowAreas[_2385].x);
                    float _2686 = min(1.0, (10.0 * shadowTexel) / max(max(_2679.x, _2679.y), 1.0000000116860974230803549289703e-07));
                    float _2688;
                    _2688 = 0.0;
                    float _2689;
                    for (int _2691 = 0; _2691 < 8; _2688 = _2689, _2691++)
                    {
                        float _2697 = float(_2691);
                        float _2698 = _2697 * 2.3999631404876708984375;
                        float _2700 = _2698 + ((1.0 - _2613) * 6.283185482025146484375);
                        float _2706 = sqrt((_2697 + 0.5) * 0.125);
                        vec2 _2709 = ((vec2(cos(_2700), sin(_2700)) * _2706) * 0.5) * _2686;
                        float _2710 = _2709.x;
                        float _2713 = _2709.y;
                        vec3 _2724 = _2596 + vec3(((_2673 * _2710) * shadowAreas[_2385].x) + ((_2676 * _2713) * shadowAreas[_2385].x), min((_2710 * _2401) + (_2713 * _2403), 0.0));
                        float _2726 = _2698 + (_2613 * 6.283185482025146484375);
                        vec2 _2733 = (((vec2(cos(_2726), sin(_2726)) * _2706) * _2599) * shadowAreas[_2385].x) * shadowTexel;
                        float _2738;
                        float _2740;
                        _2738 = 1.0;
                        _2740 = 1.0;
                        float _2735 = 0.0;
                        int _2742 = 0;
                        for (; _2742 < (4 + min(softShadows, 0)); )
                        {
                            float _2752 = ((float(_2742) + 0.5) + (0.5 * _2613)) * 0.25;
                            float _2755 = ((_2606 - 1.0) * _2752) * _2752;
                            float _2736 = 1.0 + _2755;
                            vec2 _2756 = _2733 * _2736;
                            float _2758 = ((-1.0) - _2755) * shadowTexelDepth;
                            float _2759 = _2756.x;
                            vec2 _2765 = _2585 + _2724.xy;
                            float _2739 = textureLod(shadowMap, vec3((_2765 + vec3(_2759, _2756.y, _2758).xy) * shadowSpace, _2724.z + min(_2758, 0.0)), 0.0);
                            float _2774 = (-_2735) * shadowTexelDepth;
                            _2735 = _2736;
                            _2738 = _2739;
                            _2740 *= (1.0 - clamp(_2739 - textureLod(shadowMap, vec3((_2765 + vec3(_2759, _2756.y, _2774).xy) * shadowSpace, _2724.z + min(_2774, 0.0)), 0.0), 0.0, 1.0));
                            _2742++;
                            continue;
                        }
                        _2689 = _2688 + (_2740 * _2738);
                    }
                    _2790 = _2688 * 0.125;
                    break;
                } while(false);
                _2791 = _2790;
            }
            else
            {
                vec3 _2455 = vec3(_2288.xy * shadowAreas[_2385].x, _2401);
                vec3 _2460 = vec3(_2289.xy * shadowAreas[_2385].x, _2403);
                float _2470 = shadowTexel * 0.75;
                vec2 _2473 = vec3(((_2310 * shadowAreas[_2385].x) + vec2(0.5)) + shadowAreas[_2385].yz, _2299).xy + (_2434 * shadowTexel);
                float _2474 = _2299 - ((shadowTexelDepth / shadowAreas[_2385].x) * (1.0 + (2.5 * _2419)));
                vec2 _2482 = abs(_2455.xy) + abs(_2460.xy);
                float _2486 = max(max(_2482.x, _2482.y), 1.0000000116860974230803549289703e-07);
                float _2489 = min(1.0, (10.0 * shadowTexel) / _2486);
                float _2490 = 0.560000002384185791015625 * _2489;
                vec3 _2491 = _2455 * _2490;
                float _2492 = 0.189999997615814208984375 * _2489;
                vec3 _2493 = _2455 * _2492;
                vec3 _2494 = _2460 * _2490;
                vec3 _2495 = _2460 * _2492;
                float _2497 = shadowTexel * (-0.75);
                vec3 _2499 = (_2493 + _2494) + vec3(_2497, _2497, 0.0);
                vec2 _2503 = vec2(float(_2385 - 2 * (_2385 / 2)), float(_2385 / 2)) + vec3(_2473, _2474).xy;
                vec3 _2516 = (_2491 - _2495) + vec3(_2470, _2497, 0.0);
                vec3 _2530 = (_2495 - _2491) + vec3(_2497, _2470, 0.0);
                vec3 _2544 = (vec3(_2470, _2470, 0.0) - _2493) - _2494;
                float _2557 = 2.5 * shadowTexel;
                _2791 = clamp(((((((textureLod(shadowMap, vec3((_2503 + _2499.xy) * shadowSpace, _2474 + min(_2499.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2503 + _2516.xy) * shadowSpace, _2474 + min(_2516.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2503 + _2530.xy) * shadowSpace, _2474 + min(_2530.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2503 + _2544.xy) * shadowSpace, _2474 + min(_2544.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2557 / clamp(1.5 * _2486, shadowTexel * 0.3125, _2557), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _2795 = clamp(((_2384 - _2306) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _2936;
            if (_2795 > 0.0)
            {
                int _2799 = _2385 + 1;
                float _2934;
                if (_2799 < shadowCount)
                {
                    vec3 _2820 = vec3(_2288.xy * shadowAreas[_2799].x, _2401);
                    vec3 _2825 = vec3(_2289.xy * shadowAreas[_2799].x, _2403);
                    float _2835 = shadowTexel * 0.75;
                    vec2 _2838 = vec3(((_2310 * shadowAreas[_2799].x) + vec2(0.5)) + shadowAreas[_2799].yz, _2299).xy + (_2434 * shadowTexel);
                    float _2839 = _2299 - ((shadowTexelDepth / shadowAreas[_2799].x) * (1.0 + (2.5 * _2419)));
                    vec2 _2847 = abs(_2820.xy) + abs(_2825.xy);
                    float _2851 = max(max(_2847.x, _2847.y), 1.0000000116860974230803549289703e-07);
                    float _2854 = min(1.0, (10.0 * shadowTexel) / _2851);
                    float _2855 = 0.560000002384185791015625 * _2854;
                    vec3 _2856 = _2820 * _2855;
                    float _2857 = 0.189999997615814208984375 * _2854;
                    vec3 _2858 = _2820 * _2857;
                    vec3 _2859 = _2825 * _2855;
                    vec3 _2860 = _2825 * _2857;
                    float _2862 = shadowTexel * (-0.75);
                    vec3 _2864 = (_2858 + _2859) + vec3(_2862, _2862, 0.0);
                    vec2 _2868 = vec2(float(_2799 - 2 * (_2799 / 2)), float(_2799 / 2)) + vec3(_2838, _2839).xy;
                    vec3 _2881 = (_2856 - _2860) + vec3(_2835, _2862, 0.0);
                    vec3 _2895 = (_2860 - _2856) + vec3(_2862, _2835, 0.0);
                    vec3 _2909 = (vec3(_2835, _2835, 0.0) - _2858) - _2859;
                    float _2922 = 2.5 * shadowTexel;
                    _2934 = clamp(((((((textureLod(shadowMap, vec3((_2868 + _2864.xy) * shadowSpace, _2839 + min(_2864.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2868 + _2881.xy) * shadowSpace, _2839 + min(_2881.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2868 + _2895.xy) * shadowSpace, _2839 + min(_2895.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2868 + _2909.xy) * shadowSpace, _2839 + min(_2909.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2922 / clamp(1.5 * _2851, shadowTexel * 0.3125, _2922), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _2934 = 1.0;
                }
                _2936 = mix(_2791, _2934, _2795);
            }
            else
            {
                _2936 = _2791;
            }
            _2938 = 1.0 - _2936;
            break;
        } while(false);
        float _2939 = 1.0 - _2938;
        float _2980;
        if (softShadows != 0)
        {
            float _2956 = (0.02999999932944774627685546875 * _1105) + 0.0199999995529651641845703125;
            bool _2959 = abs(dFdx(_1105)) < _2956;
            float _2964 = float(abs(dFdy(_1105)) < _2956);
            float _2975 = 2.0;
            float _2976 = 1.0;
            _2980 = ((_2939 + (float(_2959) * (_2939 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_2939))))) + (_2964 * (_2939 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_2939))))) / ((_2959 ? 2.0 : 1.0) + _2964);
        }
        else
        {
            _2980 = _2939;
        }
        bool _3021;
        if (_1483)
        {
            bool _2989;
            if (_2292 != 0)
            {
                _2989 = shadowCount == 0;
            }
            else
            {
                _2989 = true;
            }
            bool _2995;
            if (!_2989)
            {
                _2995 = _2287.z > 1.0;
            }
            else
            {
                _2995 = true;
            }
            bool _3020;
            if (!_2995)
            {
                int _3001 = shadowCount - 1;
                vec2 _3010 = abs(((_2287.xy - vec2(0.5)) * shadowAreas[_3001].x) + shadowAreas[_3001].yz);
                _3020 = (max(_3010.x, _3010.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
            }
            else
            {
                _3020 = true;
            }
            _3021 = _3020;
        }
        else
        {
            _3021 = false;
        }
        float _3143;
        if (_3021)
        {
            float _3027 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _3029;
            _3029 = 1.0;
            float _3030;
            int _3032 = 0;
            for (;;)
            {
                bool _3040;
                if (_3032 < 16)
                {
                    _3040 = _3032 < capsuleCount;
                }
                else
                {
                    _3040 = false;
                }
                if (_3040)
                {
                    vec3 _3045 = capsuleBodies[_3032].xyz - pass_TEXCOORD0;
                    vec3 _3049 = _3045 - (_397 * clamp(dot(_3045, _397), 0.0, 10000.0));
                    if (dot(_3049, _3049) > (capsuleParts[_3032].z * capsuleParts[_3032].z))
                    {
                        _3030 = _3029;
                        int _3033 = _3032 + 1;
                        _3029 = _3030;
                        _3032 = _3033;
                        continue;
                    }
                    int _3059 = int(capsuleParts[_3032].x);
                    int _3062 = int(capsuleParts[_3032].y);
                    float _3064;
                    _3064 = _3029;
                    float _3065;
                    int _3067 = _3059;
                    for (;;)
                    {
                        bool _3076;
                        if (_3067 < (_3059 + _3062))
                        {
                            _3076 = _3067 < 96;
                        }
                        else
                        {
                            _3076 = false;
                        }
                        if (_3076)
                        {
                            float _3141;
                            do
                            {
                                vec3 _3084 = capsuleFrom[_3067].xyz - pass_TEXCOORD0;
                                vec3 _3088 = capsuleTo[_3067].xyz - capsuleFrom[_3067].xyz;
                                float _3090 = max(dot(_3088, _3088), 9.9999999392252902907785028219223e-09);
                                float _3091 = dot(_397, _3088);
                                float _3093 = dot(_3088, _3084);
                                float _3095 = _3090 - (_3091 * _3091);
                                vec3 _3100 = _3084 + (_3088 * clamp((-_3093) / _3090, 0.0, 1.0));
                                if (dot(_3100, _3100) < ((2.25 * capsuleFrom[_3067].w) * capsuleFrom[_3067].w))
                                {
                                    _3141 = 1.0;
                                    break;
                                }
                                float _3116;
                                if (_3095 > 9.9999999392252902907785028219223e-09)
                                {
                                    _3116 = clamp(((dot(_397, _3084) * _3090) - (_3091 * _3093)) / _3095, 0.0, 10000.0);
                                }
                                else
                                {
                                    _3116 = 0.0;
                                }
                                vec3 _3122 = _3084 + (_3088 * clamp(((_3091 * _3116) - _3093) / _3090, 0.0, 1.0));
                                float _3124 = clamp(dot(_397, _3122), 0.0, 10000.0);
                                float _3125 = max(_3124, capsuleFrom[_3067].w);
                                float _3129 = length(_3122 - (_397 * _3124)) / _3125;
                                float _3130 = capsuleFrom[_3067].w / _3125;
                                _3141 = 1.0 - clamp((min(_3129 + _3130, _3027) - max(_3129 - _3130, -_3027)) / (2.0 * _3027), 0.0, 1.0);
                                break;
                            } while(false);
                            _3065 = _3064 * _3141;
                            _3064 = _3065;
                            _3067++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _3030 = _3064;
                    int _3033 = _3032 + 1;
                    _3029 = _3030;
                    _3032 = _3033;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _3143 = _2980 * _3029;
        }
        else
        {
            _3143 = _2980;
        }
        float _3188;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _3188 = 1.0;
                break;
            }
            vec2 _3165 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _3167 = abs(_3165 - vec2(0.5));
            _3188 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _3165, 0.0).x, clamp((0.5 - max(_3167.x, _3167.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _3192 = dot(_1025, _397);
        float _3193 = clamp(_3192, 0.0, 1.0);
        vec3 _3195 = normalize(_397 + _929);
        float _3197 = clamp(dot(_1025, _3195), 0.0, 1.0);
        float _3200 = _1088 * _1088;
        float _3201 = _3200 * _3200;
        float _3205 = (((_3197 * _3201) - _3197) * _3197) + 1.0;
        float _3207 = _3200 / clamp(_3200, 0.0, 1.0);
        float _3213 = 1.0 - _3201;
        _3246 = _2272 + ((_1399 * ((_3143 * _3188) * _824)) * (((sunColor * _3193) * (_1090 + ((_1402 + ((vec3(_2067) - _1402) * pow(1.0 - clamp(dot(_929, _3195), 0.0, 1.0), 5.0))) * min((((_3201 / (_3205 * _3205)) * _3207) * _3207) * (0.5 / max((_3193 * sqrt(((_1099 * _1099) * _3213) + _3201)) + (_1099 * sqrt(((_3193 * _3193) * _3213) + _3201)), 9.9999997473787516355514526367188e-05)), 64.0)))) + ((sunColor * _1090) * (surfaceGlow.w * clamp(-_3192, 0.0, 1.0)))));
    }
    else
    {
        _3246 = _2272;
    }
    vec3 _3248;
    _3248 = _3246;
    vec3 _3249;
    int _3251 = 0;
    for (;;)
    {
        bool _3261;
        if (_3251 < 32)
        {
            _3261 = _3251 < lightCount;
        }
        else
        {
            _3261 = false;
        }
        if (_3261)
        {
            int _3273 = int(lightColor[_3251].w);
            int _3274 = _3273 & 3;
            int _3277 = ((_3273 >> 2) & 15) - 1;
            bvec3 _3288 = bvec3((_3273 & 64) != 0);
            vec3 _3289 = vec3(_3288.x ? vec3(0.0).x : _1090.x, _3288.y ? vec3(0.0).y : _1090.y, _3288.z ? vec3(0.0).z : _1090.z);
            vec3 _3760;
            do
            {
                if (_3274 == 2)
                {
                    vec3 _3543;
                    do
                    {
                        vec3 _3297 = lightPlace[_3251].xyz - pass_TEXCOORD0;
                        float _3298 = dot(_3297, lightAim[_3251].xyz);
                        float _3300 = dot(_3297, _3297);
                        bool _3306;
                        if ((-_3298) > 0.0)
                        {
                            _3306 = _3300 > (lightPlace[_3251].w * lightPlace[_3251].w);
                        }
                        else
                        {
                            _3306 = true;
                        }
                        if (_3306)
                        {
                            _3543 = vec3(0.0);
                            break;
                        }
                        vec3 _3313 = normalize(cross(lightAim[_3251].xyz, lightSide[_3251].xyz)) * lightSide[_3251].w;
                        vec3 _3314 = lightPlace[_3251].xyz - lightSide[_3251].xyz;
                        vec3 _3317 = normalize((_3314 - _3313) - pass_TEXCOORD0);
                        vec3 _3318 = lightPlace[_3251].xyz + lightSide[_3251].xyz;
                        vec3 _3321 = normalize((_3318 - _3313) - pass_TEXCOORD0);
                        vec3 _3324 = normalize((_3318 + _3313) - pass_TEXCOORD0);
                        vec3 _3327 = normalize((_3314 + _3313) - pass_TEXCOORD0);
                        float _3329 = dot(_3317, _3321);
                        float _3330 = abs(_3329);
                        float _3338 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _3330)) * _3330)) / (3.41759395599365234375 + ((4.1616725921630859375 + _3330) * _3330));
                        float _3349;
                        if (_3329 > 0.0)
                        {
                            _3349 = _3338;
                        }
                        else
                        {
                            _3349 = (0.5 * inversesqrt(max(1.0 - (_3329 * _3329), 1.0000000116860974230803549289703e-07))) - _3338;
                        }
                        float _3352 = dot(_3321, _3324);
                        float _3353 = abs(_3352);
                        float _3361 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _3353)) * _3353)) / (3.41759395599365234375 + ((4.1616725921630859375 + _3353) * _3353));
                        float _3372;
                        if (_3352 > 0.0)
                        {
                            _3372 = _3361;
                        }
                        else
                        {
                            _3372 = (0.5 * inversesqrt(max(1.0 - (_3352 * _3352), 1.0000000116860974230803549289703e-07))) - _3361;
                        }
                        float _3376 = dot(_3324, _3327);
                        float _3377 = abs(_3376);
                        float _3385 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _3377)) * _3377)) / (3.41759395599365234375 + ((4.1616725921630859375 + _3377) * _3377));
                        float _3396;
                        if (_3376 > 0.0)
                        {
                            _3396 = _3385;
                        }
                        else
                        {
                            _3396 = (0.5 * inversesqrt(max(1.0 - (_3376 * _3376), 1.0000000116860974230803549289703e-07))) - _3385;
                        }
                        float _3400 = dot(_3327, _3317);
                        float _3401 = abs(_3400);
                        float _3409 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _3401)) * _3401)) / (3.41759395599365234375 + ((4.1616725921630859375 + _3401) * _3401));
                        float _3420;
                        if (_3400 > 0.0)
                        {
                            _3420 = _3409;
                        }
                        else
                        {
                            _3420 = (0.5 * inversesqrt(max(1.0 - (_3400 * _3400), 1.0000000116860974230803549289703e-07))) - _3409;
                        }
                        vec3 _3422 = (((cross(_3317, _3321) * _3349) + (cross(_3321, _3324) * _3372)) + (cross(_3324, _3327) * _3396)) + (cross(_3327, _3317) * _3420);
                        vec3 _3429;
                        if (dot(_3422, _3297) < 0.0)
                        {
                            _3429 = -_3422;
                        }
                        else
                        {
                            _3429 = _3422;
                        }
                        float _3430 = length(_3429);
                        float _3438 = _3300 / (lightPlace[_3251].w * lightPlace[_3251].w);
                        float _3441 = clamp(1.0 - (_3438 * _3438), 0.0, 1.0);
                        float _3444 = (4.0 * length(lightSide[_3251].xyz)) * lightSide[_3251].w;
                        float _3451 = dot(_1615, lightAim[_3251].xyz);
                        float _3458;
                        if (_3451 < (-0.001000000047497451305389404296875))
                        {
                            _3458 = _3298 / _3451;
                        }
                        else
                        {
                            _3458 = sqrt(_3300);
                        }
                        vec3 _3461 = (pass_TEXCOORD0 + (_1615 * _3458)) - lightPlace[_3251].xyz;
                        vec3 _3476 = ((lightPlace[_3251].xyz + (lightSide[_3251].xyz * clamp(dot(_3461, lightSide[_3251].xyz) / max(dot(lightSide[_3251].xyz, lightSide[_3251].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_3313 * clamp(dot(_3461, _3313) / max(dot(_3313, _3313), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _3478 = max(length(_3476), 0.001000000047497451305389404296875);
                        vec3 _3480 = vec3(_3478);
                        vec3 _3488 = _3476 / _3480;
                        float _3495 = clamp(dot(_1025, _3488), 0.0, 1.0);
                        vec3 _3497 = normalize(_3488 + _929);
                        float _3499 = clamp(dot(_1025, _3497), 0.0, 1.0);
                        float _3502 = _1088 * _1088;
                        float _3503 = _3502 * _3502;
                        float _3507 = (((_3499 * _3503) - _3499) * _3499) + 1.0;
                        float _3510 = _3502 / clamp(_3502 + clamp((sqrt(_3444) * 0.25) / _3478, 0.0, 1.0), 0.0, 1.0);
                        float _3516 = 1.0 - _3503;
                        vec3 _3541 = (((((_3289 * lightColor[_3251].xyz) * max(((_3430 * _3430) + dot(_1025, _3429)) / (_3430 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_3444, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_3251].xyz * clamp(dot((-_3476) / _3480, lightAim[_3251].xyz), 0.0, 1.0)) / vec3(max(_3478 * _3478, 0.00999999977648258209228515625))) * _3495) * ((_1402 + ((vec3(_2067) - _1402) * pow(1.0 - clamp(dot(_929, _3497), 0.0, 1.0), 5.0))) * min((((_3503 / (_3507 * _3507)) * _3510) * _3510) * (0.5 / max((_3495 * sqrt(((_1099 * _1099) * _3516) + _3503)) + (_1099 * sqrt(((_3495 * _3495) * _3516) + _3503)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _3441;
                        _3543 = _3541 * _3441;
                        break;
                    } while(false);
                    _3760 = _3543;
                    break;
                }
                vec3 _3544 = lightPlace[_3251].xyz - pass_TEXCOORD0;
                float _3545 = dot(_3544, _3544);
                bool _3546 = _3274 == 3;
                float _3553;
                if (_3546)
                {
                    _3553 = max(length(lightSide[_3251].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _3553 = 0.0;
                }
                float _3554 = lightPlace[_3251].w + _3553;
                if (_3545 > (_3554 * _3554))
                {
                    _3760 = vec3(0.0);
                    break;
                }
                vec3 _3605;
                float _3606;
                vec3 _3607;
                if (_3546)
                {
                    vec3 _3563 = lightSide[_3251].xyz / vec3(_3553);
                    float _3564 = dot(_3544, _3563);
                    float _3571 = max(sqrt(max(_3545 - (_3564 * _3564), 0.0)), max(lightAim[_3251].w, 0.0500000007450580596923828125));
                    vec3 _3575 = lightPlace[_3251].xyz + (_3563 * clamp(-_3564, -_3553, _3553));
                    vec3 _3576 = _3575 - pass_TEXCOORD0;
                    float _3592 = dot(lightSide[_3251].xyz, _1615);
                    _3605 = lightPlace[_3251].xyz + (lightSide[_3251].xyz * clamp(((dot(_1615, _3544) * _3592) - dot(_3544, lightSide[_3251].xyz)) / max(dot(lightSide[_3251].xyz, lightSide[_3251].xyz) - (_3592 * _3592), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _3606 = ((atan((_3553 + _3564) / _3571) + atan((_3553 - _3564) / _3571)) / ((2.0 * _3553) * _3571)) * max(dot(_3576, _3576), max(lightAim[_3251].w * lightAim[_3251].w, 0.00999999977648258209228515625));
                    _3607 = _3575;
                }
                else
                {
                    _3605 = lightPlace[_3251].xyz;
                    _3606 = 1.0;
                    _3607 = lightPlace[_3251].xyz;
                }
                vec3 _3608 = _3607 - pass_TEXCOORD0;
                float _3609 = dot(_3608, _3608);
                float _3611 = _3609 / (lightPlace[_3251].w * lightPlace[_3251].w);
                float _3614 = clamp(1.0 - (_3611 * _3611), 0.0, 1.0);
                vec3 _3621 = (lightColor[_3251].xyz * ((_3614 * _3614) / max(_3609, max(lightAim[_3251].w * lightAim[_3251].w, 0.00999999977648258209228515625)))) * _3606;
                vec3 _3624 = _3608 * inversesqrt(max(_3609, 9.9999999747524270787835121154785e-07));
                vec3 _3637;
                if (_3274 == 1)
                {
                    float _3634 = clamp((dot(-_3624, lightAim[_3251].xyz) - lightSide[_3251].x) * lightSide[_3251].y, 0.0, 1.0);
                    _3637 = _3621 * (_3634 * _3634);
                }
                else
                {
                    _3637 = _3621;
                }
                bool _3642;
                if (lightAim[_3251].w <= 0.0)
                {
                    _3642 = _3274 != 3;
                }
                else
                {
                    _3642 = false;
                }
                if (_3642)
                {
                    float _3646 = clamp(dot(_1025, _3624), 0.0, 1.0);
                    vec3 _3648 = normalize(_3624 + _929);
                    float _3650 = clamp(dot(_1025, _3648), 0.0, 1.0);
                    float _3653 = _1088 * _1088;
                    float _3654 = _3653 * _3653;
                    float _3658 = (((_3650 * _3654) - _3650) * _3650) + 1.0;
                    float _3660 = _3653 / clamp(_3653, 0.0, 1.0);
                    float _3666 = 1.0 - _3654;
                    _3760 = (_3637 * _3646) * (_3289 + ((_1402 + ((vec3(_2067) - _1402) * pow(1.0 - clamp(dot(_929, _3648), 0.0, 1.0), 5.0))) * min((((_3654 / (_3658 * _3658)) * _3660) * _3660) * (0.5 / max((_3646 * sqrt(((_1099 * _1099) * _3666) + _3654)) + (_1099 * sqrt(((_3646 * _3646) * _3666) + _3654)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _3691 = _3605 - pass_TEXCOORD0;
                vec3 _3694 = (_1615 * dot(_3691, _1615)) - _3691;
                vec3 _3701 = _3691 + (_3694 * clamp(lightAim[_3251].w * inversesqrt(max(dot(_3694, _3694), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _3703 = max(length(_3701), 0.001000000047497451305389404296875);
                vec3 _3709 = _3701 / vec3(_3703);
                float _3714 = clamp(dot(_1025, _3709), 0.0, 1.0);
                vec3 _3716 = normalize(_3709 + _929);
                float _3718 = clamp(dot(_1025, _3716), 0.0, 1.0);
                float _3721 = _1088 * _1088;
                float _3722 = _3721 * _3721;
                float _3726 = (((_3718 * _3722) - _3718) * _3718) + 1.0;
                float _3729 = _3721 / clamp(_3721 + clamp((lightAim[_3251].w * 0.5) / _3703, 0.0, 1.0), 0.0, 1.0);
                float _3735 = 1.0 - _3722;
                _3760 = ((_3637 * clamp(dot(_1025, _3624), 0.0, 1.0)) * _3289) + ((_3637 * _3714) * ((_1402 + ((vec3(_2067) - _1402) * pow(1.0 - clamp(dot(_929, _3716), 0.0, 1.0), 5.0))) * min((((_3722 / (_3726 * _3726)) * _3729) * _3729) * (0.5 / max((_3714 * sqrt(((_1099 * _1099) * _3735) + _3722)) + (_1099 * sqrt(((_3714 * _3714) * _3735) + _3722)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _3767;
            if (_3277 >= 0)
            {
                _3767 = any(greaterThan(_3760, _3248 * 0.00999999977648258209228515625));
            }
            else
            {
                _3767 = false;
            }
            vec3 _4082;
            if (_3767)
            {
                float _4080;
                do
                {
                    vec3 _3907 = pass_TEXCOORD0 - lightPlace[_3251].xyz;
                    float _3916 = ((2.0 * lightShadowPlace[_3277].w) * length(_3907)) / (lightShadowPlace[_3277].z / lightShadowTexel);
                    vec3 _3926 = _3907 + ((_1025 * _3916) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_1025, -normalize(_3907)), 0.0, 1.0)))));
                    bool _3932;
                    if (_3274 != 0)
                    {
                        _3932 = _3274 == 3;
                    }
                    else
                    {
                        _3932 = true;
                    }
                    vec3 _4010;
                    vec2 _4011;
                    if (_3932)
                    {
                        int _4001;
                        vec3 _4002;
                        do
                        {
                            vec3 _3950 = abs(_3926);
                            float _3951 = _3950.x;
                            float _3952 = _3950.y;
                            bool _3958;
                            if (_3951 >= _3952)
                            {
                                _3958 = _3951 >= _3950.z;
                            }
                            else
                            {
                                _3958 = false;
                            }
                            if (_3958)
                            {
                                bool _3962 = _3926.x > 0.0;
                                float _3970;
                                if (_3962)
                                {
                                    _3970 = _3926.z;
                                }
                                else
                                {
                                    _3970 = -_3926.z;
                                }
                                _4001 = _3962 ? 0 : 1;
                                _4002 = vec3(_3970, _3926.y, _3951);
                                break;
                            }
                            float _3973 = _3950.z;
                            if (_3952 >= _3973)
                            {
                                bool _3978 = _3926.y > 0.0;
                                float _3986;
                                if (_3978)
                                {
                                    _3986 = _3926.x;
                                }
                                else
                                {
                                    _3986 = -_3926.x;
                                }
                                _4001 = _3978 ? 2 : 3;
                                _4002 = vec3(_3986, _3926.z, _3952);
                                break;
                            }
                            bool _3990 = _3926.z > 0.0;
                            float _3998;
                            if (_3990)
                            {
                                _3998 = -_3926.x;
                            }
                            else
                            {
                                _3998 = _3926.x;
                            }
                            _4001 = _3990 ? 4 : 5;
                            _4002 = vec3(_3998, _3926.y, _3973);
                            break;
                        } while(false);
                        _4010 = _4002;
                        _4011 = lightShadowPlace[_3277].xy + (vec2(float(_4001 - 3 * (_4001 / 3)), float(_4001 / 3)) * lightShadowPlace[_3277].z);
                    }
                    else
                    {
                        bvec3 _3939 = bvec3(abs(lightAim[_3251].y) > 0.9900000095367431640625);
                        vec3 _3942 = normalize(cross(lightAim[_3251].xyz, vec3(_3939.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _3939.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _3939.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _4010 = vec3(dot(_3926, _3942), dot(_3926, cross(_3942, lightAim[_3251].xyz)), dot(_3926, lightAim[_3251].xyz));
                        _4011 = lightShadowPlace[_3277].xy;
                    }
                    if (_4010.z <= 0.0500000007450580596923828125)
                    {
                        _4080 = 1.0;
                        break;
                    }
                    vec2 _4021 = ((_4010.xy / vec2(_4010.z * lightShadowPlace[_3277].w)) * 0.5) + vec2(0.5);
                    bool _4029;
                    if (!any(lessThan(_4021, vec2(0.0))))
                    {
                        _4029 = any(greaterThan(_4021, vec2(1.0)));
                    }
                    else
                    {
                        _4029 = true;
                    }
                    if (_4029)
                    {
                        _4080 = 1.0;
                        break;
                    }
                    float _4039 = (lightPlace[_3251].w / (lightPlace[_3251].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_4010.z - (_3916 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _4040 = vec2(lightShadowTexel);
                    vec2 _4041 = _4011 + _4040;
                    vec2 _4044 = (_4011 + vec2(lightShadowPlace[_3277].z)) - _4040;
                    vec2 _4046 = _4011 + (_4021 * lightShadowPlace[_3277].z);
                    float _4047 = lightShadowTexel * 1.7000000476837158203125;
                    float _4055;
                    _4055 = textureLod(lightShadowMap, vec3(clamp(_4046, _4041, _4044), _4039), 0.0) * 1.5;
                    for (int _4058 = 0; _4058 < 8; )
                    {
                        float _4064 = (float(_4058) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _4055 += textureLod(lightShadowMap, vec3(clamp(_4046 + ((vec2(cos(_4064), sin(_4064)) * (((_4058 - 2 * (_4058 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _4047), _4041, _4044), _4039), 0.0);
                        _4058++;
                        continue;
                    }
                    _4080 = _4055 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _4082 = _3760 * _4080;
            }
            else
            {
                bool _3776;
                if ((_3273 >= 128) ? _1483 : false)
                {
                    _3776 = any(greaterThan(_3760, vec3(0.0)));
                }
                else
                {
                    _3776 = false;
                }
                vec3 _3902;
                if (_3776)
                {
                    vec3 _3779 = lightPlace[_3251].xyz - pass_TEXCOORD0;
                    float _3781 = max(length(_3779), 0.001000000047497451305389404296875);
                    vec3 _3783 = _3779 / vec3(_3781);
                    float _3786 = max(max(lightAim[_3251].w, 0.0199999995529651641845703125) / _3781, 0.00200000009499490261077880859375);
                    float _3788;
                    _3788 = 1.0;
                    float _3789;
                    int _3791 = 0;
                    for (;;)
                    {
                        bool _3799;
                        if (_3791 < 16)
                        {
                            _3799 = _3791 < capsuleCount;
                        }
                        else
                        {
                            _3799 = false;
                        }
                        if (_3799)
                        {
                            vec3 _3804 = capsuleBodies[_3791].xyz - pass_TEXCOORD0;
                            vec3 _3808 = _3804 - (_3783 * clamp(dot(_3804, _3783), 0.0, _3781));
                            if (dot(_3808, _3808) > (capsuleParts[_3791].z * capsuleParts[_3791].z))
                            {
                                _3789 = _3788;
                                int _3792 = _3791 + 1;
                                _3788 = _3789;
                                _3791 = _3792;
                                continue;
                            }
                            int _3818 = int(capsuleParts[_3791].x);
                            int _3821 = int(capsuleParts[_3791].y);
                            float _3823;
                            _3823 = _3788;
                            float _3824;
                            int _3826 = _3818;
                            for (;;)
                            {
                                bool _3835;
                                if (_3826 < (_3818 + _3821))
                                {
                                    _3835 = _3826 < 96;
                                }
                                else
                                {
                                    _3835 = false;
                                }
                                if (_3835)
                                {
                                    float _3900;
                                    do
                                    {
                                        vec3 _3843 = capsuleFrom[_3826].xyz - pass_TEXCOORD0;
                                        vec3 _3847 = capsuleTo[_3826].xyz - capsuleFrom[_3826].xyz;
                                        float _3849 = max(dot(_3847, _3847), 9.9999999392252902907785028219223e-09);
                                        float _3850 = dot(_3783, _3847);
                                        float _3852 = dot(_3847, _3843);
                                        float _3854 = _3849 - (_3850 * _3850);
                                        vec3 _3859 = _3843 + (_3847 * clamp((-_3852) / _3849, 0.0, 1.0));
                                        if (dot(_3859, _3859) < ((2.25 * capsuleFrom[_3826].w) * capsuleFrom[_3826].w))
                                        {
                                            _3900 = 1.0;
                                            break;
                                        }
                                        float _3875;
                                        if (_3854 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _3875 = clamp(((dot(_3783, _3843) * _3849) - (_3850 * _3852)) / _3854, 0.0, _3781);
                                        }
                                        else
                                        {
                                            _3875 = 0.0;
                                        }
                                        vec3 _3881 = _3843 + (_3847 * clamp(((_3850 * _3875) - _3852) / _3849, 0.0, 1.0));
                                        float _3883 = clamp(dot(_3783, _3881), 0.0, _3781);
                                        float _3884 = max(_3883, capsuleFrom[_3826].w);
                                        float _3888 = length(_3881 - (_3783 * _3883)) / _3884;
                                        float _3889 = capsuleFrom[_3826].w / _3884;
                                        _3900 = 1.0 - clamp((min(_3888 + _3889, _3786) - max(_3888 - _3889, -_3786)) / (2.0 * _3786), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _3824 = _3823 * _3900;
                                    _3823 = _3824;
                                    _3826++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _3789 = _3823;
                            int _3792 = _3791 + 1;
                            _3788 = _3789;
                            _3791 = _3792;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _3902 = _3760 * _3788;
                }
                else
                {
                    _3902 = _3760;
                }
                _4082 = _3902;
            }
            _3249 = _3248 + _4082;
            _3248 = _3249;
            _3251++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _4101;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _4094 = textureLod(texture5, _883, _390).xyz;
        _4101 = surfaceGlow.xyz * (_4094 * ((_4094 * ((_4094 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _4101 = surfaceGlow.xyz;
    }
    vec3 _4105 = (_3248 + _4101) * exposure;
    vec3 _4177;
    do
    {
        if (airHides.y <= 0.0)
        {
            _4177 = _4105;
            break;
        }
        float _4114 = max(length(_1102), 0.001000000047497451305389404296875);
        float _4116 = dot(_1102, _396) / _4114;
        float _4119 = airAhead * airAhead;
        float _4125 = inversesqrt(max((1.0 + _4119) - ((2.0 * airAhead) * _4116), 9.9999997473787516355514526367188e-05));
        float _4154 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _4157 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _4158 = _4157 - _4154;
        float _4172;
        if (abs(_4158) > 0.001000000047497451305389404296875)
        {
            _4172 = (exp(-_4154) - exp(-_4157)) / _4158;
        }
        else
        {
            _4172 = exp(-_4154);
        }
        _4177 = mix(((airEven * (1.0 + (_4116 * _4116))) + (airForward * ((((1.0 - _4119) * _4125) * _4125) * _4125))) + airAround, _4105, exp((-airHides) * (_4114 * _4172)));
        break;
    } while(false);
    vec3 _4215;
    if (isUnbounded != 0)
    {
        _4215 = _4177;
    }
    else
    {
        vec3 _4214;
        do
        {
            float _4190 = max(_4177.x, max(_4177.y, _4177.z));
            if (_4190 < 0.7599999904632568359375)
            {
                _4214 = _4177;
                break;
            }
            float _4196 = 1.0 - (0.0576000027358531951904296875 / (_4190 + (-0.519999980926513671875)));
            _4214 = mix(mix(vec3(_4196), (_4177 * _4196) / vec3(_4190), vec3(1.0 / ((0.1500000059604644775390625 * (_4190 - _4196)) + 1.0))), mix(_4177, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_4177, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _4177)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _4215 = _4214;
    }
    bool _4220;
    vec3 _4238;
    do
    {
        _4220 = mistAhead.w <= 0.0;
        if (_4220)
        {
            _4238 = viewPos;
            break;
        }
        vec3 _4225 = pass_TEXCOORD0 - mistEye;
        _4238 = mistEye + (_4225 * min(1.0 / max(dot(_4225, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _4310;
    do
    {
        if (fogThickness <= 0.0)
        {
            _4310 = _4215;
            break;
        }
        vec3 _4246 = pass_TEXCOORD0 - _4238;
        float _4251 = sqrt(dot(_4246, _4246) * dot(_396.xz, _396.xz));
        float _4260;
        if (_4251 > 9.9999997473787516355514526367188e-05)
        {
            _4260 = clamp(dot(_4246.xz, _396.xz) / _4251, 0.0, 1.0);
        }
        else
        {
            _4260 = 0.0;
        }
        float _4287 = max((_4238.y - fogFloor) * fogThinning, -4.0);
        float _4290 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _4291 = _4290 - _4287;
        float _4305;
        if (abs(_4291) > 0.001000000047497451305389404296875)
        {
            _4305 = (exp(-_4287) - exp(-_4290)) / _4291;
        }
        else
        {
            _4305 = exp(-_4287);
        }
        _4310 = mix(mix(fogColor, fogSunColor, vec3(_4260)) + (fogGlow * pow(clamp(dot(normalize(_4246), _396), 0.0, 1.0), 12.0)), _4215, vec3(exp(((-fogThickness) * length(_4246)) * _4305)));
        break;
    } while(false);
    vec3 _4444;
    do
    {
        if (_4220)
        {
            _4444 = _4310;
            break;
        }
        vec3 _4317 = pass_TEXCOORD0 - mistEye;
        float _4321 = dot(_4317, mistAhead.xyz);
        vec2 _4335 = vec2(0.5) + ((vec2(dot(_4317, mistAcross.xyz), dot(_4317, mistUpward.xyz)) * 0.5) / vec2(max(_4321, 9.9999997473787516355514526367188e-05)));
        float _4343 = sqrt(clamp(_4321 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _4346 = floor(_4343 + (-0.5));
        float _4347 = (_4343 - 1.0) - _4346;
        float _4348 = _4346 - 1.0;
        vec4 _4373;
        do
        {
            if (_4348 < 0.0)
            {
                _4373 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4363 = mistTile.xy * 0.5;
            _4373 = textureLod(mistMap, (vec2(_4348 - mistTile.z * trunc(_4348 / mistTile.z), floor(_4348 / mistTile.z)) + clamp(_4335, _4363, vec2(1.0) - _4363)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _4374 = 0.5 - _4347;
        float _4380 = min(_4346 + 1.0, mistUpward.w - 1.0);
        vec4 _4405;
        do
        {
            if (_4380 < 0.0)
            {
                _4405 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4395 = mistTile.xy * 0.5;
            _4405 = textureLod(mistMap, (vec2(_4380 - mistTile.z * trunc(_4380 / mistTile.z), floor(_4380 / mistTile.z)) + clamp(_4335, _4395, vec2(1.0) - _4395)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _4406 = 0.5 + _4347;
        vec4 _4434;
        do
        {
            if (_4346 < 0.0)
            {
                _4434 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4424 = mistTile.xy * 0.5;
            _4434 = textureLod(mistMap, (vec2(_4346 - mistTile.z * trunc(_4346 / mistTile.z), floor(_4346 / mistTile.z)) + clamp(_4335, _4424, vec2(1.0) - _4424)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _4439 = ((_4373 * ((0.5 * _4374) * _4374)) + (_4434 * (0.75 - (_4347 * _4347)))) + (_4405 * ((0.5 * _4406) * _4406));
        _4444 = (_4310 * _4439.w) + _4439.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_4444, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _913);
    gl_FragDepth = _827;
}
