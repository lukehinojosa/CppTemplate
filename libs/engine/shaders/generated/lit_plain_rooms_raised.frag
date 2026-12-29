// Made from lit_plain_rooms_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. 35a172bb78174aae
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

vec3 _252;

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
    vec3 _307;
    vec3 _310;
    vec3 _311;
    float _312;
    vec2 _270 = dFdx(pass_TEXCOORD1);
    vec2 _271 = dFdy(pass_TEXCOORD1);
    float _274 = _270.x;
    float _275 = _271.y;
    float _277 = _270.y;
    float _278 = _271.x;
    float _283 = max(sqrt(abs((_274 * _275) - (_277 * _278))), 9.9999999392252902907785028219223e-09);
    float _288 = max(log2(_283 * surfaceRaise.w), 0.0);
    vec2 _295 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_283 * 1.5)))));
    float _300 = fract(52.98291778564453125 * fract(dot(_295 - vec2(4096.0) * trunc(_295 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _304 = floor(max(_288 - 0.5, 0.0) + _300);
    float _738;
    vec3 _739;
    float _740;
    float _741;
    vec2 _742;
    do
    {
        _307 = normalize(pass_TEXCOORD3);
        float _308 = length(pass_TEXCOORD6);
        _310 = sunDirection;
        _311 = normalize(_310);
        _312 = dot(_311, _307);
        float _318 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _308);
        vec3 _320 = pass_TEXCOORD6 / vec3(_308);
        float _321 = dot(_320, _307);
        float _322 = max(_321, 0.119999997317790985107421875);
        float _327 = _318 * mix(1.0, 0.4000000059604644775390625, smoothstep(3.0, 12.0, _308 / sqrt(_322)));
        float _398;
        SPIRV_CROSS_BRANCH
        if (_327 < 1.0)
        {
            vec2 _387;
            do
            {
                if (surfaceDetail.y <= 1.0)
                {
                    _387 = pass_TEXCOORD1;
                    break;
                }
                vec2 _340 = floor(pass_TEXCOORD1);
                vec4 _346 = vec4(_340, _340 + vec2(1.0));
                uvec4 _352 = uvec4(_346 - (floor(_346 / vec4(surfaceDetail.y)) * surfaceDetail.y));
                uvec4 _357 = (_352.xzxz * uvec4(2654435761u)) + (_352.yyww * uvec4(2246822519u));
                uvec4 _360 = (_357 ^ (_357 >> uvec4(15u))) * uvec4(739982445u);
                uint _376 = (2u * ((((_360.x >> 31u) + ((_360.y >> 31u) << 1u)) + ((_360.z >> 31u) << 2u)) + ((_360.w >> 31u) << 3u))) & 31u;
                _387 = ((vec2(float((825968358u >> _376) & 3u), float((259139418u >> _376) & 3u)) + pass_TEXCOORD1) - _340) * 0.25;
                break;
            } while(false);
            _398 = textureLod(texture2, _387, _304).w / max(textureLod(texture2, pass_TEXCOORD1, 20.0).w, 0.0500000007450580596923828125);
        }
        else
        {
            _398 = 1.0;
        }
        float _402 = clamp(1.0 + (1.5 * (_398 - 1.0)), 0.300000011920928955078125, 1.7000000476837158203125);
        float _403 = 1.39999997615814208984375 * _402;
        float _406 = (1.39999997615814208984375 * mix(0.75, 1.10000002384185791015625, clamp(_312, 0.0, 1.0))) * _402;
        if (_318 <= 0.0)
        {
            _738 = _406;
            _739 = vec3(0.0);
            _740 = _403;
            _741 = gl_FragCoord.z;
            _742 = pass_TEXCOORD1;
            break;
        }
        vec3 _410 = dFdx(pass_TEXCOORD0);
        vec3 _411 = dFdy(pass_TEXCOORD0);
        float _414 = surfaceRaise.x * _318;
        vec3 _418 = (_320 - (_307 * _321)) * (_414 / _322);
        float _419 = dot(_410, _410);
        float _420 = dot(_410, _411);
        float _421 = dot(_411, _411);
        float _425 = max((_419 * _421) - (_420 * _420), 1.0000000031710768509710513471353e-30);
        float _426 = dot(_418, _410);
        float _428 = dot(_418, _411);
        vec2 _438 = (_270 * (((_421 * _426) - (_420 * _428)) / _425)) + (_271 * (((_419 * _428) - (_420 * _426)) / _425));
        vec2 _445 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _450 = dot(_445, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _455 = dot(vec2(-_445.y, _445.x), pass_TEXCOORD0.xz);
        vec3 _477 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _450) + (0.100000001490116119384765625 * _455))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _450) - (0.23000000417232513427734375 * _455)) + 1.7000000476837158203125)))));
        vec3 _480 = _477 - (_307 * dot(_477, _307));
        float _481 = dot(_480, _410);
        float _483 = dot(_480, _411);
        vec2 _494 = ((_270 * (((_421 * _481) - (_420 * _483)) / _425)) + (_271 * (((_419 * _483) - (_420 * _481)) / _425))) * _318;
        float _511 = floor(max((0.5 * (max(log2(max(min(length(_270), length(_271)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _288)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _300);
        int _518 = int(max(surfaceBend.w * clamp(2.0 / _308, 0.0, 1.0), 3.0));
        float _523 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _307)) / max(_414, 9.9999997473787516355514526367188e-06), 1.0);
        float _524 = length(_438);
        float _530 = 24.0 / max((_524 + (2.0 * length(_494))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _534 = ((_524 * surfaceDetail.w) / exp2(_511)) * 1.39999997615814208984375;
        float _539 = 0.5 * float((_518 - 1) * (_518 + 2));
        float _544;
        _544 = _523;
        float _542;
        float _546;
        int _548;
        float _550;
        float _607;
        float _608;
        float _609;
        float _541 = _539;
        float _545 = _523;
        int _547 = 0;
        float _549 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_547 < _518)
            {
                vec4 _566 = textureLod(texture1, ((pass_TEXCOORD1 + (_438 * _545)) - ((_494 * _545) * _545)) / vec2(surfaceDetail.y), _511);
                _550 = clamp(sqrt((_544 - _545) * _534) - 1.0, 0.0, 1.0);
                if ((_566.w + ((_566.w * (1.0 - _566.w)) * _550)) >= _545)
                {
                    _607 = _550;
                    _608 = _566.w;
                    _609 = _545;
                    break;
                }
                vec3 _584 = min(max(vec3(_545) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _566.xyz * _530);
                _548 = _547 + 1;
                float _603;
                if (_548 < _518)
                {
                    _603 = max(_545 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_547 + 2) * (0.5 + _300)) / _541, 1.0);
                }
                else
                {
                    _603 = _545;
                }
                _546 = _545 - max(max(_584.x, max(_584.y, _584.z)), _603);
                _542 = _541 - float(_547 + 2);
                _541 = _542;
                _544 = _545;
                _545 = _546;
                _547 = _548;
                _549 = _550;
                continue;
            }
            else
            {
                _607 = _549;
                _608 = 0.0;
                _609 = 0.0;
                break;
            }
        }
        float _614;
        float _616;
        _614 = _608;
        _616 = _609;
        float _611 = _544;
        int _618 = 0;
        SPIRV_CROSS_LOOP
        for (; _618 < 2; )
        {
            float _622 = _611 + _616;
            float _623 = 0.5 * _622;
            vec4 _636 = textureLod(texture1, ((pass_TEXCOORD1 + (_438 * _623)) - ((_494 * _623) * _623)) / vec2(surfaceDetail.y), _511);
            float _637 = _636.w;
            bool _642 = (_637 + ((_637 * (1.0 - _637)) * _607)) >= _623;
            _611 = _642 ? _611 : _623;
            _614 = _642 ? _637 : _614;
            _616 = _642 ? _623 : _616;
            _618++;
            continue;
        }
        vec2 _644 = pass_TEXCOORD1 + (_438 * _616);
        float _645 = min(_614, _616);
        int _647 = max((_518 / 5), 1);
        float _711;
        do
        {
            bool _654;
            if (_312 > 0.0199999995529651641845703125)
            {
                _654 = _645 > 0.980000019073486328125;
            }
            else
            {
                _654 = true;
            }
            if (_654)
            {
                _711 = 1.0;
                break;
            }
            vec3 _658 = _311 - (_307 * _312);
            vec3 _660 = _658 * (surfaceRaise.x / _312);
            float _661 = dot(_660, _410);
            float _663 = dot(_660, _411);
            vec2 _673 = (_270 * (((_421 * _661) - (_420 * _663)) / _425)) + (_271 * (((_419 * _663) - (_420 * _661)) / _425));
            float _679 = min(1.0 - _645, (0.5 * _312) / max(length(_658), 0.00999999977648258209228515625));
            float _681;
            _681 = 0.0;
            SPIRV_CROSS_LOOP
            for (int _684 = 1; _684 <= _647; )
            {
                float _691 = (_679 * float(_684)) / float(_647);
                float _692 = _645 + _691;
                _681 = max(_681, clamp((textureLod(texture1, ((_644 + (_673 * _691)) - ((_494 * _692) * _692)) / vec2(surfaceDetail.y), _511).w - _692) * 3.0, 0.0, 1.0));
                _684++;
                continue;
            }
            _711 = 1.0 - _681;
            break;
        } while(false);
        float _723 = min(((0.5 * (_645 + _616)) * _414) / (_322 * _308), 0.89999997615814208984375);
        float _724 = 0.5 * _723;
        _738 = mix(_406, _711 * mix(surfaceRaise.y, 1.10000002384185791015625, _645), _327);
        _739 = pass_TEXCOORD7 * _724;
        _740 = mix(_403, _645, _327);
        _741 = gl_FragCoord.z + (((_724 / (1.0 - _723)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _742 = _644 - ((_494 * _616) * _616);
        break;
    } while(false);
    vec2 _797;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _797 = _742;
            break;
        }
        vec2 _750 = floor(_742);
        vec4 _756 = vec4(_750, _750 + vec2(1.0));
        uvec4 _762 = uvec4(_756 - (floor(_756 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _767 = (_762.xzxz * uvec4(2654435761u)) + (_762.yyww * uvec4(2246822519u));
        uvec4 _770 = (_767 ^ (_767 >> uvec4(15u))) * uvec4(739982445u);
        uint _786 = (2u * ((((_770.x >> 31u) + ((_770.y >> 31u) << 1u)) + ((_770.z >> 31u) << 2u)) + ((_770.w >> 31u) << 3u))) & 31u;
        _797 = ((vec2(float((825968358u >> _786) & 3u), float((259139418u >> _786) & 3u)) + _742) - _750) * 0.25;
        break;
    } while(false);
    vec4 _801 = textureLod(texture0, _797, _304);
    vec3 _806 = textureLod(texture0, _797, 20.0).xyz;
    vec4 _826 = (vec4(max(_806 + ((_801.xyz - _806) * (1.0 + clamp((_288 - 1.5) * 0.25, 0.0, 1.0))), _806 * 0.300000011920928955078125), _801.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _827 = _826.xyz;
    vec3 _832 = _827 * ((_827 * ((_827 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _837 = normalize(pass_TEXCOORD6);
    float _839 = clamp(5.0 - _288, 0.0, 1.0);
    float _852;
    if ((surfaceMaps & 1) != 0)
    {
        _852 = surfaceNumbers.x * textureLod(texture1, _797, _304).x;
    }
    else
    {
        _852 = surfaceNumbers.x;
    }
    bool _858;
    if ((surfaceMaps & 4) != 0)
    {
        _858 = _839 > 0.0;
    }
    else
    {
        _858 = false;
    }
    float _868;
    if (_858)
    {
        _868 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _797, _304).x, _839);
    }
    else
    {
        _868 = surfaceNumbers.y;
    }
    float _878;
    if ((surfaceMaps & 8) != 0)
    {
        _878 = textureLod(texture4, _797, _304).x;
    }
    else
    {
        _878 = 1.0;
    }
    float _882 = _878 * mix(surfaceRaise.y, 1.0, _740);
    bool _888;
    if ((surfaceMaps & 2) != 0)
    {
        _888 = _839 > 0.0;
    }
    else
    {
        _888 = false;
    }
    vec3 _933;
    if (_888)
    {
        float _893 = surfaceNumbers.z * _839;
        vec3 _902 = ((textureLod(texture2, _797, _304).xyz * 2.0) - vec3(1.0)) * vec3(_893, _893, 1.0);
        vec3 _903 = dFdx(pass_TEXCOORD0);
        vec3 _905 = cross(dFdy(pass_TEXCOORD0), _307);
        vec3 _906 = cross(_307, _903);
        vec3 _909 = (_905 * _274) + (_906 * _278);
        vec3 _912 = (_905 * _277) + (_906 * _275);
        float _921 = inversesqrt(max(max(dot(_909, _909), dot(_912, _912)), 9.9999996826552253889678874634872e-21)) * ((dot(_903, _905) < 0.0) ? (-1.0) : 1.0);
        _933 = normalize((((_909 * _921) * _902.x) - ((_912 * _921) * _902.y)) + (_307 * _902.z));
    }
    else
    {
        _933 = _307;
    }
    float _934 = clamp(_868, 0.07999999821186065673828125, 1.0);
    vec3 _935 = dFdx(_933);
    vec3 _936 = dFdy(_933);
    float _941 = _934 * _934;
    float _947 = sqrt(sqrt(clamp((_941 * _941) + min(0.25 * (dot(_935, _935) + dot(_936, _936)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _949 = _832 * (1.0 - _852);
    vec3 _956 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _832, vec3(_852));
    float _959 = _947 * _947;
    float _960 = max(_959, 0.02999999932944774627685546875);
    vec3 _961 = _933 * _933;
    float _967 = _961.x;
    float _974 = _961.y;
    float _982 = _961.z;
    vec3 _985 = (((ambientCube[int(_933.x < 0.0)] * _967) + (ambientCube[(_933.y < 0.0) ? 3 : 2] * _974)) + (ambientCube[(_933.z < 0.0) ? 5 : 4] * _982)).xyz;
    float _1033;
    vec3 _1034;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _994 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _999 = _307 * _307;
        vec3 _1027 = ((_994 * _994) * bakedRange) * clamp(_985 / max((((ambientCube[int(_307.x < 0.0)] * _999.x) + (ambientCube[(_307.y < 0.0) ? 3 : 2] * _999.y)) + (ambientCube[(_307.z < 0.0) ? 5 : 4] * _999.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1033 = clamp(dot(_1027, vec3(0.333000004291534423828125)) / max(dot(_985, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1034 = _1027;
    }
    else
    {
        _1033 = 1.0;
        _1034 = _985;
    }
    vec3 _1040 = reflect(-_837, _933);
    vec4 _1042 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _947) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1043 = _1042.x;
    vec2 _1053 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1043 * _1043, exp2((-9.27999973297119140625) * max(dot(_933, _837), 0.001000000047497451305389404296875))) * _1043) + _1042.y)) + _1042.zw;
    vec3 _1261;
    do
    {
        vec3 _1208;
        bool _1209;
        int _1067 = 0;
        for (;;)
        {
            bool _1078;
            if (_1067 < 4)
            {
                _1078 = _1067 < roomCount;
            }
            else
            {
                _1078 = false;
            }
            if (_1078)
            {
                bool _1094;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1067].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1094 = all(lessThan(pass_TEXCOORD0, roomHigh[_1067].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1094 = false;
                }
                if (_1094)
                {
                    float _1101 = _1040.x;
                    float _1108;
                    if (_1101 < 0.0)
                    {
                        _1108 = min(_1101, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1108 = max(_1101, 9.9999997473787516355514526367188e-06);
                    }
                    float _1109 = _1040.y;
                    float _1116;
                    if (_1109 < 0.0)
                    {
                        _1116 = min(_1109, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1116 = max(_1109, 9.9999997473787516355514526367188e-06);
                    }
                    float _1117 = _1040.z;
                    float _1124;
                    if (_1117 < 0.0)
                    {
                        _1124 = min(_1117, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1124 = max(_1117, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1125 = vec3(_1108, _1116, _1124);
                    vec3 _1133 = max((roomLow[_1067].xyz - pass_TEXCOORD0) / _1125, (roomHigh[_1067].xyz - pass_TEXCOORD0) / _1125);
                    vec3 _1146 = normalize((pass_TEXCOORD0 + (_1125 * max(min(_1133.x, min(_1133.y, _1133.z)), 0.0))) - roomPlace[_1067].xyz);
                    float _1150 = exp2(-floor((clamp((_947 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1156 = reflectionSize * _1150;
                    vec3 _1166 = _1146 / vec3((abs(_1146.x) + abs(_1146.y)) + abs(_1146.z));
                    vec2 _1184;
                    if (_1166.y >= 0.0)
                    {
                        _1184 = _1166.xz;
                    }
                    else
                    {
                        _1184 = (vec2(1.0) - abs(_1166.zx)) * vec2((_1166.x < 0.0) ? (-1.0) : 1.0, (_1166.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1208 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1150), float(_1067)) + ((((((_1184 * 0.5) + vec2(0.5)) * (_1156 - 2.0)) + vec2(1.0)) / vec2(_1156)) * _1150)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1033, clamp(_947 * 2.0, 0.0, 1.0));
                    _1209 = true;
                    break;
                }
                _1067++;
                continue;
            }
            else
            {
                _1208 = _252;
                _1209 = false;
                break;
            }
        }
        if (_1209)
        {
            _1261 = _1208;
            break;
        }
        vec3 _1259;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1218 = _1040 * _1040;
                _1259 = (((ambientCube[int(_1040.x < 0.0)] * _1218.x) + (ambientCube[(_1040.y < 0.0) ? 3 : 2] * _1218.y)) + (ambientCube[(_1040.z < 0.0) ? 5 : 4] * _1218.z)).xyz;
                break;
            }
            float _1247 = _1040.y;
            _1259 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1247, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _959, 0.0199999995529651641845703125 + _959, _1247)));
            break;
        } while(false);
        _1261 = _1259 * _1033;
        break;
    } while(false);
    vec3 _1264 = (((_1034 * (1.0 + surfaceMoreSky)) * _949) + (_1261 * ((_956 * _1053.x) + vec3(_1053.y * clamp(50.0 * _956.y, 0.0, 1.0))))) * _882;
    vec3 _1296;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1270 = -_933;
        _1296 = _1264 + ((((((ambientCube[int(_1270.x < 0.0)] * _967) + (ambientCube[(_1270.y < 0.0) ? 3 : 2] * _974)) + (ambientCube[(_1270.z < 0.0) ? 5 : 4] * _982)).xyz * surfaceGlow.w) * _949) * _882);
    }
    else
    {
        _1296 = _1264;
    }
    vec3 _1626;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1542;
        do
        {
            vec3 _1311 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1312 = dFdx(_1311);
            vec3 _1313 = dFdy(_1311);
            vec3 _1314 = _1311 + _739;
            if (shadowsEnabled == 0)
            {
                _1542 = 0.0;
                break;
            }
            if (_312 <= 0.0)
            {
                _1542 = 1.0;
                break;
            }
            float _1323 = _1314.z;
            if (_1323 > 1.0)
            {
                _1542 = 0.0;
                break;
            }
            float _1330 = 1.0 - (32.0 * shadowTexel);
            vec2 _1334 = _1314.xy - vec2(0.5);
            vec2 _1339 = abs((_1334 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1343 = max(_1339.x, _1339.y) * 2.0;
            bool _1350;
            if (_1343 >= _1330)
            {
                _1350 = shadowCount > 1;
            }
            else
            {
                _1350 = false;
            }
            int _1351 = int(_1350);
            bool _1352 = false;
            bool _1353 = true;
            float _1369;
            if (!_1350)
            {
                _1369 = _1343;
            }
            else
            {
                vec2 _1364 = abs((_1334 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1369 = max(_1364.x, _1364.y) * 2.0;
            }
            if (_1369 >= _1330)
            {
                _1542 = 0.0;
                break;
            }
            float _1378 = _1312.x;
            float _1379 = _1313.y;
            float _1381 = _1312.y;
            float _1382 = _1313.x;
            float _1385 = _1312.z;
            float _1387 = _1313.z;
            vec3 _1417 = vec3(_1312.xy * shadowAreas[_1351].x, _1385);
            vec3 _1422 = vec3(_1313.xy * shadowAreas[_1351].x, _1387);
            int _1425 = 0;
            int _1426 = 0;
            float _1432 = shadowTexel * 0.75;
            float _1433 = _1323 - ((shadowTexelDepth / shadowAreas[_1351].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_312 * _312, 1.0)) / _312, ((length(vec2((_1385 * _1379) - (_1381 * _1387), (_1378 * _1387) - (_1385 * _1382))) / max(abs((_1378 * _1379) - (_1381 * _1382)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1439 = abs(_1417.xy) + abs(_1422.xy);
            float _1443 = max(max(_1439.x, _1439.y), 1.0000000116860974230803549289703e-07);
            float _1446 = min(1.0, (10.0 * shadowTexel) / _1443);
            float _1447 = 0.560000002384185791015625 * _1446;
            vec3 _1448 = _1417 * _1447;
            float _1449 = 0.189999997615814208984375 * _1446;
            vec3 _1450 = _1417 * _1449;
            vec3 _1451 = _1422 * _1447;
            vec3 _1452 = _1422 * _1449;
            float _1454 = shadowTexel * (-0.75);
            vec3 _1456 = (_1450 + _1451) + vec3(_1454, _1454, 0.0);
            vec2 _1460 = vec2(float(_1351 - 2 * (_1351 / 2)), 0.0) + vec3(((_1334 * shadowAreas[_1351].x) + vec2(0.5)) + shadowAreas[_1351].yz, _1433).xy;
            vec3 _1473 = (_1448 - _1452) + vec3(_1432, _1454, 0.0);
            vec3 _1487 = (_1452 - _1448) + vec3(_1454, _1432, 0.0);
            vec3 _1501 = (vec3(_1432, _1432, 0.0) - _1450) - _1451;
            float _1514 = 2.5 * shadowTexel;
            float _1525 = clamp(((((((textureLod(shadowMap, vec3((_1460 + _1456.xy) * shadowSpace, _1433 + min(_1456.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1460 + _1473.xy) * shadowSpace, _1433 + min(_1473.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1460 + _1487.xy) * shadowSpace, _1433 + min(_1487.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1460 + _1501.xy) * shadowSpace, _1433 + min(_1501.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1514 / clamp(1.5 * _1443, shadowTexel * 0.3125, _1514), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1526 = 2;
            int _1527 = 1;
            float _1541;
            if ((_1350 ? 2 : 1) < shadowCount)
            {
                _1541 = 1.0 - _1525;
            }
            else
            {
                _1541 = (1.0 - _1525) * clamp((_1330 - _1369) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1542 = _1541;
            break;
        } while(false);
        float _1545 = dot(_933, _311);
        vec3 _1548 = normalize(_311 + _837);
        vec3 _1549 = cross(_933, _1548);
        float _1551 = clamp(dot(_311, _1548), 0.0, 1.0);
        float _1554 = clamp(dot(_933, _1548), 0.0, 1.0) * _960;
        float _1558 = _960 / (dot(_1549, _1549) + (_1554 * _1554));
        float _1622;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1622 = 1.0;
                break;
            }
            vec2 _1599 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1601 = abs(_1599 - vec2(0.5));
            _1622 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1599, 0.0).x, clamp((0.5 - max(_1601.x, _1601.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1626 = _1296 + ((((sunColor * clamp(_1545, 0.0, 1.0)) * (_949 + (_956 * min((_1558 * _1558) / (max(_1551 * _1551, 0.100000001490116119384765625) * ((_960 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _949) * (surfaceGlow.w * clamp(-_1545, 0.0, 1.0)))) * (((1.0 - _1542) * _738) * _1622));
    }
    else
    {
        _1626 = _1296;
    }
    vec3 _1628;
    _1628 = _1626;
    vec3 _1629;
    int _1631 = 0;
    for (;;)
    {
        bool _1641;
        if (_1631 < 32)
        {
            _1641 = _1631 < lightCount;
        }
        else
        {
            _1641 = false;
        }
        if (_1641)
        {
            vec3 _1646 = lightPlace[_1631].xyz - pass_TEXCOORD0;
            float _1647 = dot(_1646, _1646);
            float _1650 = lightPlace[_1631].w * lightPlace[_1631].w;
            if (_1647 < _1650)
            {
                int _1662 = int(lightColor[_1631].w) & 3;
                vec3 _1675;
                if (_1662 >= 2)
                {
                    _1675 = _1646 + (lightSide[_1631].xyz * clamp((-dot(_1646, lightSide[_1631].xyz)) / max(dot(lightSide[_1631].xyz, lightSide[_1631].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1675 = _1646;
                }
                float _1676 = dot(_1675, _1675);
                vec3 _1679 = _1675 * inversesqrt(max(_1676, 9.9999999747524270787835121154785e-07));
                float _1680 = _1647 / _1650;
                float _1683 = clamp(1.0 - (_1680 * _1680), 0.0, 1.0);
                float _1689 = (_1683 * _1683) / max(_1676, max(lightAim[_1631].w * lightAim[_1631].w, 0.00999999977648258209228515625));
                float _1713;
                if (_1662 == 1)
                {
                    float _1701 = clamp((dot(-_1679, lightAim[_1631].xyz) - lightSide[_1631].x) * lightSide[_1631].y, 0.0, 1.0);
                    _1713 = _1689 * (_1701 * _1701);
                }
                else
                {
                    float _1712;
                    if (_1662 == 2)
                    {
                        _1712 = _1689 * clamp(-dot(_1679, lightAim[_1631].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1712 = _1689;
                    }
                    _1713 = _1712;
                }
                bvec3 _1722 = bvec3((int(lightColor[_1631].w) & 64) != 0);
                vec3 _1727 = normalize(_1679 + _837);
                vec3 _1728 = cross(_933, _1727);
                float _1730 = clamp(dot(_1679, _1727), 0.0, 1.0);
                float _1733 = clamp(dot(_933, _1727), 0.0, 1.0) * _960;
                float _1737 = _960 / (dot(_1728, _1728) + (_1733 * _1733));
                _1629 = _1628 + ((min(lightColor[_1631].xyz * _1713, vec3(1000.0)) * clamp(dot(_933, _1679), 0.0, 1.0)) * (vec3(_1722.x ? vec3(0.0).x : _949.x, _1722.y ? vec3(0.0).y : _949.y, _1722.z ? vec3(0.0).z : _949.z) + (_956 * min((_1737 * _1737) / (max(_1730 * _1730, 0.100000001490116119384765625) * ((_960 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1629 = _1628;
            }
            _1628 = _1629;
            _1631++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1769;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1762 = textureLod(texture5, _797, _304).xyz;
        _1769 = surfaceGlow.xyz * (_1762 * ((_1762 * ((_1762 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1769 = surfaceGlow.xyz;
    }
    vec3 _1773 = (_1628 + _1769) * exposure;
    vec3 _1848;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1848 = _1773;
            break;
        }
        vec3 _1783 = pass_TEXCOORD0 - viewPos;
        float _1785 = max(length(_1783), 0.001000000047497451305389404296875);
        float _1787 = dot(_1783, _310) / _1785;
        float _1790 = airAhead * airAhead;
        float _1796 = inversesqrt(max((1.0 + _1790) - ((2.0 * airAhead) * _1787), 9.9999997473787516355514526367188e-05));
        float _1825 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1828 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1829 = _1828 - _1825;
        float _1843;
        if (abs(_1829) > 0.001000000047497451305389404296875)
        {
            _1843 = (exp(-_1825) - exp(-_1828)) / _1829;
        }
        else
        {
            _1843 = exp(-_1825);
        }
        _1848 = mix(((airEven * (1.0 + (_1787 * _1787))) + (airForward * ((((1.0 - _1790) * _1796) * _1796) * _1796))) + airAround, _1773, exp((-airHides) * (_1785 * _1843)));
        break;
    } while(false);
    vec3 _1886;
    if (isUnbounded != 0)
    {
        _1886 = _1848;
    }
    else
    {
        vec3 _1885;
        do
        {
            float _1861 = max(_1848.x, max(_1848.y, _1848.z));
            if (_1861 < 0.7599999904632568359375)
            {
                _1885 = _1848;
                break;
            }
            float _1867 = 1.0 - (0.0576000027358531951904296875 / (_1861 + (-0.519999980926513671875)));
            _1885 = mix(mix(vec3(_1867), (_1848 * _1867) / vec3(_1861), vec3(1.0 / ((0.1500000059604644775390625 * (_1861 - _1867)) + 1.0))), mix(_1848, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1848, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1848)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1886 = _1885;
    }
    vec3 _1958;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1958 = _1886;
            break;
        }
        vec3 _1894 = pass_TEXCOORD0 - viewPos;
        float _1899 = sqrt(dot(_1894, _1894) * dot(_310.xz, _310.xz));
        float _1908;
        if (_1899 > 9.9999997473787516355514526367188e-05)
        {
            _1908 = clamp(dot(_1894.xz, _310.xz) / _1899, 0.0, 1.0);
        }
        else
        {
            _1908 = 0.0;
        }
        float _1935 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1938 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1939 = _1938 - _1935;
        float _1953;
        if (abs(_1939) > 0.001000000047497451305389404296875)
        {
            _1953 = (exp(-_1935) - exp(-_1938)) / _1939;
        }
        else
        {
            _1953 = exp(-_1935);
        }
        _1958 = mix(mix(fogColor, fogSunColor, vec3(_1908)) + (fogGlow * pow(clamp(dot(normalize(_1894), _310), 0.0, 1.0), 12.0)), _1886, vec3(exp(((-fogThickness) * length(_1894)) * _1953)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1958, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _826.w);
    gl_FragDepth = _741;
}
