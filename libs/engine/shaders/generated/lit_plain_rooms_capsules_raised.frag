// Made from lit_plain_rooms_capsules_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. 46dfbf0af83d250e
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

vec3 _262;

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
    vec3 _317;
    vec3 _320;
    vec3 _321;
    float _322;
    vec2 _280 = dFdx(pass_TEXCOORD1);
    vec2 _281 = dFdy(pass_TEXCOORD1);
    float _284 = _280.x;
    float _285 = _281.y;
    float _287 = _280.y;
    float _288 = _281.x;
    float _293 = max(sqrt(abs((_284 * _285) - (_287 * _288))), 9.9999999392252902907785028219223e-09);
    float _298 = max(log2(_293 * surfaceRaise.w), 0.0);
    vec2 _305 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_293 * 1.5)))));
    float _310 = fract(52.98291778564453125 * fract(dot(_305 - vec2(4096.0) * trunc(_305 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _314 = floor(max(_298 - 0.5, 0.0) + _310);
    float _748;
    vec3 _749;
    float _750;
    float _751;
    vec2 _752;
    do
    {
        _317 = normalize(pass_TEXCOORD3);
        float _318 = length(pass_TEXCOORD6);
        _320 = sunDirection;
        _321 = normalize(_320);
        _322 = dot(_321, _317);
        float _328 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _318);
        vec3 _330 = pass_TEXCOORD6 / vec3(_318);
        float _331 = dot(_330, _317);
        float _332 = max(_331, 0.119999997317790985107421875);
        float _337 = _328 * mix(1.0, 0.4000000059604644775390625, smoothstep(3.0, 12.0, _318 / sqrt(_332)));
        float _408;
        SPIRV_CROSS_BRANCH
        if (_337 < 1.0)
        {
            vec2 _397;
            do
            {
                if (surfaceDetail.y <= 1.0)
                {
                    _397 = pass_TEXCOORD1;
                    break;
                }
                vec2 _350 = floor(pass_TEXCOORD1);
                vec4 _356 = vec4(_350, _350 + vec2(1.0));
                uvec4 _362 = uvec4(_356 - (floor(_356 / vec4(surfaceDetail.y)) * surfaceDetail.y));
                uvec4 _367 = (_362.xzxz * uvec4(2654435761u)) + (_362.yyww * uvec4(2246822519u));
                uvec4 _370 = (_367 ^ (_367 >> uvec4(15u))) * uvec4(739982445u);
                uint _386 = (2u * ((((_370.x >> 31u) + ((_370.y >> 31u) << 1u)) + ((_370.z >> 31u) << 2u)) + ((_370.w >> 31u) << 3u))) & 31u;
                _397 = ((vec2(float((825968358u >> _386) & 3u), float((259139418u >> _386) & 3u)) + pass_TEXCOORD1) - _350) * 0.25;
                break;
            } while(false);
            _408 = textureLod(texture2, _397, _314).w / max(textureLod(texture2, pass_TEXCOORD1, 20.0).w, 0.0500000007450580596923828125);
        }
        else
        {
            _408 = 1.0;
        }
        float _412 = clamp(1.0 + (1.5 * (_408 - 1.0)), 0.300000011920928955078125, 1.7000000476837158203125);
        float _413 = 1.39999997615814208984375 * _412;
        float _416 = (1.39999997615814208984375 * mix(0.75, 1.10000002384185791015625, clamp(_322, 0.0, 1.0))) * _412;
        if (_328 <= 0.0)
        {
            _748 = _416;
            _749 = vec3(0.0);
            _750 = _413;
            _751 = gl_FragCoord.z;
            _752 = pass_TEXCOORD1;
            break;
        }
        vec3 _420 = dFdx(pass_TEXCOORD0);
        vec3 _421 = dFdy(pass_TEXCOORD0);
        float _424 = surfaceRaise.x * _328;
        vec3 _428 = (_330 - (_317 * _331)) * (_424 / _332);
        float _429 = dot(_420, _420);
        float _430 = dot(_420, _421);
        float _431 = dot(_421, _421);
        float _435 = max((_429 * _431) - (_430 * _430), 1.0000000031710768509710513471353e-30);
        float _436 = dot(_428, _420);
        float _438 = dot(_428, _421);
        vec2 _448 = (_280 * (((_431 * _436) - (_430 * _438)) / _435)) + (_281 * (((_429 * _438) - (_430 * _436)) / _435));
        vec2 _455 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _460 = dot(_455, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _465 = dot(vec2(-_455.y, _455.x), pass_TEXCOORD0.xz);
        vec3 _487 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _460) + (0.100000001490116119384765625 * _465))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _460) - (0.23000000417232513427734375 * _465)) + 1.7000000476837158203125)))));
        vec3 _490 = _487 - (_317 * dot(_487, _317));
        float _491 = dot(_490, _420);
        float _493 = dot(_490, _421);
        vec2 _504 = ((_280 * (((_431 * _491) - (_430 * _493)) / _435)) + (_281 * (((_429 * _493) - (_430 * _491)) / _435))) * _328;
        float _521 = floor(max((0.5 * (max(log2(max(min(length(_280), length(_281)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _298)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _310);
        int _528 = int(max(surfaceBend.w * clamp(2.0 / _318, 0.0, 1.0), 3.0));
        float _533 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _317)) / max(_424, 9.9999997473787516355514526367188e-06), 1.0);
        float _534 = length(_448);
        float _540 = 24.0 / max((_534 + (2.0 * length(_504))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _544 = ((_534 * surfaceDetail.w) / exp2(_521)) * 1.39999997615814208984375;
        float _549 = 0.5 * float((_528 - 1) * (_528 + 2));
        float _554;
        _554 = _533;
        float _552;
        float _556;
        int _558;
        float _560;
        float _617;
        float _618;
        float _619;
        float _551 = _549;
        float _555 = _533;
        int _557 = 0;
        float _559 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_557 < _528)
            {
                vec4 _576 = textureLod(texture1, ((pass_TEXCOORD1 + (_448 * _555)) - ((_504 * _555) * _555)) / vec2(surfaceDetail.y), _521);
                _560 = clamp(sqrt((_554 - _555) * _544) - 1.0, 0.0, 1.0);
                if ((_576.w + ((_576.w * (1.0 - _576.w)) * _560)) >= _555)
                {
                    _617 = _560;
                    _618 = _576.w;
                    _619 = _555;
                    break;
                }
                vec3 _594 = min(max(vec3(_555) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _576.xyz * _540);
                _558 = _557 + 1;
                float _613;
                if (_558 < _528)
                {
                    _613 = max(_555 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_557 + 2) * (0.5 + _310)) / _551, 1.0);
                }
                else
                {
                    _613 = _555;
                }
                _556 = _555 - max(max(_594.x, max(_594.y, _594.z)), _613);
                _552 = _551 - float(_557 + 2);
                _551 = _552;
                _554 = _555;
                _555 = _556;
                _557 = _558;
                _559 = _560;
                continue;
            }
            else
            {
                _617 = _559;
                _618 = 0.0;
                _619 = 0.0;
                break;
            }
        }
        float _624;
        float _626;
        _624 = _618;
        _626 = _619;
        float _621 = _554;
        int _628 = 0;
        SPIRV_CROSS_LOOP
        for (; _628 < 2; )
        {
            float _632 = _621 + _626;
            float _633 = 0.5 * _632;
            vec4 _646 = textureLod(texture1, ((pass_TEXCOORD1 + (_448 * _633)) - ((_504 * _633) * _633)) / vec2(surfaceDetail.y), _521);
            float _647 = _646.w;
            bool _652 = (_647 + ((_647 * (1.0 - _647)) * _617)) >= _633;
            _621 = _652 ? _621 : _633;
            _624 = _652 ? _647 : _624;
            _626 = _652 ? _633 : _626;
            _628++;
            continue;
        }
        vec2 _654 = pass_TEXCOORD1 + (_448 * _626);
        float _655 = min(_624, _626);
        int _657 = max((_528 / 5), 1);
        float _721;
        do
        {
            bool _664;
            if (_322 > 0.0199999995529651641845703125)
            {
                _664 = _655 > 0.980000019073486328125;
            }
            else
            {
                _664 = true;
            }
            if (_664)
            {
                _721 = 1.0;
                break;
            }
            vec3 _668 = _321 - (_317 * _322);
            vec3 _670 = _668 * (surfaceRaise.x / _322);
            float _671 = dot(_670, _420);
            float _673 = dot(_670, _421);
            vec2 _683 = (_280 * (((_431 * _671) - (_430 * _673)) / _435)) + (_281 * (((_429 * _673) - (_430 * _671)) / _435));
            float _689 = min(1.0 - _655, (0.5 * _322) / max(length(_668), 0.00999999977648258209228515625));
            float _691;
            _691 = 0.0;
            SPIRV_CROSS_LOOP
            for (int _694 = 1; _694 <= _657; )
            {
                float _701 = (_689 * float(_694)) / float(_657);
                float _702 = _655 + _701;
                _691 = max(_691, clamp((textureLod(texture1, ((_654 + (_683 * _701)) - ((_504 * _702) * _702)) / vec2(surfaceDetail.y), _521).w - _702) * 3.0, 0.0, 1.0));
                _694++;
                continue;
            }
            _721 = 1.0 - _691;
            break;
        } while(false);
        float _733 = min(((0.5 * (_655 + _626)) * _424) / (_332 * _318), 0.89999997615814208984375);
        float _734 = 0.5 * _733;
        _748 = mix(_416, _721 * mix(surfaceRaise.y, 1.10000002384185791015625, _655), _337);
        _749 = pass_TEXCOORD7 * _734;
        _750 = mix(_413, _655, _337);
        _751 = gl_FragCoord.z + (((_734 / (1.0 - _733)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _752 = _654 - ((_504 * _626) * _626);
        break;
    } while(false);
    vec2 _807;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _807 = _752;
            break;
        }
        vec2 _760 = floor(_752);
        vec4 _766 = vec4(_760, _760 + vec2(1.0));
        uvec4 _772 = uvec4(_766 - (floor(_766 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _777 = (_772.xzxz * uvec4(2654435761u)) + (_772.yyww * uvec4(2246822519u));
        uvec4 _780 = (_777 ^ (_777 >> uvec4(15u))) * uvec4(739982445u);
        uint _796 = (2u * ((((_780.x >> 31u) + ((_780.y >> 31u) << 1u)) + ((_780.z >> 31u) << 2u)) + ((_780.w >> 31u) << 3u))) & 31u;
        _807 = ((vec2(float((825968358u >> _796) & 3u), float((259139418u >> _796) & 3u)) + _752) - _760) * 0.25;
        break;
    } while(false);
    vec4 _811 = textureLod(texture0, _807, _314);
    vec3 _816 = textureLod(texture0, _807, 20.0).xyz;
    vec4 _836 = (vec4(max(_816 + ((_811.xyz - _816) * (1.0 + clamp((_298 - 1.5) * 0.25, 0.0, 1.0))), _816 * 0.300000011920928955078125), _811.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _837 = _836.xyz;
    vec3 _842 = _837 * ((_837 * ((_837 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _847 = normalize(pass_TEXCOORD6);
    float _849 = clamp(5.0 - _298, 0.0, 1.0);
    float _862;
    if ((surfaceMaps & 1) != 0)
    {
        _862 = surfaceNumbers.x * textureLod(texture1, _807, _314).x;
    }
    else
    {
        _862 = surfaceNumbers.x;
    }
    bool _868;
    if ((surfaceMaps & 4) != 0)
    {
        _868 = _849 > 0.0;
    }
    else
    {
        _868 = false;
    }
    float _878;
    if (_868)
    {
        _878 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _807, _314).x, _849);
    }
    else
    {
        _878 = surfaceNumbers.y;
    }
    float _888;
    if ((surfaceMaps & 8) != 0)
    {
        _888 = textureLod(texture4, _807, _314).x;
    }
    else
    {
        _888 = 1.0;
    }
    bool _898;
    if ((surfaceMaps & 2) != 0)
    {
        _898 = _849 > 0.0;
    }
    else
    {
        _898 = false;
    }
    vec3 _943;
    if (_898)
    {
        float _903 = surfaceNumbers.z * _849;
        vec3 _912 = ((textureLod(texture2, _807, _314).xyz * 2.0) - vec3(1.0)) * vec3(_903, _903, 1.0);
        vec3 _913 = dFdx(pass_TEXCOORD0);
        vec3 _915 = cross(dFdy(pass_TEXCOORD0), _317);
        vec3 _916 = cross(_317, _913);
        vec3 _919 = (_915 * _284) + (_916 * _288);
        vec3 _922 = (_915 * _287) + (_916 * _285);
        float _931 = inversesqrt(max(max(dot(_919, _919), dot(_922, _922)), 9.9999996826552253889678874634872e-21)) * ((dot(_913, _915) < 0.0) ? (-1.0) : 1.0);
        _943 = normalize((((_919 * _931) * _912.x) - ((_922 * _931) * _912.y)) + (_317 * _912.z));
    }
    else
    {
        _943 = _317;
    }
    float _944 = clamp(_878, 0.07999999821186065673828125, 1.0);
    vec3 _945 = dFdx(_943);
    vec3 _946 = dFdy(_943);
    float _951 = _944 * _944;
    float _957 = sqrt(sqrt(clamp((_951 * _951) + min(0.25 * (dot(_945, _945) + dot(_946, _946)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _959 = _842 * (1.0 - _862);
    vec3 _966 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _842, vec3(_862));
    float _969 = _957 * _957;
    float _970 = max(_969, 0.02999999932944774627685546875);
    vec3 _971 = _943 * _943;
    float _977 = _971.x;
    float _984 = _971.y;
    float _992 = _971.z;
    vec3 _995 = (((ambientCube[int(_943.x < 0.0)] * _977) + (ambientCube[(_943.y < 0.0) ? 3 : 2] * _984)) + (ambientCube[(_943.z < 0.0) ? 5 : 4] * _992)).xyz;
    float _1043;
    vec3 _1044;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1004 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1009 = _317 * _317;
        vec3 _1037 = ((_1004 * _1004) * bakedRange) * clamp(_995 / max((((ambientCube[int(_317.x < 0.0)] * _1009.x) + (ambientCube[(_317.y < 0.0) ? 3 : 2] * _1009.y)) + (ambientCube[(_317.z < 0.0) ? 5 : 4] * _1009.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1043 = clamp(dot(_1037, vec3(0.333000004291534423828125)) / max(dot(_995, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1044 = _1037;
    }
    else
    {
        _1043 = 1.0;
        _1044 = _995;
    }
    vec3 _1050 = reflect(-_847, _943);
    vec4 _1052 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _957) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1053 = _1052.x;
    vec2 _1063 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1053 * _1053, exp2((-9.27999973297119140625) * max(dot(_943, _847), 0.001000000047497451305389404296875))) * _1053) + _1052.y)) + _1052.zw;
    float _1074;
    _1074 = 0.0;
    float _1075;
    int _1077 = 0;
    for (;;)
    {
        bool _1087;
        if (_1077 < 16)
        {
            _1087 = _1077 < capsuleCount;
        }
        else
        {
            _1087 = false;
        }
        if (_1087)
        {
            vec3 _1092 = capsuleBodies[_1077].xyz - pass_TEXCOORD0;
            if (dot(_1092, _1092) > (capsuleBodies[_1077].w * capsuleBodies[_1077].w))
            {
                _1075 = _1074;
                int _1078 = _1077 + 1;
                _1074 = _1075;
                _1077 = _1078;
                continue;
            }
            int _1102 = int(capsuleParts[_1077].x);
            int _1105 = int(capsuleParts[_1077].y);
            float _1107;
            _1107 = _1074;
            float _1108;
            int _1110 = _1102;
            for (;;)
            {
                bool _1119;
                if (_1110 < (_1102 + _1105))
                {
                    _1119 = _1110 < 96;
                }
                else
                {
                    _1119 = false;
                }
                if (_1119)
                {
                    vec3 _1129 = ((capsuleFrom[_1110].xyz + capsuleTo[_1110].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1129, _1129) < (capsuleTo[_1110].w * capsuleTo[_1110].w))
                    {
                        vec3 _1138 = capsuleFrom[_1110].xyz - pass_TEXCOORD0;
                        vec3 _1139 = capsuleTo[_1110].xyz - pass_TEXCOORD0;
                        vec3 _1140 = _1139 - _1138;
                        float _1142 = max(dot(_1140, _1140), 9.9999999392252902907785028219223e-09);
                        float _1145 = (-dot(_1138, _1140)) / _1142;
                        vec3 _1148 = _1138 + (_1140 * clamp(_1145, 0.0, 1.0));
                        float _1150 = max(length(_1148), capsuleFrom[_1110].w);
                        float _1155 = inversesqrt(_1142);
                        vec3 _1156 = _1140 * _1155;
                        float _1158 = max(length(_1138), capsuleFrom[_1110].w);
                        float _1160 = max(length(_1139), capsuleFrom[_1110].w);
                        float _1186 = capsuleTo[_1110].w - ((0.5 * _1142) * _1155);
                        _1108 = _1107 + ((clamp((((dot(_943, _1138) / _1158) + (dot(_943, _1139) / _1160)) + ((2.0 * dot(_943, _1148)) / _1150)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1150) * _1150) / max(_1186 * _1186, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1110].w * capsuleFrom[_1110].w) / (_1150 * _1150)) + (((0.6366198062896728515625 * capsuleFrom[_1110].w) / max(length(_1138 + (_1140 * _1145)), capsuleFrom[_1110].w)) * abs((dot(_1139, _1156) / _1160) - (dot(_1138, _1156) / _1158)))));
                    }
                    else
                    {
                        _1108 = _1107;
                    }
                    _1107 = _1108;
                    _1110++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1075 = _1107;
            int _1078 = _1077 + 1;
            _1074 = _1075;
            _1077 = _1078;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1200 = (_888 * mix(surfaceRaise.y, 1.0, _750)) * exp(-_1074);
    vec3 _1399;
    do
    {
        vec3 _1346;
        bool _1347;
        int _1205 = 0;
        for (;;)
        {
            bool _1216;
            if (_1205 < 4)
            {
                _1216 = _1205 < roomCount;
            }
            else
            {
                _1216 = false;
            }
            if (_1216)
            {
                bool _1232;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1205].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1232 = all(lessThan(pass_TEXCOORD0, roomHigh[_1205].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1232 = false;
                }
                if (_1232)
                {
                    float _1239 = _1050.x;
                    float _1246;
                    if (_1239 < 0.0)
                    {
                        _1246 = min(_1239, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1246 = max(_1239, 9.9999997473787516355514526367188e-06);
                    }
                    float _1247 = _1050.y;
                    float _1254;
                    if (_1247 < 0.0)
                    {
                        _1254 = min(_1247, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1254 = max(_1247, 9.9999997473787516355514526367188e-06);
                    }
                    float _1255 = _1050.z;
                    float _1262;
                    if (_1255 < 0.0)
                    {
                        _1262 = min(_1255, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1262 = max(_1255, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1263 = vec3(_1246, _1254, _1262);
                    vec3 _1271 = max((roomLow[_1205].xyz - pass_TEXCOORD0) / _1263, (roomHigh[_1205].xyz - pass_TEXCOORD0) / _1263);
                    vec3 _1284 = normalize((pass_TEXCOORD0 + (_1263 * max(min(_1271.x, min(_1271.y, _1271.z)), 0.0))) - roomPlace[_1205].xyz);
                    float _1288 = exp2(-floor((clamp((_957 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1294 = reflectionSize * _1288;
                    vec3 _1304 = _1284 / vec3((abs(_1284.x) + abs(_1284.y)) + abs(_1284.z));
                    vec2 _1322;
                    if (_1304.y >= 0.0)
                    {
                        _1322 = _1304.xz;
                    }
                    else
                    {
                        _1322 = (vec2(1.0) - abs(_1304.zx)) * vec2((_1304.x < 0.0) ? (-1.0) : 1.0, (_1304.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1346 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1288), float(_1205)) + ((((((_1322 * 0.5) + vec2(0.5)) * (_1294 - 2.0)) + vec2(1.0)) / vec2(_1294)) * _1288)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1043, clamp(_957 * 2.0, 0.0, 1.0));
                    _1347 = true;
                    break;
                }
                _1205++;
                continue;
            }
            else
            {
                _1346 = _262;
                _1347 = false;
                break;
            }
        }
        if (_1347)
        {
            _1399 = _1346;
            break;
        }
        vec3 _1397;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1356 = _1050 * _1050;
                _1397 = (((ambientCube[int(_1050.x < 0.0)] * _1356.x) + (ambientCube[(_1050.y < 0.0) ? 3 : 2] * _1356.y)) + (ambientCube[(_1050.z < 0.0) ? 5 : 4] * _1356.z)).xyz;
                break;
            }
            float _1385 = _1050.y;
            _1397 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1385, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _969, 0.0199999995529651641845703125 + _969, _1385)));
            break;
        } while(false);
        _1399 = _1397 * _1043;
        break;
    } while(false);
    vec3 _1402 = (((_1044 * (1.0 + surfaceMoreSky)) * _959) + (_1399 * ((_966 * _1063.x) + vec3(_1063.y * clamp(50.0 * _966.y, 0.0, 1.0))))) * _1200;
    vec3 _1434;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1408 = -_943;
        _1434 = _1402 + ((((((ambientCube[int(_1408.x < 0.0)] * _977) + (ambientCube[(_1408.y < 0.0) ? 3 : 2] * _984)) + (ambientCube[(_1408.z < 0.0) ? 5 : 4] * _992)).xyz * surfaceGlow.w) * _959) * _1200);
    }
    else
    {
        _1434 = _1402;
    }
    vec3 _1926;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1449;
        int _1454;
        float _1680;
        do
        {
            _1449 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1450 = dFdx(_1449);
            vec3 _1451 = dFdy(_1449);
            vec3 _1452 = _1449 + _749;
            _1454 = shadowsEnabled;
            if (_1454 == 0)
            {
                _1680 = 0.0;
                break;
            }
            if (_322 <= 0.0)
            {
                _1680 = 1.0;
                break;
            }
            float _1461 = _1452.z;
            if (_1461 > 1.0)
            {
                _1680 = 0.0;
                break;
            }
            float _1468 = 1.0 - (32.0 * shadowTexel);
            vec2 _1472 = _1452.xy - vec2(0.5);
            vec2 _1477 = abs((_1472 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1481 = max(_1477.x, _1477.y) * 2.0;
            bool _1488;
            if (_1481 >= _1468)
            {
                _1488 = shadowCount > 1;
            }
            else
            {
                _1488 = false;
            }
            int _1489 = int(_1488);
            bool _1490 = false;
            bool _1491 = true;
            float _1507;
            if (!_1488)
            {
                _1507 = _1481;
            }
            else
            {
                vec2 _1502 = abs((_1472 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1507 = max(_1502.x, _1502.y) * 2.0;
            }
            if (_1507 >= _1468)
            {
                _1680 = 0.0;
                break;
            }
            float _1516 = _1450.x;
            float _1517 = _1451.y;
            float _1519 = _1450.y;
            float _1520 = _1451.x;
            float _1523 = _1450.z;
            float _1525 = _1451.z;
            vec3 _1555 = vec3(_1450.xy * shadowAreas[_1489].x, _1523);
            vec3 _1560 = vec3(_1451.xy * shadowAreas[_1489].x, _1525);
            int _1563 = 0;
            int _1564 = 0;
            float _1570 = shadowTexel * 0.75;
            float _1571 = _1461 - ((shadowTexelDepth / shadowAreas[_1489].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_322 * _322, 1.0)) / _322, ((length(vec2((_1523 * _1517) - (_1519 * _1525), (_1516 * _1525) - (_1523 * _1520))) / max(abs((_1516 * _1517) - (_1519 * _1520)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1577 = abs(_1555.xy) + abs(_1560.xy);
            float _1581 = max(max(_1577.x, _1577.y), 1.0000000116860974230803549289703e-07);
            float _1584 = min(1.0, (10.0 * shadowTexel) / _1581);
            float _1585 = 0.560000002384185791015625 * _1584;
            vec3 _1586 = _1555 * _1585;
            float _1587 = 0.189999997615814208984375 * _1584;
            vec3 _1588 = _1555 * _1587;
            vec3 _1589 = _1560 * _1585;
            vec3 _1590 = _1560 * _1587;
            float _1592 = shadowTexel * (-0.75);
            vec3 _1594 = (_1588 + _1589) + vec3(_1592, _1592, 0.0);
            vec2 _1598 = vec2(float(_1489 - 2 * (_1489 / 2)), 0.0) + vec3(((_1472 * shadowAreas[_1489].x) + vec2(0.5)) + shadowAreas[_1489].yz, _1571).xy;
            vec3 _1611 = (_1586 - _1590) + vec3(_1570, _1592, 0.0);
            vec3 _1625 = (_1590 - _1586) + vec3(_1592, _1570, 0.0);
            vec3 _1639 = (vec3(_1570, _1570, 0.0) - _1588) - _1589;
            float _1652 = 2.5 * shadowTexel;
            float _1663 = clamp(((((((textureLod(shadowMap, vec3((_1598 + _1594.xy) * shadowSpace, _1571 + min(_1594.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1598 + _1611.xy) * shadowSpace, _1571 + min(_1611.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1598 + _1625.xy) * shadowSpace, _1571 + min(_1625.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1598 + _1639.xy) * shadowSpace, _1571 + min(_1639.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1652 / clamp(1.5 * _1581, shadowTexel * 0.3125, _1652), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1664 = 2;
            int _1665 = 1;
            float _1679;
            if ((_1488 ? 2 : 1) < shadowCount)
            {
                _1679 = 1.0 - _1663;
            }
            else
            {
                _1679 = (1.0 - _1663) * clamp((_1468 - _1507) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1680 = _1679;
            break;
        } while(false);
        float _1681 = 1.0 - _1680;
        bool _1688;
        if (_1454 != 0)
        {
            _1688 = shadowCount == 0;
        }
        else
        {
            _1688 = true;
        }
        bool _1694;
        if (!_1688)
        {
            _1694 = _1449.z > 1.0;
        }
        else
        {
            _1694 = true;
        }
        bool _1719;
        if (!_1694)
        {
            int _1700 = shadowCount - 1;
            vec2 _1709 = abs(((_1449.xy - vec2(0.5)) * shadowAreas[_1700].x) + shadowAreas[_1700].yz);
            _1719 = (max(_1709.x, _1709.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1719 = true;
        }
        float _1843;
        if (_1719)
        {
            float _1725 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1727;
            _1727 = 1.0;
            float _1728;
            int _1730 = 0;
            for (;;)
            {
                bool _1740;
                if (_1730 < 16)
                {
                    _1740 = _1730 < capsuleCount;
                }
                else
                {
                    _1740 = false;
                }
                if (_1740)
                {
                    vec3 _1745 = capsuleBodies[_1730].xyz - pass_TEXCOORD0;
                    vec3 _1749 = _1745 - (_321 * clamp(dot(_1745, _321), 0.0, 10000.0));
                    if (dot(_1749, _1749) > (capsuleParts[_1730].z * capsuleParts[_1730].z))
                    {
                        _1728 = _1727;
                        int _1731 = _1730 + 1;
                        _1727 = _1728;
                        _1730 = _1731;
                        continue;
                    }
                    int _1759 = int(capsuleParts[_1730].x);
                    int _1762 = int(capsuleParts[_1730].y);
                    float _1764;
                    _1764 = _1727;
                    float _1765;
                    int _1767 = _1759;
                    for (;;)
                    {
                        bool _1776;
                        if (_1767 < (_1759 + _1762))
                        {
                            _1776 = _1767 < 96;
                        }
                        else
                        {
                            _1776 = false;
                        }
                        if (_1776)
                        {
                            float _1841;
                            do
                            {
                                vec3 _1784 = capsuleFrom[_1767].xyz - pass_TEXCOORD0;
                                vec3 _1788 = capsuleTo[_1767].xyz - capsuleFrom[_1767].xyz;
                                float _1790 = max(dot(_1788, _1788), 9.9999999392252902907785028219223e-09);
                                float _1791 = dot(_321, _1788);
                                float _1793 = dot(_1788, _1784);
                                float _1795 = _1790 - (_1791 * _1791);
                                vec3 _1800 = _1784 + (_1788 * clamp((-_1793) / _1790, 0.0, 1.0));
                                if (dot(_1800, _1800) < ((2.25 * capsuleFrom[_1767].w) * capsuleFrom[_1767].w))
                                {
                                    _1841 = 1.0;
                                    break;
                                }
                                float _1816;
                                if (_1795 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1816 = clamp(((dot(_321, _1784) * _1790) - (_1791 * _1793)) / _1795, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1816 = 0.0;
                                }
                                vec3 _1822 = _1784 + (_1788 * clamp(((_1791 * _1816) - _1793) / _1790, 0.0, 1.0));
                                float _1824 = clamp(dot(_321, _1822), 0.0, 10000.0);
                                float _1825 = max(_1824, capsuleFrom[_1767].w);
                                float _1829 = length(_1822 - (_321 * _1824)) / _1825;
                                float _1830 = capsuleFrom[_1767].w / _1825;
                                _1841 = 1.0 - clamp((min(_1829 + _1830, _1725) - max(_1829 - _1830, -_1725)) / (2.0 * _1725), 0.0, 1.0);
                                break;
                            } while(false);
                            _1765 = _1764 * _1841;
                            _1764 = _1765;
                            _1767++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1728 = _1764;
                    int _1731 = _1730 + 1;
                    _1727 = _1728;
                    _1730 = _1731;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1843 = _1681 * _1727;
        }
        else
        {
            _1843 = _1681;
        }
        float _1845 = dot(_943, _321);
        vec3 _1848 = normalize(_321 + _847);
        vec3 _1849 = cross(_943, _1848);
        float _1851 = clamp(dot(_321, _1848), 0.0, 1.0);
        float _1854 = clamp(dot(_943, _1848), 0.0, 1.0) * _970;
        float _1858 = _970 / (dot(_1849, _1849) + (_1854 * _1854));
        float _1922;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1922 = 1.0;
                break;
            }
            vec2 _1899 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1901 = abs(_1899 - vec2(0.5));
            _1922 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1899, 0.0).x, clamp((0.5 - max(_1901.x, _1901.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1926 = _1434 + ((((sunColor * clamp(_1845, 0.0, 1.0)) * (_959 + (_966 * min((_1858 * _1858) / (max(_1851 * _1851, 0.100000001490116119384765625) * ((_970 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _959) * (surfaceGlow.w * clamp(-_1845, 0.0, 1.0)))) * ((_1843 * _748) * _1922));
    }
    else
    {
        _1926 = _1434;
    }
    vec3 _1928;
    _1928 = _1926;
    vec3 _1929;
    int _1931 = 0;
    for (;;)
    {
        bool _1941;
        if (_1931 < 32)
        {
            _1941 = _1931 < lightCount;
        }
        else
        {
            _1941 = false;
        }
        if (_1941)
        {
            vec3 _1946 = lightPlace[_1931].xyz - pass_TEXCOORD0;
            float _1947 = dot(_1946, _1946);
            float _1950 = lightPlace[_1931].w * lightPlace[_1931].w;
            if (_1947 < _1950)
            {
                int _1962 = int(lightColor[_1931].w) & 3;
                vec3 _1975;
                if (_1962 >= 2)
                {
                    _1975 = _1946 + (lightSide[_1931].xyz * clamp((-dot(_1946, lightSide[_1931].xyz)) / max(dot(lightSide[_1931].xyz, lightSide[_1931].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1975 = _1946;
                }
                float _1976 = dot(_1975, _1975);
                vec3 _1979 = _1975 * inversesqrt(max(_1976, 9.9999999747524270787835121154785e-07));
                float _1980 = _1947 / _1950;
                float _1983 = clamp(1.0 - (_1980 * _1980), 0.0, 1.0);
                float _1989 = (_1983 * _1983) / max(_1976, max(lightAim[_1931].w * lightAim[_1931].w, 0.00999999977648258209228515625));
                float _2013;
                if (_1962 == 1)
                {
                    float _2001 = clamp((dot(-_1979, lightAim[_1931].xyz) - lightSide[_1931].x) * lightSide[_1931].y, 0.0, 1.0);
                    _2013 = _1989 * (_2001 * _2001);
                }
                else
                {
                    float _2012;
                    if (_1962 == 2)
                    {
                        _2012 = _1989 * clamp(-dot(_1979, lightAim[_1931].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2012 = _1989;
                    }
                    _2013 = _2012;
                }
                bvec3 _2022 = bvec3((int(lightColor[_1931].w) & 64) != 0);
                vec3 _2027 = normalize(_1979 + _847);
                vec3 _2028 = cross(_943, _2027);
                float _2030 = clamp(dot(_1979, _2027), 0.0, 1.0);
                float _2033 = clamp(dot(_943, _2027), 0.0, 1.0) * _970;
                float _2037 = _970 / (dot(_2028, _2028) + (_2033 * _2033));
                vec3 _2049 = (min(lightColor[_1931].xyz * _2013, vec3(1000.0)) * clamp(dot(_943, _1979), 0.0, 1.0)) * (vec3(_2022.x ? vec3(0.0).x : _959.x, _2022.y ? vec3(0.0).y : _959.y, _2022.z ? vec3(0.0).z : _959.z) + (_966 * min((_2037 * _2037) / (max(_2030 * _2030, 0.100000001490116119384765625) * ((_970 * 4.0) + 2.0)), 64.0)));
                bool _2055;
                if (lightColor[_1931].w >= 128.0)
                {
                    _2055 = any(greaterThan(_2049, vec3(0.0)));
                }
                else
                {
                    _2055 = false;
                }
                vec3 _2184;
                if (_2055)
                {
                    float _2059 = max(length(_1946), 0.001000000047497451305389404296875);
                    vec3 _2061 = _1946 / vec3(_2059);
                    float _2066 = max(max(lightAim[_1931].w, 0.0199999995529651641845703125) / _2059, 0.00200000009499490261077880859375);
                    float _2068;
                    _2068 = 1.0;
                    float _2069;
                    int _2071 = 0;
                    for (;;)
                    {
                        bool _2081;
                        if (_2071 < 16)
                        {
                            _2081 = _2071 < capsuleCount;
                        }
                        else
                        {
                            _2081 = false;
                        }
                        if (_2081)
                        {
                            vec3 _2086 = capsuleBodies[_2071].xyz - pass_TEXCOORD0;
                            vec3 _2090 = _2086 - (_2061 * clamp(dot(_2086, _2061), 0.0, _2059));
                            if (dot(_2090, _2090) > (capsuleParts[_2071].z * capsuleParts[_2071].z))
                            {
                                _2069 = _2068;
                                int _2072 = _2071 + 1;
                                _2068 = _2069;
                                _2071 = _2072;
                                continue;
                            }
                            int _2100 = int(capsuleParts[_2071].x);
                            int _2103 = int(capsuleParts[_2071].y);
                            float _2105;
                            _2105 = _2068;
                            float _2106;
                            int _2108 = _2100;
                            for (;;)
                            {
                                bool _2117;
                                if (_2108 < (_2100 + _2103))
                                {
                                    _2117 = _2108 < 96;
                                }
                                else
                                {
                                    _2117 = false;
                                }
                                if (_2117)
                                {
                                    float _2182;
                                    do
                                    {
                                        vec3 _2125 = capsuleFrom[_2108].xyz - pass_TEXCOORD0;
                                        vec3 _2129 = capsuleTo[_2108].xyz - capsuleFrom[_2108].xyz;
                                        float _2131 = max(dot(_2129, _2129), 9.9999999392252902907785028219223e-09);
                                        float _2132 = dot(_2061, _2129);
                                        float _2134 = dot(_2129, _2125);
                                        float _2136 = _2131 - (_2132 * _2132);
                                        vec3 _2141 = _2125 + (_2129 * clamp((-_2134) / _2131, 0.0, 1.0));
                                        if (dot(_2141, _2141) < ((2.25 * capsuleFrom[_2108].w) * capsuleFrom[_2108].w))
                                        {
                                            _2182 = 1.0;
                                            break;
                                        }
                                        float _2157;
                                        if (_2136 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2157 = clamp(((dot(_2061, _2125) * _2131) - (_2132 * _2134)) / _2136, 0.0, _2059);
                                        }
                                        else
                                        {
                                            _2157 = 0.0;
                                        }
                                        vec3 _2163 = _2125 + (_2129 * clamp(((_2132 * _2157) - _2134) / _2131, 0.0, 1.0));
                                        float _2165 = clamp(dot(_2061, _2163), 0.0, _2059);
                                        float _2166 = max(_2165, capsuleFrom[_2108].w);
                                        float _2170 = length(_2163 - (_2061 * _2165)) / _2166;
                                        float _2171 = capsuleFrom[_2108].w / _2166;
                                        _2182 = 1.0 - clamp((min(_2170 + _2171, _2066) - max(_2170 - _2171, -_2066)) / (2.0 * _2066), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2106 = _2105 * _2182;
                                    _2105 = _2106;
                                    _2108++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2069 = _2105;
                            int _2072 = _2071 + 1;
                            _2068 = _2069;
                            _2071 = _2072;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2184 = _2049 * _2068;
                }
                else
                {
                    _2184 = _2049;
                }
                _1929 = _1928 + _2184;
            }
            else
            {
                _1929 = _1928;
            }
            _1928 = _1929;
            _1931++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2204;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2197 = textureLod(texture5, _807, _314).xyz;
        _2204 = surfaceGlow.xyz * (_2197 * ((_2197 * ((_2197 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2204 = surfaceGlow.xyz;
    }
    vec3 _2208 = (_1928 + _2204) * exposure;
    vec3 _2283;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2283 = _2208;
            break;
        }
        vec3 _2218 = pass_TEXCOORD0 - viewPos;
        float _2220 = max(length(_2218), 0.001000000047497451305389404296875);
        float _2222 = dot(_2218, _320) / _2220;
        float _2225 = airAhead * airAhead;
        float _2231 = inversesqrt(max((1.0 + _2225) - ((2.0 * airAhead) * _2222), 9.9999997473787516355514526367188e-05));
        float _2260 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2263 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2264 = _2263 - _2260;
        float _2278;
        if (abs(_2264) > 0.001000000047497451305389404296875)
        {
            _2278 = (exp(-_2260) - exp(-_2263)) / _2264;
        }
        else
        {
            _2278 = exp(-_2260);
        }
        _2283 = mix(((airEven * (1.0 + (_2222 * _2222))) + (airForward * ((((1.0 - _2225) * _2231) * _2231) * _2231))) + airAround, _2208, exp((-airHides) * (_2220 * _2278)));
        break;
    } while(false);
    vec3 _2321;
    if (isUnbounded != 0)
    {
        _2321 = _2283;
    }
    else
    {
        vec3 _2320;
        do
        {
            float _2296 = max(_2283.x, max(_2283.y, _2283.z));
            if (_2296 < 0.7599999904632568359375)
            {
                _2320 = _2283;
                break;
            }
            float _2302 = 1.0 - (0.0576000027358531951904296875 / (_2296 + (-0.519999980926513671875)));
            _2320 = mix(mix(vec3(_2302), (_2283 * _2302) / vec3(_2296), vec3(1.0 / ((0.1500000059604644775390625 * (_2296 - _2302)) + 1.0))), mix(_2283, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2283, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2283)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2321 = _2320;
    }
    vec3 _2393;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2393 = _2321;
            break;
        }
        vec3 _2329 = pass_TEXCOORD0 - viewPos;
        float _2334 = sqrt(dot(_2329, _2329) * dot(_320.xz, _320.xz));
        float _2343;
        if (_2334 > 9.9999997473787516355514526367188e-05)
        {
            _2343 = clamp(dot(_2329.xz, _320.xz) / _2334, 0.0, 1.0);
        }
        else
        {
            _2343 = 0.0;
        }
        float _2370 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2373 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2374 = _2373 - _2370;
        float _2388;
        if (abs(_2374) > 0.001000000047497451305389404296875)
        {
            _2388 = (exp(-_2370) - exp(-_2373)) / _2374;
        }
        else
        {
            _2388 = exp(-_2370);
        }
        _2393 = mix(mix(fogColor, fogSunColor, vec3(_2343)) + (fogGlow * pow(clamp(dot(normalize(_2329), _320), 0.0, 1.0), 12.0)), _2321, vec3(exp(((-fogThickness) * length(_2329)) * _2388)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2393, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _836.w);
    gl_FragDepth = _751;
}
