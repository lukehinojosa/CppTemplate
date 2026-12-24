// Made from lit_plain_mist_rooms_capsules_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. b5a75ebb9ccbbd40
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

vec3 _270;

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
    vec3 _326;
    vec3 _329;
    vec3 _330;
    float _331;
    vec2 _289 = dFdx(pass_TEXCOORD1);
    vec2 _290 = dFdy(pass_TEXCOORD1);
    float _293 = _289.x;
    float _294 = _290.y;
    float _296 = _289.y;
    float _297 = _290.x;
    float _302 = max(sqrt(abs((_293 * _294) - (_296 * _297))), 9.9999999392252902907785028219223e-09);
    float _307 = max(log2(_302 * surfaceRaise.w), 0.0);
    vec2 _314 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_302 * 1.5)))));
    float _319 = fract(52.98291778564453125 * fract(dot(_314 - vec2(4096.0) * trunc(_314 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _323 = floor(max(_307 - 0.5, 0.0) + _319);
    float _757;
    vec3 _758;
    float _759;
    float _760;
    vec2 _761;
    do
    {
        _326 = normalize(pass_TEXCOORD3);
        float _327 = length(pass_TEXCOORD6);
        _329 = sunDirection;
        _330 = normalize(_329);
        _331 = dot(_330, _326);
        float _337 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _327);
        vec3 _339 = pass_TEXCOORD6 / vec3(_327);
        float _340 = dot(_339, _326);
        float _341 = max(_340, 0.119999997317790985107421875);
        float _346 = _337 * mix(1.0, 0.4000000059604644775390625, smoothstep(3.0, 12.0, _327 / sqrt(_341)));
        float _417;
        SPIRV_CROSS_BRANCH
        if (_346 < 1.0)
        {
            vec2 _406;
            do
            {
                if (surfaceDetail.y <= 1.0)
                {
                    _406 = pass_TEXCOORD1;
                    break;
                }
                vec2 _359 = floor(pass_TEXCOORD1);
                vec4 _365 = vec4(_359, _359 + vec2(1.0));
                uvec4 _371 = uvec4(_365 - (floor(_365 / vec4(surfaceDetail.y)) * surfaceDetail.y));
                uvec4 _376 = (_371.xzxz * uvec4(2654435761u)) + (_371.yyww * uvec4(2246822519u));
                uvec4 _379 = (_376 ^ (_376 >> uvec4(15u))) * uvec4(739982445u);
                uint _395 = (2u * ((((_379.x >> 31u) + ((_379.y >> 31u) << 1u)) + ((_379.z >> 31u) << 2u)) + ((_379.w >> 31u) << 3u))) & 31u;
                _406 = ((vec2(float((825968358u >> _395) & 3u), float((259139418u >> _395) & 3u)) + pass_TEXCOORD1) - _359) * 0.25;
                break;
            } while(false);
            _417 = textureLod(texture2, _406, _323).w / max(textureLod(texture2, pass_TEXCOORD1, 20.0).w, 0.0500000007450580596923828125);
        }
        else
        {
            _417 = 1.0;
        }
        float _421 = clamp(1.0 + (1.5 * (_417 - 1.0)), 0.300000011920928955078125, 1.7000000476837158203125);
        float _422 = 1.39999997615814208984375 * _421;
        float _425 = (1.39999997615814208984375 * mix(0.75, 1.10000002384185791015625, clamp(_331, 0.0, 1.0))) * _421;
        if (_337 <= 0.0)
        {
            _757 = _425;
            _758 = vec3(0.0);
            _759 = _422;
            _760 = gl_FragCoord.z;
            _761 = pass_TEXCOORD1;
            break;
        }
        vec3 _429 = dFdx(pass_TEXCOORD0);
        vec3 _430 = dFdy(pass_TEXCOORD0);
        float _433 = surfaceRaise.x * _337;
        vec3 _437 = (_339 - (_326 * _340)) * (_433 / _341);
        float _438 = dot(_429, _429);
        float _439 = dot(_429, _430);
        float _440 = dot(_430, _430);
        float _444 = max((_438 * _440) - (_439 * _439), 1.0000000031710768509710513471353e-30);
        float _445 = dot(_437, _429);
        float _447 = dot(_437, _430);
        vec2 _457 = (_289 * (((_440 * _445) - (_439 * _447)) / _444)) + (_290 * (((_438 * _447) - (_439 * _445)) / _444));
        vec2 _464 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _469 = dot(_464, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _474 = dot(vec2(-_464.y, _464.x), pass_TEXCOORD0.xz);
        vec3 _496 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _469) + (0.100000001490116119384765625 * _474))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _469) - (0.23000000417232513427734375 * _474)) + 1.7000000476837158203125)))));
        vec3 _499 = _496 - (_326 * dot(_496, _326));
        float _500 = dot(_499, _429);
        float _502 = dot(_499, _430);
        vec2 _513 = ((_289 * (((_440 * _500) - (_439 * _502)) / _444)) + (_290 * (((_438 * _502) - (_439 * _500)) / _444))) * _337;
        float _530 = floor(max((0.5 * (max(log2(max(min(length(_289), length(_290)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _307)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _319);
        int _537 = int(max(surfaceBend.w * clamp(2.0 / _327, 0.0, 1.0), 3.0));
        float _542 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _326)) / max(_433, 9.9999997473787516355514526367188e-06), 1.0);
        float _543 = length(_457);
        float _549 = 24.0 / max((_543 + (2.0 * length(_513))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _553 = ((_543 * surfaceDetail.w) / exp2(_530)) * 1.39999997615814208984375;
        float _558 = 0.5 * float((_537 - 1) * (_537 + 2));
        float _563;
        _563 = _542;
        float _561;
        float _565;
        int _567;
        float _569;
        float _626;
        float _627;
        float _628;
        float _560 = _558;
        float _564 = _542;
        int _566 = 0;
        float _568 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_566 < _537)
            {
                vec4 _585 = textureLod(texture1, ((pass_TEXCOORD1 + (_457 * _564)) - ((_513 * _564) * _564)) / vec2(surfaceDetail.y), _530);
                _569 = clamp(sqrt((_563 - _564) * _553) - 1.0, 0.0, 1.0);
                if ((_585.w + ((_585.w * (1.0 - _585.w)) * _569)) >= _564)
                {
                    _626 = _569;
                    _627 = _585.w;
                    _628 = _564;
                    break;
                }
                vec3 _603 = min(max(vec3(_564) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _585.xyz * _549);
                _567 = _566 + 1;
                float _622;
                if (_567 < _537)
                {
                    _622 = max(_564 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_566 + 2) * (0.5 + _319)) / _560, 1.0);
                }
                else
                {
                    _622 = _564;
                }
                _565 = _564 - max(max(_603.x, max(_603.y, _603.z)), _622);
                _561 = _560 - float(_566 + 2);
                _560 = _561;
                _563 = _564;
                _564 = _565;
                _566 = _567;
                _568 = _569;
                continue;
            }
            else
            {
                _626 = _568;
                _627 = 0.0;
                _628 = 0.0;
                break;
            }
        }
        float _633;
        float _635;
        _633 = _627;
        _635 = _628;
        float _630 = _563;
        int _637 = 0;
        SPIRV_CROSS_LOOP
        for (; _637 < 2; )
        {
            float _641 = _630 + _635;
            float _642 = 0.5 * _641;
            vec4 _655 = textureLod(texture1, ((pass_TEXCOORD1 + (_457 * _642)) - ((_513 * _642) * _642)) / vec2(surfaceDetail.y), _530);
            float _656 = _655.w;
            bool _661 = (_656 + ((_656 * (1.0 - _656)) * _626)) >= _642;
            _630 = _661 ? _630 : _642;
            _633 = _661 ? _656 : _633;
            _635 = _661 ? _642 : _635;
            _637++;
            continue;
        }
        vec2 _663 = pass_TEXCOORD1 + (_457 * _635);
        float _664 = min(_633, _635);
        int _666 = max((_537 / 5), 1);
        float _730;
        do
        {
            bool _673;
            if (_331 > 0.0199999995529651641845703125)
            {
                _673 = _664 > 0.980000019073486328125;
            }
            else
            {
                _673 = true;
            }
            if (_673)
            {
                _730 = 1.0;
                break;
            }
            vec3 _677 = _330 - (_326 * _331);
            vec3 _679 = _677 * (surfaceRaise.x / _331);
            float _680 = dot(_679, _429);
            float _682 = dot(_679, _430);
            vec2 _692 = (_289 * (((_440 * _680) - (_439 * _682)) / _444)) + (_290 * (((_438 * _682) - (_439 * _680)) / _444));
            float _698 = min(1.0 - _664, (0.5 * _331) / max(length(_677), 0.00999999977648258209228515625));
            float _700;
            _700 = 0.0;
            SPIRV_CROSS_LOOP
            for (int _703 = 1; _703 <= _666; )
            {
                float _710 = (_698 * float(_703)) / float(_666);
                float _711 = _664 + _710;
                _700 = max(_700, clamp((textureLod(texture1, ((_663 + (_692 * _710)) - ((_513 * _711) * _711)) / vec2(surfaceDetail.y), _530).w - _711) * 3.0, 0.0, 1.0));
                _703++;
                continue;
            }
            _730 = 1.0 - _700;
            break;
        } while(false);
        float _742 = min(((0.5 * (_664 + _635)) * _433) / (_341 * _327), 0.89999997615814208984375);
        float _743 = 0.5 * _742;
        _757 = mix(_425, _730 * mix(surfaceRaise.y, 1.10000002384185791015625, _664), _346);
        _758 = pass_TEXCOORD7 * _743;
        _759 = mix(_422, _664, _346);
        _760 = gl_FragCoord.z + (((_743 / (1.0 - _742)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _761 = _663 - ((_513 * _635) * _635);
        break;
    } while(false);
    vec2 _816;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _816 = _761;
            break;
        }
        vec2 _769 = floor(_761);
        vec4 _775 = vec4(_769, _769 + vec2(1.0));
        uvec4 _781 = uvec4(_775 - (floor(_775 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _786 = (_781.xzxz * uvec4(2654435761u)) + (_781.yyww * uvec4(2246822519u));
        uvec4 _789 = (_786 ^ (_786 >> uvec4(15u))) * uvec4(739982445u);
        uint _805 = (2u * ((((_789.x >> 31u) + ((_789.y >> 31u) << 1u)) + ((_789.z >> 31u) << 2u)) + ((_789.w >> 31u) << 3u))) & 31u;
        _816 = ((vec2(float((825968358u >> _805) & 3u), float((259139418u >> _805) & 3u)) + _761) - _769) * 0.25;
        break;
    } while(false);
    vec4 _820 = textureLod(texture0, _816, _323);
    vec3 _825 = textureLod(texture0, _816, 20.0).xyz;
    vec4 _845 = (vec4(max(_825 + ((_820.xyz - _825) * (1.0 + clamp((_307 - 1.5) * 0.25, 0.0, 1.0))), _825 * 0.300000011920928955078125), _820.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _846 = _845.xyz;
    vec3 _851 = _846 * ((_846 * ((_846 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _856 = normalize(pass_TEXCOORD6);
    float _858 = clamp(5.0 - _307, 0.0, 1.0);
    float _871;
    if ((surfaceMaps & 1) != 0)
    {
        _871 = surfaceNumbers.x * textureLod(texture1, _816, _323).x;
    }
    else
    {
        _871 = surfaceNumbers.x;
    }
    bool _877;
    if ((surfaceMaps & 4) != 0)
    {
        _877 = _858 > 0.0;
    }
    else
    {
        _877 = false;
    }
    float _887;
    if (_877)
    {
        _887 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _816, _323).x, _858);
    }
    else
    {
        _887 = surfaceNumbers.y;
    }
    float _897;
    if ((surfaceMaps & 8) != 0)
    {
        _897 = textureLod(texture4, _816, _323).x;
    }
    else
    {
        _897 = 1.0;
    }
    bool _907;
    if ((surfaceMaps & 2) != 0)
    {
        _907 = _858 > 0.0;
    }
    else
    {
        _907 = false;
    }
    vec3 _952;
    if (_907)
    {
        float _912 = surfaceNumbers.z * _858;
        vec3 _921 = ((textureLod(texture2, _816, _323).xyz * 2.0) - vec3(1.0)) * vec3(_912, _912, 1.0);
        vec3 _922 = dFdx(pass_TEXCOORD0);
        vec3 _924 = cross(dFdy(pass_TEXCOORD0), _326);
        vec3 _925 = cross(_326, _922);
        vec3 _928 = (_924 * _293) + (_925 * _297);
        vec3 _931 = (_924 * _296) + (_925 * _294);
        float _940 = inversesqrt(max(max(dot(_928, _928), dot(_931, _931)), 9.9999996826552253889678874634872e-21)) * ((dot(_922, _924) < 0.0) ? (-1.0) : 1.0);
        _952 = normalize((((_928 * _940) * _921.x) - ((_931 * _940) * _921.y)) + (_326 * _921.z));
    }
    else
    {
        _952 = _326;
    }
    float _953 = clamp(_887, 0.07999999821186065673828125, 1.0);
    vec3 _954 = dFdx(_952);
    vec3 _955 = dFdy(_952);
    float _960 = _953 * _953;
    float _966 = sqrt(sqrt(clamp((_960 * _960) + min(0.25 * (dot(_954, _954) + dot(_955, _955)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _968 = _851 * (1.0 - _871);
    vec3 _975 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _851, vec3(_871));
    float _978 = _966 * _966;
    float _979 = max(_978, 0.02999999932944774627685546875);
    vec3 _980 = _952 * _952;
    float _986 = _980.x;
    float _993 = _980.y;
    float _1001 = _980.z;
    vec3 _1004 = (((ambientCube[int(_952.x < 0.0)] * _986) + (ambientCube[(_952.y < 0.0) ? 3 : 2] * _993)) + (ambientCube[(_952.z < 0.0) ? 5 : 4] * _1001)).xyz;
    float _1052;
    vec3 _1053;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1013 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1018 = _326 * _326;
        vec3 _1046 = ((_1013 * _1013) * bakedRange) * clamp(_1004 / max((((ambientCube[int(_326.x < 0.0)] * _1018.x) + (ambientCube[(_326.y < 0.0) ? 3 : 2] * _1018.y)) + (ambientCube[(_326.z < 0.0) ? 5 : 4] * _1018.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1052 = clamp(dot(_1046, vec3(0.333000004291534423828125)) / max(dot(_1004, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1053 = _1046;
    }
    else
    {
        _1052 = 1.0;
        _1053 = _1004;
    }
    vec3 _1059 = reflect(-_856, _952);
    vec4 _1061 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _966) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1062 = _1061.x;
    vec2 _1072 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1062 * _1062, exp2((-9.27999973297119140625) * max(dot(_952, _856), 0.001000000047497451305389404296875))) * _1062) + _1061.y)) + _1061.zw;
    float _1083;
    _1083 = 0.0;
    float _1084;
    int _1086 = 0;
    for (;;)
    {
        bool _1096;
        if (_1086 < 16)
        {
            _1096 = _1086 < capsuleCount;
        }
        else
        {
            _1096 = false;
        }
        if (_1096)
        {
            vec3 _1101 = capsuleBodies[_1086].xyz - pass_TEXCOORD0;
            if (dot(_1101, _1101) > (capsuleBodies[_1086].w * capsuleBodies[_1086].w))
            {
                _1084 = _1083;
                int _1087 = _1086 + 1;
                _1083 = _1084;
                _1086 = _1087;
                continue;
            }
            int _1111 = int(capsuleParts[_1086].x);
            int _1114 = int(capsuleParts[_1086].y);
            float _1116;
            _1116 = _1083;
            float _1117;
            int _1119 = _1111;
            for (;;)
            {
                bool _1128;
                if (_1119 < (_1111 + _1114))
                {
                    _1128 = _1119 < 96;
                }
                else
                {
                    _1128 = false;
                }
                if (_1128)
                {
                    vec3 _1138 = ((capsuleFrom[_1119].xyz + capsuleTo[_1119].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1138, _1138) < (capsuleTo[_1119].w * capsuleTo[_1119].w))
                    {
                        vec3 _1147 = capsuleFrom[_1119].xyz - pass_TEXCOORD0;
                        vec3 _1148 = capsuleTo[_1119].xyz - pass_TEXCOORD0;
                        vec3 _1149 = _1148 - _1147;
                        float _1151 = max(dot(_1149, _1149), 9.9999999392252902907785028219223e-09);
                        float _1154 = (-dot(_1147, _1149)) / _1151;
                        vec3 _1157 = _1147 + (_1149 * clamp(_1154, 0.0, 1.0));
                        float _1159 = max(length(_1157), capsuleFrom[_1119].w);
                        float _1164 = inversesqrt(_1151);
                        vec3 _1165 = _1149 * _1164;
                        float _1167 = max(length(_1147), capsuleFrom[_1119].w);
                        float _1169 = max(length(_1148), capsuleFrom[_1119].w);
                        float _1195 = capsuleTo[_1119].w - ((0.5 * _1151) * _1164);
                        _1117 = _1116 + ((clamp((((dot(_952, _1147) / _1167) + (dot(_952, _1148) / _1169)) + ((2.0 * dot(_952, _1157)) / _1159)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1159) * _1159) / max(_1195 * _1195, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1119].w * capsuleFrom[_1119].w) / (_1159 * _1159)) + (((0.6366198062896728515625 * capsuleFrom[_1119].w) / max(length(_1147 + (_1149 * _1154)), capsuleFrom[_1119].w)) * abs((dot(_1148, _1165) / _1169) - (dot(_1147, _1165) / _1167)))));
                    }
                    else
                    {
                        _1117 = _1116;
                    }
                    _1116 = _1117;
                    _1119++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1084 = _1116;
            int _1087 = _1086 + 1;
            _1083 = _1084;
            _1086 = _1087;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1209 = (_897 * mix(surfaceRaise.y, 1.0, _759)) * exp(-_1083);
    vec3 _1408;
    do
    {
        vec3 _1355;
        bool _1356;
        int _1214 = 0;
        for (;;)
        {
            bool _1225;
            if (_1214 < 4)
            {
                _1225 = _1214 < roomCount;
            }
            else
            {
                _1225 = false;
            }
            if (_1225)
            {
                bool _1241;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1214].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1241 = all(lessThan(pass_TEXCOORD0, roomHigh[_1214].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1241 = false;
                }
                if (_1241)
                {
                    float _1248 = _1059.x;
                    float _1255;
                    if (_1248 < 0.0)
                    {
                        _1255 = min(_1248, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1255 = max(_1248, 9.9999997473787516355514526367188e-06);
                    }
                    float _1256 = _1059.y;
                    float _1263;
                    if (_1256 < 0.0)
                    {
                        _1263 = min(_1256, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1263 = max(_1256, 9.9999997473787516355514526367188e-06);
                    }
                    float _1264 = _1059.z;
                    float _1271;
                    if (_1264 < 0.0)
                    {
                        _1271 = min(_1264, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1271 = max(_1264, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1272 = vec3(_1255, _1263, _1271);
                    vec3 _1280 = max((roomLow[_1214].xyz - pass_TEXCOORD0) / _1272, (roomHigh[_1214].xyz - pass_TEXCOORD0) / _1272);
                    vec3 _1293 = normalize((pass_TEXCOORD0 + (_1272 * max(min(_1280.x, min(_1280.y, _1280.z)), 0.0))) - roomPlace[_1214].xyz);
                    float _1297 = exp2(-floor((clamp((_966 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1303 = reflectionSize * _1297;
                    vec3 _1313 = _1293 / vec3((abs(_1293.x) + abs(_1293.y)) + abs(_1293.z));
                    vec2 _1331;
                    if (_1313.y >= 0.0)
                    {
                        _1331 = _1313.xz;
                    }
                    else
                    {
                        _1331 = (vec2(1.0) - abs(_1313.zx)) * vec2((_1313.x < 0.0) ? (-1.0) : 1.0, (_1313.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1355 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1297), float(_1214)) + ((((((_1331 * 0.5) + vec2(0.5)) * (_1303 - 2.0)) + vec2(1.0)) / vec2(_1303)) * _1297)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1052, clamp(_966 * 2.0, 0.0, 1.0));
                    _1356 = true;
                    break;
                }
                _1214++;
                continue;
            }
            else
            {
                _1355 = _270;
                _1356 = false;
                break;
            }
        }
        if (_1356)
        {
            _1408 = _1355;
            break;
        }
        vec3 _1406;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1365 = _1059 * _1059;
                _1406 = (((ambientCube[int(_1059.x < 0.0)] * _1365.x) + (ambientCube[(_1059.y < 0.0) ? 3 : 2] * _1365.y)) + (ambientCube[(_1059.z < 0.0) ? 5 : 4] * _1365.z)).xyz;
                break;
            }
            float _1394 = _1059.y;
            _1406 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1394, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _978, 0.0199999995529651641845703125 + _978, _1394)));
            break;
        } while(false);
        _1408 = _1406 * _1052;
        break;
    } while(false);
    vec3 _1411 = (((_1053 * (1.0 + surfaceMoreSky)) * _968) + (_1408 * ((_975 * _1072.x) + vec3(_1072.y * clamp(50.0 * _975.y, 0.0, 1.0))))) * _1209;
    vec3 _1443;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1417 = -_952;
        _1443 = _1411 + ((((((ambientCube[int(_1417.x < 0.0)] * _986) + (ambientCube[(_1417.y < 0.0) ? 3 : 2] * _993)) + (ambientCube[(_1417.z < 0.0) ? 5 : 4] * _1001)).xyz * surfaceGlow.w) * _968) * _1209);
    }
    else
    {
        _1443 = _1411;
    }
    vec3 _1935;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1458;
        int _1463;
        float _1689;
        do
        {
            _1458 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1459 = dFdx(_1458);
            vec3 _1460 = dFdy(_1458);
            vec3 _1461 = _1458 + _758;
            _1463 = shadowsEnabled;
            if (_1463 == 0)
            {
                _1689 = 0.0;
                break;
            }
            if (_331 <= 0.0)
            {
                _1689 = 1.0;
                break;
            }
            float _1470 = _1461.z;
            if (_1470 > 1.0)
            {
                _1689 = 0.0;
                break;
            }
            float _1477 = 1.0 - (32.0 * shadowTexel);
            vec2 _1481 = _1461.xy - vec2(0.5);
            vec2 _1486 = abs((_1481 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1490 = max(_1486.x, _1486.y) * 2.0;
            bool _1497;
            if (_1490 >= _1477)
            {
                _1497 = shadowCount > 1;
            }
            else
            {
                _1497 = false;
            }
            int _1498 = int(_1497);
            bool _1499 = false;
            bool _1500 = true;
            float _1516;
            if (!_1497)
            {
                _1516 = _1490;
            }
            else
            {
                vec2 _1511 = abs((_1481 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1516 = max(_1511.x, _1511.y) * 2.0;
            }
            if (_1516 >= _1477)
            {
                _1689 = 0.0;
                break;
            }
            float _1525 = _1459.x;
            float _1526 = _1460.y;
            float _1528 = _1459.y;
            float _1529 = _1460.x;
            float _1532 = _1459.z;
            float _1534 = _1460.z;
            vec3 _1564 = vec3(_1459.xy * shadowAreas[_1498].x, _1532);
            vec3 _1569 = vec3(_1460.xy * shadowAreas[_1498].x, _1534);
            int _1572 = 0;
            int _1573 = 0;
            float _1579 = shadowTexel * 0.75;
            float _1580 = _1470 - ((shadowTexelDepth / shadowAreas[_1498].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_331 * _331, 1.0)) / _331, ((length(vec2((_1532 * _1526) - (_1528 * _1534), (_1525 * _1534) - (_1532 * _1529))) / max(abs((_1525 * _1526) - (_1528 * _1529)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1586 = abs(_1564.xy) + abs(_1569.xy);
            float _1590 = max(max(_1586.x, _1586.y), 1.0000000116860974230803549289703e-07);
            float _1593 = min(1.0, (10.0 * shadowTexel) / _1590);
            float _1594 = 0.560000002384185791015625 * _1593;
            vec3 _1595 = _1564 * _1594;
            float _1596 = 0.189999997615814208984375 * _1593;
            vec3 _1597 = _1564 * _1596;
            vec3 _1598 = _1569 * _1594;
            vec3 _1599 = _1569 * _1596;
            float _1601 = shadowTexel * (-0.75);
            vec3 _1603 = (_1597 + _1598) + vec3(_1601, _1601, 0.0);
            vec2 _1607 = vec2(float(_1498 - 2 * (_1498 / 2)), 0.0) + vec3(((_1481 * shadowAreas[_1498].x) + vec2(0.5)) + shadowAreas[_1498].yz, _1580).xy;
            vec3 _1620 = (_1595 - _1599) + vec3(_1579, _1601, 0.0);
            vec3 _1634 = (_1599 - _1595) + vec3(_1601, _1579, 0.0);
            vec3 _1648 = (vec3(_1579, _1579, 0.0) - _1597) - _1598;
            float _1661 = 2.5 * shadowTexel;
            float _1672 = clamp(((((((textureLod(shadowMap, vec3((_1607 + _1603.xy) * shadowSpace, _1580 + min(_1603.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1607 + _1620.xy) * shadowSpace, _1580 + min(_1620.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1607 + _1634.xy) * shadowSpace, _1580 + min(_1634.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1607 + _1648.xy) * shadowSpace, _1580 + min(_1648.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1661 / clamp(1.5 * _1590, shadowTexel * 0.3125, _1661), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1673 = 2;
            int _1674 = 1;
            float _1688;
            if ((_1497 ? 2 : 1) < shadowCount)
            {
                _1688 = 1.0 - _1672;
            }
            else
            {
                _1688 = (1.0 - _1672) * clamp((_1477 - _1516) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1689 = _1688;
            break;
        } while(false);
        float _1690 = 1.0 - _1689;
        bool _1697;
        if (_1463 != 0)
        {
            _1697 = shadowCount == 0;
        }
        else
        {
            _1697 = true;
        }
        bool _1703;
        if (!_1697)
        {
            _1703 = _1458.z > 1.0;
        }
        else
        {
            _1703 = true;
        }
        bool _1728;
        if (!_1703)
        {
            int _1709 = shadowCount - 1;
            vec2 _1718 = abs(((_1458.xy - vec2(0.5)) * shadowAreas[_1709].x) + shadowAreas[_1709].yz);
            _1728 = (max(_1718.x, _1718.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1728 = true;
        }
        float _1852;
        if (_1728)
        {
            float _1734 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1736;
            _1736 = 1.0;
            float _1737;
            int _1739 = 0;
            for (;;)
            {
                bool _1749;
                if (_1739 < 16)
                {
                    _1749 = _1739 < capsuleCount;
                }
                else
                {
                    _1749 = false;
                }
                if (_1749)
                {
                    vec3 _1754 = capsuleBodies[_1739].xyz - pass_TEXCOORD0;
                    vec3 _1758 = _1754 - (_330 * clamp(dot(_1754, _330), 0.0, 10000.0));
                    if (dot(_1758, _1758) > (capsuleParts[_1739].z * capsuleParts[_1739].z))
                    {
                        _1737 = _1736;
                        int _1740 = _1739 + 1;
                        _1736 = _1737;
                        _1739 = _1740;
                        continue;
                    }
                    int _1768 = int(capsuleParts[_1739].x);
                    int _1771 = int(capsuleParts[_1739].y);
                    float _1773;
                    _1773 = _1736;
                    float _1774;
                    int _1776 = _1768;
                    for (;;)
                    {
                        bool _1785;
                        if (_1776 < (_1768 + _1771))
                        {
                            _1785 = _1776 < 96;
                        }
                        else
                        {
                            _1785 = false;
                        }
                        if (_1785)
                        {
                            float _1850;
                            do
                            {
                                vec3 _1793 = capsuleFrom[_1776].xyz - pass_TEXCOORD0;
                                vec3 _1797 = capsuleTo[_1776].xyz - capsuleFrom[_1776].xyz;
                                float _1799 = max(dot(_1797, _1797), 9.9999999392252902907785028219223e-09);
                                float _1800 = dot(_330, _1797);
                                float _1802 = dot(_1797, _1793);
                                float _1804 = _1799 - (_1800 * _1800);
                                vec3 _1809 = _1793 + (_1797 * clamp((-_1802) / _1799, 0.0, 1.0));
                                if (dot(_1809, _1809) < ((2.25 * capsuleFrom[_1776].w) * capsuleFrom[_1776].w))
                                {
                                    _1850 = 1.0;
                                    break;
                                }
                                float _1825;
                                if (_1804 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1825 = clamp(((dot(_330, _1793) * _1799) - (_1800 * _1802)) / _1804, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1825 = 0.0;
                                }
                                vec3 _1831 = _1793 + (_1797 * clamp(((_1800 * _1825) - _1802) / _1799, 0.0, 1.0));
                                float _1833 = clamp(dot(_330, _1831), 0.0, 10000.0);
                                float _1834 = max(_1833, capsuleFrom[_1776].w);
                                float _1838 = length(_1831 - (_330 * _1833)) / _1834;
                                float _1839 = capsuleFrom[_1776].w / _1834;
                                _1850 = 1.0 - clamp((min(_1838 + _1839, _1734) - max(_1838 - _1839, -_1734)) / (2.0 * _1734), 0.0, 1.0);
                                break;
                            } while(false);
                            _1774 = _1773 * _1850;
                            _1773 = _1774;
                            _1776++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1737 = _1773;
                    int _1740 = _1739 + 1;
                    _1736 = _1737;
                    _1739 = _1740;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1852 = _1690 * _1736;
        }
        else
        {
            _1852 = _1690;
        }
        float _1854 = dot(_952, _330);
        vec3 _1857 = normalize(_330 + _856);
        vec3 _1858 = cross(_952, _1857);
        float _1860 = clamp(dot(_330, _1857), 0.0, 1.0);
        float _1863 = clamp(dot(_952, _1857), 0.0, 1.0) * _979;
        float _1867 = _979 / (dot(_1858, _1858) + (_1863 * _1863));
        float _1931;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1931 = 1.0;
                break;
            }
            vec2 _1908 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1910 = abs(_1908 - vec2(0.5));
            _1931 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1908, 0.0).x, clamp((0.5 - max(_1910.x, _1910.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1935 = _1443 + ((((sunColor * clamp(_1854, 0.0, 1.0)) * (_968 + (_975 * min((_1867 * _1867) / (max(_1860 * _1860, 0.100000001490116119384765625) * ((_979 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _968) * (surfaceGlow.w * clamp(-_1854, 0.0, 1.0)))) * ((_1852 * _757) * _1931));
    }
    else
    {
        _1935 = _1443;
    }
    vec3 _1937;
    _1937 = _1935;
    vec3 _1938;
    int _1940 = 0;
    for (;;)
    {
        bool _1950;
        if (_1940 < 32)
        {
            _1950 = _1940 < lightCount;
        }
        else
        {
            _1950 = false;
        }
        if (_1950)
        {
            vec3 _1955 = lightPlace[_1940].xyz - pass_TEXCOORD0;
            float _1956 = dot(_1955, _1955);
            float _1959 = lightPlace[_1940].w * lightPlace[_1940].w;
            if (_1956 < _1959)
            {
                int _1971 = int(lightColor[_1940].w) & 3;
                vec3 _1984;
                if (_1971 >= 2)
                {
                    _1984 = _1955 + (lightSide[_1940].xyz * clamp((-dot(_1955, lightSide[_1940].xyz)) / max(dot(lightSide[_1940].xyz, lightSide[_1940].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1984 = _1955;
                }
                float _1985 = dot(_1984, _1984);
                vec3 _1988 = _1984 * inversesqrt(max(_1985, 9.9999999747524270787835121154785e-07));
                float _1989 = _1956 / _1959;
                float _1992 = clamp(1.0 - (_1989 * _1989), 0.0, 1.0);
                float _1998 = (_1992 * _1992) / max(_1985, max(lightAim[_1940].w * lightAim[_1940].w, 0.00999999977648258209228515625));
                float _2022;
                if (_1971 == 1)
                {
                    float _2010 = clamp((dot(-_1988, lightAim[_1940].xyz) - lightSide[_1940].x) * lightSide[_1940].y, 0.0, 1.0);
                    _2022 = _1998 * (_2010 * _2010);
                }
                else
                {
                    float _2021;
                    if (_1971 == 2)
                    {
                        _2021 = _1998 * clamp(-dot(_1988, lightAim[_1940].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2021 = _1998;
                    }
                    _2022 = _2021;
                }
                bvec3 _2031 = bvec3((int(lightColor[_1940].w) & 64) != 0);
                vec3 _2036 = normalize(_1988 + _856);
                vec3 _2037 = cross(_952, _2036);
                float _2039 = clamp(dot(_1988, _2036), 0.0, 1.0);
                float _2042 = clamp(dot(_952, _2036), 0.0, 1.0) * _979;
                float _2046 = _979 / (dot(_2037, _2037) + (_2042 * _2042));
                vec3 _2058 = (min(lightColor[_1940].xyz * _2022, vec3(1000.0)) * clamp(dot(_952, _1988), 0.0, 1.0)) * (vec3(_2031.x ? vec3(0.0).x : _968.x, _2031.y ? vec3(0.0).y : _968.y, _2031.z ? vec3(0.0).z : _968.z) + (_975 * min((_2046 * _2046) / (max(_2039 * _2039, 0.100000001490116119384765625) * ((_979 * 4.0) + 2.0)), 64.0)));
                bool _2064;
                if (lightColor[_1940].w >= 128.0)
                {
                    _2064 = any(greaterThan(_2058, vec3(0.0)));
                }
                else
                {
                    _2064 = false;
                }
                vec3 _2193;
                if (_2064)
                {
                    float _2068 = max(length(_1955), 0.001000000047497451305389404296875);
                    vec3 _2070 = _1955 / vec3(_2068);
                    float _2075 = max(max(lightAim[_1940].w, 0.0199999995529651641845703125) / _2068, 0.00200000009499490261077880859375);
                    float _2077;
                    _2077 = 1.0;
                    float _2078;
                    int _2080 = 0;
                    for (;;)
                    {
                        bool _2090;
                        if (_2080 < 16)
                        {
                            _2090 = _2080 < capsuleCount;
                        }
                        else
                        {
                            _2090 = false;
                        }
                        if (_2090)
                        {
                            vec3 _2095 = capsuleBodies[_2080].xyz - pass_TEXCOORD0;
                            vec3 _2099 = _2095 - (_2070 * clamp(dot(_2095, _2070), 0.0, _2068));
                            if (dot(_2099, _2099) > (capsuleParts[_2080].z * capsuleParts[_2080].z))
                            {
                                _2078 = _2077;
                                int _2081 = _2080 + 1;
                                _2077 = _2078;
                                _2080 = _2081;
                                continue;
                            }
                            int _2109 = int(capsuleParts[_2080].x);
                            int _2112 = int(capsuleParts[_2080].y);
                            float _2114;
                            _2114 = _2077;
                            float _2115;
                            int _2117 = _2109;
                            for (;;)
                            {
                                bool _2126;
                                if (_2117 < (_2109 + _2112))
                                {
                                    _2126 = _2117 < 96;
                                }
                                else
                                {
                                    _2126 = false;
                                }
                                if (_2126)
                                {
                                    float _2191;
                                    do
                                    {
                                        vec3 _2134 = capsuleFrom[_2117].xyz - pass_TEXCOORD0;
                                        vec3 _2138 = capsuleTo[_2117].xyz - capsuleFrom[_2117].xyz;
                                        float _2140 = max(dot(_2138, _2138), 9.9999999392252902907785028219223e-09);
                                        float _2141 = dot(_2070, _2138);
                                        float _2143 = dot(_2138, _2134);
                                        float _2145 = _2140 - (_2141 * _2141);
                                        vec3 _2150 = _2134 + (_2138 * clamp((-_2143) / _2140, 0.0, 1.0));
                                        if (dot(_2150, _2150) < ((2.25 * capsuleFrom[_2117].w) * capsuleFrom[_2117].w))
                                        {
                                            _2191 = 1.0;
                                            break;
                                        }
                                        float _2166;
                                        if (_2145 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2166 = clamp(((dot(_2070, _2134) * _2140) - (_2141 * _2143)) / _2145, 0.0, _2068);
                                        }
                                        else
                                        {
                                            _2166 = 0.0;
                                        }
                                        vec3 _2172 = _2134 + (_2138 * clamp(((_2141 * _2166) - _2143) / _2140, 0.0, 1.0));
                                        float _2174 = clamp(dot(_2070, _2172), 0.0, _2068);
                                        float _2175 = max(_2174, capsuleFrom[_2117].w);
                                        float _2179 = length(_2172 - (_2070 * _2174)) / _2175;
                                        float _2180 = capsuleFrom[_2117].w / _2175;
                                        _2191 = 1.0 - clamp((min(_2179 + _2180, _2075) - max(_2179 - _2180, -_2075)) / (2.0 * _2075), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2115 = _2114 * _2191;
                                    _2114 = _2115;
                                    _2117++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2078 = _2114;
                            int _2081 = _2080 + 1;
                            _2077 = _2078;
                            _2080 = _2081;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2193 = _2058 * _2077;
                }
                else
                {
                    _2193 = _2058;
                }
                _1938 = _1937 + _2193;
            }
            else
            {
                _1938 = _1937;
            }
            _1937 = _1938;
            _1940++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2213;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2206 = textureLod(texture5, _816, _323).xyz;
        _2213 = surfaceGlow.xyz * (_2206 * ((_2206 * ((_2206 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2213 = surfaceGlow.xyz;
    }
    vec3 _2217 = (_1937 + _2213) * exposure;
    vec3 _2292;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2292 = _2217;
            break;
        }
        vec3 _2227 = pass_TEXCOORD0 - viewPos;
        float _2229 = max(length(_2227), 0.001000000047497451305389404296875);
        float _2231 = dot(_2227, _329) / _2229;
        float _2234 = airAhead * airAhead;
        float _2240 = inversesqrt(max((1.0 + _2234) - ((2.0 * airAhead) * _2231), 9.9999997473787516355514526367188e-05));
        float _2269 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2272 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2273 = _2272 - _2269;
        float _2287;
        if (abs(_2273) > 0.001000000047497451305389404296875)
        {
            _2287 = (exp(-_2269) - exp(-_2272)) / _2273;
        }
        else
        {
            _2287 = exp(-_2269);
        }
        _2292 = mix(((airEven * (1.0 + (_2231 * _2231))) + (airForward * ((((1.0 - _2234) * _2240) * _2240) * _2240))) + airAround, _2217, exp((-airHides) * (_2229 * _2287)));
        break;
    } while(false);
    vec3 _2330;
    if (isUnbounded != 0)
    {
        _2330 = _2292;
    }
    else
    {
        vec3 _2329;
        do
        {
            float _2305 = max(_2292.x, max(_2292.y, _2292.z));
            if (_2305 < 0.7599999904632568359375)
            {
                _2329 = _2292;
                break;
            }
            float _2311 = 1.0 - (0.0576000027358531951904296875 / (_2305 + (-0.519999980926513671875)));
            _2329 = mix(mix(vec3(_2311), (_2292 * _2311) / vec3(_2305), vec3(1.0 / ((0.1500000059604644775390625 * (_2305 - _2311)) + 1.0))), mix(_2292, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2292, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2292)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2330 = _2329;
    }
    bool _2335;
    vec3 _2353;
    do
    {
        _2335 = mistAhead.w <= 0.0;
        if (_2335)
        {
            _2353 = viewPos;
            break;
        }
        vec3 _2340 = pass_TEXCOORD0 - mistEye;
        _2353 = mistEye + (_2340 * min(1.0 / max(dot(_2340, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2425;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2425 = _2330;
            break;
        }
        vec3 _2361 = pass_TEXCOORD0 - _2353;
        float _2366 = sqrt(dot(_2361, _2361) * dot(_329.xz, _329.xz));
        float _2375;
        if (_2366 > 9.9999997473787516355514526367188e-05)
        {
            _2375 = clamp(dot(_2361.xz, _329.xz) / _2366, 0.0, 1.0);
        }
        else
        {
            _2375 = 0.0;
        }
        float _2402 = max((_2353.y - fogFloor) * fogThinning, -4.0);
        float _2405 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2406 = _2405 - _2402;
        float _2420;
        if (abs(_2406) > 0.001000000047497451305389404296875)
        {
            _2420 = (exp(-_2402) - exp(-_2405)) / _2406;
        }
        else
        {
            _2420 = exp(-_2402);
        }
        _2425 = mix(mix(fogColor, fogSunColor, vec3(_2375)) + (fogGlow * pow(clamp(dot(normalize(_2361), _329), 0.0, 1.0), 12.0)), _2330, vec3(exp(((-fogThickness) * length(_2361)) * _2420)));
        break;
    } while(false);
    vec3 _2559;
    do
    {
        if (_2335)
        {
            _2559 = _2425;
            break;
        }
        vec3 _2432 = pass_TEXCOORD0 - mistEye;
        float _2436 = dot(_2432, mistAhead.xyz);
        vec2 _2450 = vec2(0.5) + ((vec2(dot(_2432, mistAcross.xyz), dot(_2432, mistUpward.xyz)) * 0.5) / vec2(max(_2436, 9.9999997473787516355514526367188e-05)));
        float _2458 = sqrt(clamp(_2436 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2461 = floor(_2458 + (-0.5));
        float _2462 = (_2458 - 1.0) - _2461;
        float _2463 = _2461 - 1.0;
        vec4 _2488;
        do
        {
            if (_2463 < 0.0)
            {
                _2488 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2478 = mistTile.xy * 0.5;
            _2488 = textureLod(mistMap, (vec2(_2463 - mistTile.z * trunc(_2463 / mistTile.z), floor(_2463 / mistTile.z)) + clamp(_2450, _2478, vec2(1.0) - _2478)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2489 = 0.5 - _2462;
        float _2495 = min(_2461 + 1.0, mistUpward.w - 1.0);
        vec4 _2520;
        do
        {
            if (_2495 < 0.0)
            {
                _2520 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2510 = mistTile.xy * 0.5;
            _2520 = textureLod(mistMap, (vec2(_2495 - mistTile.z * trunc(_2495 / mistTile.z), floor(_2495 / mistTile.z)) + clamp(_2450, _2510, vec2(1.0) - _2510)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2521 = 0.5 + _2462;
        vec4 _2549;
        do
        {
            if (_2461 < 0.0)
            {
                _2549 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2539 = mistTile.xy * 0.5;
            _2549 = textureLod(mistMap, (vec2(_2461 - mistTile.z * trunc(_2461 / mistTile.z), floor(_2461 / mistTile.z)) + clamp(_2450, _2539, vec2(1.0) - _2539)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2554 = ((_2488 * ((0.5 * _2489) * _2489)) + (_2549 * (0.75 - (_2462 * _2462)))) + (_2520 * ((0.5 * _2521) * _2521));
        _2559 = (_2425 * _2554.w) + _2554.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2559, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _845.w);
    gl_FragDepth = _760;
}
