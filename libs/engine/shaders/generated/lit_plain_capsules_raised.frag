// Made from lit_plain_capsules_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. c32e28e97d51d55f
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
    vec3 _989;
    float _990;
    if (surfaceWetness > 0.0)
    {
        vec3 _947 = pass_TEXCOORD0 * 9.0;
        float _948 = _947.x;
        float _949 = _947.z;
        float _957 = _947.y;
        float _982 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_948 + (2.099999904632568359375 * sin(_949 * 0.699999988079071044921875))) + sin((_949 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_948 * 0.800000011920928955078125) + _957)))) + (0.5 * sin(((_948 + _949) * 2.900000095367431640625) + (_957 * 2.0)))) * 0.01200000010430812835693359375)));
        _989 = _840 * mix(1.0, 0.5, _982 * (1.0 - _860));
        _990 = mix(_876, min(_876, 0.180000007152557373046875), _982);
    }
    else
    {
        _989 = _840;
        _990 = _876;
    }
    float _991 = clamp(_990, 0.07999999821186065673828125, 1.0);
    vec3 _992 = dFdx(_941);
    vec3 _993 = dFdy(_941);
    float _998 = _991 * _991;
    float _1004 = sqrt(sqrt(clamp((_998 * _998) + min(0.25 * (dot(_992, _992) + dot(_993, _993)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1006 = _989 * (1.0 - _860);
    vec3 _1013 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _989, vec3(_860));
    float _1016 = _1004 * _1004;
    float _1017 = max(_1016, 0.02999999932944774627685546875);
    vec3 _1018 = _941 * _941;
    float _1024 = _1018.x;
    float _1031 = _1018.y;
    float _1039 = _1018.z;
    vec3 _1042 = (((ambientCube[int(_941.x < 0.0)] * _1024) + (ambientCube[(_941.y < 0.0) ? 3 : 2] * _1031)) + (ambientCube[(_941.z < 0.0) ? 5 : 4] * _1039)).xyz;
    float _1090;
    vec3 _1091;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1051 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1056 = _315 * _315;
        vec3 _1084 = ((_1051 * _1051) * bakedRange) * clamp(_1042 / max((((ambientCube[int(_315.x < 0.0)] * _1056.x) + (ambientCube[(_315.y < 0.0) ? 3 : 2] * _1056.y)) + (ambientCube[(_315.z < 0.0) ? 5 : 4] * _1056.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1090 = clamp(dot(_1084, vec3(0.333000004291534423828125)) / max(dot(_1042, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1091 = _1084;
    }
    else
    {
        _1090 = 1.0;
        _1091 = _1042;
    }
    vec3 _1097 = reflect(-_845, _941);
    vec4 _1099 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1004) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1100 = _1099.x;
    vec2 _1110 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1100 * _1100, exp2((-9.27999973297119140625) * max(dot(_941, _845), 0.001000000047497451305389404296875))) * _1100) + _1099.y)) + _1099.zw;
    float _1121;
    _1121 = 0.0;
    float _1122;
    int _1124 = 0;
    for (;;)
    {
        bool _1134;
        if (_1124 < 16)
        {
            _1134 = _1124 < capsuleCount;
        }
        else
        {
            _1134 = false;
        }
        if (_1134)
        {
            vec3 _1139 = capsuleBodies[_1124].xyz - pass_TEXCOORD0;
            if (dot(_1139, _1139) > (capsuleBodies[_1124].w * capsuleBodies[_1124].w))
            {
                _1122 = _1121;
                int _1125 = _1124 + 1;
                _1121 = _1122;
                _1124 = _1125;
                continue;
            }
            int _1149 = int(capsuleParts[_1124].x);
            int _1152 = int(capsuleParts[_1124].y);
            float _1154;
            _1154 = _1121;
            float _1155;
            int _1157 = _1149;
            for (;;)
            {
                bool _1166;
                if (_1157 < (_1149 + _1152))
                {
                    _1166 = _1157 < 96;
                }
                else
                {
                    _1166 = false;
                }
                if (_1166)
                {
                    vec3 _1176 = ((capsuleFrom[_1157].xyz + capsuleTo[_1157].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1176, _1176) < (capsuleTo[_1157].w * capsuleTo[_1157].w))
                    {
                        vec3 _1185 = capsuleFrom[_1157].xyz - pass_TEXCOORD0;
                        vec3 _1186 = capsuleTo[_1157].xyz - pass_TEXCOORD0;
                        vec3 _1187 = _1186 - _1185;
                        float _1189 = max(dot(_1187, _1187), 9.9999999392252902907785028219223e-09);
                        float _1192 = (-dot(_1185, _1187)) / _1189;
                        vec3 _1195 = _1185 + (_1187 * clamp(_1192, 0.0, 1.0));
                        float _1197 = max(length(_1195), capsuleFrom[_1157].w);
                        float _1202 = inversesqrt(_1189);
                        vec3 _1203 = _1187 * _1202;
                        float _1205 = max(length(_1185), capsuleFrom[_1157].w);
                        float _1207 = max(length(_1186), capsuleFrom[_1157].w);
                        float _1233 = capsuleTo[_1157].w - ((0.5 * _1189) * _1202);
                        _1155 = _1154 + ((clamp((((dot(_941, _1185) / _1205) + (dot(_941, _1186) / _1207)) + ((2.0 * dot(_941, _1195)) / _1197)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1197) * _1197) / max(_1233 * _1233, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1157].w * capsuleFrom[_1157].w) / (_1197 * _1197)) + (((0.6366198062896728515625 * capsuleFrom[_1157].w) / max(length(_1185 + (_1187 * _1192)), capsuleFrom[_1157].w)) * abs((dot(_1186, _1203) / _1207) - (dot(_1185, _1203) / _1205)))));
                    }
                    else
                    {
                        _1155 = _1154;
                    }
                    _1154 = _1155;
                    _1157++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1122 = _1154;
            int _1125 = _1124 + 1;
            _1121 = _1122;
            _1124 = _1125;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1247 = (_886 * mix(surfaceRaise.y, 1.0, _748)) * exp(-_1121);
    vec3 _1297;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1256 = _1097 * _1097;
            _1297 = (((ambientCube[int(_1097.x < 0.0)] * _1256.x) + (ambientCube[(_1097.y < 0.0) ? 3 : 2] * _1256.y)) + (ambientCube[(_1097.z < 0.0) ? 5 : 4] * _1256.z)).xyz;
            break;
        }
        float _1285 = _1097.y;
        _1297 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1285, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1016, 0.0199999995529651641845703125 + _1016, _1285)));
        break;
    } while(false);
    vec3 _1301 = (((_1091 * (1.0 + surfaceMoreSky)) * _1006) + ((_1297 * _1090) * ((_1013 * _1110.x) + vec3(_1110.y * clamp(50.0 * _1013.y, 0.0, 1.0))))) * _1247;
    vec3 _1333;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1307 = -_941;
        _1333 = _1301 + ((((((ambientCube[int(_1307.x < 0.0)] * _1024) + (ambientCube[(_1307.y < 0.0) ? 3 : 2] * _1031)) + (ambientCube[(_1307.z < 0.0) ? 5 : 4] * _1039)).xyz * surfaceGlow.w) * _1006) * _1247);
    }
    else
    {
        _1333 = _1301;
    }
    vec3 _1825;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1348;
        int _1353;
        float _1579;
        do
        {
            _1348 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1349 = dFdx(_1348);
            vec3 _1350 = dFdy(_1348);
            vec3 _1351 = _1348 + _747;
            _1353 = shadowsEnabled;
            if (_1353 == 0)
            {
                _1579 = 0.0;
                break;
            }
            if (_320 <= 0.0)
            {
                _1579 = 1.0;
                break;
            }
            float _1360 = _1351.z;
            if (_1360 > 1.0)
            {
                _1579 = 0.0;
                break;
            }
            float _1367 = 1.0 - (32.0 * shadowTexel);
            vec2 _1371 = _1351.xy - vec2(0.5);
            vec2 _1376 = abs((_1371 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1380 = max(_1376.x, _1376.y) * 2.0;
            bool _1387;
            if (_1380 >= _1367)
            {
                _1387 = shadowCount > 1;
            }
            else
            {
                _1387 = false;
            }
            int _1388 = int(_1387);
            bool _1389 = false;
            bool _1390 = true;
            float _1406;
            if (!_1387)
            {
                _1406 = _1380;
            }
            else
            {
                vec2 _1401 = abs((_1371 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1406 = max(_1401.x, _1401.y) * 2.0;
            }
            if (_1406 >= _1367)
            {
                _1579 = 0.0;
                break;
            }
            float _1415 = _1349.x;
            float _1416 = _1350.y;
            float _1418 = _1349.y;
            float _1419 = _1350.x;
            float _1422 = _1349.z;
            float _1424 = _1350.z;
            vec3 _1454 = vec3(_1349.xy * shadowAreas[_1388].x, _1422);
            vec3 _1459 = vec3(_1350.xy * shadowAreas[_1388].x, _1424);
            int _1462 = 0;
            int _1463 = 0;
            float _1469 = shadowTexel * 0.75;
            float _1470 = _1360 - ((shadowTexelDepth / shadowAreas[_1388].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_320 * _320, 1.0)) / _320, ((length(vec2((_1422 * _1416) - (_1418 * _1424), (_1415 * _1424) - (_1422 * _1419))) / max(abs((_1415 * _1416) - (_1418 * _1419)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1476 = abs(_1454.xy) + abs(_1459.xy);
            float _1480 = max(max(_1476.x, _1476.y), 1.0000000116860974230803549289703e-07);
            float _1483 = min(1.0, (10.0 * shadowTexel) / _1480);
            float _1484 = 0.560000002384185791015625 * _1483;
            vec3 _1485 = _1454 * _1484;
            float _1486 = 0.189999997615814208984375 * _1483;
            vec3 _1487 = _1454 * _1486;
            vec3 _1488 = _1459 * _1484;
            vec3 _1489 = _1459 * _1486;
            float _1491 = shadowTexel * (-0.75);
            vec3 _1493 = (_1487 + _1488) + vec3(_1491, _1491, 0.0);
            vec2 _1497 = vec2(float(_1388 - 2 * (_1388 / 2)), 0.0) + vec3(((_1371 * shadowAreas[_1388].x) + vec2(0.5)) + shadowAreas[_1388].yz, _1470).xy;
            vec3 _1510 = (_1485 - _1489) + vec3(_1469, _1491, 0.0);
            vec3 _1524 = (_1489 - _1485) + vec3(_1491, _1469, 0.0);
            vec3 _1538 = (vec3(_1469, _1469, 0.0) - _1487) - _1488;
            float _1551 = 2.5 * shadowTexel;
            float _1562 = clamp(((((((textureLod(shadowMap, vec3((_1497 + _1493.xy) * shadowSpace, _1470 + min(_1493.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1497 + _1510.xy) * shadowSpace, _1470 + min(_1510.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1497 + _1524.xy) * shadowSpace, _1470 + min(_1524.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1497 + _1538.xy) * shadowSpace, _1470 + min(_1538.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1551 / clamp(1.5 * _1480, shadowTexel * 0.3125, _1551), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1563 = 2;
            int _1564 = 1;
            float _1578;
            if ((_1387 ? 2 : 1) < shadowCount)
            {
                _1578 = 1.0 - _1562;
            }
            else
            {
                _1578 = (1.0 - _1562) * clamp((_1367 - _1406) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1579 = _1578;
            break;
        } while(false);
        float _1580 = 1.0 - _1579;
        bool _1587;
        if (_1353 != 0)
        {
            _1587 = shadowCount == 0;
        }
        else
        {
            _1587 = true;
        }
        bool _1593;
        if (!_1587)
        {
            _1593 = _1348.z > 1.0;
        }
        else
        {
            _1593 = true;
        }
        bool _1618;
        if (!_1593)
        {
            int _1599 = shadowCount - 1;
            vec2 _1608 = abs(((_1348.xy - vec2(0.5)) * shadowAreas[_1599].x) + shadowAreas[_1599].yz);
            _1618 = (max(_1608.x, _1608.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1618 = true;
        }
        float _1742;
        if (_1618)
        {
            float _1624 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1626;
            _1626 = 1.0;
            float _1627;
            int _1629 = 0;
            for (;;)
            {
                bool _1639;
                if (_1629 < 16)
                {
                    _1639 = _1629 < capsuleCount;
                }
                else
                {
                    _1639 = false;
                }
                if (_1639)
                {
                    vec3 _1644 = capsuleBodies[_1629].xyz - pass_TEXCOORD0;
                    vec3 _1648 = _1644 - (_319 * clamp(dot(_1644, _319), 0.0, 10000.0));
                    if (dot(_1648, _1648) > (capsuleParts[_1629].z * capsuleParts[_1629].z))
                    {
                        _1627 = _1626;
                        int _1630 = _1629 + 1;
                        _1626 = _1627;
                        _1629 = _1630;
                        continue;
                    }
                    int _1658 = int(capsuleParts[_1629].x);
                    int _1661 = int(capsuleParts[_1629].y);
                    float _1663;
                    _1663 = _1626;
                    float _1664;
                    int _1666 = _1658;
                    for (;;)
                    {
                        bool _1675;
                        if (_1666 < (_1658 + _1661))
                        {
                            _1675 = _1666 < 96;
                        }
                        else
                        {
                            _1675 = false;
                        }
                        if (_1675)
                        {
                            float _1740;
                            do
                            {
                                vec3 _1683 = capsuleFrom[_1666].xyz - pass_TEXCOORD0;
                                vec3 _1687 = capsuleTo[_1666].xyz - capsuleFrom[_1666].xyz;
                                float _1689 = max(dot(_1687, _1687), 9.9999999392252902907785028219223e-09);
                                float _1690 = dot(_319, _1687);
                                float _1692 = dot(_1687, _1683);
                                float _1694 = _1689 - (_1690 * _1690);
                                vec3 _1699 = _1683 + (_1687 * clamp((-_1692) / _1689, 0.0, 1.0));
                                if (dot(_1699, _1699) < ((2.25 * capsuleFrom[_1666].w) * capsuleFrom[_1666].w))
                                {
                                    _1740 = 1.0;
                                    break;
                                }
                                float _1715;
                                if (_1694 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1715 = clamp(((dot(_319, _1683) * _1689) - (_1690 * _1692)) / _1694, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1715 = 0.0;
                                }
                                vec3 _1721 = _1683 + (_1687 * clamp(((_1690 * _1715) - _1692) / _1689, 0.0, 1.0));
                                float _1723 = clamp(dot(_319, _1721), 0.0, 10000.0);
                                float _1724 = max(_1723, capsuleFrom[_1666].w);
                                float _1728 = length(_1721 - (_319 * _1723)) / _1724;
                                float _1729 = capsuleFrom[_1666].w / _1724;
                                _1740 = 1.0 - clamp((min(_1728 + _1729, _1624) - max(_1728 - _1729, -_1624)) / (2.0 * _1624), 0.0, 1.0);
                                break;
                            } while(false);
                            _1664 = _1663 * _1740;
                            _1663 = _1664;
                            _1666++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1627 = _1663;
                    int _1630 = _1629 + 1;
                    _1626 = _1627;
                    _1629 = _1630;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1742 = _1580 * _1626;
        }
        else
        {
            _1742 = _1580;
        }
        float _1744 = dot(_941, _319);
        vec3 _1747 = normalize(_319 + _845);
        vec3 _1748 = cross(_941, _1747);
        float _1750 = clamp(dot(_319, _1747), 0.0, 1.0);
        float _1753 = clamp(dot(_941, _1747), 0.0, 1.0) * _1017;
        float _1757 = _1017 / (dot(_1748, _1748) + (_1753 * _1753));
        float _1821;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1821 = 1.0;
                break;
            }
            vec2 _1798 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1800 = abs(_1798 - vec2(0.5));
            _1821 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1798, 0.0).x, clamp((0.5 - max(_1800.x, _1800.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1825 = _1333 + ((((sunColor * clamp(_1744, 0.0, 1.0)) * (_1006 + (_1013 * min((_1757 * _1757) / (max(_1750 * _1750, 0.100000001490116119384765625) * ((_1017 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1006) * (surfaceGlow.w * clamp(-_1744, 0.0, 1.0)))) * ((_1742 * _746) * _1821));
    }
    else
    {
        _1825 = _1333;
    }
    vec3 _1827;
    _1827 = _1825;
    vec3 _1828;
    int _1830 = 0;
    for (;;)
    {
        bool _1840;
        if (_1830 < 32)
        {
            _1840 = _1830 < lightCount;
        }
        else
        {
            _1840 = false;
        }
        if (_1840)
        {
            vec3 _1845 = lightPlace[_1830].xyz - pass_TEXCOORD0;
            float _1846 = dot(_1845, _1845);
            float _1849 = lightPlace[_1830].w * lightPlace[_1830].w;
            if (_1846 < _1849)
            {
                int _1861 = int(lightColor[_1830].w) & 3;
                vec3 _1874;
                if (_1861 >= 2)
                {
                    _1874 = _1845 + (lightSide[_1830].xyz * clamp((-dot(_1845, lightSide[_1830].xyz)) / max(dot(lightSide[_1830].xyz, lightSide[_1830].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1874 = _1845;
                }
                float _1875 = dot(_1874, _1874);
                vec3 _1878 = _1874 * inversesqrt(max(_1875, 9.9999999747524270787835121154785e-07));
                float _1879 = _1846 / _1849;
                float _1882 = clamp(1.0 - (_1879 * _1879), 0.0, 1.0);
                float _1888 = (_1882 * _1882) / max(_1875, max(lightAim[_1830].w * lightAim[_1830].w, 0.00999999977648258209228515625));
                float _1912;
                if (_1861 == 1)
                {
                    float _1900 = clamp((dot(-_1878, lightAim[_1830].xyz) - lightSide[_1830].x) * lightSide[_1830].y, 0.0, 1.0);
                    _1912 = _1888 * (_1900 * _1900);
                }
                else
                {
                    float _1911;
                    if (_1861 == 2)
                    {
                        _1911 = _1888 * clamp(-dot(_1878, lightAim[_1830].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1911 = _1888;
                    }
                    _1912 = _1911;
                }
                bvec3 _1921 = bvec3((int(lightColor[_1830].w) & 64) != 0);
                vec3 _1926 = normalize(_1878 + _845);
                vec3 _1927 = cross(_941, _1926);
                float _1929 = clamp(dot(_1878, _1926), 0.0, 1.0);
                float _1932 = clamp(dot(_941, _1926), 0.0, 1.0) * _1017;
                float _1936 = _1017 / (dot(_1927, _1927) + (_1932 * _1932));
                vec3 _1948 = (min(lightColor[_1830].xyz * _1912, vec3(1000.0)) * clamp(dot(_941, _1878), 0.0, 1.0)) * (vec3(_1921.x ? vec3(0.0).x : _1006.x, _1921.y ? vec3(0.0).y : _1006.y, _1921.z ? vec3(0.0).z : _1006.z) + (_1013 * min((_1936 * _1936) / (max(_1929 * _1929, 0.100000001490116119384765625) * ((_1017 * 4.0) + 2.0)), 64.0)));
                bool _1954;
                if (lightColor[_1830].w >= 128.0)
                {
                    _1954 = any(greaterThan(_1948, vec3(0.0)));
                }
                else
                {
                    _1954 = false;
                }
                vec3 _2083;
                if (_1954)
                {
                    float _1958 = max(length(_1845), 0.001000000047497451305389404296875);
                    vec3 _1960 = _1845 / vec3(_1958);
                    float _1965 = max(max(lightAim[_1830].w, 0.0199999995529651641845703125) / _1958, 0.00200000009499490261077880859375);
                    float _1967;
                    _1967 = 1.0;
                    float _1968;
                    int _1970 = 0;
                    for (;;)
                    {
                        bool _1980;
                        if (_1970 < 16)
                        {
                            _1980 = _1970 < capsuleCount;
                        }
                        else
                        {
                            _1980 = false;
                        }
                        if (_1980)
                        {
                            vec3 _1985 = capsuleBodies[_1970].xyz - pass_TEXCOORD0;
                            vec3 _1989 = _1985 - (_1960 * clamp(dot(_1985, _1960), 0.0, _1958));
                            if (dot(_1989, _1989) > (capsuleParts[_1970].z * capsuleParts[_1970].z))
                            {
                                _1968 = _1967;
                                int _1971 = _1970 + 1;
                                _1967 = _1968;
                                _1970 = _1971;
                                continue;
                            }
                            int _1999 = int(capsuleParts[_1970].x);
                            int _2002 = int(capsuleParts[_1970].y);
                            float _2004;
                            _2004 = _1967;
                            float _2005;
                            int _2007 = _1999;
                            for (;;)
                            {
                                bool _2016;
                                if (_2007 < (_1999 + _2002))
                                {
                                    _2016 = _2007 < 96;
                                }
                                else
                                {
                                    _2016 = false;
                                }
                                if (_2016)
                                {
                                    float _2081;
                                    do
                                    {
                                        vec3 _2024 = capsuleFrom[_2007].xyz - pass_TEXCOORD0;
                                        vec3 _2028 = capsuleTo[_2007].xyz - capsuleFrom[_2007].xyz;
                                        float _2030 = max(dot(_2028, _2028), 9.9999999392252902907785028219223e-09);
                                        float _2031 = dot(_1960, _2028);
                                        float _2033 = dot(_2028, _2024);
                                        float _2035 = _2030 - (_2031 * _2031);
                                        vec3 _2040 = _2024 + (_2028 * clamp((-_2033) / _2030, 0.0, 1.0));
                                        if (dot(_2040, _2040) < ((2.25 * capsuleFrom[_2007].w) * capsuleFrom[_2007].w))
                                        {
                                            _2081 = 1.0;
                                            break;
                                        }
                                        float _2056;
                                        if (_2035 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2056 = clamp(((dot(_1960, _2024) * _2030) - (_2031 * _2033)) / _2035, 0.0, _1958);
                                        }
                                        else
                                        {
                                            _2056 = 0.0;
                                        }
                                        vec3 _2062 = _2024 + (_2028 * clamp(((_2031 * _2056) - _2033) / _2030, 0.0, 1.0));
                                        float _2064 = clamp(dot(_1960, _2062), 0.0, _1958);
                                        float _2065 = max(_2064, capsuleFrom[_2007].w);
                                        float _2069 = length(_2062 - (_1960 * _2064)) / _2065;
                                        float _2070 = capsuleFrom[_2007].w / _2065;
                                        _2081 = 1.0 - clamp((min(_2069 + _2070, _1965) - max(_2069 - _2070, -_1965)) / (2.0 * _1965), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2005 = _2004 * _2081;
                                    _2004 = _2005;
                                    _2007++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1968 = _2004;
                            int _1971 = _1970 + 1;
                            _1967 = _1968;
                            _1970 = _1971;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2083 = _1948 * _1967;
                }
                else
                {
                    _2083 = _1948;
                }
                _1828 = _1827 + _2083;
            }
            else
            {
                _1828 = _1827;
            }
            _1827 = _1828;
            _1830++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2103;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2096 = textureLod(texture5, _805, _312).xyz;
        _2103 = surfaceGlow.xyz * (_2096 * ((_2096 * ((_2096 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2103 = surfaceGlow.xyz;
    }
    vec3 _2107 = (_1827 + _2103) * exposure;
    vec3 _2182;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2182 = _2107;
            break;
        }
        vec3 _2117 = pass_TEXCOORD0 - viewPos;
        float _2119 = max(length(_2117), 0.001000000047497451305389404296875);
        float _2121 = dot(_2117, _318) / _2119;
        float _2124 = airAhead * airAhead;
        float _2130 = inversesqrt(max((1.0 + _2124) - ((2.0 * airAhead) * _2121), 9.9999997473787516355514526367188e-05));
        float _2159 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2162 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2163 = _2162 - _2159;
        float _2177;
        if (abs(_2163) > 0.001000000047497451305389404296875)
        {
            _2177 = (exp(-_2159) - exp(-_2162)) / _2163;
        }
        else
        {
            _2177 = exp(-_2159);
        }
        _2182 = mix(((airEven * (1.0 + (_2121 * _2121))) + (airForward * ((((1.0 - _2124) * _2130) * _2130) * _2130))) + airAround, _2107, exp((-airHides) * (_2119 * _2177)));
        break;
    } while(false);
    vec3 _2220;
    if (isUnbounded != 0)
    {
        _2220 = _2182;
    }
    else
    {
        vec3 _2219;
        do
        {
            float _2195 = max(_2182.x, max(_2182.y, _2182.z));
            if (_2195 < 0.7599999904632568359375)
            {
                _2219 = _2182;
                break;
            }
            float _2201 = 1.0 - (0.0576000027358531951904296875 / (_2195 + (-0.519999980926513671875)));
            _2219 = mix(mix(vec3(_2201), (_2182 * _2201) / vec3(_2195), vec3(1.0 / ((0.1500000059604644775390625 * (_2195 - _2201)) + 1.0))), mix(_2182, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2182, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2182)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2220 = _2219;
    }
    vec3 _2292;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2292 = _2220;
            break;
        }
        vec3 _2228 = pass_TEXCOORD0 - viewPos;
        float _2233 = sqrt(dot(_2228, _2228) * dot(_318.xz, _318.xz));
        float _2242;
        if (_2233 > 9.9999997473787516355514526367188e-05)
        {
            _2242 = clamp(dot(_2228.xz, _318.xz) / _2233, 0.0, 1.0);
        }
        else
        {
            _2242 = 0.0;
        }
        float _2269 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2272 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2273 = _2272 - _2269;
        float _2287;
        if (abs(_2273) > 0.001000000047497451305389404296875)
        {
            _2287 = (exp(-_2269) - exp(-_2272)) / _2273;
        }
        else
        {
            _2287 = exp(-_2269);
        }
        _2292 = mix(mix(fogColor, fogSunColor, vec3(_2242)) + (fogGlow * pow(clamp(dot(normalize(_2228), _318), 0.0, 1.0), 12.0)), _2220, vec3(exp(((-fogThickness) * length(_2228)) * _2287)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2292, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _834.w);
    gl_FragDepth = _749;
}
