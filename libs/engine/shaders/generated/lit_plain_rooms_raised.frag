// Made from lit_plain_rooms_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. 7c2cdc1fa8d9b9c8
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

vec3 _261;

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
uniform sampler2D reflectionMap;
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
    vec3 _1318;
    do
    {
        vec3 _1265;
        bool _1266;
        int _1124 = 0;
        for (;;)
        {
            bool _1135;
            if (_1124 < 4)
            {
                _1135 = _1124 < roomCount;
            }
            else
            {
                _1135 = false;
            }
            if (_1135)
            {
                bool _1151;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1124].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1151 = all(lessThan(pass_TEXCOORD0, roomHigh[_1124].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1151 = false;
                }
                if (_1151)
                {
                    float _1158 = _1097.x;
                    float _1165;
                    if (_1158 < 0.0)
                    {
                        _1165 = min(_1158, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1165 = max(_1158, 9.9999997473787516355514526367188e-06);
                    }
                    float _1166 = _1097.y;
                    float _1173;
                    if (_1166 < 0.0)
                    {
                        _1173 = min(_1166, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1173 = max(_1166, 9.9999997473787516355514526367188e-06);
                    }
                    float _1174 = _1097.z;
                    float _1181;
                    if (_1174 < 0.0)
                    {
                        _1181 = min(_1174, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1181 = max(_1174, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1182 = vec3(_1165, _1173, _1181);
                    vec3 _1190 = max((roomLow[_1124].xyz - pass_TEXCOORD0) / _1182, (roomHigh[_1124].xyz - pass_TEXCOORD0) / _1182);
                    vec3 _1203 = normalize((pass_TEXCOORD0 + (_1182 * max(min(_1190.x, min(_1190.y, _1190.z)), 0.0))) - roomPlace[_1124].xyz);
                    float _1207 = exp2(-floor((clamp((_1004 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1213 = reflectionSize * _1207;
                    vec3 _1223 = _1203 / vec3((abs(_1203.x) + abs(_1203.y)) + abs(_1203.z));
                    vec2 _1241;
                    if (_1223.y >= 0.0)
                    {
                        _1241 = _1223.xz;
                    }
                    else
                    {
                        _1241 = (vec2(1.0) - abs(_1223.zx)) * vec2((_1223.x < 0.0) ? (-1.0) : 1.0, (_1223.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1265 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1207), float(_1124)) + ((((((_1241 * 0.5) + vec2(0.5)) * (_1213 - 2.0)) + vec2(1.0)) / vec2(_1213)) * _1207)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1090, clamp(_1004 * 2.0, 0.0, 1.0));
                    _1266 = true;
                    break;
                }
                _1124++;
                continue;
            }
            else
            {
                _1265 = _261;
                _1266 = false;
                break;
            }
        }
        if (_1266)
        {
            _1318 = _1265;
            break;
        }
        vec3 _1316;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1275 = _1097 * _1097;
                _1316 = (((ambientCube[int(_1097.x < 0.0)] * _1275.x) + (ambientCube[(_1097.y < 0.0) ? 3 : 2] * _1275.y)) + (ambientCube[(_1097.z < 0.0) ? 5 : 4] * _1275.z)).xyz;
                break;
            }
            float _1304 = _1097.y;
            _1316 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1304, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1016, 0.0199999995529651641845703125 + _1016, _1304)));
            break;
        } while(false);
        _1318 = _1316 * _1090;
        break;
    } while(false);
    vec3 _1321 = (((_1091 * (1.0 + surfaceMoreSky)) * _1006) + (_1318 * ((_1013 * _1110.x) + vec3(_1110.y * clamp(50.0 * _1013.y, 0.0, 1.0))))) * _890;
    vec3 _1353;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1327 = -_941;
        _1353 = _1321 + ((((((ambientCube[int(_1327.x < 0.0)] * _1024) + (ambientCube[(_1327.y < 0.0) ? 3 : 2] * _1031)) + (ambientCube[(_1327.z < 0.0) ? 5 : 4] * _1039)).xyz * surfaceGlow.w) * _1006) * _890);
    }
    else
    {
        _1353 = _1321;
    }
    vec3 _1683;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1599;
        do
        {
            vec3 _1368 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1369 = dFdx(_1368);
            vec3 _1370 = dFdy(_1368);
            vec3 _1371 = _1368 + _747;
            if (shadowsEnabled == 0)
            {
                _1599 = 0.0;
                break;
            }
            if (_320 <= 0.0)
            {
                _1599 = 1.0;
                break;
            }
            float _1380 = _1371.z;
            if (_1380 > 1.0)
            {
                _1599 = 0.0;
                break;
            }
            float _1387 = 1.0 - (32.0 * shadowTexel);
            vec2 _1391 = _1371.xy - vec2(0.5);
            vec2 _1396 = abs((_1391 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1400 = max(_1396.x, _1396.y) * 2.0;
            bool _1407;
            if (_1400 >= _1387)
            {
                _1407 = shadowCount > 1;
            }
            else
            {
                _1407 = false;
            }
            int _1408 = int(_1407);
            bool _1409 = false;
            bool _1410 = true;
            float _1426;
            if (!_1407)
            {
                _1426 = _1400;
            }
            else
            {
                vec2 _1421 = abs((_1391 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1426 = max(_1421.x, _1421.y) * 2.0;
            }
            if (_1426 >= _1387)
            {
                _1599 = 0.0;
                break;
            }
            float _1435 = _1369.x;
            float _1436 = _1370.y;
            float _1438 = _1369.y;
            float _1439 = _1370.x;
            float _1442 = _1369.z;
            float _1444 = _1370.z;
            vec3 _1474 = vec3(_1369.xy * shadowAreas[_1408].x, _1442);
            vec3 _1479 = vec3(_1370.xy * shadowAreas[_1408].x, _1444);
            int _1482 = 0;
            int _1483 = 0;
            float _1489 = shadowTexel * 0.75;
            float _1490 = _1380 - ((shadowTexelDepth / shadowAreas[_1408].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_320 * _320, 1.0)) / _320, ((length(vec2((_1442 * _1436) - (_1438 * _1444), (_1435 * _1444) - (_1442 * _1439))) / max(abs((_1435 * _1436) - (_1438 * _1439)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1496 = abs(_1474.xy) + abs(_1479.xy);
            float _1500 = max(max(_1496.x, _1496.y), 1.0000000116860974230803549289703e-07);
            float _1503 = min(1.0, (10.0 * shadowTexel) / _1500);
            float _1504 = 0.560000002384185791015625 * _1503;
            vec3 _1505 = _1474 * _1504;
            float _1506 = 0.189999997615814208984375 * _1503;
            vec3 _1507 = _1474 * _1506;
            vec3 _1508 = _1479 * _1504;
            vec3 _1509 = _1479 * _1506;
            float _1511 = shadowTexel * (-0.75);
            vec3 _1513 = (_1507 + _1508) + vec3(_1511, _1511, 0.0);
            vec2 _1517 = vec2(float(_1408 - 2 * (_1408 / 2)), 0.0) + vec3(((_1391 * shadowAreas[_1408].x) + vec2(0.5)) + shadowAreas[_1408].yz, _1490).xy;
            vec3 _1530 = (_1505 - _1509) + vec3(_1489, _1511, 0.0);
            vec3 _1544 = (_1509 - _1505) + vec3(_1511, _1489, 0.0);
            vec3 _1558 = (vec3(_1489, _1489, 0.0) - _1507) - _1508;
            float _1571 = 2.5 * shadowTexel;
            float _1582 = clamp(((((((textureLod(shadowMap, vec3((_1517 + _1513.xy) * shadowSpace, _1490 + min(_1513.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1517 + _1530.xy) * shadowSpace, _1490 + min(_1530.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1517 + _1544.xy) * shadowSpace, _1490 + min(_1544.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1517 + _1558.xy) * shadowSpace, _1490 + min(_1558.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1571 / clamp(1.5 * _1500, shadowTexel * 0.3125, _1571), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1583 = 2;
            int _1584 = 1;
            float _1598;
            if ((_1407 ? 2 : 1) < shadowCount)
            {
                _1598 = 1.0 - _1582;
            }
            else
            {
                _1598 = (1.0 - _1582) * clamp((_1387 - _1426) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1599 = _1598;
            break;
        } while(false);
        float _1602 = dot(_941, _319);
        vec3 _1605 = normalize(_319 + _845);
        vec3 _1606 = cross(_941, _1605);
        float _1608 = clamp(dot(_319, _1605), 0.0, 1.0);
        float _1611 = clamp(dot(_941, _1605), 0.0, 1.0) * _1017;
        float _1615 = _1017 / (dot(_1606, _1606) + (_1611 * _1611));
        float _1679;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1679 = 1.0;
                break;
            }
            vec2 _1656 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1658 = abs(_1656 - vec2(0.5));
            _1679 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1656, 0.0).x, clamp((0.5 - max(_1658.x, _1658.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1683 = _1353 + ((((sunColor * clamp(_1602, 0.0, 1.0)) * (_1006 + (_1013 * min((_1615 * _1615) / (max(_1608 * _1608, 0.100000001490116119384765625) * ((_1017 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1006) * (surfaceGlow.w * clamp(-_1602, 0.0, 1.0)))) * (((1.0 - _1599) * _746) * _1679));
    }
    else
    {
        _1683 = _1353;
    }
    vec3 _1685;
    _1685 = _1683;
    vec3 _1686;
    int _1688 = 0;
    for (;;)
    {
        bool _1698;
        if (_1688 < 32)
        {
            _1698 = _1688 < lightCount;
        }
        else
        {
            _1698 = false;
        }
        if (_1698)
        {
            vec3 _1703 = lightPlace[_1688].xyz - pass_TEXCOORD0;
            float _1704 = dot(_1703, _1703);
            float _1707 = lightPlace[_1688].w * lightPlace[_1688].w;
            if (_1704 < _1707)
            {
                int _1719 = int(lightColor[_1688].w) & 3;
                vec3 _1732;
                if (_1719 >= 2)
                {
                    _1732 = _1703 + (lightSide[_1688].xyz * clamp((-dot(_1703, lightSide[_1688].xyz)) / max(dot(lightSide[_1688].xyz, lightSide[_1688].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1732 = _1703;
                }
                float _1733 = dot(_1732, _1732);
                vec3 _1736 = _1732 * inversesqrt(max(_1733, 9.9999999747524270787835121154785e-07));
                float _1737 = _1704 / _1707;
                float _1740 = clamp(1.0 - (_1737 * _1737), 0.0, 1.0);
                float _1746 = (_1740 * _1740) / max(_1733, max(lightAim[_1688].w * lightAim[_1688].w, 0.00999999977648258209228515625));
                float _1770;
                if (_1719 == 1)
                {
                    float _1758 = clamp((dot(-_1736, lightAim[_1688].xyz) - lightSide[_1688].x) * lightSide[_1688].y, 0.0, 1.0);
                    _1770 = _1746 * (_1758 * _1758);
                }
                else
                {
                    float _1769;
                    if (_1719 == 2)
                    {
                        _1769 = _1746 * clamp(-dot(_1736, lightAim[_1688].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1769 = _1746;
                    }
                    _1770 = _1769;
                }
                bvec3 _1779 = bvec3((int(lightColor[_1688].w) & 64) != 0);
                vec3 _1784 = normalize(_1736 + _845);
                vec3 _1785 = cross(_941, _1784);
                float _1787 = clamp(dot(_1736, _1784), 0.0, 1.0);
                float _1790 = clamp(dot(_941, _1784), 0.0, 1.0) * _1017;
                float _1794 = _1017 / (dot(_1785, _1785) + (_1790 * _1790));
                _1686 = _1685 + ((min(lightColor[_1688].xyz * _1770, vec3(1000.0)) * clamp(dot(_941, _1736), 0.0, 1.0)) * (vec3(_1779.x ? vec3(0.0).x : _1006.x, _1779.y ? vec3(0.0).y : _1006.y, _1779.z ? vec3(0.0).z : _1006.z) + (_1013 * min((_1794 * _1794) / (max(_1787 * _1787, 0.100000001490116119384765625) * ((_1017 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1686 = _1685;
            }
            _1685 = _1686;
            _1688++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1826;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1819 = textureLod(texture5, _805, _312).xyz;
        _1826 = surfaceGlow.xyz * (_1819 * ((_1819 * ((_1819 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1826 = surfaceGlow.xyz;
    }
    vec3 _1830 = (_1685 + _1826) * exposure;
    vec3 _1905;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1905 = _1830;
            break;
        }
        vec3 _1840 = pass_TEXCOORD0 - viewPos;
        float _1842 = max(length(_1840), 0.001000000047497451305389404296875);
        float _1844 = dot(_1840, _318) / _1842;
        float _1847 = airAhead * airAhead;
        float _1853 = inversesqrt(max((1.0 + _1847) - ((2.0 * airAhead) * _1844), 9.9999997473787516355514526367188e-05));
        float _1882 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1885 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1886 = _1885 - _1882;
        float _1900;
        if (abs(_1886) > 0.001000000047497451305389404296875)
        {
            _1900 = (exp(-_1882) - exp(-_1885)) / _1886;
        }
        else
        {
            _1900 = exp(-_1882);
        }
        _1905 = mix(((airEven * (1.0 + (_1844 * _1844))) + (airForward * ((((1.0 - _1847) * _1853) * _1853) * _1853))) + airAround, _1830, exp((-airHides) * (_1842 * _1900)));
        break;
    } while(false);
    vec3 _1943;
    if (isUnbounded != 0)
    {
        _1943 = _1905;
    }
    else
    {
        vec3 _1942;
        do
        {
            float _1918 = max(_1905.x, max(_1905.y, _1905.z));
            if (_1918 < 0.7599999904632568359375)
            {
                _1942 = _1905;
                break;
            }
            float _1924 = 1.0 - (0.0576000027358531951904296875 / (_1918 + (-0.519999980926513671875)));
            _1942 = mix(mix(vec3(_1924), (_1905 * _1924) / vec3(_1918), vec3(1.0 / ((0.1500000059604644775390625 * (_1918 - _1924)) + 1.0))), mix(_1905, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1905, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1905)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1943 = _1942;
    }
    vec3 _2015;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2015 = _1943;
            break;
        }
        vec3 _1951 = pass_TEXCOORD0 - viewPos;
        float _1956 = sqrt(dot(_1951, _1951) * dot(_318.xz, _318.xz));
        float _1965;
        if (_1956 > 9.9999997473787516355514526367188e-05)
        {
            _1965 = clamp(dot(_1951.xz, _318.xz) / _1956, 0.0, 1.0);
        }
        else
        {
            _1965 = 0.0;
        }
        float _1992 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1995 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1996 = _1995 - _1992;
        float _2010;
        if (abs(_1996) > 0.001000000047497451305389404296875)
        {
            _2010 = (exp(-_1992) - exp(-_1995)) / _1996;
        }
        else
        {
            _2010 = exp(-_1992);
        }
        _2015 = mix(mix(fogColor, fogSunColor, vec3(_1965)) + (fogGlow * pow(clamp(dot(normalize(_1951), _318), 0.0, 1.0), 12.0)), _1943, vec3(exp(((-fogThickness) * length(_1951)) * _2010)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2015, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _834.w);
    gl_FragDepth = _749;
}
