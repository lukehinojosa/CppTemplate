// Made from lit_plain_mist_capsules_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. 3bf4d412406892c3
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
    float _1130;
    _1130 = 0.0;
    float _1131;
    int _1133 = 0;
    for (;;)
    {
        bool _1143;
        if (_1133 < 16)
        {
            _1143 = _1133 < capsuleCount;
        }
        else
        {
            _1143 = false;
        }
        if (_1143)
        {
            vec3 _1148 = capsuleBodies[_1133].xyz - pass_TEXCOORD0;
            if (dot(_1148, _1148) > (capsuleBodies[_1133].w * capsuleBodies[_1133].w))
            {
                _1131 = _1130;
                int _1134 = _1133 + 1;
                _1130 = _1131;
                _1133 = _1134;
                continue;
            }
            int _1158 = int(capsuleParts[_1133].x);
            int _1161 = int(capsuleParts[_1133].y);
            float _1163;
            _1163 = _1130;
            float _1164;
            int _1166 = _1158;
            for (;;)
            {
                bool _1175;
                if (_1166 < (_1158 + _1161))
                {
                    _1175 = _1166 < 96;
                }
                else
                {
                    _1175 = false;
                }
                if (_1175)
                {
                    vec3 _1185 = ((capsuleFrom[_1166].xyz + capsuleTo[_1166].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1185, _1185) < (capsuleTo[_1166].w * capsuleTo[_1166].w))
                    {
                        vec3 _1194 = capsuleFrom[_1166].xyz - pass_TEXCOORD0;
                        vec3 _1195 = capsuleTo[_1166].xyz - pass_TEXCOORD0;
                        vec3 _1196 = _1195 - _1194;
                        float _1198 = max(dot(_1196, _1196), 9.9999999392252902907785028219223e-09);
                        float _1201 = (-dot(_1194, _1196)) / _1198;
                        vec3 _1204 = _1194 + (_1196 * clamp(_1201, 0.0, 1.0));
                        float _1206 = max(length(_1204), capsuleFrom[_1166].w);
                        float _1211 = inversesqrt(_1198);
                        vec3 _1212 = _1196 * _1211;
                        float _1214 = max(length(_1194), capsuleFrom[_1166].w);
                        float _1216 = max(length(_1195), capsuleFrom[_1166].w);
                        float _1242 = capsuleTo[_1166].w - ((0.5 * _1198) * _1211);
                        _1164 = _1163 + ((clamp((((dot(_950, _1194) / _1214) + (dot(_950, _1195) / _1216)) + ((2.0 * dot(_950, _1204)) / _1206)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1206) * _1206) / max(_1242 * _1242, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1166].w * capsuleFrom[_1166].w) / (_1206 * _1206)) + (((0.6366198062896728515625 * capsuleFrom[_1166].w) / max(length(_1194 + (_1196 * _1201)), capsuleFrom[_1166].w)) * abs((dot(_1195, _1212) / _1216) - (dot(_1194, _1212) / _1214)))));
                    }
                    else
                    {
                        _1164 = _1163;
                    }
                    _1163 = _1164;
                    _1166++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1131 = _1163;
            int _1134 = _1133 + 1;
            _1130 = _1131;
            _1133 = _1134;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1256 = (_895 * mix(surfaceRaise.y, 1.0, _757)) * exp(-_1130);
    vec3 _1306;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1265 = _1106 * _1106;
            _1306 = (((ambientCube[int(_1106.x < 0.0)] * _1265.x) + (ambientCube[(_1106.y < 0.0) ? 3 : 2] * _1265.y)) + (ambientCube[(_1106.z < 0.0) ? 5 : 4] * _1265.z)).xyz;
            break;
        }
        float _1294 = _1106.y;
        _1306 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1294, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1025, 0.0199999995529651641845703125 + _1025, _1294)));
        break;
    } while(false);
    vec3 _1310 = (((_1100 * (1.0 + surfaceMoreSky)) * _1015) + ((_1306 * _1099) * ((_1022 * _1119.x) + vec3(_1119.y * clamp(50.0 * _1022.y, 0.0, 1.0))))) * _1256;
    vec3 _1342;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1316 = -_950;
        _1342 = _1310 + ((((((ambientCube[int(_1316.x < 0.0)] * _1033) + (ambientCube[(_1316.y < 0.0) ? 3 : 2] * _1040)) + (ambientCube[(_1316.z < 0.0) ? 5 : 4] * _1048)).xyz * surfaceGlow.w) * _1015) * _1256);
    }
    else
    {
        _1342 = _1310;
    }
    vec3 _1834;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1357;
        int _1362;
        float _1588;
        do
        {
            _1357 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1358 = dFdx(_1357);
            vec3 _1359 = dFdy(_1357);
            vec3 _1360 = _1357 + _756;
            _1362 = shadowsEnabled;
            if (_1362 == 0)
            {
                _1588 = 0.0;
                break;
            }
            if (_329 <= 0.0)
            {
                _1588 = 1.0;
                break;
            }
            float _1369 = _1360.z;
            if (_1369 > 1.0)
            {
                _1588 = 0.0;
                break;
            }
            float _1376 = 1.0 - (32.0 * shadowTexel);
            vec2 _1380 = _1360.xy - vec2(0.5);
            vec2 _1385 = abs((_1380 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1389 = max(_1385.x, _1385.y) * 2.0;
            bool _1396;
            if (_1389 >= _1376)
            {
                _1396 = shadowCount > 1;
            }
            else
            {
                _1396 = false;
            }
            int _1397 = int(_1396);
            bool _1398 = false;
            bool _1399 = true;
            float _1415;
            if (!_1396)
            {
                _1415 = _1389;
            }
            else
            {
                vec2 _1410 = abs((_1380 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1415 = max(_1410.x, _1410.y) * 2.0;
            }
            if (_1415 >= _1376)
            {
                _1588 = 0.0;
                break;
            }
            float _1424 = _1358.x;
            float _1425 = _1359.y;
            float _1427 = _1358.y;
            float _1428 = _1359.x;
            float _1431 = _1358.z;
            float _1433 = _1359.z;
            vec3 _1463 = vec3(_1358.xy * shadowAreas[_1397].x, _1431);
            vec3 _1468 = vec3(_1359.xy * shadowAreas[_1397].x, _1433);
            int _1471 = 0;
            int _1472 = 0;
            float _1478 = shadowTexel * 0.75;
            float _1479 = _1369 - ((shadowTexelDepth / shadowAreas[_1397].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_329 * _329, 1.0)) / _329, ((length(vec2((_1431 * _1425) - (_1427 * _1433), (_1424 * _1433) - (_1431 * _1428))) / max(abs((_1424 * _1425) - (_1427 * _1428)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1485 = abs(_1463.xy) + abs(_1468.xy);
            float _1489 = max(max(_1485.x, _1485.y), 1.0000000116860974230803549289703e-07);
            float _1492 = min(1.0, (10.0 * shadowTexel) / _1489);
            float _1493 = 0.560000002384185791015625 * _1492;
            vec3 _1494 = _1463 * _1493;
            float _1495 = 0.189999997615814208984375 * _1492;
            vec3 _1496 = _1463 * _1495;
            vec3 _1497 = _1468 * _1493;
            vec3 _1498 = _1468 * _1495;
            float _1500 = shadowTexel * (-0.75);
            vec3 _1502 = (_1496 + _1497) + vec3(_1500, _1500, 0.0);
            vec2 _1506 = vec2(float(_1397 - 2 * (_1397 / 2)), 0.0) + vec3(((_1380 * shadowAreas[_1397].x) + vec2(0.5)) + shadowAreas[_1397].yz, _1479).xy;
            vec3 _1519 = (_1494 - _1498) + vec3(_1478, _1500, 0.0);
            vec3 _1533 = (_1498 - _1494) + vec3(_1500, _1478, 0.0);
            vec3 _1547 = (vec3(_1478, _1478, 0.0) - _1496) - _1497;
            float _1560 = 2.5 * shadowTexel;
            float _1571 = clamp(((((((textureLod(shadowMap, vec3((_1506 + _1502.xy) * shadowSpace, _1479 + min(_1502.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1506 + _1519.xy) * shadowSpace, _1479 + min(_1519.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1506 + _1533.xy) * shadowSpace, _1479 + min(_1533.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1506 + _1547.xy) * shadowSpace, _1479 + min(_1547.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1560 / clamp(1.5 * _1489, shadowTexel * 0.3125, _1560), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1572 = 2;
            int _1573 = 1;
            float _1587;
            if ((_1396 ? 2 : 1) < shadowCount)
            {
                _1587 = 1.0 - _1571;
            }
            else
            {
                _1587 = (1.0 - _1571) * clamp((_1376 - _1415) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1588 = _1587;
            break;
        } while(false);
        float _1589 = 1.0 - _1588;
        bool _1596;
        if (_1362 != 0)
        {
            _1596 = shadowCount == 0;
        }
        else
        {
            _1596 = true;
        }
        bool _1602;
        if (!_1596)
        {
            _1602 = _1357.z > 1.0;
        }
        else
        {
            _1602 = true;
        }
        bool _1627;
        if (!_1602)
        {
            int _1608 = shadowCount - 1;
            vec2 _1617 = abs(((_1357.xy - vec2(0.5)) * shadowAreas[_1608].x) + shadowAreas[_1608].yz);
            _1627 = (max(_1617.x, _1617.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1627 = true;
        }
        float _1751;
        if (_1627)
        {
            float _1633 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1635;
            _1635 = 1.0;
            float _1636;
            int _1638 = 0;
            for (;;)
            {
                bool _1648;
                if (_1638 < 16)
                {
                    _1648 = _1638 < capsuleCount;
                }
                else
                {
                    _1648 = false;
                }
                if (_1648)
                {
                    vec3 _1653 = capsuleBodies[_1638].xyz - pass_TEXCOORD0;
                    vec3 _1657 = _1653 - (_328 * clamp(dot(_1653, _328), 0.0, 10000.0));
                    if (dot(_1657, _1657) > (capsuleParts[_1638].z * capsuleParts[_1638].z))
                    {
                        _1636 = _1635;
                        int _1639 = _1638 + 1;
                        _1635 = _1636;
                        _1638 = _1639;
                        continue;
                    }
                    int _1667 = int(capsuleParts[_1638].x);
                    int _1670 = int(capsuleParts[_1638].y);
                    float _1672;
                    _1672 = _1635;
                    float _1673;
                    int _1675 = _1667;
                    for (;;)
                    {
                        bool _1684;
                        if (_1675 < (_1667 + _1670))
                        {
                            _1684 = _1675 < 96;
                        }
                        else
                        {
                            _1684 = false;
                        }
                        if (_1684)
                        {
                            float _1749;
                            do
                            {
                                vec3 _1692 = capsuleFrom[_1675].xyz - pass_TEXCOORD0;
                                vec3 _1696 = capsuleTo[_1675].xyz - capsuleFrom[_1675].xyz;
                                float _1698 = max(dot(_1696, _1696), 9.9999999392252902907785028219223e-09);
                                float _1699 = dot(_328, _1696);
                                float _1701 = dot(_1696, _1692);
                                float _1703 = _1698 - (_1699 * _1699);
                                vec3 _1708 = _1692 + (_1696 * clamp((-_1701) / _1698, 0.0, 1.0));
                                if (dot(_1708, _1708) < ((2.25 * capsuleFrom[_1675].w) * capsuleFrom[_1675].w))
                                {
                                    _1749 = 1.0;
                                    break;
                                }
                                float _1724;
                                if (_1703 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1724 = clamp(((dot(_328, _1692) * _1698) - (_1699 * _1701)) / _1703, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1724 = 0.0;
                                }
                                vec3 _1730 = _1692 + (_1696 * clamp(((_1699 * _1724) - _1701) / _1698, 0.0, 1.0));
                                float _1732 = clamp(dot(_328, _1730), 0.0, 10000.0);
                                float _1733 = max(_1732, capsuleFrom[_1675].w);
                                float _1737 = length(_1730 - (_328 * _1732)) / _1733;
                                float _1738 = capsuleFrom[_1675].w / _1733;
                                _1749 = 1.0 - clamp((min(_1737 + _1738, _1633) - max(_1737 - _1738, -_1633)) / (2.0 * _1633), 0.0, 1.0);
                                break;
                            } while(false);
                            _1673 = _1672 * _1749;
                            _1672 = _1673;
                            _1675++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1636 = _1672;
                    int _1639 = _1638 + 1;
                    _1635 = _1636;
                    _1638 = _1639;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1751 = _1589 * _1635;
        }
        else
        {
            _1751 = _1589;
        }
        float _1753 = dot(_950, _328);
        vec3 _1756 = normalize(_328 + _854);
        vec3 _1757 = cross(_950, _1756);
        float _1759 = clamp(dot(_328, _1756), 0.0, 1.0);
        float _1762 = clamp(dot(_950, _1756), 0.0, 1.0) * _1026;
        float _1766 = _1026 / (dot(_1757, _1757) + (_1762 * _1762));
        float _1830;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1830 = 1.0;
                break;
            }
            vec2 _1807 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1809 = abs(_1807 - vec2(0.5));
            _1830 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1807, 0.0).x, clamp((0.5 - max(_1809.x, _1809.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1834 = _1342 + ((((sunColor * clamp(_1753, 0.0, 1.0)) * (_1015 + (_1022 * min((_1766 * _1766) / (max(_1759 * _1759, 0.100000001490116119384765625) * ((_1026 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1015) * (surfaceGlow.w * clamp(-_1753, 0.0, 1.0)))) * ((_1751 * _755) * _1830));
    }
    else
    {
        _1834 = _1342;
    }
    vec3 _1836;
    _1836 = _1834;
    vec3 _1837;
    int _1839 = 0;
    for (;;)
    {
        bool _1849;
        if (_1839 < 32)
        {
            _1849 = _1839 < lightCount;
        }
        else
        {
            _1849 = false;
        }
        if (_1849)
        {
            vec3 _1854 = lightPlace[_1839].xyz - pass_TEXCOORD0;
            float _1855 = dot(_1854, _1854);
            float _1858 = lightPlace[_1839].w * lightPlace[_1839].w;
            if (_1855 < _1858)
            {
                int _1870 = int(lightColor[_1839].w) & 3;
                vec3 _1883;
                if (_1870 >= 2)
                {
                    _1883 = _1854 + (lightSide[_1839].xyz * clamp((-dot(_1854, lightSide[_1839].xyz)) / max(dot(lightSide[_1839].xyz, lightSide[_1839].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1883 = _1854;
                }
                float _1884 = dot(_1883, _1883);
                vec3 _1887 = _1883 * inversesqrt(max(_1884, 9.9999999747524270787835121154785e-07));
                float _1888 = _1855 / _1858;
                float _1891 = clamp(1.0 - (_1888 * _1888), 0.0, 1.0);
                float _1897 = (_1891 * _1891) / max(_1884, max(lightAim[_1839].w * lightAim[_1839].w, 0.00999999977648258209228515625));
                float _1921;
                if (_1870 == 1)
                {
                    float _1909 = clamp((dot(-_1887, lightAim[_1839].xyz) - lightSide[_1839].x) * lightSide[_1839].y, 0.0, 1.0);
                    _1921 = _1897 * (_1909 * _1909);
                }
                else
                {
                    float _1920;
                    if (_1870 == 2)
                    {
                        _1920 = _1897 * clamp(-dot(_1887, lightAim[_1839].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1920 = _1897;
                    }
                    _1921 = _1920;
                }
                bvec3 _1930 = bvec3((int(lightColor[_1839].w) & 64) != 0);
                vec3 _1935 = normalize(_1887 + _854);
                vec3 _1936 = cross(_950, _1935);
                float _1938 = clamp(dot(_1887, _1935), 0.0, 1.0);
                float _1941 = clamp(dot(_950, _1935), 0.0, 1.0) * _1026;
                float _1945 = _1026 / (dot(_1936, _1936) + (_1941 * _1941));
                vec3 _1957 = (min(lightColor[_1839].xyz * _1921, vec3(1000.0)) * clamp(dot(_950, _1887), 0.0, 1.0)) * (vec3(_1930.x ? vec3(0.0).x : _1015.x, _1930.y ? vec3(0.0).y : _1015.y, _1930.z ? vec3(0.0).z : _1015.z) + (_1022 * min((_1945 * _1945) / (max(_1938 * _1938, 0.100000001490116119384765625) * ((_1026 * 4.0) + 2.0)), 64.0)));
                bool _1963;
                if (lightColor[_1839].w >= 128.0)
                {
                    _1963 = any(greaterThan(_1957, vec3(0.0)));
                }
                else
                {
                    _1963 = false;
                }
                vec3 _2092;
                if (_1963)
                {
                    float _1967 = max(length(_1854), 0.001000000047497451305389404296875);
                    vec3 _1969 = _1854 / vec3(_1967);
                    float _1974 = max(max(lightAim[_1839].w, 0.0199999995529651641845703125) / _1967, 0.00200000009499490261077880859375);
                    float _1976;
                    _1976 = 1.0;
                    float _1977;
                    int _1979 = 0;
                    for (;;)
                    {
                        bool _1989;
                        if (_1979 < 16)
                        {
                            _1989 = _1979 < capsuleCount;
                        }
                        else
                        {
                            _1989 = false;
                        }
                        if (_1989)
                        {
                            vec3 _1994 = capsuleBodies[_1979].xyz - pass_TEXCOORD0;
                            vec3 _1998 = _1994 - (_1969 * clamp(dot(_1994, _1969), 0.0, _1967));
                            if (dot(_1998, _1998) > (capsuleParts[_1979].z * capsuleParts[_1979].z))
                            {
                                _1977 = _1976;
                                int _1980 = _1979 + 1;
                                _1976 = _1977;
                                _1979 = _1980;
                                continue;
                            }
                            int _2008 = int(capsuleParts[_1979].x);
                            int _2011 = int(capsuleParts[_1979].y);
                            float _2013;
                            _2013 = _1976;
                            float _2014;
                            int _2016 = _2008;
                            for (;;)
                            {
                                bool _2025;
                                if (_2016 < (_2008 + _2011))
                                {
                                    _2025 = _2016 < 96;
                                }
                                else
                                {
                                    _2025 = false;
                                }
                                if (_2025)
                                {
                                    float _2090;
                                    do
                                    {
                                        vec3 _2033 = capsuleFrom[_2016].xyz - pass_TEXCOORD0;
                                        vec3 _2037 = capsuleTo[_2016].xyz - capsuleFrom[_2016].xyz;
                                        float _2039 = max(dot(_2037, _2037), 9.9999999392252902907785028219223e-09);
                                        float _2040 = dot(_1969, _2037);
                                        float _2042 = dot(_2037, _2033);
                                        float _2044 = _2039 - (_2040 * _2040);
                                        vec3 _2049 = _2033 + (_2037 * clamp((-_2042) / _2039, 0.0, 1.0));
                                        if (dot(_2049, _2049) < ((2.25 * capsuleFrom[_2016].w) * capsuleFrom[_2016].w))
                                        {
                                            _2090 = 1.0;
                                            break;
                                        }
                                        float _2065;
                                        if (_2044 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2065 = clamp(((dot(_1969, _2033) * _2039) - (_2040 * _2042)) / _2044, 0.0, _1967);
                                        }
                                        else
                                        {
                                            _2065 = 0.0;
                                        }
                                        vec3 _2071 = _2033 + (_2037 * clamp(((_2040 * _2065) - _2042) / _2039, 0.0, 1.0));
                                        float _2073 = clamp(dot(_1969, _2071), 0.0, _1967);
                                        float _2074 = max(_2073, capsuleFrom[_2016].w);
                                        float _2078 = length(_2071 - (_1969 * _2073)) / _2074;
                                        float _2079 = capsuleFrom[_2016].w / _2074;
                                        _2090 = 1.0 - clamp((min(_2078 + _2079, _1974) - max(_2078 - _2079, -_1974)) / (2.0 * _1974), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2014 = _2013 * _2090;
                                    _2013 = _2014;
                                    _2016++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1977 = _2013;
                            int _1980 = _1979 + 1;
                            _1976 = _1977;
                            _1979 = _1980;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2092 = _1957 * _1976;
                }
                else
                {
                    _2092 = _1957;
                }
                _1837 = _1836 + _2092;
            }
            else
            {
                _1837 = _1836;
            }
            _1836 = _1837;
            _1839++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2112;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2105 = textureLod(texture5, _814, _321).xyz;
        _2112 = surfaceGlow.xyz * (_2105 * ((_2105 * ((_2105 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2112 = surfaceGlow.xyz;
    }
    vec3 _2116 = (_1836 + _2112) * exposure;
    vec3 _2191;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2191 = _2116;
            break;
        }
        vec3 _2126 = pass_TEXCOORD0 - viewPos;
        float _2128 = max(length(_2126), 0.001000000047497451305389404296875);
        float _2130 = dot(_2126, _327) / _2128;
        float _2133 = airAhead * airAhead;
        float _2139 = inversesqrt(max((1.0 + _2133) - ((2.0 * airAhead) * _2130), 9.9999997473787516355514526367188e-05));
        float _2168 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2171 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2172 = _2171 - _2168;
        float _2186;
        if (abs(_2172) > 0.001000000047497451305389404296875)
        {
            _2186 = (exp(-_2168) - exp(-_2171)) / _2172;
        }
        else
        {
            _2186 = exp(-_2168);
        }
        _2191 = mix(((airEven * (1.0 + (_2130 * _2130))) + (airForward * ((((1.0 - _2133) * _2139) * _2139) * _2139))) + airAround, _2116, exp((-airHides) * (_2128 * _2186)));
        break;
    } while(false);
    vec3 _2229;
    if (isUnbounded != 0)
    {
        _2229 = _2191;
    }
    else
    {
        vec3 _2228;
        do
        {
            float _2204 = max(_2191.x, max(_2191.y, _2191.z));
            if (_2204 < 0.7599999904632568359375)
            {
                _2228 = _2191;
                break;
            }
            float _2210 = 1.0 - (0.0576000027358531951904296875 / (_2204 + (-0.519999980926513671875)));
            _2228 = mix(mix(vec3(_2210), (_2191 * _2210) / vec3(_2204), vec3(1.0 / ((0.1500000059604644775390625 * (_2204 - _2210)) + 1.0))), mix(_2191, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2191, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2191)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2229 = _2228;
    }
    bool _2234;
    vec3 _2252;
    do
    {
        _2234 = mistAhead.w <= 0.0;
        if (_2234)
        {
            _2252 = viewPos;
            break;
        }
        vec3 _2239 = pass_TEXCOORD0 - mistEye;
        _2252 = mistEye + (_2239 * min(1.0 / max(dot(_2239, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2324;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2324 = _2229;
            break;
        }
        vec3 _2260 = pass_TEXCOORD0 - _2252;
        float _2265 = sqrt(dot(_2260, _2260) * dot(_327.xz, _327.xz));
        float _2274;
        if (_2265 > 9.9999997473787516355514526367188e-05)
        {
            _2274 = clamp(dot(_2260.xz, _327.xz) / _2265, 0.0, 1.0);
        }
        else
        {
            _2274 = 0.0;
        }
        float _2301 = max((_2252.y - fogFloor) * fogThinning, -4.0);
        float _2304 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2305 = _2304 - _2301;
        float _2319;
        if (abs(_2305) > 0.001000000047497451305389404296875)
        {
            _2319 = (exp(-_2301) - exp(-_2304)) / _2305;
        }
        else
        {
            _2319 = exp(-_2301);
        }
        _2324 = mix(mix(fogColor, fogSunColor, vec3(_2274)) + (fogGlow * pow(clamp(dot(normalize(_2260), _327), 0.0, 1.0), 12.0)), _2229, vec3(exp(((-fogThickness) * length(_2260)) * _2319)));
        break;
    } while(false);
    vec3 _2458;
    do
    {
        if (_2234)
        {
            _2458 = _2324;
            break;
        }
        vec3 _2331 = pass_TEXCOORD0 - mistEye;
        float _2335 = dot(_2331, mistAhead.xyz);
        vec2 _2349 = vec2(0.5) + ((vec2(dot(_2331, mistAcross.xyz), dot(_2331, mistUpward.xyz)) * 0.5) / vec2(max(_2335, 9.9999997473787516355514526367188e-05)));
        float _2357 = sqrt(clamp(_2335 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2360 = floor(_2357 + (-0.5));
        float _2361 = (_2357 - 1.0) - _2360;
        float _2362 = _2360 - 1.0;
        vec4 _2387;
        do
        {
            if (_2362 < 0.0)
            {
                _2387 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2377 = mistTile.xy * 0.5;
            _2387 = textureLod(mistMap, (vec2(_2362 - mistTile.z * trunc(_2362 / mistTile.z), floor(_2362 / mistTile.z)) + clamp(_2349, _2377, vec2(1.0) - _2377)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2388 = 0.5 - _2361;
        float _2394 = min(_2360 + 1.0, mistUpward.w - 1.0);
        vec4 _2419;
        do
        {
            if (_2394 < 0.0)
            {
                _2419 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2409 = mistTile.xy * 0.5;
            _2419 = textureLod(mistMap, (vec2(_2394 - mistTile.z * trunc(_2394 / mistTile.z), floor(_2394 / mistTile.z)) + clamp(_2349, _2409, vec2(1.0) - _2409)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2420 = 0.5 + _2361;
        vec4 _2448;
        do
        {
            if (_2360 < 0.0)
            {
                _2448 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2438 = mistTile.xy * 0.5;
            _2448 = textureLod(mistMap, (vec2(_2360 - mistTile.z * trunc(_2360 / mistTile.z), floor(_2360 / mistTile.z)) + clamp(_2349, _2438, vec2(1.0) - _2438)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2453 = ((_2387 * ((0.5 * _2388) * _2388)) + (_2448 * (0.75 - (_2361 * _2361)))) + (_2419 * ((0.5 * _2420) * _2420));
        _2458 = (_2324 * _2453.w) + _2453.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2458, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _843.w);
    gl_FragDepth = _758;
}
