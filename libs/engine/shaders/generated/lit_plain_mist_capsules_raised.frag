// Made from lit_plain_mist_capsules_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. d0dd65f5f44e64ae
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
uniform sampler2D bakedMap;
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
    vec3 _316;
    vec3 _319;
    vec3 _320;
    float _321;
    vec2 _279 = dFdx(pass_TEXCOORD1);
    vec2 _280 = dFdy(pass_TEXCOORD1);
    float _283 = _279.x;
    float _284 = _280.y;
    float _286 = _279.y;
    float _287 = _280.x;
    float _292 = max(sqrt(abs((_283 * _284) - (_286 * _287))), 9.9999999392252902907785028219223e-09);
    float _297 = max(log2(_292 * surfaceRaise.w), 0.0);
    vec2 _304 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_292 * 1.5)))));
    float _309 = fract(52.98291778564453125 * fract(dot(_304 - vec2(4096.0) * trunc(_304 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _313 = floor(max(_297 - 0.5, 0.0) + _309);
    float _747;
    vec3 _748;
    float _749;
    float _750;
    vec2 _751;
    do
    {
        _316 = normalize(pass_TEXCOORD3);
        float _317 = length(pass_TEXCOORD6);
        _319 = sunDirection;
        _320 = normalize(_319);
        _321 = dot(_320, _316);
        float _327 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _317);
        vec3 _329 = pass_TEXCOORD6 / vec3(_317);
        float _330 = dot(_329, _316);
        float _331 = max(_330, 0.119999997317790985107421875);
        float _336 = _327 * mix(1.0, 0.4000000059604644775390625, smoothstep(3.0, 12.0, _317 / sqrt(_331)));
        float _407;
        SPIRV_CROSS_BRANCH
        if (_336 < 1.0)
        {
            vec2 _396;
            do
            {
                if (surfaceDetail.y <= 1.0)
                {
                    _396 = pass_TEXCOORD1;
                    break;
                }
                vec2 _349 = floor(pass_TEXCOORD1);
                vec4 _355 = vec4(_349, _349 + vec2(1.0));
                uvec4 _361 = uvec4(_355 - (floor(_355 / vec4(surfaceDetail.y)) * surfaceDetail.y));
                uvec4 _366 = (_361.xzxz * uvec4(2654435761u)) + (_361.yyww * uvec4(2246822519u));
                uvec4 _369 = (_366 ^ (_366 >> uvec4(15u))) * uvec4(739982445u);
                uint _385 = (2u * ((((_369.x >> 31u) + ((_369.y >> 31u) << 1u)) + ((_369.z >> 31u) << 2u)) + ((_369.w >> 31u) << 3u))) & 31u;
                _396 = ((vec2(float((825968358u >> _385) & 3u), float((259139418u >> _385) & 3u)) + pass_TEXCOORD1) - _349) * 0.25;
                break;
            } while(false);
            _407 = textureLod(texture2, _396, _313).w / max(textureLod(texture2, pass_TEXCOORD1, 20.0).w, 0.0500000007450580596923828125);
        }
        else
        {
            _407 = 1.0;
        }
        float _411 = clamp(1.0 + (1.5 * (_407 - 1.0)), 0.300000011920928955078125, 1.7000000476837158203125);
        float _412 = 1.39999997615814208984375 * _411;
        float _415 = (1.39999997615814208984375 * mix(0.75, 1.10000002384185791015625, clamp(_321, 0.0, 1.0))) * _411;
        if (_327 <= 0.0)
        {
            _747 = _415;
            _748 = vec3(0.0);
            _749 = _412;
            _750 = gl_FragCoord.z;
            _751 = pass_TEXCOORD1;
            break;
        }
        vec3 _419 = dFdx(pass_TEXCOORD0);
        vec3 _420 = dFdy(pass_TEXCOORD0);
        float _423 = surfaceRaise.x * _327;
        vec3 _427 = (_329 - (_316 * _330)) * (_423 / _331);
        float _428 = dot(_419, _419);
        float _429 = dot(_419, _420);
        float _430 = dot(_420, _420);
        float _434 = max((_428 * _430) - (_429 * _429), 1.0000000031710768509710513471353e-30);
        float _435 = dot(_427, _419);
        float _437 = dot(_427, _420);
        vec2 _447 = (_279 * (((_430 * _435) - (_429 * _437)) / _434)) + (_280 * (((_428 * _437) - (_429 * _435)) / _434));
        vec2 _454 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _459 = dot(_454, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _464 = dot(vec2(-_454.y, _454.x), pass_TEXCOORD0.xz);
        vec3 _486 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _459) + (0.100000001490116119384765625 * _464))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _459) - (0.23000000417232513427734375 * _464)) + 1.7000000476837158203125)))));
        vec3 _489 = _486 - (_316 * dot(_486, _316));
        float _490 = dot(_489, _419);
        float _492 = dot(_489, _420);
        vec2 _503 = ((_279 * (((_430 * _490) - (_429 * _492)) / _434)) + (_280 * (((_428 * _492) - (_429 * _490)) / _434))) * _327;
        float _520 = floor(max((0.5 * (max(log2(max(min(length(_279), length(_280)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _297)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _309);
        int _527 = int(max(surfaceBend.w * clamp(2.0 / _317, 0.0, 1.0), 3.0));
        float _532 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _316)) / max(_423, 9.9999997473787516355514526367188e-06), 1.0);
        float _533 = length(_447);
        float _539 = 24.0 / max((_533 + (2.0 * length(_503))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _543 = ((_533 * surfaceDetail.w) / exp2(_520)) * 1.39999997615814208984375;
        float _548 = 0.5 * float((_527 - 1) * (_527 + 2));
        float _553;
        _553 = _532;
        float _551;
        float _555;
        int _557;
        float _559;
        float _616;
        float _617;
        float _618;
        float _550 = _548;
        float _554 = _532;
        int _556 = 0;
        float _558 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_556 < _527)
            {
                vec4 _575 = textureLod(texture1, ((pass_TEXCOORD1 + (_447 * _554)) - ((_503 * _554) * _554)) / vec2(surfaceDetail.y), _520);
                _559 = clamp(sqrt((_553 - _554) * _543) - 1.0, 0.0, 1.0);
                if ((_575.w + ((_575.w * (1.0 - _575.w)) * _559)) >= _554)
                {
                    _616 = _559;
                    _617 = _575.w;
                    _618 = _554;
                    break;
                }
                vec3 _593 = min(max(vec3(_554) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _575.xyz * _539);
                _557 = _556 + 1;
                float _612;
                if (_557 < _527)
                {
                    _612 = max(_554 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_556 + 2) * (0.5 + _309)) / _550, 1.0);
                }
                else
                {
                    _612 = _554;
                }
                _555 = _554 - max(max(_593.x, max(_593.y, _593.z)), _612);
                _551 = _550 - float(_556 + 2);
                _550 = _551;
                _553 = _554;
                _554 = _555;
                _556 = _557;
                _558 = _559;
                continue;
            }
            else
            {
                _616 = _558;
                _617 = 0.0;
                _618 = 0.0;
                break;
            }
        }
        float _623;
        float _625;
        _623 = _617;
        _625 = _618;
        float _620 = _553;
        int _627 = 0;
        SPIRV_CROSS_LOOP
        for (; _627 < 2; )
        {
            float _631 = _620 + _625;
            float _632 = 0.5 * _631;
            vec4 _645 = textureLod(texture1, ((pass_TEXCOORD1 + (_447 * _632)) - ((_503 * _632) * _632)) / vec2(surfaceDetail.y), _520);
            float _646 = _645.w;
            bool _651 = (_646 + ((_646 * (1.0 - _646)) * _616)) >= _632;
            _620 = _651 ? _620 : _632;
            _623 = _651 ? _646 : _623;
            _625 = _651 ? _632 : _625;
            _627++;
            continue;
        }
        vec2 _653 = pass_TEXCOORD1 + (_447 * _625);
        float _654 = min(_623, _625);
        int _656 = max((_527 / 5), 1);
        float _720;
        do
        {
            bool _663;
            if (_321 > 0.0199999995529651641845703125)
            {
                _663 = _654 > 0.980000019073486328125;
            }
            else
            {
                _663 = true;
            }
            if (_663)
            {
                _720 = 1.0;
                break;
            }
            vec3 _667 = _320 - (_316 * _321);
            vec3 _669 = _667 * (surfaceRaise.x / _321);
            float _670 = dot(_669, _419);
            float _672 = dot(_669, _420);
            vec2 _682 = (_279 * (((_430 * _670) - (_429 * _672)) / _434)) + (_280 * (((_428 * _672) - (_429 * _670)) / _434));
            float _688 = min(1.0 - _654, (0.5 * _321) / max(length(_667), 0.00999999977648258209228515625));
            float _690;
            _690 = 0.0;
            SPIRV_CROSS_LOOP
            for (int _693 = 1; _693 <= _656; )
            {
                float _700 = (_688 * float(_693)) / float(_656);
                float _701 = _654 + _700;
                _690 = max(_690, clamp((textureLod(texture1, ((_653 + (_682 * _700)) - ((_503 * _701) * _701)) / vec2(surfaceDetail.y), _520).w - _701) * 3.0, 0.0, 1.0));
                _693++;
                continue;
            }
            _720 = 1.0 - _690;
            break;
        } while(false);
        float _732 = min(((0.5 * (_654 + _625)) * _423) / (_331 * _317), 0.89999997615814208984375);
        float _733 = 0.5 * _732;
        _747 = mix(_415, _720 * mix(surfaceRaise.y, 1.10000002384185791015625, _654), _336);
        _748 = pass_TEXCOORD7 * _733;
        _749 = mix(_412, _654, _336);
        _750 = gl_FragCoord.z + (((_733 / (1.0 - _732)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _751 = _653 - ((_503 * _625) * _625);
        break;
    } while(false);
    vec2 _806;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _806 = _751;
            break;
        }
        vec2 _759 = floor(_751);
        vec4 _765 = vec4(_759, _759 + vec2(1.0));
        uvec4 _771 = uvec4(_765 - (floor(_765 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _776 = (_771.xzxz * uvec4(2654435761u)) + (_771.yyww * uvec4(2246822519u));
        uvec4 _779 = (_776 ^ (_776 >> uvec4(15u))) * uvec4(739982445u);
        uint _795 = (2u * ((((_779.x >> 31u) + ((_779.y >> 31u) << 1u)) + ((_779.z >> 31u) << 2u)) + ((_779.w >> 31u) << 3u))) & 31u;
        _806 = ((vec2(float((825968358u >> _795) & 3u), float((259139418u >> _795) & 3u)) + _751) - _759) * 0.25;
        break;
    } while(false);
    vec4 _810 = textureLod(texture0, _806, _313);
    vec3 _815 = textureLod(texture0, _806, 20.0).xyz;
    vec4 _835 = (vec4(max(_815 + ((_810.xyz - _815) * (1.0 + clamp((_297 - 1.5) * 0.25, 0.0, 1.0))), _815 * 0.300000011920928955078125), _810.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _836 = _835.xyz;
    vec3 _841 = _836 * ((_836 * ((_836 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _846 = normalize(pass_TEXCOORD6);
    float _848 = clamp(5.0 - _297, 0.0, 1.0);
    float _861;
    if ((surfaceMaps & 1) != 0)
    {
        _861 = surfaceNumbers.x * textureLod(texture1, _806, _313).x;
    }
    else
    {
        _861 = surfaceNumbers.x;
    }
    bool _867;
    if ((surfaceMaps & 4) != 0)
    {
        _867 = _848 > 0.0;
    }
    else
    {
        _867 = false;
    }
    float _877;
    if (_867)
    {
        _877 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _806, _313).x, _848);
    }
    else
    {
        _877 = surfaceNumbers.y;
    }
    float _887;
    if ((surfaceMaps & 8) != 0)
    {
        _887 = textureLod(texture4, _806, _313).x;
    }
    else
    {
        _887 = 1.0;
    }
    bool _897;
    if ((surfaceMaps & 2) != 0)
    {
        _897 = _848 > 0.0;
    }
    else
    {
        _897 = false;
    }
    vec3 _942;
    if (_897)
    {
        float _902 = surfaceNumbers.z * _848;
        vec3 _911 = ((textureLod(texture2, _806, _313).xyz * 2.0) - vec3(1.0)) * vec3(_902, _902, 1.0);
        vec3 _912 = dFdx(pass_TEXCOORD0);
        vec3 _914 = cross(dFdy(pass_TEXCOORD0), _316);
        vec3 _915 = cross(_316, _912);
        vec3 _918 = (_914 * _283) + (_915 * _287);
        vec3 _921 = (_914 * _286) + (_915 * _284);
        float _930 = inversesqrt(max(max(dot(_918, _918), dot(_921, _921)), 9.9999996826552253889678874634872e-21)) * ((dot(_912, _914) < 0.0) ? (-1.0) : 1.0);
        _942 = normalize((((_918 * _930) * _911.x) - ((_921 * _930) * _911.y)) + (_316 * _911.z));
    }
    else
    {
        _942 = _316;
    }
    float _943 = clamp(_877, 0.07999999821186065673828125, 1.0);
    vec3 _944 = dFdx(_942);
    vec3 _945 = dFdy(_942);
    float _950 = _943 * _943;
    float _956 = sqrt(sqrt(clamp((_950 * _950) + min(0.25 * (dot(_944, _944) + dot(_945, _945)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _958 = _841 * (1.0 - _861);
    vec3 _965 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _841, vec3(_861));
    float _968 = _956 * _956;
    float _969 = max(_968, 0.02999999932944774627685546875);
    vec3 _970 = _942 * _942;
    float _976 = _970.x;
    float _983 = _970.y;
    float _991 = _970.z;
    vec3 _994 = (((ambientCube[int(_942.x < 0.0)] * _976) + (ambientCube[(_942.y < 0.0) ? 3 : 2] * _983)) + (ambientCube[(_942.z < 0.0) ? 5 : 4] * _991)).xyz;
    float _1042;
    vec3 _1043;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1003 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1008 = _316 * _316;
        vec3 _1036 = ((_1003 * _1003) * bakedRange) * clamp(_994 / max((((ambientCube[int(_316.x < 0.0)] * _1008.x) + (ambientCube[(_316.y < 0.0) ? 3 : 2] * _1008.y)) + (ambientCube[(_316.z < 0.0) ? 5 : 4] * _1008.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1042 = clamp(dot(_1036, vec3(0.333000004291534423828125)) / max(dot(_994, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1043 = _1036;
    }
    else
    {
        _1042 = 1.0;
        _1043 = _994;
    }
    vec3 _1049 = reflect(-_846, _942);
    vec4 _1051 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _956) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1052 = _1051.x;
    vec2 _1062 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1052 * _1052, exp2((-9.27999973297119140625) * max(dot(_942, _846), 0.001000000047497451305389404296875))) * _1052) + _1051.y)) + _1051.zw;
    float _1073;
    _1073 = 0.0;
    float _1074;
    int _1076 = 0;
    for (;;)
    {
        bool _1086;
        if (_1076 < 16)
        {
            _1086 = _1076 < capsuleCount;
        }
        else
        {
            _1086 = false;
        }
        if (_1086)
        {
            vec3 _1091 = capsuleBodies[_1076].xyz - pass_TEXCOORD0;
            if (dot(_1091, _1091) > (capsuleBodies[_1076].w * capsuleBodies[_1076].w))
            {
                _1074 = _1073;
                int _1077 = _1076 + 1;
                _1073 = _1074;
                _1076 = _1077;
                continue;
            }
            int _1101 = int(capsuleParts[_1076].x);
            int _1104 = int(capsuleParts[_1076].y);
            float _1106;
            _1106 = _1073;
            float _1107;
            int _1109 = _1101;
            for (;;)
            {
                bool _1118;
                if (_1109 < (_1101 + _1104))
                {
                    _1118 = _1109 < 96;
                }
                else
                {
                    _1118 = false;
                }
                if (_1118)
                {
                    vec3 _1128 = ((capsuleFrom[_1109].xyz + capsuleTo[_1109].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1128, _1128) < (capsuleTo[_1109].w * capsuleTo[_1109].w))
                    {
                        vec3 _1137 = capsuleFrom[_1109].xyz - pass_TEXCOORD0;
                        vec3 _1138 = capsuleTo[_1109].xyz - pass_TEXCOORD0;
                        vec3 _1139 = _1138 - _1137;
                        float _1141 = max(dot(_1139, _1139), 9.9999999392252902907785028219223e-09);
                        float _1144 = (-dot(_1137, _1139)) / _1141;
                        vec3 _1147 = _1137 + (_1139 * clamp(_1144, 0.0, 1.0));
                        float _1149 = max(length(_1147), capsuleFrom[_1109].w);
                        float _1154 = inversesqrt(_1141);
                        vec3 _1155 = _1139 * _1154;
                        float _1157 = max(length(_1137), capsuleFrom[_1109].w);
                        float _1159 = max(length(_1138), capsuleFrom[_1109].w);
                        float _1185 = capsuleTo[_1109].w - ((0.5 * _1141) * _1154);
                        _1107 = _1106 + ((clamp((((dot(_942, _1137) / _1157) + (dot(_942, _1138) / _1159)) + ((2.0 * dot(_942, _1147)) / _1149)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1149) * _1149) / max(_1185 * _1185, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1109].w * capsuleFrom[_1109].w) / (_1149 * _1149)) + (((0.6366198062896728515625 * capsuleFrom[_1109].w) / max(length(_1137 + (_1139 * _1144)), capsuleFrom[_1109].w)) * abs((dot(_1138, _1155) / _1159) - (dot(_1137, _1155) / _1157)))));
                    }
                    else
                    {
                        _1107 = _1106;
                    }
                    _1106 = _1107;
                    _1109++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1074 = _1106;
            int _1077 = _1076 + 1;
            _1073 = _1074;
            _1076 = _1077;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1199 = (_887 * mix(surfaceRaise.y, 1.0, _749)) * exp(-_1073);
    vec3 _1249;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1208 = _1049 * _1049;
            _1249 = (((ambientCube[int(_1049.x < 0.0)] * _1208.x) + (ambientCube[(_1049.y < 0.0) ? 3 : 2] * _1208.y)) + (ambientCube[(_1049.z < 0.0) ? 5 : 4] * _1208.z)).xyz;
            break;
        }
        float _1237 = _1049.y;
        _1249 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1237, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _968, 0.0199999995529651641845703125 + _968, _1237)));
        break;
    } while(false);
    vec3 _1253 = (((_1043 * (1.0 + surfaceMoreSky)) * _958) + ((_1249 * _1042) * ((_965 * _1062.x) + vec3(_1062.y * clamp(50.0 * _965.y, 0.0, 1.0))))) * _1199;
    vec3 _1285;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1259 = -_942;
        _1285 = _1253 + ((((((ambientCube[int(_1259.x < 0.0)] * _976) + (ambientCube[(_1259.y < 0.0) ? 3 : 2] * _983)) + (ambientCube[(_1259.z < 0.0) ? 5 : 4] * _991)).xyz * surfaceGlow.w) * _958) * _1199);
    }
    else
    {
        _1285 = _1253;
    }
    vec3 _1777;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1300;
        int _1305;
        float _1531;
        do
        {
            _1300 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1301 = dFdx(_1300);
            vec3 _1302 = dFdy(_1300);
            vec3 _1303 = _1300 + _748;
            _1305 = shadowsEnabled;
            if (_1305 == 0)
            {
                _1531 = 0.0;
                break;
            }
            if (_321 <= 0.0)
            {
                _1531 = 1.0;
                break;
            }
            float _1312 = _1303.z;
            if (_1312 > 1.0)
            {
                _1531 = 0.0;
                break;
            }
            float _1319 = 1.0 - (32.0 * shadowTexel);
            vec2 _1323 = _1303.xy - vec2(0.5);
            vec2 _1328 = abs((_1323 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1332 = max(_1328.x, _1328.y) * 2.0;
            bool _1339;
            if (_1332 >= _1319)
            {
                _1339 = shadowCount > 1;
            }
            else
            {
                _1339 = false;
            }
            int _1340 = int(_1339);
            bool _1341 = false;
            bool _1342 = true;
            float _1358;
            if (!_1339)
            {
                _1358 = _1332;
            }
            else
            {
                vec2 _1353 = abs((_1323 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1358 = max(_1353.x, _1353.y) * 2.0;
            }
            if (_1358 >= _1319)
            {
                _1531 = 0.0;
                break;
            }
            float _1367 = _1301.x;
            float _1368 = _1302.y;
            float _1370 = _1301.y;
            float _1371 = _1302.x;
            float _1374 = _1301.z;
            float _1376 = _1302.z;
            vec3 _1406 = vec3(_1301.xy * shadowAreas[_1340].x, _1374);
            vec3 _1411 = vec3(_1302.xy * shadowAreas[_1340].x, _1376);
            int _1414 = 0;
            int _1415 = 0;
            float _1421 = shadowTexel * 0.75;
            float _1422 = _1312 - ((shadowTexelDepth / shadowAreas[_1340].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_321 * _321, 1.0)) / _321, ((length(vec2((_1374 * _1368) - (_1370 * _1376), (_1367 * _1376) - (_1374 * _1371))) / max(abs((_1367 * _1368) - (_1370 * _1371)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1428 = abs(_1406.xy) + abs(_1411.xy);
            float _1432 = max(max(_1428.x, _1428.y), 1.0000000116860974230803549289703e-07);
            float _1435 = min(1.0, (10.0 * shadowTexel) / _1432);
            float _1436 = 0.560000002384185791015625 * _1435;
            vec3 _1437 = _1406 * _1436;
            float _1438 = 0.189999997615814208984375 * _1435;
            vec3 _1439 = _1406 * _1438;
            vec3 _1440 = _1411 * _1436;
            vec3 _1441 = _1411 * _1438;
            float _1443 = shadowTexel * (-0.75);
            vec3 _1445 = (_1439 + _1440) + vec3(_1443, _1443, 0.0);
            vec2 _1449 = vec2(float(_1340 - 2 * (_1340 / 2)), 0.0) + vec3(((_1323 * shadowAreas[_1340].x) + vec2(0.5)) + shadowAreas[_1340].yz, _1422).xy;
            vec3 _1462 = (_1437 - _1441) + vec3(_1421, _1443, 0.0);
            vec3 _1476 = (_1441 - _1437) + vec3(_1443, _1421, 0.0);
            vec3 _1490 = (vec3(_1421, _1421, 0.0) - _1439) - _1440;
            float _1503 = 2.5 * shadowTexel;
            float _1514 = clamp(((((((textureLod(shadowMap, vec3((_1449 + _1445.xy) * shadowSpace, _1422 + min(_1445.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1449 + _1462.xy) * shadowSpace, _1422 + min(_1462.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1449 + _1476.xy) * shadowSpace, _1422 + min(_1476.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1449 + _1490.xy) * shadowSpace, _1422 + min(_1490.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1503 / clamp(1.5 * _1432, shadowTexel * 0.3125, _1503), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1515 = 2;
            int _1516 = 1;
            float _1530;
            if ((_1339 ? 2 : 1) < shadowCount)
            {
                _1530 = 1.0 - _1514;
            }
            else
            {
                _1530 = (1.0 - _1514) * clamp((_1319 - _1358) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1531 = _1530;
            break;
        } while(false);
        float _1532 = 1.0 - _1531;
        bool _1539;
        if (_1305 != 0)
        {
            _1539 = shadowCount == 0;
        }
        else
        {
            _1539 = true;
        }
        bool _1545;
        if (!_1539)
        {
            _1545 = _1300.z > 1.0;
        }
        else
        {
            _1545 = true;
        }
        bool _1570;
        if (!_1545)
        {
            int _1551 = shadowCount - 1;
            vec2 _1560 = abs(((_1300.xy - vec2(0.5)) * shadowAreas[_1551].x) + shadowAreas[_1551].yz);
            _1570 = (max(_1560.x, _1560.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1570 = true;
        }
        float _1694;
        if (_1570)
        {
            float _1576 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1578;
            _1578 = 1.0;
            float _1579;
            int _1581 = 0;
            for (;;)
            {
                bool _1591;
                if (_1581 < 16)
                {
                    _1591 = _1581 < capsuleCount;
                }
                else
                {
                    _1591 = false;
                }
                if (_1591)
                {
                    vec3 _1596 = capsuleBodies[_1581].xyz - pass_TEXCOORD0;
                    vec3 _1600 = _1596 - (_320 * clamp(dot(_1596, _320), 0.0, 10000.0));
                    if (dot(_1600, _1600) > (capsuleParts[_1581].z * capsuleParts[_1581].z))
                    {
                        _1579 = _1578;
                        int _1582 = _1581 + 1;
                        _1578 = _1579;
                        _1581 = _1582;
                        continue;
                    }
                    int _1610 = int(capsuleParts[_1581].x);
                    int _1613 = int(capsuleParts[_1581].y);
                    float _1615;
                    _1615 = _1578;
                    float _1616;
                    int _1618 = _1610;
                    for (;;)
                    {
                        bool _1627;
                        if (_1618 < (_1610 + _1613))
                        {
                            _1627 = _1618 < 96;
                        }
                        else
                        {
                            _1627 = false;
                        }
                        if (_1627)
                        {
                            float _1692;
                            do
                            {
                                vec3 _1635 = capsuleFrom[_1618].xyz - pass_TEXCOORD0;
                                vec3 _1639 = capsuleTo[_1618].xyz - capsuleFrom[_1618].xyz;
                                float _1641 = max(dot(_1639, _1639), 9.9999999392252902907785028219223e-09);
                                float _1642 = dot(_320, _1639);
                                float _1644 = dot(_1639, _1635);
                                float _1646 = _1641 - (_1642 * _1642);
                                vec3 _1651 = _1635 + (_1639 * clamp((-_1644) / _1641, 0.0, 1.0));
                                if (dot(_1651, _1651) < ((2.25 * capsuleFrom[_1618].w) * capsuleFrom[_1618].w))
                                {
                                    _1692 = 1.0;
                                    break;
                                }
                                float _1667;
                                if (_1646 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1667 = clamp(((dot(_320, _1635) * _1641) - (_1642 * _1644)) / _1646, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1667 = 0.0;
                                }
                                vec3 _1673 = _1635 + (_1639 * clamp(((_1642 * _1667) - _1644) / _1641, 0.0, 1.0));
                                float _1675 = clamp(dot(_320, _1673), 0.0, 10000.0);
                                float _1676 = max(_1675, capsuleFrom[_1618].w);
                                float _1680 = length(_1673 - (_320 * _1675)) / _1676;
                                float _1681 = capsuleFrom[_1618].w / _1676;
                                _1692 = 1.0 - clamp((min(_1680 + _1681, _1576) - max(_1680 - _1681, -_1576)) / (2.0 * _1576), 0.0, 1.0);
                                break;
                            } while(false);
                            _1616 = _1615 * _1692;
                            _1615 = _1616;
                            _1618++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1579 = _1615;
                    int _1582 = _1581 + 1;
                    _1578 = _1579;
                    _1581 = _1582;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1694 = _1532 * _1578;
        }
        else
        {
            _1694 = _1532;
        }
        float _1696 = dot(_942, _320);
        vec3 _1699 = normalize(_320 + _846);
        vec3 _1700 = cross(_942, _1699);
        float _1702 = clamp(dot(_320, _1699), 0.0, 1.0);
        float _1705 = clamp(dot(_942, _1699), 0.0, 1.0) * _969;
        float _1709 = _969 / (dot(_1700, _1700) + (_1705 * _1705));
        float _1773;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1773 = 1.0;
                break;
            }
            vec2 _1750 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1752 = abs(_1750 - vec2(0.5));
            _1773 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1750, 0.0).x, clamp((0.5 - max(_1752.x, _1752.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1777 = _1285 + ((((sunColor * clamp(_1696, 0.0, 1.0)) * (_958 + (_965 * min((_1709 * _1709) / (max(_1702 * _1702, 0.100000001490116119384765625) * ((_969 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _958) * (surfaceGlow.w * clamp(-_1696, 0.0, 1.0)))) * ((_1694 * _747) * _1773));
    }
    else
    {
        _1777 = _1285;
    }
    vec3 _1779;
    _1779 = _1777;
    vec3 _1780;
    int _1782 = 0;
    for (;;)
    {
        bool _1792;
        if (_1782 < 32)
        {
            _1792 = _1782 < lightCount;
        }
        else
        {
            _1792 = false;
        }
        if (_1792)
        {
            vec3 _1797 = lightPlace[_1782].xyz - pass_TEXCOORD0;
            float _1798 = dot(_1797, _1797);
            float _1801 = lightPlace[_1782].w * lightPlace[_1782].w;
            if (_1798 < _1801)
            {
                int _1813 = int(lightColor[_1782].w) & 3;
                vec3 _1826;
                if (_1813 >= 2)
                {
                    _1826 = _1797 + (lightSide[_1782].xyz * clamp((-dot(_1797, lightSide[_1782].xyz)) / max(dot(lightSide[_1782].xyz, lightSide[_1782].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1826 = _1797;
                }
                float _1827 = dot(_1826, _1826);
                vec3 _1830 = _1826 * inversesqrt(max(_1827, 9.9999999747524270787835121154785e-07));
                float _1831 = _1798 / _1801;
                float _1834 = clamp(1.0 - (_1831 * _1831), 0.0, 1.0);
                float _1840 = (_1834 * _1834) / max(_1827, max(lightAim[_1782].w * lightAim[_1782].w, 0.00999999977648258209228515625));
                float _1864;
                if (_1813 == 1)
                {
                    float _1852 = clamp((dot(-_1830, lightAim[_1782].xyz) - lightSide[_1782].x) * lightSide[_1782].y, 0.0, 1.0);
                    _1864 = _1840 * (_1852 * _1852);
                }
                else
                {
                    float _1863;
                    if (_1813 == 2)
                    {
                        _1863 = _1840 * clamp(-dot(_1830, lightAim[_1782].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1863 = _1840;
                    }
                    _1864 = _1863;
                }
                bvec3 _1873 = bvec3((int(lightColor[_1782].w) & 64) != 0);
                vec3 _1878 = normalize(_1830 + _846);
                vec3 _1879 = cross(_942, _1878);
                float _1881 = clamp(dot(_1830, _1878), 0.0, 1.0);
                float _1884 = clamp(dot(_942, _1878), 0.0, 1.0) * _969;
                float _1888 = _969 / (dot(_1879, _1879) + (_1884 * _1884));
                vec3 _1900 = (min(lightColor[_1782].xyz * _1864, vec3(1000.0)) * clamp(dot(_942, _1830), 0.0, 1.0)) * (vec3(_1873.x ? vec3(0.0).x : _958.x, _1873.y ? vec3(0.0).y : _958.y, _1873.z ? vec3(0.0).z : _958.z) + (_965 * min((_1888 * _1888) / (max(_1881 * _1881, 0.100000001490116119384765625) * ((_969 * 4.0) + 2.0)), 64.0)));
                bool _1906;
                if (lightColor[_1782].w >= 128.0)
                {
                    _1906 = any(greaterThan(_1900, vec3(0.0)));
                }
                else
                {
                    _1906 = false;
                }
                vec3 _2035;
                if (_1906)
                {
                    float _1910 = max(length(_1797), 0.001000000047497451305389404296875);
                    vec3 _1912 = _1797 / vec3(_1910);
                    float _1917 = max(max(lightAim[_1782].w, 0.0199999995529651641845703125) / _1910, 0.00200000009499490261077880859375);
                    float _1919;
                    _1919 = 1.0;
                    float _1920;
                    int _1922 = 0;
                    for (;;)
                    {
                        bool _1932;
                        if (_1922 < 16)
                        {
                            _1932 = _1922 < capsuleCount;
                        }
                        else
                        {
                            _1932 = false;
                        }
                        if (_1932)
                        {
                            vec3 _1937 = capsuleBodies[_1922].xyz - pass_TEXCOORD0;
                            vec3 _1941 = _1937 - (_1912 * clamp(dot(_1937, _1912), 0.0, _1910));
                            if (dot(_1941, _1941) > (capsuleParts[_1922].z * capsuleParts[_1922].z))
                            {
                                _1920 = _1919;
                                int _1923 = _1922 + 1;
                                _1919 = _1920;
                                _1922 = _1923;
                                continue;
                            }
                            int _1951 = int(capsuleParts[_1922].x);
                            int _1954 = int(capsuleParts[_1922].y);
                            float _1956;
                            _1956 = _1919;
                            float _1957;
                            int _1959 = _1951;
                            for (;;)
                            {
                                bool _1968;
                                if (_1959 < (_1951 + _1954))
                                {
                                    _1968 = _1959 < 96;
                                }
                                else
                                {
                                    _1968 = false;
                                }
                                if (_1968)
                                {
                                    float _2033;
                                    do
                                    {
                                        vec3 _1976 = capsuleFrom[_1959].xyz - pass_TEXCOORD0;
                                        vec3 _1980 = capsuleTo[_1959].xyz - capsuleFrom[_1959].xyz;
                                        float _1982 = max(dot(_1980, _1980), 9.9999999392252902907785028219223e-09);
                                        float _1983 = dot(_1912, _1980);
                                        float _1985 = dot(_1980, _1976);
                                        float _1987 = _1982 - (_1983 * _1983);
                                        vec3 _1992 = _1976 + (_1980 * clamp((-_1985) / _1982, 0.0, 1.0));
                                        if (dot(_1992, _1992) < ((2.25 * capsuleFrom[_1959].w) * capsuleFrom[_1959].w))
                                        {
                                            _2033 = 1.0;
                                            break;
                                        }
                                        float _2008;
                                        if (_1987 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2008 = clamp(((dot(_1912, _1976) * _1982) - (_1983 * _1985)) / _1987, 0.0, _1910);
                                        }
                                        else
                                        {
                                            _2008 = 0.0;
                                        }
                                        vec3 _2014 = _1976 + (_1980 * clamp(((_1983 * _2008) - _1985) / _1982, 0.0, 1.0));
                                        float _2016 = clamp(dot(_1912, _2014), 0.0, _1910);
                                        float _2017 = max(_2016, capsuleFrom[_1959].w);
                                        float _2021 = length(_2014 - (_1912 * _2016)) / _2017;
                                        float _2022 = capsuleFrom[_1959].w / _2017;
                                        _2033 = 1.0 - clamp((min(_2021 + _2022, _1917) - max(_2021 - _2022, -_1917)) / (2.0 * _1917), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1957 = _1956 * _2033;
                                    _1956 = _1957;
                                    _1959++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1920 = _1956;
                            int _1923 = _1922 + 1;
                            _1919 = _1920;
                            _1922 = _1923;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2035 = _1900 * _1919;
                }
                else
                {
                    _2035 = _1900;
                }
                _1780 = _1779 + _2035;
            }
            else
            {
                _1780 = _1779;
            }
            _1779 = _1780;
            _1782++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2055;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2048 = textureLod(texture5, _806, _313).xyz;
        _2055 = surfaceGlow.xyz * (_2048 * ((_2048 * ((_2048 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2055 = surfaceGlow.xyz;
    }
    vec3 _2059 = (_1779 + _2055) * exposure;
    vec3 _2134;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2134 = _2059;
            break;
        }
        vec3 _2069 = pass_TEXCOORD0 - viewPos;
        float _2071 = max(length(_2069), 0.001000000047497451305389404296875);
        float _2073 = dot(_2069, _319) / _2071;
        float _2076 = airAhead * airAhead;
        float _2082 = inversesqrt(max((1.0 + _2076) - ((2.0 * airAhead) * _2073), 9.9999997473787516355514526367188e-05));
        float _2111 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2114 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2115 = _2114 - _2111;
        float _2129;
        if (abs(_2115) > 0.001000000047497451305389404296875)
        {
            _2129 = (exp(-_2111) - exp(-_2114)) / _2115;
        }
        else
        {
            _2129 = exp(-_2111);
        }
        _2134 = mix(((airEven * (1.0 + (_2073 * _2073))) + (airForward * ((((1.0 - _2076) * _2082) * _2082) * _2082))) + airAround, _2059, exp((-airHides) * (_2071 * _2129)));
        break;
    } while(false);
    vec3 _2172;
    if (isUnbounded != 0)
    {
        _2172 = _2134;
    }
    else
    {
        vec3 _2171;
        do
        {
            float _2147 = max(_2134.x, max(_2134.y, _2134.z));
            if (_2147 < 0.7599999904632568359375)
            {
                _2171 = _2134;
                break;
            }
            float _2153 = 1.0 - (0.0576000027358531951904296875 / (_2147 + (-0.519999980926513671875)));
            _2171 = mix(mix(vec3(_2153), (_2134 * _2153) / vec3(_2147), vec3(1.0 / ((0.1500000059604644775390625 * (_2147 - _2153)) + 1.0))), mix(_2134, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2134, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2134)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2172 = _2171;
    }
    bool _2177;
    vec3 _2195;
    do
    {
        _2177 = mistAhead.w <= 0.0;
        if (_2177)
        {
            _2195 = viewPos;
            break;
        }
        vec3 _2182 = pass_TEXCOORD0 - mistEye;
        _2195 = mistEye + (_2182 * min(1.0 / max(dot(_2182, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2267;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2267 = _2172;
            break;
        }
        vec3 _2203 = pass_TEXCOORD0 - _2195;
        float _2208 = sqrt(dot(_2203, _2203) * dot(_319.xz, _319.xz));
        float _2217;
        if (_2208 > 9.9999997473787516355514526367188e-05)
        {
            _2217 = clamp(dot(_2203.xz, _319.xz) / _2208, 0.0, 1.0);
        }
        else
        {
            _2217 = 0.0;
        }
        float _2244 = max((_2195.y - fogFloor) * fogThinning, -4.0);
        float _2247 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2248 = _2247 - _2244;
        float _2262;
        if (abs(_2248) > 0.001000000047497451305389404296875)
        {
            _2262 = (exp(-_2244) - exp(-_2247)) / _2248;
        }
        else
        {
            _2262 = exp(-_2244);
        }
        _2267 = mix(mix(fogColor, fogSunColor, vec3(_2217)) + (fogGlow * pow(clamp(dot(normalize(_2203), _319), 0.0, 1.0), 12.0)), _2172, vec3(exp(((-fogThickness) * length(_2203)) * _2262)));
        break;
    } while(false);
    vec3 _2401;
    do
    {
        if (_2177)
        {
            _2401 = _2267;
            break;
        }
        vec3 _2274 = pass_TEXCOORD0 - mistEye;
        float _2278 = dot(_2274, mistAhead.xyz);
        vec2 _2292 = vec2(0.5) + ((vec2(dot(_2274, mistAcross.xyz), dot(_2274, mistUpward.xyz)) * 0.5) / vec2(max(_2278, 9.9999997473787516355514526367188e-05)));
        float _2300 = sqrt(clamp(_2278 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2303 = floor(_2300 + (-0.5));
        float _2304 = (_2300 - 1.0) - _2303;
        float _2305 = _2303 - 1.0;
        vec4 _2330;
        do
        {
            if (_2305 < 0.0)
            {
                _2330 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2320 = mistTile.xy * 0.5;
            _2330 = textureLod(mistMap, (vec2(_2305 - mistTile.z * trunc(_2305 / mistTile.z), floor(_2305 / mistTile.z)) + clamp(_2292, _2320, vec2(1.0) - _2320)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2331 = 0.5 - _2304;
        float _2337 = min(_2303 + 1.0, mistUpward.w - 1.0);
        vec4 _2362;
        do
        {
            if (_2337 < 0.0)
            {
                _2362 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2352 = mistTile.xy * 0.5;
            _2362 = textureLod(mistMap, (vec2(_2337 - mistTile.z * trunc(_2337 / mistTile.z), floor(_2337 / mistTile.z)) + clamp(_2292, _2352, vec2(1.0) - _2352)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2363 = 0.5 + _2304;
        vec4 _2391;
        do
        {
            if (_2303 < 0.0)
            {
                _2391 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2381 = mistTile.xy * 0.5;
            _2391 = textureLod(mistMap, (vec2(_2303 - mistTile.z * trunc(_2303 / mistTile.z), floor(_2303 / mistTile.z)) + clamp(_2292, _2381, vec2(1.0) - _2381)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2396 = ((_2330 * ((0.5 * _2331) * _2331)) + (_2391 * (0.75 - (_2304 * _2304)))) + (_2362 * ((0.5 * _2363) * _2363));
        _2401 = (_2267 * _2396.w) + _2396.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2401, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _835.w);
    gl_FragDepth = _750;
}
