// Made from lit_plain_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. ecc84ed0eb5710e1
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
    vec3 _296;
    vec3 _299;
    vec3 _300;
    float _301;
    vec2 _259 = dFdx(pass_TEXCOORD1);
    vec2 _260 = dFdy(pass_TEXCOORD1);
    float _263 = _259.x;
    float _264 = _260.y;
    float _266 = _259.y;
    float _267 = _260.x;
    float _272 = max(sqrt(abs((_263 * _264) - (_266 * _267))), 9.9999999392252902907785028219223e-09);
    float _277 = max(log2(_272 * surfaceRaise.w), 0.0);
    vec2 _284 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_272 * 1.5)))));
    float _289 = fract(52.98291778564453125 * fract(dot(_284 - vec2(4096.0) * trunc(_284 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _293 = floor(max(_277 - 0.5, 0.0) + _289);
    float _727;
    vec3 _728;
    float _729;
    float _730;
    vec2 _731;
    do
    {
        _296 = normalize(pass_TEXCOORD3);
        float _297 = length(pass_TEXCOORD6);
        _299 = sunDirection;
        _300 = normalize(_299);
        _301 = dot(_300, _296);
        float _307 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _297);
        vec3 _309 = pass_TEXCOORD6 / vec3(_297);
        float _310 = dot(_309, _296);
        float _311 = max(_310, 0.119999997317790985107421875);
        float _316 = _307 * mix(1.0, 0.4000000059604644775390625, smoothstep(3.0, 12.0, _297 / sqrt(_311)));
        float _387;
        SPIRV_CROSS_BRANCH
        if (_316 < 1.0)
        {
            vec2 _376;
            do
            {
                if (surfaceDetail.y <= 1.0)
                {
                    _376 = pass_TEXCOORD1;
                    break;
                }
                vec2 _329 = floor(pass_TEXCOORD1);
                vec4 _335 = vec4(_329, _329 + vec2(1.0));
                uvec4 _341 = uvec4(_335 - (floor(_335 / vec4(surfaceDetail.y)) * surfaceDetail.y));
                uvec4 _346 = (_341.xzxz * uvec4(2654435761u)) + (_341.yyww * uvec4(2246822519u));
                uvec4 _349 = (_346 ^ (_346 >> uvec4(15u))) * uvec4(739982445u);
                uint _365 = (2u * ((((_349.x >> 31u) + ((_349.y >> 31u) << 1u)) + ((_349.z >> 31u) << 2u)) + ((_349.w >> 31u) << 3u))) & 31u;
                _376 = ((vec2(float((825968358u >> _365) & 3u), float((259139418u >> _365) & 3u)) + pass_TEXCOORD1) - _329) * 0.25;
                break;
            } while(false);
            _387 = textureLod(texture2, _376, _293).w / max(textureLod(texture2, pass_TEXCOORD1, 20.0).w, 0.0500000007450580596923828125);
        }
        else
        {
            _387 = 1.0;
        }
        float _391 = clamp(1.0 + (1.5 * (_387 - 1.0)), 0.300000011920928955078125, 1.7000000476837158203125);
        float _392 = 1.39999997615814208984375 * _391;
        float _395 = (1.39999997615814208984375 * mix(0.75, 1.10000002384185791015625, clamp(_301, 0.0, 1.0))) * _391;
        if (_307 <= 0.0)
        {
            _727 = _395;
            _728 = vec3(0.0);
            _729 = _392;
            _730 = gl_FragCoord.z;
            _731 = pass_TEXCOORD1;
            break;
        }
        vec3 _399 = dFdx(pass_TEXCOORD0);
        vec3 _400 = dFdy(pass_TEXCOORD0);
        float _403 = surfaceRaise.x * _307;
        vec3 _407 = (_309 - (_296 * _310)) * (_403 / _311);
        float _408 = dot(_399, _399);
        float _409 = dot(_399, _400);
        float _410 = dot(_400, _400);
        float _414 = max((_408 * _410) - (_409 * _409), 1.0000000031710768509710513471353e-30);
        float _415 = dot(_407, _399);
        float _417 = dot(_407, _400);
        vec2 _427 = (_259 * (((_410 * _415) - (_409 * _417)) / _414)) + (_260 * (((_408 * _417) - (_409 * _415)) / _414));
        vec2 _434 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _439 = dot(_434, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _444 = dot(vec2(-_434.y, _434.x), pass_TEXCOORD0.xz);
        vec3 _466 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _439) + (0.100000001490116119384765625 * _444))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _439) - (0.23000000417232513427734375 * _444)) + 1.7000000476837158203125)))));
        vec3 _469 = _466 - (_296 * dot(_466, _296));
        float _470 = dot(_469, _399);
        float _472 = dot(_469, _400);
        vec2 _483 = ((_259 * (((_410 * _470) - (_409 * _472)) / _414)) + (_260 * (((_408 * _472) - (_409 * _470)) / _414))) * _307;
        float _500 = floor(max((0.5 * (max(log2(max(min(length(_259), length(_260)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _277)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _289);
        int _507 = int(max(surfaceBend.w * clamp(2.0 / _297, 0.0, 1.0), 3.0));
        float _512 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _296)) / max(_403, 9.9999997473787516355514526367188e-06), 1.0);
        float _513 = length(_427);
        float _519 = 24.0 / max((_513 + (2.0 * length(_483))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _523 = ((_513 * surfaceDetail.w) / exp2(_500)) * 1.39999997615814208984375;
        float _528 = 0.5 * float((_507 - 1) * (_507 + 2));
        float _533;
        _533 = _512;
        float _531;
        float _535;
        int _537;
        float _539;
        float _596;
        float _597;
        float _598;
        float _530 = _528;
        float _534 = _512;
        int _536 = 0;
        float _538 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_536 < _507)
            {
                vec4 _555 = textureLod(texture1, ((pass_TEXCOORD1 + (_427 * _534)) - ((_483 * _534) * _534)) / vec2(surfaceDetail.y), _500);
                _539 = clamp(sqrt((_533 - _534) * _523) - 1.0, 0.0, 1.0);
                if ((_555.w + ((_555.w * (1.0 - _555.w)) * _539)) >= _534)
                {
                    _596 = _539;
                    _597 = _555.w;
                    _598 = _534;
                    break;
                }
                vec3 _573 = min(max(vec3(_534) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _555.xyz * _519);
                _537 = _536 + 1;
                float _592;
                if (_537 < _507)
                {
                    _592 = max(_534 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_536 + 2) * (0.5 + _289)) / _530, 1.0);
                }
                else
                {
                    _592 = _534;
                }
                _535 = _534 - max(max(_573.x, max(_573.y, _573.z)), _592);
                _531 = _530 - float(_536 + 2);
                _530 = _531;
                _533 = _534;
                _534 = _535;
                _536 = _537;
                _538 = _539;
                continue;
            }
            else
            {
                _596 = _538;
                _597 = 0.0;
                _598 = 0.0;
                break;
            }
        }
        float _603;
        float _605;
        _603 = _597;
        _605 = _598;
        float _600 = _533;
        int _607 = 0;
        SPIRV_CROSS_LOOP
        for (; _607 < 2; )
        {
            float _611 = _600 + _605;
            float _612 = 0.5 * _611;
            vec4 _625 = textureLod(texture1, ((pass_TEXCOORD1 + (_427 * _612)) - ((_483 * _612) * _612)) / vec2(surfaceDetail.y), _500);
            float _626 = _625.w;
            bool _631 = (_626 + ((_626 * (1.0 - _626)) * _596)) >= _612;
            _600 = _631 ? _600 : _612;
            _603 = _631 ? _626 : _603;
            _605 = _631 ? _612 : _605;
            _607++;
            continue;
        }
        vec2 _633 = pass_TEXCOORD1 + (_427 * _605);
        float _634 = min(_603, _605);
        int _636 = max((_507 / 5), 1);
        float _700;
        do
        {
            bool _643;
            if (_301 > 0.0199999995529651641845703125)
            {
                _643 = _634 > 0.980000019073486328125;
            }
            else
            {
                _643 = true;
            }
            if (_643)
            {
                _700 = 1.0;
                break;
            }
            vec3 _647 = _300 - (_296 * _301);
            vec3 _649 = _647 * (surfaceRaise.x / _301);
            float _650 = dot(_649, _399);
            float _652 = dot(_649, _400);
            vec2 _662 = (_259 * (((_410 * _650) - (_409 * _652)) / _414)) + (_260 * (((_408 * _652) - (_409 * _650)) / _414));
            float _668 = min(1.0 - _634, (0.5 * _301) / max(length(_647), 0.00999999977648258209228515625));
            float _670;
            _670 = 0.0;
            SPIRV_CROSS_LOOP
            for (int _673 = 1; _673 <= _636; )
            {
                float _680 = (_668 * float(_673)) / float(_636);
                float _681 = _634 + _680;
                _670 = max(_670, clamp((textureLod(texture1, ((_633 + (_662 * _680)) - ((_483 * _681) * _681)) / vec2(surfaceDetail.y), _500).w - _681) * 3.0, 0.0, 1.0));
                _673++;
                continue;
            }
            _700 = 1.0 - _670;
            break;
        } while(false);
        float _712 = min(((0.5 * (_634 + _605)) * _403) / (_311 * _297), 0.89999997615814208984375);
        float _713 = 0.5 * _712;
        _727 = mix(_395, _700 * mix(surfaceRaise.y, 1.10000002384185791015625, _634), _316);
        _728 = pass_TEXCOORD7 * _713;
        _729 = mix(_392, _634, _316);
        _730 = gl_FragCoord.z + (((_713 / (1.0 - _712)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _731 = _633 - ((_483 * _605) * _605);
        break;
    } while(false);
    vec2 _786;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _786 = _731;
            break;
        }
        vec2 _739 = floor(_731);
        vec4 _745 = vec4(_739, _739 + vec2(1.0));
        uvec4 _751 = uvec4(_745 - (floor(_745 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _756 = (_751.xzxz * uvec4(2654435761u)) + (_751.yyww * uvec4(2246822519u));
        uvec4 _759 = (_756 ^ (_756 >> uvec4(15u))) * uvec4(739982445u);
        uint _775 = (2u * ((((_759.x >> 31u) + ((_759.y >> 31u) << 1u)) + ((_759.z >> 31u) << 2u)) + ((_759.w >> 31u) << 3u))) & 31u;
        _786 = ((vec2(float((825968358u >> _775) & 3u), float((259139418u >> _775) & 3u)) + _731) - _739) * 0.25;
        break;
    } while(false);
    vec4 _790 = textureLod(texture0, _786, _293);
    vec3 _795 = textureLod(texture0, _786, 20.0).xyz;
    vec4 _815 = (vec4(max(_795 + ((_790.xyz - _795) * (1.0 + clamp((_277 - 1.5) * 0.25, 0.0, 1.0))), _795 * 0.300000011920928955078125), _790.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _816 = _815.xyz;
    vec3 _821 = _816 * ((_816 * ((_816 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _826 = normalize(pass_TEXCOORD6);
    float _828 = clamp(5.0 - _277, 0.0, 1.0);
    float _841;
    if ((surfaceMaps & 1) != 0)
    {
        _841 = surfaceNumbers.x * textureLod(texture1, _786, _293).x;
    }
    else
    {
        _841 = surfaceNumbers.x;
    }
    bool _847;
    if ((surfaceMaps & 4) != 0)
    {
        _847 = _828 > 0.0;
    }
    else
    {
        _847 = false;
    }
    float _857;
    if (_847)
    {
        _857 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _786, _293).x, _828);
    }
    else
    {
        _857 = surfaceNumbers.y;
    }
    float _867;
    if ((surfaceMaps & 8) != 0)
    {
        _867 = textureLod(texture4, _786, _293).x;
    }
    else
    {
        _867 = 1.0;
    }
    float _871 = _867 * mix(surfaceRaise.y, 1.0, _729);
    bool _877;
    if ((surfaceMaps & 2) != 0)
    {
        _877 = _828 > 0.0;
    }
    else
    {
        _877 = false;
    }
    vec3 _922;
    if (_877)
    {
        float _882 = surfaceNumbers.z * _828;
        vec3 _891 = ((textureLod(texture2, _786, _293).xyz * 2.0) - vec3(1.0)) * vec3(_882, _882, 1.0);
        vec3 _892 = dFdx(pass_TEXCOORD0);
        vec3 _894 = cross(dFdy(pass_TEXCOORD0), _296);
        vec3 _895 = cross(_296, _892);
        vec3 _898 = (_894 * _263) + (_895 * _267);
        vec3 _901 = (_894 * _266) + (_895 * _264);
        float _910 = inversesqrt(max(max(dot(_898, _898), dot(_901, _901)), 9.9999996826552253889678874634872e-21)) * ((dot(_892, _894) < 0.0) ? (-1.0) : 1.0);
        _922 = normalize((((_898 * _910) * _891.x) - ((_901 * _910) * _891.y)) + (_296 * _891.z));
    }
    else
    {
        _922 = _296;
    }
    float _923 = clamp(_857, 0.07999999821186065673828125, 1.0);
    vec3 _924 = dFdx(_922);
    vec3 _925 = dFdy(_922);
    float _930 = _923 * _923;
    float _936 = sqrt(sqrt(clamp((_930 * _930) + min(0.25 * (dot(_924, _924) + dot(_925, _925)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _938 = _821 * (1.0 - _841);
    vec3 _945 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _821, vec3(_841));
    float _948 = _936 * _936;
    float _949 = max(_948, 0.02999999932944774627685546875);
    vec3 _950 = _922 * _922;
    float _956 = _950.x;
    float _963 = _950.y;
    float _971 = _950.z;
    vec3 _974 = (((ambientCube[int(_922.x < 0.0)] * _956) + (ambientCube[(_922.y < 0.0) ? 3 : 2] * _963)) + (ambientCube[(_922.z < 0.0) ? 5 : 4] * _971)).xyz;
    float _1022;
    vec3 _1023;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _983 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _988 = _296 * _296;
        vec3 _1016 = ((_983 * _983) * bakedRange) * clamp(_974 / max((((ambientCube[int(_296.x < 0.0)] * _988.x) + (ambientCube[(_296.y < 0.0) ? 3 : 2] * _988.y)) + (ambientCube[(_296.z < 0.0) ? 5 : 4] * _988.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1022 = clamp(dot(_1016, vec3(0.333000004291534423828125)) / max(dot(_974, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1023 = _1016;
    }
    else
    {
        _1022 = 1.0;
        _1023 = _974;
    }
    vec3 _1029 = reflect(-_826, _922);
    vec4 _1031 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _936) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1032 = _1031.x;
    vec2 _1042 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1032 * _1032, exp2((-9.27999973297119140625) * max(dot(_922, _826), 0.001000000047497451305389404296875))) * _1032) + _1031.y)) + _1031.zw;
    vec3 _1101;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1060 = _1029 * _1029;
            _1101 = (((ambientCube[int(_1029.x < 0.0)] * _1060.x) + (ambientCube[(_1029.y < 0.0) ? 3 : 2] * _1060.y)) + (ambientCube[(_1029.z < 0.0) ? 5 : 4] * _1060.z)).xyz;
            break;
        }
        float _1089 = _1029.y;
        _1101 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1089, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _948, 0.0199999995529651641845703125 + _948, _1089)));
        break;
    } while(false);
    vec3 _1105 = (((_1023 * (1.0 + surfaceMoreSky)) * _938) + ((_1101 * _1022) * ((_945 * _1042.x) + vec3(_1042.y * clamp(50.0 * _945.y, 0.0, 1.0))))) * _871;
    vec3 _1137;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1111 = -_922;
        _1137 = _1105 + ((((((ambientCube[int(_1111.x < 0.0)] * _956) + (ambientCube[(_1111.y < 0.0) ? 3 : 2] * _963)) + (ambientCube[(_1111.z < 0.0) ? 5 : 4] * _971)).xyz * surfaceGlow.w) * _938) * _871);
    }
    else
    {
        _1137 = _1105;
    }
    vec3 _1467;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1383;
        do
        {
            vec3 _1152 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1153 = dFdx(_1152);
            vec3 _1154 = dFdy(_1152);
            vec3 _1155 = _1152 + _728;
            if (shadowsEnabled == 0)
            {
                _1383 = 0.0;
                break;
            }
            if (_301 <= 0.0)
            {
                _1383 = 1.0;
                break;
            }
            float _1164 = _1155.z;
            if (_1164 > 1.0)
            {
                _1383 = 0.0;
                break;
            }
            float _1171 = 1.0 - (32.0 * shadowTexel);
            vec2 _1175 = _1155.xy - vec2(0.5);
            vec2 _1180 = abs((_1175 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1184 = max(_1180.x, _1180.y) * 2.0;
            bool _1191;
            if (_1184 >= _1171)
            {
                _1191 = shadowCount > 1;
            }
            else
            {
                _1191 = false;
            }
            int _1192 = int(_1191);
            bool _1193 = false;
            bool _1194 = true;
            float _1210;
            if (!_1191)
            {
                _1210 = _1184;
            }
            else
            {
                vec2 _1205 = abs((_1175 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1210 = max(_1205.x, _1205.y) * 2.0;
            }
            if (_1210 >= _1171)
            {
                _1383 = 0.0;
                break;
            }
            float _1219 = _1153.x;
            float _1220 = _1154.y;
            float _1222 = _1153.y;
            float _1223 = _1154.x;
            float _1226 = _1153.z;
            float _1228 = _1154.z;
            vec3 _1258 = vec3(_1153.xy * shadowAreas[_1192].x, _1226);
            vec3 _1263 = vec3(_1154.xy * shadowAreas[_1192].x, _1228);
            int _1266 = 0;
            int _1267 = 0;
            float _1273 = shadowTexel * 0.75;
            float _1274 = _1164 - ((shadowTexelDepth / shadowAreas[_1192].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_301 * _301, 1.0)) / _301, ((length(vec2((_1226 * _1220) - (_1222 * _1228), (_1219 * _1228) - (_1226 * _1223))) / max(abs((_1219 * _1220) - (_1222 * _1223)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1280 = abs(_1258.xy) + abs(_1263.xy);
            float _1284 = max(max(_1280.x, _1280.y), 1.0000000116860974230803549289703e-07);
            float _1287 = min(1.0, (10.0 * shadowTexel) / _1284);
            float _1288 = 0.560000002384185791015625 * _1287;
            vec3 _1289 = _1258 * _1288;
            float _1290 = 0.189999997615814208984375 * _1287;
            vec3 _1291 = _1258 * _1290;
            vec3 _1292 = _1263 * _1288;
            vec3 _1293 = _1263 * _1290;
            float _1295 = shadowTexel * (-0.75);
            vec3 _1297 = (_1291 + _1292) + vec3(_1295, _1295, 0.0);
            vec2 _1301 = vec2(float(_1192 - 2 * (_1192 / 2)), 0.0) + vec3(((_1175 * shadowAreas[_1192].x) + vec2(0.5)) + shadowAreas[_1192].yz, _1274).xy;
            vec3 _1314 = (_1289 - _1293) + vec3(_1273, _1295, 0.0);
            vec3 _1328 = (_1293 - _1289) + vec3(_1295, _1273, 0.0);
            vec3 _1342 = (vec3(_1273, _1273, 0.0) - _1291) - _1292;
            float _1355 = 2.5 * shadowTexel;
            float _1366 = clamp(((((((textureLod(shadowMap, vec3((_1301 + _1297.xy) * shadowSpace, _1274 + min(_1297.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1301 + _1314.xy) * shadowSpace, _1274 + min(_1314.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1301 + _1328.xy) * shadowSpace, _1274 + min(_1328.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1301 + _1342.xy) * shadowSpace, _1274 + min(_1342.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1355 / clamp(1.5 * _1284, shadowTexel * 0.3125, _1355), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1367 = 2;
            int _1368 = 1;
            float _1382;
            if ((_1191 ? 2 : 1) < shadowCount)
            {
                _1382 = 1.0 - _1366;
            }
            else
            {
                _1382 = (1.0 - _1366) * clamp((_1171 - _1210) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1383 = _1382;
            break;
        } while(false);
        float _1386 = dot(_922, _300);
        vec3 _1389 = normalize(_300 + _826);
        vec3 _1390 = cross(_922, _1389);
        float _1392 = clamp(dot(_300, _1389), 0.0, 1.0);
        float _1395 = clamp(dot(_922, _1389), 0.0, 1.0) * _949;
        float _1399 = _949 / (dot(_1390, _1390) + (_1395 * _1395));
        float _1463;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1463 = 1.0;
                break;
            }
            vec2 _1440 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1442 = abs(_1440 - vec2(0.5));
            _1463 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1440, 0.0).x, clamp((0.5 - max(_1442.x, _1442.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1467 = _1137 + ((((sunColor * clamp(_1386, 0.0, 1.0)) * (_938 + (_945 * min((_1399 * _1399) / (max(_1392 * _1392, 0.100000001490116119384765625) * ((_949 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _938) * (surfaceGlow.w * clamp(-_1386, 0.0, 1.0)))) * (((1.0 - _1383) * _727) * _1463));
    }
    else
    {
        _1467 = _1137;
    }
    vec3 _1469;
    _1469 = _1467;
    vec3 _1470;
    int _1472 = 0;
    for (;;)
    {
        bool _1482;
        if (_1472 < 32)
        {
            _1482 = _1472 < lightCount;
        }
        else
        {
            _1482 = false;
        }
        if (_1482)
        {
            vec3 _1487 = lightPlace[_1472].xyz - pass_TEXCOORD0;
            float _1488 = dot(_1487, _1487);
            float _1491 = lightPlace[_1472].w * lightPlace[_1472].w;
            if (_1488 < _1491)
            {
                int _1503 = int(lightColor[_1472].w) & 3;
                vec3 _1516;
                if (_1503 >= 2)
                {
                    _1516 = _1487 + (lightSide[_1472].xyz * clamp((-dot(_1487, lightSide[_1472].xyz)) / max(dot(lightSide[_1472].xyz, lightSide[_1472].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1516 = _1487;
                }
                float _1517 = dot(_1516, _1516);
                vec3 _1520 = _1516 * inversesqrt(max(_1517, 9.9999999747524270787835121154785e-07));
                float _1521 = _1488 / _1491;
                float _1524 = clamp(1.0 - (_1521 * _1521), 0.0, 1.0);
                float _1530 = (_1524 * _1524) / max(_1517, max(lightAim[_1472].w * lightAim[_1472].w, 0.00999999977648258209228515625));
                float _1554;
                if (_1503 == 1)
                {
                    float _1542 = clamp((dot(-_1520, lightAim[_1472].xyz) - lightSide[_1472].x) * lightSide[_1472].y, 0.0, 1.0);
                    _1554 = _1530 * (_1542 * _1542);
                }
                else
                {
                    float _1553;
                    if (_1503 == 2)
                    {
                        _1553 = _1530 * clamp(-dot(_1520, lightAim[_1472].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1553 = _1530;
                    }
                    _1554 = _1553;
                }
                bvec3 _1563 = bvec3((int(lightColor[_1472].w) & 64) != 0);
                vec3 _1568 = normalize(_1520 + _826);
                vec3 _1569 = cross(_922, _1568);
                float _1571 = clamp(dot(_1520, _1568), 0.0, 1.0);
                float _1574 = clamp(dot(_922, _1568), 0.0, 1.0) * _949;
                float _1578 = _949 / (dot(_1569, _1569) + (_1574 * _1574));
                _1470 = _1469 + ((min(lightColor[_1472].xyz * _1554, vec3(1000.0)) * clamp(dot(_922, _1520), 0.0, 1.0)) * (vec3(_1563.x ? vec3(0.0).x : _938.x, _1563.y ? vec3(0.0).y : _938.y, _1563.z ? vec3(0.0).z : _938.z) + (_945 * min((_1578 * _1578) / (max(_1571 * _1571, 0.100000001490116119384765625) * ((_949 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1470 = _1469;
            }
            _1469 = _1470;
            _1472++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1610;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1603 = textureLod(texture5, _786, _293).xyz;
        _1610 = surfaceGlow.xyz * (_1603 * ((_1603 * ((_1603 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1610 = surfaceGlow.xyz;
    }
    vec3 _1614 = (_1469 + _1610) * exposure;
    vec3 _1689;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1689 = _1614;
            break;
        }
        vec3 _1624 = pass_TEXCOORD0 - viewPos;
        float _1626 = max(length(_1624), 0.001000000047497451305389404296875);
        float _1628 = dot(_1624, _299) / _1626;
        float _1631 = airAhead * airAhead;
        float _1637 = inversesqrt(max((1.0 + _1631) - ((2.0 * airAhead) * _1628), 9.9999997473787516355514526367188e-05));
        float _1666 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1669 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1670 = _1669 - _1666;
        float _1684;
        if (abs(_1670) > 0.001000000047497451305389404296875)
        {
            _1684 = (exp(-_1666) - exp(-_1669)) / _1670;
        }
        else
        {
            _1684 = exp(-_1666);
        }
        _1689 = mix(((airEven * (1.0 + (_1628 * _1628))) + (airForward * ((((1.0 - _1631) * _1637) * _1637) * _1637))) + airAround, _1614, exp((-airHides) * (_1626 * _1684)));
        break;
    } while(false);
    vec3 _1727;
    if (isUnbounded != 0)
    {
        _1727 = _1689;
    }
    else
    {
        vec3 _1726;
        do
        {
            float _1702 = max(_1689.x, max(_1689.y, _1689.z));
            if (_1702 < 0.7599999904632568359375)
            {
                _1726 = _1689;
                break;
            }
            float _1708 = 1.0 - (0.0576000027358531951904296875 / (_1702 + (-0.519999980926513671875)));
            _1726 = mix(mix(vec3(_1708), (_1689 * _1708) / vec3(_1702), vec3(1.0 / ((0.1500000059604644775390625 * (_1702 - _1708)) + 1.0))), mix(_1689, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1689, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1689)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1727 = _1726;
    }
    vec3 _1799;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1799 = _1727;
            break;
        }
        vec3 _1735 = pass_TEXCOORD0 - viewPos;
        float _1740 = sqrt(dot(_1735, _1735) * dot(_299.xz, _299.xz));
        float _1749;
        if (_1740 > 9.9999997473787516355514526367188e-05)
        {
            _1749 = clamp(dot(_1735.xz, _299.xz) / _1740, 0.0, 1.0);
        }
        else
        {
            _1749 = 0.0;
        }
        float _1776 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1779 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1780 = _1779 - _1776;
        float _1794;
        if (abs(_1780) > 0.001000000047497451305389404296875)
        {
            _1794 = (exp(-_1776) - exp(-_1779)) / _1780;
        }
        else
        {
            _1794 = exp(-_1776);
        }
        _1799 = mix(mix(fogColor, fogSunColor, vec3(_1749)) + (fogGlow * pow(clamp(dot(normalize(_1735), _299), 0.0, 1.0), 12.0)), _1727, vec3(exp(((-fogThickness) * length(_1735)) * _1794)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1799, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _815.w);
    gl_FragDepth = _730;
}
