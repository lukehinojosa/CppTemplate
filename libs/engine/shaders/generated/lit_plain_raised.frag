// Made from lit_plain_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. ea113ff3361468a3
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
    vec3 _304;
    vec3 _307;
    vec3 _308;
    float _309;
    vec2 _267 = dFdx(pass_TEXCOORD1);
    vec2 _268 = dFdy(pass_TEXCOORD1);
    float _271 = _267.x;
    float _272 = _268.y;
    float _274 = _267.y;
    float _275 = _268.x;
    float _280 = max(sqrt(abs((_271 * _272) - (_274 * _275))), 9.9999999392252902907785028219223e-09);
    float _285 = max(log2(_280 * surfaceRaise.w), 0.0);
    vec2 _292 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_280 * 1.5)))));
    float _297 = fract(52.98291778564453125 * fract(dot(_292 - vec2(4096.0) * trunc(_292 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _301 = floor(max(_285 - 0.5, 0.0) + _297);
    float _735;
    vec3 _736;
    float _737;
    float _738;
    vec2 _739;
    do
    {
        _304 = normalize(pass_TEXCOORD3);
        float _305 = length(pass_TEXCOORD6);
        _307 = sunDirection;
        _308 = normalize(_307);
        _309 = dot(_308, _304);
        float _315 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _305);
        vec3 _317 = pass_TEXCOORD6 / vec3(_305);
        float _318 = dot(_317, _304);
        float _319 = max(_318, 0.119999997317790985107421875);
        float _324 = _315 * mix(1.0, 0.4000000059604644775390625, smoothstep(3.0, 12.0, _305 / sqrt(_319)));
        float _395;
        SPIRV_CROSS_BRANCH
        if (_324 < 1.0)
        {
            vec2 _384;
            do
            {
                if (surfaceDetail.y <= 1.0)
                {
                    _384 = pass_TEXCOORD1;
                    break;
                }
                vec2 _337 = floor(pass_TEXCOORD1);
                vec4 _343 = vec4(_337, _337 + vec2(1.0));
                uvec4 _349 = uvec4(_343 - (floor(_343 / vec4(surfaceDetail.y)) * surfaceDetail.y));
                uvec4 _354 = (_349.xzxz * uvec4(2654435761u)) + (_349.yyww * uvec4(2246822519u));
                uvec4 _357 = (_354 ^ (_354 >> uvec4(15u))) * uvec4(739982445u);
                uint _373 = (2u * ((((_357.x >> 31u) + ((_357.y >> 31u) << 1u)) + ((_357.z >> 31u) << 2u)) + ((_357.w >> 31u) << 3u))) & 31u;
                _384 = ((vec2(float((825968358u >> _373) & 3u), float((259139418u >> _373) & 3u)) + pass_TEXCOORD1) - _337) * 0.25;
                break;
            } while(false);
            _395 = textureLod(texture2, _384, _301).w / max(textureLod(texture2, pass_TEXCOORD1, 20.0).w, 0.0500000007450580596923828125);
        }
        else
        {
            _395 = 1.0;
        }
        float _399 = clamp(1.0 + (1.5 * (_395 - 1.0)), 0.300000011920928955078125, 1.7000000476837158203125);
        float _400 = 1.39999997615814208984375 * _399;
        float _403 = (1.39999997615814208984375 * mix(0.75, 1.10000002384185791015625, clamp(_309, 0.0, 1.0))) * _399;
        if (_315 <= 0.0)
        {
            _735 = _403;
            _736 = vec3(0.0);
            _737 = _400;
            _738 = gl_FragCoord.z;
            _739 = pass_TEXCOORD1;
            break;
        }
        vec3 _407 = dFdx(pass_TEXCOORD0);
        vec3 _408 = dFdy(pass_TEXCOORD0);
        float _411 = surfaceRaise.x * _315;
        vec3 _415 = (_317 - (_304 * _318)) * (_411 / _319);
        float _416 = dot(_407, _407);
        float _417 = dot(_407, _408);
        float _418 = dot(_408, _408);
        float _422 = max((_416 * _418) - (_417 * _417), 1.0000000031710768509710513471353e-30);
        float _423 = dot(_415, _407);
        float _425 = dot(_415, _408);
        vec2 _435 = (_267 * (((_418 * _423) - (_417 * _425)) / _422)) + (_268 * (((_416 * _425) - (_417 * _423)) / _422));
        vec2 _442 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _447 = dot(_442, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _452 = dot(vec2(-_442.y, _442.x), pass_TEXCOORD0.xz);
        vec3 _474 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _447) + (0.100000001490116119384765625 * _452))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _447) - (0.23000000417232513427734375 * _452)) + 1.7000000476837158203125)))));
        vec3 _477 = _474 - (_304 * dot(_474, _304));
        float _478 = dot(_477, _407);
        float _480 = dot(_477, _408);
        vec2 _491 = ((_267 * (((_418 * _478) - (_417 * _480)) / _422)) + (_268 * (((_416 * _480) - (_417 * _478)) / _422))) * _315;
        float _508 = floor(max((0.5 * (max(log2(max(min(length(_267), length(_268)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _285)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _297);
        int _515 = int(max(surfaceBend.w * clamp(2.0 / _305, 0.0, 1.0), 3.0));
        float _520 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _304)) / max(_411, 9.9999997473787516355514526367188e-06), 1.0);
        float _521 = length(_435);
        float _527 = 24.0 / max((_521 + (2.0 * length(_491))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _531 = ((_521 * surfaceDetail.w) / exp2(_508)) * 1.39999997615814208984375;
        float _536 = 0.5 * float((_515 - 1) * (_515 + 2));
        float _541;
        _541 = _520;
        float _539;
        float _543;
        int _545;
        float _547;
        float _604;
        float _605;
        float _606;
        float _538 = _536;
        float _542 = _520;
        int _544 = 0;
        float _546 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_544 < _515)
            {
                vec4 _563 = textureLod(texture1, ((pass_TEXCOORD1 + (_435 * _542)) - ((_491 * _542) * _542)) / vec2(surfaceDetail.y), _508);
                _547 = clamp(sqrt((_541 - _542) * _531) - 1.0, 0.0, 1.0);
                if ((_563.w + ((_563.w * (1.0 - _563.w)) * _547)) >= _542)
                {
                    _604 = _547;
                    _605 = _563.w;
                    _606 = _542;
                    break;
                }
                vec3 _581 = min(max(vec3(_542) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _563.xyz * _527);
                _545 = _544 + 1;
                float _600;
                if (_545 < _515)
                {
                    _600 = max(_542 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_544 + 2) * (0.5 + _297)) / _538, 1.0);
                }
                else
                {
                    _600 = _542;
                }
                _543 = _542 - max(max(_581.x, max(_581.y, _581.z)), _600);
                _539 = _538 - float(_544 + 2);
                _538 = _539;
                _541 = _542;
                _542 = _543;
                _544 = _545;
                _546 = _547;
                continue;
            }
            else
            {
                _604 = _546;
                _605 = 0.0;
                _606 = 0.0;
                break;
            }
        }
        float _611;
        float _613;
        _611 = _605;
        _613 = _606;
        float _608 = _541;
        int _615 = 0;
        SPIRV_CROSS_LOOP
        for (; _615 < 2; )
        {
            float _619 = _608 + _613;
            float _620 = 0.5 * _619;
            vec4 _633 = textureLod(texture1, ((pass_TEXCOORD1 + (_435 * _620)) - ((_491 * _620) * _620)) / vec2(surfaceDetail.y), _508);
            float _634 = _633.w;
            bool _639 = (_634 + ((_634 * (1.0 - _634)) * _604)) >= _620;
            _608 = _639 ? _608 : _620;
            _611 = _639 ? _634 : _611;
            _613 = _639 ? _620 : _613;
            _615++;
            continue;
        }
        vec2 _641 = pass_TEXCOORD1 + (_435 * _613);
        float _642 = min(_611, _613);
        int _644 = max((_515 / 5), 1);
        float _708;
        do
        {
            bool _651;
            if (_309 > 0.0199999995529651641845703125)
            {
                _651 = _642 > 0.980000019073486328125;
            }
            else
            {
                _651 = true;
            }
            if (_651)
            {
                _708 = 1.0;
                break;
            }
            vec3 _655 = _308 - (_304 * _309);
            vec3 _657 = _655 * (surfaceRaise.x / _309);
            float _658 = dot(_657, _407);
            float _660 = dot(_657, _408);
            vec2 _670 = (_267 * (((_418 * _658) - (_417 * _660)) / _422)) + (_268 * (((_416 * _660) - (_417 * _658)) / _422));
            float _676 = min(1.0 - _642, (0.5 * _309) / max(length(_655), 0.00999999977648258209228515625));
            float _678;
            _678 = 0.0;
            SPIRV_CROSS_LOOP
            for (int _681 = 1; _681 <= _644; )
            {
                float _688 = (_676 * float(_681)) / float(_644);
                float _689 = _642 + _688;
                _678 = max(_678, clamp((textureLod(texture1, ((_641 + (_670 * _688)) - ((_491 * _689) * _689)) / vec2(surfaceDetail.y), _508).w - _689) * 3.0, 0.0, 1.0));
                _681++;
                continue;
            }
            _708 = 1.0 - _678;
            break;
        } while(false);
        float _720 = min(((0.5 * (_642 + _613)) * _411) / (_319 * _305), 0.89999997615814208984375);
        float _721 = 0.5 * _720;
        _735 = mix(_403, _708 * mix(surfaceRaise.y, 1.10000002384185791015625, _642), _324);
        _736 = pass_TEXCOORD7 * _721;
        _737 = mix(_400, _642, _324);
        _738 = gl_FragCoord.z + (((_721 / (1.0 - _720)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _739 = _641 - ((_491 * _613) * _613);
        break;
    } while(false);
    vec2 _794;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _794 = _739;
            break;
        }
        vec2 _747 = floor(_739);
        vec4 _753 = vec4(_747, _747 + vec2(1.0));
        uvec4 _759 = uvec4(_753 - (floor(_753 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _764 = (_759.xzxz * uvec4(2654435761u)) + (_759.yyww * uvec4(2246822519u));
        uvec4 _767 = (_764 ^ (_764 >> uvec4(15u))) * uvec4(739982445u);
        uint _783 = (2u * ((((_767.x >> 31u) + ((_767.y >> 31u) << 1u)) + ((_767.z >> 31u) << 2u)) + ((_767.w >> 31u) << 3u))) & 31u;
        _794 = ((vec2(float((825968358u >> _783) & 3u), float((259139418u >> _783) & 3u)) + _739) - _747) * 0.25;
        break;
    } while(false);
    vec4 _798 = textureLod(texture0, _794, _301);
    vec3 _803 = textureLod(texture0, _794, 20.0).xyz;
    vec4 _823 = (vec4(max(_803 + ((_798.xyz - _803) * (1.0 + clamp((_285 - 1.5) * 0.25, 0.0, 1.0))), _803 * 0.300000011920928955078125), _798.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _824 = _823.xyz;
    vec3 _829 = _824 * ((_824 * ((_824 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _834 = normalize(pass_TEXCOORD6);
    float _836 = clamp(5.0 - _285, 0.0, 1.0);
    float _849;
    if ((surfaceMaps & 1) != 0)
    {
        _849 = surfaceNumbers.x * textureLod(texture1, _794, _301).x;
    }
    else
    {
        _849 = surfaceNumbers.x;
    }
    bool _855;
    if ((surfaceMaps & 4) != 0)
    {
        _855 = _836 > 0.0;
    }
    else
    {
        _855 = false;
    }
    float _865;
    if (_855)
    {
        _865 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _794, _301).x, _836);
    }
    else
    {
        _865 = surfaceNumbers.y;
    }
    float _875;
    if ((surfaceMaps & 8) != 0)
    {
        _875 = textureLod(texture4, _794, _301).x;
    }
    else
    {
        _875 = 1.0;
    }
    float _879 = _875 * mix(surfaceRaise.y, 1.0, _737);
    bool _885;
    if ((surfaceMaps & 2) != 0)
    {
        _885 = _836 > 0.0;
    }
    else
    {
        _885 = false;
    }
    vec3 _930;
    if (_885)
    {
        float _890 = surfaceNumbers.z * _836;
        vec3 _899 = ((textureLod(texture2, _794, _301).xyz * 2.0) - vec3(1.0)) * vec3(_890, _890, 1.0);
        vec3 _900 = dFdx(pass_TEXCOORD0);
        vec3 _902 = cross(dFdy(pass_TEXCOORD0), _304);
        vec3 _903 = cross(_304, _900);
        vec3 _906 = (_902 * _271) + (_903 * _275);
        vec3 _909 = (_902 * _274) + (_903 * _272);
        float _918 = inversesqrt(max(max(dot(_906, _906), dot(_909, _909)), 9.9999996826552253889678874634872e-21)) * ((dot(_900, _902) < 0.0) ? (-1.0) : 1.0);
        _930 = normalize((((_906 * _918) * _899.x) - ((_909 * _918) * _899.y)) + (_304 * _899.z));
    }
    else
    {
        _930 = _304;
    }
    vec3 _978;
    float _979;
    if (surfaceWetness > 0.0)
    {
        vec3 _936 = pass_TEXCOORD0 * 9.0;
        float _937 = _936.x;
        float _938 = _936.z;
        float _946 = _936.y;
        float _971 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_937 + (2.099999904632568359375 * sin(_938 * 0.699999988079071044921875))) + sin((_938 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_937 * 0.800000011920928955078125) + _946)))) + (0.5 * sin(((_937 + _938) * 2.900000095367431640625) + (_946 * 2.0)))) * 0.01200000010430812835693359375)));
        _978 = _829 * mix(1.0, 0.5, _971 * (1.0 - _849));
        _979 = mix(_865, min(_865, 0.180000007152557373046875), _971);
    }
    else
    {
        _978 = _829;
        _979 = _865;
    }
    float _980 = clamp(_979, 0.07999999821186065673828125, 1.0);
    vec3 _981 = dFdx(_930);
    vec3 _982 = dFdy(_930);
    float _987 = _980 * _980;
    float _993 = sqrt(sqrt(clamp((_987 * _987) + min(0.25 * (dot(_981, _981) + dot(_982, _982)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _995 = _978 * (1.0 - _849);
    vec3 _1002 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _978, vec3(_849));
    float _1005 = _993 * _993;
    float _1006 = max(_1005, 0.02999999932944774627685546875);
    vec3 _1007 = _930 * _930;
    float _1013 = _1007.x;
    float _1020 = _1007.y;
    float _1028 = _1007.z;
    vec3 _1031 = (((ambientCube[int(_930.x < 0.0)] * _1013) + (ambientCube[(_930.y < 0.0) ? 3 : 2] * _1020)) + (ambientCube[(_930.z < 0.0) ? 5 : 4] * _1028)).xyz;
    float _1079;
    vec3 _1080;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1040 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1045 = _304 * _304;
        vec3 _1073 = ((_1040 * _1040) * bakedRange) * clamp(_1031 / max((((ambientCube[int(_304.x < 0.0)] * _1045.x) + (ambientCube[(_304.y < 0.0) ? 3 : 2] * _1045.y)) + (ambientCube[(_304.z < 0.0) ? 5 : 4] * _1045.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1079 = clamp(dot(_1073, vec3(0.333000004291534423828125)) / max(dot(_1031, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1080 = _1073;
    }
    else
    {
        _1079 = 1.0;
        _1080 = _1031;
    }
    vec3 _1086 = reflect(-_834, _930);
    vec4 _1088 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _993) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1089 = _1088.x;
    vec2 _1099 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1089 * _1089, exp2((-9.27999973297119140625) * max(dot(_930, _834), 0.001000000047497451305389404296875))) * _1089) + _1088.y)) + _1088.zw;
    vec3 _1158;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1117 = _1086 * _1086;
            _1158 = (((ambientCube[int(_1086.x < 0.0)] * _1117.x) + (ambientCube[(_1086.y < 0.0) ? 3 : 2] * _1117.y)) + (ambientCube[(_1086.z < 0.0) ? 5 : 4] * _1117.z)).xyz;
            break;
        }
        float _1146 = _1086.y;
        _1158 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1146, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1005, 0.0199999995529651641845703125 + _1005, _1146)));
        break;
    } while(false);
    vec3 _1162 = (((_1080 * (1.0 + surfaceMoreSky)) * _995) + ((_1158 * _1079) * ((_1002 * _1099.x) + vec3(_1099.y * clamp(50.0 * _1002.y, 0.0, 1.0))))) * _879;
    vec3 _1194;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1168 = -_930;
        _1194 = _1162 + ((((((ambientCube[int(_1168.x < 0.0)] * _1013) + (ambientCube[(_1168.y < 0.0) ? 3 : 2] * _1020)) + (ambientCube[(_1168.z < 0.0) ? 5 : 4] * _1028)).xyz * surfaceGlow.w) * _995) * _879);
    }
    else
    {
        _1194 = _1162;
    }
    vec3 _1524;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1440;
        do
        {
            vec3 _1209 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1210 = dFdx(_1209);
            vec3 _1211 = dFdy(_1209);
            vec3 _1212 = _1209 + _736;
            if (shadowsEnabled == 0)
            {
                _1440 = 0.0;
                break;
            }
            if (_309 <= 0.0)
            {
                _1440 = 1.0;
                break;
            }
            float _1221 = _1212.z;
            if (_1221 > 1.0)
            {
                _1440 = 0.0;
                break;
            }
            float _1228 = 1.0 - (32.0 * shadowTexel);
            vec2 _1232 = _1212.xy - vec2(0.5);
            vec2 _1237 = abs((_1232 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1241 = max(_1237.x, _1237.y) * 2.0;
            bool _1248;
            if (_1241 >= _1228)
            {
                _1248 = shadowCount > 1;
            }
            else
            {
                _1248 = false;
            }
            int _1249 = int(_1248);
            bool _1250 = false;
            bool _1251 = true;
            float _1267;
            if (!_1248)
            {
                _1267 = _1241;
            }
            else
            {
                vec2 _1262 = abs((_1232 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1267 = max(_1262.x, _1262.y) * 2.0;
            }
            if (_1267 >= _1228)
            {
                _1440 = 0.0;
                break;
            }
            float _1276 = _1210.x;
            float _1277 = _1211.y;
            float _1279 = _1210.y;
            float _1280 = _1211.x;
            float _1283 = _1210.z;
            float _1285 = _1211.z;
            vec3 _1315 = vec3(_1210.xy * shadowAreas[_1249].x, _1283);
            vec3 _1320 = vec3(_1211.xy * shadowAreas[_1249].x, _1285);
            int _1323 = 0;
            int _1324 = 0;
            float _1330 = shadowTexel * 0.75;
            float _1331 = _1221 - ((shadowTexelDepth / shadowAreas[_1249].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_309 * _309, 1.0)) / _309, ((length(vec2((_1283 * _1277) - (_1279 * _1285), (_1276 * _1285) - (_1283 * _1280))) / max(abs((_1276 * _1277) - (_1279 * _1280)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1337 = abs(_1315.xy) + abs(_1320.xy);
            float _1341 = max(max(_1337.x, _1337.y), 1.0000000116860974230803549289703e-07);
            float _1344 = min(1.0, (10.0 * shadowTexel) / _1341);
            float _1345 = 0.560000002384185791015625 * _1344;
            vec3 _1346 = _1315 * _1345;
            float _1347 = 0.189999997615814208984375 * _1344;
            vec3 _1348 = _1315 * _1347;
            vec3 _1349 = _1320 * _1345;
            vec3 _1350 = _1320 * _1347;
            float _1352 = shadowTexel * (-0.75);
            vec3 _1354 = (_1348 + _1349) + vec3(_1352, _1352, 0.0);
            vec2 _1358 = vec2(float(_1249 - 2 * (_1249 / 2)), 0.0) + vec3(((_1232 * shadowAreas[_1249].x) + vec2(0.5)) + shadowAreas[_1249].yz, _1331).xy;
            vec3 _1371 = (_1346 - _1350) + vec3(_1330, _1352, 0.0);
            vec3 _1385 = (_1350 - _1346) + vec3(_1352, _1330, 0.0);
            vec3 _1399 = (vec3(_1330, _1330, 0.0) - _1348) - _1349;
            float _1412 = 2.5 * shadowTexel;
            float _1423 = clamp(((((((textureLod(shadowMap, vec3((_1358 + _1354.xy) * shadowSpace, _1331 + min(_1354.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1358 + _1371.xy) * shadowSpace, _1331 + min(_1371.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1358 + _1385.xy) * shadowSpace, _1331 + min(_1385.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1358 + _1399.xy) * shadowSpace, _1331 + min(_1399.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1412 / clamp(1.5 * _1341, shadowTexel * 0.3125, _1412), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1424 = 2;
            int _1425 = 1;
            float _1439;
            if ((_1248 ? 2 : 1) < shadowCount)
            {
                _1439 = 1.0 - _1423;
            }
            else
            {
                _1439 = (1.0 - _1423) * clamp((_1228 - _1267) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1440 = _1439;
            break;
        } while(false);
        float _1443 = dot(_930, _308);
        vec3 _1446 = normalize(_308 + _834);
        vec3 _1447 = cross(_930, _1446);
        float _1449 = clamp(dot(_308, _1446), 0.0, 1.0);
        float _1452 = clamp(dot(_930, _1446), 0.0, 1.0) * _1006;
        float _1456 = _1006 / (dot(_1447, _1447) + (_1452 * _1452));
        float _1520;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1520 = 1.0;
                break;
            }
            vec2 _1497 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1499 = abs(_1497 - vec2(0.5));
            _1520 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1497, 0.0).x, clamp((0.5 - max(_1499.x, _1499.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1524 = _1194 + ((((sunColor * clamp(_1443, 0.0, 1.0)) * (_995 + (_1002 * min((_1456 * _1456) / (max(_1449 * _1449, 0.100000001490116119384765625) * ((_1006 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _995) * (surfaceGlow.w * clamp(-_1443, 0.0, 1.0)))) * (((1.0 - _1440) * _735) * _1520));
    }
    else
    {
        _1524 = _1194;
    }
    vec3 _1526;
    _1526 = _1524;
    vec3 _1527;
    int _1529 = 0;
    for (;;)
    {
        bool _1539;
        if (_1529 < 32)
        {
            _1539 = _1529 < lightCount;
        }
        else
        {
            _1539 = false;
        }
        if (_1539)
        {
            vec3 _1544 = lightPlace[_1529].xyz - pass_TEXCOORD0;
            float _1545 = dot(_1544, _1544);
            float _1548 = lightPlace[_1529].w * lightPlace[_1529].w;
            if (_1545 < _1548)
            {
                int _1560 = int(lightColor[_1529].w) & 3;
                vec3 _1573;
                if (_1560 >= 2)
                {
                    _1573 = _1544 + (lightSide[_1529].xyz * clamp((-dot(_1544, lightSide[_1529].xyz)) / max(dot(lightSide[_1529].xyz, lightSide[_1529].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1573 = _1544;
                }
                float _1574 = dot(_1573, _1573);
                vec3 _1577 = _1573 * inversesqrt(max(_1574, 9.9999999747524270787835121154785e-07));
                float _1578 = _1545 / _1548;
                float _1581 = clamp(1.0 - (_1578 * _1578), 0.0, 1.0);
                float _1587 = (_1581 * _1581) / max(_1574, max(lightAim[_1529].w * lightAim[_1529].w, 0.00999999977648258209228515625));
                float _1611;
                if (_1560 == 1)
                {
                    float _1599 = clamp((dot(-_1577, lightAim[_1529].xyz) - lightSide[_1529].x) * lightSide[_1529].y, 0.0, 1.0);
                    _1611 = _1587 * (_1599 * _1599);
                }
                else
                {
                    float _1610;
                    if (_1560 == 2)
                    {
                        _1610 = _1587 * clamp(-dot(_1577, lightAim[_1529].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1610 = _1587;
                    }
                    _1611 = _1610;
                }
                bvec3 _1620 = bvec3((int(lightColor[_1529].w) & 64) != 0);
                vec3 _1625 = normalize(_1577 + _834);
                vec3 _1626 = cross(_930, _1625);
                float _1628 = clamp(dot(_1577, _1625), 0.0, 1.0);
                float _1631 = clamp(dot(_930, _1625), 0.0, 1.0) * _1006;
                float _1635 = _1006 / (dot(_1626, _1626) + (_1631 * _1631));
                _1527 = _1526 + ((min(lightColor[_1529].xyz * _1611, vec3(1000.0)) * clamp(dot(_930, _1577), 0.0, 1.0)) * (vec3(_1620.x ? vec3(0.0).x : _995.x, _1620.y ? vec3(0.0).y : _995.y, _1620.z ? vec3(0.0).z : _995.z) + (_1002 * min((_1635 * _1635) / (max(_1628 * _1628, 0.100000001490116119384765625) * ((_1006 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1527 = _1526;
            }
            _1526 = _1527;
            _1529++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1667;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1660 = textureLod(texture5, _794, _301).xyz;
        _1667 = surfaceGlow.xyz * (_1660 * ((_1660 * ((_1660 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1667 = surfaceGlow.xyz;
    }
    vec3 _1671 = (_1526 + _1667) * exposure;
    vec3 _1746;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1746 = _1671;
            break;
        }
        vec3 _1681 = pass_TEXCOORD0 - viewPos;
        float _1683 = max(length(_1681), 0.001000000047497451305389404296875);
        float _1685 = dot(_1681, _307) / _1683;
        float _1688 = airAhead * airAhead;
        float _1694 = inversesqrt(max((1.0 + _1688) - ((2.0 * airAhead) * _1685), 9.9999997473787516355514526367188e-05));
        float _1723 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1726 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1727 = _1726 - _1723;
        float _1741;
        if (abs(_1727) > 0.001000000047497451305389404296875)
        {
            _1741 = (exp(-_1723) - exp(-_1726)) / _1727;
        }
        else
        {
            _1741 = exp(-_1723);
        }
        _1746 = mix(((airEven * (1.0 + (_1685 * _1685))) + (airForward * ((((1.0 - _1688) * _1694) * _1694) * _1694))) + airAround, _1671, exp((-airHides) * (_1683 * _1741)));
        break;
    } while(false);
    vec3 _1784;
    if (isUnbounded != 0)
    {
        _1784 = _1746;
    }
    else
    {
        vec3 _1783;
        do
        {
            float _1759 = max(_1746.x, max(_1746.y, _1746.z));
            if (_1759 < 0.7599999904632568359375)
            {
                _1783 = _1746;
                break;
            }
            float _1765 = 1.0 - (0.0576000027358531951904296875 / (_1759 + (-0.519999980926513671875)));
            _1783 = mix(mix(vec3(_1765), (_1746 * _1765) / vec3(_1759), vec3(1.0 / ((0.1500000059604644775390625 * (_1759 - _1765)) + 1.0))), mix(_1746, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1746, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1746)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1784 = _1783;
    }
    vec3 _1856;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1856 = _1784;
            break;
        }
        vec3 _1792 = pass_TEXCOORD0 - viewPos;
        float _1797 = sqrt(dot(_1792, _1792) * dot(_307.xz, _307.xz));
        float _1806;
        if (_1797 > 9.9999997473787516355514526367188e-05)
        {
            _1806 = clamp(dot(_1792.xz, _307.xz) / _1797, 0.0, 1.0);
        }
        else
        {
            _1806 = 0.0;
        }
        float _1833 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1836 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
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
        _1856 = mix(mix(fogColor, fogSunColor, vec3(_1806)) + (fogGlow * pow(clamp(dot(normalize(_1792), _307), 0.0, 1.0), 12.0)), _1784, vec3(exp(((-fogThickness) * length(_1792)) * _1851)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1856, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _823.w);
    gl_FragDepth = _738;
}
