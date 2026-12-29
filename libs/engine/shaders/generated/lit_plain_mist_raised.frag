// Made from lit_plain_mist_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. 06eefe726b3736da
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
    vec3 _313;
    vec3 _316;
    vec3 _317;
    float _318;
    vec2 _276 = dFdx(pass_TEXCOORD1);
    vec2 _277 = dFdy(pass_TEXCOORD1);
    float _280 = _276.x;
    float _281 = _277.y;
    float _283 = _276.y;
    float _284 = _277.x;
    float _289 = max(sqrt(abs((_280 * _281) - (_283 * _284))), 9.9999999392252902907785028219223e-09);
    float _294 = max(log2(_289 * surfaceRaise.w), 0.0);
    vec2 _301 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_289 * 1.5)))));
    float _306 = fract(52.98291778564453125 * fract(dot(_301 - vec2(4096.0) * trunc(_301 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _310 = floor(max(_294 - 0.5, 0.0) + _306);
    float _744;
    vec3 _745;
    float _746;
    float _747;
    vec2 _748;
    do
    {
        _313 = normalize(pass_TEXCOORD3);
        float _314 = length(pass_TEXCOORD6);
        _316 = sunDirection;
        _317 = normalize(_316);
        _318 = dot(_317, _313);
        float _324 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _314);
        vec3 _326 = pass_TEXCOORD6 / vec3(_314);
        float _327 = dot(_326, _313);
        float _328 = max(_327, 0.119999997317790985107421875);
        float _333 = _324 * mix(1.0, 0.4000000059604644775390625, smoothstep(3.0, 12.0, _314 / sqrt(_328)));
        float _404;
        SPIRV_CROSS_BRANCH
        if (_333 < 1.0)
        {
            vec2 _393;
            do
            {
                if (surfaceDetail.y <= 1.0)
                {
                    _393 = pass_TEXCOORD1;
                    break;
                }
                vec2 _346 = floor(pass_TEXCOORD1);
                vec4 _352 = vec4(_346, _346 + vec2(1.0));
                uvec4 _358 = uvec4(_352 - (floor(_352 / vec4(surfaceDetail.y)) * surfaceDetail.y));
                uvec4 _363 = (_358.xzxz * uvec4(2654435761u)) + (_358.yyww * uvec4(2246822519u));
                uvec4 _366 = (_363 ^ (_363 >> uvec4(15u))) * uvec4(739982445u);
                uint _382 = (2u * ((((_366.x >> 31u) + ((_366.y >> 31u) << 1u)) + ((_366.z >> 31u) << 2u)) + ((_366.w >> 31u) << 3u))) & 31u;
                _393 = ((vec2(float((825968358u >> _382) & 3u), float((259139418u >> _382) & 3u)) + pass_TEXCOORD1) - _346) * 0.25;
                break;
            } while(false);
            _404 = textureLod(texture2, _393, _310).w / max(textureLod(texture2, pass_TEXCOORD1, 20.0).w, 0.0500000007450580596923828125);
        }
        else
        {
            _404 = 1.0;
        }
        float _408 = clamp(1.0 + (1.5 * (_404 - 1.0)), 0.300000011920928955078125, 1.7000000476837158203125);
        float _409 = 1.39999997615814208984375 * _408;
        float _412 = (1.39999997615814208984375 * mix(0.75, 1.10000002384185791015625, clamp(_318, 0.0, 1.0))) * _408;
        if (_324 <= 0.0)
        {
            _744 = _412;
            _745 = vec3(0.0);
            _746 = _409;
            _747 = gl_FragCoord.z;
            _748 = pass_TEXCOORD1;
            break;
        }
        vec3 _416 = dFdx(pass_TEXCOORD0);
        vec3 _417 = dFdy(pass_TEXCOORD0);
        float _420 = surfaceRaise.x * _324;
        vec3 _424 = (_326 - (_313 * _327)) * (_420 / _328);
        float _425 = dot(_416, _416);
        float _426 = dot(_416, _417);
        float _427 = dot(_417, _417);
        float _431 = max((_425 * _427) - (_426 * _426), 1.0000000031710768509710513471353e-30);
        float _432 = dot(_424, _416);
        float _434 = dot(_424, _417);
        vec2 _444 = (_276 * (((_427 * _432) - (_426 * _434)) / _431)) + (_277 * (((_425 * _434) - (_426 * _432)) / _431));
        vec2 _451 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _456 = dot(_451, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _461 = dot(vec2(-_451.y, _451.x), pass_TEXCOORD0.xz);
        vec3 _483 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _456) + (0.100000001490116119384765625 * _461))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _456) - (0.23000000417232513427734375 * _461)) + 1.7000000476837158203125)))));
        vec3 _486 = _483 - (_313 * dot(_483, _313));
        float _487 = dot(_486, _416);
        float _489 = dot(_486, _417);
        vec2 _500 = ((_276 * (((_427 * _487) - (_426 * _489)) / _431)) + (_277 * (((_425 * _489) - (_426 * _487)) / _431))) * _324;
        float _517 = floor(max((0.5 * (max(log2(max(min(length(_276), length(_277)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _294)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _306);
        int _524 = int(max(surfaceBend.w * clamp(2.0 / _314, 0.0, 1.0), 3.0));
        float _529 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _313)) / max(_420, 9.9999997473787516355514526367188e-06), 1.0);
        float _530 = length(_444);
        float _536 = 24.0 / max((_530 + (2.0 * length(_500))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _540 = ((_530 * surfaceDetail.w) / exp2(_517)) * 1.39999997615814208984375;
        float _545 = 0.5 * float((_524 - 1) * (_524 + 2));
        float _550;
        _550 = _529;
        float _548;
        float _552;
        int _554;
        float _556;
        float _613;
        float _614;
        float _615;
        float _547 = _545;
        float _551 = _529;
        int _553 = 0;
        float _555 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_553 < _524)
            {
                vec4 _572 = textureLod(texture1, ((pass_TEXCOORD1 + (_444 * _551)) - ((_500 * _551) * _551)) / vec2(surfaceDetail.y), _517);
                _556 = clamp(sqrt((_550 - _551) * _540) - 1.0, 0.0, 1.0);
                if ((_572.w + ((_572.w * (1.0 - _572.w)) * _556)) >= _551)
                {
                    _613 = _556;
                    _614 = _572.w;
                    _615 = _551;
                    break;
                }
                vec3 _590 = min(max(vec3(_551) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _572.xyz * _536);
                _554 = _553 + 1;
                float _609;
                if (_554 < _524)
                {
                    _609 = max(_551 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_553 + 2) * (0.5 + _306)) / _547, 1.0);
                }
                else
                {
                    _609 = _551;
                }
                _552 = _551 - max(max(_590.x, max(_590.y, _590.z)), _609);
                _548 = _547 - float(_553 + 2);
                _547 = _548;
                _550 = _551;
                _551 = _552;
                _553 = _554;
                _555 = _556;
                continue;
            }
            else
            {
                _613 = _555;
                _614 = 0.0;
                _615 = 0.0;
                break;
            }
        }
        float _620;
        float _622;
        _620 = _614;
        _622 = _615;
        float _617 = _550;
        int _624 = 0;
        SPIRV_CROSS_LOOP
        for (; _624 < 2; )
        {
            float _628 = _617 + _622;
            float _629 = 0.5 * _628;
            vec4 _642 = textureLod(texture1, ((pass_TEXCOORD1 + (_444 * _629)) - ((_500 * _629) * _629)) / vec2(surfaceDetail.y), _517);
            float _643 = _642.w;
            bool _648 = (_643 + ((_643 * (1.0 - _643)) * _613)) >= _629;
            _617 = _648 ? _617 : _629;
            _620 = _648 ? _643 : _620;
            _622 = _648 ? _629 : _622;
            _624++;
            continue;
        }
        vec2 _650 = pass_TEXCOORD1 + (_444 * _622);
        float _651 = min(_620, _622);
        int _653 = max((_524 / 5), 1);
        float _717;
        do
        {
            bool _660;
            if (_318 > 0.0199999995529651641845703125)
            {
                _660 = _651 > 0.980000019073486328125;
            }
            else
            {
                _660 = true;
            }
            if (_660)
            {
                _717 = 1.0;
                break;
            }
            vec3 _664 = _317 - (_313 * _318);
            vec3 _666 = _664 * (surfaceRaise.x / _318);
            float _667 = dot(_666, _416);
            float _669 = dot(_666, _417);
            vec2 _679 = (_276 * (((_427 * _667) - (_426 * _669)) / _431)) + (_277 * (((_425 * _669) - (_426 * _667)) / _431));
            float _685 = min(1.0 - _651, (0.5 * _318) / max(length(_664), 0.00999999977648258209228515625));
            float _687;
            _687 = 0.0;
            SPIRV_CROSS_LOOP
            for (int _690 = 1; _690 <= _653; )
            {
                float _697 = (_685 * float(_690)) / float(_653);
                float _698 = _651 + _697;
                _687 = max(_687, clamp((textureLod(texture1, ((_650 + (_679 * _697)) - ((_500 * _698) * _698)) / vec2(surfaceDetail.y), _517).w - _698) * 3.0, 0.0, 1.0));
                _690++;
                continue;
            }
            _717 = 1.0 - _687;
            break;
        } while(false);
        float _729 = min(((0.5 * (_651 + _622)) * _420) / (_328 * _314), 0.89999997615814208984375);
        float _730 = 0.5 * _729;
        _744 = mix(_412, _717 * mix(surfaceRaise.y, 1.10000002384185791015625, _651), _333);
        _745 = pass_TEXCOORD7 * _730;
        _746 = mix(_409, _651, _333);
        _747 = gl_FragCoord.z + (((_730 / (1.0 - _729)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _748 = _650 - ((_500 * _622) * _622);
        break;
    } while(false);
    vec2 _803;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _803 = _748;
            break;
        }
        vec2 _756 = floor(_748);
        vec4 _762 = vec4(_756, _756 + vec2(1.0));
        uvec4 _768 = uvec4(_762 - (floor(_762 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _773 = (_768.xzxz * uvec4(2654435761u)) + (_768.yyww * uvec4(2246822519u));
        uvec4 _776 = (_773 ^ (_773 >> uvec4(15u))) * uvec4(739982445u);
        uint _792 = (2u * ((((_776.x >> 31u) + ((_776.y >> 31u) << 1u)) + ((_776.z >> 31u) << 2u)) + ((_776.w >> 31u) << 3u))) & 31u;
        _803 = ((vec2(float((825968358u >> _792) & 3u), float((259139418u >> _792) & 3u)) + _748) - _756) * 0.25;
        break;
    } while(false);
    vec4 _807 = textureLod(texture0, _803, _310);
    vec3 _812 = textureLod(texture0, _803, 20.0).xyz;
    vec4 _832 = (vec4(max(_812 + ((_807.xyz - _812) * (1.0 + clamp((_294 - 1.5) * 0.25, 0.0, 1.0))), _812 * 0.300000011920928955078125), _807.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _833 = _832.xyz;
    vec3 _838 = _833 * ((_833 * ((_833 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _843 = normalize(pass_TEXCOORD6);
    float _845 = clamp(5.0 - _294, 0.0, 1.0);
    float _858;
    if ((surfaceMaps & 1) != 0)
    {
        _858 = surfaceNumbers.x * textureLod(texture1, _803, _310).x;
    }
    else
    {
        _858 = surfaceNumbers.x;
    }
    bool _864;
    if ((surfaceMaps & 4) != 0)
    {
        _864 = _845 > 0.0;
    }
    else
    {
        _864 = false;
    }
    float _874;
    if (_864)
    {
        _874 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _803, _310).x, _845);
    }
    else
    {
        _874 = surfaceNumbers.y;
    }
    float _884;
    if ((surfaceMaps & 8) != 0)
    {
        _884 = textureLod(texture4, _803, _310).x;
    }
    else
    {
        _884 = 1.0;
    }
    float _888 = _884 * mix(surfaceRaise.y, 1.0, _746);
    bool _894;
    if ((surfaceMaps & 2) != 0)
    {
        _894 = _845 > 0.0;
    }
    else
    {
        _894 = false;
    }
    vec3 _939;
    if (_894)
    {
        float _899 = surfaceNumbers.z * _845;
        vec3 _908 = ((textureLod(texture2, _803, _310).xyz * 2.0) - vec3(1.0)) * vec3(_899, _899, 1.0);
        vec3 _909 = dFdx(pass_TEXCOORD0);
        vec3 _911 = cross(dFdy(pass_TEXCOORD0), _313);
        vec3 _912 = cross(_313, _909);
        vec3 _915 = (_911 * _280) + (_912 * _284);
        vec3 _918 = (_911 * _283) + (_912 * _281);
        float _927 = inversesqrt(max(max(dot(_915, _915), dot(_918, _918)), 9.9999996826552253889678874634872e-21)) * ((dot(_909, _911) < 0.0) ? (-1.0) : 1.0);
        _939 = normalize((((_915 * _927) * _908.x) - ((_918 * _927) * _908.y)) + (_313 * _908.z));
    }
    else
    {
        _939 = _313;
    }
    vec3 _987;
    float _988;
    if (surfaceWetness > 0.0)
    {
        vec3 _945 = pass_TEXCOORD0 * 9.0;
        float _946 = _945.x;
        float _947 = _945.z;
        float _955 = _945.y;
        float _980 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_946 + (2.099999904632568359375 * sin(_947 * 0.699999988079071044921875))) + sin((_947 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_946 * 0.800000011920928955078125) + _955)))) + (0.5 * sin(((_946 + _947) * 2.900000095367431640625) + (_955 * 2.0)))) * 0.01200000010430812835693359375)));
        _987 = _838 * mix(1.0, 0.5, _980 * (1.0 - _858));
        _988 = mix(_874, min(_874, 0.180000007152557373046875), _980);
    }
    else
    {
        _987 = _838;
        _988 = _874;
    }
    float _989 = clamp(_988, 0.07999999821186065673828125, 1.0);
    vec3 _990 = dFdx(_939);
    vec3 _991 = dFdy(_939);
    float _996 = _989 * _989;
    float _1002 = sqrt(sqrt(clamp((_996 * _996) + min(0.25 * (dot(_990, _990) + dot(_991, _991)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1004 = _987 * (1.0 - _858);
    vec3 _1011 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _987, vec3(_858));
    float _1014 = _1002 * _1002;
    float _1015 = max(_1014, 0.02999999932944774627685546875);
    vec3 _1016 = _939 * _939;
    float _1022 = _1016.x;
    float _1029 = _1016.y;
    float _1037 = _1016.z;
    vec3 _1040 = (((ambientCube[int(_939.x < 0.0)] * _1022) + (ambientCube[(_939.y < 0.0) ? 3 : 2] * _1029)) + (ambientCube[(_939.z < 0.0) ? 5 : 4] * _1037)).xyz;
    float _1088;
    vec3 _1089;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1049 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1054 = _313 * _313;
        vec3 _1082 = ((_1049 * _1049) * bakedRange) * clamp(_1040 / max((((ambientCube[int(_313.x < 0.0)] * _1054.x) + (ambientCube[(_313.y < 0.0) ? 3 : 2] * _1054.y)) + (ambientCube[(_313.z < 0.0) ? 5 : 4] * _1054.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1088 = clamp(dot(_1082, vec3(0.333000004291534423828125)) / max(dot(_1040, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1089 = _1082;
    }
    else
    {
        _1088 = 1.0;
        _1089 = _1040;
    }
    vec3 _1095 = reflect(-_843, _939);
    vec4 _1097 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1002) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1098 = _1097.x;
    vec2 _1108 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1098 * _1098, exp2((-9.27999973297119140625) * max(dot(_939, _843), 0.001000000047497451305389404296875))) * _1098) + _1097.y)) + _1097.zw;
    vec3 _1167;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1126 = _1095 * _1095;
            _1167 = (((ambientCube[int(_1095.x < 0.0)] * _1126.x) + (ambientCube[(_1095.y < 0.0) ? 3 : 2] * _1126.y)) + (ambientCube[(_1095.z < 0.0) ? 5 : 4] * _1126.z)).xyz;
            break;
        }
        float _1155 = _1095.y;
        _1167 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1155, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1014, 0.0199999995529651641845703125 + _1014, _1155)));
        break;
    } while(false);
    vec3 _1171 = (((_1089 * (1.0 + surfaceMoreSky)) * _1004) + ((_1167 * _1088) * ((_1011 * _1108.x) + vec3(_1108.y * clamp(50.0 * _1011.y, 0.0, 1.0))))) * _888;
    vec3 _1203;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1177 = -_939;
        _1203 = _1171 + ((((((ambientCube[int(_1177.x < 0.0)] * _1022) + (ambientCube[(_1177.y < 0.0) ? 3 : 2] * _1029)) + (ambientCube[(_1177.z < 0.0) ? 5 : 4] * _1037)).xyz * surfaceGlow.w) * _1004) * _888);
    }
    else
    {
        _1203 = _1171;
    }
    vec3 _1533;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1449;
        do
        {
            vec3 _1218 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1219 = dFdx(_1218);
            vec3 _1220 = dFdy(_1218);
            vec3 _1221 = _1218 + _745;
            if (shadowsEnabled == 0)
            {
                _1449 = 0.0;
                break;
            }
            if (_318 <= 0.0)
            {
                _1449 = 1.0;
                break;
            }
            float _1230 = _1221.z;
            if (_1230 > 1.0)
            {
                _1449 = 0.0;
                break;
            }
            float _1237 = 1.0 - (32.0 * shadowTexel);
            vec2 _1241 = _1221.xy - vec2(0.5);
            vec2 _1246 = abs((_1241 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1250 = max(_1246.x, _1246.y) * 2.0;
            bool _1257;
            if (_1250 >= _1237)
            {
                _1257 = shadowCount > 1;
            }
            else
            {
                _1257 = false;
            }
            int _1258 = int(_1257);
            bool _1259 = false;
            bool _1260 = true;
            float _1276;
            if (!_1257)
            {
                _1276 = _1250;
            }
            else
            {
                vec2 _1271 = abs((_1241 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1276 = max(_1271.x, _1271.y) * 2.0;
            }
            if (_1276 >= _1237)
            {
                _1449 = 0.0;
                break;
            }
            float _1285 = _1219.x;
            float _1286 = _1220.y;
            float _1288 = _1219.y;
            float _1289 = _1220.x;
            float _1292 = _1219.z;
            float _1294 = _1220.z;
            vec3 _1324 = vec3(_1219.xy * shadowAreas[_1258].x, _1292);
            vec3 _1329 = vec3(_1220.xy * shadowAreas[_1258].x, _1294);
            int _1332 = 0;
            int _1333 = 0;
            float _1339 = shadowTexel * 0.75;
            float _1340 = _1230 - ((shadowTexelDepth / shadowAreas[_1258].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_318 * _318, 1.0)) / _318, ((length(vec2((_1292 * _1286) - (_1288 * _1294), (_1285 * _1294) - (_1292 * _1289))) / max(abs((_1285 * _1286) - (_1288 * _1289)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1346 = abs(_1324.xy) + abs(_1329.xy);
            float _1350 = max(max(_1346.x, _1346.y), 1.0000000116860974230803549289703e-07);
            float _1353 = min(1.0, (10.0 * shadowTexel) / _1350);
            float _1354 = 0.560000002384185791015625 * _1353;
            vec3 _1355 = _1324 * _1354;
            float _1356 = 0.189999997615814208984375 * _1353;
            vec3 _1357 = _1324 * _1356;
            vec3 _1358 = _1329 * _1354;
            vec3 _1359 = _1329 * _1356;
            float _1361 = shadowTexel * (-0.75);
            vec3 _1363 = (_1357 + _1358) + vec3(_1361, _1361, 0.0);
            vec2 _1367 = vec2(float(_1258 - 2 * (_1258 / 2)), 0.0) + vec3(((_1241 * shadowAreas[_1258].x) + vec2(0.5)) + shadowAreas[_1258].yz, _1340).xy;
            vec3 _1380 = (_1355 - _1359) + vec3(_1339, _1361, 0.0);
            vec3 _1394 = (_1359 - _1355) + vec3(_1361, _1339, 0.0);
            vec3 _1408 = (vec3(_1339, _1339, 0.0) - _1357) - _1358;
            float _1421 = 2.5 * shadowTexel;
            float _1432 = clamp(((((((textureLod(shadowMap, vec3((_1367 + _1363.xy) * shadowSpace, _1340 + min(_1363.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1367 + _1380.xy) * shadowSpace, _1340 + min(_1380.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1367 + _1394.xy) * shadowSpace, _1340 + min(_1394.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1367 + _1408.xy) * shadowSpace, _1340 + min(_1408.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1421 / clamp(1.5 * _1350, shadowTexel * 0.3125, _1421), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1433 = 2;
            int _1434 = 1;
            float _1448;
            if ((_1257 ? 2 : 1) < shadowCount)
            {
                _1448 = 1.0 - _1432;
            }
            else
            {
                _1448 = (1.0 - _1432) * clamp((_1237 - _1276) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1449 = _1448;
            break;
        } while(false);
        float _1452 = dot(_939, _317);
        vec3 _1455 = normalize(_317 + _843);
        vec3 _1456 = cross(_939, _1455);
        float _1458 = clamp(dot(_317, _1455), 0.0, 1.0);
        float _1461 = clamp(dot(_939, _1455), 0.0, 1.0) * _1015;
        float _1465 = _1015 / (dot(_1456, _1456) + (_1461 * _1461));
        float _1529;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1529 = 1.0;
                break;
            }
            vec2 _1506 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1508 = abs(_1506 - vec2(0.5));
            _1529 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1506, 0.0).x, clamp((0.5 - max(_1508.x, _1508.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1533 = _1203 + ((((sunColor * clamp(_1452, 0.0, 1.0)) * (_1004 + (_1011 * min((_1465 * _1465) / (max(_1458 * _1458, 0.100000001490116119384765625) * ((_1015 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1004) * (surfaceGlow.w * clamp(-_1452, 0.0, 1.0)))) * (((1.0 - _1449) * _744) * _1529));
    }
    else
    {
        _1533 = _1203;
    }
    vec3 _1535;
    _1535 = _1533;
    vec3 _1536;
    int _1538 = 0;
    for (;;)
    {
        bool _1548;
        if (_1538 < 32)
        {
            _1548 = _1538 < lightCount;
        }
        else
        {
            _1548 = false;
        }
        if (_1548)
        {
            vec3 _1553 = lightPlace[_1538].xyz - pass_TEXCOORD0;
            float _1554 = dot(_1553, _1553);
            float _1557 = lightPlace[_1538].w * lightPlace[_1538].w;
            if (_1554 < _1557)
            {
                int _1569 = int(lightColor[_1538].w) & 3;
                vec3 _1582;
                if (_1569 >= 2)
                {
                    _1582 = _1553 + (lightSide[_1538].xyz * clamp((-dot(_1553, lightSide[_1538].xyz)) / max(dot(lightSide[_1538].xyz, lightSide[_1538].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1582 = _1553;
                }
                float _1583 = dot(_1582, _1582);
                vec3 _1586 = _1582 * inversesqrt(max(_1583, 9.9999999747524270787835121154785e-07));
                float _1587 = _1554 / _1557;
                float _1590 = clamp(1.0 - (_1587 * _1587), 0.0, 1.0);
                float _1596 = (_1590 * _1590) / max(_1583, max(lightAim[_1538].w * lightAim[_1538].w, 0.00999999977648258209228515625));
                float _1620;
                if (_1569 == 1)
                {
                    float _1608 = clamp((dot(-_1586, lightAim[_1538].xyz) - lightSide[_1538].x) * lightSide[_1538].y, 0.0, 1.0);
                    _1620 = _1596 * (_1608 * _1608);
                }
                else
                {
                    float _1619;
                    if (_1569 == 2)
                    {
                        _1619 = _1596 * clamp(-dot(_1586, lightAim[_1538].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1619 = _1596;
                    }
                    _1620 = _1619;
                }
                bvec3 _1629 = bvec3((int(lightColor[_1538].w) & 64) != 0);
                vec3 _1634 = normalize(_1586 + _843);
                vec3 _1635 = cross(_939, _1634);
                float _1637 = clamp(dot(_1586, _1634), 0.0, 1.0);
                float _1640 = clamp(dot(_939, _1634), 0.0, 1.0) * _1015;
                float _1644 = _1015 / (dot(_1635, _1635) + (_1640 * _1640));
                _1536 = _1535 + ((min(lightColor[_1538].xyz * _1620, vec3(1000.0)) * clamp(dot(_939, _1586), 0.0, 1.0)) * (vec3(_1629.x ? vec3(0.0).x : _1004.x, _1629.y ? vec3(0.0).y : _1004.y, _1629.z ? vec3(0.0).z : _1004.z) + (_1011 * min((_1644 * _1644) / (max(_1637 * _1637, 0.100000001490116119384765625) * ((_1015 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1536 = _1535;
            }
            _1535 = _1536;
            _1538++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1676;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1669 = textureLod(texture5, _803, _310).xyz;
        _1676 = surfaceGlow.xyz * (_1669 * ((_1669 * ((_1669 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1676 = surfaceGlow.xyz;
    }
    vec3 _1680 = (_1535 + _1676) * exposure;
    vec3 _1755;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1755 = _1680;
            break;
        }
        vec3 _1690 = pass_TEXCOORD0 - viewPos;
        float _1692 = max(length(_1690), 0.001000000047497451305389404296875);
        float _1694 = dot(_1690, _316) / _1692;
        float _1697 = airAhead * airAhead;
        float _1703 = inversesqrt(max((1.0 + _1697) - ((2.0 * airAhead) * _1694), 9.9999997473787516355514526367188e-05));
        float _1732 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1735 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1736 = _1735 - _1732;
        float _1750;
        if (abs(_1736) > 0.001000000047497451305389404296875)
        {
            _1750 = (exp(-_1732) - exp(-_1735)) / _1736;
        }
        else
        {
            _1750 = exp(-_1732);
        }
        _1755 = mix(((airEven * (1.0 + (_1694 * _1694))) + (airForward * ((((1.0 - _1697) * _1703) * _1703) * _1703))) + airAround, _1680, exp((-airHides) * (_1692 * _1750)));
        break;
    } while(false);
    vec3 _1793;
    if (isUnbounded != 0)
    {
        _1793 = _1755;
    }
    else
    {
        vec3 _1792;
        do
        {
            float _1768 = max(_1755.x, max(_1755.y, _1755.z));
            if (_1768 < 0.7599999904632568359375)
            {
                _1792 = _1755;
                break;
            }
            float _1774 = 1.0 - (0.0576000027358531951904296875 / (_1768 + (-0.519999980926513671875)));
            _1792 = mix(mix(vec3(_1774), (_1755 * _1774) / vec3(_1768), vec3(1.0 / ((0.1500000059604644775390625 * (_1768 - _1774)) + 1.0))), mix(_1755, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1755, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1755)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1793 = _1792;
    }
    bool _1798;
    vec3 _1816;
    do
    {
        _1798 = mistAhead.w <= 0.0;
        if (_1798)
        {
            _1816 = viewPos;
            break;
        }
        vec3 _1803 = pass_TEXCOORD0 - mistEye;
        _1816 = mistEye + (_1803 * min(1.0 / max(dot(_1803, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1888;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1888 = _1793;
            break;
        }
        vec3 _1824 = pass_TEXCOORD0 - _1816;
        float _1829 = sqrt(dot(_1824, _1824) * dot(_316.xz, _316.xz));
        float _1838;
        if (_1829 > 9.9999997473787516355514526367188e-05)
        {
            _1838 = clamp(dot(_1824.xz, _316.xz) / _1829, 0.0, 1.0);
        }
        else
        {
            _1838 = 0.0;
        }
        float _1865 = max((_1816.y - fogFloor) * fogThinning, -4.0);
        float _1868 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1869 = _1868 - _1865;
        float _1883;
        if (abs(_1869) > 0.001000000047497451305389404296875)
        {
            _1883 = (exp(-_1865) - exp(-_1868)) / _1869;
        }
        else
        {
            _1883 = exp(-_1865);
        }
        _1888 = mix(mix(fogColor, fogSunColor, vec3(_1838)) + (fogGlow * pow(clamp(dot(normalize(_1824), _316), 0.0, 1.0), 12.0)), _1793, vec3(exp(((-fogThickness) * length(_1824)) * _1883)));
        break;
    } while(false);
    vec3 _2022;
    do
    {
        if (_1798)
        {
            _2022 = _1888;
            break;
        }
        vec3 _1895 = pass_TEXCOORD0 - mistEye;
        float _1899 = dot(_1895, mistAhead.xyz);
        vec2 _1913 = vec2(0.5) + ((vec2(dot(_1895, mistAcross.xyz), dot(_1895, mistUpward.xyz)) * 0.5) / vec2(max(_1899, 9.9999997473787516355514526367188e-05)));
        float _1921 = sqrt(clamp(_1899 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1924 = floor(_1921 + (-0.5));
        float _1925 = (_1921 - 1.0) - _1924;
        float _1926 = _1924 - 1.0;
        vec4 _1951;
        do
        {
            if (_1926 < 0.0)
            {
                _1951 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1941 = mistTile.xy * 0.5;
            _1951 = textureLod(mistMap, (vec2(_1926 - mistTile.z * trunc(_1926 / mistTile.z), floor(_1926 / mistTile.z)) + clamp(_1913, _1941, vec2(1.0) - _1941)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1952 = 0.5 - _1925;
        float _1958 = min(_1924 + 1.0, mistUpward.w - 1.0);
        vec4 _1983;
        do
        {
            if (_1958 < 0.0)
            {
                _1983 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1973 = mistTile.xy * 0.5;
            _1983 = textureLod(mistMap, (vec2(_1958 - mistTile.z * trunc(_1958 / mistTile.z), floor(_1958 / mistTile.z)) + clamp(_1913, _1973, vec2(1.0) - _1973)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1984 = 0.5 + _1925;
        vec4 _2012;
        do
        {
            if (_1924 < 0.0)
            {
                _2012 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2002 = mistTile.xy * 0.5;
            _2012 = textureLod(mistMap, (vec2(_1924 - mistTile.z * trunc(_1924 / mistTile.z), floor(_1924 / mistTile.z)) + clamp(_1913, _2002, vec2(1.0) - _2002)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2017 = ((_1951 * ((0.5 * _1952) * _1952)) + (_2012 * (0.75 - (_1925 * _1925)))) + (_1983 * ((0.5 * _1984) * _1984));
        _2022 = (_1888 * _2017.w) + _2017.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2022, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _832.w);
    gl_FragDepth = _747;
}
