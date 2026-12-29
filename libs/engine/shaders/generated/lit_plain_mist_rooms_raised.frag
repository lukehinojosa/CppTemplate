// Made from lit_plain_mist_rooms_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. 182439c1c0a145f1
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

vec3 _260;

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
    float _891 = _887 * mix(surfaceRaise.y, 1.0, _749);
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
    vec3 _1270;
    do
    {
        vec3 _1217;
        bool _1218;
        int _1076 = 0;
        for (;;)
        {
            bool _1087;
            if (_1076 < 4)
            {
                _1087 = _1076 < roomCount;
            }
            else
            {
                _1087 = false;
            }
            if (_1087)
            {
                bool _1103;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1076].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1103 = all(lessThan(pass_TEXCOORD0, roomHigh[_1076].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1103 = false;
                }
                if (_1103)
                {
                    float _1110 = _1049.x;
                    float _1117;
                    if (_1110 < 0.0)
                    {
                        _1117 = min(_1110, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1117 = max(_1110, 9.9999997473787516355514526367188e-06);
                    }
                    float _1118 = _1049.y;
                    float _1125;
                    if (_1118 < 0.0)
                    {
                        _1125 = min(_1118, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1125 = max(_1118, 9.9999997473787516355514526367188e-06);
                    }
                    float _1126 = _1049.z;
                    float _1133;
                    if (_1126 < 0.0)
                    {
                        _1133 = min(_1126, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1133 = max(_1126, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1134 = vec3(_1117, _1125, _1133);
                    vec3 _1142 = max((roomLow[_1076].xyz - pass_TEXCOORD0) / _1134, (roomHigh[_1076].xyz - pass_TEXCOORD0) / _1134);
                    vec3 _1155 = normalize((pass_TEXCOORD0 + (_1134 * max(min(_1142.x, min(_1142.y, _1142.z)), 0.0))) - roomPlace[_1076].xyz);
                    float _1159 = exp2(-floor((clamp((_956 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1165 = reflectionSize * _1159;
                    vec3 _1175 = _1155 / vec3((abs(_1155.x) + abs(_1155.y)) + abs(_1155.z));
                    vec2 _1193;
                    if (_1175.y >= 0.0)
                    {
                        _1193 = _1175.xz;
                    }
                    else
                    {
                        _1193 = (vec2(1.0) - abs(_1175.zx)) * vec2((_1175.x < 0.0) ? (-1.0) : 1.0, (_1175.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1217 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1159), float(_1076)) + ((((((_1193 * 0.5) + vec2(0.5)) * (_1165 - 2.0)) + vec2(1.0)) / vec2(_1165)) * _1159)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1042, clamp(_956 * 2.0, 0.0, 1.0));
                    _1218 = true;
                    break;
                }
                _1076++;
                continue;
            }
            else
            {
                _1217 = _260;
                _1218 = false;
                break;
            }
        }
        if (_1218)
        {
            _1270 = _1217;
            break;
        }
        vec3 _1268;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1227 = _1049 * _1049;
                _1268 = (((ambientCube[int(_1049.x < 0.0)] * _1227.x) + (ambientCube[(_1049.y < 0.0) ? 3 : 2] * _1227.y)) + (ambientCube[(_1049.z < 0.0) ? 5 : 4] * _1227.z)).xyz;
                break;
            }
            float _1256 = _1049.y;
            _1268 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1256, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _968, 0.0199999995529651641845703125 + _968, _1256)));
            break;
        } while(false);
        _1270 = _1268 * _1042;
        break;
    } while(false);
    vec3 _1273 = (((_1043 * (1.0 + surfaceMoreSky)) * _958) + (_1270 * ((_965 * _1062.x) + vec3(_1062.y * clamp(50.0 * _965.y, 0.0, 1.0))))) * _891;
    vec3 _1305;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1279 = -_942;
        _1305 = _1273 + ((((((ambientCube[int(_1279.x < 0.0)] * _976) + (ambientCube[(_1279.y < 0.0) ? 3 : 2] * _983)) + (ambientCube[(_1279.z < 0.0) ? 5 : 4] * _991)).xyz * surfaceGlow.w) * _958) * _891);
    }
    else
    {
        _1305 = _1273;
    }
    vec3 _1635;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1551;
        do
        {
            vec3 _1320 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1321 = dFdx(_1320);
            vec3 _1322 = dFdy(_1320);
            vec3 _1323 = _1320 + _748;
            if (shadowsEnabled == 0)
            {
                _1551 = 0.0;
                break;
            }
            if (_321 <= 0.0)
            {
                _1551 = 1.0;
                break;
            }
            float _1332 = _1323.z;
            if (_1332 > 1.0)
            {
                _1551 = 0.0;
                break;
            }
            float _1339 = 1.0 - (32.0 * shadowTexel);
            vec2 _1343 = _1323.xy - vec2(0.5);
            vec2 _1348 = abs((_1343 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1352 = max(_1348.x, _1348.y) * 2.0;
            bool _1359;
            if (_1352 >= _1339)
            {
                _1359 = shadowCount > 1;
            }
            else
            {
                _1359 = false;
            }
            int _1360 = int(_1359);
            bool _1361 = false;
            bool _1362 = true;
            float _1378;
            if (!_1359)
            {
                _1378 = _1352;
            }
            else
            {
                vec2 _1373 = abs((_1343 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1378 = max(_1373.x, _1373.y) * 2.0;
            }
            if (_1378 >= _1339)
            {
                _1551 = 0.0;
                break;
            }
            float _1387 = _1321.x;
            float _1388 = _1322.y;
            float _1390 = _1321.y;
            float _1391 = _1322.x;
            float _1394 = _1321.z;
            float _1396 = _1322.z;
            vec3 _1426 = vec3(_1321.xy * shadowAreas[_1360].x, _1394);
            vec3 _1431 = vec3(_1322.xy * shadowAreas[_1360].x, _1396);
            int _1434 = 0;
            int _1435 = 0;
            float _1441 = shadowTexel * 0.75;
            float _1442 = _1332 - ((shadowTexelDepth / shadowAreas[_1360].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_321 * _321, 1.0)) / _321, ((length(vec2((_1394 * _1388) - (_1390 * _1396), (_1387 * _1396) - (_1394 * _1391))) / max(abs((_1387 * _1388) - (_1390 * _1391)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1448 = abs(_1426.xy) + abs(_1431.xy);
            float _1452 = max(max(_1448.x, _1448.y), 1.0000000116860974230803549289703e-07);
            float _1455 = min(1.0, (10.0 * shadowTexel) / _1452);
            float _1456 = 0.560000002384185791015625 * _1455;
            vec3 _1457 = _1426 * _1456;
            float _1458 = 0.189999997615814208984375 * _1455;
            vec3 _1459 = _1426 * _1458;
            vec3 _1460 = _1431 * _1456;
            vec3 _1461 = _1431 * _1458;
            float _1463 = shadowTexel * (-0.75);
            vec3 _1465 = (_1459 + _1460) + vec3(_1463, _1463, 0.0);
            vec2 _1469 = vec2(float(_1360 - 2 * (_1360 / 2)), 0.0) + vec3(((_1343 * shadowAreas[_1360].x) + vec2(0.5)) + shadowAreas[_1360].yz, _1442).xy;
            vec3 _1482 = (_1457 - _1461) + vec3(_1441, _1463, 0.0);
            vec3 _1496 = (_1461 - _1457) + vec3(_1463, _1441, 0.0);
            vec3 _1510 = (vec3(_1441, _1441, 0.0) - _1459) - _1460;
            float _1523 = 2.5 * shadowTexel;
            float _1534 = clamp(((((((textureLod(shadowMap, vec3((_1469 + _1465.xy) * shadowSpace, _1442 + min(_1465.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1469 + _1482.xy) * shadowSpace, _1442 + min(_1482.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1469 + _1496.xy) * shadowSpace, _1442 + min(_1496.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1469 + _1510.xy) * shadowSpace, _1442 + min(_1510.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1523 / clamp(1.5 * _1452, shadowTexel * 0.3125, _1523), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1535 = 2;
            int _1536 = 1;
            float _1550;
            if ((_1359 ? 2 : 1) < shadowCount)
            {
                _1550 = 1.0 - _1534;
            }
            else
            {
                _1550 = (1.0 - _1534) * clamp((_1339 - _1378) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1551 = _1550;
            break;
        } while(false);
        float _1554 = dot(_942, _320);
        vec3 _1557 = normalize(_320 + _846);
        vec3 _1558 = cross(_942, _1557);
        float _1560 = clamp(dot(_320, _1557), 0.0, 1.0);
        float _1563 = clamp(dot(_942, _1557), 0.0, 1.0) * _969;
        float _1567 = _969 / (dot(_1558, _1558) + (_1563 * _1563));
        float _1631;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1631 = 1.0;
                break;
            }
            vec2 _1608 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1610 = abs(_1608 - vec2(0.5));
            _1631 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1608, 0.0).x, clamp((0.5 - max(_1610.x, _1610.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1635 = _1305 + ((((sunColor * clamp(_1554, 0.0, 1.0)) * (_958 + (_965 * min((_1567 * _1567) / (max(_1560 * _1560, 0.100000001490116119384765625) * ((_969 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _958) * (surfaceGlow.w * clamp(-_1554, 0.0, 1.0)))) * (((1.0 - _1551) * _747) * _1631));
    }
    else
    {
        _1635 = _1305;
    }
    vec3 _1637;
    _1637 = _1635;
    vec3 _1638;
    int _1640 = 0;
    for (;;)
    {
        bool _1650;
        if (_1640 < 32)
        {
            _1650 = _1640 < lightCount;
        }
        else
        {
            _1650 = false;
        }
        if (_1650)
        {
            vec3 _1655 = lightPlace[_1640].xyz - pass_TEXCOORD0;
            float _1656 = dot(_1655, _1655);
            float _1659 = lightPlace[_1640].w * lightPlace[_1640].w;
            if (_1656 < _1659)
            {
                int _1671 = int(lightColor[_1640].w) & 3;
                vec3 _1684;
                if (_1671 >= 2)
                {
                    _1684 = _1655 + (lightSide[_1640].xyz * clamp((-dot(_1655, lightSide[_1640].xyz)) / max(dot(lightSide[_1640].xyz, lightSide[_1640].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1684 = _1655;
                }
                float _1685 = dot(_1684, _1684);
                vec3 _1688 = _1684 * inversesqrt(max(_1685, 9.9999999747524270787835121154785e-07));
                float _1689 = _1656 / _1659;
                float _1692 = clamp(1.0 - (_1689 * _1689), 0.0, 1.0);
                float _1698 = (_1692 * _1692) / max(_1685, max(lightAim[_1640].w * lightAim[_1640].w, 0.00999999977648258209228515625));
                float _1722;
                if (_1671 == 1)
                {
                    float _1710 = clamp((dot(-_1688, lightAim[_1640].xyz) - lightSide[_1640].x) * lightSide[_1640].y, 0.0, 1.0);
                    _1722 = _1698 * (_1710 * _1710);
                }
                else
                {
                    float _1721;
                    if (_1671 == 2)
                    {
                        _1721 = _1698 * clamp(-dot(_1688, lightAim[_1640].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1721 = _1698;
                    }
                    _1722 = _1721;
                }
                bvec3 _1731 = bvec3((int(lightColor[_1640].w) & 64) != 0);
                vec3 _1736 = normalize(_1688 + _846);
                vec3 _1737 = cross(_942, _1736);
                float _1739 = clamp(dot(_1688, _1736), 0.0, 1.0);
                float _1742 = clamp(dot(_942, _1736), 0.0, 1.0) * _969;
                float _1746 = _969 / (dot(_1737, _1737) + (_1742 * _1742));
                _1638 = _1637 + ((min(lightColor[_1640].xyz * _1722, vec3(1000.0)) * clamp(dot(_942, _1688), 0.0, 1.0)) * (vec3(_1731.x ? vec3(0.0).x : _958.x, _1731.y ? vec3(0.0).y : _958.y, _1731.z ? vec3(0.0).z : _958.z) + (_965 * min((_1746 * _1746) / (max(_1739 * _1739, 0.100000001490116119384765625) * ((_969 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1638 = _1637;
            }
            _1637 = _1638;
            _1640++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1778;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1771 = textureLod(texture5, _806, _313).xyz;
        _1778 = surfaceGlow.xyz * (_1771 * ((_1771 * ((_1771 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1778 = surfaceGlow.xyz;
    }
    vec3 _1782 = (_1637 + _1778) * exposure;
    vec3 _1857;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1857 = _1782;
            break;
        }
        vec3 _1792 = pass_TEXCOORD0 - viewPos;
        float _1794 = max(length(_1792), 0.001000000047497451305389404296875);
        float _1796 = dot(_1792, _319) / _1794;
        float _1799 = airAhead * airAhead;
        float _1805 = inversesqrt(max((1.0 + _1799) - ((2.0 * airAhead) * _1796), 9.9999997473787516355514526367188e-05));
        float _1834 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1837 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1838 = _1837 - _1834;
        float _1852;
        if (abs(_1838) > 0.001000000047497451305389404296875)
        {
            _1852 = (exp(-_1834) - exp(-_1837)) / _1838;
        }
        else
        {
            _1852 = exp(-_1834);
        }
        _1857 = mix(((airEven * (1.0 + (_1796 * _1796))) + (airForward * ((((1.0 - _1799) * _1805) * _1805) * _1805))) + airAround, _1782, exp((-airHides) * (_1794 * _1852)));
        break;
    } while(false);
    vec3 _1895;
    if (isUnbounded != 0)
    {
        _1895 = _1857;
    }
    else
    {
        vec3 _1894;
        do
        {
            float _1870 = max(_1857.x, max(_1857.y, _1857.z));
            if (_1870 < 0.7599999904632568359375)
            {
                _1894 = _1857;
                break;
            }
            float _1876 = 1.0 - (0.0576000027358531951904296875 / (_1870 + (-0.519999980926513671875)));
            _1894 = mix(mix(vec3(_1876), (_1857 * _1876) / vec3(_1870), vec3(1.0 / ((0.1500000059604644775390625 * (_1870 - _1876)) + 1.0))), mix(_1857, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1857, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1857)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1895 = _1894;
    }
    bool _1900;
    vec3 _1918;
    do
    {
        _1900 = mistAhead.w <= 0.0;
        if (_1900)
        {
            _1918 = viewPos;
            break;
        }
        vec3 _1905 = pass_TEXCOORD0 - mistEye;
        _1918 = mistEye + (_1905 * min(1.0 / max(dot(_1905, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1990;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1990 = _1895;
            break;
        }
        vec3 _1926 = pass_TEXCOORD0 - _1918;
        float _1931 = sqrt(dot(_1926, _1926) * dot(_319.xz, _319.xz));
        float _1940;
        if (_1931 > 9.9999997473787516355514526367188e-05)
        {
            _1940 = clamp(dot(_1926.xz, _319.xz) / _1931, 0.0, 1.0);
        }
        else
        {
            _1940 = 0.0;
        }
        float _1967 = max((_1918.y - fogFloor) * fogThinning, -4.0);
        float _1970 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1971 = _1970 - _1967;
        float _1985;
        if (abs(_1971) > 0.001000000047497451305389404296875)
        {
            _1985 = (exp(-_1967) - exp(-_1970)) / _1971;
        }
        else
        {
            _1985 = exp(-_1967);
        }
        _1990 = mix(mix(fogColor, fogSunColor, vec3(_1940)) + (fogGlow * pow(clamp(dot(normalize(_1926), _319), 0.0, 1.0), 12.0)), _1895, vec3(exp(((-fogThickness) * length(_1926)) * _1985)));
        break;
    } while(false);
    vec3 _2124;
    do
    {
        if (_1900)
        {
            _2124 = _1990;
            break;
        }
        vec3 _1997 = pass_TEXCOORD0 - mistEye;
        float _2001 = dot(_1997, mistAhead.xyz);
        vec2 _2015 = vec2(0.5) + ((vec2(dot(_1997, mistAcross.xyz), dot(_1997, mistUpward.xyz)) * 0.5) / vec2(max(_2001, 9.9999997473787516355514526367188e-05)));
        float _2023 = sqrt(clamp(_2001 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2026 = floor(_2023 + (-0.5));
        float _2027 = (_2023 - 1.0) - _2026;
        float _2028 = _2026 - 1.0;
        vec4 _2053;
        do
        {
            if (_2028 < 0.0)
            {
                _2053 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2043 = mistTile.xy * 0.5;
            _2053 = textureLod(mistMap, (vec2(_2028 - mistTile.z * trunc(_2028 / mistTile.z), floor(_2028 / mistTile.z)) + clamp(_2015, _2043, vec2(1.0) - _2043)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2054 = 0.5 - _2027;
        float _2060 = min(_2026 + 1.0, mistUpward.w - 1.0);
        vec4 _2085;
        do
        {
            if (_2060 < 0.0)
            {
                _2085 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2075 = mistTile.xy * 0.5;
            _2085 = textureLod(mistMap, (vec2(_2060 - mistTile.z * trunc(_2060 / mistTile.z), floor(_2060 / mistTile.z)) + clamp(_2015, _2075, vec2(1.0) - _2075)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2086 = 0.5 + _2027;
        vec4 _2114;
        do
        {
            if (_2026 < 0.0)
            {
                _2114 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2104 = mistTile.xy * 0.5;
            _2114 = textureLod(mistMap, (vec2(_2026 - mistTile.z * trunc(_2026 / mistTile.z), floor(_2026 / mistTile.z)) + clamp(_2015, _2104, vec2(1.0) - _2104)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2119 = ((_2053 * ((0.5 * _2054) * _2054)) + (_2114 * (0.75 - (_2027 * _2027)))) + (_2085 * ((0.5 * _2086) * _2086));
        _2124 = (_1990 * _2119.w) + _2119.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2124, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _835.w);
    gl_FragDepth = _750;
}
