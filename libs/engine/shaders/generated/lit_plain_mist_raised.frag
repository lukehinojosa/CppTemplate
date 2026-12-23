// Made from lit_plain_mist_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. 8bb3d54695fd0e99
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
    float _931 = clamp(_865, 0.07999999821186065673828125, 1.0);
    vec3 _932 = dFdx(_930);
    vec3 _933 = dFdy(_930);
    float _938 = _931 * _931;
    float _944 = sqrt(sqrt(clamp((_938 * _938) + min(0.25 * (dot(_932, _932) + dot(_933, _933)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _946 = _829 * (1.0 - _849);
    vec3 _953 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _829, vec3(_849));
    float _956 = _944 * _944;
    float _957 = max(_956, 0.02999999932944774627685546875);
    vec3 _958 = _930 * _930;
    float _964 = _958.x;
    float _971 = _958.y;
    float _979 = _958.z;
    vec3 _982 = (((ambientCube[int(_930.x < 0.0)] * _964) + (ambientCube[(_930.y < 0.0) ? 3 : 2] * _971)) + (ambientCube[(_930.z < 0.0) ? 5 : 4] * _979)).xyz;
    float _1030;
    vec3 _1031;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _991 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _996 = _304 * _304;
        vec3 _1024 = ((_991 * _991) * bakedRange) * clamp(_982 / max((((ambientCube[int(_304.x < 0.0)] * _996.x) + (ambientCube[(_304.y < 0.0) ? 3 : 2] * _996.y)) + (ambientCube[(_304.z < 0.0) ? 5 : 4] * _996.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1030 = clamp(dot(_1024, vec3(0.333000004291534423828125)) / max(dot(_982, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1031 = _1024;
    }
    else
    {
        _1030 = 1.0;
        _1031 = _982;
    }
    vec3 _1037 = reflect(-_834, _930);
    vec4 _1039 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _944) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1040 = _1039.x;
    vec2 _1050 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1040 * _1040, exp2((-9.27999973297119140625) * max(dot(_930, _834), 0.001000000047497451305389404296875))) * _1040) + _1039.y)) + _1039.zw;
    vec3 _1109;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1068 = _1037 * _1037;
            _1109 = (((ambientCube[int(_1037.x < 0.0)] * _1068.x) + (ambientCube[(_1037.y < 0.0) ? 3 : 2] * _1068.y)) + (ambientCube[(_1037.z < 0.0) ? 5 : 4] * _1068.z)).xyz;
            break;
        }
        float _1097 = _1037.y;
        _1109 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1097, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _956, 0.0199999995529651641845703125 + _956, _1097)));
        break;
    } while(false);
    vec3 _1113 = (((_1031 * (1.0 + surfaceMoreSky)) * _946) + ((_1109 * _1030) * ((_953 * _1050.x) + vec3(_1050.y * clamp(50.0 * _953.y, 0.0, 1.0))))) * _879;
    vec3 _1145;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1119 = -_930;
        _1145 = _1113 + ((((((ambientCube[int(_1119.x < 0.0)] * _964) + (ambientCube[(_1119.y < 0.0) ? 3 : 2] * _971)) + (ambientCube[(_1119.z < 0.0) ? 5 : 4] * _979)).xyz * surfaceGlow.w) * _946) * _879);
    }
    else
    {
        _1145 = _1113;
    }
    vec3 _1475;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1391;
        do
        {
            vec3 _1160 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1161 = dFdx(_1160);
            vec3 _1162 = dFdy(_1160);
            vec3 _1163 = _1160 + _736;
            if (shadowsEnabled == 0)
            {
                _1391 = 0.0;
                break;
            }
            if (_309 <= 0.0)
            {
                _1391 = 1.0;
                break;
            }
            float _1172 = _1163.z;
            if (_1172 > 1.0)
            {
                _1391 = 0.0;
                break;
            }
            float _1179 = 1.0 - (32.0 * shadowTexel);
            vec2 _1183 = _1163.xy - vec2(0.5);
            vec2 _1188 = abs((_1183 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1192 = max(_1188.x, _1188.y) * 2.0;
            bool _1199;
            if (_1192 >= _1179)
            {
                _1199 = shadowCount > 1;
            }
            else
            {
                _1199 = false;
            }
            int _1200 = int(_1199);
            bool _1201 = false;
            bool _1202 = true;
            float _1218;
            if (!_1199)
            {
                _1218 = _1192;
            }
            else
            {
                vec2 _1213 = abs((_1183 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1218 = max(_1213.x, _1213.y) * 2.0;
            }
            if (_1218 >= _1179)
            {
                _1391 = 0.0;
                break;
            }
            float _1227 = _1161.x;
            float _1228 = _1162.y;
            float _1230 = _1161.y;
            float _1231 = _1162.x;
            float _1234 = _1161.z;
            float _1236 = _1162.z;
            vec3 _1266 = vec3(_1161.xy * shadowAreas[_1200].x, _1234);
            vec3 _1271 = vec3(_1162.xy * shadowAreas[_1200].x, _1236);
            int _1274 = 0;
            int _1275 = 0;
            float _1281 = shadowTexel * 0.75;
            float _1282 = _1172 - ((shadowTexelDepth / shadowAreas[_1200].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_309 * _309, 1.0)) / _309, ((length(vec2((_1234 * _1228) - (_1230 * _1236), (_1227 * _1236) - (_1234 * _1231))) / max(abs((_1227 * _1228) - (_1230 * _1231)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1288 = abs(_1266.xy) + abs(_1271.xy);
            float _1292 = max(max(_1288.x, _1288.y), 1.0000000116860974230803549289703e-07);
            float _1295 = min(1.0, (10.0 * shadowTexel) / _1292);
            float _1296 = 0.560000002384185791015625 * _1295;
            vec3 _1297 = _1266 * _1296;
            float _1298 = 0.189999997615814208984375 * _1295;
            vec3 _1299 = _1266 * _1298;
            vec3 _1300 = _1271 * _1296;
            vec3 _1301 = _1271 * _1298;
            float _1303 = shadowTexel * (-0.75);
            vec3 _1305 = (_1299 + _1300) + vec3(_1303, _1303, 0.0);
            vec2 _1309 = vec2(float(_1200 - 2 * (_1200 / 2)), 0.0) + vec3(((_1183 * shadowAreas[_1200].x) + vec2(0.5)) + shadowAreas[_1200].yz, _1282).xy;
            vec3 _1322 = (_1297 - _1301) + vec3(_1281, _1303, 0.0);
            vec3 _1336 = (_1301 - _1297) + vec3(_1303, _1281, 0.0);
            vec3 _1350 = (vec3(_1281, _1281, 0.0) - _1299) - _1300;
            float _1363 = 2.5 * shadowTexel;
            float _1374 = clamp(((((((textureLod(shadowMap, vec3((_1309 + _1305.xy) * shadowSpace, _1282 + min(_1305.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1309 + _1322.xy) * shadowSpace, _1282 + min(_1322.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1309 + _1336.xy) * shadowSpace, _1282 + min(_1336.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1309 + _1350.xy) * shadowSpace, _1282 + min(_1350.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1363 / clamp(1.5 * _1292, shadowTexel * 0.3125, _1363), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1375 = 2;
            int _1376 = 1;
            float _1390;
            if ((_1199 ? 2 : 1) < shadowCount)
            {
                _1390 = 1.0 - _1374;
            }
            else
            {
                _1390 = (1.0 - _1374) * clamp((_1179 - _1218) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1391 = _1390;
            break;
        } while(false);
        float _1394 = dot(_930, _308);
        vec3 _1397 = normalize(_308 + _834);
        vec3 _1398 = cross(_930, _1397);
        float _1400 = clamp(dot(_308, _1397), 0.0, 1.0);
        float _1403 = clamp(dot(_930, _1397), 0.0, 1.0) * _957;
        float _1407 = _957 / (dot(_1398, _1398) + (_1403 * _1403));
        float _1471;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1471 = 1.0;
                break;
            }
            vec2 _1448 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1450 = abs(_1448 - vec2(0.5));
            _1471 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1448, 0.0).x, clamp((0.5 - max(_1450.x, _1450.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1475 = _1145 + ((((sunColor * clamp(_1394, 0.0, 1.0)) * (_946 + (_953 * min((_1407 * _1407) / (max(_1400 * _1400, 0.100000001490116119384765625) * ((_957 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _946) * (surfaceGlow.w * clamp(-_1394, 0.0, 1.0)))) * (((1.0 - _1391) * _735) * _1471));
    }
    else
    {
        _1475 = _1145;
    }
    vec3 _1477;
    _1477 = _1475;
    vec3 _1478;
    int _1480 = 0;
    for (;;)
    {
        bool _1490;
        if (_1480 < 32)
        {
            _1490 = _1480 < lightCount;
        }
        else
        {
            _1490 = false;
        }
        if (_1490)
        {
            vec3 _1495 = lightPlace[_1480].xyz - pass_TEXCOORD0;
            float _1496 = dot(_1495, _1495);
            float _1499 = lightPlace[_1480].w * lightPlace[_1480].w;
            if (_1496 < _1499)
            {
                int _1511 = int(lightColor[_1480].w) & 3;
                vec3 _1524;
                if (_1511 >= 2)
                {
                    _1524 = _1495 + (lightSide[_1480].xyz * clamp((-dot(_1495, lightSide[_1480].xyz)) / max(dot(lightSide[_1480].xyz, lightSide[_1480].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1524 = _1495;
                }
                float _1525 = dot(_1524, _1524);
                vec3 _1528 = _1524 * inversesqrt(max(_1525, 9.9999999747524270787835121154785e-07));
                float _1529 = _1496 / _1499;
                float _1532 = clamp(1.0 - (_1529 * _1529), 0.0, 1.0);
                float _1538 = (_1532 * _1532) / max(_1525, max(lightAim[_1480].w * lightAim[_1480].w, 0.00999999977648258209228515625));
                float _1562;
                if (_1511 == 1)
                {
                    float _1550 = clamp((dot(-_1528, lightAim[_1480].xyz) - lightSide[_1480].x) * lightSide[_1480].y, 0.0, 1.0);
                    _1562 = _1538 * (_1550 * _1550);
                }
                else
                {
                    float _1561;
                    if (_1511 == 2)
                    {
                        _1561 = _1538 * clamp(-dot(_1528, lightAim[_1480].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1561 = _1538;
                    }
                    _1562 = _1561;
                }
                bvec3 _1571 = bvec3((int(lightColor[_1480].w) & 64) != 0);
                vec3 _1576 = normalize(_1528 + _834);
                vec3 _1577 = cross(_930, _1576);
                float _1579 = clamp(dot(_1528, _1576), 0.0, 1.0);
                float _1582 = clamp(dot(_930, _1576), 0.0, 1.0) * _957;
                float _1586 = _957 / (dot(_1577, _1577) + (_1582 * _1582));
                _1478 = _1477 + ((min(lightColor[_1480].xyz * _1562, vec3(1000.0)) * clamp(dot(_930, _1528), 0.0, 1.0)) * (vec3(_1571.x ? vec3(0.0).x : _946.x, _1571.y ? vec3(0.0).y : _946.y, _1571.z ? vec3(0.0).z : _946.z) + (_953 * min((_1586 * _1586) / (max(_1579 * _1579, 0.100000001490116119384765625) * ((_957 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1478 = _1477;
            }
            _1477 = _1478;
            _1480++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1618;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1611 = textureLod(texture5, _794, _301).xyz;
        _1618 = surfaceGlow.xyz * (_1611 * ((_1611 * ((_1611 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1618 = surfaceGlow.xyz;
    }
    vec3 _1622 = (_1477 + _1618) * exposure;
    vec3 _1697;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1697 = _1622;
            break;
        }
        vec3 _1632 = pass_TEXCOORD0 - viewPos;
        float _1634 = max(length(_1632), 0.001000000047497451305389404296875);
        float _1636 = dot(_1632, _307) / _1634;
        float _1639 = airAhead * airAhead;
        float _1645 = inversesqrt(max((1.0 + _1639) - ((2.0 * airAhead) * _1636), 9.9999997473787516355514526367188e-05));
        float _1674 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1677 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1678 = _1677 - _1674;
        float _1692;
        if (abs(_1678) > 0.001000000047497451305389404296875)
        {
            _1692 = (exp(-_1674) - exp(-_1677)) / _1678;
        }
        else
        {
            _1692 = exp(-_1674);
        }
        _1697 = mix(((airEven * (1.0 + (_1636 * _1636))) + (airForward * ((((1.0 - _1639) * _1645) * _1645) * _1645))) + airAround, _1622, exp((-airHides) * (_1634 * _1692)));
        break;
    } while(false);
    vec3 _1735;
    if (isUnbounded != 0)
    {
        _1735 = _1697;
    }
    else
    {
        vec3 _1734;
        do
        {
            float _1710 = max(_1697.x, max(_1697.y, _1697.z));
            if (_1710 < 0.7599999904632568359375)
            {
                _1734 = _1697;
                break;
            }
            float _1716 = 1.0 - (0.0576000027358531951904296875 / (_1710 + (-0.519999980926513671875)));
            _1734 = mix(mix(vec3(_1716), (_1697 * _1716) / vec3(_1710), vec3(1.0 / ((0.1500000059604644775390625 * (_1710 - _1716)) + 1.0))), mix(_1697, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1697, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1697)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1735 = _1734;
    }
    bool _1740;
    vec3 _1758;
    do
    {
        _1740 = mistAhead.w <= 0.0;
        if (_1740)
        {
            _1758 = viewPos;
            break;
        }
        vec3 _1745 = pass_TEXCOORD0 - mistEye;
        _1758 = mistEye + (_1745 * min(1.0 / max(dot(_1745, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1830;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1830 = _1735;
            break;
        }
        vec3 _1766 = pass_TEXCOORD0 - _1758;
        float _1771 = sqrt(dot(_1766, _1766) * dot(_307.xz, _307.xz));
        float _1780;
        if (_1771 > 9.9999997473787516355514526367188e-05)
        {
            _1780 = clamp(dot(_1766.xz, _307.xz) / _1771, 0.0, 1.0);
        }
        else
        {
            _1780 = 0.0;
        }
        float _1807 = max((_1758.y - fogFloor) * fogThinning, -4.0);
        float _1810 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1811 = _1810 - _1807;
        float _1825;
        if (abs(_1811) > 0.001000000047497451305389404296875)
        {
            _1825 = (exp(-_1807) - exp(-_1810)) / _1811;
        }
        else
        {
            _1825 = exp(-_1807);
        }
        _1830 = mix(mix(fogColor, fogSunColor, vec3(_1780)) + (fogGlow * pow(clamp(dot(normalize(_1766), _307), 0.0, 1.0), 12.0)), _1735, vec3(exp(((-fogThickness) * length(_1766)) * _1825)));
        break;
    } while(false);
    vec3 _1964;
    do
    {
        if (_1740)
        {
            _1964 = _1830;
            break;
        }
        vec3 _1837 = pass_TEXCOORD0 - mistEye;
        float _1841 = dot(_1837, mistAhead.xyz);
        vec2 _1855 = vec2(0.5) + ((vec2(dot(_1837, mistAcross.xyz), dot(_1837, mistUpward.xyz)) * 0.5) / vec2(max(_1841, 9.9999997473787516355514526367188e-05)));
        float _1863 = sqrt(clamp(_1841 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1866 = floor(_1863 + (-0.5));
        float _1867 = (_1863 - 1.0) - _1866;
        float _1868 = _1866 - 1.0;
        vec4 _1893;
        do
        {
            if (_1868 < 0.0)
            {
                _1893 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1883 = mistTile.xy * 0.5;
            _1893 = textureLod(mistMap, (vec2(_1868 - mistTile.z * trunc(_1868 / mistTile.z), floor(_1868 / mistTile.z)) + clamp(_1855, _1883, vec2(1.0) - _1883)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1894 = 0.5 - _1867;
        float _1900 = min(_1866 + 1.0, mistUpward.w - 1.0);
        vec4 _1925;
        do
        {
            if (_1900 < 0.0)
            {
                _1925 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1915 = mistTile.xy * 0.5;
            _1925 = textureLod(mistMap, (vec2(_1900 - mistTile.z * trunc(_1900 / mistTile.z), floor(_1900 / mistTile.z)) + clamp(_1855, _1915, vec2(1.0) - _1915)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1926 = 0.5 + _1867;
        vec4 _1954;
        do
        {
            if (_1866 < 0.0)
            {
                _1954 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1944 = mistTile.xy * 0.5;
            _1954 = textureLod(mistMap, (vec2(_1866 - mistTile.z * trunc(_1866 / mistTile.z), floor(_1866 / mistTile.z)) + clamp(_1855, _1944, vec2(1.0) - _1944)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1959 = ((_1893 * ((0.5 * _1894) * _1894)) + (_1954 * (0.75 - (_1867 * _1867)))) + (_1925 * ((0.5 * _1926) * _1926));
        _1964 = (_1830 * _1959.w) + _1959.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1964, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _823.w);
    gl_FragDepth = _738;
}
