// Made from lit_plain_mist_rooms_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. 489ab5cd1014a3d2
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

vec3 _259;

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
    vec3 _315;
    vec3 _318;
    vec3 _319;
    float _320;
    vec2 _278 = dFdx(pass_TEXCOORD1);
    vec2 _279 = dFdy(pass_TEXCOORD1);
    float _282 = _278.x;
    float _283 = _279.y;
    float _285 = _278.y;
    float _286 = _279.x;
    float _291 = max(sqrt(abs((_282 * _283) - (_285 * _286))), 9.9999999392252902907785028219223e-09);
    float _296 = max(log2(_291 * surfaceRaise.w), 0.0);
    vec2 _303 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_291 * 1.5)))));
    float _308 = fract(52.98291778564453125 * fract(dot(_303 - vec2(4096.0) * trunc(_303 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _312 = floor(max(_296 - 0.5, 0.0) + _308);
    float _746;
    vec3 _747;
    float _748;
    float _749;
    vec2 _750;
    do
    {
        _315 = normalize(pass_TEXCOORD3);
        float _316 = length(pass_TEXCOORD6);
        _318 = sunDirection;
        _319 = normalize(_318);
        _320 = dot(_319, _315);
        float _326 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _316);
        vec3 _328 = pass_TEXCOORD6 / vec3(_316);
        float _329 = dot(_328, _315);
        float _330 = max(_329, 0.119999997317790985107421875);
        float _335 = _326 * mix(1.0, 0.4000000059604644775390625, smoothstep(3.0, 12.0, _316 / sqrt(_330)));
        float _406;
        SPIRV_CROSS_BRANCH
        if (_335 < 1.0)
        {
            vec2 _395;
            do
            {
                if (surfaceDetail.y <= 1.0)
                {
                    _395 = pass_TEXCOORD1;
                    break;
                }
                vec2 _348 = floor(pass_TEXCOORD1);
                vec4 _354 = vec4(_348, _348 + vec2(1.0));
                uvec4 _360 = uvec4(_354 - (floor(_354 / vec4(surfaceDetail.y)) * surfaceDetail.y));
                uvec4 _365 = (_360.xzxz * uvec4(2654435761u)) + (_360.yyww * uvec4(2246822519u));
                uvec4 _368 = (_365 ^ (_365 >> uvec4(15u))) * uvec4(739982445u);
                uint _384 = (2u * ((((_368.x >> 31u) + ((_368.y >> 31u) << 1u)) + ((_368.z >> 31u) << 2u)) + ((_368.w >> 31u) << 3u))) & 31u;
                _395 = ((vec2(float((825968358u >> _384) & 3u), float((259139418u >> _384) & 3u)) + pass_TEXCOORD1) - _348) * 0.25;
                break;
            } while(false);
            _406 = textureLod(texture2, _395, _312).w / max(textureLod(texture2, pass_TEXCOORD1, 20.0).w, 0.0500000007450580596923828125);
        }
        else
        {
            _406 = 1.0;
        }
        float _410 = clamp(1.0 + (1.5 * (_406 - 1.0)), 0.300000011920928955078125, 1.7000000476837158203125);
        float _411 = 1.39999997615814208984375 * _410;
        float _414 = (1.39999997615814208984375 * mix(0.75, 1.10000002384185791015625, clamp(_320, 0.0, 1.0))) * _410;
        if (_326 <= 0.0)
        {
            _746 = _414;
            _747 = vec3(0.0);
            _748 = _411;
            _749 = gl_FragCoord.z;
            _750 = pass_TEXCOORD1;
            break;
        }
        vec3 _418 = dFdx(pass_TEXCOORD0);
        vec3 _419 = dFdy(pass_TEXCOORD0);
        float _422 = surfaceRaise.x * _326;
        vec3 _426 = (_328 - (_315 * _329)) * (_422 / _330);
        float _427 = dot(_418, _418);
        float _428 = dot(_418, _419);
        float _429 = dot(_419, _419);
        float _433 = max((_427 * _429) - (_428 * _428), 1.0000000031710768509710513471353e-30);
        float _434 = dot(_426, _418);
        float _436 = dot(_426, _419);
        vec2 _446 = (_278 * (((_429 * _434) - (_428 * _436)) / _433)) + (_279 * (((_427 * _436) - (_428 * _434)) / _433));
        vec2 _453 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _458 = dot(_453, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _463 = dot(vec2(-_453.y, _453.x), pass_TEXCOORD0.xz);
        vec3 _485 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _458) + (0.100000001490116119384765625 * _463))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _458) - (0.23000000417232513427734375 * _463)) + 1.7000000476837158203125)))));
        vec3 _488 = _485 - (_315 * dot(_485, _315));
        float _489 = dot(_488, _418);
        float _491 = dot(_488, _419);
        vec2 _502 = ((_278 * (((_429 * _489) - (_428 * _491)) / _433)) + (_279 * (((_427 * _491) - (_428 * _489)) / _433))) * _326;
        float _519 = floor(max((0.5 * (max(log2(max(min(length(_278), length(_279)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _296)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _308);
        int _526 = int(max(surfaceBend.w * clamp(2.0 / _316, 0.0, 1.0), 3.0));
        float _531 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _315)) / max(_422, 9.9999997473787516355514526367188e-06), 1.0);
        float _532 = length(_446);
        float _538 = 24.0 / max((_532 + (2.0 * length(_502))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _542 = ((_532 * surfaceDetail.w) / exp2(_519)) * 1.39999997615814208984375;
        float _547 = 0.5 * float((_526 - 1) * (_526 + 2));
        float _552;
        _552 = _531;
        float _550;
        float _554;
        int _556;
        float _558;
        float _615;
        float _616;
        float _617;
        float _549 = _547;
        float _553 = _531;
        int _555 = 0;
        float _557 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_555 < _526)
            {
                vec4 _574 = textureLod(texture1, ((pass_TEXCOORD1 + (_446 * _553)) - ((_502 * _553) * _553)) / vec2(surfaceDetail.y), _519);
                _558 = clamp(sqrt((_552 - _553) * _542) - 1.0, 0.0, 1.0);
                if ((_574.w + ((_574.w * (1.0 - _574.w)) * _558)) >= _553)
                {
                    _615 = _558;
                    _616 = _574.w;
                    _617 = _553;
                    break;
                }
                vec3 _592 = min(max(vec3(_553) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _574.xyz * _538);
                _556 = _555 + 1;
                float _611;
                if (_556 < _526)
                {
                    _611 = max(_553 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_555 + 2) * (0.5 + _308)) / _549, 1.0);
                }
                else
                {
                    _611 = _553;
                }
                _554 = _553 - max(max(_592.x, max(_592.y, _592.z)), _611);
                _550 = _549 - float(_555 + 2);
                _549 = _550;
                _552 = _553;
                _553 = _554;
                _555 = _556;
                _557 = _558;
                continue;
            }
            else
            {
                _615 = _557;
                _616 = 0.0;
                _617 = 0.0;
                break;
            }
        }
        float _622;
        float _624;
        _622 = _616;
        _624 = _617;
        float _619 = _552;
        int _626 = 0;
        SPIRV_CROSS_LOOP
        for (; _626 < 2; )
        {
            float _630 = _619 + _624;
            float _631 = 0.5 * _630;
            vec4 _644 = textureLod(texture1, ((pass_TEXCOORD1 + (_446 * _631)) - ((_502 * _631) * _631)) / vec2(surfaceDetail.y), _519);
            float _645 = _644.w;
            bool _650 = (_645 + ((_645 * (1.0 - _645)) * _615)) >= _631;
            _619 = _650 ? _619 : _631;
            _622 = _650 ? _645 : _622;
            _624 = _650 ? _631 : _624;
            _626++;
            continue;
        }
        vec2 _652 = pass_TEXCOORD1 + (_446 * _624);
        float _653 = min(_622, _624);
        int _655 = max((_526 / 5), 1);
        float _719;
        do
        {
            bool _662;
            if (_320 > 0.0199999995529651641845703125)
            {
                _662 = _653 > 0.980000019073486328125;
            }
            else
            {
                _662 = true;
            }
            if (_662)
            {
                _719 = 1.0;
                break;
            }
            vec3 _666 = _319 - (_315 * _320);
            vec3 _668 = _666 * (surfaceRaise.x / _320);
            float _669 = dot(_668, _418);
            float _671 = dot(_668, _419);
            vec2 _681 = (_278 * (((_429 * _669) - (_428 * _671)) / _433)) + (_279 * (((_427 * _671) - (_428 * _669)) / _433));
            float _687 = min(1.0 - _653, (0.5 * _320) / max(length(_666), 0.00999999977648258209228515625));
            float _689;
            _689 = 0.0;
            SPIRV_CROSS_LOOP
            for (int _692 = 1; _692 <= _655; )
            {
                float _699 = (_687 * float(_692)) / float(_655);
                float _700 = _653 + _699;
                _689 = max(_689, clamp((textureLod(texture1, ((_652 + (_681 * _699)) - ((_502 * _700) * _700)) / vec2(surfaceDetail.y), _519).w - _700) * 3.0, 0.0, 1.0));
                _692++;
                continue;
            }
            _719 = 1.0 - _689;
            break;
        } while(false);
        float _731 = min(((0.5 * (_653 + _624)) * _422) / (_330 * _316), 0.89999997615814208984375);
        float _732 = 0.5 * _731;
        _746 = mix(_414, _719 * mix(surfaceRaise.y, 1.10000002384185791015625, _653), _335);
        _747 = pass_TEXCOORD7 * _732;
        _748 = mix(_411, _653, _335);
        _749 = gl_FragCoord.z + (((_732 / (1.0 - _731)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _750 = _652 - ((_502 * _624) * _624);
        break;
    } while(false);
    vec2 _805;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _805 = _750;
            break;
        }
        vec2 _758 = floor(_750);
        vec4 _764 = vec4(_758, _758 + vec2(1.0));
        uvec4 _770 = uvec4(_764 - (floor(_764 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _775 = (_770.xzxz * uvec4(2654435761u)) + (_770.yyww * uvec4(2246822519u));
        uvec4 _778 = (_775 ^ (_775 >> uvec4(15u))) * uvec4(739982445u);
        uint _794 = (2u * ((((_778.x >> 31u) + ((_778.y >> 31u) << 1u)) + ((_778.z >> 31u) << 2u)) + ((_778.w >> 31u) << 3u))) & 31u;
        _805 = ((vec2(float((825968358u >> _794) & 3u), float((259139418u >> _794) & 3u)) + _750) - _758) * 0.25;
        break;
    } while(false);
    vec4 _809 = textureLod(texture0, _805, _312);
    vec3 _814 = textureLod(texture0, _805, 20.0).xyz;
    vec4 _834 = (vec4(max(_814 + ((_809.xyz - _814) * (1.0 + clamp((_296 - 1.5) * 0.25, 0.0, 1.0))), _814 * 0.300000011920928955078125), _809.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _835 = _834.xyz;
    vec3 _840 = _835 * ((_835 * ((_835 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _845 = normalize(pass_TEXCOORD6);
    float _847 = clamp(5.0 - _296, 0.0, 1.0);
    float _860;
    if ((surfaceMaps & 1) != 0)
    {
        _860 = surfaceNumbers.x * textureLod(texture1, _805, _312).x;
    }
    else
    {
        _860 = surfaceNumbers.x;
    }
    bool _866;
    if ((surfaceMaps & 4) != 0)
    {
        _866 = _847 > 0.0;
    }
    else
    {
        _866 = false;
    }
    float _876;
    if (_866)
    {
        _876 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _805, _312).x, _847);
    }
    else
    {
        _876 = surfaceNumbers.y;
    }
    float _886;
    if ((surfaceMaps & 8) != 0)
    {
        _886 = textureLod(texture4, _805, _312).x;
    }
    else
    {
        _886 = 1.0;
    }
    float _890 = _886 * mix(surfaceRaise.y, 1.0, _748);
    bool _896;
    if ((surfaceMaps & 2) != 0)
    {
        _896 = _847 > 0.0;
    }
    else
    {
        _896 = false;
    }
    vec3 _941;
    if (_896)
    {
        float _901 = surfaceNumbers.z * _847;
        vec3 _910 = ((textureLod(texture2, _805, _312).xyz * 2.0) - vec3(1.0)) * vec3(_901, _901, 1.0);
        vec3 _911 = dFdx(pass_TEXCOORD0);
        vec3 _913 = cross(dFdy(pass_TEXCOORD0), _315);
        vec3 _914 = cross(_315, _911);
        vec3 _917 = (_913 * _282) + (_914 * _286);
        vec3 _920 = (_913 * _285) + (_914 * _283);
        float _929 = inversesqrt(max(max(dot(_917, _917), dot(_920, _920)), 9.9999996826552253889678874634872e-21)) * ((dot(_911, _913) < 0.0) ? (-1.0) : 1.0);
        _941 = normalize((((_917 * _929) * _910.x) - ((_920 * _929) * _910.y)) + (_315 * _910.z));
    }
    else
    {
        _941 = _315;
    }
    float _942 = clamp(_876, 0.07999999821186065673828125, 1.0);
    vec3 _943 = dFdx(_941);
    vec3 _944 = dFdy(_941);
    float _949 = _942 * _942;
    float _955 = sqrt(sqrt(clamp((_949 * _949) + min(0.25 * (dot(_943, _943) + dot(_944, _944)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _957 = _840 * (1.0 - _860);
    vec3 _964 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _840, vec3(_860));
    float _967 = _955 * _955;
    float _968 = max(_967, 0.02999999932944774627685546875);
    vec3 _969 = _941 * _941;
    float _975 = _969.x;
    float _982 = _969.y;
    float _990 = _969.z;
    vec3 _993 = (((ambientCube[int(_941.x < 0.0)] * _975) + (ambientCube[(_941.y < 0.0) ? 3 : 2] * _982)) + (ambientCube[(_941.z < 0.0) ? 5 : 4] * _990)).xyz;
    float _1041;
    vec3 _1042;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1002 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1007 = _315 * _315;
        vec3 _1035 = ((_1002 * _1002) * bakedRange) * clamp(_993 / max((((ambientCube[int(_315.x < 0.0)] * _1007.x) + (ambientCube[(_315.y < 0.0) ? 3 : 2] * _1007.y)) + (ambientCube[(_315.z < 0.0) ? 5 : 4] * _1007.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1041 = clamp(dot(_1035, vec3(0.333000004291534423828125)) / max(dot(_993, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1042 = _1035;
    }
    else
    {
        _1041 = 1.0;
        _1042 = _993;
    }
    vec3 _1048 = reflect(-_845, _941);
    vec4 _1050 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _955) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1051 = _1050.x;
    vec2 _1061 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1051 * _1051, exp2((-9.27999973297119140625) * max(dot(_941, _845), 0.001000000047497451305389404296875))) * _1051) + _1050.y)) + _1050.zw;
    vec3 _1269;
    do
    {
        vec3 _1216;
        bool _1217;
        int _1075 = 0;
        for (;;)
        {
            bool _1086;
            if (_1075 < 4)
            {
                _1086 = _1075 < roomCount;
            }
            else
            {
                _1086 = false;
            }
            if (_1086)
            {
                bool _1102;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1075].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1102 = all(lessThan(pass_TEXCOORD0, roomHigh[_1075].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1102 = false;
                }
                if (_1102)
                {
                    float _1109 = _1048.x;
                    float _1116;
                    if (_1109 < 0.0)
                    {
                        _1116 = min(_1109, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1116 = max(_1109, 9.9999997473787516355514526367188e-06);
                    }
                    float _1117 = _1048.y;
                    float _1124;
                    if (_1117 < 0.0)
                    {
                        _1124 = min(_1117, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1124 = max(_1117, 9.9999997473787516355514526367188e-06);
                    }
                    float _1125 = _1048.z;
                    float _1132;
                    if (_1125 < 0.0)
                    {
                        _1132 = min(_1125, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1132 = max(_1125, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1133 = vec3(_1116, _1124, _1132);
                    vec3 _1141 = max((roomLow[_1075].xyz - pass_TEXCOORD0) / _1133, (roomHigh[_1075].xyz - pass_TEXCOORD0) / _1133);
                    vec3 _1154 = normalize((pass_TEXCOORD0 + (_1133 * max(min(_1141.x, min(_1141.y, _1141.z)), 0.0))) - roomPlace[_1075].xyz);
                    float _1158 = exp2(-floor((clamp((_955 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1164 = reflectionSize * _1158;
                    vec3 _1174 = _1154 / vec3((abs(_1154.x) + abs(_1154.y)) + abs(_1154.z));
                    vec2 _1192;
                    if (_1174.y >= 0.0)
                    {
                        _1192 = _1174.xz;
                    }
                    else
                    {
                        _1192 = (vec2(1.0) - abs(_1174.zx)) * vec2((_1174.x < 0.0) ? (-1.0) : 1.0, (_1174.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1216 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1158), float(_1075)) + ((((((_1192 * 0.5) + vec2(0.5)) * (_1164 - 2.0)) + vec2(1.0)) / vec2(_1164)) * _1158)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1041, clamp(_955 * 2.0, 0.0, 1.0));
                    _1217 = true;
                    break;
                }
                _1075++;
                continue;
            }
            else
            {
                _1216 = _259;
                _1217 = false;
                break;
            }
        }
        if (_1217)
        {
            _1269 = _1216;
            break;
        }
        vec3 _1267;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1226 = _1048 * _1048;
                _1267 = (((ambientCube[int(_1048.x < 0.0)] * _1226.x) + (ambientCube[(_1048.y < 0.0) ? 3 : 2] * _1226.y)) + (ambientCube[(_1048.z < 0.0) ? 5 : 4] * _1226.z)).xyz;
                break;
            }
            float _1255 = _1048.y;
            _1267 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1255, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _967, 0.0199999995529651641845703125 + _967, _1255)));
            break;
        } while(false);
        _1269 = _1267 * _1041;
        break;
    } while(false);
    vec3 _1272 = (((_1042 * (1.0 + surfaceMoreSky)) * _957) + (_1269 * ((_964 * _1061.x) + vec3(_1061.y * clamp(50.0 * _964.y, 0.0, 1.0))))) * _890;
    vec3 _1304;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1278 = -_941;
        _1304 = _1272 + ((((((ambientCube[int(_1278.x < 0.0)] * _975) + (ambientCube[(_1278.y < 0.0) ? 3 : 2] * _982)) + (ambientCube[(_1278.z < 0.0) ? 5 : 4] * _990)).xyz * surfaceGlow.w) * _957) * _890);
    }
    else
    {
        _1304 = _1272;
    }
    vec3 _1634;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1550;
        do
        {
            vec3 _1319 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1320 = dFdx(_1319);
            vec3 _1321 = dFdy(_1319);
            vec3 _1322 = _1319 + _747;
            if (shadowsEnabled == 0)
            {
                _1550 = 0.0;
                break;
            }
            if (_320 <= 0.0)
            {
                _1550 = 1.0;
                break;
            }
            float _1331 = _1322.z;
            if (_1331 > 1.0)
            {
                _1550 = 0.0;
                break;
            }
            float _1338 = 1.0 - (32.0 * shadowTexel);
            vec2 _1342 = _1322.xy - vec2(0.5);
            vec2 _1347 = abs((_1342 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1351 = max(_1347.x, _1347.y) * 2.0;
            bool _1358;
            if (_1351 >= _1338)
            {
                _1358 = shadowCount > 1;
            }
            else
            {
                _1358 = false;
            }
            int _1359 = int(_1358);
            bool _1360 = false;
            bool _1361 = true;
            float _1377;
            if (!_1358)
            {
                _1377 = _1351;
            }
            else
            {
                vec2 _1372 = abs((_1342 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1377 = max(_1372.x, _1372.y) * 2.0;
            }
            if (_1377 >= _1338)
            {
                _1550 = 0.0;
                break;
            }
            float _1386 = _1320.x;
            float _1387 = _1321.y;
            float _1389 = _1320.y;
            float _1390 = _1321.x;
            float _1393 = _1320.z;
            float _1395 = _1321.z;
            vec3 _1425 = vec3(_1320.xy * shadowAreas[_1359].x, _1393);
            vec3 _1430 = vec3(_1321.xy * shadowAreas[_1359].x, _1395);
            int _1433 = 0;
            int _1434 = 0;
            float _1440 = shadowTexel * 0.75;
            float _1441 = _1331 - ((shadowTexelDepth / shadowAreas[_1359].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_320 * _320, 1.0)) / _320, ((length(vec2((_1393 * _1387) - (_1389 * _1395), (_1386 * _1395) - (_1393 * _1390))) / max(abs((_1386 * _1387) - (_1389 * _1390)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1447 = abs(_1425.xy) + abs(_1430.xy);
            float _1451 = max(max(_1447.x, _1447.y), 1.0000000116860974230803549289703e-07);
            float _1454 = min(1.0, (10.0 * shadowTexel) / _1451);
            float _1455 = 0.560000002384185791015625 * _1454;
            vec3 _1456 = _1425 * _1455;
            float _1457 = 0.189999997615814208984375 * _1454;
            vec3 _1458 = _1425 * _1457;
            vec3 _1459 = _1430 * _1455;
            vec3 _1460 = _1430 * _1457;
            float _1462 = shadowTexel * (-0.75);
            vec3 _1464 = (_1458 + _1459) + vec3(_1462, _1462, 0.0);
            vec2 _1468 = vec2(float(_1359 - 2 * (_1359 / 2)), 0.0) + vec3(((_1342 * shadowAreas[_1359].x) + vec2(0.5)) + shadowAreas[_1359].yz, _1441).xy;
            vec3 _1481 = (_1456 - _1460) + vec3(_1440, _1462, 0.0);
            vec3 _1495 = (_1460 - _1456) + vec3(_1462, _1440, 0.0);
            vec3 _1509 = (vec3(_1440, _1440, 0.0) - _1458) - _1459;
            float _1522 = 2.5 * shadowTexel;
            float _1533 = clamp(((((((textureLod(shadowMap, vec3((_1468 + _1464.xy) * shadowSpace, _1441 + min(_1464.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1468 + _1481.xy) * shadowSpace, _1441 + min(_1481.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1468 + _1495.xy) * shadowSpace, _1441 + min(_1495.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1468 + _1509.xy) * shadowSpace, _1441 + min(_1509.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1522 / clamp(1.5 * _1451, shadowTexel * 0.3125, _1522), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1534 = 2;
            int _1535 = 1;
            float _1549;
            if ((_1358 ? 2 : 1) < shadowCount)
            {
                _1549 = 1.0 - _1533;
            }
            else
            {
                _1549 = (1.0 - _1533) * clamp((_1338 - _1377) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1550 = _1549;
            break;
        } while(false);
        float _1553 = dot(_941, _319);
        vec3 _1556 = normalize(_319 + _845);
        vec3 _1557 = cross(_941, _1556);
        float _1559 = clamp(dot(_319, _1556), 0.0, 1.0);
        float _1562 = clamp(dot(_941, _1556), 0.0, 1.0) * _968;
        float _1566 = _968 / (dot(_1557, _1557) + (_1562 * _1562));
        float _1630;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1630 = 1.0;
                break;
            }
            vec2 _1607 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1609 = abs(_1607 - vec2(0.5));
            _1630 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1607, 0.0).x, clamp((0.5 - max(_1609.x, _1609.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1634 = _1304 + ((((sunColor * clamp(_1553, 0.0, 1.0)) * (_957 + (_964 * min((_1566 * _1566) / (max(_1559 * _1559, 0.100000001490116119384765625) * ((_968 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _957) * (surfaceGlow.w * clamp(-_1553, 0.0, 1.0)))) * (((1.0 - _1550) * _746) * _1630));
    }
    else
    {
        _1634 = _1304;
    }
    vec3 _1636;
    _1636 = _1634;
    vec3 _1637;
    int _1639 = 0;
    for (;;)
    {
        bool _1649;
        if (_1639 < 32)
        {
            _1649 = _1639 < lightCount;
        }
        else
        {
            _1649 = false;
        }
        if (_1649)
        {
            vec3 _1654 = lightPlace[_1639].xyz - pass_TEXCOORD0;
            float _1655 = dot(_1654, _1654);
            float _1658 = lightPlace[_1639].w * lightPlace[_1639].w;
            if (_1655 < _1658)
            {
                int _1670 = int(lightColor[_1639].w) & 3;
                vec3 _1683;
                if (_1670 >= 2)
                {
                    _1683 = _1654 + (lightSide[_1639].xyz * clamp((-dot(_1654, lightSide[_1639].xyz)) / max(dot(lightSide[_1639].xyz, lightSide[_1639].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1683 = _1654;
                }
                float _1684 = dot(_1683, _1683);
                vec3 _1687 = _1683 * inversesqrt(max(_1684, 9.9999999747524270787835121154785e-07));
                float _1688 = _1655 / _1658;
                float _1691 = clamp(1.0 - (_1688 * _1688), 0.0, 1.0);
                float _1697 = (_1691 * _1691) / max(_1684, max(lightAim[_1639].w * lightAim[_1639].w, 0.00999999977648258209228515625));
                float _1721;
                if (_1670 == 1)
                {
                    float _1709 = clamp((dot(-_1687, lightAim[_1639].xyz) - lightSide[_1639].x) * lightSide[_1639].y, 0.0, 1.0);
                    _1721 = _1697 * (_1709 * _1709);
                }
                else
                {
                    float _1720;
                    if (_1670 == 2)
                    {
                        _1720 = _1697 * clamp(-dot(_1687, lightAim[_1639].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1720 = _1697;
                    }
                    _1721 = _1720;
                }
                bvec3 _1730 = bvec3((int(lightColor[_1639].w) & 64) != 0);
                vec3 _1735 = normalize(_1687 + _845);
                vec3 _1736 = cross(_941, _1735);
                float _1738 = clamp(dot(_1687, _1735), 0.0, 1.0);
                float _1741 = clamp(dot(_941, _1735), 0.0, 1.0) * _968;
                float _1745 = _968 / (dot(_1736, _1736) + (_1741 * _1741));
                _1637 = _1636 + ((min(lightColor[_1639].xyz * _1721, vec3(1000.0)) * clamp(dot(_941, _1687), 0.0, 1.0)) * (vec3(_1730.x ? vec3(0.0).x : _957.x, _1730.y ? vec3(0.0).y : _957.y, _1730.z ? vec3(0.0).z : _957.z) + (_964 * min((_1745 * _1745) / (max(_1738 * _1738, 0.100000001490116119384765625) * ((_968 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1637 = _1636;
            }
            _1636 = _1637;
            _1639++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1777;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1770 = textureLod(texture5, _805, _312).xyz;
        _1777 = surfaceGlow.xyz * (_1770 * ((_1770 * ((_1770 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1777 = surfaceGlow.xyz;
    }
    vec3 _1781 = (_1636 + _1777) * exposure;
    vec3 _1856;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1856 = _1781;
            break;
        }
        vec3 _1791 = pass_TEXCOORD0 - viewPos;
        float _1793 = max(length(_1791), 0.001000000047497451305389404296875);
        float _1795 = dot(_1791, _318) / _1793;
        float _1798 = airAhead * airAhead;
        float _1804 = inversesqrt(max((1.0 + _1798) - ((2.0 * airAhead) * _1795), 9.9999997473787516355514526367188e-05));
        float _1833 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1836 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1837 = _1836 - _1833;
        float _1851;
        if (abs(_1837) > 0.001000000047497451305389404296875)
        {
            _1851 = (exp(-_1833) - exp(-_1836)) / _1837;
        }
        else
        {
            _1851 = exp(-_1833);
        }
        _1856 = mix(((airEven * (1.0 + (_1795 * _1795))) + (airForward * ((((1.0 - _1798) * _1804) * _1804) * _1804))) + airAround, _1781, exp((-airHides) * (_1793 * _1851)));
        break;
    } while(false);
    vec3 _1894;
    if (isUnbounded != 0)
    {
        _1894 = _1856;
    }
    else
    {
        vec3 _1893;
        do
        {
            float _1869 = max(_1856.x, max(_1856.y, _1856.z));
            if (_1869 < 0.7599999904632568359375)
            {
                _1893 = _1856;
                break;
            }
            float _1875 = 1.0 - (0.0576000027358531951904296875 / (_1869 + (-0.519999980926513671875)));
            _1893 = mix(mix(vec3(_1875), (_1856 * _1875) / vec3(_1869), vec3(1.0 / ((0.1500000059604644775390625 * (_1869 - _1875)) + 1.0))), mix(_1856, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1856, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1856)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1894 = _1893;
    }
    bool _1899;
    vec3 _1917;
    do
    {
        _1899 = mistAhead.w <= 0.0;
        if (_1899)
        {
            _1917 = viewPos;
            break;
        }
        vec3 _1904 = pass_TEXCOORD0 - mistEye;
        _1917 = mistEye + (_1904 * min(1.0 / max(dot(_1904, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1989;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1989 = _1894;
            break;
        }
        vec3 _1925 = pass_TEXCOORD0 - _1917;
        float _1930 = sqrt(dot(_1925, _1925) * dot(_318.xz, _318.xz));
        float _1939;
        if (_1930 > 9.9999997473787516355514526367188e-05)
        {
            _1939 = clamp(dot(_1925.xz, _318.xz) / _1930, 0.0, 1.0);
        }
        else
        {
            _1939 = 0.0;
        }
        float _1966 = max((_1917.y - fogFloor) * fogThinning, -4.0);
        float _1969 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1970 = _1969 - _1966;
        float _1984;
        if (abs(_1970) > 0.001000000047497451305389404296875)
        {
            _1984 = (exp(-_1966) - exp(-_1969)) / _1970;
        }
        else
        {
            _1984 = exp(-_1966);
        }
        _1989 = mix(mix(fogColor, fogSunColor, vec3(_1939)) + (fogGlow * pow(clamp(dot(normalize(_1925), _318), 0.0, 1.0), 12.0)), _1894, vec3(exp(((-fogThickness) * length(_1925)) * _1984)));
        break;
    } while(false);
    vec3 _2123;
    do
    {
        if (_1899)
        {
            _2123 = _1989;
            break;
        }
        vec3 _1996 = pass_TEXCOORD0 - mistEye;
        float _2000 = dot(_1996, mistAhead.xyz);
        vec2 _2014 = vec2(0.5) + ((vec2(dot(_1996, mistAcross.xyz), dot(_1996, mistUpward.xyz)) * 0.5) / vec2(max(_2000, 9.9999997473787516355514526367188e-05)));
        float _2022 = sqrt(clamp(_2000 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2025 = floor(_2022 + (-0.5));
        float _2026 = (_2022 - 1.0) - _2025;
        float _2027 = _2025 - 1.0;
        vec4 _2052;
        do
        {
            if (_2027 < 0.0)
            {
                _2052 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2042 = mistTile.xy * 0.5;
            _2052 = textureLod(mistMap, (vec2(_2027 - mistTile.z * trunc(_2027 / mistTile.z), floor(_2027 / mistTile.z)) + clamp(_2014, _2042, vec2(1.0) - _2042)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2053 = 0.5 - _2026;
        float _2059 = min(_2025 + 1.0, mistUpward.w - 1.0);
        vec4 _2084;
        do
        {
            if (_2059 < 0.0)
            {
                _2084 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2074 = mistTile.xy * 0.5;
            _2084 = textureLod(mistMap, (vec2(_2059 - mistTile.z * trunc(_2059 / mistTile.z), floor(_2059 / mistTile.z)) + clamp(_2014, _2074, vec2(1.0) - _2074)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2085 = 0.5 + _2026;
        vec4 _2113;
        do
        {
            if (_2025 < 0.0)
            {
                _2113 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2103 = mistTile.xy * 0.5;
            _2113 = textureLod(mistMap, (vec2(_2025 - mistTile.z * trunc(_2025 / mistTile.z), floor(_2025 / mistTile.z)) + clamp(_2014, _2103, vec2(1.0) - _2103)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2118 = ((_2052 * ((0.5 * _2053) * _2053)) + (_2113 * (0.75 - (_2026 * _2026)))) + (_2084 * ((0.5 * _2085) * _2085));
        _2123 = (_1989 * _2118.w) + _2118.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2123, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _834.w);
    gl_FragDepth = _749;
}
