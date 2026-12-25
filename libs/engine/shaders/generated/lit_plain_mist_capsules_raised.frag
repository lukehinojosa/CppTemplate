// Made from lit_plain_mist_capsules_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. 0254eeda3248fac3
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
    float _1072;
    _1072 = 0.0;
    float _1073;
    int _1075 = 0;
    for (;;)
    {
        bool _1085;
        if (_1075 < 16)
        {
            _1085 = _1075 < capsuleCount;
        }
        else
        {
            _1085 = false;
        }
        if (_1085)
        {
            vec3 _1090 = capsuleBodies[_1075].xyz - pass_TEXCOORD0;
            if (dot(_1090, _1090) > (capsuleBodies[_1075].w * capsuleBodies[_1075].w))
            {
                _1073 = _1072;
                int _1076 = _1075 + 1;
                _1072 = _1073;
                _1075 = _1076;
                continue;
            }
            int _1100 = int(capsuleParts[_1075].x);
            int _1103 = int(capsuleParts[_1075].y);
            float _1105;
            _1105 = _1072;
            float _1106;
            int _1108 = _1100;
            for (;;)
            {
                bool _1117;
                if (_1108 < (_1100 + _1103))
                {
                    _1117 = _1108 < 96;
                }
                else
                {
                    _1117 = false;
                }
                if (_1117)
                {
                    vec3 _1127 = ((capsuleFrom[_1108].xyz + capsuleTo[_1108].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1127, _1127) < (capsuleTo[_1108].w * capsuleTo[_1108].w))
                    {
                        vec3 _1136 = capsuleFrom[_1108].xyz - pass_TEXCOORD0;
                        vec3 _1137 = capsuleTo[_1108].xyz - pass_TEXCOORD0;
                        vec3 _1138 = _1137 - _1136;
                        float _1140 = max(dot(_1138, _1138), 9.9999999392252902907785028219223e-09);
                        float _1143 = (-dot(_1136, _1138)) / _1140;
                        vec3 _1146 = _1136 + (_1138 * clamp(_1143, 0.0, 1.0));
                        float _1148 = max(length(_1146), capsuleFrom[_1108].w);
                        float _1153 = inversesqrt(_1140);
                        vec3 _1154 = _1138 * _1153;
                        float _1156 = max(length(_1136), capsuleFrom[_1108].w);
                        float _1158 = max(length(_1137), capsuleFrom[_1108].w);
                        float _1184 = capsuleTo[_1108].w - ((0.5 * _1140) * _1153);
                        _1106 = _1105 + ((clamp((((dot(_941, _1136) / _1156) + (dot(_941, _1137) / _1158)) + ((2.0 * dot(_941, _1146)) / _1148)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1148) * _1148) / max(_1184 * _1184, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1108].w * capsuleFrom[_1108].w) / (_1148 * _1148)) + (((0.6366198062896728515625 * capsuleFrom[_1108].w) / max(length(_1136 + (_1138 * _1143)), capsuleFrom[_1108].w)) * abs((dot(_1137, _1154) / _1158) - (dot(_1136, _1154) / _1156)))));
                    }
                    else
                    {
                        _1106 = _1105;
                    }
                    _1105 = _1106;
                    _1108++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1073 = _1105;
            int _1076 = _1075 + 1;
            _1072 = _1073;
            _1075 = _1076;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1198 = (_886 * mix(surfaceRaise.y, 1.0, _748)) * exp(-_1072);
    vec3 _1248;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1207 = _1048 * _1048;
            _1248 = (((ambientCube[int(_1048.x < 0.0)] * _1207.x) + (ambientCube[(_1048.y < 0.0) ? 3 : 2] * _1207.y)) + (ambientCube[(_1048.z < 0.0) ? 5 : 4] * _1207.z)).xyz;
            break;
        }
        float _1236 = _1048.y;
        _1248 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1236, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _967, 0.0199999995529651641845703125 + _967, _1236)));
        break;
    } while(false);
    vec3 _1252 = (((_1042 * (1.0 + surfaceMoreSky)) * _957) + ((_1248 * _1041) * ((_964 * _1061.x) + vec3(_1061.y * clamp(50.0 * _964.y, 0.0, 1.0))))) * _1198;
    vec3 _1284;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1258 = -_941;
        _1284 = _1252 + ((((((ambientCube[int(_1258.x < 0.0)] * _975) + (ambientCube[(_1258.y < 0.0) ? 3 : 2] * _982)) + (ambientCube[(_1258.z < 0.0) ? 5 : 4] * _990)).xyz * surfaceGlow.w) * _957) * _1198);
    }
    else
    {
        _1284 = _1252;
    }
    vec3 _1776;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1299;
        int _1304;
        float _1530;
        do
        {
            _1299 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1300 = dFdx(_1299);
            vec3 _1301 = dFdy(_1299);
            vec3 _1302 = _1299 + _747;
            _1304 = shadowsEnabled;
            if (_1304 == 0)
            {
                _1530 = 0.0;
                break;
            }
            if (_320 <= 0.0)
            {
                _1530 = 1.0;
                break;
            }
            float _1311 = _1302.z;
            if (_1311 > 1.0)
            {
                _1530 = 0.0;
                break;
            }
            float _1318 = 1.0 - (32.0 * shadowTexel);
            vec2 _1322 = _1302.xy - vec2(0.5);
            vec2 _1327 = abs((_1322 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1331 = max(_1327.x, _1327.y) * 2.0;
            bool _1338;
            if (_1331 >= _1318)
            {
                _1338 = shadowCount > 1;
            }
            else
            {
                _1338 = false;
            }
            int _1339 = int(_1338);
            bool _1340 = false;
            bool _1341 = true;
            float _1357;
            if (!_1338)
            {
                _1357 = _1331;
            }
            else
            {
                vec2 _1352 = abs((_1322 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1357 = max(_1352.x, _1352.y) * 2.0;
            }
            if (_1357 >= _1318)
            {
                _1530 = 0.0;
                break;
            }
            float _1366 = _1300.x;
            float _1367 = _1301.y;
            float _1369 = _1300.y;
            float _1370 = _1301.x;
            float _1373 = _1300.z;
            float _1375 = _1301.z;
            vec3 _1405 = vec3(_1300.xy * shadowAreas[_1339].x, _1373);
            vec3 _1410 = vec3(_1301.xy * shadowAreas[_1339].x, _1375);
            int _1413 = 0;
            int _1414 = 0;
            float _1420 = shadowTexel * 0.75;
            float _1421 = _1311 - ((shadowTexelDepth / shadowAreas[_1339].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_320 * _320, 1.0)) / _320, ((length(vec2((_1373 * _1367) - (_1369 * _1375), (_1366 * _1375) - (_1373 * _1370))) / max(abs((_1366 * _1367) - (_1369 * _1370)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1427 = abs(_1405.xy) + abs(_1410.xy);
            float _1431 = max(max(_1427.x, _1427.y), 1.0000000116860974230803549289703e-07);
            float _1434 = min(1.0, (10.0 * shadowTexel) / _1431);
            float _1435 = 0.560000002384185791015625 * _1434;
            vec3 _1436 = _1405 * _1435;
            float _1437 = 0.189999997615814208984375 * _1434;
            vec3 _1438 = _1405 * _1437;
            vec3 _1439 = _1410 * _1435;
            vec3 _1440 = _1410 * _1437;
            float _1442 = shadowTexel * (-0.75);
            vec3 _1444 = (_1438 + _1439) + vec3(_1442, _1442, 0.0);
            vec2 _1448 = vec2(float(_1339 - 2 * (_1339 / 2)), 0.0) + vec3(((_1322 * shadowAreas[_1339].x) + vec2(0.5)) + shadowAreas[_1339].yz, _1421).xy;
            vec3 _1461 = (_1436 - _1440) + vec3(_1420, _1442, 0.0);
            vec3 _1475 = (_1440 - _1436) + vec3(_1442, _1420, 0.0);
            vec3 _1489 = (vec3(_1420, _1420, 0.0) - _1438) - _1439;
            float _1502 = 2.5 * shadowTexel;
            float _1513 = clamp(((((((textureLod(shadowMap, vec3((_1448 + _1444.xy) * shadowSpace, _1421 + min(_1444.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1448 + _1461.xy) * shadowSpace, _1421 + min(_1461.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1448 + _1475.xy) * shadowSpace, _1421 + min(_1475.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1448 + _1489.xy) * shadowSpace, _1421 + min(_1489.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1502 / clamp(1.5 * _1431, shadowTexel * 0.3125, _1502), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1514 = 2;
            int _1515 = 1;
            float _1529;
            if ((_1338 ? 2 : 1) < shadowCount)
            {
                _1529 = 1.0 - _1513;
            }
            else
            {
                _1529 = (1.0 - _1513) * clamp((_1318 - _1357) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1530 = _1529;
            break;
        } while(false);
        float _1531 = 1.0 - _1530;
        bool _1538;
        if (_1304 != 0)
        {
            _1538 = shadowCount == 0;
        }
        else
        {
            _1538 = true;
        }
        bool _1544;
        if (!_1538)
        {
            _1544 = _1299.z > 1.0;
        }
        else
        {
            _1544 = true;
        }
        bool _1569;
        if (!_1544)
        {
            int _1550 = shadowCount - 1;
            vec2 _1559 = abs(((_1299.xy - vec2(0.5)) * shadowAreas[_1550].x) + shadowAreas[_1550].yz);
            _1569 = (max(_1559.x, _1559.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1569 = true;
        }
        float _1693;
        if (_1569)
        {
            float _1575 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1577;
            _1577 = 1.0;
            float _1578;
            int _1580 = 0;
            for (;;)
            {
                bool _1590;
                if (_1580 < 16)
                {
                    _1590 = _1580 < capsuleCount;
                }
                else
                {
                    _1590 = false;
                }
                if (_1590)
                {
                    vec3 _1595 = capsuleBodies[_1580].xyz - pass_TEXCOORD0;
                    vec3 _1599 = _1595 - (_319 * clamp(dot(_1595, _319), 0.0, 10000.0));
                    if (dot(_1599, _1599) > (capsuleParts[_1580].z * capsuleParts[_1580].z))
                    {
                        _1578 = _1577;
                        int _1581 = _1580 + 1;
                        _1577 = _1578;
                        _1580 = _1581;
                        continue;
                    }
                    int _1609 = int(capsuleParts[_1580].x);
                    int _1612 = int(capsuleParts[_1580].y);
                    float _1614;
                    _1614 = _1577;
                    float _1615;
                    int _1617 = _1609;
                    for (;;)
                    {
                        bool _1626;
                        if (_1617 < (_1609 + _1612))
                        {
                            _1626 = _1617 < 96;
                        }
                        else
                        {
                            _1626 = false;
                        }
                        if (_1626)
                        {
                            float _1691;
                            do
                            {
                                vec3 _1634 = capsuleFrom[_1617].xyz - pass_TEXCOORD0;
                                vec3 _1638 = capsuleTo[_1617].xyz - capsuleFrom[_1617].xyz;
                                float _1640 = max(dot(_1638, _1638), 9.9999999392252902907785028219223e-09);
                                float _1641 = dot(_319, _1638);
                                float _1643 = dot(_1638, _1634);
                                float _1645 = _1640 - (_1641 * _1641);
                                vec3 _1650 = _1634 + (_1638 * clamp((-_1643) / _1640, 0.0, 1.0));
                                if (dot(_1650, _1650) < ((2.25 * capsuleFrom[_1617].w) * capsuleFrom[_1617].w))
                                {
                                    _1691 = 1.0;
                                    break;
                                }
                                float _1666;
                                if (_1645 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1666 = clamp(((dot(_319, _1634) * _1640) - (_1641 * _1643)) / _1645, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1666 = 0.0;
                                }
                                vec3 _1672 = _1634 + (_1638 * clamp(((_1641 * _1666) - _1643) / _1640, 0.0, 1.0));
                                float _1674 = clamp(dot(_319, _1672), 0.0, 10000.0);
                                float _1675 = max(_1674, capsuleFrom[_1617].w);
                                float _1679 = length(_1672 - (_319 * _1674)) / _1675;
                                float _1680 = capsuleFrom[_1617].w / _1675;
                                _1691 = 1.0 - clamp((min(_1679 + _1680, _1575) - max(_1679 - _1680, -_1575)) / (2.0 * _1575), 0.0, 1.0);
                                break;
                            } while(false);
                            _1615 = _1614 * _1691;
                            _1614 = _1615;
                            _1617++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1578 = _1614;
                    int _1581 = _1580 + 1;
                    _1577 = _1578;
                    _1580 = _1581;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1693 = _1531 * _1577;
        }
        else
        {
            _1693 = _1531;
        }
        float _1695 = dot(_941, _319);
        vec3 _1698 = normalize(_319 + _845);
        vec3 _1699 = cross(_941, _1698);
        float _1701 = clamp(dot(_319, _1698), 0.0, 1.0);
        float _1704 = clamp(dot(_941, _1698), 0.0, 1.0) * _968;
        float _1708 = _968 / (dot(_1699, _1699) + (_1704 * _1704));
        float _1772;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1772 = 1.0;
                break;
            }
            vec2 _1749 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1751 = abs(_1749 - vec2(0.5));
            _1772 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1749, 0.0).x, clamp((0.5 - max(_1751.x, _1751.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1776 = _1284 + ((((sunColor * clamp(_1695, 0.0, 1.0)) * (_957 + (_964 * min((_1708 * _1708) / (max(_1701 * _1701, 0.100000001490116119384765625) * ((_968 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _957) * (surfaceGlow.w * clamp(-_1695, 0.0, 1.0)))) * ((_1693 * _746) * _1772));
    }
    else
    {
        _1776 = _1284;
    }
    vec3 _1778;
    _1778 = _1776;
    vec3 _1779;
    int _1781 = 0;
    for (;;)
    {
        bool _1791;
        if (_1781 < 32)
        {
            _1791 = _1781 < lightCount;
        }
        else
        {
            _1791 = false;
        }
        if (_1791)
        {
            vec3 _1796 = lightPlace[_1781].xyz - pass_TEXCOORD0;
            float _1797 = dot(_1796, _1796);
            float _1800 = lightPlace[_1781].w * lightPlace[_1781].w;
            if (_1797 < _1800)
            {
                int _1812 = int(lightColor[_1781].w) & 3;
                vec3 _1825;
                if (_1812 >= 2)
                {
                    _1825 = _1796 + (lightSide[_1781].xyz * clamp((-dot(_1796, lightSide[_1781].xyz)) / max(dot(lightSide[_1781].xyz, lightSide[_1781].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1825 = _1796;
                }
                float _1826 = dot(_1825, _1825);
                vec3 _1829 = _1825 * inversesqrt(max(_1826, 9.9999999747524270787835121154785e-07));
                float _1830 = _1797 / _1800;
                float _1833 = clamp(1.0 - (_1830 * _1830), 0.0, 1.0);
                float _1839 = (_1833 * _1833) / max(_1826, max(lightAim[_1781].w * lightAim[_1781].w, 0.00999999977648258209228515625));
                float _1863;
                if (_1812 == 1)
                {
                    float _1851 = clamp((dot(-_1829, lightAim[_1781].xyz) - lightSide[_1781].x) * lightSide[_1781].y, 0.0, 1.0);
                    _1863 = _1839 * (_1851 * _1851);
                }
                else
                {
                    float _1862;
                    if (_1812 == 2)
                    {
                        _1862 = _1839 * clamp(-dot(_1829, lightAim[_1781].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1862 = _1839;
                    }
                    _1863 = _1862;
                }
                bvec3 _1872 = bvec3((int(lightColor[_1781].w) & 64) != 0);
                vec3 _1877 = normalize(_1829 + _845);
                vec3 _1878 = cross(_941, _1877);
                float _1880 = clamp(dot(_1829, _1877), 0.0, 1.0);
                float _1883 = clamp(dot(_941, _1877), 0.0, 1.0) * _968;
                float _1887 = _968 / (dot(_1878, _1878) + (_1883 * _1883));
                vec3 _1899 = (min(lightColor[_1781].xyz * _1863, vec3(1000.0)) * clamp(dot(_941, _1829), 0.0, 1.0)) * (vec3(_1872.x ? vec3(0.0).x : _957.x, _1872.y ? vec3(0.0).y : _957.y, _1872.z ? vec3(0.0).z : _957.z) + (_964 * min((_1887 * _1887) / (max(_1880 * _1880, 0.100000001490116119384765625) * ((_968 * 4.0) + 2.0)), 64.0)));
                bool _1905;
                if (lightColor[_1781].w >= 128.0)
                {
                    _1905 = any(greaterThan(_1899, vec3(0.0)));
                }
                else
                {
                    _1905 = false;
                }
                vec3 _2034;
                if (_1905)
                {
                    float _1909 = max(length(_1796), 0.001000000047497451305389404296875);
                    vec3 _1911 = _1796 / vec3(_1909);
                    float _1916 = max(max(lightAim[_1781].w, 0.0199999995529651641845703125) / _1909, 0.00200000009499490261077880859375);
                    float _1918;
                    _1918 = 1.0;
                    float _1919;
                    int _1921 = 0;
                    for (;;)
                    {
                        bool _1931;
                        if (_1921 < 16)
                        {
                            _1931 = _1921 < capsuleCount;
                        }
                        else
                        {
                            _1931 = false;
                        }
                        if (_1931)
                        {
                            vec3 _1936 = capsuleBodies[_1921].xyz - pass_TEXCOORD0;
                            vec3 _1940 = _1936 - (_1911 * clamp(dot(_1936, _1911), 0.0, _1909));
                            if (dot(_1940, _1940) > (capsuleParts[_1921].z * capsuleParts[_1921].z))
                            {
                                _1919 = _1918;
                                int _1922 = _1921 + 1;
                                _1918 = _1919;
                                _1921 = _1922;
                                continue;
                            }
                            int _1950 = int(capsuleParts[_1921].x);
                            int _1953 = int(capsuleParts[_1921].y);
                            float _1955;
                            _1955 = _1918;
                            float _1956;
                            int _1958 = _1950;
                            for (;;)
                            {
                                bool _1967;
                                if (_1958 < (_1950 + _1953))
                                {
                                    _1967 = _1958 < 96;
                                }
                                else
                                {
                                    _1967 = false;
                                }
                                if (_1967)
                                {
                                    float _2032;
                                    do
                                    {
                                        vec3 _1975 = capsuleFrom[_1958].xyz - pass_TEXCOORD0;
                                        vec3 _1979 = capsuleTo[_1958].xyz - capsuleFrom[_1958].xyz;
                                        float _1981 = max(dot(_1979, _1979), 9.9999999392252902907785028219223e-09);
                                        float _1982 = dot(_1911, _1979);
                                        float _1984 = dot(_1979, _1975);
                                        float _1986 = _1981 - (_1982 * _1982);
                                        vec3 _1991 = _1975 + (_1979 * clamp((-_1984) / _1981, 0.0, 1.0));
                                        if (dot(_1991, _1991) < ((2.25 * capsuleFrom[_1958].w) * capsuleFrom[_1958].w))
                                        {
                                            _2032 = 1.0;
                                            break;
                                        }
                                        float _2007;
                                        if (_1986 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2007 = clamp(((dot(_1911, _1975) * _1981) - (_1982 * _1984)) / _1986, 0.0, _1909);
                                        }
                                        else
                                        {
                                            _2007 = 0.0;
                                        }
                                        vec3 _2013 = _1975 + (_1979 * clamp(((_1982 * _2007) - _1984) / _1981, 0.0, 1.0));
                                        float _2015 = clamp(dot(_1911, _2013), 0.0, _1909);
                                        float _2016 = max(_2015, capsuleFrom[_1958].w);
                                        float _2020 = length(_2013 - (_1911 * _2015)) / _2016;
                                        float _2021 = capsuleFrom[_1958].w / _2016;
                                        _2032 = 1.0 - clamp((min(_2020 + _2021, _1916) - max(_2020 - _2021, -_1916)) / (2.0 * _1916), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1956 = _1955 * _2032;
                                    _1955 = _1956;
                                    _1958++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1919 = _1955;
                            int _1922 = _1921 + 1;
                            _1918 = _1919;
                            _1921 = _1922;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2034 = _1899 * _1918;
                }
                else
                {
                    _2034 = _1899;
                }
                _1779 = _1778 + _2034;
            }
            else
            {
                _1779 = _1778;
            }
            _1778 = _1779;
            _1781++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2054;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2047 = textureLod(texture5, _805, _312).xyz;
        _2054 = surfaceGlow.xyz * (_2047 * ((_2047 * ((_2047 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2054 = surfaceGlow.xyz;
    }
    vec3 _2058 = (_1778 + _2054) * exposure;
    vec3 _2133;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2133 = _2058;
            break;
        }
        vec3 _2068 = pass_TEXCOORD0 - viewPos;
        float _2070 = max(length(_2068), 0.001000000047497451305389404296875);
        float _2072 = dot(_2068, _318) / _2070;
        float _2075 = airAhead * airAhead;
        float _2081 = inversesqrt(max((1.0 + _2075) - ((2.0 * airAhead) * _2072), 9.9999997473787516355514526367188e-05));
        float _2110 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2113 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2114 = _2113 - _2110;
        float _2128;
        if (abs(_2114) > 0.001000000047497451305389404296875)
        {
            _2128 = (exp(-_2110) - exp(-_2113)) / _2114;
        }
        else
        {
            _2128 = exp(-_2110);
        }
        _2133 = mix(((airEven * (1.0 + (_2072 * _2072))) + (airForward * ((((1.0 - _2075) * _2081) * _2081) * _2081))) + airAround, _2058, exp((-airHides) * (_2070 * _2128)));
        break;
    } while(false);
    vec3 _2171;
    if (isUnbounded != 0)
    {
        _2171 = _2133;
    }
    else
    {
        vec3 _2170;
        do
        {
            float _2146 = max(_2133.x, max(_2133.y, _2133.z));
            if (_2146 < 0.7599999904632568359375)
            {
                _2170 = _2133;
                break;
            }
            float _2152 = 1.0 - (0.0576000027358531951904296875 / (_2146 + (-0.519999980926513671875)));
            _2170 = mix(mix(vec3(_2152), (_2133 * _2152) / vec3(_2146), vec3(1.0 / ((0.1500000059604644775390625 * (_2146 - _2152)) + 1.0))), mix(_2133, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2133, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2133)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2171 = _2170;
    }
    bool _2176;
    vec3 _2194;
    do
    {
        _2176 = mistAhead.w <= 0.0;
        if (_2176)
        {
            _2194 = viewPos;
            break;
        }
        vec3 _2181 = pass_TEXCOORD0 - mistEye;
        _2194 = mistEye + (_2181 * min(1.0 / max(dot(_2181, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2266;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2266 = _2171;
            break;
        }
        vec3 _2202 = pass_TEXCOORD0 - _2194;
        float _2207 = sqrt(dot(_2202, _2202) * dot(_318.xz, _318.xz));
        float _2216;
        if (_2207 > 9.9999997473787516355514526367188e-05)
        {
            _2216 = clamp(dot(_2202.xz, _318.xz) / _2207, 0.0, 1.0);
        }
        else
        {
            _2216 = 0.0;
        }
        float _2243 = max((_2194.y - fogFloor) * fogThinning, -4.0);
        float _2246 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2247 = _2246 - _2243;
        float _2261;
        if (abs(_2247) > 0.001000000047497451305389404296875)
        {
            _2261 = (exp(-_2243) - exp(-_2246)) / _2247;
        }
        else
        {
            _2261 = exp(-_2243);
        }
        _2266 = mix(mix(fogColor, fogSunColor, vec3(_2216)) + (fogGlow * pow(clamp(dot(normalize(_2202), _318), 0.0, 1.0), 12.0)), _2171, vec3(exp(((-fogThickness) * length(_2202)) * _2261)));
        break;
    } while(false);
    vec3 _2400;
    do
    {
        if (_2176)
        {
            _2400 = _2266;
            break;
        }
        vec3 _2273 = pass_TEXCOORD0 - mistEye;
        float _2277 = dot(_2273, mistAhead.xyz);
        vec2 _2291 = vec2(0.5) + ((vec2(dot(_2273, mistAcross.xyz), dot(_2273, mistUpward.xyz)) * 0.5) / vec2(max(_2277, 9.9999997473787516355514526367188e-05)));
        float _2299 = sqrt(clamp(_2277 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2302 = floor(_2299 + (-0.5));
        float _2303 = (_2299 - 1.0) - _2302;
        float _2304 = _2302 - 1.0;
        vec4 _2329;
        do
        {
            if (_2304 < 0.0)
            {
                _2329 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2319 = mistTile.xy * 0.5;
            _2329 = textureLod(mistMap, (vec2(_2304 - mistTile.z * trunc(_2304 / mistTile.z), floor(_2304 / mistTile.z)) + clamp(_2291, _2319, vec2(1.0) - _2319)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2330 = 0.5 - _2303;
        float _2336 = min(_2302 + 1.0, mistUpward.w - 1.0);
        vec4 _2361;
        do
        {
            if (_2336 < 0.0)
            {
                _2361 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2351 = mistTile.xy * 0.5;
            _2361 = textureLod(mistMap, (vec2(_2336 - mistTile.z * trunc(_2336 / mistTile.z), floor(_2336 / mistTile.z)) + clamp(_2291, _2351, vec2(1.0) - _2351)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2362 = 0.5 + _2303;
        vec4 _2390;
        do
        {
            if (_2302 < 0.0)
            {
                _2390 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2380 = mistTile.xy * 0.5;
            _2390 = textureLod(mistMap, (vec2(_2302 - mistTile.z * trunc(_2302 / mistTile.z), floor(_2302 / mistTile.z)) + clamp(_2291, _2380, vec2(1.0) - _2380)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2395 = ((_2329 * ((0.5 * _2330) * _2330)) + (_2390 * (0.75 - (_2303 * _2303)))) + (_2361 * ((0.5 * _2362) * _2362));
        _2400 = (_2266 * _2395.w) + _2395.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2400, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _834.w);
    gl_FragDepth = _749;
}
