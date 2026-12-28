// Made from lit_plain_capsules_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. feecf8f3ee3cf4b6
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
    float _1064;
    _1064 = 0.0;
    float _1065;
    int _1067 = 0;
    for (;;)
    {
        bool _1077;
        if (_1067 < 16)
        {
            _1077 = _1067 < capsuleCount;
        }
        else
        {
            _1077 = false;
        }
        if (_1077)
        {
            vec3 _1082 = capsuleBodies[_1067].xyz - pass_TEXCOORD0;
            if (dot(_1082, _1082) > (capsuleBodies[_1067].w * capsuleBodies[_1067].w))
            {
                _1065 = _1064;
                int _1068 = _1067 + 1;
                _1064 = _1065;
                _1067 = _1068;
                continue;
            }
            int _1092 = int(capsuleParts[_1067].x);
            int _1095 = int(capsuleParts[_1067].y);
            float _1097;
            _1097 = _1064;
            float _1098;
            int _1100 = _1092;
            for (;;)
            {
                bool _1109;
                if (_1100 < (_1092 + _1095))
                {
                    _1109 = _1100 < 96;
                }
                else
                {
                    _1109 = false;
                }
                if (_1109)
                {
                    vec3 _1119 = ((capsuleFrom[_1100].xyz + capsuleTo[_1100].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1119, _1119) < (capsuleTo[_1100].w * capsuleTo[_1100].w))
                    {
                        vec3 _1128 = capsuleFrom[_1100].xyz - pass_TEXCOORD0;
                        vec3 _1129 = capsuleTo[_1100].xyz - pass_TEXCOORD0;
                        vec3 _1130 = _1129 - _1128;
                        float _1132 = max(dot(_1130, _1130), 9.9999999392252902907785028219223e-09);
                        float _1135 = (-dot(_1128, _1130)) / _1132;
                        vec3 _1138 = _1128 + (_1130 * clamp(_1135, 0.0, 1.0));
                        float _1140 = max(length(_1138), capsuleFrom[_1100].w);
                        float _1145 = inversesqrt(_1132);
                        vec3 _1146 = _1130 * _1145;
                        float _1148 = max(length(_1128), capsuleFrom[_1100].w);
                        float _1150 = max(length(_1129), capsuleFrom[_1100].w);
                        float _1176 = capsuleTo[_1100].w - ((0.5 * _1132) * _1145);
                        _1098 = _1097 + ((clamp((((dot(_933, _1128) / _1148) + (dot(_933, _1129) / _1150)) + ((2.0 * dot(_933, _1138)) / _1140)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1140) * _1140) / max(_1176 * _1176, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1100].w * capsuleFrom[_1100].w) / (_1140 * _1140)) + (((0.6366198062896728515625 * capsuleFrom[_1100].w) / max(length(_1128 + (_1130 * _1135)), capsuleFrom[_1100].w)) * abs((dot(_1129, _1146) / _1150) - (dot(_1128, _1146) / _1148)))));
                    }
                    else
                    {
                        _1098 = _1097;
                    }
                    _1097 = _1098;
                    _1100++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1065 = _1097;
            int _1068 = _1067 + 1;
            _1064 = _1065;
            _1067 = _1068;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1190 = (_878 * mix(surfaceRaise.y, 1.0, _740)) * exp(-_1064);
    vec3 _1240;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1199 = _1040 * _1040;
            _1240 = (((ambientCube[int(_1040.x < 0.0)] * _1199.x) + (ambientCube[(_1040.y < 0.0) ? 3 : 2] * _1199.y)) + (ambientCube[(_1040.z < 0.0) ? 5 : 4] * _1199.z)).xyz;
            break;
        }
        float _1228 = _1040.y;
        _1240 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1228, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _959, 0.0199999995529651641845703125 + _959, _1228)));
        break;
    } while(false);
    vec3 _1244 = (((_1034 * (1.0 + surfaceMoreSky)) * _949) + ((_1240 * _1033) * ((_956 * _1053.x) + vec3(_1053.y * clamp(50.0 * _956.y, 0.0, 1.0))))) * _1190;
    vec3 _1276;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1250 = -_933;
        _1276 = _1244 + ((((((ambientCube[int(_1250.x < 0.0)] * _967) + (ambientCube[(_1250.y < 0.0) ? 3 : 2] * _974)) + (ambientCube[(_1250.z < 0.0) ? 5 : 4] * _982)).xyz * surfaceGlow.w) * _949) * _1190);
    }
    else
    {
        _1276 = _1244;
    }
    vec3 _1768;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1291;
        int _1296;
        float _1522;
        do
        {
            _1291 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1292 = dFdx(_1291);
            vec3 _1293 = dFdy(_1291);
            vec3 _1294 = _1291 + _739;
            _1296 = shadowsEnabled;
            if (_1296 == 0)
            {
                _1522 = 0.0;
                break;
            }
            if (_312 <= 0.0)
            {
                _1522 = 1.0;
                break;
            }
            float _1303 = _1294.z;
            if (_1303 > 1.0)
            {
                _1522 = 0.0;
                break;
            }
            float _1310 = 1.0 - (32.0 * shadowTexel);
            vec2 _1314 = _1294.xy - vec2(0.5);
            vec2 _1319 = abs((_1314 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1323 = max(_1319.x, _1319.y) * 2.0;
            bool _1330;
            if (_1323 >= _1310)
            {
                _1330 = shadowCount > 1;
            }
            else
            {
                _1330 = false;
            }
            int _1331 = int(_1330);
            bool _1332 = false;
            bool _1333 = true;
            float _1349;
            if (!_1330)
            {
                _1349 = _1323;
            }
            else
            {
                vec2 _1344 = abs((_1314 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1349 = max(_1344.x, _1344.y) * 2.0;
            }
            if (_1349 >= _1310)
            {
                _1522 = 0.0;
                break;
            }
            float _1358 = _1292.x;
            float _1359 = _1293.y;
            float _1361 = _1292.y;
            float _1362 = _1293.x;
            float _1365 = _1292.z;
            float _1367 = _1293.z;
            vec3 _1397 = vec3(_1292.xy * shadowAreas[_1331].x, _1365);
            vec3 _1402 = vec3(_1293.xy * shadowAreas[_1331].x, _1367);
            int _1405 = 0;
            int _1406 = 0;
            float _1412 = shadowTexel * 0.75;
            float _1413 = _1303 - ((shadowTexelDepth / shadowAreas[_1331].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_312 * _312, 1.0)) / _312, ((length(vec2((_1365 * _1359) - (_1361 * _1367), (_1358 * _1367) - (_1365 * _1362))) / max(abs((_1358 * _1359) - (_1361 * _1362)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1419 = abs(_1397.xy) + abs(_1402.xy);
            float _1423 = max(max(_1419.x, _1419.y), 1.0000000116860974230803549289703e-07);
            float _1426 = min(1.0, (10.0 * shadowTexel) / _1423);
            float _1427 = 0.560000002384185791015625 * _1426;
            vec3 _1428 = _1397 * _1427;
            float _1429 = 0.189999997615814208984375 * _1426;
            vec3 _1430 = _1397 * _1429;
            vec3 _1431 = _1402 * _1427;
            vec3 _1432 = _1402 * _1429;
            float _1434 = shadowTexel * (-0.75);
            vec3 _1436 = (_1430 + _1431) + vec3(_1434, _1434, 0.0);
            vec2 _1440 = vec2(float(_1331 - 2 * (_1331 / 2)), 0.0) + vec3(((_1314 * shadowAreas[_1331].x) + vec2(0.5)) + shadowAreas[_1331].yz, _1413).xy;
            vec3 _1453 = (_1428 - _1432) + vec3(_1412, _1434, 0.0);
            vec3 _1467 = (_1432 - _1428) + vec3(_1434, _1412, 0.0);
            vec3 _1481 = (vec3(_1412, _1412, 0.0) - _1430) - _1431;
            float _1494 = 2.5 * shadowTexel;
            float _1505 = clamp(((((((textureLod(shadowMap, vec3((_1440 + _1436.xy) * shadowSpace, _1413 + min(_1436.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1440 + _1453.xy) * shadowSpace, _1413 + min(_1453.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1440 + _1467.xy) * shadowSpace, _1413 + min(_1467.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1440 + _1481.xy) * shadowSpace, _1413 + min(_1481.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1494 / clamp(1.5 * _1423, shadowTexel * 0.3125, _1494), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1506 = 2;
            int _1507 = 1;
            float _1521;
            if ((_1330 ? 2 : 1) < shadowCount)
            {
                _1521 = 1.0 - _1505;
            }
            else
            {
                _1521 = (1.0 - _1505) * clamp((_1310 - _1349) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1522 = _1521;
            break;
        } while(false);
        float _1523 = 1.0 - _1522;
        bool _1530;
        if (_1296 != 0)
        {
            _1530 = shadowCount == 0;
        }
        else
        {
            _1530 = true;
        }
        bool _1536;
        if (!_1530)
        {
            _1536 = _1291.z > 1.0;
        }
        else
        {
            _1536 = true;
        }
        bool _1561;
        if (!_1536)
        {
            int _1542 = shadowCount - 1;
            vec2 _1551 = abs(((_1291.xy - vec2(0.5)) * shadowAreas[_1542].x) + shadowAreas[_1542].yz);
            _1561 = (max(_1551.x, _1551.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1561 = true;
        }
        float _1685;
        if (_1561)
        {
            float _1567 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1569;
            _1569 = 1.0;
            float _1570;
            int _1572 = 0;
            for (;;)
            {
                bool _1582;
                if (_1572 < 16)
                {
                    _1582 = _1572 < capsuleCount;
                }
                else
                {
                    _1582 = false;
                }
                if (_1582)
                {
                    vec3 _1587 = capsuleBodies[_1572].xyz - pass_TEXCOORD0;
                    vec3 _1591 = _1587 - (_311 * clamp(dot(_1587, _311), 0.0, 10000.0));
                    if (dot(_1591, _1591) > (capsuleParts[_1572].z * capsuleParts[_1572].z))
                    {
                        _1570 = _1569;
                        int _1573 = _1572 + 1;
                        _1569 = _1570;
                        _1572 = _1573;
                        continue;
                    }
                    int _1601 = int(capsuleParts[_1572].x);
                    int _1604 = int(capsuleParts[_1572].y);
                    float _1606;
                    _1606 = _1569;
                    float _1607;
                    int _1609 = _1601;
                    for (;;)
                    {
                        bool _1618;
                        if (_1609 < (_1601 + _1604))
                        {
                            _1618 = _1609 < 96;
                        }
                        else
                        {
                            _1618 = false;
                        }
                        if (_1618)
                        {
                            float _1683;
                            do
                            {
                                vec3 _1626 = capsuleFrom[_1609].xyz - pass_TEXCOORD0;
                                vec3 _1630 = capsuleTo[_1609].xyz - capsuleFrom[_1609].xyz;
                                float _1632 = max(dot(_1630, _1630), 9.9999999392252902907785028219223e-09);
                                float _1633 = dot(_311, _1630);
                                float _1635 = dot(_1630, _1626);
                                float _1637 = _1632 - (_1633 * _1633);
                                vec3 _1642 = _1626 + (_1630 * clamp((-_1635) / _1632, 0.0, 1.0));
                                if (dot(_1642, _1642) < ((2.25 * capsuleFrom[_1609].w) * capsuleFrom[_1609].w))
                                {
                                    _1683 = 1.0;
                                    break;
                                }
                                float _1658;
                                if (_1637 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1658 = clamp(((dot(_311, _1626) * _1632) - (_1633 * _1635)) / _1637, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1658 = 0.0;
                                }
                                vec3 _1664 = _1626 + (_1630 * clamp(((_1633 * _1658) - _1635) / _1632, 0.0, 1.0));
                                float _1666 = clamp(dot(_311, _1664), 0.0, 10000.0);
                                float _1667 = max(_1666, capsuleFrom[_1609].w);
                                float _1671 = length(_1664 - (_311 * _1666)) / _1667;
                                float _1672 = capsuleFrom[_1609].w / _1667;
                                _1683 = 1.0 - clamp((min(_1671 + _1672, _1567) - max(_1671 - _1672, -_1567)) / (2.0 * _1567), 0.0, 1.0);
                                break;
                            } while(false);
                            _1607 = _1606 * _1683;
                            _1606 = _1607;
                            _1609++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1570 = _1606;
                    int _1573 = _1572 + 1;
                    _1569 = _1570;
                    _1572 = _1573;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1685 = _1523 * _1569;
        }
        else
        {
            _1685 = _1523;
        }
        float _1687 = dot(_933, _311);
        vec3 _1690 = normalize(_311 + _837);
        vec3 _1691 = cross(_933, _1690);
        float _1693 = clamp(dot(_311, _1690), 0.0, 1.0);
        float _1696 = clamp(dot(_933, _1690), 0.0, 1.0) * _960;
        float _1700 = _960 / (dot(_1691, _1691) + (_1696 * _1696));
        float _1764;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1764 = 1.0;
                break;
            }
            vec2 _1741 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1743 = abs(_1741 - vec2(0.5));
            _1764 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1741, 0.0).x, clamp((0.5 - max(_1743.x, _1743.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1768 = _1276 + ((((sunColor * clamp(_1687, 0.0, 1.0)) * (_949 + (_956 * min((_1700 * _1700) / (max(_1693 * _1693, 0.100000001490116119384765625) * ((_960 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _949) * (surfaceGlow.w * clamp(-_1687, 0.0, 1.0)))) * ((_1685 * _738) * _1764));
    }
    else
    {
        _1768 = _1276;
    }
    vec3 _1770;
    _1770 = _1768;
    vec3 _1771;
    int _1773 = 0;
    for (;;)
    {
        bool _1783;
        if (_1773 < 32)
        {
            _1783 = _1773 < lightCount;
        }
        else
        {
            _1783 = false;
        }
        if (_1783)
        {
            vec3 _1788 = lightPlace[_1773].xyz - pass_TEXCOORD0;
            float _1789 = dot(_1788, _1788);
            float _1792 = lightPlace[_1773].w * lightPlace[_1773].w;
            if (_1789 < _1792)
            {
                int _1804 = int(lightColor[_1773].w) & 3;
                vec3 _1817;
                if (_1804 >= 2)
                {
                    _1817 = _1788 + (lightSide[_1773].xyz * clamp((-dot(_1788, lightSide[_1773].xyz)) / max(dot(lightSide[_1773].xyz, lightSide[_1773].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1817 = _1788;
                }
                float _1818 = dot(_1817, _1817);
                vec3 _1821 = _1817 * inversesqrt(max(_1818, 9.9999999747524270787835121154785e-07));
                float _1822 = _1789 / _1792;
                float _1825 = clamp(1.0 - (_1822 * _1822), 0.0, 1.0);
                float _1831 = (_1825 * _1825) / max(_1818, max(lightAim[_1773].w * lightAim[_1773].w, 0.00999999977648258209228515625));
                float _1855;
                if (_1804 == 1)
                {
                    float _1843 = clamp((dot(-_1821, lightAim[_1773].xyz) - lightSide[_1773].x) * lightSide[_1773].y, 0.0, 1.0);
                    _1855 = _1831 * (_1843 * _1843);
                }
                else
                {
                    float _1854;
                    if (_1804 == 2)
                    {
                        _1854 = _1831 * clamp(-dot(_1821, lightAim[_1773].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1854 = _1831;
                    }
                    _1855 = _1854;
                }
                bvec3 _1864 = bvec3((int(lightColor[_1773].w) & 64) != 0);
                vec3 _1869 = normalize(_1821 + _837);
                vec3 _1870 = cross(_933, _1869);
                float _1872 = clamp(dot(_1821, _1869), 0.0, 1.0);
                float _1875 = clamp(dot(_933, _1869), 0.0, 1.0) * _960;
                float _1879 = _960 / (dot(_1870, _1870) + (_1875 * _1875));
                vec3 _1891 = (min(lightColor[_1773].xyz * _1855, vec3(1000.0)) * clamp(dot(_933, _1821), 0.0, 1.0)) * (vec3(_1864.x ? vec3(0.0).x : _949.x, _1864.y ? vec3(0.0).y : _949.y, _1864.z ? vec3(0.0).z : _949.z) + (_956 * min((_1879 * _1879) / (max(_1872 * _1872, 0.100000001490116119384765625) * ((_960 * 4.0) + 2.0)), 64.0)));
                bool _1897;
                if (lightColor[_1773].w >= 128.0)
                {
                    _1897 = any(greaterThan(_1891, vec3(0.0)));
                }
                else
                {
                    _1897 = false;
                }
                vec3 _2026;
                if (_1897)
                {
                    float _1901 = max(length(_1788), 0.001000000047497451305389404296875);
                    vec3 _1903 = _1788 / vec3(_1901);
                    float _1908 = max(max(lightAim[_1773].w, 0.0199999995529651641845703125) / _1901, 0.00200000009499490261077880859375);
                    float _1910;
                    _1910 = 1.0;
                    float _1911;
                    int _1913 = 0;
                    for (;;)
                    {
                        bool _1923;
                        if (_1913 < 16)
                        {
                            _1923 = _1913 < capsuleCount;
                        }
                        else
                        {
                            _1923 = false;
                        }
                        if (_1923)
                        {
                            vec3 _1928 = capsuleBodies[_1913].xyz - pass_TEXCOORD0;
                            vec3 _1932 = _1928 - (_1903 * clamp(dot(_1928, _1903), 0.0, _1901));
                            if (dot(_1932, _1932) > (capsuleParts[_1913].z * capsuleParts[_1913].z))
                            {
                                _1911 = _1910;
                                int _1914 = _1913 + 1;
                                _1910 = _1911;
                                _1913 = _1914;
                                continue;
                            }
                            int _1942 = int(capsuleParts[_1913].x);
                            int _1945 = int(capsuleParts[_1913].y);
                            float _1947;
                            _1947 = _1910;
                            float _1948;
                            int _1950 = _1942;
                            for (;;)
                            {
                                bool _1959;
                                if (_1950 < (_1942 + _1945))
                                {
                                    _1959 = _1950 < 96;
                                }
                                else
                                {
                                    _1959 = false;
                                }
                                if (_1959)
                                {
                                    float _2024;
                                    do
                                    {
                                        vec3 _1967 = capsuleFrom[_1950].xyz - pass_TEXCOORD0;
                                        vec3 _1971 = capsuleTo[_1950].xyz - capsuleFrom[_1950].xyz;
                                        float _1973 = max(dot(_1971, _1971), 9.9999999392252902907785028219223e-09);
                                        float _1974 = dot(_1903, _1971);
                                        float _1976 = dot(_1971, _1967);
                                        float _1978 = _1973 - (_1974 * _1974);
                                        vec3 _1983 = _1967 + (_1971 * clamp((-_1976) / _1973, 0.0, 1.0));
                                        if (dot(_1983, _1983) < ((2.25 * capsuleFrom[_1950].w) * capsuleFrom[_1950].w))
                                        {
                                            _2024 = 1.0;
                                            break;
                                        }
                                        float _1999;
                                        if (_1978 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1999 = clamp(((dot(_1903, _1967) * _1973) - (_1974 * _1976)) / _1978, 0.0, _1901);
                                        }
                                        else
                                        {
                                            _1999 = 0.0;
                                        }
                                        vec3 _2005 = _1967 + (_1971 * clamp(((_1974 * _1999) - _1976) / _1973, 0.0, 1.0));
                                        float _2007 = clamp(dot(_1903, _2005), 0.0, _1901);
                                        float _2008 = max(_2007, capsuleFrom[_1950].w);
                                        float _2012 = length(_2005 - (_1903 * _2007)) / _2008;
                                        float _2013 = capsuleFrom[_1950].w / _2008;
                                        _2024 = 1.0 - clamp((min(_2012 + _2013, _1908) - max(_2012 - _2013, -_1908)) / (2.0 * _1908), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1948 = _1947 * _2024;
                                    _1947 = _1948;
                                    _1950++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1911 = _1947;
                            int _1914 = _1913 + 1;
                            _1910 = _1911;
                            _1913 = _1914;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2026 = _1891 * _1910;
                }
                else
                {
                    _2026 = _1891;
                }
                _1771 = _1770 + _2026;
            }
            else
            {
                _1771 = _1770;
            }
            _1770 = _1771;
            _1773++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2046;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2039 = textureLod(texture5, _797, _304).xyz;
        _2046 = surfaceGlow.xyz * (_2039 * ((_2039 * ((_2039 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2046 = surfaceGlow.xyz;
    }
    vec3 _2050 = (_1770 + _2046) * exposure;
    vec3 _2125;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2125 = _2050;
            break;
        }
        vec3 _2060 = pass_TEXCOORD0 - viewPos;
        float _2062 = max(length(_2060), 0.001000000047497451305389404296875);
        float _2064 = dot(_2060, _310) / _2062;
        float _2067 = airAhead * airAhead;
        float _2073 = inversesqrt(max((1.0 + _2067) - ((2.0 * airAhead) * _2064), 9.9999997473787516355514526367188e-05));
        float _2102 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2105 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2106 = _2105 - _2102;
        float _2120;
        if (abs(_2106) > 0.001000000047497451305389404296875)
        {
            _2120 = (exp(-_2102) - exp(-_2105)) / _2106;
        }
        else
        {
            _2120 = exp(-_2102);
        }
        _2125 = mix(((airEven * (1.0 + (_2064 * _2064))) + (airForward * ((((1.0 - _2067) * _2073) * _2073) * _2073))) + airAround, _2050, exp((-airHides) * (_2062 * _2120)));
        break;
    } while(false);
    vec3 _2163;
    if (isUnbounded != 0)
    {
        _2163 = _2125;
    }
    else
    {
        vec3 _2162;
        do
        {
            float _2138 = max(_2125.x, max(_2125.y, _2125.z));
            if (_2138 < 0.7599999904632568359375)
            {
                _2162 = _2125;
                break;
            }
            float _2144 = 1.0 - (0.0576000027358531951904296875 / (_2138 + (-0.519999980926513671875)));
            _2162 = mix(mix(vec3(_2144), (_2125 * _2144) / vec3(_2138), vec3(1.0 / ((0.1500000059604644775390625 * (_2138 - _2144)) + 1.0))), mix(_2125, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2125, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2125)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2163 = _2162;
    }
    vec3 _2235;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2235 = _2163;
            break;
        }
        vec3 _2171 = pass_TEXCOORD0 - viewPos;
        float _2176 = sqrt(dot(_2171, _2171) * dot(_310.xz, _310.xz));
        float _2185;
        if (_2176 > 9.9999997473787516355514526367188e-05)
        {
            _2185 = clamp(dot(_2171.xz, _310.xz) / _2176, 0.0, 1.0);
        }
        else
        {
            _2185 = 0.0;
        }
        float _2212 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2215 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2216 = _2215 - _2212;
        float _2230;
        if (abs(_2216) > 0.001000000047497451305389404296875)
        {
            _2230 = (exp(-_2212) - exp(-_2215)) / _2216;
        }
        else
        {
            _2230 = exp(-_2212);
        }
        _2235 = mix(mix(fogColor, fogSunColor, vec3(_2185)) + (fogGlow * pow(clamp(dot(normalize(_2171), _310), 0.0, 1.0), 12.0)), _2163, vec3(exp(((-fogThickness) * length(_2171)) * _2230)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2235, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _826.w);
    gl_FragDepth = _741;
}
