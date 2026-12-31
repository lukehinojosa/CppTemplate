// Made from lit_plain_mist_rooms_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. c412860a590bba4f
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

vec3 _269;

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
    vec3 _324;
    vec3 _327;
    vec3 _328;
    float _329;
    vec2 _287 = dFdx(pass_TEXCOORD1);
    vec2 _288 = dFdy(pass_TEXCOORD1);
    float _291 = _287.x;
    float _292 = _288.y;
    float _294 = _287.y;
    float _295 = _288.x;
    float _300 = max(sqrt(abs((_291 * _292) - (_294 * _295))), 9.9999999392252902907785028219223e-09);
    float _305 = max(log2(_300 * surfaceRaise.w), 0.0);
    vec2 _312 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_300 * 1.5)))));
    float _317 = fract(52.98291778564453125 * fract(dot(_312 - vec2(4096.0) * trunc(_312 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _321 = floor(max(_305 - 0.5, 0.0) + _317);
    float _755;
    vec3 _756;
    float _757;
    float _758;
    vec2 _759;
    do
    {
        _324 = normalize(pass_TEXCOORD3);
        float _325 = length(pass_TEXCOORD6);
        _327 = sunDirection;
        _328 = normalize(_327);
        _329 = dot(_328, _324);
        float _335 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _325);
        vec3 _337 = pass_TEXCOORD6 / vec3(_325);
        float _338 = dot(_337, _324);
        float _339 = max(_338, 0.119999997317790985107421875);
        float _344 = _335 * mix(1.0, 0.4000000059604644775390625, smoothstep(3.0, 12.0, _325 / sqrt(_339)));
        float _415;
        SPIRV_CROSS_BRANCH
        if (_344 < 1.0)
        {
            vec2 _404;
            do
            {
                if (surfaceDetail.y <= 1.0)
                {
                    _404 = pass_TEXCOORD1;
                    break;
                }
                vec2 _357 = floor(pass_TEXCOORD1);
                vec4 _363 = vec4(_357, _357 + vec2(1.0));
                uvec4 _369 = uvec4(_363 - (floor(_363 / vec4(surfaceDetail.y)) * surfaceDetail.y));
                uvec4 _374 = (_369.xzxz * uvec4(2654435761u)) + (_369.yyww * uvec4(2246822519u));
                uvec4 _377 = (_374 ^ (_374 >> uvec4(15u))) * uvec4(739982445u);
                uint _393 = (2u * ((((_377.x >> 31u) + ((_377.y >> 31u) << 1u)) + ((_377.z >> 31u) << 2u)) + ((_377.w >> 31u) << 3u))) & 31u;
                _404 = ((vec2(float((825968358u >> _393) & 3u), float((259139418u >> _393) & 3u)) + pass_TEXCOORD1) - _357) * 0.25;
                break;
            } while(false);
            _415 = textureLod(texture2, _404, _321).w / max(textureLod(texture2, pass_TEXCOORD1, 20.0).w, 0.0500000007450580596923828125);
        }
        else
        {
            _415 = 1.0;
        }
        float _419 = clamp(1.0 + (1.5 * (_415 - 1.0)), 0.300000011920928955078125, 1.7000000476837158203125);
        float _420 = 1.39999997615814208984375 * _419;
        float _423 = (1.39999997615814208984375 * mix(0.75, 1.10000002384185791015625, clamp(_329, 0.0, 1.0))) * _419;
        if (_335 <= 0.0)
        {
            _755 = _423;
            _756 = vec3(0.0);
            _757 = _420;
            _758 = gl_FragCoord.z;
            _759 = pass_TEXCOORD1;
            break;
        }
        vec3 _427 = dFdx(pass_TEXCOORD0);
        vec3 _428 = dFdy(pass_TEXCOORD0);
        float _431 = surfaceRaise.x * _335;
        vec3 _435 = (_337 - (_324 * _338)) * (_431 / _339);
        float _436 = dot(_427, _427);
        float _437 = dot(_427, _428);
        float _438 = dot(_428, _428);
        float _442 = max((_436 * _438) - (_437 * _437), 1.0000000031710768509710513471353e-30);
        float _443 = dot(_435, _427);
        float _445 = dot(_435, _428);
        vec2 _455 = (_287 * (((_438 * _443) - (_437 * _445)) / _442)) + (_288 * (((_436 * _445) - (_437 * _443)) / _442));
        vec2 _462 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _467 = dot(_462, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _472 = dot(vec2(-_462.y, _462.x), pass_TEXCOORD0.xz);
        vec3 _494 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _467) + (0.100000001490116119384765625 * _472))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _467) - (0.23000000417232513427734375 * _472)) + 1.7000000476837158203125)))));
        vec3 _497 = _494 - (_324 * dot(_494, _324));
        float _498 = dot(_497, _427);
        float _500 = dot(_497, _428);
        vec2 _511 = ((_287 * (((_438 * _498) - (_437 * _500)) / _442)) + (_288 * (((_436 * _500) - (_437 * _498)) / _442))) * _335;
        float _528 = floor(max((0.5 * (max(log2(max(min(length(_287), length(_288)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _305)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _317);
        int _535 = int(max(surfaceBend.w * clamp(2.0 / _325, 0.0, 1.0), 3.0));
        float _540 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _324)) / max(_431, 9.9999997473787516355514526367188e-06), 1.0);
        float _541 = length(_455);
        float _547 = 24.0 / max((_541 + (2.0 * length(_511))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _551 = ((_541 * surfaceDetail.w) / exp2(_528)) * 1.39999997615814208984375;
        float _556 = 0.5 * float((_535 - 1) * (_535 + 2));
        float _561;
        _561 = _540;
        float _559;
        float _563;
        int _565;
        float _567;
        float _624;
        float _625;
        float _626;
        float _558 = _556;
        float _562 = _540;
        int _564 = 0;
        float _566 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_564 < _535)
            {
                vec4 _583 = textureLod(texture1, ((pass_TEXCOORD1 + (_455 * _562)) - ((_511 * _562) * _562)) / vec2(surfaceDetail.y), _528);
                _567 = clamp(sqrt((_561 - _562) * _551) - 1.0, 0.0, 1.0);
                if ((_583.w + ((_583.w * (1.0 - _583.w)) * _567)) >= _562)
                {
                    _624 = _567;
                    _625 = _583.w;
                    _626 = _562;
                    break;
                }
                vec3 _601 = min(max(vec3(_562) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _583.xyz * _547);
                _565 = _564 + 1;
                float _620;
                if (_565 < _535)
                {
                    _620 = max(_562 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_564 + 2) * (0.5 + _317)) / _558, 1.0);
                }
                else
                {
                    _620 = _562;
                }
                _563 = _562 - max(max(_601.x, max(_601.y, _601.z)), _620);
                _559 = _558 - float(_564 + 2);
                _558 = _559;
                _561 = _562;
                _562 = _563;
                _564 = _565;
                _566 = _567;
                continue;
            }
            else
            {
                _624 = _566;
                _625 = 0.0;
                _626 = 0.0;
                break;
            }
        }
        float _631;
        float _633;
        _631 = _625;
        _633 = _626;
        float _628 = _561;
        int _635 = 0;
        SPIRV_CROSS_LOOP
        for (; _635 < 2; )
        {
            float _639 = _628 + _633;
            float _640 = 0.5 * _639;
            vec4 _653 = textureLod(texture1, ((pass_TEXCOORD1 + (_455 * _640)) - ((_511 * _640) * _640)) / vec2(surfaceDetail.y), _528);
            float _654 = _653.w;
            bool _659 = (_654 + ((_654 * (1.0 - _654)) * _624)) >= _640;
            _628 = _659 ? _628 : _640;
            _631 = _659 ? _654 : _631;
            _633 = _659 ? _640 : _633;
            _635++;
            continue;
        }
        vec2 _661 = pass_TEXCOORD1 + (_455 * _633);
        float _662 = min(_631, _633);
        int _664 = max((_535 / 5), 1);
        float _728;
        do
        {
            bool _671;
            if (_329 > 0.0199999995529651641845703125)
            {
                _671 = _662 > 0.980000019073486328125;
            }
            else
            {
                _671 = true;
            }
            if (_671)
            {
                _728 = 1.0;
                break;
            }
            vec3 _675 = _328 - (_324 * _329);
            vec3 _677 = _675 * (surfaceRaise.x / _329);
            float _678 = dot(_677, _427);
            float _680 = dot(_677, _428);
            vec2 _690 = (_287 * (((_438 * _678) - (_437 * _680)) / _442)) + (_288 * (((_436 * _680) - (_437 * _678)) / _442));
            float _696 = min(1.0 - _662, (0.5 * _329) / max(length(_675), 0.00999999977648258209228515625));
            float _698;
            _698 = 0.0;
            SPIRV_CROSS_LOOP
            for (int _701 = 1; _701 <= _664; )
            {
                float _708 = (_696 * float(_701)) / float(_664);
                float _709 = _662 + _708;
                _698 = max(_698, clamp((textureLod(texture1, ((_661 + (_690 * _708)) - ((_511 * _709) * _709)) / vec2(surfaceDetail.y), _528).w - _709) * 3.0, 0.0, 1.0));
                _701++;
                continue;
            }
            _728 = 1.0 - _698;
            break;
        } while(false);
        float _740 = min(((0.5 * (_662 + _633)) * _431) / (_339 * _325), 0.89999997615814208984375);
        float _741 = 0.5 * _740;
        _755 = mix(_423, _728 * mix(surfaceRaise.y, 1.10000002384185791015625, _662), _344);
        _756 = pass_TEXCOORD7 * _741;
        _757 = mix(_420, _662, _344);
        _758 = gl_FragCoord.z + (((_741 / (1.0 - _740)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _759 = _661 - ((_511 * _633) * _633);
        break;
    } while(false);
    vec2 _814;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _814 = _759;
            break;
        }
        vec2 _767 = floor(_759);
        vec4 _773 = vec4(_767, _767 + vec2(1.0));
        uvec4 _779 = uvec4(_773 - (floor(_773 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _784 = (_779.xzxz * uvec4(2654435761u)) + (_779.yyww * uvec4(2246822519u));
        uvec4 _787 = (_784 ^ (_784 >> uvec4(15u))) * uvec4(739982445u);
        uint _803 = (2u * ((((_787.x >> 31u) + ((_787.y >> 31u) << 1u)) + ((_787.z >> 31u) << 2u)) + ((_787.w >> 31u) << 3u))) & 31u;
        _814 = ((vec2(float((825968358u >> _803) & 3u), float((259139418u >> _803) & 3u)) + _759) - _767) * 0.25;
        break;
    } while(false);
    vec4 _818 = textureLod(texture0, _814, _321);
    vec3 _823 = textureLod(texture0, _814, 20.0).xyz;
    vec4 _843 = (vec4(max(_823 + ((_818.xyz - _823) * (1.0 + clamp((_305 - 1.5) * 0.25, 0.0, 1.0))), _823 * 0.300000011920928955078125), _818.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _844 = _843.xyz;
    vec3 _849 = _844 * ((_844 * ((_844 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _854 = normalize(pass_TEXCOORD6);
    float _856 = clamp(5.0 - _305, 0.0, 1.0);
    float _869;
    if ((surfaceMaps & 1) != 0)
    {
        _869 = surfaceNumbers.x * textureLod(texture1, _814, _321).x;
    }
    else
    {
        _869 = surfaceNumbers.x;
    }
    bool _875;
    if ((surfaceMaps & 4) != 0)
    {
        _875 = _856 > 0.0;
    }
    else
    {
        _875 = false;
    }
    float _885;
    if (_875)
    {
        _885 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _814, _321).x, _856);
    }
    else
    {
        _885 = surfaceNumbers.y;
    }
    float _895;
    if ((surfaceMaps & 8) != 0)
    {
        _895 = textureLod(texture4, _814, _321).x;
    }
    else
    {
        _895 = 1.0;
    }
    float _899 = _895 * mix(surfaceRaise.y, 1.0, _757);
    bool _905;
    if ((surfaceMaps & 2) != 0)
    {
        _905 = _856 > 0.0;
    }
    else
    {
        _905 = false;
    }
    vec3 _950;
    if (_905)
    {
        float _910 = surfaceNumbers.z * _856;
        vec3 _919 = ((textureLod(texture2, _814, _321).xyz * 2.0) - vec3(1.0)) * vec3(_910, _910, 1.0);
        vec3 _920 = dFdx(pass_TEXCOORD0);
        vec3 _922 = cross(dFdy(pass_TEXCOORD0), _324);
        vec3 _923 = cross(_324, _920);
        vec3 _926 = (_922 * _291) + (_923 * _295);
        vec3 _929 = (_922 * _294) + (_923 * _292);
        float _938 = inversesqrt(max(max(dot(_926, _926), dot(_929, _929)), 9.9999996826552253889678874634872e-21)) * ((dot(_920, _922) < 0.0) ? (-1.0) : 1.0);
        _950 = normalize((((_926 * _938) * _919.x) - ((_929 * _938) * _919.y)) + (_324 * _919.z));
    }
    else
    {
        _950 = _324;
    }
    vec3 _998;
    float _999;
    if (surfaceWetness > 0.0)
    {
        vec3 _956 = pass_TEXCOORD0 * 9.0;
        float _957 = _956.x;
        float _958 = _956.z;
        float _966 = _956.y;
        float _991 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_957 + (2.099999904632568359375 * sin(_958 * 0.699999988079071044921875))) + sin((_958 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_957 * 0.800000011920928955078125) + _966)))) + (0.5 * sin(((_957 + _958) * 2.900000095367431640625) + (_966 * 2.0)))) * 0.01200000010430812835693359375)));
        _998 = _849 * mix(1.0, 0.5, _991 * (1.0 - _869));
        _999 = mix(_885, min(_885, 0.180000007152557373046875), _991);
    }
    else
    {
        _998 = _849;
        _999 = _885;
    }
    float _1000 = clamp(_999, 0.07999999821186065673828125, 1.0);
    vec3 _1001 = dFdx(_950);
    vec3 _1002 = dFdy(_950);
    float _1007 = _1000 * _1000;
    float _1013 = sqrt(sqrt(clamp((_1007 * _1007) + min(0.25 * (dot(_1001, _1001) + dot(_1002, _1002)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1015 = _998 * (1.0 - _869);
    vec3 _1022 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _998, vec3(_869));
    float _1025 = _1013 * _1013;
    float _1026 = max(_1025, 0.02999999932944774627685546875);
    vec3 _1027 = _950 * _950;
    float _1033 = _1027.x;
    float _1040 = _1027.y;
    float _1048 = _1027.z;
    vec3 _1051 = (((ambientCube[int(_950.x < 0.0)] * _1033) + (ambientCube[(_950.y < 0.0) ? 3 : 2] * _1040)) + (ambientCube[(_950.z < 0.0) ? 5 : 4] * _1048)).xyz;
    float _1099;
    vec3 _1100;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1060 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1065 = _324 * _324;
        vec3 _1093 = ((_1060 * _1060) * bakedRange) * clamp(_1051 / max((((ambientCube[int(_324.x < 0.0)] * _1065.x) + (ambientCube[(_324.y < 0.0) ? 3 : 2] * _1065.y)) + (ambientCube[(_324.z < 0.0) ? 5 : 4] * _1065.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1099 = clamp(dot(_1093, vec3(0.333000004291534423828125)) / max(dot(_1051, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1100 = _1093;
    }
    else
    {
        _1099 = 1.0;
        _1100 = _1051;
    }
    vec3 _1106 = reflect(-_854, _950);
    vec4 _1108 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1013) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1109 = _1108.x;
    vec2 _1119 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1109 * _1109, exp2((-9.27999973297119140625) * max(dot(_950, _854), 0.001000000047497451305389404296875))) * _1109) + _1108.y)) + _1108.zw;
    vec3 _1327;
    do
    {
        vec3 _1274;
        bool _1275;
        int _1133 = 0;
        for (;;)
        {
            bool _1144;
            if (_1133 < 4)
            {
                _1144 = _1133 < roomCount;
            }
            else
            {
                _1144 = false;
            }
            if (_1144)
            {
                bool _1160;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1133].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1160 = all(lessThan(pass_TEXCOORD0, roomHigh[_1133].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1160 = false;
                }
                if (_1160)
                {
                    float _1167 = _1106.x;
                    float _1174;
                    if (_1167 < 0.0)
                    {
                        _1174 = min(_1167, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1174 = max(_1167, 9.9999997473787516355514526367188e-06);
                    }
                    float _1175 = _1106.y;
                    float _1182;
                    if (_1175 < 0.0)
                    {
                        _1182 = min(_1175, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1182 = max(_1175, 9.9999997473787516355514526367188e-06);
                    }
                    float _1183 = _1106.z;
                    float _1190;
                    if (_1183 < 0.0)
                    {
                        _1190 = min(_1183, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1190 = max(_1183, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1191 = vec3(_1174, _1182, _1190);
                    vec3 _1199 = max((roomLow[_1133].xyz - pass_TEXCOORD0) / _1191, (roomHigh[_1133].xyz - pass_TEXCOORD0) / _1191);
                    vec3 _1212 = normalize((pass_TEXCOORD0 + (_1191 * max(min(_1199.x, min(_1199.y, _1199.z)), 0.0))) - roomPlace[_1133].xyz);
                    float _1216 = exp2(-floor((clamp((_1013 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1222 = reflectionSize * _1216;
                    vec3 _1232 = _1212 / vec3((abs(_1212.x) + abs(_1212.y)) + abs(_1212.z));
                    vec2 _1250;
                    if (_1232.y >= 0.0)
                    {
                        _1250 = _1232.xz;
                    }
                    else
                    {
                        _1250 = (vec2(1.0) - abs(_1232.zx)) * vec2((_1232.x < 0.0) ? (-1.0) : 1.0, (_1232.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1274 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1216), float(_1133)) + ((((((_1250 * 0.5) + vec2(0.5)) * (_1222 - 2.0)) + vec2(1.0)) / vec2(_1222)) * _1216)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1099, clamp(_1013 * 2.0, 0.0, 1.0));
                    _1275 = true;
                    break;
                }
                _1133++;
                continue;
            }
            else
            {
                _1274 = _269;
                _1275 = false;
                break;
            }
        }
        if (_1275)
        {
            _1327 = _1274;
            break;
        }
        vec3 _1325;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1284 = _1106 * _1106;
                _1325 = (((ambientCube[int(_1106.x < 0.0)] * _1284.x) + (ambientCube[(_1106.y < 0.0) ? 3 : 2] * _1284.y)) + (ambientCube[(_1106.z < 0.0) ? 5 : 4] * _1284.z)).xyz;
                break;
            }
            float _1313 = _1106.y;
            _1325 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1313, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1025, 0.0199999995529651641845703125 + _1025, _1313)));
            break;
        } while(false);
        _1327 = _1325 * _1099;
        break;
    } while(false);
    vec3 _1330 = (((_1100 * (1.0 + surfaceMoreSky)) * _1015) + (_1327 * ((_1022 * _1119.x) + vec3(_1119.y * clamp(50.0 * _1022.y, 0.0, 1.0))))) * _899;
    vec3 _1362;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1336 = -_950;
        _1362 = _1330 + ((((((ambientCube[int(_1336.x < 0.0)] * _1033) + (ambientCube[(_1336.y < 0.0) ? 3 : 2] * _1040)) + (ambientCube[(_1336.z < 0.0) ? 5 : 4] * _1048)).xyz * surfaceGlow.w) * _1015) * _899);
    }
    else
    {
        _1362 = _1330;
    }
    vec3 _1692;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1608;
        do
        {
            vec3 _1377 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1378 = dFdx(_1377);
            vec3 _1379 = dFdy(_1377);
            vec3 _1380 = _1377 + _756;
            if (shadowsEnabled == 0)
            {
                _1608 = 0.0;
                break;
            }
            if (_329 <= 0.0)
            {
                _1608 = 1.0;
                break;
            }
            float _1389 = _1380.z;
            if (_1389 > 1.0)
            {
                _1608 = 0.0;
                break;
            }
            float _1396 = 1.0 - (32.0 * shadowTexel);
            vec2 _1400 = _1380.xy - vec2(0.5);
            vec2 _1405 = abs((_1400 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1409 = max(_1405.x, _1405.y) * 2.0;
            bool _1416;
            if (_1409 >= _1396)
            {
                _1416 = shadowCount > 1;
            }
            else
            {
                _1416 = false;
            }
            int _1417 = int(_1416);
            bool _1418 = false;
            bool _1419 = true;
            float _1435;
            if (!_1416)
            {
                _1435 = _1409;
            }
            else
            {
                vec2 _1430 = abs((_1400 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1435 = max(_1430.x, _1430.y) * 2.0;
            }
            if (_1435 >= _1396)
            {
                _1608 = 0.0;
                break;
            }
            float _1444 = _1378.x;
            float _1445 = _1379.y;
            float _1447 = _1378.y;
            float _1448 = _1379.x;
            float _1451 = _1378.z;
            float _1453 = _1379.z;
            vec3 _1483 = vec3(_1378.xy * shadowAreas[_1417].x, _1451);
            vec3 _1488 = vec3(_1379.xy * shadowAreas[_1417].x, _1453);
            int _1491 = 0;
            int _1492 = 0;
            float _1498 = shadowTexel * 0.75;
            float _1499 = _1389 - ((shadowTexelDepth / shadowAreas[_1417].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_329 * _329, 1.0)) / _329, ((length(vec2((_1451 * _1445) - (_1447 * _1453), (_1444 * _1453) - (_1451 * _1448))) / max(abs((_1444 * _1445) - (_1447 * _1448)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1505 = abs(_1483.xy) + abs(_1488.xy);
            float _1509 = max(max(_1505.x, _1505.y), 1.0000000116860974230803549289703e-07);
            float _1512 = min(1.0, (10.0 * shadowTexel) / _1509);
            float _1513 = 0.560000002384185791015625 * _1512;
            vec3 _1514 = _1483 * _1513;
            float _1515 = 0.189999997615814208984375 * _1512;
            vec3 _1516 = _1483 * _1515;
            vec3 _1517 = _1488 * _1513;
            vec3 _1518 = _1488 * _1515;
            float _1520 = shadowTexel * (-0.75);
            vec3 _1522 = (_1516 + _1517) + vec3(_1520, _1520, 0.0);
            vec2 _1526 = vec2(float(_1417 - 2 * (_1417 / 2)), 0.0) + vec3(((_1400 * shadowAreas[_1417].x) + vec2(0.5)) + shadowAreas[_1417].yz, _1499).xy;
            vec3 _1539 = (_1514 - _1518) + vec3(_1498, _1520, 0.0);
            vec3 _1553 = (_1518 - _1514) + vec3(_1520, _1498, 0.0);
            vec3 _1567 = (vec3(_1498, _1498, 0.0) - _1516) - _1517;
            float _1580 = 2.5 * shadowTexel;
            float _1591 = clamp(((((((textureLod(shadowMap, vec3((_1526 + _1522.xy) * shadowSpace, _1499 + min(_1522.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1526 + _1539.xy) * shadowSpace, _1499 + min(_1539.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1526 + _1553.xy) * shadowSpace, _1499 + min(_1553.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1526 + _1567.xy) * shadowSpace, _1499 + min(_1567.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1580 / clamp(1.5 * _1509, shadowTexel * 0.3125, _1580), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1592 = 2;
            int _1593 = 1;
            float _1607;
            if ((_1416 ? 2 : 1) < shadowCount)
            {
                _1607 = 1.0 - _1591;
            }
            else
            {
                _1607 = (1.0 - _1591) * clamp((_1396 - _1435) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1608 = _1607;
            break;
        } while(false);
        float _1611 = dot(_950, _328);
        vec3 _1614 = normalize(_328 + _854);
        vec3 _1615 = cross(_950, _1614);
        float _1617 = clamp(dot(_328, _1614), 0.0, 1.0);
        float _1620 = clamp(dot(_950, _1614), 0.0, 1.0) * _1026;
        float _1624 = _1026 / (dot(_1615, _1615) + (_1620 * _1620));
        float _1688;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1688 = 1.0;
                break;
            }
            vec2 _1665 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1667 = abs(_1665 - vec2(0.5));
            _1688 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1665, 0.0).x, clamp((0.5 - max(_1667.x, _1667.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1692 = _1362 + ((((sunColor * clamp(_1611, 0.0, 1.0)) * (_1015 + (_1022 * min((_1624 * _1624) / (max(_1617 * _1617, 0.100000001490116119384765625) * ((_1026 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1015) * (surfaceGlow.w * clamp(-_1611, 0.0, 1.0)))) * (((1.0 - _1608) * _755) * _1688));
    }
    else
    {
        _1692 = _1362;
    }
    vec3 _1694;
    _1694 = _1692;
    vec3 _1695;
    int _1697 = 0;
    for (;;)
    {
        bool _1707;
        if (_1697 < 32)
        {
            _1707 = _1697 < lightCount;
        }
        else
        {
            _1707 = false;
        }
        if (_1707)
        {
            vec3 _1712 = lightPlace[_1697].xyz - pass_TEXCOORD0;
            float _1713 = dot(_1712, _1712);
            float _1716 = lightPlace[_1697].w * lightPlace[_1697].w;
            if (_1713 < _1716)
            {
                int _1728 = int(lightColor[_1697].w) & 3;
                vec3 _1741;
                if (_1728 >= 2)
                {
                    _1741 = _1712 + (lightSide[_1697].xyz * clamp((-dot(_1712, lightSide[_1697].xyz)) / max(dot(lightSide[_1697].xyz, lightSide[_1697].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1741 = _1712;
                }
                float _1742 = dot(_1741, _1741);
                vec3 _1745 = _1741 * inversesqrt(max(_1742, 9.9999999747524270787835121154785e-07));
                float _1746 = _1713 / _1716;
                float _1749 = clamp(1.0 - (_1746 * _1746), 0.0, 1.0);
                float _1755 = (_1749 * _1749) / max(_1742, max(lightAim[_1697].w * lightAim[_1697].w, 0.00999999977648258209228515625));
                float _1779;
                if (_1728 == 1)
                {
                    float _1767 = clamp((dot(-_1745, lightAim[_1697].xyz) - lightSide[_1697].x) * lightSide[_1697].y, 0.0, 1.0);
                    _1779 = _1755 * (_1767 * _1767);
                }
                else
                {
                    float _1778;
                    if (_1728 == 2)
                    {
                        _1778 = _1755 * clamp(-dot(_1745, lightAim[_1697].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1778 = _1755;
                    }
                    _1779 = _1778;
                }
                bvec3 _1788 = bvec3((int(lightColor[_1697].w) & 64) != 0);
                vec3 _1793 = normalize(_1745 + _854);
                vec3 _1794 = cross(_950, _1793);
                float _1796 = clamp(dot(_1745, _1793), 0.0, 1.0);
                float _1799 = clamp(dot(_950, _1793), 0.0, 1.0) * _1026;
                float _1803 = _1026 / (dot(_1794, _1794) + (_1799 * _1799));
                _1695 = _1694 + ((min(lightColor[_1697].xyz * _1779, vec3(1000.0)) * clamp(dot(_950, _1745), 0.0, 1.0)) * (vec3(_1788.x ? vec3(0.0).x : _1015.x, _1788.y ? vec3(0.0).y : _1015.y, _1788.z ? vec3(0.0).z : _1015.z) + (_1022 * min((_1803 * _1803) / (max(_1796 * _1796, 0.100000001490116119384765625) * ((_1026 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1695 = _1694;
            }
            _1694 = _1695;
            _1697++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1835;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1828 = textureLod(texture5, _814, _321).xyz;
        _1835 = surfaceGlow.xyz * (_1828 * ((_1828 * ((_1828 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1835 = surfaceGlow.xyz;
    }
    vec3 _1839 = (_1694 + _1835) * exposure;
    vec3 _1914;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1914 = _1839;
            break;
        }
        vec3 _1849 = pass_TEXCOORD0 - viewPos;
        float _1851 = max(length(_1849), 0.001000000047497451305389404296875);
        float _1853 = dot(_1849, _327) / _1851;
        float _1856 = airAhead * airAhead;
        float _1862 = inversesqrt(max((1.0 + _1856) - ((2.0 * airAhead) * _1853), 9.9999997473787516355514526367188e-05));
        float _1891 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1894 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1895 = _1894 - _1891;
        float _1909;
        if (abs(_1895) > 0.001000000047497451305389404296875)
        {
            _1909 = (exp(-_1891) - exp(-_1894)) / _1895;
        }
        else
        {
            _1909 = exp(-_1891);
        }
        _1914 = mix(((airEven * (1.0 + (_1853 * _1853))) + (airForward * ((((1.0 - _1856) * _1862) * _1862) * _1862))) + airAround, _1839, exp((-airHides) * (_1851 * _1909)));
        break;
    } while(false);
    vec3 _1952;
    if (isUnbounded != 0)
    {
        _1952 = _1914;
    }
    else
    {
        vec3 _1951;
        do
        {
            float _1927 = max(_1914.x, max(_1914.y, _1914.z));
            if (_1927 < 0.7599999904632568359375)
            {
                _1951 = _1914;
                break;
            }
            float _1933 = 1.0 - (0.0576000027358531951904296875 / (_1927 + (-0.519999980926513671875)));
            _1951 = mix(mix(vec3(_1933), (_1914 * _1933) / vec3(_1927), vec3(1.0 / ((0.1500000059604644775390625 * (_1927 - _1933)) + 1.0))), mix(_1914, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1914, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1914)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1952 = _1951;
    }
    bool _1957;
    vec3 _1975;
    do
    {
        _1957 = mistAhead.w <= 0.0;
        if (_1957)
        {
            _1975 = viewPos;
            break;
        }
        vec3 _1962 = pass_TEXCOORD0 - mistEye;
        _1975 = mistEye + (_1962 * min(1.0 / max(dot(_1962, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2047;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2047 = _1952;
            break;
        }
        vec3 _1983 = pass_TEXCOORD0 - _1975;
        float _1988 = sqrt(dot(_1983, _1983) * dot(_327.xz, _327.xz));
        float _1997;
        if (_1988 > 9.9999997473787516355514526367188e-05)
        {
            _1997 = clamp(dot(_1983.xz, _327.xz) / _1988, 0.0, 1.0);
        }
        else
        {
            _1997 = 0.0;
        }
        float _2024 = max((_1975.y - fogFloor) * fogThinning, -4.0);
        float _2027 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2028 = _2027 - _2024;
        float _2042;
        if (abs(_2028) > 0.001000000047497451305389404296875)
        {
            _2042 = (exp(-_2024) - exp(-_2027)) / _2028;
        }
        else
        {
            _2042 = exp(-_2024);
        }
        _2047 = mix(mix(fogColor, fogSunColor, vec3(_1997)) + (fogGlow * pow(clamp(dot(normalize(_1983), _327), 0.0, 1.0), 12.0)), _1952, vec3(exp(((-fogThickness) * length(_1983)) * _2042)));
        break;
    } while(false);
    vec3 _2181;
    do
    {
        if (_1957)
        {
            _2181 = _2047;
            break;
        }
        vec3 _2054 = pass_TEXCOORD0 - mistEye;
        float _2058 = dot(_2054, mistAhead.xyz);
        vec2 _2072 = vec2(0.5) + ((vec2(dot(_2054, mistAcross.xyz), dot(_2054, mistUpward.xyz)) * 0.5) / vec2(max(_2058, 9.9999997473787516355514526367188e-05)));
        float _2080 = sqrt(clamp(_2058 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2083 = floor(_2080 + (-0.5));
        float _2084 = (_2080 - 1.0) - _2083;
        float _2085 = _2083 - 1.0;
        vec4 _2110;
        do
        {
            if (_2085 < 0.0)
            {
                _2110 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2100 = mistTile.xy * 0.5;
            _2110 = textureLod(mistMap, (vec2(_2085 - mistTile.z * trunc(_2085 / mistTile.z), floor(_2085 / mistTile.z)) + clamp(_2072, _2100, vec2(1.0) - _2100)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2111 = 0.5 - _2084;
        float _2117 = min(_2083 + 1.0, mistUpward.w - 1.0);
        vec4 _2142;
        do
        {
            if (_2117 < 0.0)
            {
                _2142 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2132 = mistTile.xy * 0.5;
            _2142 = textureLod(mistMap, (vec2(_2117 - mistTile.z * trunc(_2117 / mistTile.z), floor(_2117 / mistTile.z)) + clamp(_2072, _2132, vec2(1.0) - _2132)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2143 = 0.5 + _2084;
        vec4 _2171;
        do
        {
            if (_2083 < 0.0)
            {
                _2171 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2161 = mistTile.xy * 0.5;
            _2171 = textureLod(mistMap, (vec2(_2083 - mistTile.z * trunc(_2083 / mistTile.z), floor(_2083 / mistTile.z)) + clamp(_2072, _2161, vec2(1.0) - _2161)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2176 = ((_2110 * ((0.5 * _2111) * _2111)) + (_2171 * (0.75 - (_2084 * _2084)))) + (_2142 * ((0.5 * _2143) * _2143));
        _2181 = (_2047 * _2176.w) + _2176.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2181, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _843.w);
    gl_FragDepth = _758;
}
