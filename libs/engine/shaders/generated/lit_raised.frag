// Made from lit_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. 961e1f0cdacae536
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
    vec3 _362;
    vec3 _365;
    vec3 _366;
    float _367;
    vec2 _325 = dFdx(pass_TEXCOORD1);
    vec2 _326 = dFdy(pass_TEXCOORD1);
    float _329 = _325.x;
    float _330 = _326.y;
    float _332 = _325.y;
    float _333 = _326.x;
    float _338 = max(sqrt(abs((_329 * _330) - (_332 * _333))), 9.9999999392252902907785028219223e-09);
    float _343 = max(log2(_338 * surfaceRaise.w), 0.0);
    vec2 _350 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_338 * 1.5)))));
    float _355 = fract(52.98291778564453125 * fract(dot(_350 - vec2(4096.0) * trunc(_350 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _359 = floor(max(_343 - 0.5, 0.0) + _355);
    float _793;
    vec3 _794;
    float _795;
    float _796;
    vec2 _797;
    do
    {
        _362 = normalize(pass_TEXCOORD3);
        float _363 = length(pass_TEXCOORD6);
        _365 = sunDirection;
        _366 = normalize(_365);
        _367 = dot(_366, _362);
        float _373 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _363);
        vec3 _375 = pass_TEXCOORD6 / vec3(_363);
        float _376 = dot(_375, _362);
        float _377 = max(_376, 0.119999997317790985107421875);
        float _382 = _373 * mix(1.0, 0.4000000059604644775390625, smoothstep(3.0, 12.0, _363 / sqrt(_377)));
        float _453;
        SPIRV_CROSS_BRANCH
        if (_382 < 1.0)
        {
            vec2 _442;
            do
            {
                if (surfaceDetail.y <= 1.0)
                {
                    _442 = pass_TEXCOORD1;
                    break;
                }
                vec2 _395 = floor(pass_TEXCOORD1);
                vec4 _401 = vec4(_395, _395 + vec2(1.0));
                uvec4 _407 = uvec4(_401 - (floor(_401 / vec4(surfaceDetail.y)) * surfaceDetail.y));
                uvec4 _412 = (_407.xzxz * uvec4(2654435761u)) + (_407.yyww * uvec4(2246822519u));
                uvec4 _415 = (_412 ^ (_412 >> uvec4(15u))) * uvec4(739982445u);
                uint _431 = (2u * ((((_415.x >> 31u) + ((_415.y >> 31u) << 1u)) + ((_415.z >> 31u) << 2u)) + ((_415.w >> 31u) << 3u))) & 31u;
                _442 = ((vec2(float((825968358u >> _431) & 3u), float((259139418u >> _431) & 3u)) + pass_TEXCOORD1) - _395) * 0.25;
                break;
            } while(false);
            _453 = textureLod(texture2, _442, _359).w / max(textureLod(texture2, pass_TEXCOORD1, 20.0).w, 0.0500000007450580596923828125);
        }
        else
        {
            _453 = 1.0;
        }
        float _457 = clamp(1.0 + (1.5 * (_453 - 1.0)), 0.300000011920928955078125, 1.7000000476837158203125);
        float _458 = 1.39999997615814208984375 * _457;
        float _461 = (1.39999997615814208984375 * mix(0.75, 1.10000002384185791015625, clamp(_367, 0.0, 1.0))) * _457;
        if (_373 <= 0.0)
        {
            _793 = _461;
            _794 = vec3(0.0);
            _795 = _458;
            _796 = gl_FragCoord.z;
            _797 = pass_TEXCOORD1;
            break;
        }
        vec3 _465 = dFdx(pass_TEXCOORD0);
        vec3 _466 = dFdy(pass_TEXCOORD0);
        float _469 = surfaceRaise.x * _373;
        vec3 _473 = (_375 - (_362 * _376)) * (_469 / _377);
        float _474 = dot(_465, _465);
        float _475 = dot(_465, _466);
        float _476 = dot(_466, _466);
        float _480 = max((_474 * _476) - (_475 * _475), 1.0000000031710768509710513471353e-30);
        float _481 = dot(_473, _465);
        float _483 = dot(_473, _466);
        vec2 _493 = (_325 * (((_476 * _481) - (_475 * _483)) / _480)) + (_326 * (((_474 * _483) - (_475 * _481)) / _480));
        vec2 _500 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _505 = dot(_500, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _510 = dot(vec2(-_500.y, _500.x), pass_TEXCOORD0.xz);
        vec3 _532 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _505) + (0.100000001490116119384765625 * _510))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _505) - (0.23000000417232513427734375 * _510)) + 1.7000000476837158203125)))));
        vec3 _535 = _532 - (_362 * dot(_532, _362));
        float _536 = dot(_535, _465);
        float _538 = dot(_535, _466);
        vec2 _549 = ((_325 * (((_476 * _536) - (_475 * _538)) / _480)) + (_326 * (((_474 * _538) - (_475 * _536)) / _480))) * _373;
        float _566 = floor(max((0.5 * (max(log2(max(min(length(_325), length(_326)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _343)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _355);
        int _573 = int(max(surfaceBend.w * clamp(2.0 / _363, 0.0, 1.0), 3.0));
        float _578 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _362)) / max(_469, 9.9999997473787516355514526367188e-06), 1.0);
        float _579 = length(_493);
        float _585 = 24.0 / max((_579 + (2.0 * length(_549))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _589 = ((_579 * surfaceDetail.w) / exp2(_566)) * 1.39999997615814208984375;
        float _594 = 0.5 * float((_573 - 1) * (_573 + 2));
        float _599;
        _599 = _578;
        float _597;
        float _601;
        int _603;
        float _605;
        float _662;
        float _663;
        float _664;
        float _596 = _594;
        float _600 = _578;
        int _602 = 0;
        float _604 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_602 < _573)
            {
                vec4 _621 = textureLod(texture1, ((pass_TEXCOORD1 + (_493 * _600)) - ((_549 * _600) * _600)) / vec2(surfaceDetail.y), _566);
                _605 = clamp(sqrt((_599 - _600) * _589) - 1.0, 0.0, 1.0);
                if ((_621.w + ((_621.w * (1.0 - _621.w)) * _605)) >= _600)
                {
                    _662 = _605;
                    _663 = _621.w;
                    _664 = _600;
                    break;
                }
                vec3 _639 = min(max(vec3(_600) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _621.xyz * _585);
                _603 = _602 + 1;
                float _658;
                if (_603 < _573)
                {
                    _658 = max(_600 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_602 + 2) * (0.5 + _355)) / _596, 1.0);
                }
                else
                {
                    _658 = _600;
                }
                _601 = _600 - max(max(_639.x, max(_639.y, _639.z)), _658);
                _597 = _596 - float(_602 + 2);
                _596 = _597;
                _599 = _600;
                _600 = _601;
                _602 = _603;
                _604 = _605;
                continue;
            }
            else
            {
                _662 = _604;
                _663 = 0.0;
                _664 = 0.0;
                break;
            }
        }
        float _669;
        float _671;
        _669 = _663;
        _671 = _664;
        float _666 = _599;
        int _673 = 0;
        SPIRV_CROSS_LOOP
        for (; _673 < 2; )
        {
            float _677 = _666 + _671;
            float _678 = 0.5 * _677;
            vec4 _691 = textureLod(texture1, ((pass_TEXCOORD1 + (_493 * _678)) - ((_549 * _678) * _678)) / vec2(surfaceDetail.y), _566);
            float _692 = _691.w;
            bool _697 = (_692 + ((_692 * (1.0 - _692)) * _662)) >= _678;
            _666 = _697 ? _666 : _678;
            _669 = _697 ? _692 : _669;
            _671 = _697 ? _678 : _671;
            _673++;
            continue;
        }
        vec2 _699 = pass_TEXCOORD1 + (_493 * _671);
        float _700 = min(_669, _671);
        int _702 = max((_573 / 5), 1);
        float _766;
        do
        {
            bool _709;
            if (_367 > 0.0199999995529651641845703125)
            {
                _709 = _700 > 0.980000019073486328125;
            }
            else
            {
                _709 = true;
            }
            if (_709)
            {
                _766 = 1.0;
                break;
            }
            vec3 _713 = _366 - (_362 * _367);
            vec3 _715 = _713 * (surfaceRaise.x / _367);
            float _716 = dot(_715, _465);
            float _718 = dot(_715, _466);
            vec2 _728 = (_325 * (((_476 * _716) - (_475 * _718)) / _480)) + (_326 * (((_474 * _718) - (_475 * _716)) / _480));
            float _734 = min(1.0 - _700, (0.5 * _367) / max(length(_713), 0.00999999977648258209228515625));
            float _736;
            _736 = 0.0;
            SPIRV_CROSS_LOOP
            for (int _739 = 1; _739 <= _702; )
            {
                float _746 = (_734 * float(_739)) / float(_702);
                float _747 = _700 + _746;
                _736 = max(_736, clamp((textureLod(texture1, ((_699 + (_728 * _746)) - ((_549 * _747) * _747)) / vec2(surfaceDetail.y), _566).w - _747) * 3.0, 0.0, 1.0));
                _739++;
                continue;
            }
            _766 = 1.0 - _736;
            break;
        } while(false);
        float _778 = min(((0.5 * (_700 + _671)) * _469) / (_377 * _363), 0.89999997615814208984375);
        float _779 = 0.5 * _778;
        _793 = mix(_461, _766 * mix(surfaceRaise.y, 1.10000002384185791015625, _700), _382);
        _794 = pass_TEXCOORD7 * _779;
        _795 = mix(_458, _700, _382);
        _796 = gl_FragCoord.z + (((_779 / (1.0 - _778)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _797 = _699 - ((_549 * _671) * _671);
        break;
    } while(false);
    vec2 _852;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _852 = _797;
            break;
        }
        vec2 _805 = floor(_797);
        vec4 _811 = vec4(_805, _805 + vec2(1.0));
        uvec4 _817 = uvec4(_811 - (floor(_811 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _822 = (_817.xzxz * uvec4(2654435761u)) + (_817.yyww * uvec4(2246822519u));
        uvec4 _825 = (_822 ^ (_822 >> uvec4(15u))) * uvec4(739982445u);
        uint _841 = (2u * ((((_825.x >> 31u) + ((_825.y >> 31u) << 1u)) + ((_825.z >> 31u) << 2u)) + ((_825.w >> 31u) << 3u))) & 31u;
        _852 = ((vec2(float((825968358u >> _841) & 3u), float((259139418u >> _841) & 3u)) + _797) - _805) * 0.25;
        break;
    } while(false);
    vec4 _856 = textureLod(texture0, _852, _359);
    vec3 _861 = textureLod(texture0, _852, 20.0).xyz;
    vec4 _881 = (vec4(max(_861 + ((_856.xyz - _861) * (1.0 + clamp((_343 - 1.5) * 0.25, 0.0, 1.0))), _861 * 0.300000011920928955078125), _856.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _882 = _881.w;
    if (_882 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _888 = _881.xyz;
    vec3 _893 = _888 * ((_888 * ((_888 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _898 = normalize(pass_TEXCOORD6);
    float _900 = clamp(5.0 - _343, 0.0, 1.0);
    float _913;
    if ((surfaceMaps & 1) != 0)
    {
        _913 = surfaceNumbers.x * textureLod(texture1, _852, _359).x;
    }
    else
    {
        _913 = surfaceNumbers.x;
    }
    bool _919;
    if ((surfaceMaps & 4) != 0)
    {
        _919 = _900 > 0.0;
    }
    else
    {
        _919 = false;
    }
    float _929;
    if (_919)
    {
        _929 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _852, _359).x, _900);
    }
    else
    {
        _929 = surfaceNumbers.y;
    }
    float _939;
    if ((surfaceMaps & 8) != 0)
    {
        _939 = textureLod(texture4, _852, _359).x;
    }
    else
    {
        _939 = 1.0;
    }
    bool _949;
    if ((surfaceMaps & 2) != 0)
    {
        _949 = _900 > 0.0;
    }
    else
    {
        _949 = false;
    }
    vec3 _994;
    if (_949)
    {
        float _954 = surfaceNumbers.z * _900;
        vec3 _963 = ((textureLod(texture2, _852, _359).xyz * 2.0) - vec3(1.0)) * vec3(_954, _954, 1.0);
        vec3 _964 = dFdx(pass_TEXCOORD0);
        vec3 _966 = cross(dFdy(pass_TEXCOORD0), _362);
        vec3 _967 = cross(_362, _964);
        vec3 _970 = (_966 * _329) + (_967 * _333);
        vec3 _973 = (_966 * _332) + (_967 * _330);
        float _982 = inversesqrt(max(max(dot(_970, _970), dot(_973, _973)), 9.9999996826552253889678874634872e-21)) * ((dot(_964, _966) < 0.0) ? (-1.0) : 1.0);
        _994 = normalize((((_970 * _982) * _963.x) - ((_973 * _982) * _963.y)) + (_362 * _963.z));
    }
    else
    {
        _994 = _362;
    }
    float _995 = clamp(_929, 0.07999999821186065673828125, 1.0);
    vec3 _996 = dFdx(_994);
    vec3 _997 = dFdy(_994);
    float _1002 = _995 * _995;
    float _1008 = sqrt(sqrt(clamp((_1002 * _1002) + min(0.25 * (dot(_996, _996) + dot(_997, _997)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1010 = _893 * (1.0 - _913);
    vec3 _1017 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _893, vec3(_913));
    float _1019 = max(dot(_994, _898), 0.001000000047497451305389404296875);
    vec3 _1022 = pass_TEXCOORD0 - viewPos;
    float _1025 = dot(_1022, viewForward);
    float _1083;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _1083 = 1.0;
            break;
        }
        vec2 _1040 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _1041 = floor(_1040);
        vec2 _1042 = _1040 - _1041;
        float _1044;
        float _1047;
        _1044 = 0.0;
        _1047 = 0.0;
        for (int _1049 = 0; _1049 < 4; )
        {
            vec2 _1057 = vec2(float(_1049 - 2 * (_1049 / 2)), float(_1049 / 2));
            vec4 _1066 = textureLod(nookMap, ((_1041 + _1057) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _1068 = mix(vec2(1.0) - _1042, _1042, _1057);
            float _1079 = ((_1068.x * _1068.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_1066.y - _1025) / max(_1025, 0.100000001490116119384765625)));
            _1044 += _1079;
            _1047 += (_1066.x * _1079);
            _1049++;
            continue;
        }
        _1083 = _1047 / _1044;
        break;
    } while(false);
    bool _1085 = (surfaceMaps & 32) != 0;
    float _1090;
    if (_1085)
    {
        _1090 = mix(1.0, _1083, 0.5);
    }
    else
    {
        _1090 = _1083;
    }
    float _1091 = min(_939 * mix(surfaceRaise.y, 1.0, _795), _1090);
    vec3 _1092 = _994 * _994;
    bool _1094 = _994.x < 0.0;
    float _1098 = _1092.x;
    bool _1101 = _994.y < 0.0;
    float _1105 = _1092.y;
    bool _1109 = _994.z < 0.0;
    float _1113 = _1092.z;
    vec3 _1116 = (((ambientCube[int(_1094)] * _1098) + (ambientCube[_1101 ? 3 : 2] * _1105)) + (ambientCube[_1109 ? 5 : 4] * _1113)).xyz;
    vec3 _1157;
    if (_1085)
    {
        vec3 _1123 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1124 = _362 * _362;
        _1157 = ((_1123 * _1123) * bakedRange) * clamp(_1116 / max((((ambientCube[int(_362.x < 0.0)] * _1124.x) + (ambientCube[(_362.y < 0.0) ? 3 : 2] * _1124.y)) + (ambientCube[(_362.z < 0.0) ? 5 : 4] * _1124.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _1157 = _1116;
    }
    vec3 _1161 = _1157 * (1.0 + surfaceMoreSky);
    bool _1164 = capsuleCount > 0;
    float _1293;
    if (_1164)
    {
        float _1168;
        _1168 = 0.0;
        float _1169;
        int _1171 = 0;
        for (;;)
        {
            bool _1179;
            if (_1171 < 16)
            {
                _1179 = _1171 < capsuleCount;
            }
            else
            {
                _1179 = false;
            }
            if (_1179)
            {
                vec3 _1184 = capsuleBodies[_1171].xyz - pass_TEXCOORD0;
                if (dot(_1184, _1184) > (capsuleBodies[_1171].w * capsuleBodies[_1171].w))
                {
                    _1169 = _1168;
                    int _1172 = _1171 + 1;
                    _1168 = _1169;
                    _1171 = _1172;
                    continue;
                }
                int _1194 = int(capsuleParts[_1171].x);
                int _1197 = int(capsuleParts[_1171].y);
                float _1199;
                _1199 = _1168;
                float _1200;
                int _1202 = _1194;
                for (;;)
                {
                    bool _1211;
                    if (_1202 < (_1194 + _1197))
                    {
                        _1211 = _1202 < 96;
                    }
                    else
                    {
                        _1211 = false;
                    }
                    if (_1211)
                    {
                        vec3 _1221 = ((capsuleFrom[_1202].xyz + capsuleTo[_1202].xyz) * 0.5) - pass_TEXCOORD0;
                        if (dot(_1221, _1221) < (capsuleTo[_1202].w * capsuleTo[_1202].w))
                        {
                            vec3 _1230 = capsuleFrom[_1202].xyz - pass_TEXCOORD0;
                            vec3 _1231 = capsuleTo[_1202].xyz - pass_TEXCOORD0;
                            vec3 _1232 = _1231 - _1230;
                            float _1234 = max(dot(_1232, _1232), 9.9999999392252902907785028219223e-09);
                            float _1237 = (-dot(_1230, _1232)) / _1234;
                            vec3 _1240 = _1230 + (_1232 * clamp(_1237, 0.0, 1.0));
                            float _1242 = max(length(_1240), capsuleFrom[_1202].w);
                            float _1247 = inversesqrt(_1234);
                            vec3 _1248 = _1232 * _1247;
                            float _1250 = max(length(_1230), capsuleFrom[_1202].w);
                            float _1252 = max(length(_1231), capsuleFrom[_1202].w);
                            float _1278 = capsuleTo[_1202].w - ((0.5 * _1234) * _1247);
                            _1200 = _1199 + ((clamp((((dot(_994, _1230) / _1250) + (dot(_994, _1231) / _1252)) + ((2.0 * dot(_994, _1240)) / _1242)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1242) * _1242) / max(_1278 * _1278, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1202].w * capsuleFrom[_1202].w) / (_1242 * _1242)) + (((0.6366198062896728515625 * capsuleFrom[_1202].w) / max(length(_1230 + (_1232 * _1237)), capsuleFrom[_1202].w)) * abs((dot(_1231, _1248) / _1252) - (dot(_1230, _1248) / _1250)))));
                        }
                        else
                        {
                            _1200 = _1199;
                        }
                        _1199 = _1200;
                        _1202++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                _1169 = _1199;
                int _1172 = _1171 + 1;
                _1168 = _1169;
                _1171 = _1172;
                continue;
            }
            else
            {
                break;
            }
        }
        _1293 = _1091 * exp(-_1168);
    }
    else
    {
        _1293 = _1091;
    }
    vec3 _1295 = reflect(-_898, _994);
    float _1299 = clamp((_1008 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _1301 = min(floor(_1299), 4.0);
    vec4 _1303;
    _1303 = vec4(0.0);
    vec4 _1304;
    int _1306 = 0;
    for (;;)
    {
        bool _1316;
        if (_1306 < 4)
        {
            _1316 = _1306 < roomCount;
        }
        else
        {
            _1316 = false;
        }
        if (_1316)
        {
            vec3 _1325 = roomHigh[_1306].xyz - pass_TEXCOORD0;
            vec3 _1326 = min(pass_TEXCOORD0 - roomLow[_1306].xyz, _1325);
            float _1332 = min(_1326.x, min(_1326.y, _1326.z)) + 0.0500000007450580596923828125;
            float _1337 = clamp(_1332 * 2.857142925262451171875, 0.0, 1.0) + ((_1332 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1337 <= 0.0)
            {
                _1304 = _1303;
                int _1307 = _1306 + 1;
                _1303 = _1304;
                _1306 = _1307;
                continue;
            }
            float _1341 = _1295.x;
            float _1348;
            if (_1341 < 0.0)
            {
                _1348 = min(_1341, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1348 = max(_1341, 9.9999997473787516355514526367188e-06);
            }
            float _1349 = _1295.y;
            float _1356;
            if (_1349 < 0.0)
            {
                _1356 = min(_1349, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1356 = max(_1349, 9.9999997473787516355514526367188e-06);
            }
            float _1357 = _1295.z;
            float _1364;
            if (_1357 < 0.0)
            {
                _1364 = min(_1357, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1364 = max(_1357, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1365 = vec3(_1348, _1356, _1364);
            vec3 _1369 = max((roomLow[_1306].xyz - pass_TEXCOORD0) / _1365, _1325 / _1365);
            vec3 _1382 = normalize((pass_TEXCOORD0 + (_1365 * max(min(_1369.x, min(_1369.y, _1369.z)), 0.0))) - roomPlace[_1306].xyz);
            float _1384 = exp2(-_1301);
            vec2 _1387 = vec2(2.0, reflectionRows);
            float _1390 = reflectionSize * _1384;
            vec3 _1400 = _1382 / vec3((abs(_1382.x) + abs(_1382.y)) + abs(_1382.z));
            vec2 _1407 = vec2((_1400.x < 0.0) ? (-1.0) : 1.0, (_1400.z < 0.0) ? (-1.0) : 1.0);
            bool _1409 = _1400.y >= 0.0;
            vec2 _1418;
            if (_1409)
            {
                _1418 = _1400.xz;
            }
            else
            {
                _1418 = (vec2(1.0) - abs(_1400.zx)) * _1407;
            }
            float _1428 = float(_1306);
            float _1439 = exp2((-1.0) - _1301);
            float _1440 = reflectionSize * _1439;
            vec2 _1449;
            if (_1409)
            {
                _1449 = _1400.xz;
            }
            else
            {
                _1449 = (vec2(1.0) - abs(_1400.zx)) * _1407;
            }
            vec3 _1470 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1384), _1428) + ((((((_1418 * 0.5) + vec2(0.5)) * (_1390 - 2.0)) + vec2(1.0)) / vec2(_1390)) * _1384)) / _1387, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1439), _1428) + ((((((_1449 * 0.5) + vec2(0.5)) * (_1440 - 2.0)) + vec2(1.0)) / vec2(_1440)) * _1439)) / _1387, 0.0).xyz, vec3(_1299 - _1301));
            _1304 = _1303 + (vec4(_1470, 1.0) * _1337);
            int _1307 = _1306 + 1;
            _1303 = _1304;
            _1306 = _1307;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1491;
    if (_1303.w > 0.0)
    {
        _1491 = vec4(_1303.xyz / vec3(_1303.w), clamp(_1303.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1491 = vec4(0.0);
    }
    vec4 _1493;
    _1493 = vec4(0.0);
    vec4 _1494;
    int _1496 = 0;
    for (;;)
    {
        bool _1506;
        if (_1496 < 4)
        {
            _1506 = _1496 < roomCount;
        }
        else
        {
            _1506 = false;
        }
        if (_1506)
        {
            vec3 _1515 = roomHigh[_1496].xyz - pass_TEXCOORD0;
            vec3 _1516 = min(pass_TEXCOORD0 - roomLow[_1496].xyz, _1515);
            float _1522 = min(_1516.x, min(_1516.y, _1516.z)) + 0.0500000007450580596923828125;
            float _1527 = clamp(_1522 * 2.857142925262451171875, 0.0, 1.0) + ((_1522 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1527 <= 0.0)
            {
                _1494 = _1493;
                int _1497 = _1496 + 1;
                _1493 = _1494;
                _1496 = _1497;
                continue;
            }
            float _1536;
            if (_1094)
            {
                _1536 = min(_994.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1536 = max(_994.x, 9.9999997473787516355514526367188e-06);
            }
            float _1542;
            if (_1101)
            {
                _1542 = min(_994.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1542 = max(_994.y, 9.9999997473787516355514526367188e-06);
            }
            float _1548;
            if (_1109)
            {
                _1548 = min(_994.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1548 = max(_994.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1549 = vec3(_1536, _1542, _1548);
            vec3 _1553 = max((roomLow[_1496].xyz - pass_TEXCOORD0) / _1549, _1515 / _1549);
            vec3 _1566 = normalize((pass_TEXCOORD0 + (_1549 * max(min(_1553.x, min(_1553.y, _1553.z)), 0.0))) - roomPlace[_1496].xyz);
            float _1572 = reflectionSize * 0.03125;
            vec3 _1582 = _1566 / vec3((abs(_1566.x) + abs(_1566.y)) + abs(_1566.z));
            vec2 _1600;
            if (_1582.y >= 0.0)
            {
                _1600 = _1582.xz;
            }
            else
            {
                _1600 = (vec2(1.0) - abs(_1582.zx)) * vec2((_1582.x < 0.0) ? (-1.0) : 1.0, (_1582.z < 0.0) ? (-1.0) : 1.0);
            }
            _1494 = _1493 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_1496)) + ((((((_1600 * 0.5) + vec2(0.5)) * (_1572 - 2.0)) + vec2(1.0)) / vec2(_1572)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _1527);
            int _1497 = _1496 + 1;
            _1493 = _1494;
            _1496 = _1497;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1637;
    if (_1493.w > 0.0)
    {
        _1637 = vec4(_1493.xyz / vec3(_1493.w), clamp(_1493.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1637 = vec4(0.0);
    }
    bool _1640 = skyRow >= 0;
    bool _1646;
    if (_1640)
    {
        _1646 = bakedRange <= 0.0;
    }
    else
    {
        _1646 = false;
    }
    vec3 _1719;
    if (_1646)
    {
        float _1676 = reflectionSize * 0.03125;
        vec3 _1683 = _994 / vec3((abs(_994.x) + abs(_994.y)) + abs(_994.z));
        vec2 _1701;
        if (_1683.y >= 0.0)
        {
            _1701 = _1683.xz;
        }
        else
        {
            _1701 = (vec2(1.0) - abs(_1683.zx)) * vec2((_1683.x < 0.0) ? (-1.0) : 1.0, (_1683.z < 0.0) ? (-1.0) : 1.0);
        }
        _1719 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_1701 * 0.5) + vec2(0.5)) * (_1676 - 2.0)) + vec2(1.0)) / vec2(_1676)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _1670;
        do
        {
            if (bakedRange > 0.0)
            {
                _1670 = _1116;
                break;
            }
            _1670 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_994.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _994.y)));
            break;
        } while(false);
        _1719 = _1670;
    }
    float _1728 = clamp(dot(_1161, vec3(0.333000004291534423828125)) / max(dot(mix(_1719, _1637.xyz, vec3(_1637.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _1730 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1008) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1731 = _1730.x;
    vec2 _1741 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1731 * _1731, exp2((-9.27999973297119140625) * _1019)) * _1731) + _1730.y)) + _1730.zw;
    float _1747 = clamp(50.0 * _1017.y, 0.0, 1.0);
    bool _1756;
    if (_1640)
    {
        _1756 = bakedRange <= 0.0;
    }
    else
    {
        _1756 = false;
    }
    vec3 _1898;
    if (_1756)
    {
        float _1811 = exp2(-_1301);
        vec2 _1814 = vec2(2.0, reflectionRows);
        float _1817 = reflectionSize * _1811;
        vec3 _1827 = _1295 / vec3((abs(_1295.x) + abs(_1295.y)) + abs(_1295.z));
        vec2 _1834 = vec2((_1827.x < 0.0) ? (-1.0) : 1.0, (_1827.z < 0.0) ? (-1.0) : 1.0);
        bool _1836 = _1827.y >= 0.0;
        vec2 _1845;
        if (_1836)
        {
            _1845 = _1827.xz;
        }
        else
        {
            _1845 = (vec2(1.0) - abs(_1827.zx)) * _1834;
        }
        float _1855 = float(skyRow);
        float _1866 = exp2((-1.0) - _1301);
        float _1867 = reflectionSize * _1866;
        vec2 _1876;
        if (_1836)
        {
            _1876 = _1827.xz;
        }
        else
        {
            _1876 = (vec2(1.0) - abs(_1827.zx)) * _1834;
        }
        _1898 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1811), _1855) + ((((((_1845 * 0.5) + vec2(0.5)) * (_1817 - 2.0)) + vec2(1.0)) / vec2(_1817)) * _1811)) / _1814, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1866), _1855) + ((((((_1876 * 0.5) + vec2(0.5)) * (_1867 - 2.0)) + vec2(1.0)) / vec2(_1867)) * _1866)) / _1814, 0.0).xyz, vec3(_1299 - _1301));
    }
    else
    {
        vec3 _1809;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1767 = _1295 * _1295;
                _1809 = (((ambientCube[int(_1295.x < 0.0)] * _1767.x) + (ambientCube[(_1295.y < 0.0) ? 3 : 2] * _1767.y)) + (ambientCube[(_1295.z < 0.0) ? 5 : 4] * _1767.z)).xyz;
                break;
            }
            float _1796 = _1295.y;
            float _1801 = _1008 * _1008;
            _1809 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1796, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1801, 0.0199999995529651641845703125 + _1801, _1796)));
            break;
        } while(false);
        _1898 = _1809;
    }
    vec3 _1920 = ((_1161 * _1010) * _1293) + ((mix(_1898 * _1728, _1491.xyz * mix(1.0, _1728, clamp(_1008 * 2.0, 0.0, 1.0)), vec3(_1491.w)) * ((_1017 * _1741.x) + vec3(_1741.y * _1747))) * clamp((pow(_1019 + _1293, exp2(((-16.0) * _1008) - 1.0)) - 1.0) + _1293, 0.0, 1.0));
    vec3 _1952;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1926 = -_994;
        _1952 = _1920 + ((((((ambientCube[int(_1926.x < 0.0)] * _1098) + (ambientCube[(_1926.y < 0.0) ? 3 : 2] * _1105)) + (ambientCube[(_1926.z < 0.0) ? 5 : 4] * _1113)).xyz * surfaceGlow.w) * _1010) * _1293);
    }
    else
    {
        _1952 = _1920;
    }
    vec3 _2924;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1967;
        int _1972;
        float _2616;
        do
        {
            _1967 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1968 = dFdx(_1967);
            vec3 _1969 = dFdy(_1967);
            vec3 _1970 = _1967 + _794;
            _1972 = shadowsEnabled;
            if (_1972 == 0)
            {
                _2616 = 0.0;
                break;
            }
            if (_367 <= 0.0)
            {
                _2616 = 1.0;
                break;
            }
            float _1979 = _1970.z;
            if (_1979 > 1.0)
            {
                _2616 = 0.0;
                break;
            }
            float _1986 = 1.0 - (32.0 * shadowTexel);
            vec2 _1990 = _1970.xy - vec2(0.5);
            vec2 _1995 = abs((_1990 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1999 = max(_1995.x, _1995.y) * 2.0;
            bool _2006;
            if (_1999 >= _1986)
            {
                _2006 = shadowCount > 1;
            }
            else
            {
                _2006 = false;
            }
            float _2020;
            if (_2006)
            {
                vec2 _2015 = abs((_1990 * shadowAreas[1].x) + shadowAreas[1].yz);
                _2020 = max(_2015.x, _2015.y) * 2.0;
            }
            else
            {
                _2020 = _1999;
            }
            bool _2028;
            if (_2020 >= _1986)
            {
                _2028 = shadowCount > 2;
            }
            else
            {
                _2028 = false;
            }
            float _2042;
            if (_2028)
            {
                vec2 _2037 = abs((_1990 * shadowAreas[2].x) + shadowAreas[2].yz);
                _2042 = max(_2037.x, _2037.y) * 2.0;
            }
            else
            {
                _2042 = _2020;
            }
            bool _2050;
            if (_2042 >= _1986)
            {
                _2050 = shadowCount > 3;
            }
            else
            {
                _2050 = false;
            }
            float _2064;
            if (_2050)
            {
                vec2 _2059 = abs((_1990 * shadowAreas[3].x) + shadowAreas[3].yz);
                _2064 = max(_2059.x, _2059.y) * 2.0;
            }
            else
            {
                _2064 = _2042;
            }
            int _2065 = _2050 ? 3 : (_2028 ? 2 : int(_2006));
            if (_2064 >= _1986)
            {
                _2616 = 0.0;
                break;
            }
            float _2074 = _1968.x;
            float _2075 = _1969.y;
            float _2077 = _1968.y;
            float _2078 = _1969.x;
            float _2081 = _1968.z;
            float _2083 = _1969.z;
            float _2099 = min(max(sqrt(1.0 - min(_367 * _367, 1.0)) / _367, ((length(vec2((_2081 * _2075) - (_2077 * _2083), (_2074 * _2083) - (_2081 * _2078))) / max(abs((_2074 * _2075) - (_2077 * _2078)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _2103 = bvec3(abs(_366.y) > 0.9900000095367431640625);
            vec3 _2106 = normalize(cross(vec3(_2103.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _2103.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _2103.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _366));
            vec2 _2114 = (vec2(dot(_362, _2106), dot(_362, cross(_366, _2106))) * 1.5) * clamp(_2099 * 0.25, 0.0, 1.0);
            float _2469;
            if (softShadows != 0)
            {
                float _2468;
                do
                {
                    vec2 _2265 = vec2(float(_2065 - 2 * (_2065 / 2)), float(_2065 / 2));
                    vec2 _2272 = vec3(((_1990 * shadowAreas[_2065].x) + vec2(0.5)) + shadowAreas[_2065].yz, _1979).xy + (_2114 * shadowTexel);
                    float _2273 = _1979 - ((shadowTexelDepth / shadowAreas[_2065].x) * (1.0 + (2.5 * _2099)));
                    vec3 _2276 = vec3(_2272, _2273);
                    float _2279 = tan(sunSize);
                    float _2286 = max(min(9.5 / max(_2279 * shadowAreas[_2065].x, 9.9999999747524270787835121154785e-07), _2273 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _2289 = ((_2286 * _2279) * shadowAreas[_2065].x) * shadowTexel;
                    float _2293 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _2297 = (((_2099 * _2289) / shadowTexel) * shadowTexelDepth) / shadowAreas[_2065].x;
                    vec2 _2301 = _2265 + _2276.xy;
                    float _2309;
                    _2309 = 1.0 - textureLod(shadowMap, vec3(_2301 * shadowSpace, _2273), 0.0);
                    for (int _2312 = 0; _2312 < 8; )
                    {
                        float _2316 = float(_2312);
                        float _2318 = (_2316 + _2293) * 2.3999631404876708984375;
                        vec2 _2325 = vec2(cos(_2318), sin(_2318)) * sqrt((_2316 + 0.5) * 0.125);
                        vec2 _2326 = _2325 * _2289;
                        float _2329 = (-_2297) * length(_2325);
                        _2309 += (1.0 - textureLod(shadowMap, vec3((_2301 + vec3(_2326, _2329).xy) * shadowSpace, _2273 + min(_2329, 0.0)), 0.0));
                        _2312++;
                        continue;
                    }
                    bool _2347;
                    if (_2309 >= 0.00999999977648258209228515625)
                    {
                        _2347 = _2309 > 8.9899997711181640625;
                    }
                    else
                    {
                        _2347 = true;
                    }
                    if (_2347)
                    {
                        _2468 = float(_2309 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _2352 = _1968.xy;
                    vec2 _2355 = _1969.xy;
                    vec2 _2358 = abs(_2352 * shadowAreas[_2065].x) + abs(_2355 * shadowAreas[_2065].x);
                    float _2365 = min(1.0, (10.0 * shadowTexel) / max(max(_2358.x, _2358.y), 1.0000000116860974230803549289703e-07));
                    float _2367;
                    _2367 = 0.0;
                    float _2368;
                    for (int _2370 = 0; _2370 < 8; _2367 = _2368, _2370++)
                    {
                        float _2376 = float(_2370);
                        float _2378 = (_2376 + (1.0 - _2293)) * 2.3999631404876708984375;
                        float _2384 = sqrt((_2376 + 0.5) * 0.125);
                        vec2 _2387 = ((vec2(cos(_2378), sin(_2378)) * _2384) * 0.5) * _2365;
                        float _2388 = _2387.x;
                        float _2391 = _2387.y;
                        vec3 _2402 = _2276 + vec3(((_2352 * _2388) * shadowAreas[_2065].x) + ((_2355 * _2391) * shadowAreas[_2065].x), min((_2388 * _2081) + (_2391 * _2083), 0.0));
                        float _2404 = (_2376 + _2293) * 2.3999631404876708984375;
                        vec2 _2411 = (((vec2(cos(_2404), sin(_2404)) * _2384) * _2279) * shadowAreas[_2065].x) * shadowTexel;
                        float _2416;
                        float _2418;
                        _2416 = 1.0;
                        _2418 = 1.0;
                        float _2413 = 0.0;
                        int _2420 = 0;
                        for (; _2420 < (4 + min(softShadows, 0)); )
                        {
                            float _2430 = ((float(_2420) + 0.5) + (0.5 * _2293)) * 0.25;
                            float _2433 = ((_2286 - 1.0) * _2430) * _2430;
                            float _2414 = 1.0 + _2433;
                            vec2 _2434 = _2411 * _2414;
                            float _2436 = ((-1.0) - _2433) * shadowTexelDepth;
                            float _2437 = _2434.x;
                            vec2 _2443 = _2265 + _2402.xy;
                            float _2417 = textureLod(shadowMap, vec3((_2443 + vec3(_2437, _2434.y, _2436).xy) * shadowSpace, _2402.z + min(_2436, 0.0)), 0.0);
                            float _2452 = (-_2413) * shadowTexelDepth;
                            _2413 = _2414;
                            _2416 = _2417;
                            _2418 *= (1.0 - clamp(_2417 - textureLod(shadowMap, vec3((_2443 + vec3(_2437, _2434.y, _2452).xy) * shadowSpace, _2402.z + min(_2452, 0.0)), 0.0), 0.0, 1.0));
                            _2420++;
                            continue;
                        }
                        _2368 = _2367 + (_2418 * _2416);
                    }
                    _2468 = _2367 * 0.125;
                    break;
                } while(false);
                _2469 = _2468;
            }
            else
            {
                vec3 _2135 = vec3(_1968.xy * shadowAreas[_2065].x, _2081);
                vec3 _2140 = vec3(_1969.xy * shadowAreas[_2065].x, _2083);
                float _2150 = shadowTexel * 0.75;
                vec2 _2153 = vec3(((_1990 * shadowAreas[_2065].x) + vec2(0.5)) + shadowAreas[_2065].yz, _1979).xy + (_2114 * shadowTexel);
                float _2154 = _1979 - ((shadowTexelDepth / shadowAreas[_2065].x) * (1.0 + (2.5 * _2099)));
                vec2 _2162 = abs(_2135.xy) + abs(_2140.xy);
                float _2166 = max(max(_2162.x, _2162.y), 1.0000000116860974230803549289703e-07);
                float _2169 = min(1.0, (10.0 * shadowTexel) / _2166);
                float _2170 = 0.560000002384185791015625 * _2169;
                vec3 _2171 = _2135 * _2170;
                float _2172 = 0.189999997615814208984375 * _2169;
                vec3 _2173 = _2135 * _2172;
                vec3 _2174 = _2140 * _2170;
                vec3 _2175 = _2140 * _2172;
                float _2177 = shadowTexel * (-0.75);
                vec3 _2179 = (_2173 + _2174) + vec3(_2177, _2177, 0.0);
                vec2 _2183 = vec2(float(_2065 - 2 * (_2065 / 2)), float(_2065 / 2)) + vec3(_2153, _2154).xy;
                vec3 _2196 = (_2171 - _2175) + vec3(_2150, _2177, 0.0);
                vec3 _2210 = (_2175 - _2171) + vec3(_2177, _2150, 0.0);
                vec3 _2224 = (vec3(_2150, _2150, 0.0) - _2173) - _2174;
                float _2237 = 2.5 * shadowTexel;
                _2469 = clamp(((((((textureLod(shadowMap, vec3((_2183 + _2179.xy) * shadowSpace, _2154 + min(_2179.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2183 + _2196.xy) * shadowSpace, _2154 + min(_2196.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2183 + _2210.xy) * shadowSpace, _2154 + min(_2210.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2183 + _2224.xy) * shadowSpace, _2154 + min(_2224.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2237 / clamp(1.5 * _2166, shadowTexel * 0.3125, _2237), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _2473 = clamp(((_2064 - _1986) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _2614;
            if (_2473 > 0.0)
            {
                int _2477 = _2065 + 1;
                float _2612;
                if (_2477 < shadowCount)
                {
                    vec3 _2498 = vec3(_1968.xy * shadowAreas[_2477].x, _2081);
                    vec3 _2503 = vec3(_1969.xy * shadowAreas[_2477].x, _2083);
                    float _2513 = shadowTexel * 0.75;
                    vec2 _2516 = vec3(((_1990 * shadowAreas[_2477].x) + vec2(0.5)) + shadowAreas[_2477].yz, _1979).xy + (_2114 * shadowTexel);
                    float _2517 = _1979 - ((shadowTexelDepth / shadowAreas[_2477].x) * (1.0 + (2.5 * _2099)));
                    vec2 _2525 = abs(_2498.xy) + abs(_2503.xy);
                    float _2529 = max(max(_2525.x, _2525.y), 1.0000000116860974230803549289703e-07);
                    float _2532 = min(1.0, (10.0 * shadowTexel) / _2529);
                    float _2533 = 0.560000002384185791015625 * _2532;
                    vec3 _2534 = _2498 * _2533;
                    float _2535 = 0.189999997615814208984375 * _2532;
                    vec3 _2536 = _2498 * _2535;
                    vec3 _2537 = _2503 * _2533;
                    vec3 _2538 = _2503 * _2535;
                    float _2540 = shadowTexel * (-0.75);
                    vec3 _2542 = (_2536 + _2537) + vec3(_2540, _2540, 0.0);
                    vec2 _2546 = vec2(float(_2477 - 2 * (_2477 / 2)), float(_2477 / 2)) + vec3(_2516, _2517).xy;
                    vec3 _2559 = (_2534 - _2538) + vec3(_2513, _2540, 0.0);
                    vec3 _2573 = (_2538 - _2534) + vec3(_2540, _2513, 0.0);
                    vec3 _2587 = (vec3(_2513, _2513, 0.0) - _2536) - _2537;
                    float _2600 = 2.5 * shadowTexel;
                    _2612 = clamp(((((((textureLod(shadowMap, vec3((_2546 + _2542.xy) * shadowSpace, _2517 + min(_2542.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2546 + _2559.xy) * shadowSpace, _2517 + min(_2559.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2546 + _2573.xy) * shadowSpace, _2517 + min(_2573.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2546 + _2587.xy) * shadowSpace, _2517 + min(_2587.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2600 / clamp(1.5 * _2529, shadowTexel * 0.3125, _2600), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _2612 = 1.0;
                }
                _2614 = mix(_2469, _2612, _2473);
            }
            else
            {
                _2614 = _2469;
            }
            _2616 = 1.0 - _2614;
            break;
        } while(false);
        float _2617 = 1.0 - _2616;
        float _2658;
        if (softShadows != 0)
        {
            float _2634 = (0.02999999932944774627685546875 * _1025) + 0.0199999995529651641845703125;
            bool _2637 = abs(dFdx(_1025)) < _2634;
            float _2642 = float(abs(dFdy(_1025)) < _2634);
            float _2653 = 2.0;
            float _2654 = 1.0;
            _2658 = ((_2617 + (float(_2637) * (_2617 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_2617))))) + (_2642 * (_2617 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_2617))))) / ((_2637 ? 2.0 : 1.0) + _2642);
        }
        else
        {
            _2658 = _2617;
        }
        bool _2699;
        if (_1164)
        {
            bool _2667;
            if (_1972 != 0)
            {
                _2667 = shadowCount == 0;
            }
            else
            {
                _2667 = true;
            }
            bool _2673;
            if (!_2667)
            {
                _2673 = _1967.z > 1.0;
            }
            else
            {
                _2673 = true;
            }
            bool _2698;
            if (!_2673)
            {
                int _2679 = shadowCount - 1;
                vec2 _2688 = abs(((_1967.xy - vec2(0.5)) * shadowAreas[_2679].x) + shadowAreas[_2679].yz);
                _2698 = (max(_2688.x, _2688.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
            }
            else
            {
                _2698 = true;
            }
            _2699 = _2698;
        }
        else
        {
            _2699 = false;
        }
        float _2821;
        if (_2699)
        {
            float _2705 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2707;
            _2707 = 1.0;
            float _2708;
            int _2710 = 0;
            for (;;)
            {
                bool _2718;
                if (_2710 < 16)
                {
                    _2718 = _2710 < capsuleCount;
                }
                else
                {
                    _2718 = false;
                }
                if (_2718)
                {
                    vec3 _2723 = capsuleBodies[_2710].xyz - pass_TEXCOORD0;
                    vec3 _2727 = _2723 - (_366 * clamp(dot(_2723, _366), 0.0, 10000.0));
                    if (dot(_2727, _2727) > (capsuleParts[_2710].z * capsuleParts[_2710].z))
                    {
                        _2708 = _2707;
                        int _2711 = _2710 + 1;
                        _2707 = _2708;
                        _2710 = _2711;
                        continue;
                    }
                    int _2737 = int(capsuleParts[_2710].x);
                    int _2740 = int(capsuleParts[_2710].y);
                    float _2742;
                    _2742 = _2707;
                    float _2743;
                    int _2745 = _2737;
                    for (;;)
                    {
                        bool _2754;
                        if (_2745 < (_2737 + _2740))
                        {
                            _2754 = _2745 < 96;
                        }
                        else
                        {
                            _2754 = false;
                        }
                        if (_2754)
                        {
                            float _2819;
                            do
                            {
                                vec3 _2762 = capsuleFrom[_2745].xyz - pass_TEXCOORD0;
                                vec3 _2766 = capsuleTo[_2745].xyz - capsuleFrom[_2745].xyz;
                                float _2768 = max(dot(_2766, _2766), 9.9999999392252902907785028219223e-09);
                                float _2769 = dot(_366, _2766);
                                float _2771 = dot(_2766, _2762);
                                float _2773 = _2768 - (_2769 * _2769);
                                vec3 _2778 = _2762 + (_2766 * clamp((-_2771) / _2768, 0.0, 1.0));
                                if (dot(_2778, _2778) < ((2.25 * capsuleFrom[_2745].w) * capsuleFrom[_2745].w))
                                {
                                    _2819 = 1.0;
                                    break;
                                }
                                float _2794;
                                if (_2773 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2794 = clamp(((dot(_366, _2762) * _2768) - (_2769 * _2771)) / _2773, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2794 = 0.0;
                                }
                                vec3 _2800 = _2762 + (_2766 * clamp(((_2769 * _2794) - _2771) / _2768, 0.0, 1.0));
                                float _2802 = clamp(dot(_366, _2800), 0.0, 10000.0);
                                float _2803 = max(_2802, capsuleFrom[_2745].w);
                                float _2807 = length(_2800 - (_366 * _2802)) / _2803;
                                float _2808 = capsuleFrom[_2745].w / _2803;
                                _2819 = 1.0 - clamp((min(_2807 + _2808, _2705) - max(_2807 - _2808, -_2705)) / (2.0 * _2705), 0.0, 1.0);
                                break;
                            } while(false);
                            _2743 = _2742 * _2819;
                            _2742 = _2743;
                            _2745++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2708 = _2742;
                    int _2711 = _2710 + 1;
                    _2707 = _2708;
                    _2710 = _2711;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2821 = _2658 * _2707;
        }
        else
        {
            _2821 = _2658;
        }
        float _2867;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2867 = 1.0;
                break;
            }
            vec2 _2844 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2846 = abs(_2844 - vec2(0.5));
            _2867 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2844, 0.0).x, clamp((0.5 - max(_2846.x, _2846.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _2870 = dot(_994, _366);
        float _2871 = clamp(_2870, 0.0, 1.0);
        vec3 _2873 = normalize(_366 + _898);
        float _2875 = clamp(dot(_994, _2873), 0.0, 1.0);
        float _2878 = _1008 * _1008;
        float _2879 = _2878 * _2878;
        float _2883 = (((_2875 * _2879) - _2875) * _2875) + 1.0;
        float _2885 = _2878 / clamp(_2878, 0.0, 1.0);
        float _2891 = 1.0 - _2879;
        _2924 = _1952 + ((((sunColor * _2871) * (_1010 + ((_1017 + ((vec3(_1747) - _1017) * pow(1.0 - clamp(dot(_898, _2873), 0.0, 1.0), 5.0))) * min((((_2879 / (_2883 * _2883)) * _2885) * _2885) * (0.5 / max((_2871 * sqrt(((_1019 * _1019) * _2891) + _2879)) + (_1019 * sqrt(((_2871 * _2871) * _2891) + _2879)), 9.9999997473787516355514526367188e-05)), 64.0)))) + ((sunColor * _1010) * (surfaceGlow.w * clamp(-_2870, 0.0, 1.0)))) * ((_2821 * _2867) * _793));
    }
    else
    {
        _2924 = _1952;
    }
    vec3 _2926;
    _2926 = _2924;
    vec3 _2927;
    int _2929 = 0;
    for (;;)
    {
        bool _2939;
        if (_2929 < 32)
        {
            _2939 = _2929 < lightCount;
        }
        else
        {
            _2939 = false;
        }
        if (_2939)
        {
            int _2951 = int(lightColor[_2929].w);
            int _2952 = _2951 & 3;
            int _2955 = ((_2951 >> 2) & 15) - 1;
            bvec3 _2966 = bvec3((_2951 & 64) != 0);
            vec3 _2967 = vec3(_2966.x ? vec3(0.0).x : _1010.x, _2966.y ? vec3(0.0).y : _1010.y, _2966.z ? vec3(0.0).z : _1010.z);
            vec3 _3438;
            do
            {
                if (_2952 == 2)
                {
                    vec3 _3221;
                    do
                    {
                        vec3 _2975 = lightPlace[_2929].xyz - pass_TEXCOORD0;
                        float _2976 = dot(_2975, lightAim[_2929].xyz);
                        float _2978 = dot(_2975, _2975);
                        bool _2984;
                        if ((-_2976) > 0.0)
                        {
                            _2984 = _2978 > (lightPlace[_2929].w * lightPlace[_2929].w);
                        }
                        else
                        {
                            _2984 = true;
                        }
                        if (_2984)
                        {
                            _3221 = vec3(0.0);
                            break;
                        }
                        vec3 _2991 = normalize(cross(lightAim[_2929].xyz, lightSide[_2929].xyz)) * lightSide[_2929].w;
                        vec3 _2992 = lightPlace[_2929].xyz - lightSide[_2929].xyz;
                        vec3 _2995 = normalize((_2992 - _2991) - pass_TEXCOORD0);
                        vec3 _2996 = lightPlace[_2929].xyz + lightSide[_2929].xyz;
                        vec3 _2999 = normalize((_2996 - _2991) - pass_TEXCOORD0);
                        vec3 _3002 = normalize((_2996 + _2991) - pass_TEXCOORD0);
                        vec3 _3005 = normalize((_2992 + _2991) - pass_TEXCOORD0);
                        float _3007 = dot(_2995, _2999);
                        float _3008 = abs(_3007);
                        float _3016 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _3008)) * _3008)) / (3.41759395599365234375 + ((4.1616725921630859375 + _3008) * _3008));
                        float _3027;
                        if (_3007 > 0.0)
                        {
                            _3027 = _3016;
                        }
                        else
                        {
                            _3027 = (0.5 * inversesqrt(max(1.0 - (_3007 * _3007), 1.0000000116860974230803549289703e-07))) - _3016;
                        }
                        float _3030 = dot(_2999, _3002);
                        float _3031 = abs(_3030);
                        float _3039 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _3031)) * _3031)) / (3.41759395599365234375 + ((4.1616725921630859375 + _3031) * _3031));
                        float _3050;
                        if (_3030 > 0.0)
                        {
                            _3050 = _3039;
                        }
                        else
                        {
                            _3050 = (0.5 * inversesqrt(max(1.0 - (_3030 * _3030), 1.0000000116860974230803549289703e-07))) - _3039;
                        }
                        float _3054 = dot(_3002, _3005);
                        float _3055 = abs(_3054);
                        float _3063 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _3055)) * _3055)) / (3.41759395599365234375 + ((4.1616725921630859375 + _3055) * _3055));
                        float _3074;
                        if (_3054 > 0.0)
                        {
                            _3074 = _3063;
                        }
                        else
                        {
                            _3074 = (0.5 * inversesqrt(max(1.0 - (_3054 * _3054), 1.0000000116860974230803549289703e-07))) - _3063;
                        }
                        float _3078 = dot(_3005, _2995);
                        float _3079 = abs(_3078);
                        float _3087 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _3079)) * _3079)) / (3.41759395599365234375 + ((4.1616725921630859375 + _3079) * _3079));
                        float _3098;
                        if (_3078 > 0.0)
                        {
                            _3098 = _3087;
                        }
                        else
                        {
                            _3098 = (0.5 * inversesqrt(max(1.0 - (_3078 * _3078), 1.0000000116860974230803549289703e-07))) - _3087;
                        }
                        vec3 _3100 = (((cross(_2995, _2999) * _3027) + (cross(_2999, _3002) * _3050)) + (cross(_3002, _3005) * _3074)) + (cross(_3005, _2995) * _3098);
                        vec3 _3107;
                        if (dot(_3100, _2975) < 0.0)
                        {
                            _3107 = -_3100;
                        }
                        else
                        {
                            _3107 = _3100;
                        }
                        float _3108 = length(_3107);
                        float _3116 = _2978 / (lightPlace[_2929].w * lightPlace[_2929].w);
                        float _3119 = clamp(1.0 - (_3116 * _3116), 0.0, 1.0);
                        float _3122 = (4.0 * length(lightSide[_2929].xyz)) * lightSide[_2929].w;
                        float _3129 = dot(_1295, lightAim[_2929].xyz);
                        float _3136;
                        if (_3129 < (-0.001000000047497451305389404296875))
                        {
                            _3136 = _2976 / _3129;
                        }
                        else
                        {
                            _3136 = sqrt(_2978);
                        }
                        vec3 _3139 = (pass_TEXCOORD0 + (_1295 * _3136)) - lightPlace[_2929].xyz;
                        vec3 _3154 = ((lightPlace[_2929].xyz + (lightSide[_2929].xyz * clamp(dot(_3139, lightSide[_2929].xyz) / max(dot(lightSide[_2929].xyz, lightSide[_2929].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_2991 * clamp(dot(_3139, _2991) / max(dot(_2991, _2991), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _3156 = max(length(_3154), 0.001000000047497451305389404296875);
                        vec3 _3158 = vec3(_3156);
                        vec3 _3166 = _3154 / _3158;
                        float _3173 = clamp(dot(_994, _3166), 0.0, 1.0);
                        vec3 _3175 = normalize(_3166 + _898);
                        float _3177 = clamp(dot(_994, _3175), 0.0, 1.0);
                        float _3180 = _1008 * _1008;
                        float _3181 = _3180 * _3180;
                        float _3185 = (((_3177 * _3181) - _3177) * _3177) + 1.0;
                        float _3188 = _3180 / clamp(_3180 + clamp((sqrt(_3122) * 0.25) / _3156, 0.0, 1.0), 0.0, 1.0);
                        float _3194 = 1.0 - _3181;
                        vec3 _3219 = (((((_2967 * lightColor[_2929].xyz) * max(((_3108 * _3108) + dot(_994, _3107)) / (_3108 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_3122, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_2929].xyz * clamp(dot((-_3154) / _3158, lightAim[_2929].xyz), 0.0, 1.0)) / vec3(max(_3156 * _3156, 0.00999999977648258209228515625))) * _3173) * ((_1017 + ((vec3(_1747) - _1017) * pow(1.0 - clamp(dot(_898, _3175), 0.0, 1.0), 5.0))) * min((((_3181 / (_3185 * _3185)) * _3188) * _3188) * (0.5 / max((_3173 * sqrt(((_1019 * _1019) * _3194) + _3181)) + (_1019 * sqrt(((_3173 * _3173) * _3194) + _3181)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _3119;
                        _3221 = _3219 * _3119;
                        break;
                    } while(false);
                    _3438 = _3221;
                    break;
                }
                vec3 _3222 = lightPlace[_2929].xyz - pass_TEXCOORD0;
                float _3223 = dot(_3222, _3222);
                bool _3224 = _2952 == 3;
                float _3231;
                if (_3224)
                {
                    _3231 = max(length(lightSide[_2929].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _3231 = 0.0;
                }
                float _3232 = lightPlace[_2929].w + _3231;
                if (_3223 > (_3232 * _3232))
                {
                    _3438 = vec3(0.0);
                    break;
                }
                vec3 _3283;
                float _3284;
                vec3 _3285;
                if (_3224)
                {
                    vec3 _3241 = lightSide[_2929].xyz / vec3(_3231);
                    float _3242 = dot(_3222, _3241);
                    float _3249 = max(sqrt(max(_3223 - (_3242 * _3242), 0.0)), max(lightAim[_2929].w, 0.0500000007450580596923828125));
                    vec3 _3253 = lightPlace[_2929].xyz + (_3241 * clamp(-_3242, -_3231, _3231));
                    vec3 _3254 = _3253 - pass_TEXCOORD0;
                    float _3270 = dot(lightSide[_2929].xyz, _1295);
                    _3283 = lightPlace[_2929].xyz + (lightSide[_2929].xyz * clamp(((dot(_1295, _3222) * _3270) - dot(_3222, lightSide[_2929].xyz)) / max(dot(lightSide[_2929].xyz, lightSide[_2929].xyz) - (_3270 * _3270), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _3284 = ((atan((_3231 + _3242) / _3249) + atan((_3231 - _3242) / _3249)) / ((2.0 * _3231) * _3249)) * max(dot(_3254, _3254), max(lightAim[_2929].w * lightAim[_2929].w, 0.00999999977648258209228515625));
                    _3285 = _3253;
                }
                else
                {
                    _3283 = lightPlace[_2929].xyz;
                    _3284 = 1.0;
                    _3285 = lightPlace[_2929].xyz;
                }
                vec3 _3286 = _3285 - pass_TEXCOORD0;
                float _3287 = dot(_3286, _3286);
                float _3289 = _3287 / (lightPlace[_2929].w * lightPlace[_2929].w);
                float _3292 = clamp(1.0 - (_3289 * _3289), 0.0, 1.0);
                vec3 _3299 = (lightColor[_2929].xyz * ((_3292 * _3292) / max(_3287, max(lightAim[_2929].w * lightAim[_2929].w, 0.00999999977648258209228515625)))) * _3284;
                vec3 _3302 = _3286 * inversesqrt(max(_3287, 9.9999999747524270787835121154785e-07));
                vec3 _3315;
                if (_2952 == 1)
                {
                    float _3312 = clamp((dot(-_3302, lightAim[_2929].xyz) - lightSide[_2929].x) * lightSide[_2929].y, 0.0, 1.0);
                    _3315 = _3299 * (_3312 * _3312);
                }
                else
                {
                    _3315 = _3299;
                }
                bool _3320;
                if (lightAim[_2929].w <= 0.0)
                {
                    _3320 = _2952 != 3;
                }
                else
                {
                    _3320 = false;
                }
                if (_3320)
                {
                    float _3324 = clamp(dot(_994, _3302), 0.0, 1.0);
                    vec3 _3326 = normalize(_3302 + _898);
                    float _3328 = clamp(dot(_994, _3326), 0.0, 1.0);
                    float _3331 = _1008 * _1008;
                    float _3332 = _3331 * _3331;
                    float _3336 = (((_3328 * _3332) - _3328) * _3328) + 1.0;
                    float _3338 = _3331 / clamp(_3331, 0.0, 1.0);
                    float _3344 = 1.0 - _3332;
                    _3438 = (_3315 * _3324) * (_2967 + ((_1017 + ((vec3(_1747) - _1017) * pow(1.0 - clamp(dot(_898, _3326), 0.0, 1.0), 5.0))) * min((((_3332 / (_3336 * _3336)) * _3338) * _3338) * (0.5 / max((_3324 * sqrt(((_1019 * _1019) * _3344) + _3332)) + (_1019 * sqrt(((_3324 * _3324) * _3344) + _3332)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _3369 = _3283 - pass_TEXCOORD0;
                vec3 _3372 = (_1295 * dot(_3369, _1295)) - _3369;
                vec3 _3379 = _3369 + (_3372 * clamp(lightAim[_2929].w * inversesqrt(max(dot(_3372, _3372), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _3381 = max(length(_3379), 0.001000000047497451305389404296875);
                vec3 _3387 = _3379 / vec3(_3381);
                float _3392 = clamp(dot(_994, _3387), 0.0, 1.0);
                vec3 _3394 = normalize(_3387 + _898);
                float _3396 = clamp(dot(_994, _3394), 0.0, 1.0);
                float _3399 = _1008 * _1008;
                float _3400 = _3399 * _3399;
                float _3404 = (((_3396 * _3400) - _3396) * _3396) + 1.0;
                float _3407 = _3399 / clamp(_3399 + clamp((lightAim[_2929].w * 0.5) / _3381, 0.0, 1.0), 0.0, 1.0);
                float _3413 = 1.0 - _3400;
                _3438 = ((_3315 * clamp(dot(_994, _3302), 0.0, 1.0)) * _2967) + ((_3315 * _3392) * ((_1017 + ((vec3(_1747) - _1017) * pow(1.0 - clamp(dot(_898, _3394), 0.0, 1.0), 5.0))) * min((((_3400 / (_3404 * _3404)) * _3407) * _3407) * (0.5 / max((_3392 * sqrt(((_1019 * _1019) * _3413) + _3400)) + (_1019 * sqrt(((_3392 * _3392) * _3413) + _3400)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _3444;
            if (_2955 >= 0)
            {
                _3444 = any(greaterThan(_3438, vec3(0.0)));
            }
            else
            {
                _3444 = false;
            }
            vec3 _3759;
            if (_3444)
            {
                float _3757;
                do
                {
                    vec3 _3584 = pass_TEXCOORD0 - lightPlace[_2929].xyz;
                    float _3593 = ((2.0 * lightShadowPlace[_2955].w) * length(_3584)) / (lightShadowPlace[_2955].z / lightShadowTexel);
                    vec3 _3603 = _3584 + ((_994 * _3593) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_994, -normalize(_3584)), 0.0, 1.0)))));
                    bool _3609;
                    if (_2952 != 0)
                    {
                        _3609 = _2952 == 3;
                    }
                    else
                    {
                        _3609 = true;
                    }
                    vec3 _3687;
                    vec2 _3688;
                    if (_3609)
                    {
                        int _3678;
                        vec3 _3679;
                        do
                        {
                            vec3 _3627 = abs(_3603);
                            float _3628 = _3627.x;
                            float _3629 = _3627.y;
                            bool _3635;
                            if (_3628 >= _3629)
                            {
                                _3635 = _3628 >= _3627.z;
                            }
                            else
                            {
                                _3635 = false;
                            }
                            if (_3635)
                            {
                                bool _3639 = _3603.x > 0.0;
                                float _3647;
                                if (_3639)
                                {
                                    _3647 = _3603.z;
                                }
                                else
                                {
                                    _3647 = -_3603.z;
                                }
                                _3678 = _3639 ? 0 : 1;
                                _3679 = vec3(_3647, _3603.y, _3628);
                                break;
                            }
                            float _3650 = _3627.z;
                            if (_3629 >= _3650)
                            {
                                bool _3655 = _3603.y > 0.0;
                                float _3663;
                                if (_3655)
                                {
                                    _3663 = _3603.x;
                                }
                                else
                                {
                                    _3663 = -_3603.x;
                                }
                                _3678 = _3655 ? 2 : 3;
                                _3679 = vec3(_3663, _3603.z, _3629);
                                break;
                            }
                            bool _3667 = _3603.z > 0.0;
                            float _3675;
                            if (_3667)
                            {
                                _3675 = -_3603.x;
                            }
                            else
                            {
                                _3675 = _3603.x;
                            }
                            _3678 = _3667 ? 4 : 5;
                            _3679 = vec3(_3675, _3603.y, _3650);
                            break;
                        } while(false);
                        _3687 = _3679;
                        _3688 = lightShadowPlace[_2955].xy + (vec2(float(_3678 - 3 * (_3678 / 3)), float(_3678 / 3)) * lightShadowPlace[_2955].z);
                    }
                    else
                    {
                        bvec3 _3616 = bvec3(abs(lightAim[_2929].y) > 0.9900000095367431640625);
                        vec3 _3619 = normalize(cross(lightAim[_2929].xyz, vec3(_3616.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _3616.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _3616.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _3687 = vec3(dot(_3603, _3619), dot(_3603, cross(_3619, lightAim[_2929].xyz)), dot(_3603, lightAim[_2929].xyz));
                        _3688 = lightShadowPlace[_2955].xy;
                    }
                    if (_3687.z <= 0.0500000007450580596923828125)
                    {
                        _3757 = 1.0;
                        break;
                    }
                    vec2 _3698 = ((_3687.xy / vec2(_3687.z * lightShadowPlace[_2955].w)) * 0.5) + vec2(0.5);
                    bool _3706;
                    if (!any(lessThan(_3698, vec2(0.0))))
                    {
                        _3706 = any(greaterThan(_3698, vec2(1.0)));
                    }
                    else
                    {
                        _3706 = true;
                    }
                    if (_3706)
                    {
                        _3757 = 1.0;
                        break;
                    }
                    float _3716 = (lightPlace[_2929].w / (lightPlace[_2929].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_3687.z - (_3593 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _3717 = vec2(lightShadowTexel);
                    vec2 _3718 = _3688 + _3717;
                    vec2 _3721 = (_3688 + vec2(lightShadowPlace[_2955].z)) - _3717;
                    vec2 _3723 = _3688 + (_3698 * lightShadowPlace[_2955].z);
                    float _3724 = lightShadowTexel * 1.7000000476837158203125;
                    float _3732;
                    _3732 = textureLod(lightShadowMap, vec3(clamp(_3723, _3718, _3721), _3716), 0.0) * 1.5;
                    for (int _3735 = 0; _3735 < 8; )
                    {
                        float _3741 = (float(_3735) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _3732 += textureLod(lightShadowMap, vec3(clamp(_3723 + ((vec2(cos(_3741), sin(_3741)) * (((_3735 - 2 * (_3735 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _3724), _3718, _3721), _3716), 0.0);
                        _3735++;
                        continue;
                    }
                    _3757 = _3732 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _3759 = _3438 * _3757;
            }
            else
            {
                bool _3453;
                if ((_2951 >= 128) ? _1164 : false)
                {
                    _3453 = any(greaterThan(_3438, vec3(0.0)));
                }
                else
                {
                    _3453 = false;
                }
                vec3 _3579;
                if (_3453)
                {
                    vec3 _3456 = lightPlace[_2929].xyz - pass_TEXCOORD0;
                    float _3458 = max(length(_3456), 0.001000000047497451305389404296875);
                    vec3 _3460 = _3456 / vec3(_3458);
                    float _3463 = max(max(lightAim[_2929].w, 0.0199999995529651641845703125) / _3458, 0.00200000009499490261077880859375);
                    float _3465;
                    _3465 = 1.0;
                    float _3466;
                    int _3468 = 0;
                    for (;;)
                    {
                        bool _3476;
                        if (_3468 < 16)
                        {
                            _3476 = _3468 < capsuleCount;
                        }
                        else
                        {
                            _3476 = false;
                        }
                        if (_3476)
                        {
                            vec3 _3481 = capsuleBodies[_3468].xyz - pass_TEXCOORD0;
                            vec3 _3485 = _3481 - (_3460 * clamp(dot(_3481, _3460), 0.0, _3458));
                            if (dot(_3485, _3485) > (capsuleParts[_3468].z * capsuleParts[_3468].z))
                            {
                                _3466 = _3465;
                                int _3469 = _3468 + 1;
                                _3465 = _3466;
                                _3468 = _3469;
                                continue;
                            }
                            int _3495 = int(capsuleParts[_3468].x);
                            int _3498 = int(capsuleParts[_3468].y);
                            float _3500;
                            _3500 = _3465;
                            float _3501;
                            int _3503 = _3495;
                            for (;;)
                            {
                                bool _3512;
                                if (_3503 < (_3495 + _3498))
                                {
                                    _3512 = _3503 < 96;
                                }
                                else
                                {
                                    _3512 = false;
                                }
                                if (_3512)
                                {
                                    float _3577;
                                    do
                                    {
                                        vec3 _3520 = capsuleFrom[_3503].xyz - pass_TEXCOORD0;
                                        vec3 _3524 = capsuleTo[_3503].xyz - capsuleFrom[_3503].xyz;
                                        float _3526 = max(dot(_3524, _3524), 9.9999999392252902907785028219223e-09);
                                        float _3527 = dot(_3460, _3524);
                                        float _3529 = dot(_3524, _3520);
                                        float _3531 = _3526 - (_3527 * _3527);
                                        vec3 _3536 = _3520 + (_3524 * clamp((-_3529) / _3526, 0.0, 1.0));
                                        if (dot(_3536, _3536) < ((2.25 * capsuleFrom[_3503].w) * capsuleFrom[_3503].w))
                                        {
                                            _3577 = 1.0;
                                            break;
                                        }
                                        float _3552;
                                        if (_3531 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _3552 = clamp(((dot(_3460, _3520) * _3526) - (_3527 * _3529)) / _3531, 0.0, _3458);
                                        }
                                        else
                                        {
                                            _3552 = 0.0;
                                        }
                                        vec3 _3558 = _3520 + (_3524 * clamp(((_3527 * _3552) - _3529) / _3526, 0.0, 1.0));
                                        float _3560 = clamp(dot(_3460, _3558), 0.0, _3458);
                                        float _3561 = max(_3560, capsuleFrom[_3503].w);
                                        float _3565 = length(_3558 - (_3460 * _3560)) / _3561;
                                        float _3566 = capsuleFrom[_3503].w / _3561;
                                        _3577 = 1.0 - clamp((min(_3565 + _3566, _3463) - max(_3565 - _3566, -_3463)) / (2.0 * _3463), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _3501 = _3500 * _3577;
                                    _3500 = _3501;
                                    _3503++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _3466 = _3500;
                            int _3469 = _3468 + 1;
                            _3465 = _3466;
                            _3468 = _3469;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _3579 = _3438 * _3465;
                }
                else
                {
                    _3579 = _3438;
                }
                _3759 = _3579;
            }
            _2927 = _2926 + _3759;
            _2926 = _2927;
            _2929++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _3778;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _3771 = textureLod(texture5, _852, _359).xyz;
        _3778 = surfaceGlow.xyz * (_3771 * ((_3771 * ((_3771 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _3778 = surfaceGlow.xyz;
    }
    vec3 _3782 = (_2926 + _3778) * exposure;
    vec3 _3854;
    do
    {
        if (airHides.y <= 0.0)
        {
            _3854 = _3782;
            break;
        }
        float _3791 = max(length(_1022), 0.001000000047497451305389404296875);
        float _3793 = dot(_1022, _365) / _3791;
        float _3796 = airAhead * airAhead;
        float _3802 = inversesqrt(max((1.0 + _3796) - ((2.0 * airAhead) * _3793), 9.9999997473787516355514526367188e-05));
        float _3831 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _3834 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _3835 = _3834 - _3831;
        float _3849;
        if (abs(_3835) > 0.001000000047497451305389404296875)
        {
            _3849 = (exp(-_3831) - exp(-_3834)) / _3835;
        }
        else
        {
            _3849 = exp(-_3831);
        }
        _3854 = mix(((airEven * (1.0 + (_3793 * _3793))) + (airForward * ((((1.0 - _3796) * _3802) * _3802) * _3802))) + airAround, _3782, exp((-airHides) * (_3791 * _3849)));
        break;
    } while(false);
    vec3 _3892;
    if (isUnbounded != 0)
    {
        _3892 = _3854;
    }
    else
    {
        vec3 _3891;
        do
        {
            float _3867 = max(_3854.x, max(_3854.y, _3854.z));
            if (_3867 < 0.7599999904632568359375)
            {
                _3891 = _3854;
                break;
            }
            float _3873 = 1.0 - (0.0576000027358531951904296875 / (_3867 + (-0.519999980926513671875)));
            _3891 = mix(mix(vec3(_3873), (_3854 * _3873) / vec3(_3867), vec3(1.0 / ((0.1500000059604644775390625 * (_3867 - _3873)) + 1.0))), mix(_3854, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3854, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3854)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _3892 = _3891;
    }
    bool _3897;
    vec3 _3915;
    do
    {
        _3897 = mistAhead.w <= 0.0;
        if (_3897)
        {
            _3915 = viewPos;
            break;
        }
        vec3 _3902 = pass_TEXCOORD0 - mistEye;
        _3915 = mistEye + (_3902 * min(1.0 / max(dot(_3902, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _3987;
    do
    {
        if (fogThickness <= 0.0)
        {
            _3987 = _3892;
            break;
        }
        vec3 _3923 = pass_TEXCOORD0 - _3915;
        float _3928 = sqrt(dot(_3923, _3923) * dot(_365.xz, _365.xz));
        float _3937;
        if (_3928 > 9.9999997473787516355514526367188e-05)
        {
            _3937 = clamp(dot(_3923.xz, _365.xz) / _3928, 0.0, 1.0);
        }
        else
        {
            _3937 = 0.0;
        }
        float _3964 = max((_3915.y - fogFloor) * fogThinning, -4.0);
        float _3967 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _3968 = _3967 - _3964;
        float _3982;
        if (abs(_3968) > 0.001000000047497451305389404296875)
        {
            _3982 = (exp(-_3964) - exp(-_3967)) / _3968;
        }
        else
        {
            _3982 = exp(-_3964);
        }
        _3987 = mix(mix(fogColor, fogSunColor, vec3(_3937)) + (fogGlow * pow(clamp(dot(normalize(_3923), _365), 0.0, 1.0), 12.0)), _3892, vec3(exp(((-fogThickness) * length(_3923)) * _3982)));
        break;
    } while(false);
    vec3 _4121;
    do
    {
        if (_3897)
        {
            _4121 = _3987;
            break;
        }
        vec3 _3994 = pass_TEXCOORD0 - mistEye;
        float _3998 = dot(_3994, mistAhead.xyz);
        vec2 _4012 = vec2(0.5) + ((vec2(dot(_3994, mistAcross.xyz), dot(_3994, mistUpward.xyz)) * 0.5) / vec2(max(_3998, 9.9999997473787516355514526367188e-05)));
        float _4020 = sqrt(clamp(_3998 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _4023 = floor(_4020 + (-0.5));
        float _4024 = (_4020 - 1.0) - _4023;
        float _4025 = _4023 - 1.0;
        vec4 _4050;
        do
        {
            if (_4025 < 0.0)
            {
                _4050 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4040 = mistTile.xy * 0.5;
            _4050 = textureLod(mistMap, (vec2(_4025 - mistTile.z * trunc(_4025 / mistTile.z), floor(_4025 / mistTile.z)) + clamp(_4012, _4040, vec2(1.0) - _4040)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _4051 = 0.5 - _4024;
        float _4057 = min(_4023 + 1.0, mistUpward.w - 1.0);
        vec4 _4082;
        do
        {
            if (_4057 < 0.0)
            {
                _4082 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4072 = mistTile.xy * 0.5;
            _4082 = textureLod(mistMap, (vec2(_4057 - mistTile.z * trunc(_4057 / mistTile.z), floor(_4057 / mistTile.z)) + clamp(_4012, _4072, vec2(1.0) - _4072)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _4083 = 0.5 + _4024;
        vec4 _4111;
        do
        {
            if (_4023 < 0.0)
            {
                _4111 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4101 = mistTile.xy * 0.5;
            _4111 = textureLod(mistMap, (vec2(_4023 - mistTile.z * trunc(_4023 / mistTile.z), floor(_4023 / mistTile.z)) + clamp(_4012, _4101, vec2(1.0) - _4101)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _4116 = ((_4050 * ((0.5 * _4051) * _4051)) + (_4111 * (0.75 - (_4024 * _4024)))) + (_4082 * ((0.5 * _4083) * _4083));
        _4121 = (_3987 * _4116.w) + _4116.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_4121, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _882);
    gl_FragDepth = _796;
}
