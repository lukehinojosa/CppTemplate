// Made from lit_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. 7e58275c4a9d65b8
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

uniform sampler2D texture2;
uniform sampler2D texture1;
uniform sampler2D texture0;
uniform sampler2D texture3;
uniform sampler2D texture4;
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
in vec3 pass_TEXCOORD6;
in vec3 pass_TEXCOORD7;
in vec2 pass_TEXCOORD8;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _363;
    vec3 _366;
    vec3 _367;
    float _368;
    vec2 _326 = dFdx(pass_TEXCOORD1);
    vec2 _327 = dFdy(pass_TEXCOORD1);
    float _330 = _326.x;
    float _331 = _327.y;
    float _333 = _326.y;
    float _334 = _327.x;
    float _339 = max(sqrt(abs((_330 * _331) - (_333 * _334))), 9.9999999392252902907785028219223e-09);
    float _344 = max(log2(_339 * surfaceRaise.w), 0.0);
    vec2 _351 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_339 * 1.5)))));
    float _356 = fract(52.98291778564453125 * fract(dot(_351 - vec2(4096.0) * trunc(_351 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _360 = floor(max(_344 - 0.5, 0.0) + _356);
    float _794;
    vec3 _795;
    float _796;
    float _797;
    vec2 _798;
    do
    {
        _363 = normalize(pass_TEXCOORD3);
        float _364 = length(pass_TEXCOORD6);
        _366 = sunDirection;
        _367 = normalize(_366);
        _368 = dot(_367, _363);
        float _374 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _364);
        vec3 _376 = pass_TEXCOORD6 / vec3(_364);
        float _377 = dot(_376, _363);
        float _378 = max(_377, 0.119999997317790985107421875);
        float _383 = _374 * mix(1.0, 0.4000000059604644775390625, smoothstep(3.0, 12.0, _364 / sqrt(_378)));
        float _454;
        SPIRV_CROSS_BRANCH
        if (_383 < 1.0)
        {
            vec2 _443;
            do
            {
                if (surfaceDetail.y <= 1.0)
                {
                    _443 = pass_TEXCOORD1;
                    break;
                }
                vec2 _396 = floor(pass_TEXCOORD1);
                vec4 _402 = vec4(_396, _396 + vec2(1.0));
                uvec4 _408 = uvec4(_402 - (floor(_402 / vec4(surfaceDetail.y)) * surfaceDetail.y));
                uvec4 _413 = (_408.xzxz * uvec4(2654435761u)) + (_408.yyww * uvec4(2246822519u));
                uvec4 _416 = (_413 ^ (_413 >> uvec4(15u))) * uvec4(739982445u);
                uint _432 = (2u * ((((_416.x >> 31u) + ((_416.y >> 31u) << 1u)) + ((_416.z >> 31u) << 2u)) + ((_416.w >> 31u) << 3u))) & 31u;
                _443 = ((vec2(float((825968358u >> _432) & 3u), float((259139418u >> _432) & 3u)) + pass_TEXCOORD1) - _396) * 0.25;
                break;
            } while(false);
            _454 = textureLod(texture2, _443, _360).w / max(textureLod(texture2, pass_TEXCOORD1, 20.0).w, 0.0500000007450580596923828125);
        }
        else
        {
            _454 = 1.0;
        }
        float _458 = clamp(1.0 + (1.5 * (_454 - 1.0)), 0.300000011920928955078125, 1.7000000476837158203125);
        float _459 = 1.39999997615814208984375 * _458;
        float _462 = (1.39999997615814208984375 * mix(0.75, 1.10000002384185791015625, clamp(_368, 0.0, 1.0))) * _458;
        if (_374 <= 0.0)
        {
            _794 = _462;
            _795 = vec3(0.0);
            _796 = _459;
            _797 = gl_FragCoord.z;
            _798 = pass_TEXCOORD1;
            break;
        }
        vec3 _466 = dFdx(pass_TEXCOORD0);
        vec3 _467 = dFdy(pass_TEXCOORD0);
        float _470 = surfaceRaise.x * _374;
        vec3 _474 = (_376 - (_363 * _377)) * (_470 / _378);
        float _475 = dot(_466, _466);
        float _476 = dot(_466, _467);
        float _477 = dot(_467, _467);
        float _481 = max((_475 * _477) - (_476 * _476), 1.0000000031710768509710513471353e-30);
        float _482 = dot(_474, _466);
        float _484 = dot(_474, _467);
        vec2 _494 = (_326 * (((_477 * _482) - (_476 * _484)) / _481)) + (_327 * (((_475 * _484) - (_476 * _482)) / _481));
        vec2 _501 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _506 = dot(_501, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _511 = dot(vec2(-_501.y, _501.x), pass_TEXCOORD0.xz);
        vec3 _533 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _506) + (0.100000001490116119384765625 * _511))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _506) - (0.23000000417232513427734375 * _511)) + 1.7000000476837158203125)))));
        vec3 _536 = _533 - (_363 * dot(_533, _363));
        float _537 = dot(_536, _466);
        float _539 = dot(_536, _467);
        vec2 _550 = ((_326 * (((_477 * _537) - (_476 * _539)) / _481)) + (_327 * (((_475 * _539) - (_476 * _537)) / _481))) * _374;
        float _567 = floor(max((0.5 * (max(log2(max(min(length(_326), length(_327)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _344)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _356);
        int _574 = int(max(surfaceBend.w * clamp(2.0 / _364, 0.0, 1.0), 3.0));
        float _579 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _363)) / max(_470, 9.9999997473787516355514526367188e-06), 1.0);
        float _580 = length(_494);
        float _586 = 24.0 / max((_580 + (2.0 * length(_550))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _590 = ((_580 * surfaceDetail.w) / exp2(_567)) * 1.39999997615814208984375;
        float _595 = 0.5 * float((_574 - 1) * (_574 + 2));
        float _600;
        _600 = _579;
        float _598;
        float _602;
        int _604;
        float _606;
        float _663;
        float _664;
        float _665;
        float _597 = _595;
        float _601 = _579;
        int _603 = 0;
        float _605 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_603 < _574)
            {
                vec4 _622 = textureLod(texture1, ((pass_TEXCOORD1 + (_494 * _601)) - ((_550 * _601) * _601)) / vec2(surfaceDetail.y), _567);
                _606 = clamp(sqrt((_600 - _601) * _590) - 1.0, 0.0, 1.0);
                if ((_622.w + ((_622.w * (1.0 - _622.w)) * _606)) >= _601)
                {
                    _663 = _606;
                    _664 = _622.w;
                    _665 = _601;
                    break;
                }
                vec3 _640 = min(max(vec3(_601) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _622.xyz * _586);
                _604 = _603 + 1;
                float _659;
                if (_604 < _574)
                {
                    _659 = max(_601 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_603 + 2) * (0.5 + _356)) / _597, 1.0);
                }
                else
                {
                    _659 = _601;
                }
                _602 = _601 - max(max(_640.x, max(_640.y, _640.z)), _659);
                _598 = _597 - float(_603 + 2);
                _597 = _598;
                _600 = _601;
                _601 = _602;
                _603 = _604;
                _605 = _606;
                continue;
            }
            else
            {
                _663 = _605;
                _664 = 0.0;
                _665 = 0.0;
                break;
            }
        }
        float _670;
        float _672;
        _670 = _664;
        _672 = _665;
        float _667 = _600;
        int _674 = 0;
        SPIRV_CROSS_LOOP
        for (; _674 < 2; )
        {
            float _678 = _667 + _672;
            float _679 = 0.5 * _678;
            vec4 _692 = textureLod(texture1, ((pass_TEXCOORD1 + (_494 * _679)) - ((_550 * _679) * _679)) / vec2(surfaceDetail.y), _567);
            float _693 = _692.w;
            bool _698 = (_693 + ((_693 * (1.0 - _693)) * _663)) >= _679;
            _667 = _698 ? _667 : _679;
            _670 = _698 ? _693 : _670;
            _672 = _698 ? _679 : _672;
            _674++;
            continue;
        }
        vec2 _700 = pass_TEXCOORD1 + (_494 * _672);
        float _701 = min(_670, _672);
        int _703 = max((_574 / 5), 1);
        float _767;
        do
        {
            bool _710;
            if (_368 > 0.0199999995529651641845703125)
            {
                _710 = _701 > 0.980000019073486328125;
            }
            else
            {
                _710 = true;
            }
            if (_710)
            {
                _767 = 1.0;
                break;
            }
            vec3 _714 = _367 - (_363 * _368);
            vec3 _716 = _714 * (surfaceRaise.x / _368);
            float _717 = dot(_716, _466);
            float _719 = dot(_716, _467);
            vec2 _729 = (_326 * (((_477 * _717) - (_476 * _719)) / _481)) + (_327 * (((_475 * _719) - (_476 * _717)) / _481));
            float _735 = min(1.0 - _701, (0.5 * _368) / max(length(_714), 0.00999999977648258209228515625));
            float _737;
            _737 = 0.0;
            SPIRV_CROSS_LOOP
            for (int _740 = 1; _740 <= _703; )
            {
                float _747 = (_735 * float(_740)) / float(_703);
                float _748 = _701 + _747;
                _737 = max(_737, clamp((textureLod(texture1, ((_700 + (_729 * _747)) - ((_550 * _748) * _748)) / vec2(surfaceDetail.y), _567).w - _748) * 3.0, 0.0, 1.0));
                _740++;
                continue;
            }
            _767 = 1.0 - _737;
            break;
        } while(false);
        float _779 = min(((0.5 * (_701 + _672)) * _470) / (_378 * _364), 0.89999997615814208984375);
        float _780 = 0.5 * _779;
        _794 = mix(_462, _767 * mix(surfaceRaise.y, 1.10000002384185791015625, _701), _383);
        _795 = pass_TEXCOORD7 * _780;
        _796 = mix(_459, _701, _383);
        _797 = gl_FragCoord.z + (((_780 / (1.0 - _779)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _798 = _700 - ((_550 * _672) * _672);
        break;
    } while(false);
    vec2 _853;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _853 = _798;
            break;
        }
        vec2 _806 = floor(_798);
        vec4 _812 = vec4(_806, _806 + vec2(1.0));
        uvec4 _818 = uvec4(_812 - (floor(_812 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _823 = (_818.xzxz * uvec4(2654435761u)) + (_818.yyww * uvec4(2246822519u));
        uvec4 _826 = (_823 ^ (_823 >> uvec4(15u))) * uvec4(739982445u);
        uint _842 = (2u * ((((_826.x >> 31u) + ((_826.y >> 31u) << 1u)) + ((_826.z >> 31u) << 2u)) + ((_826.w >> 31u) << 3u))) & 31u;
        _853 = ((vec2(float((825968358u >> _842) & 3u), float((259139418u >> _842) & 3u)) + _798) - _806) * 0.25;
        break;
    } while(false);
    vec4 _857 = textureLod(texture0, _853, _360);
    vec3 _862 = textureLod(texture0, _853, 20.0).xyz;
    vec4 _882 = (vec4(max(_862 + ((_857.xyz - _862) * (1.0 + clamp((_344 - 1.5) * 0.25, 0.0, 1.0))), _862 * 0.300000011920928955078125), _857.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _883 = _882.w;
    if (_883 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _889 = _882.xyz;
    vec3 _894 = _889 * ((_889 * ((_889 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _899 = normalize(pass_TEXCOORD6);
    float _901 = clamp(5.0 - _344, 0.0, 1.0);
    float _914;
    if ((surfaceMaps & 1) != 0)
    {
        _914 = surfaceNumbers.x * textureLod(texture1, _853, _360).x;
    }
    else
    {
        _914 = surfaceNumbers.x;
    }
    bool _920;
    if ((surfaceMaps & 4) != 0)
    {
        _920 = _901 > 0.0;
    }
    else
    {
        _920 = false;
    }
    float _930;
    if (_920)
    {
        _930 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _853, _360).x, _901);
    }
    else
    {
        _930 = surfaceNumbers.y;
    }
    float _940;
    if ((surfaceMaps & 8) != 0)
    {
        _940 = textureLod(texture4, _853, _360).x;
    }
    else
    {
        _940 = 1.0;
    }
    bool _950;
    if ((surfaceMaps & 2) != 0)
    {
        _950 = _901 > 0.0;
    }
    else
    {
        _950 = false;
    }
    vec3 _995;
    if (_950)
    {
        float _955 = surfaceNumbers.z * _901;
        vec3 _964 = ((textureLod(texture2, _853, _360).xyz * 2.0) - vec3(1.0)) * vec3(_955, _955, 1.0);
        vec3 _965 = dFdx(pass_TEXCOORD0);
        vec3 _967 = cross(dFdy(pass_TEXCOORD0), _363);
        vec3 _968 = cross(_363, _965);
        vec3 _971 = (_967 * _330) + (_968 * _334);
        vec3 _974 = (_967 * _333) + (_968 * _331);
        float _983 = inversesqrt(max(max(dot(_971, _971), dot(_974, _974)), 9.9999996826552253889678874634872e-21)) * ((dot(_965, _967) < 0.0) ? (-1.0) : 1.0);
        _995 = normalize((((_971 * _983) * _964.x) - ((_974 * _983) * _964.y)) + (_363 * _964.z));
    }
    else
    {
        _995 = _363;
    }
    float _996 = clamp(_930, 0.07999999821186065673828125, 1.0);
    vec3 _997 = dFdx(_995);
    vec3 _998 = dFdy(_995);
    float _1003 = _996 * _996;
    float _1009 = sqrt(sqrt(clamp((_1003 * _1003) + min(0.25 * (dot(_997, _997) + dot(_998, _998)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1011 = _894 * (1.0 - _914);
    vec3 _1018 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _894, vec3(_914));
    float _1020 = max(dot(_995, _899), 0.001000000047497451305389404296875);
    vec3 _1023 = pass_TEXCOORD0 - viewPos;
    float _1026 = dot(_1023, viewForward);
    float _1084;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _1084 = 1.0;
            break;
        }
        vec2 _1041 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _1042 = floor(_1041);
        vec2 _1043 = _1041 - _1042;
        float _1045;
        float _1048;
        _1045 = 0.0;
        _1048 = 0.0;
        for (int _1050 = 0; _1050 < 4; )
        {
            vec2 _1058 = vec2(float(_1050 - 2 * (_1050 / 2)), float(_1050 / 2));
            vec4 _1067 = textureLod(nookMap, ((_1042 + _1058) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _1069 = mix(vec2(1.0) - _1043, _1043, _1058);
            float _1080 = ((_1069.x * _1069.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_1067.y - _1026) / max(_1026, 0.100000001490116119384765625)));
            _1045 += _1080;
            _1048 += (_1067.x * _1080);
            _1050++;
            continue;
        }
        _1084 = _1048 / _1045;
        break;
    } while(false);
    bool _1086 = (surfaceMaps & 32) != 0;
    float _1091;
    if (_1086)
    {
        _1091 = mix(1.0, _1084, 0.5);
    }
    else
    {
        _1091 = _1084;
    }
    float _1092 = min(_940 * mix(surfaceRaise.y, 1.0, _796), _1091);
    vec3 _1093 = _995 * _995;
    bool _1095 = _995.x < 0.0;
    float _1099 = _1093.x;
    bool _1102 = _995.y < 0.0;
    float _1106 = _1093.y;
    bool _1110 = _995.z < 0.0;
    float _1114 = _1093.z;
    vec3 _1117 = (((ambientCube[int(_1095)] * _1099) + (ambientCube[_1102 ? 3 : 2] * _1106)) + (ambientCube[_1110 ? 5 : 4] * _1114)).xyz;
    vec3 _1158;
    if (_1086)
    {
        vec3 _1124 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1125 = _363 * _363;
        _1158 = ((_1124 * _1124) * bakedRange) * clamp(_1117 / max((((ambientCube[int(_363.x < 0.0)] * _1125.x) + (ambientCube[(_363.y < 0.0) ? 3 : 2] * _1125.y)) + (ambientCube[(_363.z < 0.0) ? 5 : 4] * _1125.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _1158 = _1117;
    }
    vec3 _1162 = _1158 * (1.0 + surfaceMoreSky);
    bool _1165 = capsuleCount > 0;
    float _1294;
    if (_1165)
    {
        float _1169;
        _1169 = 0.0;
        float _1170;
        int _1172 = 0;
        for (;;)
        {
            bool _1180;
            if (_1172 < 16)
            {
                _1180 = _1172 < capsuleCount;
            }
            else
            {
                _1180 = false;
            }
            if (_1180)
            {
                vec3 _1185 = capsuleBodies[_1172].xyz - pass_TEXCOORD0;
                if (dot(_1185, _1185) > (capsuleBodies[_1172].w * capsuleBodies[_1172].w))
                {
                    _1170 = _1169;
                    int _1173 = _1172 + 1;
                    _1169 = _1170;
                    _1172 = _1173;
                    continue;
                }
                int _1195 = int(capsuleParts[_1172].x);
                int _1198 = int(capsuleParts[_1172].y);
                float _1200;
                _1200 = _1169;
                float _1201;
                int _1203 = _1195;
                for (;;)
                {
                    bool _1212;
                    if (_1203 < (_1195 + _1198))
                    {
                        _1212 = _1203 < 96;
                    }
                    else
                    {
                        _1212 = false;
                    }
                    if (_1212)
                    {
                        vec3 _1222 = ((capsuleFrom[_1203].xyz + capsuleTo[_1203].xyz) * 0.5) - pass_TEXCOORD0;
                        if (dot(_1222, _1222) < (capsuleTo[_1203].w * capsuleTo[_1203].w))
                        {
                            vec3 _1231 = capsuleFrom[_1203].xyz - pass_TEXCOORD0;
                            vec3 _1232 = capsuleTo[_1203].xyz - pass_TEXCOORD0;
                            vec3 _1233 = _1232 - _1231;
                            float _1235 = max(dot(_1233, _1233), 9.9999999392252902907785028219223e-09);
                            float _1238 = (-dot(_1231, _1233)) / _1235;
                            vec3 _1241 = _1231 + (_1233 * clamp(_1238, 0.0, 1.0));
                            float _1243 = max(length(_1241), capsuleFrom[_1203].w);
                            float _1248 = inversesqrt(_1235);
                            vec3 _1249 = _1233 * _1248;
                            float _1251 = max(length(_1231), capsuleFrom[_1203].w);
                            float _1253 = max(length(_1232), capsuleFrom[_1203].w);
                            float _1279 = capsuleTo[_1203].w - ((0.5 * _1235) * _1248);
                            _1201 = _1200 + ((clamp((((dot(_995, _1231) / _1251) + (dot(_995, _1232) / _1253)) + ((2.0 * dot(_995, _1241)) / _1243)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1243) * _1243) / max(_1279 * _1279, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1203].w * capsuleFrom[_1203].w) / (_1243 * _1243)) + (((0.6366198062896728515625 * capsuleFrom[_1203].w) / max(length(_1231 + (_1233 * _1238)), capsuleFrom[_1203].w)) * abs((dot(_1232, _1249) / _1253) - (dot(_1231, _1249) / _1251)))));
                        }
                        else
                        {
                            _1201 = _1200;
                        }
                        _1200 = _1201;
                        _1203++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                _1170 = _1200;
                int _1173 = _1172 + 1;
                _1169 = _1170;
                _1172 = _1173;
                continue;
            }
            else
            {
                break;
            }
        }
        _1294 = _1092 * exp(-_1169);
    }
    else
    {
        _1294 = _1092;
    }
    vec3 _1296 = reflect(-_899, _995);
    float _1300 = clamp((_1009 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _1302 = min(floor(_1300), 4.0);
    vec4 _1304;
    _1304 = vec4(0.0);
    vec4 _1305;
    int _1307 = 0;
    for (;;)
    {
        bool _1317;
        if (_1307 < 4)
        {
            _1317 = _1307 < roomCount;
        }
        else
        {
            _1317 = false;
        }
        if (_1317)
        {
            vec3 _1326 = roomHigh[_1307].xyz - pass_TEXCOORD0;
            vec3 _1327 = min(pass_TEXCOORD0 - roomLow[_1307].xyz, _1326);
            float _1333 = min(_1327.x, min(_1327.y, _1327.z)) + 0.0500000007450580596923828125;
            float _1338 = clamp(_1333 * 2.857142925262451171875, 0.0, 1.0) + ((_1333 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1338 <= 0.0)
            {
                _1305 = _1304;
                int _1308 = _1307 + 1;
                _1304 = _1305;
                _1307 = _1308;
                continue;
            }
            float _1342 = _1296.x;
            float _1349;
            if (_1342 < 0.0)
            {
                _1349 = min(_1342, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1349 = max(_1342, 9.9999997473787516355514526367188e-06);
            }
            float _1350 = _1296.y;
            float _1357;
            if (_1350 < 0.0)
            {
                _1357 = min(_1350, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1357 = max(_1350, 9.9999997473787516355514526367188e-06);
            }
            float _1358 = _1296.z;
            float _1365;
            if (_1358 < 0.0)
            {
                _1365 = min(_1358, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1365 = max(_1358, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1366 = vec3(_1349, _1357, _1365);
            vec3 _1370 = max((roomLow[_1307].xyz - pass_TEXCOORD0) / _1366, _1326 / _1366);
            vec3 _1383 = normalize((pass_TEXCOORD0 + (_1366 * max(min(_1370.x, min(_1370.y, _1370.z)), 0.0))) - roomPlace[_1307].xyz);
            float _1385 = exp2(-_1302);
            vec2 _1388 = vec2(2.0, reflectionRows);
            float _1391 = reflectionSize * _1385;
            vec3 _1401 = _1383 / vec3((abs(_1383.x) + abs(_1383.y)) + abs(_1383.z));
            vec2 _1408 = vec2((_1401.x < 0.0) ? (-1.0) : 1.0, (_1401.z < 0.0) ? (-1.0) : 1.0);
            bool _1410 = _1401.y >= 0.0;
            vec2 _1419;
            if (_1410)
            {
                _1419 = _1401.xz;
            }
            else
            {
                _1419 = (vec2(1.0) - abs(_1401.zx)) * _1408;
            }
            float _1429 = float(_1307);
            float _1440 = exp2((-1.0) - _1302);
            float _1441 = reflectionSize * _1440;
            vec2 _1450;
            if (_1410)
            {
                _1450 = _1401.xz;
            }
            else
            {
                _1450 = (vec2(1.0) - abs(_1401.zx)) * _1408;
            }
            vec3 _1471 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1385), _1429) + ((((((_1419 * 0.5) + vec2(0.5)) * (_1391 - 2.0)) + vec2(1.0)) / vec2(_1391)) * _1385)) / _1388, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1440), _1429) + ((((((_1450 * 0.5) + vec2(0.5)) * (_1441 - 2.0)) + vec2(1.0)) / vec2(_1441)) * _1440)) / _1388, 0.0).xyz, vec3(_1300 - _1302));
            _1305 = _1304 + (vec4(_1471, 1.0) * _1338);
            int _1308 = _1307 + 1;
            _1304 = _1305;
            _1307 = _1308;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1492;
    if (_1304.w > 0.0)
    {
        _1492 = vec4(_1304.xyz / vec3(_1304.w), clamp(_1304.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1492 = vec4(0.0);
    }
    vec4 _1494;
    _1494 = vec4(0.0);
    vec4 _1495;
    int _1497 = 0;
    for (;;)
    {
        bool _1507;
        if (_1497 < 4)
        {
            _1507 = _1497 < roomCount;
        }
        else
        {
            _1507 = false;
        }
        if (_1507)
        {
            vec3 _1516 = roomHigh[_1497].xyz - pass_TEXCOORD0;
            vec3 _1517 = min(pass_TEXCOORD0 - roomLow[_1497].xyz, _1516);
            float _1523 = min(_1517.x, min(_1517.y, _1517.z)) + 0.0500000007450580596923828125;
            float _1528 = clamp(_1523 * 2.857142925262451171875, 0.0, 1.0) + ((_1523 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1528 <= 0.0)
            {
                _1495 = _1494;
                int _1498 = _1497 + 1;
                _1494 = _1495;
                _1497 = _1498;
                continue;
            }
            float _1537;
            if (_1095)
            {
                _1537 = min(_995.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1537 = max(_995.x, 9.9999997473787516355514526367188e-06);
            }
            float _1543;
            if (_1102)
            {
                _1543 = min(_995.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1543 = max(_995.y, 9.9999997473787516355514526367188e-06);
            }
            float _1549;
            if (_1110)
            {
                _1549 = min(_995.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1549 = max(_995.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1550 = vec3(_1537, _1543, _1549);
            vec3 _1554 = max((roomLow[_1497].xyz - pass_TEXCOORD0) / _1550, _1516 / _1550);
            vec3 _1567 = normalize((pass_TEXCOORD0 + (_1550 * max(min(_1554.x, min(_1554.y, _1554.z)), 0.0))) - roomPlace[_1497].xyz);
            float _1573 = reflectionSize * 0.03125;
            vec3 _1583 = _1567 / vec3((abs(_1567.x) + abs(_1567.y)) + abs(_1567.z));
            vec2 _1601;
            if (_1583.y >= 0.0)
            {
                _1601 = _1583.xz;
            }
            else
            {
                _1601 = (vec2(1.0) - abs(_1583.zx)) * vec2((_1583.x < 0.0) ? (-1.0) : 1.0, (_1583.z < 0.0) ? (-1.0) : 1.0);
            }
            _1495 = _1494 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_1497)) + ((((((_1601 * 0.5) + vec2(0.5)) * (_1573 - 2.0)) + vec2(1.0)) / vec2(_1573)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _1528);
            int _1498 = _1497 + 1;
            _1494 = _1495;
            _1497 = _1498;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1638;
    if (_1494.w > 0.0)
    {
        _1638 = vec4(_1494.xyz / vec3(_1494.w), clamp(_1494.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1638 = vec4(0.0);
    }
    bool _1641 = skyRow >= 0;
    bool _1647;
    if (_1641)
    {
        _1647 = bakedRange <= 0.0;
    }
    else
    {
        _1647 = false;
    }
    vec3 _1720;
    if (_1647)
    {
        float _1677 = reflectionSize * 0.03125;
        vec3 _1684 = _995 / vec3((abs(_995.x) + abs(_995.y)) + abs(_995.z));
        vec2 _1702;
        if (_1684.y >= 0.0)
        {
            _1702 = _1684.xz;
        }
        else
        {
            _1702 = (vec2(1.0) - abs(_1684.zx)) * vec2((_1684.x < 0.0) ? (-1.0) : 1.0, (_1684.z < 0.0) ? (-1.0) : 1.0);
        }
        _1720 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_1702 * 0.5) + vec2(0.5)) * (_1677 - 2.0)) + vec2(1.0)) / vec2(_1677)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _1671;
        do
        {
            if (bakedRange > 0.0)
            {
                _1671 = _1117;
                break;
            }
            _1671 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_995.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _995.y)));
            break;
        } while(false);
        _1720 = _1671;
    }
    float _1729 = clamp(dot(_1162, vec3(0.333000004291534423828125)) / max(dot(mix(_1720, _1638.xyz, vec3(_1638.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _1731 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1009) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1732 = _1731.x;
    vec2 _1742 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1732 * _1732, exp2((-9.27999973297119140625) * _1020)) * _1732) + _1731.y)) + _1731.zw;
    float _1748 = clamp(50.0 * _1018.y, 0.0, 1.0);
    bool _1757;
    if (_1641)
    {
        _1757 = bakedRange <= 0.0;
    }
    else
    {
        _1757 = false;
    }
    vec3 _1899;
    if (_1757)
    {
        float _1812 = exp2(-_1302);
        vec2 _1815 = vec2(2.0, reflectionRows);
        float _1818 = reflectionSize * _1812;
        vec3 _1828 = _1296 / vec3((abs(_1296.x) + abs(_1296.y)) + abs(_1296.z));
        vec2 _1835 = vec2((_1828.x < 0.0) ? (-1.0) : 1.0, (_1828.z < 0.0) ? (-1.0) : 1.0);
        bool _1837 = _1828.y >= 0.0;
        vec2 _1846;
        if (_1837)
        {
            _1846 = _1828.xz;
        }
        else
        {
            _1846 = (vec2(1.0) - abs(_1828.zx)) * _1835;
        }
        float _1856 = float(skyRow);
        float _1867 = exp2((-1.0) - _1302);
        float _1868 = reflectionSize * _1867;
        vec2 _1877;
        if (_1837)
        {
            _1877 = _1828.xz;
        }
        else
        {
            _1877 = (vec2(1.0) - abs(_1828.zx)) * _1835;
        }
        _1899 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1812), _1856) + ((((((_1846 * 0.5) + vec2(0.5)) * (_1818 - 2.0)) + vec2(1.0)) / vec2(_1818)) * _1812)) / _1815, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1867), _1856) + ((((((_1877 * 0.5) + vec2(0.5)) * (_1868 - 2.0)) + vec2(1.0)) / vec2(_1868)) * _1867)) / _1815, 0.0).xyz, vec3(_1300 - _1302));
    }
    else
    {
        vec3 _1810;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1768 = _1296 * _1296;
                _1810 = (((ambientCube[int(_1296.x < 0.0)] * _1768.x) + (ambientCube[(_1296.y < 0.0) ? 3 : 2] * _1768.y)) + (ambientCube[(_1296.z < 0.0) ? 5 : 4] * _1768.z)).xyz;
                break;
            }
            float _1797 = _1296.y;
            float _1802 = _1009 * _1009;
            _1810 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1797, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1802, 0.0199999995529651641845703125 + _1802, _1797)));
            break;
        } while(false);
        _1899 = _1810;
    }
    vec3 _1921 = ((_1162 * _1011) * _1294) + ((mix(_1899 * _1729, _1492.xyz * mix(1.0, _1729, clamp(_1009 * 2.0, 0.0, 1.0)), vec3(_1492.w)) * ((_1018 * _1742.x) + vec3(_1742.y * _1748))) * clamp((pow(_1020 + _1294, exp2(((-16.0) * _1009) - 1.0)) - 1.0) + _1294, 0.0, 1.0));
    vec3 _1953;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1927 = -_995;
        _1953 = _1921 + ((((((ambientCube[int(_1927.x < 0.0)] * _1099) + (ambientCube[(_1927.y < 0.0) ? 3 : 2] * _1106)) + (ambientCube[(_1927.z < 0.0) ? 5 : 4] * _1114)).xyz * surfaceGlow.w) * _1011) * _1294);
    }
    else
    {
        _1953 = _1921;
    }
    vec3 _2927;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1968;
        int _1973;
        float _2619;
        do
        {
            _1968 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1969 = dFdx(_1968);
            vec3 _1970 = dFdy(_1968);
            vec3 _1971 = _1968 + _795;
            _1973 = shadowsEnabled;
            if (_1973 == 0)
            {
                _2619 = 0.0;
                break;
            }
            if (_368 <= 0.0)
            {
                _2619 = 1.0;
                break;
            }
            float _1980 = _1971.z;
            if (_1980 > 1.0)
            {
                _2619 = 0.0;
                break;
            }
            float _1987 = 1.0 - (32.0 * shadowTexel);
            vec2 _1991 = _1971.xy - vec2(0.5);
            vec2 _1996 = abs((_1991 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _2000 = max(_1996.x, _1996.y) * 2.0;
            bool _2007;
            if (_2000 >= _1987)
            {
                _2007 = shadowCount > 1;
            }
            else
            {
                _2007 = false;
            }
            float _2021;
            if (_2007)
            {
                vec2 _2016 = abs((_1991 * shadowAreas[1].x) + shadowAreas[1].yz);
                _2021 = max(_2016.x, _2016.y) * 2.0;
            }
            else
            {
                _2021 = _2000;
            }
            bool _2029;
            if (_2021 >= _1987)
            {
                _2029 = shadowCount > 2;
            }
            else
            {
                _2029 = false;
            }
            float _2043;
            if (_2029)
            {
                vec2 _2038 = abs((_1991 * shadowAreas[2].x) + shadowAreas[2].yz);
                _2043 = max(_2038.x, _2038.y) * 2.0;
            }
            else
            {
                _2043 = _2021;
            }
            bool _2051;
            if (_2043 >= _1987)
            {
                _2051 = shadowCount > 3;
            }
            else
            {
                _2051 = false;
            }
            float _2065;
            if (_2051)
            {
                vec2 _2060 = abs((_1991 * shadowAreas[3].x) + shadowAreas[3].yz);
                _2065 = max(_2060.x, _2060.y) * 2.0;
            }
            else
            {
                _2065 = _2043;
            }
            int _2066 = _2051 ? 3 : (_2029 ? 2 : int(_2007));
            if (_2065 >= _1987)
            {
                _2619 = 0.0;
                break;
            }
            float _2075 = _1969.x;
            float _2076 = _1970.y;
            float _2078 = _1969.y;
            float _2079 = _1970.x;
            float _2082 = _1969.z;
            float _2084 = _1970.z;
            float _2100 = min(max(sqrt(1.0 - min(_368 * _368, 1.0)) / _368, ((length(vec2((_2082 * _2076) - (_2078 * _2084), (_2075 * _2084) - (_2082 * _2079))) / max(abs((_2075 * _2076) - (_2078 * _2079)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _2104 = bvec3(abs(_367.y) > 0.9900000095367431640625);
            vec3 _2107 = normalize(cross(vec3(_2104.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _2104.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _2104.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _367));
            vec2 _2115 = (vec2(dot(_363, _2107), dot(_363, cross(_367, _2107))) * 1.5) * clamp(_2100 * 0.25, 0.0, 1.0);
            float _2472;
            if (softShadows != 0)
            {
                float _2471;
                do
                {
                    vec2 _2266 = vec2(float(_2066 - 2 * (_2066 / 2)), float(_2066 / 2));
                    vec2 _2273 = vec3(((_1991 * shadowAreas[_2066].x) + vec2(0.5)) + shadowAreas[_2066].yz, _1980).xy + (_2115 * shadowTexel);
                    float _2274 = _1980 - ((shadowTexelDepth / shadowAreas[_2066].x) * (1.0 + (2.5 * _2100)));
                    vec3 _2277 = vec3(_2273, _2274);
                    float _2280 = tan(sunSize);
                    float _2287 = max(min(9.5 / max(_2280 * shadowAreas[_2066].x, 9.9999999747524270787835121154785e-07), _2274 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _2290 = ((_2287 * _2280) * shadowAreas[_2066].x) * shadowTexel;
                    float _2294 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _2298 = (((_2100 * _2290) / shadowTexel) * shadowTexelDepth) / shadowAreas[_2066].x;
                    vec2 _2302 = _2266 + _2277.xy;
                    float _2310;
                    _2310 = 1.0 - textureLod(shadowMap, vec3(_2302 * shadowSpace, _2274), 0.0);
                    for (int _2313 = 0; _2313 < 8; )
                    {
                        float _2317 = float(_2313);
                        float _2320 = (_2317 * 2.3999631404876708984375) + (_2294 * 6.283185482025146484375);
                        vec2 _2327 = vec2(cos(_2320), sin(_2320)) * sqrt((_2317 + 0.5) * 0.125);
                        vec2 _2328 = _2327 * _2290;
                        float _2331 = (-_2298) * length(_2327);
                        _2310 += (1.0 - textureLod(shadowMap, vec3((_2302 + vec3(_2328, _2331).xy) * shadowSpace, _2274 + min(_2331, 0.0)), 0.0));
                        _2313++;
                        continue;
                    }
                    bool _2349;
                    if (_2310 >= 0.00999999977648258209228515625)
                    {
                        _2349 = _2310 > 8.9899997711181640625;
                    }
                    else
                    {
                        _2349 = true;
                    }
                    if (_2349)
                    {
                        _2471 = float(_2310 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _2354 = _1969.xy;
                    vec2 _2357 = _1970.xy;
                    vec2 _2360 = abs(_2354 * shadowAreas[_2066].x) + abs(_2357 * shadowAreas[_2066].x);
                    float _2367 = min(1.0, (10.0 * shadowTexel) / max(max(_2360.x, _2360.y), 1.0000000116860974230803549289703e-07));
                    float _2369;
                    _2369 = 0.0;
                    float _2370;
                    for (int _2372 = 0; _2372 < 8; _2369 = _2370, _2372++)
                    {
                        float _2378 = float(_2372);
                        float _2379 = _2378 * 2.3999631404876708984375;
                        float _2381 = _2379 + ((1.0 - _2294) * 6.283185482025146484375);
                        float _2387 = sqrt((_2378 + 0.5) * 0.125);
                        vec2 _2390 = ((vec2(cos(_2381), sin(_2381)) * _2387) * 0.5) * _2367;
                        float _2391 = _2390.x;
                        float _2394 = _2390.y;
                        vec3 _2405 = _2277 + vec3(((_2354 * _2391) * shadowAreas[_2066].x) + ((_2357 * _2394) * shadowAreas[_2066].x), min((_2391 * _2082) + (_2394 * _2084), 0.0));
                        float _2407 = _2379 + (_2294 * 6.283185482025146484375);
                        vec2 _2414 = (((vec2(cos(_2407), sin(_2407)) * _2387) * _2280) * shadowAreas[_2066].x) * shadowTexel;
                        float _2419;
                        float _2421;
                        _2419 = 1.0;
                        _2421 = 1.0;
                        float _2416 = 0.0;
                        int _2423 = 0;
                        for (; _2423 < (4 + min(softShadows, 0)); )
                        {
                            float _2433 = ((float(_2423) + 0.5) + (0.5 * _2294)) * 0.25;
                            float _2436 = ((_2287 - 1.0) * _2433) * _2433;
                            float _2417 = 1.0 + _2436;
                            vec2 _2437 = _2414 * _2417;
                            float _2439 = ((-1.0) - _2436) * shadowTexelDepth;
                            float _2440 = _2437.x;
                            vec2 _2446 = _2266 + _2405.xy;
                            float _2420 = textureLod(shadowMap, vec3((_2446 + vec3(_2440, _2437.y, _2439).xy) * shadowSpace, _2405.z + min(_2439, 0.0)), 0.0);
                            float _2455 = (-_2416) * shadowTexelDepth;
                            _2416 = _2417;
                            _2419 = _2420;
                            _2421 *= (1.0 - clamp(_2420 - textureLod(shadowMap, vec3((_2446 + vec3(_2440, _2437.y, _2455).xy) * shadowSpace, _2405.z + min(_2455, 0.0)), 0.0), 0.0, 1.0));
                            _2423++;
                            continue;
                        }
                        _2370 = _2369 + (_2421 * _2419);
                    }
                    _2471 = _2369 * 0.125;
                    break;
                } while(false);
                _2472 = _2471;
            }
            else
            {
                vec3 _2136 = vec3(_1969.xy * shadowAreas[_2066].x, _2082);
                vec3 _2141 = vec3(_1970.xy * shadowAreas[_2066].x, _2084);
                float _2151 = shadowTexel * 0.75;
                vec2 _2154 = vec3(((_1991 * shadowAreas[_2066].x) + vec2(0.5)) + shadowAreas[_2066].yz, _1980).xy + (_2115 * shadowTexel);
                float _2155 = _1980 - ((shadowTexelDepth / shadowAreas[_2066].x) * (1.0 + (2.5 * _2100)));
                vec2 _2163 = abs(_2136.xy) + abs(_2141.xy);
                float _2167 = max(max(_2163.x, _2163.y), 1.0000000116860974230803549289703e-07);
                float _2170 = min(1.0, (10.0 * shadowTexel) / _2167);
                float _2171 = 0.560000002384185791015625 * _2170;
                vec3 _2172 = _2136 * _2171;
                float _2173 = 0.189999997615814208984375 * _2170;
                vec3 _2174 = _2136 * _2173;
                vec3 _2175 = _2141 * _2171;
                vec3 _2176 = _2141 * _2173;
                float _2178 = shadowTexel * (-0.75);
                vec3 _2180 = (_2174 + _2175) + vec3(_2178, _2178, 0.0);
                vec2 _2184 = vec2(float(_2066 - 2 * (_2066 / 2)), float(_2066 / 2)) + vec3(_2154, _2155).xy;
                vec3 _2197 = (_2172 - _2176) + vec3(_2151, _2178, 0.0);
                vec3 _2211 = (_2176 - _2172) + vec3(_2178, _2151, 0.0);
                vec3 _2225 = (vec3(_2151, _2151, 0.0) - _2174) - _2175;
                float _2238 = 2.5 * shadowTexel;
                _2472 = clamp(((((((textureLod(shadowMap, vec3((_2184 + _2180.xy) * shadowSpace, _2155 + min(_2180.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2184 + _2197.xy) * shadowSpace, _2155 + min(_2197.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2184 + _2211.xy) * shadowSpace, _2155 + min(_2211.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2184 + _2225.xy) * shadowSpace, _2155 + min(_2225.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2238 / clamp(1.5 * _2167, shadowTexel * 0.3125, _2238), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _2476 = clamp(((_2065 - _1987) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _2617;
            if (_2476 > 0.0)
            {
                int _2480 = _2066 + 1;
                float _2615;
                if (_2480 < shadowCount)
                {
                    vec3 _2501 = vec3(_1969.xy * shadowAreas[_2480].x, _2082);
                    vec3 _2506 = vec3(_1970.xy * shadowAreas[_2480].x, _2084);
                    float _2516 = shadowTexel * 0.75;
                    vec2 _2519 = vec3(((_1991 * shadowAreas[_2480].x) + vec2(0.5)) + shadowAreas[_2480].yz, _1980).xy + (_2115 * shadowTexel);
                    float _2520 = _1980 - ((shadowTexelDepth / shadowAreas[_2480].x) * (1.0 + (2.5 * _2100)));
                    vec2 _2528 = abs(_2501.xy) + abs(_2506.xy);
                    float _2532 = max(max(_2528.x, _2528.y), 1.0000000116860974230803549289703e-07);
                    float _2535 = min(1.0, (10.0 * shadowTexel) / _2532);
                    float _2536 = 0.560000002384185791015625 * _2535;
                    vec3 _2537 = _2501 * _2536;
                    float _2538 = 0.189999997615814208984375 * _2535;
                    vec3 _2539 = _2501 * _2538;
                    vec3 _2540 = _2506 * _2536;
                    vec3 _2541 = _2506 * _2538;
                    float _2543 = shadowTexel * (-0.75);
                    vec3 _2545 = (_2539 + _2540) + vec3(_2543, _2543, 0.0);
                    vec2 _2549 = vec2(float(_2480 - 2 * (_2480 / 2)), float(_2480 / 2)) + vec3(_2519, _2520).xy;
                    vec3 _2562 = (_2537 - _2541) + vec3(_2516, _2543, 0.0);
                    vec3 _2576 = (_2541 - _2537) + vec3(_2543, _2516, 0.0);
                    vec3 _2590 = (vec3(_2516, _2516, 0.0) - _2539) - _2540;
                    float _2603 = 2.5 * shadowTexel;
                    _2615 = clamp(((((((textureLod(shadowMap, vec3((_2549 + _2545.xy) * shadowSpace, _2520 + min(_2545.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2549 + _2562.xy) * shadowSpace, _2520 + min(_2562.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2549 + _2576.xy) * shadowSpace, _2520 + min(_2576.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2549 + _2590.xy) * shadowSpace, _2520 + min(_2590.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2603 / clamp(1.5 * _2532, shadowTexel * 0.3125, _2603), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _2615 = 1.0;
                }
                _2617 = mix(_2472, _2615, _2476);
            }
            else
            {
                _2617 = _2472;
            }
            _2619 = 1.0 - _2617;
            break;
        } while(false);
        float _2620 = 1.0 - _2619;
        float _2661;
        if (softShadows != 0)
        {
            float _2637 = (0.02999999932944774627685546875 * _1026) + 0.0199999995529651641845703125;
            bool _2640 = abs(dFdx(_1026)) < _2637;
            float _2645 = float(abs(dFdy(_1026)) < _2637);
            float _2656 = 2.0;
            float _2657 = 1.0;
            _2661 = ((_2620 + (float(_2640) * (_2620 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_2620))))) + (_2645 * (_2620 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_2620))))) / ((_2640 ? 2.0 : 1.0) + _2645);
        }
        else
        {
            _2661 = _2620;
        }
        bool _2702;
        if (_1165)
        {
            bool _2670;
            if (_1973 != 0)
            {
                _2670 = shadowCount == 0;
            }
            else
            {
                _2670 = true;
            }
            bool _2676;
            if (!_2670)
            {
                _2676 = _1968.z > 1.0;
            }
            else
            {
                _2676 = true;
            }
            bool _2701;
            if (!_2676)
            {
                int _2682 = shadowCount - 1;
                vec2 _2691 = abs(((_1968.xy - vec2(0.5)) * shadowAreas[_2682].x) + shadowAreas[_2682].yz);
                _2701 = (max(_2691.x, _2691.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
            }
            else
            {
                _2701 = true;
            }
            _2702 = _2701;
        }
        else
        {
            _2702 = false;
        }
        float _2824;
        if (_2702)
        {
            float _2708 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2710;
            _2710 = 1.0;
            float _2711;
            int _2713 = 0;
            for (;;)
            {
                bool _2721;
                if (_2713 < 16)
                {
                    _2721 = _2713 < capsuleCount;
                }
                else
                {
                    _2721 = false;
                }
                if (_2721)
                {
                    vec3 _2726 = capsuleBodies[_2713].xyz - pass_TEXCOORD0;
                    vec3 _2730 = _2726 - (_367 * clamp(dot(_2726, _367), 0.0, 10000.0));
                    if (dot(_2730, _2730) > (capsuleParts[_2713].z * capsuleParts[_2713].z))
                    {
                        _2711 = _2710;
                        int _2714 = _2713 + 1;
                        _2710 = _2711;
                        _2713 = _2714;
                        continue;
                    }
                    int _2740 = int(capsuleParts[_2713].x);
                    int _2743 = int(capsuleParts[_2713].y);
                    float _2745;
                    _2745 = _2710;
                    float _2746;
                    int _2748 = _2740;
                    for (;;)
                    {
                        bool _2757;
                        if (_2748 < (_2740 + _2743))
                        {
                            _2757 = _2748 < 96;
                        }
                        else
                        {
                            _2757 = false;
                        }
                        if (_2757)
                        {
                            float _2822;
                            do
                            {
                                vec3 _2765 = capsuleFrom[_2748].xyz - pass_TEXCOORD0;
                                vec3 _2769 = capsuleTo[_2748].xyz - capsuleFrom[_2748].xyz;
                                float _2771 = max(dot(_2769, _2769), 9.9999999392252902907785028219223e-09);
                                float _2772 = dot(_367, _2769);
                                float _2774 = dot(_2769, _2765);
                                float _2776 = _2771 - (_2772 * _2772);
                                vec3 _2781 = _2765 + (_2769 * clamp((-_2774) / _2771, 0.0, 1.0));
                                if (dot(_2781, _2781) < ((2.25 * capsuleFrom[_2748].w) * capsuleFrom[_2748].w))
                                {
                                    _2822 = 1.0;
                                    break;
                                }
                                float _2797;
                                if (_2776 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2797 = clamp(((dot(_367, _2765) * _2771) - (_2772 * _2774)) / _2776, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2797 = 0.0;
                                }
                                vec3 _2803 = _2765 + (_2769 * clamp(((_2772 * _2797) - _2774) / _2771, 0.0, 1.0));
                                float _2805 = clamp(dot(_367, _2803), 0.0, 10000.0);
                                float _2806 = max(_2805, capsuleFrom[_2748].w);
                                float _2810 = length(_2803 - (_367 * _2805)) / _2806;
                                float _2811 = capsuleFrom[_2748].w / _2806;
                                _2822 = 1.0 - clamp((min(_2810 + _2811, _2708) - max(_2810 - _2811, -_2708)) / (2.0 * _2708), 0.0, 1.0);
                                break;
                            } while(false);
                            _2746 = _2745 * _2822;
                            _2745 = _2746;
                            _2748++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2711 = _2745;
                    int _2714 = _2713 + 1;
                    _2710 = _2711;
                    _2713 = _2714;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2824 = _2661 * _2710;
        }
        else
        {
            _2824 = _2661;
        }
        float _2870;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2870 = 1.0;
                break;
            }
            vec2 _2847 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2849 = abs(_2847 - vec2(0.5));
            _2870 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2847, 0.0).x, clamp((0.5 - max(_2849.x, _2849.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _2873 = dot(_995, _367);
        float _2874 = clamp(_2873, 0.0, 1.0);
        vec3 _2876 = normalize(_367 + _899);
        float _2878 = clamp(dot(_995, _2876), 0.0, 1.0);
        float _2881 = _1009 * _1009;
        float _2882 = _2881 * _2881;
        float _2886 = (((_2878 * _2882) - _2878) * _2878) + 1.0;
        float _2888 = _2881 / clamp(_2881, 0.0, 1.0);
        float _2894 = 1.0 - _2882;
        _2927 = _1953 + ((((sunColor * _2874) * (_1011 + ((_1018 + ((vec3(_1748) - _1018) * pow(1.0 - clamp(dot(_899, _2876), 0.0, 1.0), 5.0))) * min((((_2882 / (_2886 * _2886)) * _2888) * _2888) * (0.5 / max((_2874 * sqrt(((_1020 * _1020) * _2894) + _2882)) + (_1020 * sqrt(((_2874 * _2874) * _2894) + _2882)), 9.9999997473787516355514526367188e-05)), 64.0)))) + ((sunColor * _1011) * (surfaceGlow.w * clamp(-_2873, 0.0, 1.0)))) * ((_2824 * _2870) * _794));
    }
    else
    {
        _2927 = _1953;
    }
    vec3 _2929;
    _2929 = _2927;
    vec3 _2930;
    int _2932 = 0;
    for (;;)
    {
        bool _2942;
        if (_2932 < 32)
        {
            _2942 = _2932 < lightCount;
        }
        else
        {
            _2942 = false;
        }
        if (_2942)
        {
            int _2954 = int(lightColor[_2932].w);
            int _2955 = _2954 & 3;
            int _2958 = ((_2954 >> 2) & 15) - 1;
            bvec3 _2969 = bvec3((_2954 & 64) != 0);
            vec3 _2970 = vec3(_2969.x ? vec3(0.0).x : _1011.x, _2969.y ? vec3(0.0).y : _1011.y, _2969.z ? vec3(0.0).z : _1011.z);
            vec3 _3441;
            do
            {
                if (_2955 == 2)
                {
                    vec3 _3224;
                    do
                    {
                        vec3 _2978 = lightPlace[_2932].xyz - pass_TEXCOORD0;
                        float _2979 = dot(_2978, lightAim[_2932].xyz);
                        float _2981 = dot(_2978, _2978);
                        bool _2987;
                        if ((-_2979) > 0.0)
                        {
                            _2987 = _2981 > (lightPlace[_2932].w * lightPlace[_2932].w);
                        }
                        else
                        {
                            _2987 = true;
                        }
                        if (_2987)
                        {
                            _3224 = vec3(0.0);
                            break;
                        }
                        vec3 _2994 = normalize(cross(lightAim[_2932].xyz, lightSide[_2932].xyz)) * lightSide[_2932].w;
                        vec3 _2995 = lightPlace[_2932].xyz - lightSide[_2932].xyz;
                        vec3 _2998 = normalize((_2995 - _2994) - pass_TEXCOORD0);
                        vec3 _2999 = lightPlace[_2932].xyz + lightSide[_2932].xyz;
                        vec3 _3002 = normalize((_2999 - _2994) - pass_TEXCOORD0);
                        vec3 _3005 = normalize((_2999 + _2994) - pass_TEXCOORD0);
                        vec3 _3008 = normalize((_2995 + _2994) - pass_TEXCOORD0);
                        float _3010 = dot(_2998, _3002);
                        float _3011 = abs(_3010);
                        float _3019 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _3011)) * _3011)) / (3.41759395599365234375 + ((4.1616725921630859375 + _3011) * _3011));
                        float _3030;
                        if (_3010 > 0.0)
                        {
                            _3030 = _3019;
                        }
                        else
                        {
                            _3030 = (0.5 * inversesqrt(max(1.0 - (_3010 * _3010), 1.0000000116860974230803549289703e-07))) - _3019;
                        }
                        float _3033 = dot(_3002, _3005);
                        float _3034 = abs(_3033);
                        float _3042 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _3034)) * _3034)) / (3.41759395599365234375 + ((4.1616725921630859375 + _3034) * _3034));
                        float _3053;
                        if (_3033 > 0.0)
                        {
                            _3053 = _3042;
                        }
                        else
                        {
                            _3053 = (0.5 * inversesqrt(max(1.0 - (_3033 * _3033), 1.0000000116860974230803549289703e-07))) - _3042;
                        }
                        float _3057 = dot(_3005, _3008);
                        float _3058 = abs(_3057);
                        float _3066 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _3058)) * _3058)) / (3.41759395599365234375 + ((4.1616725921630859375 + _3058) * _3058));
                        float _3077;
                        if (_3057 > 0.0)
                        {
                            _3077 = _3066;
                        }
                        else
                        {
                            _3077 = (0.5 * inversesqrt(max(1.0 - (_3057 * _3057), 1.0000000116860974230803549289703e-07))) - _3066;
                        }
                        float _3081 = dot(_3008, _2998);
                        float _3082 = abs(_3081);
                        float _3090 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _3082)) * _3082)) / (3.41759395599365234375 + ((4.1616725921630859375 + _3082) * _3082));
                        float _3101;
                        if (_3081 > 0.0)
                        {
                            _3101 = _3090;
                        }
                        else
                        {
                            _3101 = (0.5 * inversesqrt(max(1.0 - (_3081 * _3081), 1.0000000116860974230803549289703e-07))) - _3090;
                        }
                        vec3 _3103 = (((cross(_2998, _3002) * _3030) + (cross(_3002, _3005) * _3053)) + (cross(_3005, _3008) * _3077)) + (cross(_3008, _2998) * _3101);
                        vec3 _3110;
                        if (dot(_3103, _2978) < 0.0)
                        {
                            _3110 = -_3103;
                        }
                        else
                        {
                            _3110 = _3103;
                        }
                        float _3111 = length(_3110);
                        float _3119 = _2981 / (lightPlace[_2932].w * lightPlace[_2932].w);
                        float _3122 = clamp(1.0 - (_3119 * _3119), 0.0, 1.0);
                        float _3125 = (4.0 * length(lightSide[_2932].xyz)) * lightSide[_2932].w;
                        float _3132 = dot(_1296, lightAim[_2932].xyz);
                        float _3139;
                        if (_3132 < (-0.001000000047497451305389404296875))
                        {
                            _3139 = _2979 / _3132;
                        }
                        else
                        {
                            _3139 = sqrt(_2981);
                        }
                        vec3 _3142 = (pass_TEXCOORD0 + (_1296 * _3139)) - lightPlace[_2932].xyz;
                        vec3 _3157 = ((lightPlace[_2932].xyz + (lightSide[_2932].xyz * clamp(dot(_3142, lightSide[_2932].xyz) / max(dot(lightSide[_2932].xyz, lightSide[_2932].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_2994 * clamp(dot(_3142, _2994) / max(dot(_2994, _2994), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _3159 = max(length(_3157), 0.001000000047497451305389404296875);
                        vec3 _3161 = vec3(_3159);
                        vec3 _3169 = _3157 / _3161;
                        float _3176 = clamp(dot(_995, _3169), 0.0, 1.0);
                        vec3 _3178 = normalize(_3169 + _899);
                        float _3180 = clamp(dot(_995, _3178), 0.0, 1.0);
                        float _3183 = _1009 * _1009;
                        float _3184 = _3183 * _3183;
                        float _3188 = (((_3180 * _3184) - _3180) * _3180) + 1.0;
                        float _3191 = _3183 / clamp(_3183 + clamp((sqrt(_3125) * 0.25) / _3159, 0.0, 1.0), 0.0, 1.0);
                        float _3197 = 1.0 - _3184;
                        vec3 _3222 = (((((_2970 * lightColor[_2932].xyz) * max(((_3111 * _3111) + dot(_995, _3110)) / (_3111 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_3125, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_2932].xyz * clamp(dot((-_3157) / _3161, lightAim[_2932].xyz), 0.0, 1.0)) / vec3(max(_3159 * _3159, 0.00999999977648258209228515625))) * _3176) * ((_1018 + ((vec3(_1748) - _1018) * pow(1.0 - clamp(dot(_899, _3178), 0.0, 1.0), 5.0))) * min((((_3184 / (_3188 * _3188)) * _3191) * _3191) * (0.5 / max((_3176 * sqrt(((_1020 * _1020) * _3197) + _3184)) + (_1020 * sqrt(((_3176 * _3176) * _3197) + _3184)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _3122;
                        _3224 = _3222 * _3122;
                        break;
                    } while(false);
                    _3441 = _3224;
                    break;
                }
                vec3 _3225 = lightPlace[_2932].xyz - pass_TEXCOORD0;
                float _3226 = dot(_3225, _3225);
                bool _3227 = _2955 == 3;
                float _3234;
                if (_3227)
                {
                    _3234 = max(length(lightSide[_2932].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _3234 = 0.0;
                }
                float _3235 = lightPlace[_2932].w + _3234;
                if (_3226 > (_3235 * _3235))
                {
                    _3441 = vec3(0.0);
                    break;
                }
                vec3 _3286;
                float _3287;
                vec3 _3288;
                if (_3227)
                {
                    vec3 _3244 = lightSide[_2932].xyz / vec3(_3234);
                    float _3245 = dot(_3225, _3244);
                    float _3252 = max(sqrt(max(_3226 - (_3245 * _3245), 0.0)), max(lightAim[_2932].w, 0.0500000007450580596923828125));
                    vec3 _3256 = lightPlace[_2932].xyz + (_3244 * clamp(-_3245, -_3234, _3234));
                    vec3 _3257 = _3256 - pass_TEXCOORD0;
                    float _3273 = dot(lightSide[_2932].xyz, _1296);
                    _3286 = lightPlace[_2932].xyz + (lightSide[_2932].xyz * clamp(((dot(_1296, _3225) * _3273) - dot(_3225, lightSide[_2932].xyz)) / max(dot(lightSide[_2932].xyz, lightSide[_2932].xyz) - (_3273 * _3273), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _3287 = ((atan((_3234 + _3245) / _3252) + atan((_3234 - _3245) / _3252)) / ((2.0 * _3234) * _3252)) * max(dot(_3257, _3257), max(lightAim[_2932].w * lightAim[_2932].w, 0.00999999977648258209228515625));
                    _3288 = _3256;
                }
                else
                {
                    _3286 = lightPlace[_2932].xyz;
                    _3287 = 1.0;
                    _3288 = lightPlace[_2932].xyz;
                }
                vec3 _3289 = _3288 - pass_TEXCOORD0;
                float _3290 = dot(_3289, _3289);
                float _3292 = _3290 / (lightPlace[_2932].w * lightPlace[_2932].w);
                float _3295 = clamp(1.0 - (_3292 * _3292), 0.0, 1.0);
                vec3 _3302 = (lightColor[_2932].xyz * ((_3295 * _3295) / max(_3290, max(lightAim[_2932].w * lightAim[_2932].w, 0.00999999977648258209228515625)))) * _3287;
                vec3 _3305 = _3289 * inversesqrt(max(_3290, 9.9999999747524270787835121154785e-07));
                vec3 _3318;
                if (_2955 == 1)
                {
                    float _3315 = clamp((dot(-_3305, lightAim[_2932].xyz) - lightSide[_2932].x) * lightSide[_2932].y, 0.0, 1.0);
                    _3318 = _3302 * (_3315 * _3315);
                }
                else
                {
                    _3318 = _3302;
                }
                bool _3323;
                if (lightAim[_2932].w <= 0.0)
                {
                    _3323 = _2955 != 3;
                }
                else
                {
                    _3323 = false;
                }
                if (_3323)
                {
                    float _3327 = clamp(dot(_995, _3305), 0.0, 1.0);
                    vec3 _3329 = normalize(_3305 + _899);
                    float _3331 = clamp(dot(_995, _3329), 0.0, 1.0);
                    float _3334 = _1009 * _1009;
                    float _3335 = _3334 * _3334;
                    float _3339 = (((_3331 * _3335) - _3331) * _3331) + 1.0;
                    float _3341 = _3334 / clamp(_3334, 0.0, 1.0);
                    float _3347 = 1.0 - _3335;
                    _3441 = (_3318 * _3327) * (_2970 + ((_1018 + ((vec3(_1748) - _1018) * pow(1.0 - clamp(dot(_899, _3329), 0.0, 1.0), 5.0))) * min((((_3335 / (_3339 * _3339)) * _3341) * _3341) * (0.5 / max((_3327 * sqrt(((_1020 * _1020) * _3347) + _3335)) + (_1020 * sqrt(((_3327 * _3327) * _3347) + _3335)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _3372 = _3286 - pass_TEXCOORD0;
                vec3 _3375 = (_1296 * dot(_3372, _1296)) - _3372;
                vec3 _3382 = _3372 + (_3375 * clamp(lightAim[_2932].w * inversesqrt(max(dot(_3375, _3375), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _3384 = max(length(_3382), 0.001000000047497451305389404296875);
                vec3 _3390 = _3382 / vec3(_3384);
                float _3395 = clamp(dot(_995, _3390), 0.0, 1.0);
                vec3 _3397 = normalize(_3390 + _899);
                float _3399 = clamp(dot(_995, _3397), 0.0, 1.0);
                float _3402 = _1009 * _1009;
                float _3403 = _3402 * _3402;
                float _3407 = (((_3399 * _3403) - _3399) * _3399) + 1.0;
                float _3410 = _3402 / clamp(_3402 + clamp((lightAim[_2932].w * 0.5) / _3384, 0.0, 1.0), 0.0, 1.0);
                float _3416 = 1.0 - _3403;
                _3441 = ((_3318 * clamp(dot(_995, _3305), 0.0, 1.0)) * _2970) + ((_3318 * _3395) * ((_1018 + ((vec3(_1748) - _1018) * pow(1.0 - clamp(dot(_899, _3397), 0.0, 1.0), 5.0))) * min((((_3403 / (_3407 * _3407)) * _3410) * _3410) * (0.5 / max((_3395 * sqrt(((_1020 * _1020) * _3416) + _3403)) + (_1020 * sqrt(((_3395 * _3395) * _3416) + _3403)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _3448;
            if (_2958 >= 0)
            {
                _3448 = any(greaterThan(_3441, _2929 * 0.00999999977648258209228515625));
            }
            else
            {
                _3448 = false;
            }
            vec3 _3763;
            if (_3448)
            {
                float _3761;
                do
                {
                    vec3 _3588 = pass_TEXCOORD0 - lightPlace[_2932].xyz;
                    float _3597 = ((2.0 * lightShadowPlace[_2958].w) * length(_3588)) / (lightShadowPlace[_2958].z / lightShadowTexel);
                    vec3 _3607 = _3588 + ((_995 * _3597) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_995, -normalize(_3588)), 0.0, 1.0)))));
                    bool _3613;
                    if (_2955 != 0)
                    {
                        _3613 = _2955 == 3;
                    }
                    else
                    {
                        _3613 = true;
                    }
                    vec3 _3691;
                    vec2 _3692;
                    if (_3613)
                    {
                        int _3682;
                        vec3 _3683;
                        do
                        {
                            vec3 _3631 = abs(_3607);
                            float _3632 = _3631.x;
                            float _3633 = _3631.y;
                            bool _3639;
                            if (_3632 >= _3633)
                            {
                                _3639 = _3632 >= _3631.z;
                            }
                            else
                            {
                                _3639 = false;
                            }
                            if (_3639)
                            {
                                bool _3643 = _3607.x > 0.0;
                                float _3651;
                                if (_3643)
                                {
                                    _3651 = _3607.z;
                                }
                                else
                                {
                                    _3651 = -_3607.z;
                                }
                                _3682 = _3643 ? 0 : 1;
                                _3683 = vec3(_3651, _3607.y, _3632);
                                break;
                            }
                            float _3654 = _3631.z;
                            if (_3633 >= _3654)
                            {
                                bool _3659 = _3607.y > 0.0;
                                float _3667;
                                if (_3659)
                                {
                                    _3667 = _3607.x;
                                }
                                else
                                {
                                    _3667 = -_3607.x;
                                }
                                _3682 = _3659 ? 2 : 3;
                                _3683 = vec3(_3667, _3607.z, _3633);
                                break;
                            }
                            bool _3671 = _3607.z > 0.0;
                            float _3679;
                            if (_3671)
                            {
                                _3679 = -_3607.x;
                            }
                            else
                            {
                                _3679 = _3607.x;
                            }
                            _3682 = _3671 ? 4 : 5;
                            _3683 = vec3(_3679, _3607.y, _3654);
                            break;
                        } while(false);
                        _3691 = _3683;
                        _3692 = lightShadowPlace[_2958].xy + (vec2(float(_3682 - 3 * (_3682 / 3)), float(_3682 / 3)) * lightShadowPlace[_2958].z);
                    }
                    else
                    {
                        bvec3 _3620 = bvec3(abs(lightAim[_2932].y) > 0.9900000095367431640625);
                        vec3 _3623 = normalize(cross(lightAim[_2932].xyz, vec3(_3620.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _3620.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _3620.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _3691 = vec3(dot(_3607, _3623), dot(_3607, cross(_3623, lightAim[_2932].xyz)), dot(_3607, lightAim[_2932].xyz));
                        _3692 = lightShadowPlace[_2958].xy;
                    }
                    if (_3691.z <= 0.0500000007450580596923828125)
                    {
                        _3761 = 1.0;
                        break;
                    }
                    vec2 _3702 = ((_3691.xy / vec2(_3691.z * lightShadowPlace[_2958].w)) * 0.5) + vec2(0.5);
                    bool _3710;
                    if (!any(lessThan(_3702, vec2(0.0))))
                    {
                        _3710 = any(greaterThan(_3702, vec2(1.0)));
                    }
                    else
                    {
                        _3710 = true;
                    }
                    if (_3710)
                    {
                        _3761 = 1.0;
                        break;
                    }
                    float _3720 = (lightPlace[_2932].w / (lightPlace[_2932].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_3691.z - (_3597 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _3721 = vec2(lightShadowTexel);
                    vec2 _3722 = _3692 + _3721;
                    vec2 _3725 = (_3692 + vec2(lightShadowPlace[_2958].z)) - _3721;
                    vec2 _3727 = _3692 + (_3702 * lightShadowPlace[_2958].z);
                    float _3728 = lightShadowTexel * 1.7000000476837158203125;
                    float _3736;
                    _3736 = textureLod(lightShadowMap, vec3(clamp(_3727, _3722, _3725), _3720), 0.0) * 1.5;
                    for (int _3739 = 0; _3739 < 8; )
                    {
                        float _3745 = (float(_3739) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _3736 += textureLod(lightShadowMap, vec3(clamp(_3727 + ((vec2(cos(_3745), sin(_3745)) * (((_3739 - 2 * (_3739 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _3728), _3722, _3725), _3720), 0.0);
                        _3739++;
                        continue;
                    }
                    _3761 = _3736 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _3763 = _3441 * _3761;
            }
            else
            {
                bool _3457;
                if ((_2954 >= 128) ? _1165 : false)
                {
                    _3457 = any(greaterThan(_3441, vec3(0.0)));
                }
                else
                {
                    _3457 = false;
                }
                vec3 _3583;
                if (_3457)
                {
                    vec3 _3460 = lightPlace[_2932].xyz - pass_TEXCOORD0;
                    float _3462 = max(length(_3460), 0.001000000047497451305389404296875);
                    vec3 _3464 = _3460 / vec3(_3462);
                    float _3467 = max(max(lightAim[_2932].w, 0.0199999995529651641845703125) / _3462, 0.00200000009499490261077880859375);
                    float _3469;
                    _3469 = 1.0;
                    float _3470;
                    int _3472 = 0;
                    for (;;)
                    {
                        bool _3480;
                        if (_3472 < 16)
                        {
                            _3480 = _3472 < capsuleCount;
                        }
                        else
                        {
                            _3480 = false;
                        }
                        if (_3480)
                        {
                            vec3 _3485 = capsuleBodies[_3472].xyz - pass_TEXCOORD0;
                            vec3 _3489 = _3485 - (_3464 * clamp(dot(_3485, _3464), 0.0, _3462));
                            if (dot(_3489, _3489) > (capsuleParts[_3472].z * capsuleParts[_3472].z))
                            {
                                _3470 = _3469;
                                int _3473 = _3472 + 1;
                                _3469 = _3470;
                                _3472 = _3473;
                                continue;
                            }
                            int _3499 = int(capsuleParts[_3472].x);
                            int _3502 = int(capsuleParts[_3472].y);
                            float _3504;
                            _3504 = _3469;
                            float _3505;
                            int _3507 = _3499;
                            for (;;)
                            {
                                bool _3516;
                                if (_3507 < (_3499 + _3502))
                                {
                                    _3516 = _3507 < 96;
                                }
                                else
                                {
                                    _3516 = false;
                                }
                                if (_3516)
                                {
                                    float _3581;
                                    do
                                    {
                                        vec3 _3524 = capsuleFrom[_3507].xyz - pass_TEXCOORD0;
                                        vec3 _3528 = capsuleTo[_3507].xyz - capsuleFrom[_3507].xyz;
                                        float _3530 = max(dot(_3528, _3528), 9.9999999392252902907785028219223e-09);
                                        float _3531 = dot(_3464, _3528);
                                        float _3533 = dot(_3528, _3524);
                                        float _3535 = _3530 - (_3531 * _3531);
                                        vec3 _3540 = _3524 + (_3528 * clamp((-_3533) / _3530, 0.0, 1.0));
                                        if (dot(_3540, _3540) < ((2.25 * capsuleFrom[_3507].w) * capsuleFrom[_3507].w))
                                        {
                                            _3581 = 1.0;
                                            break;
                                        }
                                        float _3556;
                                        if (_3535 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _3556 = clamp(((dot(_3464, _3524) * _3530) - (_3531 * _3533)) / _3535, 0.0, _3462);
                                        }
                                        else
                                        {
                                            _3556 = 0.0;
                                        }
                                        vec3 _3562 = _3524 + (_3528 * clamp(((_3531 * _3556) - _3533) / _3530, 0.0, 1.0));
                                        float _3564 = clamp(dot(_3464, _3562), 0.0, _3462);
                                        float _3565 = max(_3564, capsuleFrom[_3507].w);
                                        float _3569 = length(_3562 - (_3464 * _3564)) / _3565;
                                        float _3570 = capsuleFrom[_3507].w / _3565;
                                        _3581 = 1.0 - clamp((min(_3569 + _3570, _3467) - max(_3569 - _3570, -_3467)) / (2.0 * _3467), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _3505 = _3504 * _3581;
                                    _3504 = _3505;
                                    _3507++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _3470 = _3504;
                            int _3473 = _3472 + 1;
                            _3469 = _3470;
                            _3472 = _3473;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _3583 = _3441 * _3469;
                }
                else
                {
                    _3583 = _3441;
                }
                _3763 = _3583;
            }
            _2930 = _2929 + _3763;
            _2929 = _2930;
            _2932++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _3782;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _3775 = textureLod(texture5, _853, _360).xyz;
        _3782 = surfaceGlow.xyz * (_3775 * ((_3775 * ((_3775 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _3782 = surfaceGlow.xyz;
    }
    vec3 _3786 = (_2929 + _3782) * exposure;
    vec3 _3858;
    do
    {
        if (airHides.y <= 0.0)
        {
            _3858 = _3786;
            break;
        }
        float _3795 = max(length(_1023), 0.001000000047497451305389404296875);
        float _3797 = dot(_1023, _366) / _3795;
        float _3800 = airAhead * airAhead;
        float _3806 = inversesqrt(max((1.0 + _3800) - ((2.0 * airAhead) * _3797), 9.9999997473787516355514526367188e-05));
        float _3835 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _3838 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _3839 = _3838 - _3835;
        float _3853;
        if (abs(_3839) > 0.001000000047497451305389404296875)
        {
            _3853 = (exp(-_3835) - exp(-_3838)) / _3839;
        }
        else
        {
            _3853 = exp(-_3835);
        }
        _3858 = mix(((airEven * (1.0 + (_3797 * _3797))) + (airForward * ((((1.0 - _3800) * _3806) * _3806) * _3806))) + airAround, _3786, exp((-airHides) * (_3795 * _3853)));
        break;
    } while(false);
    vec3 _3896;
    if (isUnbounded != 0)
    {
        _3896 = _3858;
    }
    else
    {
        vec3 _3895;
        do
        {
            float _3871 = max(_3858.x, max(_3858.y, _3858.z));
            if (_3871 < 0.7599999904632568359375)
            {
                _3895 = _3858;
                break;
            }
            float _3877 = 1.0 - (0.0576000027358531951904296875 / (_3871 + (-0.519999980926513671875)));
            _3895 = mix(mix(vec3(_3877), (_3858 * _3877) / vec3(_3871), vec3(1.0 / ((0.1500000059604644775390625 * (_3871 - _3877)) + 1.0))), mix(_3858, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3858, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3858)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _3896 = _3895;
    }
    bool _3901;
    vec3 _3919;
    do
    {
        _3901 = mistAhead.w <= 0.0;
        if (_3901)
        {
            _3919 = viewPos;
            break;
        }
        vec3 _3906 = pass_TEXCOORD0 - mistEye;
        _3919 = mistEye + (_3906 * min(1.0 / max(dot(_3906, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _3991;
    do
    {
        if (fogThickness <= 0.0)
        {
            _3991 = _3896;
            break;
        }
        vec3 _3927 = pass_TEXCOORD0 - _3919;
        float _3932 = sqrt(dot(_3927, _3927) * dot(_366.xz, _366.xz));
        float _3941;
        if (_3932 > 9.9999997473787516355514526367188e-05)
        {
            _3941 = clamp(dot(_3927.xz, _366.xz) / _3932, 0.0, 1.0);
        }
        else
        {
            _3941 = 0.0;
        }
        float _3968 = max((_3919.y - fogFloor) * fogThinning, -4.0);
        float _3971 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _3972 = _3971 - _3968;
        float _3986;
        if (abs(_3972) > 0.001000000047497451305389404296875)
        {
            _3986 = (exp(-_3968) - exp(-_3971)) / _3972;
        }
        else
        {
            _3986 = exp(-_3968);
        }
        _3991 = mix(mix(fogColor, fogSunColor, vec3(_3941)) + (fogGlow * pow(clamp(dot(normalize(_3927), _366), 0.0, 1.0), 12.0)), _3896, vec3(exp(((-fogThickness) * length(_3927)) * _3986)));
        break;
    } while(false);
    vec3 _4125;
    do
    {
        if (_3901)
        {
            _4125 = _3991;
            break;
        }
        vec3 _3998 = pass_TEXCOORD0 - mistEye;
        float _4002 = dot(_3998, mistAhead.xyz);
        vec2 _4016 = vec2(0.5) + ((vec2(dot(_3998, mistAcross.xyz), dot(_3998, mistUpward.xyz)) * 0.5) / vec2(max(_4002, 9.9999997473787516355514526367188e-05)));
        float _4024 = sqrt(clamp(_4002 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _4027 = floor(_4024 + (-0.5));
        float _4028 = (_4024 - 1.0) - _4027;
        float _4029 = _4027 - 1.0;
        vec4 _4054;
        do
        {
            if (_4029 < 0.0)
            {
                _4054 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4044 = mistTile.xy * 0.5;
            _4054 = textureLod(mistMap, (vec2(_4029 - mistTile.z * trunc(_4029 / mistTile.z), floor(_4029 / mistTile.z)) + clamp(_4016, _4044, vec2(1.0) - _4044)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _4055 = 0.5 - _4028;
        float _4061 = min(_4027 + 1.0, mistUpward.w - 1.0);
        vec4 _4086;
        do
        {
            if (_4061 < 0.0)
            {
                _4086 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4076 = mistTile.xy * 0.5;
            _4086 = textureLod(mistMap, (vec2(_4061 - mistTile.z * trunc(_4061 / mistTile.z), floor(_4061 / mistTile.z)) + clamp(_4016, _4076, vec2(1.0) - _4076)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _4087 = 0.5 + _4028;
        vec4 _4115;
        do
        {
            if (_4027 < 0.0)
            {
                _4115 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4105 = mistTile.xy * 0.5;
            _4115 = textureLod(mistMap, (vec2(_4027 - mistTile.z * trunc(_4027 / mistTile.z), floor(_4027 / mistTile.z)) + clamp(_4016, _4105, vec2(1.0) - _4105)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _4120 = ((_4054 * ((0.5 * _4055) * _4055)) + (_4115 * (0.75 - (_4028 * _4028)))) + (_4086 * ((0.5 * _4087) * _4087));
        _4125 = (_3991 * _4120.w) + _4120.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_4125, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _883);
    gl_FragDepth = _797;
}
