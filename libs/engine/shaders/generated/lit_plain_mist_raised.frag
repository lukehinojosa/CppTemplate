// Made from lit_plain_mist_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. a65545989893a176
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
    vec3 _305;
    vec3 _308;
    vec3 _309;
    float _310;
    vec2 _268 = dFdx(pass_TEXCOORD1);
    vec2 _269 = dFdy(pass_TEXCOORD1);
    float _272 = _268.x;
    float _273 = _269.y;
    float _275 = _268.y;
    float _276 = _269.x;
    float _281 = max(sqrt(abs((_272 * _273) - (_275 * _276))), 9.9999999392252902907785028219223e-09);
    float _286 = max(log2(_281 * surfaceRaise.w), 0.0);
    vec2 _293 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_281 * 1.5)))));
    float _298 = fract(52.98291778564453125 * fract(dot(_293 - vec2(4096.0) * trunc(_293 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _302 = floor(max(_286 - 0.5, 0.0) + _298);
    float _736;
    vec3 _737;
    float _738;
    float _739;
    vec2 _740;
    do
    {
        _305 = normalize(pass_TEXCOORD3);
        float _306 = length(pass_TEXCOORD6);
        _308 = sunDirection;
        _309 = normalize(_308);
        _310 = dot(_309, _305);
        float _316 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _306);
        vec3 _318 = pass_TEXCOORD6 / vec3(_306);
        float _319 = dot(_318, _305);
        float _320 = max(_319, 0.119999997317790985107421875);
        float _325 = _316 * mix(1.0, 0.4000000059604644775390625, smoothstep(3.0, 12.0, _306 / sqrt(_320)));
        float _396;
        SPIRV_CROSS_BRANCH
        if (_325 < 1.0)
        {
            vec2 _385;
            do
            {
                if (surfaceDetail.y <= 1.0)
                {
                    _385 = pass_TEXCOORD1;
                    break;
                }
                vec2 _338 = floor(pass_TEXCOORD1);
                vec4 _344 = vec4(_338, _338 + vec2(1.0));
                uvec4 _350 = uvec4(_344 - (floor(_344 / vec4(surfaceDetail.y)) * surfaceDetail.y));
                uvec4 _355 = (_350.xzxz * uvec4(2654435761u)) + (_350.yyww * uvec4(2246822519u));
                uvec4 _358 = (_355 ^ (_355 >> uvec4(15u))) * uvec4(739982445u);
                uint _374 = (2u * ((((_358.x >> 31u) + ((_358.y >> 31u) << 1u)) + ((_358.z >> 31u) << 2u)) + ((_358.w >> 31u) << 3u))) & 31u;
                _385 = ((vec2(float((825968358u >> _374) & 3u), float((259139418u >> _374) & 3u)) + pass_TEXCOORD1) - _338) * 0.25;
                break;
            } while(false);
            _396 = textureLod(texture2, _385, _302).w / max(textureLod(texture2, pass_TEXCOORD1, 20.0).w, 0.0500000007450580596923828125);
        }
        else
        {
            _396 = 1.0;
        }
        float _400 = clamp(1.0 + (1.5 * (_396 - 1.0)), 0.300000011920928955078125, 1.7000000476837158203125);
        float _401 = 1.39999997615814208984375 * _400;
        float _404 = (1.39999997615814208984375 * mix(0.75, 1.10000002384185791015625, clamp(_310, 0.0, 1.0))) * _400;
        if (_316 <= 0.0)
        {
            _736 = _404;
            _737 = vec3(0.0);
            _738 = _401;
            _739 = gl_FragCoord.z;
            _740 = pass_TEXCOORD1;
            break;
        }
        vec3 _408 = dFdx(pass_TEXCOORD0);
        vec3 _409 = dFdy(pass_TEXCOORD0);
        float _412 = surfaceRaise.x * _316;
        vec3 _416 = (_318 - (_305 * _319)) * (_412 / _320);
        float _417 = dot(_408, _408);
        float _418 = dot(_408, _409);
        float _419 = dot(_409, _409);
        float _423 = max((_417 * _419) - (_418 * _418), 1.0000000031710768509710513471353e-30);
        float _424 = dot(_416, _408);
        float _426 = dot(_416, _409);
        vec2 _436 = (_268 * (((_419 * _424) - (_418 * _426)) / _423)) + (_269 * (((_417 * _426) - (_418 * _424)) / _423));
        vec2 _443 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _448 = dot(_443, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _453 = dot(vec2(-_443.y, _443.x), pass_TEXCOORD0.xz);
        vec3 _475 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _448) + (0.100000001490116119384765625 * _453))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _448) - (0.23000000417232513427734375 * _453)) + 1.7000000476837158203125)))));
        vec3 _478 = _475 - (_305 * dot(_475, _305));
        float _479 = dot(_478, _408);
        float _481 = dot(_478, _409);
        vec2 _492 = ((_268 * (((_419 * _479) - (_418 * _481)) / _423)) + (_269 * (((_417 * _481) - (_418 * _479)) / _423))) * _316;
        float _509 = floor(max((0.5 * (max(log2(max(min(length(_268), length(_269)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _286)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _298);
        int _516 = int(max(surfaceBend.w * clamp(2.0 / _306, 0.0, 1.0), 3.0));
        float _521 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _305)) / max(_412, 9.9999997473787516355514526367188e-06), 1.0);
        float _522 = length(_436);
        float _528 = 24.0 / max((_522 + (2.0 * length(_492))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _532 = ((_522 * surfaceDetail.w) / exp2(_509)) * 1.39999997615814208984375;
        float _537 = 0.5 * float((_516 - 1) * (_516 + 2));
        float _542;
        _542 = _521;
        float _540;
        float _544;
        int _546;
        float _548;
        float _605;
        float _606;
        float _607;
        float _539 = _537;
        float _543 = _521;
        int _545 = 0;
        float _547 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_545 < _516)
            {
                vec4 _564 = textureLod(texture1, ((pass_TEXCOORD1 + (_436 * _543)) - ((_492 * _543) * _543)) / vec2(surfaceDetail.y), _509);
                _548 = clamp(sqrt((_542 - _543) * _532) - 1.0, 0.0, 1.0);
                if ((_564.w + ((_564.w * (1.0 - _564.w)) * _548)) >= _543)
                {
                    _605 = _548;
                    _606 = _564.w;
                    _607 = _543;
                    break;
                }
                vec3 _582 = min(max(vec3(_543) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _564.xyz * _528);
                _546 = _545 + 1;
                float _601;
                if (_546 < _516)
                {
                    _601 = max(_543 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_545 + 2) * (0.5 + _298)) / _539, 1.0);
                }
                else
                {
                    _601 = _543;
                }
                _544 = _543 - max(max(_582.x, max(_582.y, _582.z)), _601);
                _540 = _539 - float(_545 + 2);
                _539 = _540;
                _542 = _543;
                _543 = _544;
                _545 = _546;
                _547 = _548;
                continue;
            }
            else
            {
                _605 = _547;
                _606 = 0.0;
                _607 = 0.0;
                break;
            }
        }
        float _612;
        float _614;
        _612 = _606;
        _614 = _607;
        float _609 = _542;
        int _616 = 0;
        SPIRV_CROSS_LOOP
        for (; _616 < 2; )
        {
            float _620 = _609 + _614;
            float _621 = 0.5 * _620;
            vec4 _634 = textureLod(texture1, ((pass_TEXCOORD1 + (_436 * _621)) - ((_492 * _621) * _621)) / vec2(surfaceDetail.y), _509);
            float _635 = _634.w;
            bool _640 = (_635 + ((_635 * (1.0 - _635)) * _605)) >= _621;
            _609 = _640 ? _609 : _621;
            _612 = _640 ? _635 : _612;
            _614 = _640 ? _621 : _614;
            _616++;
            continue;
        }
        vec2 _642 = pass_TEXCOORD1 + (_436 * _614);
        float _643 = min(_612, _614);
        int _645 = max((_516 / 5), 1);
        float _709;
        do
        {
            bool _652;
            if (_310 > 0.0199999995529651641845703125)
            {
                _652 = _643 > 0.980000019073486328125;
            }
            else
            {
                _652 = true;
            }
            if (_652)
            {
                _709 = 1.0;
                break;
            }
            vec3 _656 = _309 - (_305 * _310);
            vec3 _658 = _656 * (surfaceRaise.x / _310);
            float _659 = dot(_658, _408);
            float _661 = dot(_658, _409);
            vec2 _671 = (_268 * (((_419 * _659) - (_418 * _661)) / _423)) + (_269 * (((_417 * _661) - (_418 * _659)) / _423));
            float _677 = min(1.0 - _643, (0.5 * _310) / max(length(_656), 0.00999999977648258209228515625));
            float _679;
            _679 = 0.0;
            SPIRV_CROSS_LOOP
            for (int _682 = 1; _682 <= _645; )
            {
                float _689 = (_677 * float(_682)) / float(_645);
                float _690 = _643 + _689;
                _679 = max(_679, clamp((textureLod(texture1, ((_642 + (_671 * _689)) - ((_492 * _690) * _690)) / vec2(surfaceDetail.y), _509).w - _690) * 3.0, 0.0, 1.0));
                _682++;
                continue;
            }
            _709 = 1.0 - _679;
            break;
        } while(false);
        float _721 = min(((0.5 * (_643 + _614)) * _412) / (_320 * _306), 0.89999997615814208984375);
        float _722 = 0.5 * _721;
        _736 = mix(_404, _709 * mix(surfaceRaise.y, 1.10000002384185791015625, _643), _325);
        _737 = pass_TEXCOORD7 * _722;
        _738 = mix(_401, _643, _325);
        _739 = gl_FragCoord.z + (((_722 / (1.0 - _721)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _740 = _642 - ((_492 * _614) * _614);
        break;
    } while(false);
    vec2 _795;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _795 = _740;
            break;
        }
        vec2 _748 = floor(_740);
        vec4 _754 = vec4(_748, _748 + vec2(1.0));
        uvec4 _760 = uvec4(_754 - (floor(_754 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _765 = (_760.xzxz * uvec4(2654435761u)) + (_760.yyww * uvec4(2246822519u));
        uvec4 _768 = (_765 ^ (_765 >> uvec4(15u))) * uvec4(739982445u);
        uint _784 = (2u * ((((_768.x >> 31u) + ((_768.y >> 31u) << 1u)) + ((_768.z >> 31u) << 2u)) + ((_768.w >> 31u) << 3u))) & 31u;
        _795 = ((vec2(float((825968358u >> _784) & 3u), float((259139418u >> _784) & 3u)) + _740) - _748) * 0.25;
        break;
    } while(false);
    vec4 _799 = textureLod(texture0, _795, _302);
    vec3 _804 = textureLod(texture0, _795, 20.0).xyz;
    vec4 _824 = (vec4(max(_804 + ((_799.xyz - _804) * (1.0 + clamp((_286 - 1.5) * 0.25, 0.0, 1.0))), _804 * 0.300000011920928955078125), _799.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _825 = _824.xyz;
    vec3 _830 = _825 * ((_825 * ((_825 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _835 = normalize(pass_TEXCOORD6);
    float _837 = clamp(5.0 - _286, 0.0, 1.0);
    float _850;
    if ((surfaceMaps & 1) != 0)
    {
        _850 = surfaceNumbers.x * textureLod(texture1, _795, _302).x;
    }
    else
    {
        _850 = surfaceNumbers.x;
    }
    bool _856;
    if ((surfaceMaps & 4) != 0)
    {
        _856 = _837 > 0.0;
    }
    else
    {
        _856 = false;
    }
    float _866;
    if (_856)
    {
        _866 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _795, _302).x, _837);
    }
    else
    {
        _866 = surfaceNumbers.y;
    }
    float _876;
    if ((surfaceMaps & 8) != 0)
    {
        _876 = textureLod(texture4, _795, _302).x;
    }
    else
    {
        _876 = 1.0;
    }
    float _880 = _876 * mix(surfaceRaise.y, 1.0, _738);
    bool _886;
    if ((surfaceMaps & 2) != 0)
    {
        _886 = _837 > 0.0;
    }
    else
    {
        _886 = false;
    }
    vec3 _931;
    if (_886)
    {
        float _891 = surfaceNumbers.z * _837;
        vec3 _900 = ((textureLod(texture2, _795, _302).xyz * 2.0) - vec3(1.0)) * vec3(_891, _891, 1.0);
        vec3 _901 = dFdx(pass_TEXCOORD0);
        vec3 _903 = cross(dFdy(pass_TEXCOORD0), _305);
        vec3 _904 = cross(_305, _901);
        vec3 _907 = (_903 * _272) + (_904 * _276);
        vec3 _910 = (_903 * _275) + (_904 * _273);
        float _919 = inversesqrt(max(max(dot(_907, _907), dot(_910, _910)), 9.9999996826552253889678874634872e-21)) * ((dot(_901, _903) < 0.0) ? (-1.0) : 1.0);
        _931 = normalize((((_907 * _919) * _900.x) - ((_910 * _919) * _900.y)) + (_305 * _900.z));
    }
    else
    {
        _931 = _305;
    }
    float _932 = clamp(_866, 0.07999999821186065673828125, 1.0);
    vec3 _933 = dFdx(_931);
    vec3 _934 = dFdy(_931);
    float _939 = _932 * _932;
    float _945 = sqrt(sqrt(clamp((_939 * _939) + min(0.25 * (dot(_933, _933) + dot(_934, _934)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _947 = _830 * (1.0 - _850);
    vec3 _954 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _830, vec3(_850));
    float _957 = _945 * _945;
    float _958 = max(_957, 0.02999999932944774627685546875);
    vec3 _959 = _931 * _931;
    float _965 = _959.x;
    float _972 = _959.y;
    float _980 = _959.z;
    vec3 _983 = (((ambientCube[int(_931.x < 0.0)] * _965) + (ambientCube[(_931.y < 0.0) ? 3 : 2] * _972)) + (ambientCube[(_931.z < 0.0) ? 5 : 4] * _980)).xyz;
    float _1031;
    vec3 _1032;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _992 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _997 = _305 * _305;
        vec3 _1025 = ((_992 * _992) * bakedRange) * clamp(_983 / max((((ambientCube[int(_305.x < 0.0)] * _997.x) + (ambientCube[(_305.y < 0.0) ? 3 : 2] * _997.y)) + (ambientCube[(_305.z < 0.0) ? 5 : 4] * _997.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1031 = clamp(dot(_1025, vec3(0.333000004291534423828125)) / max(dot(_983, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1032 = _1025;
    }
    else
    {
        _1031 = 1.0;
        _1032 = _983;
    }
    vec3 _1038 = reflect(-_835, _931);
    vec4 _1040 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _945) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1041 = _1040.x;
    vec2 _1051 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1041 * _1041, exp2((-9.27999973297119140625) * max(dot(_931, _835), 0.001000000047497451305389404296875))) * _1041) + _1040.y)) + _1040.zw;
    vec3 _1110;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1069 = _1038 * _1038;
            _1110 = (((ambientCube[int(_1038.x < 0.0)] * _1069.x) + (ambientCube[(_1038.y < 0.0) ? 3 : 2] * _1069.y)) + (ambientCube[(_1038.z < 0.0) ? 5 : 4] * _1069.z)).xyz;
            break;
        }
        float _1098 = _1038.y;
        _1110 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1098, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _957, 0.0199999995529651641845703125 + _957, _1098)));
        break;
    } while(false);
    vec3 _1114 = (((_1032 * (1.0 + surfaceMoreSky)) * _947) + ((_1110 * _1031) * ((_954 * _1051.x) + vec3(_1051.y * clamp(50.0 * _954.y, 0.0, 1.0))))) * _880;
    vec3 _1146;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1120 = -_931;
        _1146 = _1114 + ((((((ambientCube[int(_1120.x < 0.0)] * _965) + (ambientCube[(_1120.y < 0.0) ? 3 : 2] * _972)) + (ambientCube[(_1120.z < 0.0) ? 5 : 4] * _980)).xyz * surfaceGlow.w) * _947) * _880);
    }
    else
    {
        _1146 = _1114;
    }
    vec3 _1476;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1392;
        do
        {
            vec3 _1161 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1162 = dFdx(_1161);
            vec3 _1163 = dFdy(_1161);
            vec3 _1164 = _1161 + _737;
            if (shadowsEnabled == 0)
            {
                _1392 = 0.0;
                break;
            }
            if (_310 <= 0.0)
            {
                _1392 = 1.0;
                break;
            }
            float _1173 = _1164.z;
            if (_1173 > 1.0)
            {
                _1392 = 0.0;
                break;
            }
            float _1180 = 1.0 - (32.0 * shadowTexel);
            vec2 _1184 = _1164.xy - vec2(0.5);
            vec2 _1189 = abs((_1184 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1193 = max(_1189.x, _1189.y) * 2.0;
            bool _1200;
            if (_1193 >= _1180)
            {
                _1200 = shadowCount > 1;
            }
            else
            {
                _1200 = false;
            }
            int _1201 = int(_1200);
            bool _1202 = false;
            bool _1203 = true;
            float _1219;
            if (!_1200)
            {
                _1219 = _1193;
            }
            else
            {
                vec2 _1214 = abs((_1184 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1219 = max(_1214.x, _1214.y) * 2.0;
            }
            if (_1219 >= _1180)
            {
                _1392 = 0.0;
                break;
            }
            float _1228 = _1162.x;
            float _1229 = _1163.y;
            float _1231 = _1162.y;
            float _1232 = _1163.x;
            float _1235 = _1162.z;
            float _1237 = _1163.z;
            vec3 _1267 = vec3(_1162.xy * shadowAreas[_1201].x, _1235);
            vec3 _1272 = vec3(_1163.xy * shadowAreas[_1201].x, _1237);
            int _1275 = 0;
            int _1276 = 0;
            float _1282 = shadowTexel * 0.75;
            float _1283 = _1173 - ((shadowTexelDepth / shadowAreas[_1201].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_310 * _310, 1.0)) / _310, ((length(vec2((_1235 * _1229) - (_1231 * _1237), (_1228 * _1237) - (_1235 * _1232))) / max(abs((_1228 * _1229) - (_1231 * _1232)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1289 = abs(_1267.xy) + abs(_1272.xy);
            float _1293 = max(max(_1289.x, _1289.y), 1.0000000116860974230803549289703e-07);
            float _1296 = min(1.0, (10.0 * shadowTexel) / _1293);
            float _1297 = 0.560000002384185791015625 * _1296;
            vec3 _1298 = _1267 * _1297;
            float _1299 = 0.189999997615814208984375 * _1296;
            vec3 _1300 = _1267 * _1299;
            vec3 _1301 = _1272 * _1297;
            vec3 _1302 = _1272 * _1299;
            float _1304 = shadowTexel * (-0.75);
            vec3 _1306 = (_1300 + _1301) + vec3(_1304, _1304, 0.0);
            vec2 _1310 = vec2(float(_1201 - 2 * (_1201 / 2)), 0.0) + vec3(((_1184 * shadowAreas[_1201].x) + vec2(0.5)) + shadowAreas[_1201].yz, _1283).xy;
            vec3 _1323 = (_1298 - _1302) + vec3(_1282, _1304, 0.0);
            vec3 _1337 = (_1302 - _1298) + vec3(_1304, _1282, 0.0);
            vec3 _1351 = (vec3(_1282, _1282, 0.0) - _1300) - _1301;
            float _1364 = 2.5 * shadowTexel;
            float _1375 = clamp(((((((textureLod(shadowMap, vec3((_1310 + _1306.xy) * shadowSpace, _1283 + min(_1306.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1310 + _1323.xy) * shadowSpace, _1283 + min(_1323.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1310 + _1337.xy) * shadowSpace, _1283 + min(_1337.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1310 + _1351.xy) * shadowSpace, _1283 + min(_1351.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1364 / clamp(1.5 * _1293, shadowTexel * 0.3125, _1364), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1376 = 2;
            int _1377 = 1;
            float _1391;
            if ((_1200 ? 2 : 1) < shadowCount)
            {
                _1391 = 1.0 - _1375;
            }
            else
            {
                _1391 = (1.0 - _1375) * clamp((_1180 - _1219) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1392 = _1391;
            break;
        } while(false);
        float _1395 = dot(_931, _309);
        vec3 _1398 = normalize(_309 + _835);
        vec3 _1399 = cross(_931, _1398);
        float _1401 = clamp(dot(_309, _1398), 0.0, 1.0);
        float _1404 = clamp(dot(_931, _1398), 0.0, 1.0) * _958;
        float _1408 = _958 / (dot(_1399, _1399) + (_1404 * _1404));
        float _1472;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1472 = 1.0;
                break;
            }
            vec2 _1449 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1451 = abs(_1449 - vec2(0.5));
            _1472 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1449, 0.0).x, clamp((0.5 - max(_1451.x, _1451.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1476 = _1146 + ((((sunColor * clamp(_1395, 0.0, 1.0)) * (_947 + (_954 * min((_1408 * _1408) / (max(_1401 * _1401, 0.100000001490116119384765625) * ((_958 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _947) * (surfaceGlow.w * clamp(-_1395, 0.0, 1.0)))) * (((1.0 - _1392) * _736) * _1472));
    }
    else
    {
        _1476 = _1146;
    }
    vec3 _1478;
    _1478 = _1476;
    vec3 _1479;
    int _1481 = 0;
    for (;;)
    {
        bool _1491;
        if (_1481 < 32)
        {
            _1491 = _1481 < lightCount;
        }
        else
        {
            _1491 = false;
        }
        if (_1491)
        {
            vec3 _1496 = lightPlace[_1481].xyz - pass_TEXCOORD0;
            float _1497 = dot(_1496, _1496);
            float _1500 = lightPlace[_1481].w * lightPlace[_1481].w;
            if (_1497 < _1500)
            {
                int _1512 = int(lightColor[_1481].w) & 3;
                vec3 _1525;
                if (_1512 >= 2)
                {
                    _1525 = _1496 + (lightSide[_1481].xyz * clamp((-dot(_1496, lightSide[_1481].xyz)) / max(dot(lightSide[_1481].xyz, lightSide[_1481].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1525 = _1496;
                }
                float _1526 = dot(_1525, _1525);
                vec3 _1529 = _1525 * inversesqrt(max(_1526, 9.9999999747524270787835121154785e-07));
                float _1530 = _1497 / _1500;
                float _1533 = clamp(1.0 - (_1530 * _1530), 0.0, 1.0);
                float _1539 = (_1533 * _1533) / max(_1526, max(lightAim[_1481].w * lightAim[_1481].w, 0.00999999977648258209228515625));
                float _1563;
                if (_1512 == 1)
                {
                    float _1551 = clamp((dot(-_1529, lightAim[_1481].xyz) - lightSide[_1481].x) * lightSide[_1481].y, 0.0, 1.0);
                    _1563 = _1539 * (_1551 * _1551);
                }
                else
                {
                    float _1562;
                    if (_1512 == 2)
                    {
                        _1562 = _1539 * clamp(-dot(_1529, lightAim[_1481].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1562 = _1539;
                    }
                    _1563 = _1562;
                }
                bvec3 _1572 = bvec3((int(lightColor[_1481].w) & 64) != 0);
                vec3 _1577 = normalize(_1529 + _835);
                vec3 _1578 = cross(_931, _1577);
                float _1580 = clamp(dot(_1529, _1577), 0.0, 1.0);
                float _1583 = clamp(dot(_931, _1577), 0.0, 1.0) * _958;
                float _1587 = _958 / (dot(_1578, _1578) + (_1583 * _1583));
                _1479 = _1478 + ((min(lightColor[_1481].xyz * _1563, vec3(1000.0)) * clamp(dot(_931, _1529), 0.0, 1.0)) * (vec3(_1572.x ? vec3(0.0).x : _947.x, _1572.y ? vec3(0.0).y : _947.y, _1572.z ? vec3(0.0).z : _947.z) + (_954 * min((_1587 * _1587) / (max(_1580 * _1580, 0.100000001490116119384765625) * ((_958 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1479 = _1478;
            }
            _1478 = _1479;
            _1481++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1619;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1612 = textureLod(texture5, _795, _302).xyz;
        _1619 = surfaceGlow.xyz * (_1612 * ((_1612 * ((_1612 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1619 = surfaceGlow.xyz;
    }
    vec3 _1623 = (_1478 + _1619) * exposure;
    vec3 _1698;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1698 = _1623;
            break;
        }
        vec3 _1633 = pass_TEXCOORD0 - viewPos;
        float _1635 = max(length(_1633), 0.001000000047497451305389404296875);
        float _1637 = dot(_1633, _308) / _1635;
        float _1640 = airAhead * airAhead;
        float _1646 = inversesqrt(max((1.0 + _1640) - ((2.0 * airAhead) * _1637), 9.9999997473787516355514526367188e-05));
        float _1675 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1678 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1679 = _1678 - _1675;
        float _1693;
        if (abs(_1679) > 0.001000000047497451305389404296875)
        {
            _1693 = (exp(-_1675) - exp(-_1678)) / _1679;
        }
        else
        {
            _1693 = exp(-_1675);
        }
        _1698 = mix(((airEven * (1.0 + (_1637 * _1637))) + (airForward * ((((1.0 - _1640) * _1646) * _1646) * _1646))) + airAround, _1623, exp((-airHides) * (_1635 * _1693)));
        break;
    } while(false);
    vec3 _1736;
    if (isUnbounded != 0)
    {
        _1736 = _1698;
    }
    else
    {
        vec3 _1735;
        do
        {
            float _1711 = max(_1698.x, max(_1698.y, _1698.z));
            if (_1711 < 0.7599999904632568359375)
            {
                _1735 = _1698;
                break;
            }
            float _1717 = 1.0 - (0.0576000027358531951904296875 / (_1711 + (-0.519999980926513671875)));
            _1735 = mix(mix(vec3(_1717), (_1698 * _1717) / vec3(_1711), vec3(1.0 / ((0.1500000059604644775390625 * (_1711 - _1717)) + 1.0))), mix(_1698, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1698, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1698)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1736 = _1735;
    }
    bool _1741;
    vec3 _1759;
    do
    {
        _1741 = mistAhead.w <= 0.0;
        if (_1741)
        {
            _1759 = viewPos;
            break;
        }
        vec3 _1746 = pass_TEXCOORD0 - mistEye;
        _1759 = mistEye + (_1746 * min(1.0 / max(dot(_1746, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1831;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1831 = _1736;
            break;
        }
        vec3 _1767 = pass_TEXCOORD0 - _1759;
        float _1772 = sqrt(dot(_1767, _1767) * dot(_308.xz, _308.xz));
        float _1781;
        if (_1772 > 9.9999997473787516355514526367188e-05)
        {
            _1781 = clamp(dot(_1767.xz, _308.xz) / _1772, 0.0, 1.0);
        }
        else
        {
            _1781 = 0.0;
        }
        float _1808 = max((_1759.y - fogFloor) * fogThinning, -4.0);
        float _1811 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1812 = _1811 - _1808;
        float _1826;
        if (abs(_1812) > 0.001000000047497451305389404296875)
        {
            _1826 = (exp(-_1808) - exp(-_1811)) / _1812;
        }
        else
        {
            _1826 = exp(-_1808);
        }
        _1831 = mix(mix(fogColor, fogSunColor, vec3(_1781)) + (fogGlow * pow(clamp(dot(normalize(_1767), _308), 0.0, 1.0), 12.0)), _1736, vec3(exp(((-fogThickness) * length(_1767)) * _1826)));
        break;
    } while(false);
    vec3 _1965;
    do
    {
        if (_1741)
        {
            _1965 = _1831;
            break;
        }
        vec3 _1838 = pass_TEXCOORD0 - mistEye;
        float _1842 = dot(_1838, mistAhead.xyz);
        vec2 _1856 = vec2(0.5) + ((vec2(dot(_1838, mistAcross.xyz), dot(_1838, mistUpward.xyz)) * 0.5) / vec2(max(_1842, 9.9999997473787516355514526367188e-05)));
        float _1864 = sqrt(clamp(_1842 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1867 = floor(_1864 + (-0.5));
        float _1868 = (_1864 - 1.0) - _1867;
        float _1869 = _1867 - 1.0;
        vec4 _1894;
        do
        {
            if (_1869 < 0.0)
            {
                _1894 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1884 = mistTile.xy * 0.5;
            _1894 = textureLod(mistMap, (vec2(_1869 - mistTile.z * trunc(_1869 / mistTile.z), floor(_1869 / mistTile.z)) + clamp(_1856, _1884, vec2(1.0) - _1884)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1895 = 0.5 - _1868;
        float _1901 = min(_1867 + 1.0, mistUpward.w - 1.0);
        vec4 _1926;
        do
        {
            if (_1901 < 0.0)
            {
                _1926 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1916 = mistTile.xy * 0.5;
            _1926 = textureLod(mistMap, (vec2(_1901 - mistTile.z * trunc(_1901 / mistTile.z), floor(_1901 / mistTile.z)) + clamp(_1856, _1916, vec2(1.0) - _1916)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1927 = 0.5 + _1868;
        vec4 _1955;
        do
        {
            if (_1867 < 0.0)
            {
                _1955 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1945 = mistTile.xy * 0.5;
            _1955 = textureLod(mistMap, (vec2(_1867 - mistTile.z * trunc(_1867 / mistTile.z), floor(_1867 / mistTile.z)) + clamp(_1856, _1945, vec2(1.0) - _1945)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1960 = ((_1894 * ((0.5 * _1895) * _1895)) + (_1955 * (0.75 - (_1868 * _1868)))) + (_1926 * ((0.5 * _1927) * _1927));
        _1965 = (_1831 * _1960.w) + _1960.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1965, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _824.w);
    gl_FragDepth = _739;
}
