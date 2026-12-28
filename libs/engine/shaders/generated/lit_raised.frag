// Made from lit_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. ed89a3c60ab4b99c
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
    vec3 _364;
    vec3 _367;
    vec3 _368;
    float _369;
    vec2 _327 = dFdx(pass_TEXCOORD1);
    vec2 _328 = dFdy(pass_TEXCOORD1);
    float _331 = _327.x;
    float _332 = _328.y;
    float _334 = _327.y;
    float _335 = _328.x;
    float _340 = max(sqrt(abs((_331 * _332) - (_334 * _335))), 9.9999999392252902907785028219223e-09);
    float _345 = max(log2(_340 * surfaceRaise.w), 0.0);
    vec2 _352 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_340 * 1.5)))));
    float _357 = fract(52.98291778564453125 * fract(dot(_352 - vec2(4096.0) * trunc(_352 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _361 = floor(max(_345 - 0.5, 0.0) + _357);
    float _795;
    vec3 _796;
    float _797;
    float _798;
    vec2 _799;
    do
    {
        _364 = normalize(pass_TEXCOORD3);
        float _365 = length(pass_TEXCOORD6);
        _367 = sunDirection;
        _368 = normalize(_367);
        _369 = dot(_368, _364);
        float _375 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _365);
        vec3 _377 = pass_TEXCOORD6 / vec3(_365);
        float _378 = dot(_377, _364);
        float _379 = max(_378, 0.119999997317790985107421875);
        float _384 = _375 * mix(1.0, 0.4000000059604644775390625, smoothstep(3.0, 12.0, _365 / sqrt(_379)));
        float _455;
        SPIRV_CROSS_BRANCH
        if (_384 < 1.0)
        {
            vec2 _444;
            do
            {
                if (surfaceDetail.y <= 1.0)
                {
                    _444 = pass_TEXCOORD1;
                    break;
                }
                vec2 _397 = floor(pass_TEXCOORD1);
                vec4 _403 = vec4(_397, _397 + vec2(1.0));
                uvec4 _409 = uvec4(_403 - (floor(_403 / vec4(surfaceDetail.y)) * surfaceDetail.y));
                uvec4 _414 = (_409.xzxz * uvec4(2654435761u)) + (_409.yyww * uvec4(2246822519u));
                uvec4 _417 = (_414 ^ (_414 >> uvec4(15u))) * uvec4(739982445u);
                uint _433 = (2u * ((((_417.x >> 31u) + ((_417.y >> 31u) << 1u)) + ((_417.z >> 31u) << 2u)) + ((_417.w >> 31u) << 3u))) & 31u;
                _444 = ((vec2(float((825968358u >> _433) & 3u), float((259139418u >> _433) & 3u)) + pass_TEXCOORD1) - _397) * 0.25;
                break;
            } while(false);
            _455 = textureLod(texture2, _444, _361).w / max(textureLod(texture2, pass_TEXCOORD1, 20.0).w, 0.0500000007450580596923828125);
        }
        else
        {
            _455 = 1.0;
        }
        float _459 = clamp(1.0 + (1.5 * (_455 - 1.0)), 0.300000011920928955078125, 1.7000000476837158203125);
        float _460 = 1.39999997615814208984375 * _459;
        float _463 = (1.39999997615814208984375 * mix(0.75, 1.10000002384185791015625, clamp(_369, 0.0, 1.0))) * _459;
        if (_375 <= 0.0)
        {
            _795 = _463;
            _796 = vec3(0.0);
            _797 = _460;
            _798 = gl_FragCoord.z;
            _799 = pass_TEXCOORD1;
            break;
        }
        vec3 _467 = dFdx(pass_TEXCOORD0);
        vec3 _468 = dFdy(pass_TEXCOORD0);
        float _471 = surfaceRaise.x * _375;
        vec3 _475 = (_377 - (_364 * _378)) * (_471 / _379);
        float _476 = dot(_467, _467);
        float _477 = dot(_467, _468);
        float _478 = dot(_468, _468);
        float _482 = max((_476 * _478) - (_477 * _477), 1.0000000031710768509710513471353e-30);
        float _483 = dot(_475, _467);
        float _485 = dot(_475, _468);
        vec2 _495 = (_327 * (((_478 * _483) - (_477 * _485)) / _482)) + (_328 * (((_476 * _485) - (_477 * _483)) / _482));
        vec2 _502 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _507 = dot(_502, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _512 = dot(vec2(-_502.y, _502.x), pass_TEXCOORD0.xz);
        vec3 _534 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _507) + (0.100000001490116119384765625 * _512))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _507) - (0.23000000417232513427734375 * _512)) + 1.7000000476837158203125)))));
        vec3 _537 = _534 - (_364 * dot(_534, _364));
        float _538 = dot(_537, _467);
        float _540 = dot(_537, _468);
        vec2 _551 = ((_327 * (((_478 * _538) - (_477 * _540)) / _482)) + (_328 * (((_476 * _540) - (_477 * _538)) / _482))) * _375;
        float _568 = floor(max((0.5 * (max(log2(max(min(length(_327), length(_328)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _345)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _357);
        int _575 = int(max(surfaceBend.w * clamp(2.0 / _365, 0.0, 1.0), 3.0));
        float _580 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _364)) / max(_471, 9.9999997473787516355514526367188e-06), 1.0);
        float _581 = length(_495);
        float _587 = 24.0 / max((_581 + (2.0 * length(_551))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _591 = ((_581 * surfaceDetail.w) / exp2(_568)) * 1.39999997615814208984375;
        float _596 = 0.5 * float((_575 - 1) * (_575 + 2));
        float _601;
        _601 = _580;
        float _599;
        float _603;
        int _605;
        float _607;
        float _664;
        float _665;
        float _666;
        float _598 = _596;
        float _602 = _580;
        int _604 = 0;
        float _606 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_604 < _575)
            {
                vec4 _623 = textureLod(texture1, ((pass_TEXCOORD1 + (_495 * _602)) - ((_551 * _602) * _602)) / vec2(surfaceDetail.y), _568);
                _607 = clamp(sqrt((_601 - _602) * _591) - 1.0, 0.0, 1.0);
                if ((_623.w + ((_623.w * (1.0 - _623.w)) * _607)) >= _602)
                {
                    _664 = _607;
                    _665 = _623.w;
                    _666 = _602;
                    break;
                }
                vec3 _641 = min(max(vec3(_602) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _623.xyz * _587);
                _605 = _604 + 1;
                float _660;
                if (_605 < _575)
                {
                    _660 = max(_602 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_604 + 2) * (0.5 + _357)) / _598, 1.0);
                }
                else
                {
                    _660 = _602;
                }
                _603 = _602 - max(max(_641.x, max(_641.y, _641.z)), _660);
                _599 = _598 - float(_604 + 2);
                _598 = _599;
                _601 = _602;
                _602 = _603;
                _604 = _605;
                _606 = _607;
                continue;
            }
            else
            {
                _664 = _606;
                _665 = 0.0;
                _666 = 0.0;
                break;
            }
        }
        float _671;
        float _673;
        _671 = _665;
        _673 = _666;
        float _668 = _601;
        int _675 = 0;
        SPIRV_CROSS_LOOP
        for (; _675 < 2; )
        {
            float _679 = _668 + _673;
            float _680 = 0.5 * _679;
            vec4 _693 = textureLod(texture1, ((pass_TEXCOORD1 + (_495 * _680)) - ((_551 * _680) * _680)) / vec2(surfaceDetail.y), _568);
            float _694 = _693.w;
            bool _699 = (_694 + ((_694 * (1.0 - _694)) * _664)) >= _680;
            _668 = _699 ? _668 : _680;
            _671 = _699 ? _694 : _671;
            _673 = _699 ? _680 : _673;
            _675++;
            continue;
        }
        vec2 _701 = pass_TEXCOORD1 + (_495 * _673);
        float _702 = min(_671, _673);
        int _704 = max((_575 / 5), 1);
        float _768;
        do
        {
            bool _711;
            if (_369 > 0.0199999995529651641845703125)
            {
                _711 = _702 > 0.980000019073486328125;
            }
            else
            {
                _711 = true;
            }
            if (_711)
            {
                _768 = 1.0;
                break;
            }
            vec3 _715 = _368 - (_364 * _369);
            vec3 _717 = _715 * (surfaceRaise.x / _369);
            float _718 = dot(_717, _467);
            float _720 = dot(_717, _468);
            vec2 _730 = (_327 * (((_478 * _718) - (_477 * _720)) / _482)) + (_328 * (((_476 * _720) - (_477 * _718)) / _482));
            float _736 = min(1.0 - _702, (0.5 * _369) / max(length(_715), 0.00999999977648258209228515625));
            float _738;
            _738 = 0.0;
            SPIRV_CROSS_LOOP
            for (int _741 = 1; _741 <= _704; )
            {
                float _748 = (_736 * float(_741)) / float(_704);
                float _749 = _702 + _748;
                _738 = max(_738, clamp((textureLod(texture1, ((_701 + (_730 * _748)) - ((_551 * _749) * _749)) / vec2(surfaceDetail.y), _568).w - _749) * 3.0, 0.0, 1.0));
                _741++;
                continue;
            }
            _768 = 1.0 - _738;
            break;
        } while(false);
        float _780 = min(((0.5 * (_702 + _673)) * _471) / (_379 * _365), 0.89999997615814208984375);
        float _781 = 0.5 * _780;
        _795 = mix(_463, _768 * mix(surfaceRaise.y, 1.10000002384185791015625, _702), _384);
        _796 = pass_TEXCOORD7 * _781;
        _797 = mix(_460, _702, _384);
        _798 = gl_FragCoord.z + (((_781 / (1.0 - _780)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _799 = _701 - ((_551 * _673) * _673);
        break;
    } while(false);
    vec2 _854;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _854 = _799;
            break;
        }
        vec2 _807 = floor(_799);
        vec4 _813 = vec4(_807, _807 + vec2(1.0));
        uvec4 _819 = uvec4(_813 - (floor(_813 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _824 = (_819.xzxz * uvec4(2654435761u)) + (_819.yyww * uvec4(2246822519u));
        uvec4 _827 = (_824 ^ (_824 >> uvec4(15u))) * uvec4(739982445u);
        uint _843 = (2u * ((((_827.x >> 31u) + ((_827.y >> 31u) << 1u)) + ((_827.z >> 31u) << 2u)) + ((_827.w >> 31u) << 3u))) & 31u;
        _854 = ((vec2(float((825968358u >> _843) & 3u), float((259139418u >> _843) & 3u)) + _799) - _807) * 0.25;
        break;
    } while(false);
    vec4 _858 = textureLod(texture0, _854, _361);
    vec3 _863 = textureLod(texture0, _854, 20.0).xyz;
    vec4 _883 = (vec4(max(_863 + ((_858.xyz - _863) * (1.0 + clamp((_345 - 1.5) * 0.25, 0.0, 1.0))), _863 * 0.300000011920928955078125), _858.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _884 = _883.w;
    if (_884 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _890 = _883.xyz;
    vec3 _895 = _890 * ((_890 * ((_890 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _900 = normalize(pass_TEXCOORD6);
    float _902 = clamp(5.0 - _345, 0.0, 1.0);
    float _915;
    if ((surfaceMaps & 1) != 0)
    {
        _915 = surfaceNumbers.x * textureLod(texture1, _854, _361).x;
    }
    else
    {
        _915 = surfaceNumbers.x;
    }
    bool _921;
    if ((surfaceMaps & 4) != 0)
    {
        _921 = _902 > 0.0;
    }
    else
    {
        _921 = false;
    }
    float _931;
    if (_921)
    {
        _931 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _854, _361).x, _902);
    }
    else
    {
        _931 = surfaceNumbers.y;
    }
    float _941;
    if ((surfaceMaps & 8) != 0)
    {
        _941 = textureLod(texture4, _854, _361).x;
    }
    else
    {
        _941 = 1.0;
    }
    bool _951;
    if ((surfaceMaps & 2) != 0)
    {
        _951 = _902 > 0.0;
    }
    else
    {
        _951 = false;
    }
    vec3 _996;
    if (_951)
    {
        float _956 = surfaceNumbers.z * _902;
        vec3 _965 = ((textureLod(texture2, _854, _361).xyz * 2.0) - vec3(1.0)) * vec3(_956, _956, 1.0);
        vec3 _966 = dFdx(pass_TEXCOORD0);
        vec3 _968 = cross(dFdy(pass_TEXCOORD0), _364);
        vec3 _969 = cross(_364, _966);
        vec3 _972 = (_968 * _331) + (_969 * _335);
        vec3 _975 = (_968 * _334) + (_969 * _332);
        float _984 = inversesqrt(max(max(dot(_972, _972), dot(_975, _975)), 9.9999996826552253889678874634872e-21)) * ((dot(_966, _968) < 0.0) ? (-1.0) : 1.0);
        _996 = normalize((((_972 * _984) * _965.x) - ((_975 * _984) * _965.y)) + (_364 * _965.z));
    }
    else
    {
        _996 = _364;
    }
    float _997 = clamp(_931, 0.07999999821186065673828125, 1.0);
    vec3 _998 = dFdx(_996);
    vec3 _999 = dFdy(_996);
    float _1004 = _997 * _997;
    float _1010 = sqrt(sqrt(clamp((_1004 * _1004) + min(0.25 * (dot(_998, _998) + dot(_999, _999)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1012 = _895 * (1.0 - _915);
    vec3 _1019 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _895, vec3(_915));
    float _1021 = max(dot(_996, _900), 0.001000000047497451305389404296875);
    vec3 _1024 = pass_TEXCOORD0 - viewPos;
    float _1027 = dot(_1024, viewForward);
    float _1085;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _1085 = 1.0;
            break;
        }
        vec2 _1042 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _1043 = floor(_1042);
        vec2 _1044 = _1042 - _1043;
        float _1046;
        float _1049;
        _1046 = 0.0;
        _1049 = 0.0;
        for (int _1051 = 0; _1051 < 4; )
        {
            vec2 _1059 = vec2(float(_1051 - 2 * (_1051 / 2)), float(_1051 / 2));
            vec4 _1068 = textureLod(nookMap, ((_1043 + _1059) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _1070 = mix(vec2(1.0) - _1044, _1044, _1059);
            float _1081 = ((_1070.x * _1070.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_1068.y - _1027) / max(_1027, 0.100000001490116119384765625)));
            _1046 += _1081;
            _1049 += (_1068.x * _1081);
            _1051++;
            continue;
        }
        _1085 = _1049 / _1046;
        break;
    } while(false);
    bool _1087 = (surfaceMaps & 32) != 0;
    float _1092;
    if (_1087)
    {
        _1092 = mix(1.0, _1085, 0.5);
    }
    else
    {
        _1092 = _1085;
    }
    float _1093 = min(_941 * mix(surfaceRaise.y, 1.0, _797), _1092);
    vec3 _1094 = _996 * _996;
    bool _1096 = _996.x < 0.0;
    float _1100 = _1094.x;
    bool _1103 = _996.y < 0.0;
    float _1107 = _1094.y;
    bool _1111 = _996.z < 0.0;
    float _1115 = _1094.z;
    vec3 _1118 = (((ambientCube[int(_1096)] * _1100) + (ambientCube[_1103 ? 3 : 2] * _1107)) + (ambientCube[_1111 ? 5 : 4] * _1115)).xyz;
    vec3 _1159;
    if (_1087)
    {
        vec3 _1125 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1126 = _364 * _364;
        _1159 = ((_1125 * _1125) * bakedRange) * clamp(_1118 / max((((ambientCube[int(_364.x < 0.0)] * _1126.x) + (ambientCube[(_364.y < 0.0) ? 3 : 2] * _1126.y)) + (ambientCube[(_364.z < 0.0) ? 5 : 4] * _1126.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _1159 = _1118;
    }
    vec3 _1163 = _1159 * (1.0 + surfaceMoreSky);
    bool _1166 = capsuleCount > 0;
    float _1295;
    if (_1166)
    {
        float _1170;
        _1170 = 0.0;
        float _1171;
        int _1173 = 0;
        for (;;)
        {
            bool _1181;
            if (_1173 < 16)
            {
                _1181 = _1173 < capsuleCount;
            }
            else
            {
                _1181 = false;
            }
            if (_1181)
            {
                vec3 _1186 = capsuleBodies[_1173].xyz - pass_TEXCOORD0;
                if (dot(_1186, _1186) > (capsuleBodies[_1173].w * capsuleBodies[_1173].w))
                {
                    _1171 = _1170;
                    int _1174 = _1173 + 1;
                    _1170 = _1171;
                    _1173 = _1174;
                    continue;
                }
                int _1196 = int(capsuleParts[_1173].x);
                int _1199 = int(capsuleParts[_1173].y);
                float _1201;
                _1201 = _1170;
                float _1202;
                int _1204 = _1196;
                for (;;)
                {
                    bool _1213;
                    if (_1204 < (_1196 + _1199))
                    {
                        _1213 = _1204 < 96;
                    }
                    else
                    {
                        _1213 = false;
                    }
                    if (_1213)
                    {
                        vec3 _1223 = ((capsuleFrom[_1204].xyz + capsuleTo[_1204].xyz) * 0.5) - pass_TEXCOORD0;
                        if (dot(_1223, _1223) < (capsuleTo[_1204].w * capsuleTo[_1204].w))
                        {
                            vec3 _1232 = capsuleFrom[_1204].xyz - pass_TEXCOORD0;
                            vec3 _1233 = capsuleTo[_1204].xyz - pass_TEXCOORD0;
                            vec3 _1234 = _1233 - _1232;
                            float _1236 = max(dot(_1234, _1234), 9.9999999392252902907785028219223e-09);
                            float _1239 = (-dot(_1232, _1234)) / _1236;
                            vec3 _1242 = _1232 + (_1234 * clamp(_1239, 0.0, 1.0));
                            float _1244 = max(length(_1242), capsuleFrom[_1204].w);
                            float _1249 = inversesqrt(_1236);
                            vec3 _1250 = _1234 * _1249;
                            float _1252 = max(length(_1232), capsuleFrom[_1204].w);
                            float _1254 = max(length(_1233), capsuleFrom[_1204].w);
                            float _1280 = capsuleTo[_1204].w - ((0.5 * _1236) * _1249);
                            _1202 = _1201 + ((clamp((((dot(_996, _1232) / _1252) + (dot(_996, _1233) / _1254)) + ((2.0 * dot(_996, _1242)) / _1244)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1244) * _1244) / max(_1280 * _1280, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1204].w * capsuleFrom[_1204].w) / (_1244 * _1244)) + (((0.6366198062896728515625 * capsuleFrom[_1204].w) / max(length(_1232 + (_1234 * _1239)), capsuleFrom[_1204].w)) * abs((dot(_1233, _1250) / _1254) - (dot(_1232, _1250) / _1252)))));
                        }
                        else
                        {
                            _1202 = _1201;
                        }
                        _1201 = _1202;
                        _1204++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                _1171 = _1201;
                int _1174 = _1173 + 1;
                _1170 = _1171;
                _1173 = _1174;
                continue;
            }
            else
            {
                break;
            }
        }
        _1295 = _1093 * exp(-_1170);
    }
    else
    {
        _1295 = _1093;
    }
    vec3 _1297 = reflect(-_900, _996);
    float _1301 = clamp((_1010 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _1303 = min(floor(_1301), 4.0);
    vec4 _1305;
    _1305 = vec4(0.0);
    vec4 _1306;
    int _1308 = 0;
    for (;;)
    {
        bool _1318;
        if (_1308 < 4)
        {
            _1318 = _1308 < roomCount;
        }
        else
        {
            _1318 = false;
        }
        if (_1318)
        {
            vec3 _1327 = roomHigh[_1308].xyz - pass_TEXCOORD0;
            vec3 _1328 = min(pass_TEXCOORD0 - roomLow[_1308].xyz, _1327);
            float _1334 = min(_1328.x, min(_1328.y, _1328.z)) + 0.0500000007450580596923828125;
            float _1339 = clamp(_1334 * 2.857142925262451171875, 0.0, 1.0) + ((_1334 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1339 <= 0.0)
            {
                _1306 = _1305;
                int _1309 = _1308 + 1;
                _1305 = _1306;
                _1308 = _1309;
                continue;
            }
            float _1343 = _1297.x;
            float _1350;
            if (_1343 < 0.0)
            {
                _1350 = min(_1343, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1350 = max(_1343, 9.9999997473787516355514526367188e-06);
            }
            float _1351 = _1297.y;
            float _1358;
            if (_1351 < 0.0)
            {
                _1358 = min(_1351, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1358 = max(_1351, 9.9999997473787516355514526367188e-06);
            }
            float _1359 = _1297.z;
            float _1366;
            if (_1359 < 0.0)
            {
                _1366 = min(_1359, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1366 = max(_1359, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1367 = vec3(_1350, _1358, _1366);
            vec3 _1371 = max((roomLow[_1308].xyz - pass_TEXCOORD0) / _1367, _1327 / _1367);
            vec3 _1384 = normalize((pass_TEXCOORD0 + (_1367 * max(min(_1371.x, min(_1371.y, _1371.z)), 0.0))) - roomPlace[_1308].xyz);
            float _1386 = exp2(-_1303);
            vec2 _1389 = vec2(2.0, reflectionRows);
            float _1392 = reflectionSize * _1386;
            vec3 _1402 = _1384 / vec3((abs(_1384.x) + abs(_1384.y)) + abs(_1384.z));
            vec2 _1409 = vec2((_1402.x < 0.0) ? (-1.0) : 1.0, (_1402.z < 0.0) ? (-1.0) : 1.0);
            bool _1411 = _1402.y >= 0.0;
            vec2 _1420;
            if (_1411)
            {
                _1420 = _1402.xz;
            }
            else
            {
                _1420 = (vec2(1.0) - abs(_1402.zx)) * _1409;
            }
            float _1430 = float(_1308);
            float _1441 = exp2((-1.0) - _1303);
            float _1442 = reflectionSize * _1441;
            vec2 _1451;
            if (_1411)
            {
                _1451 = _1402.xz;
            }
            else
            {
                _1451 = (vec2(1.0) - abs(_1402.zx)) * _1409;
            }
            vec3 _1472 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1386), _1430) + ((((((_1420 * 0.5) + vec2(0.5)) * (_1392 - 2.0)) + vec2(1.0)) / vec2(_1392)) * _1386)) / _1389, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1441), _1430) + ((((((_1451 * 0.5) + vec2(0.5)) * (_1442 - 2.0)) + vec2(1.0)) / vec2(_1442)) * _1441)) / _1389, 0.0).xyz, vec3(_1301 - _1303));
            _1306 = _1305 + (vec4(_1472, 1.0) * _1339);
            int _1309 = _1308 + 1;
            _1305 = _1306;
            _1308 = _1309;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1493;
    if (_1305.w > 0.0)
    {
        _1493 = vec4(_1305.xyz / vec3(_1305.w), clamp(_1305.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1493 = vec4(0.0);
    }
    vec4 _1495;
    _1495 = vec4(0.0);
    vec4 _1496;
    int _1498 = 0;
    for (;;)
    {
        bool _1508;
        if (_1498 < 4)
        {
            _1508 = _1498 < roomCount;
        }
        else
        {
            _1508 = false;
        }
        if (_1508)
        {
            vec3 _1517 = roomHigh[_1498].xyz - pass_TEXCOORD0;
            vec3 _1518 = min(pass_TEXCOORD0 - roomLow[_1498].xyz, _1517);
            float _1524 = min(_1518.x, min(_1518.y, _1518.z)) + 0.0500000007450580596923828125;
            float _1529 = clamp(_1524 * 2.857142925262451171875, 0.0, 1.0) + ((_1524 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1529 <= 0.0)
            {
                _1496 = _1495;
                int _1499 = _1498 + 1;
                _1495 = _1496;
                _1498 = _1499;
                continue;
            }
            float _1538;
            if (_1096)
            {
                _1538 = min(_996.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1538 = max(_996.x, 9.9999997473787516355514526367188e-06);
            }
            float _1544;
            if (_1103)
            {
                _1544 = min(_996.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1544 = max(_996.y, 9.9999997473787516355514526367188e-06);
            }
            float _1550;
            if (_1111)
            {
                _1550 = min(_996.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1550 = max(_996.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1551 = vec3(_1538, _1544, _1550);
            vec3 _1555 = max((roomLow[_1498].xyz - pass_TEXCOORD0) / _1551, _1517 / _1551);
            vec3 _1568 = normalize((pass_TEXCOORD0 + (_1551 * max(min(_1555.x, min(_1555.y, _1555.z)), 0.0))) - roomPlace[_1498].xyz);
            float _1574 = reflectionSize * 0.03125;
            vec3 _1584 = _1568 / vec3((abs(_1568.x) + abs(_1568.y)) + abs(_1568.z));
            vec2 _1602;
            if (_1584.y >= 0.0)
            {
                _1602 = _1584.xz;
            }
            else
            {
                _1602 = (vec2(1.0) - abs(_1584.zx)) * vec2((_1584.x < 0.0) ? (-1.0) : 1.0, (_1584.z < 0.0) ? (-1.0) : 1.0);
            }
            _1496 = _1495 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_1498)) + ((((((_1602 * 0.5) + vec2(0.5)) * (_1574 - 2.0)) + vec2(1.0)) / vec2(_1574)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _1529);
            int _1499 = _1498 + 1;
            _1495 = _1496;
            _1498 = _1499;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1639;
    if (_1495.w > 0.0)
    {
        _1639 = vec4(_1495.xyz / vec3(_1495.w), clamp(_1495.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1639 = vec4(0.0);
    }
    bool _1642 = skyRow >= 0;
    bool _1648;
    if (_1642)
    {
        _1648 = bakedRange <= 0.0;
    }
    else
    {
        _1648 = false;
    }
    vec3 _1721;
    if (_1648)
    {
        float _1678 = reflectionSize * 0.03125;
        vec3 _1685 = _996 / vec3((abs(_996.x) + abs(_996.y)) + abs(_996.z));
        vec2 _1703;
        if (_1685.y >= 0.0)
        {
            _1703 = _1685.xz;
        }
        else
        {
            _1703 = (vec2(1.0) - abs(_1685.zx)) * vec2((_1685.x < 0.0) ? (-1.0) : 1.0, (_1685.z < 0.0) ? (-1.0) : 1.0);
        }
        _1721 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_1703 * 0.5) + vec2(0.5)) * (_1678 - 2.0)) + vec2(1.0)) / vec2(_1678)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _1672;
        do
        {
            if (bakedRange > 0.0)
            {
                _1672 = _1118;
                break;
            }
            _1672 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_996.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _996.y)));
            break;
        } while(false);
        _1721 = _1672;
    }
    float _1730 = clamp(dot(_1163, vec3(0.333000004291534423828125)) / max(dot(mix(_1721, _1639.xyz, vec3(_1639.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _1732 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1010) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1733 = _1732.x;
    vec2 _1743 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1733 * _1733, exp2((-9.27999973297119140625) * _1021)) * _1733) + _1732.y)) + _1732.zw;
    float _1749 = clamp(50.0 * _1019.y, 0.0, 1.0);
    bool _1758;
    if (_1642)
    {
        _1758 = bakedRange <= 0.0;
    }
    else
    {
        _1758 = false;
    }
    vec3 _1900;
    if (_1758)
    {
        float _1813 = exp2(-_1303);
        vec2 _1816 = vec2(2.0, reflectionRows);
        float _1819 = reflectionSize * _1813;
        vec3 _1829 = _1297 / vec3((abs(_1297.x) + abs(_1297.y)) + abs(_1297.z));
        vec2 _1836 = vec2((_1829.x < 0.0) ? (-1.0) : 1.0, (_1829.z < 0.0) ? (-1.0) : 1.0);
        bool _1838 = _1829.y >= 0.0;
        vec2 _1847;
        if (_1838)
        {
            _1847 = _1829.xz;
        }
        else
        {
            _1847 = (vec2(1.0) - abs(_1829.zx)) * _1836;
        }
        float _1857 = float(skyRow);
        float _1868 = exp2((-1.0) - _1303);
        float _1869 = reflectionSize * _1868;
        vec2 _1878;
        if (_1838)
        {
            _1878 = _1829.xz;
        }
        else
        {
            _1878 = (vec2(1.0) - abs(_1829.zx)) * _1836;
        }
        _1900 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1813), _1857) + ((((((_1847 * 0.5) + vec2(0.5)) * (_1819 - 2.0)) + vec2(1.0)) / vec2(_1819)) * _1813)) / _1816, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1868), _1857) + ((((((_1878 * 0.5) + vec2(0.5)) * (_1869 - 2.0)) + vec2(1.0)) / vec2(_1869)) * _1868)) / _1816, 0.0).xyz, vec3(_1301 - _1303));
    }
    else
    {
        vec3 _1811;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1769 = _1297 * _1297;
                _1811 = (((ambientCube[int(_1297.x < 0.0)] * _1769.x) + (ambientCube[(_1297.y < 0.0) ? 3 : 2] * _1769.y)) + (ambientCube[(_1297.z < 0.0) ? 5 : 4] * _1769.z)).xyz;
                break;
            }
            float _1798 = _1297.y;
            float _1803 = _1010 * _1010;
            _1811 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1798, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1803, 0.0199999995529651641845703125 + _1803, _1798)));
            break;
        } while(false);
        _1900 = _1811;
    }
    vec3 _1922 = ((_1163 * _1012) * _1295) + ((mix(_1900 * _1730, _1493.xyz * mix(1.0, _1730, clamp(_1010 * 2.0, 0.0, 1.0)), vec3(_1493.w)) * ((_1019 * _1743.x) + vec3(_1743.y * _1749))) * clamp((pow(_1021 + _1295, exp2(((-16.0) * _1010) - 1.0)) - 1.0) + _1295, 0.0, 1.0));
    vec3 _1954;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1928 = -_996;
        _1954 = _1922 + ((((((ambientCube[int(_1928.x < 0.0)] * _1100) + (ambientCube[(_1928.y < 0.0) ? 3 : 2] * _1107)) + (ambientCube[(_1928.z < 0.0) ? 5 : 4] * _1115)).xyz * surfaceGlow.w) * _1012) * _1295);
    }
    else
    {
        _1954 = _1922;
    }
    vec3 _2928;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1969;
        int _1974;
        float _2620;
        do
        {
            _1969 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1970 = dFdx(_1969);
            vec3 _1971 = dFdy(_1969);
            vec3 _1972 = _1969 + _796;
            _1974 = shadowsEnabled;
            if (_1974 == 0)
            {
                _2620 = 0.0;
                break;
            }
            if (_369 <= 0.0)
            {
                _2620 = 1.0;
                break;
            }
            float _1981 = _1972.z;
            if (_1981 > 1.0)
            {
                _2620 = 0.0;
                break;
            }
            float _1988 = 1.0 - (32.0 * shadowTexel);
            vec2 _1992 = _1972.xy - vec2(0.5);
            vec2 _1997 = abs((_1992 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _2001 = max(_1997.x, _1997.y) * 2.0;
            bool _2008;
            if (_2001 >= _1988)
            {
                _2008 = shadowCount > 1;
            }
            else
            {
                _2008 = false;
            }
            float _2022;
            if (_2008)
            {
                vec2 _2017 = abs((_1992 * shadowAreas[1].x) + shadowAreas[1].yz);
                _2022 = max(_2017.x, _2017.y) * 2.0;
            }
            else
            {
                _2022 = _2001;
            }
            bool _2030;
            if (_2022 >= _1988)
            {
                _2030 = shadowCount > 2;
            }
            else
            {
                _2030 = false;
            }
            float _2044;
            if (_2030)
            {
                vec2 _2039 = abs((_1992 * shadowAreas[2].x) + shadowAreas[2].yz);
                _2044 = max(_2039.x, _2039.y) * 2.0;
            }
            else
            {
                _2044 = _2022;
            }
            bool _2052;
            if (_2044 >= _1988)
            {
                _2052 = shadowCount > 3;
            }
            else
            {
                _2052 = false;
            }
            float _2066;
            if (_2052)
            {
                vec2 _2061 = abs((_1992 * shadowAreas[3].x) + shadowAreas[3].yz);
                _2066 = max(_2061.x, _2061.y) * 2.0;
            }
            else
            {
                _2066 = _2044;
            }
            int _2067 = _2052 ? 3 : (_2030 ? 2 : int(_2008));
            if (_2066 >= _1988)
            {
                _2620 = 0.0;
                break;
            }
            float _2076 = _1970.x;
            float _2077 = _1971.y;
            float _2079 = _1970.y;
            float _2080 = _1971.x;
            float _2083 = _1970.z;
            float _2085 = _1971.z;
            float _2101 = min(max(sqrt(1.0 - min(_369 * _369, 1.0)) / _369, ((length(vec2((_2083 * _2077) - (_2079 * _2085), (_2076 * _2085) - (_2083 * _2080))) / max(abs((_2076 * _2077) - (_2079 * _2080)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _2105 = bvec3(abs(_368.y) > 0.9900000095367431640625);
            vec3 _2108 = normalize(cross(vec3(_2105.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _2105.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _2105.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _368));
            vec2 _2116 = (vec2(dot(_364, _2108), dot(_364, cross(_368, _2108))) * 1.5) * clamp(_2101 * 0.25, 0.0, 1.0);
            float _2473;
            if (softShadows != 0)
            {
                float _2472;
                do
                {
                    vec2 _2267 = vec2(float(_2067 - 2 * (_2067 / 2)), float(_2067 / 2));
                    vec2 _2274 = vec3(((_1992 * shadowAreas[_2067].x) + vec2(0.5)) + shadowAreas[_2067].yz, _1981).xy + (_2116 * shadowTexel);
                    float _2275 = _1981 - ((shadowTexelDepth / shadowAreas[_2067].x) * (1.0 + (2.5 * _2101)));
                    vec3 _2278 = vec3(_2274, _2275);
                    float _2281 = tan(sunSize);
                    float _2288 = max(min(9.5 / max(_2281 * shadowAreas[_2067].x, 9.9999999747524270787835121154785e-07), _2275 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _2291 = ((_2288 * _2281) * shadowAreas[_2067].x) * shadowTexel;
                    float _2295 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _2299 = (((_2101 * _2291) / shadowTexel) * shadowTexelDepth) / shadowAreas[_2067].x;
                    vec2 _2303 = _2267 + _2278.xy;
                    float _2311;
                    _2311 = 1.0 - textureLod(shadowMap, vec3(_2303 * shadowSpace, _2275), 0.0);
                    for (int _2314 = 0; _2314 < 8; )
                    {
                        float _2318 = float(_2314);
                        float _2321 = (_2318 * 2.3999631404876708984375) + (_2295 * 6.283185482025146484375);
                        vec2 _2328 = vec2(cos(_2321), sin(_2321)) * sqrt((_2318 + 0.5) * 0.125);
                        vec2 _2329 = _2328 * _2291;
                        float _2332 = (-_2299) * length(_2328);
                        _2311 += (1.0 - textureLod(shadowMap, vec3((_2303 + vec3(_2329, _2332).xy) * shadowSpace, _2275 + min(_2332, 0.0)), 0.0));
                        _2314++;
                        continue;
                    }
                    bool _2350;
                    if (_2311 >= 0.00999999977648258209228515625)
                    {
                        _2350 = _2311 > 8.9899997711181640625;
                    }
                    else
                    {
                        _2350 = true;
                    }
                    if (_2350)
                    {
                        _2472 = float(_2311 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _2355 = _1970.xy;
                    vec2 _2358 = _1971.xy;
                    vec2 _2361 = abs(_2355 * shadowAreas[_2067].x) + abs(_2358 * shadowAreas[_2067].x);
                    float _2368 = min(1.0, (10.0 * shadowTexel) / max(max(_2361.x, _2361.y), 1.0000000116860974230803549289703e-07));
                    float _2370;
                    _2370 = 0.0;
                    float _2371;
                    for (int _2373 = 0; _2373 < 8; _2370 = _2371, _2373++)
                    {
                        float _2379 = float(_2373);
                        float _2380 = _2379 * 2.3999631404876708984375;
                        float _2382 = _2380 + ((1.0 - _2295) * 6.283185482025146484375);
                        float _2388 = sqrt((_2379 + 0.5) * 0.125);
                        vec2 _2391 = ((vec2(cos(_2382), sin(_2382)) * _2388) * 0.5) * _2368;
                        float _2392 = _2391.x;
                        float _2395 = _2391.y;
                        vec3 _2406 = _2278 + vec3(((_2355 * _2392) * shadowAreas[_2067].x) + ((_2358 * _2395) * shadowAreas[_2067].x), min((_2392 * _2083) + (_2395 * _2085), 0.0));
                        float _2408 = _2380 + (_2295 * 6.283185482025146484375);
                        vec2 _2415 = (((vec2(cos(_2408), sin(_2408)) * _2388) * _2281) * shadowAreas[_2067].x) * shadowTexel;
                        float _2420;
                        float _2422;
                        _2420 = 1.0;
                        _2422 = 1.0;
                        float _2417 = 0.0;
                        int _2424 = 0;
                        for (; _2424 < (4 + min(softShadows, 0)); )
                        {
                            float _2434 = ((float(_2424) + 0.5) + (0.5 * _2295)) * 0.25;
                            float _2437 = ((_2288 - 1.0) * _2434) * _2434;
                            float _2418 = 1.0 + _2437;
                            vec2 _2438 = _2415 * _2418;
                            float _2440 = ((-1.0) - _2437) * shadowTexelDepth;
                            float _2441 = _2438.x;
                            vec2 _2447 = _2267 + _2406.xy;
                            float _2421 = textureLod(shadowMap, vec3((_2447 + vec3(_2441, _2438.y, _2440).xy) * shadowSpace, _2406.z + min(_2440, 0.0)), 0.0);
                            float _2456 = (-_2417) * shadowTexelDepth;
                            _2417 = _2418;
                            _2420 = _2421;
                            _2422 *= (1.0 - clamp(_2421 - textureLod(shadowMap, vec3((_2447 + vec3(_2441, _2438.y, _2456).xy) * shadowSpace, _2406.z + min(_2456, 0.0)), 0.0), 0.0, 1.0));
                            _2424++;
                            continue;
                        }
                        _2371 = _2370 + (_2422 * _2420);
                    }
                    _2472 = _2370 * 0.125;
                    break;
                } while(false);
                _2473 = _2472;
            }
            else
            {
                vec3 _2137 = vec3(_1970.xy * shadowAreas[_2067].x, _2083);
                vec3 _2142 = vec3(_1971.xy * shadowAreas[_2067].x, _2085);
                float _2152 = shadowTexel * 0.75;
                vec2 _2155 = vec3(((_1992 * shadowAreas[_2067].x) + vec2(0.5)) + shadowAreas[_2067].yz, _1981).xy + (_2116 * shadowTexel);
                float _2156 = _1981 - ((shadowTexelDepth / shadowAreas[_2067].x) * (1.0 + (2.5 * _2101)));
                vec2 _2164 = abs(_2137.xy) + abs(_2142.xy);
                float _2168 = max(max(_2164.x, _2164.y), 1.0000000116860974230803549289703e-07);
                float _2171 = min(1.0, (10.0 * shadowTexel) / _2168);
                float _2172 = 0.560000002384185791015625 * _2171;
                vec3 _2173 = _2137 * _2172;
                float _2174 = 0.189999997615814208984375 * _2171;
                vec3 _2175 = _2137 * _2174;
                vec3 _2176 = _2142 * _2172;
                vec3 _2177 = _2142 * _2174;
                float _2179 = shadowTexel * (-0.75);
                vec3 _2181 = (_2175 + _2176) + vec3(_2179, _2179, 0.0);
                vec2 _2185 = vec2(float(_2067 - 2 * (_2067 / 2)), float(_2067 / 2)) + vec3(_2155, _2156).xy;
                vec3 _2198 = (_2173 - _2177) + vec3(_2152, _2179, 0.0);
                vec3 _2212 = (_2177 - _2173) + vec3(_2179, _2152, 0.0);
                vec3 _2226 = (vec3(_2152, _2152, 0.0) - _2175) - _2176;
                float _2239 = 2.5 * shadowTexel;
                _2473 = clamp(((((((textureLod(shadowMap, vec3((_2185 + _2181.xy) * shadowSpace, _2156 + min(_2181.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2185 + _2198.xy) * shadowSpace, _2156 + min(_2198.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2185 + _2212.xy) * shadowSpace, _2156 + min(_2212.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2185 + _2226.xy) * shadowSpace, _2156 + min(_2226.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2239 / clamp(1.5 * _2168, shadowTexel * 0.3125, _2239), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _2477 = clamp(((_2066 - _1988) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _2618;
            if (_2477 > 0.0)
            {
                int _2481 = _2067 + 1;
                float _2616;
                if (_2481 < shadowCount)
                {
                    vec3 _2502 = vec3(_1970.xy * shadowAreas[_2481].x, _2083);
                    vec3 _2507 = vec3(_1971.xy * shadowAreas[_2481].x, _2085);
                    float _2517 = shadowTexel * 0.75;
                    vec2 _2520 = vec3(((_1992 * shadowAreas[_2481].x) + vec2(0.5)) + shadowAreas[_2481].yz, _1981).xy + (_2116 * shadowTexel);
                    float _2521 = _1981 - ((shadowTexelDepth / shadowAreas[_2481].x) * (1.0 + (2.5 * _2101)));
                    vec2 _2529 = abs(_2502.xy) + abs(_2507.xy);
                    float _2533 = max(max(_2529.x, _2529.y), 1.0000000116860974230803549289703e-07);
                    float _2536 = min(1.0, (10.0 * shadowTexel) / _2533);
                    float _2537 = 0.560000002384185791015625 * _2536;
                    vec3 _2538 = _2502 * _2537;
                    float _2539 = 0.189999997615814208984375 * _2536;
                    vec3 _2540 = _2502 * _2539;
                    vec3 _2541 = _2507 * _2537;
                    vec3 _2542 = _2507 * _2539;
                    float _2544 = shadowTexel * (-0.75);
                    vec3 _2546 = (_2540 + _2541) + vec3(_2544, _2544, 0.0);
                    vec2 _2550 = vec2(float(_2481 - 2 * (_2481 / 2)), float(_2481 / 2)) + vec3(_2520, _2521).xy;
                    vec3 _2563 = (_2538 - _2542) + vec3(_2517, _2544, 0.0);
                    vec3 _2577 = (_2542 - _2538) + vec3(_2544, _2517, 0.0);
                    vec3 _2591 = (vec3(_2517, _2517, 0.0) - _2540) - _2541;
                    float _2604 = 2.5 * shadowTexel;
                    _2616 = clamp(((((((textureLod(shadowMap, vec3((_2550 + _2546.xy) * shadowSpace, _2521 + min(_2546.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2550 + _2563.xy) * shadowSpace, _2521 + min(_2563.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2550 + _2577.xy) * shadowSpace, _2521 + min(_2577.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2550 + _2591.xy) * shadowSpace, _2521 + min(_2591.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2604 / clamp(1.5 * _2533, shadowTexel * 0.3125, _2604), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _2616 = 1.0;
                }
                _2618 = mix(_2473, _2616, _2477);
            }
            else
            {
                _2618 = _2473;
            }
            _2620 = 1.0 - _2618;
            break;
        } while(false);
        float _2621 = 1.0 - _2620;
        float _2662;
        if (softShadows != 0)
        {
            float _2638 = (0.02999999932944774627685546875 * _1027) + 0.0199999995529651641845703125;
            bool _2641 = abs(dFdx(_1027)) < _2638;
            float _2646 = float(abs(dFdy(_1027)) < _2638);
            float _2657 = 2.0;
            float _2658 = 1.0;
            _2662 = ((_2621 + (float(_2641) * (_2621 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_2621))))) + (_2646 * (_2621 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_2621))))) / ((_2641 ? 2.0 : 1.0) + _2646);
        }
        else
        {
            _2662 = _2621;
        }
        bool _2703;
        if (_1166)
        {
            bool _2671;
            if (_1974 != 0)
            {
                _2671 = shadowCount == 0;
            }
            else
            {
                _2671 = true;
            }
            bool _2677;
            if (!_2671)
            {
                _2677 = _1969.z > 1.0;
            }
            else
            {
                _2677 = true;
            }
            bool _2702;
            if (!_2677)
            {
                int _2683 = shadowCount - 1;
                vec2 _2692 = abs(((_1969.xy - vec2(0.5)) * shadowAreas[_2683].x) + shadowAreas[_2683].yz);
                _2702 = (max(_2692.x, _2692.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
            }
            else
            {
                _2702 = true;
            }
            _2703 = _2702;
        }
        else
        {
            _2703 = false;
        }
        float _2825;
        if (_2703)
        {
            float _2709 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2711;
            _2711 = 1.0;
            float _2712;
            int _2714 = 0;
            for (;;)
            {
                bool _2722;
                if (_2714 < 16)
                {
                    _2722 = _2714 < capsuleCount;
                }
                else
                {
                    _2722 = false;
                }
                if (_2722)
                {
                    vec3 _2727 = capsuleBodies[_2714].xyz - pass_TEXCOORD0;
                    vec3 _2731 = _2727 - (_368 * clamp(dot(_2727, _368), 0.0, 10000.0));
                    if (dot(_2731, _2731) > (capsuleParts[_2714].z * capsuleParts[_2714].z))
                    {
                        _2712 = _2711;
                        int _2715 = _2714 + 1;
                        _2711 = _2712;
                        _2714 = _2715;
                        continue;
                    }
                    int _2741 = int(capsuleParts[_2714].x);
                    int _2744 = int(capsuleParts[_2714].y);
                    float _2746;
                    _2746 = _2711;
                    float _2747;
                    int _2749 = _2741;
                    for (;;)
                    {
                        bool _2758;
                        if (_2749 < (_2741 + _2744))
                        {
                            _2758 = _2749 < 96;
                        }
                        else
                        {
                            _2758 = false;
                        }
                        if (_2758)
                        {
                            float _2823;
                            do
                            {
                                vec3 _2766 = capsuleFrom[_2749].xyz - pass_TEXCOORD0;
                                vec3 _2770 = capsuleTo[_2749].xyz - capsuleFrom[_2749].xyz;
                                float _2772 = max(dot(_2770, _2770), 9.9999999392252902907785028219223e-09);
                                float _2773 = dot(_368, _2770);
                                float _2775 = dot(_2770, _2766);
                                float _2777 = _2772 - (_2773 * _2773);
                                vec3 _2782 = _2766 + (_2770 * clamp((-_2775) / _2772, 0.0, 1.0));
                                if (dot(_2782, _2782) < ((2.25 * capsuleFrom[_2749].w) * capsuleFrom[_2749].w))
                                {
                                    _2823 = 1.0;
                                    break;
                                }
                                float _2798;
                                if (_2777 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2798 = clamp(((dot(_368, _2766) * _2772) - (_2773 * _2775)) / _2777, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2798 = 0.0;
                                }
                                vec3 _2804 = _2766 + (_2770 * clamp(((_2773 * _2798) - _2775) / _2772, 0.0, 1.0));
                                float _2806 = clamp(dot(_368, _2804), 0.0, 10000.0);
                                float _2807 = max(_2806, capsuleFrom[_2749].w);
                                float _2811 = length(_2804 - (_368 * _2806)) / _2807;
                                float _2812 = capsuleFrom[_2749].w / _2807;
                                _2823 = 1.0 - clamp((min(_2811 + _2812, _2709) - max(_2811 - _2812, -_2709)) / (2.0 * _2709), 0.0, 1.0);
                                break;
                            } while(false);
                            _2747 = _2746 * _2823;
                            _2746 = _2747;
                            _2749++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2712 = _2746;
                    int _2715 = _2714 + 1;
                    _2711 = _2712;
                    _2714 = _2715;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2825 = _2662 * _2711;
        }
        else
        {
            _2825 = _2662;
        }
        float _2871;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2871 = 1.0;
                break;
            }
            vec2 _2848 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2850 = abs(_2848 - vec2(0.5));
            _2871 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2848, 0.0).x, clamp((0.5 - max(_2850.x, _2850.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _2874 = dot(_996, _368);
        float _2875 = clamp(_2874, 0.0, 1.0);
        vec3 _2877 = normalize(_368 + _900);
        float _2879 = clamp(dot(_996, _2877), 0.0, 1.0);
        float _2882 = _1010 * _1010;
        float _2883 = _2882 * _2882;
        float _2887 = (((_2879 * _2883) - _2879) * _2879) + 1.0;
        float _2889 = _2882 / clamp(_2882, 0.0, 1.0);
        float _2895 = 1.0 - _2883;
        _2928 = _1954 + ((((sunColor * _2875) * (_1012 + ((_1019 + ((vec3(_1749) - _1019) * pow(1.0 - clamp(dot(_900, _2877), 0.0, 1.0), 5.0))) * min((((_2883 / (_2887 * _2887)) * _2889) * _2889) * (0.5 / max((_2875 * sqrt(((_1021 * _1021) * _2895) + _2883)) + (_1021 * sqrt(((_2875 * _2875) * _2895) + _2883)), 9.9999997473787516355514526367188e-05)), 64.0)))) + ((sunColor * _1012) * (surfaceGlow.w * clamp(-_2874, 0.0, 1.0)))) * ((_2825 * _2871) * _795));
    }
    else
    {
        _2928 = _1954;
    }
    vec3 _2930;
    _2930 = _2928;
    vec3 _2931;
    int _2933 = 0;
    for (;;)
    {
        bool _2943;
        if (_2933 < 32)
        {
            _2943 = _2933 < lightCount;
        }
        else
        {
            _2943 = false;
        }
        if (_2943)
        {
            int _2955 = int(lightColor[_2933].w);
            int _2956 = _2955 & 3;
            int _2959 = ((_2955 >> 2) & 15) - 1;
            bvec3 _2970 = bvec3((_2955 & 64) != 0);
            vec3 _2971 = vec3(_2970.x ? vec3(0.0).x : _1012.x, _2970.y ? vec3(0.0).y : _1012.y, _2970.z ? vec3(0.0).z : _1012.z);
            vec3 _3442;
            do
            {
                if (_2956 == 2)
                {
                    vec3 _3225;
                    do
                    {
                        vec3 _2979 = lightPlace[_2933].xyz - pass_TEXCOORD0;
                        float _2980 = dot(_2979, lightAim[_2933].xyz);
                        float _2982 = dot(_2979, _2979);
                        bool _2988;
                        if ((-_2980) > 0.0)
                        {
                            _2988 = _2982 > (lightPlace[_2933].w * lightPlace[_2933].w);
                        }
                        else
                        {
                            _2988 = true;
                        }
                        if (_2988)
                        {
                            _3225 = vec3(0.0);
                            break;
                        }
                        vec3 _2995 = normalize(cross(lightAim[_2933].xyz, lightSide[_2933].xyz)) * lightSide[_2933].w;
                        vec3 _2996 = lightPlace[_2933].xyz - lightSide[_2933].xyz;
                        vec3 _2999 = normalize((_2996 - _2995) - pass_TEXCOORD0);
                        vec3 _3000 = lightPlace[_2933].xyz + lightSide[_2933].xyz;
                        vec3 _3003 = normalize((_3000 - _2995) - pass_TEXCOORD0);
                        vec3 _3006 = normalize((_3000 + _2995) - pass_TEXCOORD0);
                        vec3 _3009 = normalize((_2996 + _2995) - pass_TEXCOORD0);
                        float _3011 = dot(_2999, _3003);
                        float _3012 = abs(_3011);
                        float _3020 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _3012)) * _3012)) / (3.41759395599365234375 + ((4.1616725921630859375 + _3012) * _3012));
                        float _3031;
                        if (_3011 > 0.0)
                        {
                            _3031 = _3020;
                        }
                        else
                        {
                            _3031 = (0.5 * inversesqrt(max(1.0 - (_3011 * _3011), 1.0000000116860974230803549289703e-07))) - _3020;
                        }
                        float _3034 = dot(_3003, _3006);
                        float _3035 = abs(_3034);
                        float _3043 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _3035)) * _3035)) / (3.41759395599365234375 + ((4.1616725921630859375 + _3035) * _3035));
                        float _3054;
                        if (_3034 > 0.0)
                        {
                            _3054 = _3043;
                        }
                        else
                        {
                            _3054 = (0.5 * inversesqrt(max(1.0 - (_3034 * _3034), 1.0000000116860974230803549289703e-07))) - _3043;
                        }
                        float _3058 = dot(_3006, _3009);
                        float _3059 = abs(_3058);
                        float _3067 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _3059)) * _3059)) / (3.41759395599365234375 + ((4.1616725921630859375 + _3059) * _3059));
                        float _3078;
                        if (_3058 > 0.0)
                        {
                            _3078 = _3067;
                        }
                        else
                        {
                            _3078 = (0.5 * inversesqrt(max(1.0 - (_3058 * _3058), 1.0000000116860974230803549289703e-07))) - _3067;
                        }
                        float _3082 = dot(_3009, _2999);
                        float _3083 = abs(_3082);
                        float _3091 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _3083)) * _3083)) / (3.41759395599365234375 + ((4.1616725921630859375 + _3083) * _3083));
                        float _3102;
                        if (_3082 > 0.0)
                        {
                            _3102 = _3091;
                        }
                        else
                        {
                            _3102 = (0.5 * inversesqrt(max(1.0 - (_3082 * _3082), 1.0000000116860974230803549289703e-07))) - _3091;
                        }
                        vec3 _3104 = (((cross(_2999, _3003) * _3031) + (cross(_3003, _3006) * _3054)) + (cross(_3006, _3009) * _3078)) + (cross(_3009, _2999) * _3102);
                        vec3 _3111;
                        if (dot(_3104, _2979) < 0.0)
                        {
                            _3111 = -_3104;
                        }
                        else
                        {
                            _3111 = _3104;
                        }
                        float _3112 = length(_3111);
                        float _3120 = _2982 / (lightPlace[_2933].w * lightPlace[_2933].w);
                        float _3123 = clamp(1.0 - (_3120 * _3120), 0.0, 1.0);
                        float _3126 = (4.0 * length(lightSide[_2933].xyz)) * lightSide[_2933].w;
                        float _3133 = dot(_1297, lightAim[_2933].xyz);
                        float _3140;
                        if (_3133 < (-0.001000000047497451305389404296875))
                        {
                            _3140 = _2980 / _3133;
                        }
                        else
                        {
                            _3140 = sqrt(_2982);
                        }
                        vec3 _3143 = (pass_TEXCOORD0 + (_1297 * _3140)) - lightPlace[_2933].xyz;
                        vec3 _3158 = ((lightPlace[_2933].xyz + (lightSide[_2933].xyz * clamp(dot(_3143, lightSide[_2933].xyz) / max(dot(lightSide[_2933].xyz, lightSide[_2933].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_2995 * clamp(dot(_3143, _2995) / max(dot(_2995, _2995), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _3160 = max(length(_3158), 0.001000000047497451305389404296875);
                        vec3 _3162 = vec3(_3160);
                        vec3 _3170 = _3158 / _3162;
                        float _3177 = clamp(dot(_996, _3170), 0.0, 1.0);
                        vec3 _3179 = normalize(_3170 + _900);
                        float _3181 = clamp(dot(_996, _3179), 0.0, 1.0);
                        float _3184 = _1010 * _1010;
                        float _3185 = _3184 * _3184;
                        float _3189 = (((_3181 * _3185) - _3181) * _3181) + 1.0;
                        float _3192 = _3184 / clamp(_3184 + clamp((sqrt(_3126) * 0.25) / _3160, 0.0, 1.0), 0.0, 1.0);
                        float _3198 = 1.0 - _3185;
                        vec3 _3223 = (((((_2971 * lightColor[_2933].xyz) * max(((_3112 * _3112) + dot(_996, _3111)) / (_3112 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_3126, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_2933].xyz * clamp(dot((-_3158) / _3162, lightAim[_2933].xyz), 0.0, 1.0)) / vec3(max(_3160 * _3160, 0.00999999977648258209228515625))) * _3177) * ((_1019 + ((vec3(_1749) - _1019) * pow(1.0 - clamp(dot(_900, _3179), 0.0, 1.0), 5.0))) * min((((_3185 / (_3189 * _3189)) * _3192) * _3192) * (0.5 / max((_3177 * sqrt(((_1021 * _1021) * _3198) + _3185)) + (_1021 * sqrt(((_3177 * _3177) * _3198) + _3185)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _3123;
                        _3225 = _3223 * _3123;
                        break;
                    } while(false);
                    _3442 = _3225;
                    break;
                }
                vec3 _3226 = lightPlace[_2933].xyz - pass_TEXCOORD0;
                float _3227 = dot(_3226, _3226);
                bool _3228 = _2956 == 3;
                float _3235;
                if (_3228)
                {
                    _3235 = max(length(lightSide[_2933].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _3235 = 0.0;
                }
                float _3236 = lightPlace[_2933].w + _3235;
                if (_3227 > (_3236 * _3236))
                {
                    _3442 = vec3(0.0);
                    break;
                }
                vec3 _3287;
                float _3288;
                vec3 _3289;
                if (_3228)
                {
                    vec3 _3245 = lightSide[_2933].xyz / vec3(_3235);
                    float _3246 = dot(_3226, _3245);
                    float _3253 = max(sqrt(max(_3227 - (_3246 * _3246), 0.0)), max(lightAim[_2933].w, 0.0500000007450580596923828125));
                    vec3 _3257 = lightPlace[_2933].xyz + (_3245 * clamp(-_3246, -_3235, _3235));
                    vec3 _3258 = _3257 - pass_TEXCOORD0;
                    float _3274 = dot(lightSide[_2933].xyz, _1297);
                    _3287 = lightPlace[_2933].xyz + (lightSide[_2933].xyz * clamp(((dot(_1297, _3226) * _3274) - dot(_3226, lightSide[_2933].xyz)) / max(dot(lightSide[_2933].xyz, lightSide[_2933].xyz) - (_3274 * _3274), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _3288 = ((atan((_3235 + _3246) / _3253) + atan((_3235 - _3246) / _3253)) / ((2.0 * _3235) * _3253)) * max(dot(_3258, _3258), max(lightAim[_2933].w * lightAim[_2933].w, 0.00999999977648258209228515625));
                    _3289 = _3257;
                }
                else
                {
                    _3287 = lightPlace[_2933].xyz;
                    _3288 = 1.0;
                    _3289 = lightPlace[_2933].xyz;
                }
                vec3 _3290 = _3289 - pass_TEXCOORD0;
                float _3291 = dot(_3290, _3290);
                float _3293 = _3291 / (lightPlace[_2933].w * lightPlace[_2933].w);
                float _3296 = clamp(1.0 - (_3293 * _3293), 0.0, 1.0);
                vec3 _3303 = (lightColor[_2933].xyz * ((_3296 * _3296) / max(_3291, max(lightAim[_2933].w * lightAim[_2933].w, 0.00999999977648258209228515625)))) * _3288;
                vec3 _3306 = _3290 * inversesqrt(max(_3291, 9.9999999747524270787835121154785e-07));
                vec3 _3319;
                if (_2956 == 1)
                {
                    float _3316 = clamp((dot(-_3306, lightAim[_2933].xyz) - lightSide[_2933].x) * lightSide[_2933].y, 0.0, 1.0);
                    _3319 = _3303 * (_3316 * _3316);
                }
                else
                {
                    _3319 = _3303;
                }
                bool _3324;
                if (lightAim[_2933].w <= 0.0)
                {
                    _3324 = _2956 != 3;
                }
                else
                {
                    _3324 = false;
                }
                if (_3324)
                {
                    float _3328 = clamp(dot(_996, _3306), 0.0, 1.0);
                    vec3 _3330 = normalize(_3306 + _900);
                    float _3332 = clamp(dot(_996, _3330), 0.0, 1.0);
                    float _3335 = _1010 * _1010;
                    float _3336 = _3335 * _3335;
                    float _3340 = (((_3332 * _3336) - _3332) * _3332) + 1.0;
                    float _3342 = _3335 / clamp(_3335, 0.0, 1.0);
                    float _3348 = 1.0 - _3336;
                    _3442 = (_3319 * _3328) * (_2971 + ((_1019 + ((vec3(_1749) - _1019) * pow(1.0 - clamp(dot(_900, _3330), 0.0, 1.0), 5.0))) * min((((_3336 / (_3340 * _3340)) * _3342) * _3342) * (0.5 / max((_3328 * sqrt(((_1021 * _1021) * _3348) + _3336)) + (_1021 * sqrt(((_3328 * _3328) * _3348) + _3336)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _3373 = _3287 - pass_TEXCOORD0;
                vec3 _3376 = (_1297 * dot(_3373, _1297)) - _3373;
                vec3 _3383 = _3373 + (_3376 * clamp(lightAim[_2933].w * inversesqrt(max(dot(_3376, _3376), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _3385 = max(length(_3383), 0.001000000047497451305389404296875);
                vec3 _3391 = _3383 / vec3(_3385);
                float _3396 = clamp(dot(_996, _3391), 0.0, 1.0);
                vec3 _3398 = normalize(_3391 + _900);
                float _3400 = clamp(dot(_996, _3398), 0.0, 1.0);
                float _3403 = _1010 * _1010;
                float _3404 = _3403 * _3403;
                float _3408 = (((_3400 * _3404) - _3400) * _3400) + 1.0;
                float _3411 = _3403 / clamp(_3403 + clamp((lightAim[_2933].w * 0.5) / _3385, 0.0, 1.0), 0.0, 1.0);
                float _3417 = 1.0 - _3404;
                _3442 = ((_3319 * clamp(dot(_996, _3306), 0.0, 1.0)) * _2971) + ((_3319 * _3396) * ((_1019 + ((vec3(_1749) - _1019) * pow(1.0 - clamp(dot(_900, _3398), 0.0, 1.0), 5.0))) * min((((_3404 / (_3408 * _3408)) * _3411) * _3411) * (0.5 / max((_3396 * sqrt(((_1021 * _1021) * _3417) + _3404)) + (_1021 * sqrt(((_3396 * _3396) * _3417) + _3404)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _3449;
            if (_2959 >= 0)
            {
                _3449 = any(greaterThan(_3442, _2930 * 0.00999999977648258209228515625));
            }
            else
            {
                _3449 = false;
            }
            vec3 _3764;
            if (_3449)
            {
                float _3762;
                do
                {
                    vec3 _3589 = pass_TEXCOORD0 - lightPlace[_2933].xyz;
                    float _3598 = ((2.0 * lightShadowPlace[_2959].w) * length(_3589)) / (lightShadowPlace[_2959].z / lightShadowTexel);
                    vec3 _3608 = _3589 + ((_996 * _3598) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_996, -normalize(_3589)), 0.0, 1.0)))));
                    bool _3614;
                    if (_2956 != 0)
                    {
                        _3614 = _2956 == 3;
                    }
                    else
                    {
                        _3614 = true;
                    }
                    vec3 _3692;
                    vec2 _3693;
                    if (_3614)
                    {
                        int _3683;
                        vec3 _3684;
                        do
                        {
                            vec3 _3632 = abs(_3608);
                            float _3633 = _3632.x;
                            float _3634 = _3632.y;
                            bool _3640;
                            if (_3633 >= _3634)
                            {
                                _3640 = _3633 >= _3632.z;
                            }
                            else
                            {
                                _3640 = false;
                            }
                            if (_3640)
                            {
                                bool _3644 = _3608.x > 0.0;
                                float _3652;
                                if (_3644)
                                {
                                    _3652 = _3608.z;
                                }
                                else
                                {
                                    _3652 = -_3608.z;
                                }
                                _3683 = _3644 ? 0 : 1;
                                _3684 = vec3(_3652, _3608.y, _3633);
                                break;
                            }
                            float _3655 = _3632.z;
                            if (_3634 >= _3655)
                            {
                                bool _3660 = _3608.y > 0.0;
                                float _3668;
                                if (_3660)
                                {
                                    _3668 = _3608.x;
                                }
                                else
                                {
                                    _3668 = -_3608.x;
                                }
                                _3683 = _3660 ? 2 : 3;
                                _3684 = vec3(_3668, _3608.z, _3634);
                                break;
                            }
                            bool _3672 = _3608.z > 0.0;
                            float _3680;
                            if (_3672)
                            {
                                _3680 = -_3608.x;
                            }
                            else
                            {
                                _3680 = _3608.x;
                            }
                            _3683 = _3672 ? 4 : 5;
                            _3684 = vec3(_3680, _3608.y, _3655);
                            break;
                        } while(false);
                        _3692 = _3684;
                        _3693 = lightShadowPlace[_2959].xy + (vec2(float(_3683 - 3 * (_3683 / 3)), float(_3683 / 3)) * lightShadowPlace[_2959].z);
                    }
                    else
                    {
                        bvec3 _3621 = bvec3(abs(lightAim[_2933].y) > 0.9900000095367431640625);
                        vec3 _3624 = normalize(cross(lightAim[_2933].xyz, vec3(_3621.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _3621.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _3621.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _3692 = vec3(dot(_3608, _3624), dot(_3608, cross(_3624, lightAim[_2933].xyz)), dot(_3608, lightAim[_2933].xyz));
                        _3693 = lightShadowPlace[_2959].xy;
                    }
                    if (_3692.z <= 0.0500000007450580596923828125)
                    {
                        _3762 = 1.0;
                        break;
                    }
                    vec2 _3703 = ((_3692.xy / vec2(_3692.z * lightShadowPlace[_2959].w)) * 0.5) + vec2(0.5);
                    bool _3711;
                    if (!any(lessThan(_3703, vec2(0.0))))
                    {
                        _3711 = any(greaterThan(_3703, vec2(1.0)));
                    }
                    else
                    {
                        _3711 = true;
                    }
                    if (_3711)
                    {
                        _3762 = 1.0;
                        break;
                    }
                    float _3721 = (lightPlace[_2933].w / (lightPlace[_2933].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_3692.z - (_3598 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _3722 = vec2(lightShadowTexel);
                    vec2 _3723 = _3693 + _3722;
                    vec2 _3726 = (_3693 + vec2(lightShadowPlace[_2959].z)) - _3722;
                    vec2 _3728 = _3693 + (_3703 * lightShadowPlace[_2959].z);
                    float _3729 = lightShadowTexel * 1.7000000476837158203125;
                    float _3737;
                    _3737 = textureLod(lightShadowMap, vec3(clamp(_3728, _3723, _3726), _3721), 0.0) * 1.5;
                    for (int _3740 = 0; _3740 < 8; )
                    {
                        float _3746 = (float(_3740) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _3737 += textureLod(lightShadowMap, vec3(clamp(_3728 + ((vec2(cos(_3746), sin(_3746)) * (((_3740 - 2 * (_3740 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _3729), _3723, _3726), _3721), 0.0);
                        _3740++;
                        continue;
                    }
                    _3762 = _3737 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _3764 = _3442 * _3762;
            }
            else
            {
                bool _3458;
                if ((_2955 >= 128) ? _1166 : false)
                {
                    _3458 = any(greaterThan(_3442, vec3(0.0)));
                }
                else
                {
                    _3458 = false;
                }
                vec3 _3584;
                if (_3458)
                {
                    vec3 _3461 = lightPlace[_2933].xyz - pass_TEXCOORD0;
                    float _3463 = max(length(_3461), 0.001000000047497451305389404296875);
                    vec3 _3465 = _3461 / vec3(_3463);
                    float _3468 = max(max(lightAim[_2933].w, 0.0199999995529651641845703125) / _3463, 0.00200000009499490261077880859375);
                    float _3470;
                    _3470 = 1.0;
                    float _3471;
                    int _3473 = 0;
                    for (;;)
                    {
                        bool _3481;
                        if (_3473 < 16)
                        {
                            _3481 = _3473 < capsuleCount;
                        }
                        else
                        {
                            _3481 = false;
                        }
                        if (_3481)
                        {
                            vec3 _3486 = capsuleBodies[_3473].xyz - pass_TEXCOORD0;
                            vec3 _3490 = _3486 - (_3465 * clamp(dot(_3486, _3465), 0.0, _3463));
                            if (dot(_3490, _3490) > (capsuleParts[_3473].z * capsuleParts[_3473].z))
                            {
                                _3471 = _3470;
                                int _3474 = _3473 + 1;
                                _3470 = _3471;
                                _3473 = _3474;
                                continue;
                            }
                            int _3500 = int(capsuleParts[_3473].x);
                            int _3503 = int(capsuleParts[_3473].y);
                            float _3505;
                            _3505 = _3470;
                            float _3506;
                            int _3508 = _3500;
                            for (;;)
                            {
                                bool _3517;
                                if (_3508 < (_3500 + _3503))
                                {
                                    _3517 = _3508 < 96;
                                }
                                else
                                {
                                    _3517 = false;
                                }
                                if (_3517)
                                {
                                    float _3582;
                                    do
                                    {
                                        vec3 _3525 = capsuleFrom[_3508].xyz - pass_TEXCOORD0;
                                        vec3 _3529 = capsuleTo[_3508].xyz - capsuleFrom[_3508].xyz;
                                        float _3531 = max(dot(_3529, _3529), 9.9999999392252902907785028219223e-09);
                                        float _3532 = dot(_3465, _3529);
                                        float _3534 = dot(_3529, _3525);
                                        float _3536 = _3531 - (_3532 * _3532);
                                        vec3 _3541 = _3525 + (_3529 * clamp((-_3534) / _3531, 0.0, 1.0));
                                        if (dot(_3541, _3541) < ((2.25 * capsuleFrom[_3508].w) * capsuleFrom[_3508].w))
                                        {
                                            _3582 = 1.0;
                                            break;
                                        }
                                        float _3557;
                                        if (_3536 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _3557 = clamp(((dot(_3465, _3525) * _3531) - (_3532 * _3534)) / _3536, 0.0, _3463);
                                        }
                                        else
                                        {
                                            _3557 = 0.0;
                                        }
                                        vec3 _3563 = _3525 + (_3529 * clamp(((_3532 * _3557) - _3534) / _3531, 0.0, 1.0));
                                        float _3565 = clamp(dot(_3465, _3563), 0.0, _3463);
                                        float _3566 = max(_3565, capsuleFrom[_3508].w);
                                        float _3570 = length(_3563 - (_3465 * _3565)) / _3566;
                                        float _3571 = capsuleFrom[_3508].w / _3566;
                                        _3582 = 1.0 - clamp((min(_3570 + _3571, _3468) - max(_3570 - _3571, -_3468)) / (2.0 * _3468), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _3506 = _3505 * _3582;
                                    _3505 = _3506;
                                    _3508++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _3471 = _3505;
                            int _3474 = _3473 + 1;
                            _3470 = _3471;
                            _3473 = _3474;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _3584 = _3442 * _3470;
                }
                else
                {
                    _3584 = _3442;
                }
                _3764 = _3584;
            }
            _2931 = _2930 + _3764;
            _2930 = _2931;
            _2933++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _3783;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _3776 = textureLod(texture5, _854, _361).xyz;
        _3783 = surfaceGlow.xyz * (_3776 * ((_3776 * ((_3776 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _3783 = surfaceGlow.xyz;
    }
    vec3 _3787 = (_2930 + _3783) * exposure;
    vec3 _3859;
    do
    {
        if (airHides.y <= 0.0)
        {
            _3859 = _3787;
            break;
        }
        float _3796 = max(length(_1024), 0.001000000047497451305389404296875);
        float _3798 = dot(_1024, _367) / _3796;
        float _3801 = airAhead * airAhead;
        float _3807 = inversesqrt(max((1.0 + _3801) - ((2.0 * airAhead) * _3798), 9.9999997473787516355514526367188e-05));
        float _3836 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _3839 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _3840 = _3839 - _3836;
        float _3854;
        if (abs(_3840) > 0.001000000047497451305389404296875)
        {
            _3854 = (exp(-_3836) - exp(-_3839)) / _3840;
        }
        else
        {
            _3854 = exp(-_3836);
        }
        _3859 = mix(((airEven * (1.0 + (_3798 * _3798))) + (airForward * ((((1.0 - _3801) * _3807) * _3807) * _3807))) + airAround, _3787, exp((-airHides) * (_3796 * _3854)));
        break;
    } while(false);
    vec3 _3897;
    if (isUnbounded != 0)
    {
        _3897 = _3859;
    }
    else
    {
        vec3 _3896;
        do
        {
            float _3872 = max(_3859.x, max(_3859.y, _3859.z));
            if (_3872 < 0.7599999904632568359375)
            {
                _3896 = _3859;
                break;
            }
            float _3878 = 1.0 - (0.0576000027358531951904296875 / (_3872 + (-0.519999980926513671875)));
            _3896 = mix(mix(vec3(_3878), (_3859 * _3878) / vec3(_3872), vec3(1.0 / ((0.1500000059604644775390625 * (_3872 - _3878)) + 1.0))), mix(_3859, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3859, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3859)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _3897 = _3896;
    }
    bool _3902;
    vec3 _3920;
    do
    {
        _3902 = mistAhead.w <= 0.0;
        if (_3902)
        {
            _3920 = viewPos;
            break;
        }
        vec3 _3907 = pass_TEXCOORD0 - mistEye;
        _3920 = mistEye + (_3907 * min(1.0 / max(dot(_3907, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _3992;
    do
    {
        if (fogThickness <= 0.0)
        {
            _3992 = _3897;
            break;
        }
        vec3 _3928 = pass_TEXCOORD0 - _3920;
        float _3933 = sqrt(dot(_3928, _3928) * dot(_367.xz, _367.xz));
        float _3942;
        if (_3933 > 9.9999997473787516355514526367188e-05)
        {
            _3942 = clamp(dot(_3928.xz, _367.xz) / _3933, 0.0, 1.0);
        }
        else
        {
            _3942 = 0.0;
        }
        float _3969 = max((_3920.y - fogFloor) * fogThinning, -4.0);
        float _3972 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _3973 = _3972 - _3969;
        float _3987;
        if (abs(_3973) > 0.001000000047497451305389404296875)
        {
            _3987 = (exp(-_3969) - exp(-_3972)) / _3973;
        }
        else
        {
            _3987 = exp(-_3969);
        }
        _3992 = mix(mix(fogColor, fogSunColor, vec3(_3942)) + (fogGlow * pow(clamp(dot(normalize(_3928), _367), 0.0, 1.0), 12.0)), _3897, vec3(exp(((-fogThickness) * length(_3928)) * _3987)));
        break;
    } while(false);
    vec3 _4126;
    do
    {
        if (_3902)
        {
            _4126 = _3992;
            break;
        }
        vec3 _3999 = pass_TEXCOORD0 - mistEye;
        float _4003 = dot(_3999, mistAhead.xyz);
        vec2 _4017 = vec2(0.5) + ((vec2(dot(_3999, mistAcross.xyz), dot(_3999, mistUpward.xyz)) * 0.5) / vec2(max(_4003, 9.9999997473787516355514526367188e-05)));
        float _4025 = sqrt(clamp(_4003 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _4028 = floor(_4025 + (-0.5));
        float _4029 = (_4025 - 1.0) - _4028;
        float _4030 = _4028 - 1.0;
        vec4 _4055;
        do
        {
            if (_4030 < 0.0)
            {
                _4055 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4045 = mistTile.xy * 0.5;
            _4055 = textureLod(mistMap, (vec2(_4030 - mistTile.z * trunc(_4030 / mistTile.z), floor(_4030 / mistTile.z)) + clamp(_4017, _4045, vec2(1.0) - _4045)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _4056 = 0.5 - _4029;
        float _4062 = min(_4028 + 1.0, mistUpward.w - 1.0);
        vec4 _4087;
        do
        {
            if (_4062 < 0.0)
            {
                _4087 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4077 = mistTile.xy * 0.5;
            _4087 = textureLod(mistMap, (vec2(_4062 - mistTile.z * trunc(_4062 / mistTile.z), floor(_4062 / mistTile.z)) + clamp(_4017, _4077, vec2(1.0) - _4077)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _4088 = 0.5 + _4029;
        vec4 _4116;
        do
        {
            if (_4028 < 0.0)
            {
                _4116 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4106 = mistTile.xy * 0.5;
            _4116 = textureLod(mistMap, (vec2(_4028 - mistTile.z * trunc(_4028 / mistTile.z), floor(_4028 / mistTile.z)) + clamp(_4017, _4106, vec2(1.0) - _4106)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _4121 = ((_4055 * ((0.5 * _4056) * _4056)) + (_4116 * (0.75 - (_4029 * _4029)))) + (_4087 * ((0.5 * _4088) * _4088));
        _4126 = (_3992 * _4121.w) + _4121.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_4126, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _884);
    gl_FragDepth = _798;
}
