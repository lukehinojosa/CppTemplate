// Made from lit_plain_rooms_capsules_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. 655534587b63cf40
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

vec3 _272;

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
    vec3 _1000;
    float _1001;
    if (surfaceWetness > 0.0)
    {
        vec3 _958 = pass_TEXCOORD0 * 9.0;
        float _959 = _958.x;
        float _960 = _958.z;
        float _968 = _958.y;
        float _993 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_959 + (2.099999904632568359375 * sin(_960 * 0.699999988079071044921875))) + sin((_960 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_959 * 0.800000011920928955078125) + _968)))) + (0.5 * sin(((_959 + _960) * 2.900000095367431640625) + (_968 * 2.0)))) * 0.01200000010430812835693359375)));
        _1000 = _851 * mix(1.0, 0.5, _993 * (1.0 - _871));
        _1001 = mix(_887, min(_887, 0.180000007152557373046875), _993);
    }
    else
    {
        _1000 = _851;
        _1001 = _887;
    }
    float _1002 = clamp(_1001, 0.07999999821186065673828125, 1.0);
    vec3 _1003 = dFdx(_952);
    vec3 _1004 = dFdy(_952);
    float _1009 = _1002 * _1002;
    float _1015 = sqrt(sqrt(clamp((_1009 * _1009) + min(0.25 * (dot(_1003, _1003) + dot(_1004, _1004)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1017 = _1000 * (1.0 - _871);
    vec3 _1024 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1000, vec3(_871));
    float _1027 = _1015 * _1015;
    float _1028 = max(_1027, 0.02999999932944774627685546875);
    vec3 _1029 = _952 * _952;
    float _1035 = _1029.x;
    float _1042 = _1029.y;
    float _1050 = _1029.z;
    vec3 _1053 = (((ambientCube[int(_952.x < 0.0)] * _1035) + (ambientCube[(_952.y < 0.0) ? 3 : 2] * _1042)) + (ambientCube[(_952.z < 0.0) ? 5 : 4] * _1050)).xyz;
    float _1101;
    vec3 _1102;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1062 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1067 = _326 * _326;
        vec3 _1095 = ((_1062 * _1062) * bakedRange) * clamp(_1053 / max((((ambientCube[int(_326.x < 0.0)] * _1067.x) + (ambientCube[(_326.y < 0.0) ? 3 : 2] * _1067.y)) + (ambientCube[(_326.z < 0.0) ? 5 : 4] * _1067.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1101 = clamp(dot(_1095, vec3(0.333000004291534423828125)) / max(dot(_1053, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1102 = _1095;
    }
    else
    {
        _1101 = 1.0;
        _1102 = _1053;
    }
    vec3 _1108 = reflect(-_856, _952);
    vec4 _1110 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1015) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1111 = _1110.x;
    vec2 _1121 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1111 * _1111, exp2((-9.27999973297119140625) * max(dot(_952, _856), 0.001000000047497451305389404296875))) * _1111) + _1110.y)) + _1110.zw;
    float _1132;
    _1132 = 0.0;
    float _1133;
    int _1135 = 0;
    for (;;)
    {
        bool _1145;
        if (_1135 < 16)
        {
            _1145 = _1135 < capsuleCount;
        }
        else
        {
            _1145 = false;
        }
        if (_1145)
        {
            vec3 _1150 = capsuleBodies[_1135].xyz - pass_TEXCOORD0;
            if (dot(_1150, _1150) > (capsuleBodies[_1135].w * capsuleBodies[_1135].w))
            {
                _1133 = _1132;
                int _1136 = _1135 + 1;
                _1132 = _1133;
                _1135 = _1136;
                continue;
            }
            int _1160 = int(capsuleParts[_1135].x);
            int _1163 = int(capsuleParts[_1135].y);
            float _1165;
            _1165 = _1132;
            float _1166;
            int _1168 = _1160;
            for (;;)
            {
                bool _1177;
                if (_1168 < (_1160 + _1163))
                {
                    _1177 = _1168 < 96;
                }
                else
                {
                    _1177 = false;
                }
                if (_1177)
                {
                    vec3 _1187 = ((capsuleFrom[_1168].xyz + capsuleTo[_1168].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1187, _1187) < (capsuleTo[_1168].w * capsuleTo[_1168].w))
                    {
                        vec3 _1196 = capsuleFrom[_1168].xyz - pass_TEXCOORD0;
                        vec3 _1197 = capsuleTo[_1168].xyz - pass_TEXCOORD0;
                        vec3 _1198 = _1197 - _1196;
                        float _1200 = max(dot(_1198, _1198), 9.9999999392252902907785028219223e-09);
                        float _1203 = (-dot(_1196, _1198)) / _1200;
                        vec3 _1206 = _1196 + (_1198 * clamp(_1203, 0.0, 1.0));
                        float _1208 = max(length(_1206), capsuleFrom[_1168].w);
                        float _1213 = inversesqrt(_1200);
                        vec3 _1214 = _1198 * _1213;
                        float _1216 = max(length(_1196), capsuleFrom[_1168].w);
                        float _1218 = max(length(_1197), capsuleFrom[_1168].w);
                        float _1244 = capsuleTo[_1168].w - ((0.5 * _1200) * _1213);
                        _1166 = _1165 + ((clamp((((dot(_952, _1196) / _1216) + (dot(_952, _1197) / _1218)) + ((2.0 * dot(_952, _1206)) / _1208)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1208) * _1208) / max(_1244 * _1244, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1168].w * capsuleFrom[_1168].w) / (_1208 * _1208)) + (((0.6366198062896728515625 * capsuleFrom[_1168].w) / max(length(_1196 + (_1198 * _1203)), capsuleFrom[_1168].w)) * abs((dot(_1197, _1214) / _1218) - (dot(_1196, _1214) / _1216)))));
                    }
                    else
                    {
                        _1166 = _1165;
                    }
                    _1165 = _1166;
                    _1168++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1133 = _1165;
            int _1136 = _1135 + 1;
            _1132 = _1133;
            _1135 = _1136;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1258 = (_897 * mix(surfaceRaise.y, 1.0, _759)) * exp(-_1132);
    vec3 _1457;
    do
    {
        vec3 _1404;
        bool _1405;
        int _1263 = 0;
        for (;;)
        {
            bool _1274;
            if (_1263 < 4)
            {
                _1274 = _1263 < roomCount;
            }
            else
            {
                _1274 = false;
            }
            if (_1274)
            {
                bool _1290;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1263].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1290 = all(lessThan(pass_TEXCOORD0, roomHigh[_1263].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1290 = false;
                }
                if (_1290)
                {
                    float _1297 = _1108.x;
                    float _1304;
                    if (_1297 < 0.0)
                    {
                        _1304 = min(_1297, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1304 = max(_1297, 9.9999997473787516355514526367188e-06);
                    }
                    float _1305 = _1108.y;
                    float _1312;
                    if (_1305 < 0.0)
                    {
                        _1312 = min(_1305, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1312 = max(_1305, 9.9999997473787516355514526367188e-06);
                    }
                    float _1313 = _1108.z;
                    float _1320;
                    if (_1313 < 0.0)
                    {
                        _1320 = min(_1313, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1320 = max(_1313, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1321 = vec3(_1304, _1312, _1320);
                    vec3 _1329 = max((roomLow[_1263].xyz - pass_TEXCOORD0) / _1321, (roomHigh[_1263].xyz - pass_TEXCOORD0) / _1321);
                    vec3 _1342 = normalize((pass_TEXCOORD0 + (_1321 * max(min(_1329.x, min(_1329.y, _1329.z)), 0.0))) - roomPlace[_1263].xyz);
                    float _1346 = exp2(-floor((clamp((_1015 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1352 = reflectionSize * _1346;
                    vec3 _1362 = _1342 / vec3((abs(_1342.x) + abs(_1342.y)) + abs(_1342.z));
                    vec2 _1380;
                    if (_1362.y >= 0.0)
                    {
                        _1380 = _1362.xz;
                    }
                    else
                    {
                        _1380 = (vec2(1.0) - abs(_1362.zx)) * vec2((_1362.x < 0.0) ? (-1.0) : 1.0, (_1362.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1404 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1346), float(_1263)) + ((((((_1380 * 0.5) + vec2(0.5)) * (_1352 - 2.0)) + vec2(1.0)) / vec2(_1352)) * _1346)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1101, clamp(_1015 * 2.0, 0.0, 1.0));
                    _1405 = true;
                    break;
                }
                _1263++;
                continue;
            }
            else
            {
                _1404 = _272;
                _1405 = false;
                break;
            }
        }
        if (_1405)
        {
            _1457 = _1404;
            break;
        }
        vec3 _1455;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1414 = _1108 * _1108;
                _1455 = (((ambientCube[int(_1108.x < 0.0)] * _1414.x) + (ambientCube[(_1108.y < 0.0) ? 3 : 2] * _1414.y)) + (ambientCube[(_1108.z < 0.0) ? 5 : 4] * _1414.z)).xyz;
                break;
            }
            float _1443 = _1108.y;
            _1455 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1443, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1027, 0.0199999995529651641845703125 + _1027, _1443)));
            break;
        } while(false);
        _1457 = _1455 * _1101;
        break;
    } while(false);
    vec3 _1460 = (((_1102 * (1.0 + surfaceMoreSky)) * _1017) + (_1457 * ((_1024 * _1121.x) + vec3(_1121.y * clamp(50.0 * _1024.y, 0.0, 1.0))))) * _1258;
    vec3 _1492;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1466 = -_952;
        _1492 = _1460 + ((((((ambientCube[int(_1466.x < 0.0)] * _1035) + (ambientCube[(_1466.y < 0.0) ? 3 : 2] * _1042)) + (ambientCube[(_1466.z < 0.0) ? 5 : 4] * _1050)).xyz * surfaceGlow.w) * _1017) * _1258);
    }
    else
    {
        _1492 = _1460;
    }
    vec3 _1984;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1507;
        int _1512;
        float _1738;
        do
        {
            _1507 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1508 = dFdx(_1507);
            vec3 _1509 = dFdy(_1507);
            vec3 _1510 = _1507 + _758;
            _1512 = shadowsEnabled;
            if (_1512 == 0)
            {
                _1738 = 0.0;
                break;
            }
            if (_331 <= 0.0)
            {
                _1738 = 1.0;
                break;
            }
            float _1519 = _1510.z;
            if (_1519 > 1.0)
            {
                _1738 = 0.0;
                break;
            }
            float _1526 = 1.0 - (32.0 * shadowTexel);
            vec2 _1530 = _1510.xy - vec2(0.5);
            vec2 _1535 = abs((_1530 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1539 = max(_1535.x, _1535.y) * 2.0;
            bool _1546;
            if (_1539 >= _1526)
            {
                _1546 = shadowCount > 1;
            }
            else
            {
                _1546 = false;
            }
            int _1547 = int(_1546);
            bool _1548 = false;
            bool _1549 = true;
            float _1565;
            if (!_1546)
            {
                _1565 = _1539;
            }
            else
            {
                vec2 _1560 = abs((_1530 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1565 = max(_1560.x, _1560.y) * 2.0;
            }
            if (_1565 >= _1526)
            {
                _1738 = 0.0;
                break;
            }
            float _1574 = _1508.x;
            float _1575 = _1509.y;
            float _1577 = _1508.y;
            float _1578 = _1509.x;
            float _1581 = _1508.z;
            float _1583 = _1509.z;
            vec3 _1613 = vec3(_1508.xy * shadowAreas[_1547].x, _1581);
            vec3 _1618 = vec3(_1509.xy * shadowAreas[_1547].x, _1583);
            int _1621 = 0;
            int _1622 = 0;
            float _1628 = shadowTexel * 0.75;
            float _1629 = _1519 - ((shadowTexelDepth / shadowAreas[_1547].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_331 * _331, 1.0)) / _331, ((length(vec2((_1581 * _1575) - (_1577 * _1583), (_1574 * _1583) - (_1581 * _1578))) / max(abs((_1574 * _1575) - (_1577 * _1578)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1635 = abs(_1613.xy) + abs(_1618.xy);
            float _1639 = max(max(_1635.x, _1635.y), 1.0000000116860974230803549289703e-07);
            float _1642 = min(1.0, (10.0 * shadowTexel) / _1639);
            float _1643 = 0.560000002384185791015625 * _1642;
            vec3 _1644 = _1613 * _1643;
            float _1645 = 0.189999997615814208984375 * _1642;
            vec3 _1646 = _1613 * _1645;
            vec3 _1647 = _1618 * _1643;
            vec3 _1648 = _1618 * _1645;
            float _1650 = shadowTexel * (-0.75);
            vec3 _1652 = (_1646 + _1647) + vec3(_1650, _1650, 0.0);
            vec2 _1656 = vec2(float(_1547 - 2 * (_1547 / 2)), 0.0) + vec3(((_1530 * shadowAreas[_1547].x) + vec2(0.5)) + shadowAreas[_1547].yz, _1629).xy;
            vec3 _1669 = (_1644 - _1648) + vec3(_1628, _1650, 0.0);
            vec3 _1683 = (_1648 - _1644) + vec3(_1650, _1628, 0.0);
            vec3 _1697 = (vec3(_1628, _1628, 0.0) - _1646) - _1647;
            float _1710 = 2.5 * shadowTexel;
            float _1721 = clamp(((((((textureLod(shadowMap, vec3((_1656 + _1652.xy) * shadowSpace, _1629 + min(_1652.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1656 + _1669.xy) * shadowSpace, _1629 + min(_1669.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1656 + _1683.xy) * shadowSpace, _1629 + min(_1683.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1656 + _1697.xy) * shadowSpace, _1629 + min(_1697.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1710 / clamp(1.5 * _1639, shadowTexel * 0.3125, _1710), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1722 = 2;
            int _1723 = 1;
            float _1737;
            if ((_1546 ? 2 : 1) < shadowCount)
            {
                _1737 = 1.0 - _1721;
            }
            else
            {
                _1737 = (1.0 - _1721) * clamp((_1526 - _1565) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1738 = _1737;
            break;
        } while(false);
        float _1739 = 1.0 - _1738;
        bool _1746;
        if (_1512 != 0)
        {
            _1746 = shadowCount == 0;
        }
        else
        {
            _1746 = true;
        }
        bool _1752;
        if (!_1746)
        {
            _1752 = _1507.z > 1.0;
        }
        else
        {
            _1752 = true;
        }
        bool _1777;
        if (!_1752)
        {
            int _1758 = shadowCount - 1;
            vec2 _1767 = abs(((_1507.xy - vec2(0.5)) * shadowAreas[_1758].x) + shadowAreas[_1758].yz);
            _1777 = (max(_1767.x, _1767.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1777 = true;
        }
        float _1901;
        if (_1777)
        {
            float _1783 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1785;
            _1785 = 1.0;
            float _1786;
            int _1788 = 0;
            for (;;)
            {
                bool _1798;
                if (_1788 < 16)
                {
                    _1798 = _1788 < capsuleCount;
                }
                else
                {
                    _1798 = false;
                }
                if (_1798)
                {
                    vec3 _1803 = capsuleBodies[_1788].xyz - pass_TEXCOORD0;
                    vec3 _1807 = _1803 - (_330 * clamp(dot(_1803, _330), 0.0, 10000.0));
                    if (dot(_1807, _1807) > (capsuleParts[_1788].z * capsuleParts[_1788].z))
                    {
                        _1786 = _1785;
                        int _1789 = _1788 + 1;
                        _1785 = _1786;
                        _1788 = _1789;
                        continue;
                    }
                    int _1817 = int(capsuleParts[_1788].x);
                    int _1820 = int(capsuleParts[_1788].y);
                    float _1822;
                    _1822 = _1785;
                    float _1823;
                    int _1825 = _1817;
                    for (;;)
                    {
                        bool _1834;
                        if (_1825 < (_1817 + _1820))
                        {
                            _1834 = _1825 < 96;
                        }
                        else
                        {
                            _1834 = false;
                        }
                        if (_1834)
                        {
                            float _1899;
                            do
                            {
                                vec3 _1842 = capsuleFrom[_1825].xyz - pass_TEXCOORD0;
                                vec3 _1846 = capsuleTo[_1825].xyz - capsuleFrom[_1825].xyz;
                                float _1848 = max(dot(_1846, _1846), 9.9999999392252902907785028219223e-09);
                                float _1849 = dot(_330, _1846);
                                float _1851 = dot(_1846, _1842);
                                float _1853 = _1848 - (_1849 * _1849);
                                vec3 _1858 = _1842 + (_1846 * clamp((-_1851) / _1848, 0.0, 1.0));
                                if (dot(_1858, _1858) < ((2.25 * capsuleFrom[_1825].w) * capsuleFrom[_1825].w))
                                {
                                    _1899 = 1.0;
                                    break;
                                }
                                float _1874;
                                if (_1853 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1874 = clamp(((dot(_330, _1842) * _1848) - (_1849 * _1851)) / _1853, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1874 = 0.0;
                                }
                                vec3 _1880 = _1842 + (_1846 * clamp(((_1849 * _1874) - _1851) / _1848, 0.0, 1.0));
                                float _1882 = clamp(dot(_330, _1880), 0.0, 10000.0);
                                float _1883 = max(_1882, capsuleFrom[_1825].w);
                                float _1887 = length(_1880 - (_330 * _1882)) / _1883;
                                float _1888 = capsuleFrom[_1825].w / _1883;
                                _1899 = 1.0 - clamp((min(_1887 + _1888, _1783) - max(_1887 - _1888, -_1783)) / (2.0 * _1783), 0.0, 1.0);
                                break;
                            } while(false);
                            _1823 = _1822 * _1899;
                            _1822 = _1823;
                            _1825++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1786 = _1822;
                    int _1789 = _1788 + 1;
                    _1785 = _1786;
                    _1788 = _1789;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1901 = _1739 * _1785;
        }
        else
        {
            _1901 = _1739;
        }
        float _1903 = dot(_952, _330);
        vec3 _1906 = normalize(_330 + _856);
        vec3 _1907 = cross(_952, _1906);
        float _1909 = clamp(dot(_330, _1906), 0.0, 1.0);
        float _1912 = clamp(dot(_952, _1906), 0.0, 1.0) * _1028;
        float _1916 = _1028 / (dot(_1907, _1907) + (_1912 * _1912));
        float _1980;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1980 = 1.0;
                break;
            }
            vec2 _1957 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1959 = abs(_1957 - vec2(0.5));
            _1980 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1957, 0.0).x, clamp((0.5 - max(_1959.x, _1959.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1984 = _1492 + ((((sunColor * clamp(_1903, 0.0, 1.0)) * (_1017 + (_1024 * min((_1916 * _1916) / (max(_1909 * _1909, 0.100000001490116119384765625) * ((_1028 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1017) * (surfaceGlow.w * clamp(-_1903, 0.0, 1.0)))) * ((_1901 * _757) * _1980));
    }
    else
    {
        _1984 = _1492;
    }
    vec3 _1986;
    _1986 = _1984;
    vec3 _1987;
    int _1989 = 0;
    for (;;)
    {
        bool _1999;
        if (_1989 < 32)
        {
            _1999 = _1989 < lightCount;
        }
        else
        {
            _1999 = false;
        }
        if (_1999)
        {
            vec3 _2004 = lightPlace[_1989].xyz - pass_TEXCOORD0;
            float _2005 = dot(_2004, _2004);
            float _2008 = lightPlace[_1989].w * lightPlace[_1989].w;
            if (_2005 < _2008)
            {
                int _2020 = int(lightColor[_1989].w) & 3;
                vec3 _2033;
                if (_2020 >= 2)
                {
                    _2033 = _2004 + (lightSide[_1989].xyz * clamp((-dot(_2004, lightSide[_1989].xyz)) / max(dot(lightSide[_1989].xyz, lightSide[_1989].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2033 = _2004;
                }
                float _2034 = dot(_2033, _2033);
                vec3 _2037 = _2033 * inversesqrt(max(_2034, 9.9999999747524270787835121154785e-07));
                float _2038 = _2005 / _2008;
                float _2041 = clamp(1.0 - (_2038 * _2038), 0.0, 1.0);
                float _2047 = (_2041 * _2041) / max(_2034, max(lightAim[_1989].w * lightAim[_1989].w, 0.00999999977648258209228515625));
                float _2071;
                if (_2020 == 1)
                {
                    float _2059 = clamp((dot(-_2037, lightAim[_1989].xyz) - lightSide[_1989].x) * lightSide[_1989].y, 0.0, 1.0);
                    _2071 = _2047 * (_2059 * _2059);
                }
                else
                {
                    float _2070;
                    if (_2020 == 2)
                    {
                        _2070 = _2047 * clamp(-dot(_2037, lightAim[_1989].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2070 = _2047;
                    }
                    _2071 = _2070;
                }
                bvec3 _2080 = bvec3((int(lightColor[_1989].w) & 64) != 0);
                vec3 _2085 = normalize(_2037 + _856);
                vec3 _2086 = cross(_952, _2085);
                float _2088 = clamp(dot(_2037, _2085), 0.0, 1.0);
                float _2091 = clamp(dot(_952, _2085), 0.0, 1.0) * _1028;
                float _2095 = _1028 / (dot(_2086, _2086) + (_2091 * _2091));
                vec3 _2107 = (min(lightColor[_1989].xyz * _2071, vec3(1000.0)) * clamp(dot(_952, _2037), 0.0, 1.0)) * (vec3(_2080.x ? vec3(0.0).x : _1017.x, _2080.y ? vec3(0.0).y : _1017.y, _2080.z ? vec3(0.0).z : _1017.z) + (_1024 * min((_2095 * _2095) / (max(_2088 * _2088, 0.100000001490116119384765625) * ((_1028 * 4.0) + 2.0)), 64.0)));
                bool _2113;
                if (lightColor[_1989].w >= 128.0)
                {
                    _2113 = any(greaterThan(_2107, vec3(0.0)));
                }
                else
                {
                    _2113 = false;
                }
                vec3 _2242;
                if (_2113)
                {
                    float _2117 = max(length(_2004), 0.001000000047497451305389404296875);
                    vec3 _2119 = _2004 / vec3(_2117);
                    float _2124 = max(max(lightAim[_1989].w, 0.0199999995529651641845703125) / _2117, 0.00200000009499490261077880859375);
                    float _2126;
                    _2126 = 1.0;
                    float _2127;
                    int _2129 = 0;
                    for (;;)
                    {
                        bool _2139;
                        if (_2129 < 16)
                        {
                            _2139 = _2129 < capsuleCount;
                        }
                        else
                        {
                            _2139 = false;
                        }
                        if (_2139)
                        {
                            vec3 _2144 = capsuleBodies[_2129].xyz - pass_TEXCOORD0;
                            vec3 _2148 = _2144 - (_2119 * clamp(dot(_2144, _2119), 0.0, _2117));
                            if (dot(_2148, _2148) > (capsuleParts[_2129].z * capsuleParts[_2129].z))
                            {
                                _2127 = _2126;
                                int _2130 = _2129 + 1;
                                _2126 = _2127;
                                _2129 = _2130;
                                continue;
                            }
                            int _2158 = int(capsuleParts[_2129].x);
                            int _2161 = int(capsuleParts[_2129].y);
                            float _2163;
                            _2163 = _2126;
                            float _2164;
                            int _2166 = _2158;
                            for (;;)
                            {
                                bool _2175;
                                if (_2166 < (_2158 + _2161))
                                {
                                    _2175 = _2166 < 96;
                                }
                                else
                                {
                                    _2175 = false;
                                }
                                if (_2175)
                                {
                                    float _2240;
                                    do
                                    {
                                        vec3 _2183 = capsuleFrom[_2166].xyz - pass_TEXCOORD0;
                                        vec3 _2187 = capsuleTo[_2166].xyz - capsuleFrom[_2166].xyz;
                                        float _2189 = max(dot(_2187, _2187), 9.9999999392252902907785028219223e-09);
                                        float _2190 = dot(_2119, _2187);
                                        float _2192 = dot(_2187, _2183);
                                        float _2194 = _2189 - (_2190 * _2190);
                                        vec3 _2199 = _2183 + (_2187 * clamp((-_2192) / _2189, 0.0, 1.0));
                                        if (dot(_2199, _2199) < ((2.25 * capsuleFrom[_2166].w) * capsuleFrom[_2166].w))
                                        {
                                            _2240 = 1.0;
                                            break;
                                        }
                                        float _2215;
                                        if (_2194 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2215 = clamp(((dot(_2119, _2183) * _2189) - (_2190 * _2192)) / _2194, 0.0, _2117);
                                        }
                                        else
                                        {
                                            _2215 = 0.0;
                                        }
                                        vec3 _2221 = _2183 + (_2187 * clamp(((_2190 * _2215) - _2192) / _2189, 0.0, 1.0));
                                        float _2223 = clamp(dot(_2119, _2221), 0.0, _2117);
                                        float _2224 = max(_2223, capsuleFrom[_2166].w);
                                        float _2228 = length(_2221 - (_2119 * _2223)) / _2224;
                                        float _2229 = capsuleFrom[_2166].w / _2224;
                                        _2240 = 1.0 - clamp((min(_2228 + _2229, _2124) - max(_2228 - _2229, -_2124)) / (2.0 * _2124), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2164 = _2163 * _2240;
                                    _2163 = _2164;
                                    _2166++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2127 = _2163;
                            int _2130 = _2129 + 1;
                            _2126 = _2127;
                            _2129 = _2130;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2242 = _2107 * _2126;
                }
                else
                {
                    _2242 = _2107;
                }
                _1987 = _1986 + _2242;
            }
            else
            {
                _1987 = _1986;
            }
            _1986 = _1987;
            _1989++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2262;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2255 = textureLod(texture5, _816, _323).xyz;
        _2262 = surfaceGlow.xyz * (_2255 * ((_2255 * ((_2255 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2262 = surfaceGlow.xyz;
    }
    vec3 _2266 = (_1986 + _2262) * exposure;
    vec3 _2341;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2341 = _2266;
            break;
        }
        vec3 _2276 = pass_TEXCOORD0 - viewPos;
        float _2278 = max(length(_2276), 0.001000000047497451305389404296875);
        float _2280 = dot(_2276, _329) / _2278;
        float _2283 = airAhead * airAhead;
        float _2289 = inversesqrt(max((1.0 + _2283) - ((2.0 * airAhead) * _2280), 9.9999997473787516355514526367188e-05));
        float _2318 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2321 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2322 = _2321 - _2318;
        float _2336;
        if (abs(_2322) > 0.001000000047497451305389404296875)
        {
            _2336 = (exp(-_2318) - exp(-_2321)) / _2322;
        }
        else
        {
            _2336 = exp(-_2318);
        }
        _2341 = mix(((airEven * (1.0 + (_2280 * _2280))) + (airForward * ((((1.0 - _2283) * _2289) * _2289) * _2289))) + airAround, _2266, exp((-airHides) * (_2278 * _2336)));
        break;
    } while(false);
    vec3 _2379;
    if (isUnbounded != 0)
    {
        _2379 = _2341;
    }
    else
    {
        vec3 _2378;
        do
        {
            float _2354 = max(_2341.x, max(_2341.y, _2341.z));
            if (_2354 < 0.7599999904632568359375)
            {
                _2378 = _2341;
                break;
            }
            float _2360 = 1.0 - (0.0576000027358531951904296875 / (_2354 + (-0.519999980926513671875)));
            _2378 = mix(mix(vec3(_2360), (_2341 * _2360) / vec3(_2354), vec3(1.0 / ((0.1500000059604644775390625 * (_2354 - _2360)) + 1.0))), mix(_2341, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2341, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2341)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2379 = _2378;
    }
    vec3 _2451;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2451 = _2379;
            break;
        }
        vec3 _2387 = pass_TEXCOORD0 - viewPos;
        float _2392 = sqrt(dot(_2387, _2387) * dot(_329.xz, _329.xz));
        float _2401;
        if (_2392 > 9.9999997473787516355514526367188e-05)
        {
            _2401 = clamp(dot(_2387.xz, _329.xz) / _2392, 0.0, 1.0);
        }
        else
        {
            _2401 = 0.0;
        }
        float _2428 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2431 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2432 = _2431 - _2428;
        float _2446;
        if (abs(_2432) > 0.001000000047497451305389404296875)
        {
            _2446 = (exp(-_2428) - exp(-_2431)) / _2432;
        }
        else
        {
            _2446 = exp(-_2428);
        }
        _2451 = mix(mix(fogColor, fogSunColor, vec3(_2401)) + (fogGlow * pow(clamp(dot(normalize(_2387), _329), 0.0, 1.0), 12.0)), _2379, vec3(exp(((-fogThickness) * length(_2387)) * _2446)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2451, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _845.w);
    gl_FragDepth = _760;
}
