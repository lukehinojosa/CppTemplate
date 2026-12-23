// Made from lit_plain_capsules_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. 900d450508629a98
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
    vec3 _306;
    vec3 _309;
    vec3 _310;
    float _311;
    vec2 _269 = dFdx(pass_TEXCOORD1);
    vec2 _270 = dFdy(pass_TEXCOORD1);
    float _273 = _269.x;
    float _274 = _270.y;
    float _276 = _269.y;
    float _277 = _270.x;
    float _282 = max(sqrt(abs((_273 * _274) - (_276 * _277))), 9.9999999392252902907785028219223e-09);
    float _287 = max(log2(_282 * surfaceRaise.w), 0.0);
    vec2 _294 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_282 * 1.5)))));
    float _299 = fract(52.98291778564453125 * fract(dot(_294 - vec2(4096.0) * trunc(_294 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _303 = floor(max(_287 - 0.5, 0.0) + _299);
    float _737;
    vec3 _738;
    float _739;
    float _740;
    vec2 _741;
    do
    {
        _306 = normalize(pass_TEXCOORD3);
        float _307 = length(pass_TEXCOORD6);
        _309 = sunDirection;
        _310 = normalize(_309);
        _311 = dot(_310, _306);
        float _317 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _307);
        vec3 _319 = pass_TEXCOORD6 / vec3(_307);
        float _320 = dot(_319, _306);
        float _321 = max(_320, 0.119999997317790985107421875);
        float _326 = _317 * mix(1.0, 0.4000000059604644775390625, smoothstep(3.0, 12.0, _307 / sqrt(_321)));
        float _397;
        SPIRV_CROSS_BRANCH
        if (_326 < 1.0)
        {
            vec2 _386;
            do
            {
                if (surfaceDetail.y <= 1.0)
                {
                    _386 = pass_TEXCOORD1;
                    break;
                }
                vec2 _339 = floor(pass_TEXCOORD1);
                vec4 _345 = vec4(_339, _339 + vec2(1.0));
                uvec4 _351 = uvec4(_345 - (floor(_345 / vec4(surfaceDetail.y)) * surfaceDetail.y));
                uvec4 _356 = (_351.xzxz * uvec4(2654435761u)) + (_351.yyww * uvec4(2246822519u));
                uvec4 _359 = (_356 ^ (_356 >> uvec4(15u))) * uvec4(739982445u);
                uint _375 = (2u * ((((_359.x >> 31u) + ((_359.y >> 31u) << 1u)) + ((_359.z >> 31u) << 2u)) + ((_359.w >> 31u) << 3u))) & 31u;
                _386 = ((vec2(float((825968358u >> _375) & 3u), float((259139418u >> _375) & 3u)) + pass_TEXCOORD1) - _339) * 0.25;
                break;
            } while(false);
            _397 = textureLod(texture2, _386, _303).w / max(textureLod(texture2, pass_TEXCOORD1, 20.0).w, 0.0500000007450580596923828125);
        }
        else
        {
            _397 = 1.0;
        }
        float _401 = clamp(1.0 + (1.5 * (_397 - 1.0)), 0.300000011920928955078125, 1.7000000476837158203125);
        float _402 = 1.39999997615814208984375 * _401;
        float _405 = (1.39999997615814208984375 * mix(0.75, 1.10000002384185791015625, clamp(_311, 0.0, 1.0))) * _401;
        if (_317 <= 0.0)
        {
            _737 = _405;
            _738 = vec3(0.0);
            _739 = _402;
            _740 = gl_FragCoord.z;
            _741 = pass_TEXCOORD1;
            break;
        }
        vec3 _409 = dFdx(pass_TEXCOORD0);
        vec3 _410 = dFdy(pass_TEXCOORD0);
        float _413 = surfaceRaise.x * _317;
        vec3 _417 = (_319 - (_306 * _320)) * (_413 / _321);
        float _418 = dot(_409, _409);
        float _419 = dot(_409, _410);
        float _420 = dot(_410, _410);
        float _424 = max((_418 * _420) - (_419 * _419), 1.0000000031710768509710513471353e-30);
        float _425 = dot(_417, _409);
        float _427 = dot(_417, _410);
        vec2 _437 = (_269 * (((_420 * _425) - (_419 * _427)) / _424)) + (_270 * (((_418 * _427) - (_419 * _425)) / _424));
        vec2 _444 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _449 = dot(_444, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _454 = dot(vec2(-_444.y, _444.x), pass_TEXCOORD0.xz);
        vec3 _476 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _449) + (0.100000001490116119384765625 * _454))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _449) - (0.23000000417232513427734375 * _454)) + 1.7000000476837158203125)))));
        vec3 _479 = _476 - (_306 * dot(_476, _306));
        float _480 = dot(_479, _409);
        float _482 = dot(_479, _410);
        vec2 _493 = ((_269 * (((_420 * _480) - (_419 * _482)) / _424)) + (_270 * (((_418 * _482) - (_419 * _480)) / _424))) * _317;
        float _510 = floor(max((0.5 * (max(log2(max(min(length(_269), length(_270)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _287)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _299);
        int _517 = int(max(surfaceBend.w * clamp(2.0 / _307, 0.0, 1.0), 3.0));
        float _522 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _306)) / max(_413, 9.9999997473787516355514526367188e-06), 1.0);
        float _523 = length(_437);
        float _529 = 24.0 / max((_523 + (2.0 * length(_493))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _533 = ((_523 * surfaceDetail.w) / exp2(_510)) * 1.39999997615814208984375;
        float _538 = 0.5 * float((_517 - 1) * (_517 + 2));
        float _543;
        _543 = _522;
        float _541;
        float _545;
        int _547;
        float _549;
        float _606;
        float _607;
        float _608;
        float _540 = _538;
        float _544 = _522;
        int _546 = 0;
        float _548 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_546 < _517)
            {
                vec4 _565 = textureLod(texture1, ((pass_TEXCOORD1 + (_437 * _544)) - ((_493 * _544) * _544)) / vec2(surfaceDetail.y), _510);
                _549 = clamp(sqrt((_543 - _544) * _533) - 1.0, 0.0, 1.0);
                if ((_565.w + ((_565.w * (1.0 - _565.w)) * _549)) >= _544)
                {
                    _606 = _549;
                    _607 = _565.w;
                    _608 = _544;
                    break;
                }
                vec3 _583 = min(max(vec3(_544) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _565.xyz * _529);
                _547 = _546 + 1;
                float _602;
                if (_547 < _517)
                {
                    _602 = max(_544 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_546 + 2) * (0.5 + _299)) / _540, 1.0);
                }
                else
                {
                    _602 = _544;
                }
                _545 = _544 - max(max(_583.x, max(_583.y, _583.z)), _602);
                _541 = _540 - float(_546 + 2);
                _540 = _541;
                _543 = _544;
                _544 = _545;
                _546 = _547;
                _548 = _549;
                continue;
            }
            else
            {
                _606 = _548;
                _607 = 0.0;
                _608 = 0.0;
                break;
            }
        }
        float _613;
        float _615;
        _613 = _607;
        _615 = _608;
        float _610 = _543;
        int _617 = 0;
        SPIRV_CROSS_LOOP
        for (; _617 < 2; )
        {
            float _621 = _610 + _615;
            float _622 = 0.5 * _621;
            vec4 _635 = textureLod(texture1, ((pass_TEXCOORD1 + (_437 * _622)) - ((_493 * _622) * _622)) / vec2(surfaceDetail.y), _510);
            float _636 = _635.w;
            bool _641 = (_636 + ((_636 * (1.0 - _636)) * _606)) >= _622;
            _610 = _641 ? _610 : _622;
            _613 = _641 ? _636 : _613;
            _615 = _641 ? _622 : _615;
            _617++;
            continue;
        }
        vec2 _643 = pass_TEXCOORD1 + (_437 * _615);
        float _644 = min(_613, _615);
        int _646 = max((_517 / 5), 1);
        float _710;
        do
        {
            bool _653;
            if (_311 > 0.0199999995529651641845703125)
            {
                _653 = _644 > 0.980000019073486328125;
            }
            else
            {
                _653 = true;
            }
            if (_653)
            {
                _710 = 1.0;
                break;
            }
            vec3 _657 = _310 - (_306 * _311);
            vec3 _659 = _657 * (surfaceRaise.x / _311);
            float _660 = dot(_659, _409);
            float _662 = dot(_659, _410);
            vec2 _672 = (_269 * (((_420 * _660) - (_419 * _662)) / _424)) + (_270 * (((_418 * _662) - (_419 * _660)) / _424));
            float _678 = min(1.0 - _644, (0.5 * _311) / max(length(_657), 0.00999999977648258209228515625));
            float _680;
            _680 = 0.0;
            SPIRV_CROSS_LOOP
            for (int _683 = 1; _683 <= _646; )
            {
                float _690 = (_678 * float(_683)) / float(_646);
                float _691 = _644 + _690;
                _680 = max(_680, clamp((textureLod(texture1, ((_643 + (_672 * _690)) - ((_493 * _691) * _691)) / vec2(surfaceDetail.y), _510).w - _691) * 3.0, 0.0, 1.0));
                _683++;
                continue;
            }
            _710 = 1.0 - _680;
            break;
        } while(false);
        float _722 = min(((0.5 * (_644 + _615)) * _413) / (_321 * _307), 0.89999997615814208984375);
        float _723 = 0.5 * _722;
        _737 = mix(_405, _710 * mix(surfaceRaise.y, 1.10000002384185791015625, _644), _326);
        _738 = pass_TEXCOORD7 * _723;
        _739 = mix(_402, _644, _326);
        _740 = gl_FragCoord.z + (((_723 / (1.0 - _722)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _741 = _643 - ((_493 * _615) * _615);
        break;
    } while(false);
    vec2 _796;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _796 = _741;
            break;
        }
        vec2 _749 = floor(_741);
        vec4 _755 = vec4(_749, _749 + vec2(1.0));
        uvec4 _761 = uvec4(_755 - (floor(_755 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _766 = (_761.xzxz * uvec4(2654435761u)) + (_761.yyww * uvec4(2246822519u));
        uvec4 _769 = (_766 ^ (_766 >> uvec4(15u))) * uvec4(739982445u);
        uint _785 = (2u * ((((_769.x >> 31u) + ((_769.y >> 31u) << 1u)) + ((_769.z >> 31u) << 2u)) + ((_769.w >> 31u) << 3u))) & 31u;
        _796 = ((vec2(float((825968358u >> _785) & 3u), float((259139418u >> _785) & 3u)) + _741) - _749) * 0.25;
        break;
    } while(false);
    vec4 _800 = textureLod(texture0, _796, _303);
    vec3 _805 = textureLod(texture0, _796, 20.0).xyz;
    vec4 _825 = (vec4(max(_805 + ((_800.xyz - _805) * (1.0 + clamp((_287 - 1.5) * 0.25, 0.0, 1.0))), _805 * 0.300000011920928955078125), _800.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _826 = _825.xyz;
    vec3 _831 = _826 * ((_826 * ((_826 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _836 = normalize(pass_TEXCOORD6);
    float _838 = clamp(5.0 - _287, 0.0, 1.0);
    float _851;
    if ((surfaceMaps & 1) != 0)
    {
        _851 = surfaceNumbers.x * textureLod(texture1, _796, _303).x;
    }
    else
    {
        _851 = surfaceNumbers.x;
    }
    bool _857;
    if ((surfaceMaps & 4) != 0)
    {
        _857 = _838 > 0.0;
    }
    else
    {
        _857 = false;
    }
    float _867;
    if (_857)
    {
        _867 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _796, _303).x, _838);
    }
    else
    {
        _867 = surfaceNumbers.y;
    }
    float _877;
    if ((surfaceMaps & 8) != 0)
    {
        _877 = textureLod(texture4, _796, _303).x;
    }
    else
    {
        _877 = 1.0;
    }
    bool _887;
    if ((surfaceMaps & 2) != 0)
    {
        _887 = _838 > 0.0;
    }
    else
    {
        _887 = false;
    }
    vec3 _932;
    if (_887)
    {
        float _892 = surfaceNumbers.z * _838;
        vec3 _901 = ((textureLod(texture2, _796, _303).xyz * 2.0) - vec3(1.0)) * vec3(_892, _892, 1.0);
        vec3 _902 = dFdx(pass_TEXCOORD0);
        vec3 _904 = cross(dFdy(pass_TEXCOORD0), _306);
        vec3 _905 = cross(_306, _902);
        vec3 _908 = (_904 * _273) + (_905 * _277);
        vec3 _911 = (_904 * _276) + (_905 * _274);
        float _920 = inversesqrt(max(max(dot(_908, _908), dot(_911, _911)), 9.9999996826552253889678874634872e-21)) * ((dot(_902, _904) < 0.0) ? (-1.0) : 1.0);
        _932 = normalize((((_908 * _920) * _901.x) - ((_911 * _920) * _901.y)) + (_306 * _901.z));
    }
    else
    {
        _932 = _306;
    }
    float _933 = clamp(_867, 0.07999999821186065673828125, 1.0);
    vec3 _934 = dFdx(_932);
    vec3 _935 = dFdy(_932);
    float _940 = _933 * _933;
    float _946 = sqrt(sqrt(clamp((_940 * _940) + min(0.25 * (dot(_934, _934) + dot(_935, _935)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _948 = _831 * (1.0 - _851);
    vec3 _955 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _831, vec3(_851));
    float _958 = _946 * _946;
    float _959 = max(_958, 0.02999999932944774627685546875);
    vec3 _960 = _932 * _932;
    float _966 = _960.x;
    float _973 = _960.y;
    float _981 = _960.z;
    vec3 _984 = (((ambientCube[int(_932.x < 0.0)] * _966) + (ambientCube[(_932.y < 0.0) ? 3 : 2] * _973)) + (ambientCube[(_932.z < 0.0) ? 5 : 4] * _981)).xyz;
    float _1032;
    vec3 _1033;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _993 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _998 = _306 * _306;
        vec3 _1026 = ((_993 * _993) * bakedRange) * clamp(_984 / max((((ambientCube[int(_306.x < 0.0)] * _998.x) + (ambientCube[(_306.y < 0.0) ? 3 : 2] * _998.y)) + (ambientCube[(_306.z < 0.0) ? 5 : 4] * _998.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1032 = clamp(dot(_1026, vec3(0.333000004291534423828125)) / max(dot(_984, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1033 = _1026;
    }
    else
    {
        _1032 = 1.0;
        _1033 = _984;
    }
    vec3 _1039 = reflect(-_836, _932);
    vec4 _1041 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _946) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1042 = _1041.x;
    vec2 _1052 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1042 * _1042, exp2((-9.27999973297119140625) * max(dot(_932, _836), 0.001000000047497451305389404296875))) * _1042) + _1041.y)) + _1041.zw;
    float _1063;
    _1063 = 0.0;
    float _1064;
    int _1066 = 0;
    for (;;)
    {
        bool _1076;
        if (_1066 < 16)
        {
            _1076 = _1066 < capsuleCount;
        }
        else
        {
            _1076 = false;
        }
        if (_1076)
        {
            vec3 _1081 = capsuleBodies[_1066].xyz - pass_TEXCOORD0;
            if (dot(_1081, _1081) > (capsuleBodies[_1066].w * capsuleBodies[_1066].w))
            {
                _1064 = _1063;
                int _1067 = _1066 + 1;
                _1063 = _1064;
                _1066 = _1067;
                continue;
            }
            int _1091 = int(capsuleParts[_1066].x);
            int _1094 = int(capsuleParts[_1066].y);
            float _1096;
            _1096 = _1063;
            float _1097;
            int _1099 = _1091;
            for (;;)
            {
                bool _1108;
                if (_1099 < (_1091 + _1094))
                {
                    _1108 = _1099 < 96;
                }
                else
                {
                    _1108 = false;
                }
                if (_1108)
                {
                    vec3 _1118 = ((capsuleFrom[_1099].xyz + capsuleTo[_1099].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1118, _1118) < (capsuleTo[_1099].w * capsuleTo[_1099].w))
                    {
                        vec3 _1127 = capsuleFrom[_1099].xyz - pass_TEXCOORD0;
                        vec3 _1128 = capsuleTo[_1099].xyz - pass_TEXCOORD0;
                        vec3 _1129 = _1128 - _1127;
                        float _1131 = max(dot(_1129, _1129), 9.9999999392252902907785028219223e-09);
                        float _1134 = (-dot(_1127, _1129)) / _1131;
                        vec3 _1137 = _1127 + (_1129 * clamp(_1134, 0.0, 1.0));
                        float _1139 = max(length(_1137), capsuleFrom[_1099].w);
                        float _1144 = inversesqrt(_1131);
                        vec3 _1145 = _1129 * _1144;
                        float _1147 = max(length(_1127), capsuleFrom[_1099].w);
                        float _1149 = max(length(_1128), capsuleFrom[_1099].w);
                        float _1175 = capsuleTo[_1099].w - ((0.5 * _1131) * _1144);
                        _1097 = _1096 + ((clamp((((dot(_932, _1127) / _1147) + (dot(_932, _1128) / _1149)) + ((2.0 * dot(_932, _1137)) / _1139)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1139) * _1139) / max(_1175 * _1175, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1099].w * capsuleFrom[_1099].w) / (_1139 * _1139)) + (((0.6366198062896728515625 * capsuleFrom[_1099].w) / max(length(_1127 + (_1129 * _1134)), capsuleFrom[_1099].w)) * abs((dot(_1128, _1145) / _1149) - (dot(_1127, _1145) / _1147)))));
                    }
                    else
                    {
                        _1097 = _1096;
                    }
                    _1096 = _1097;
                    _1099++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1064 = _1096;
            int _1067 = _1066 + 1;
            _1063 = _1064;
            _1066 = _1067;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1189 = (_877 * mix(surfaceRaise.y, 1.0, _739)) * exp(-_1063);
    vec3 _1239;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1198 = _1039 * _1039;
            _1239 = (((ambientCube[int(_1039.x < 0.0)] * _1198.x) + (ambientCube[(_1039.y < 0.0) ? 3 : 2] * _1198.y)) + (ambientCube[(_1039.z < 0.0) ? 5 : 4] * _1198.z)).xyz;
            break;
        }
        float _1227 = _1039.y;
        _1239 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1227, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _958, 0.0199999995529651641845703125 + _958, _1227)));
        break;
    } while(false);
    vec3 _1243 = (((_1033 * (1.0 + surfaceMoreSky)) * _948) + ((_1239 * _1032) * ((_955 * _1052.x) + vec3(_1052.y * clamp(50.0 * _955.y, 0.0, 1.0))))) * _1189;
    vec3 _1275;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1249 = -_932;
        _1275 = _1243 + ((((((ambientCube[int(_1249.x < 0.0)] * _966) + (ambientCube[(_1249.y < 0.0) ? 3 : 2] * _973)) + (ambientCube[(_1249.z < 0.0) ? 5 : 4] * _981)).xyz * surfaceGlow.w) * _948) * _1189);
    }
    else
    {
        _1275 = _1243;
    }
    vec3 _1767;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1290;
        int _1295;
        float _1521;
        do
        {
            _1290 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1291 = dFdx(_1290);
            vec3 _1292 = dFdy(_1290);
            vec3 _1293 = _1290 + _738;
            _1295 = shadowsEnabled;
            if (_1295 == 0)
            {
                _1521 = 0.0;
                break;
            }
            if (_311 <= 0.0)
            {
                _1521 = 1.0;
                break;
            }
            float _1302 = _1293.z;
            if (_1302 > 1.0)
            {
                _1521 = 0.0;
                break;
            }
            float _1309 = 1.0 - (32.0 * shadowTexel);
            vec2 _1313 = _1293.xy - vec2(0.5);
            vec2 _1318 = abs((_1313 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1322 = max(_1318.x, _1318.y) * 2.0;
            bool _1329;
            if (_1322 >= _1309)
            {
                _1329 = shadowCount > 1;
            }
            else
            {
                _1329 = false;
            }
            int _1330 = int(_1329);
            bool _1331 = false;
            bool _1332 = true;
            float _1348;
            if (!_1329)
            {
                _1348 = _1322;
            }
            else
            {
                vec2 _1343 = abs((_1313 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1348 = max(_1343.x, _1343.y) * 2.0;
            }
            if (_1348 >= _1309)
            {
                _1521 = 0.0;
                break;
            }
            float _1357 = _1291.x;
            float _1358 = _1292.y;
            float _1360 = _1291.y;
            float _1361 = _1292.x;
            float _1364 = _1291.z;
            float _1366 = _1292.z;
            vec3 _1396 = vec3(_1291.xy * shadowAreas[_1330].x, _1364);
            vec3 _1401 = vec3(_1292.xy * shadowAreas[_1330].x, _1366);
            int _1404 = 0;
            int _1405 = 0;
            float _1411 = shadowTexel * 0.75;
            float _1412 = _1302 - ((shadowTexelDepth / shadowAreas[_1330].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_311 * _311, 1.0)) / _311, ((length(vec2((_1364 * _1358) - (_1360 * _1366), (_1357 * _1366) - (_1364 * _1361))) / max(abs((_1357 * _1358) - (_1360 * _1361)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1418 = abs(_1396.xy) + abs(_1401.xy);
            float _1422 = max(max(_1418.x, _1418.y), 1.0000000116860974230803549289703e-07);
            float _1425 = min(1.0, (10.0 * shadowTexel) / _1422);
            float _1426 = 0.560000002384185791015625 * _1425;
            vec3 _1427 = _1396 * _1426;
            float _1428 = 0.189999997615814208984375 * _1425;
            vec3 _1429 = _1396 * _1428;
            vec3 _1430 = _1401 * _1426;
            vec3 _1431 = _1401 * _1428;
            float _1433 = shadowTexel * (-0.75);
            vec3 _1435 = (_1429 + _1430) + vec3(_1433, _1433, 0.0);
            vec2 _1439 = vec2(float(_1330 - 2 * (_1330 / 2)), 0.0) + vec3(((_1313 * shadowAreas[_1330].x) + vec2(0.5)) + shadowAreas[_1330].yz, _1412).xy;
            vec3 _1452 = (_1427 - _1431) + vec3(_1411, _1433, 0.0);
            vec3 _1466 = (_1431 - _1427) + vec3(_1433, _1411, 0.0);
            vec3 _1480 = (vec3(_1411, _1411, 0.0) - _1429) - _1430;
            float _1493 = 2.5 * shadowTexel;
            float _1504 = clamp(((((((textureLod(shadowMap, vec3((_1439 + _1435.xy) * shadowSpace, _1412 + min(_1435.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1439 + _1452.xy) * shadowSpace, _1412 + min(_1452.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1439 + _1466.xy) * shadowSpace, _1412 + min(_1466.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1439 + _1480.xy) * shadowSpace, _1412 + min(_1480.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1493 / clamp(1.5 * _1422, shadowTexel * 0.3125, _1493), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1505 = 2;
            int _1506 = 1;
            float _1520;
            if ((_1329 ? 2 : 1) < shadowCount)
            {
                _1520 = 1.0 - _1504;
            }
            else
            {
                _1520 = (1.0 - _1504) * clamp((_1309 - _1348) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1521 = _1520;
            break;
        } while(false);
        float _1522 = 1.0 - _1521;
        bool _1529;
        if (_1295 != 0)
        {
            _1529 = shadowCount == 0;
        }
        else
        {
            _1529 = true;
        }
        bool _1535;
        if (!_1529)
        {
            _1535 = _1290.z > 1.0;
        }
        else
        {
            _1535 = true;
        }
        bool _1560;
        if (!_1535)
        {
            int _1541 = shadowCount - 1;
            vec2 _1550 = abs(((_1290.xy - vec2(0.5)) * shadowAreas[_1541].x) + shadowAreas[_1541].yz);
            _1560 = (max(_1550.x, _1550.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1560 = true;
        }
        float _1684;
        if (_1560)
        {
            float _1566 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1568;
            _1568 = 1.0;
            float _1569;
            int _1571 = 0;
            for (;;)
            {
                bool _1581;
                if (_1571 < 16)
                {
                    _1581 = _1571 < capsuleCount;
                }
                else
                {
                    _1581 = false;
                }
                if (_1581)
                {
                    vec3 _1586 = capsuleBodies[_1571].xyz - pass_TEXCOORD0;
                    vec3 _1590 = _1586 - (_310 * clamp(dot(_1586, _310), 0.0, 10000.0));
                    if (dot(_1590, _1590) > (capsuleParts[_1571].z * capsuleParts[_1571].z))
                    {
                        _1569 = _1568;
                        int _1572 = _1571 + 1;
                        _1568 = _1569;
                        _1571 = _1572;
                        continue;
                    }
                    int _1600 = int(capsuleParts[_1571].x);
                    int _1603 = int(capsuleParts[_1571].y);
                    float _1605;
                    _1605 = _1568;
                    float _1606;
                    int _1608 = _1600;
                    for (;;)
                    {
                        bool _1617;
                        if (_1608 < (_1600 + _1603))
                        {
                            _1617 = _1608 < 96;
                        }
                        else
                        {
                            _1617 = false;
                        }
                        if (_1617)
                        {
                            float _1682;
                            do
                            {
                                vec3 _1625 = capsuleFrom[_1608].xyz - pass_TEXCOORD0;
                                vec3 _1629 = capsuleTo[_1608].xyz - capsuleFrom[_1608].xyz;
                                float _1631 = max(dot(_1629, _1629), 9.9999999392252902907785028219223e-09);
                                float _1632 = dot(_310, _1629);
                                float _1634 = dot(_1629, _1625);
                                float _1636 = _1631 - (_1632 * _1632);
                                vec3 _1641 = _1625 + (_1629 * clamp((-_1634) / _1631, 0.0, 1.0));
                                if (dot(_1641, _1641) < ((2.25 * capsuleFrom[_1608].w) * capsuleFrom[_1608].w))
                                {
                                    _1682 = 1.0;
                                    break;
                                }
                                float _1657;
                                if (_1636 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1657 = clamp(((dot(_310, _1625) * _1631) - (_1632 * _1634)) / _1636, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1657 = 0.0;
                                }
                                vec3 _1663 = _1625 + (_1629 * clamp(((_1632 * _1657) - _1634) / _1631, 0.0, 1.0));
                                float _1665 = clamp(dot(_310, _1663), 0.0, 10000.0);
                                float _1666 = max(_1665, capsuleFrom[_1608].w);
                                float _1670 = length(_1663 - (_310 * _1665)) / _1666;
                                float _1671 = capsuleFrom[_1608].w / _1666;
                                _1682 = 1.0 - clamp((min(_1670 + _1671, _1566) - max(_1670 - _1671, -_1566)) / (2.0 * _1566), 0.0, 1.0);
                                break;
                            } while(false);
                            _1606 = _1605 * _1682;
                            _1605 = _1606;
                            _1608++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1569 = _1605;
                    int _1572 = _1571 + 1;
                    _1568 = _1569;
                    _1571 = _1572;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1684 = _1522 * _1568;
        }
        else
        {
            _1684 = _1522;
        }
        float _1686 = dot(_932, _310);
        vec3 _1689 = normalize(_310 + _836);
        vec3 _1690 = cross(_932, _1689);
        float _1692 = clamp(dot(_310, _1689), 0.0, 1.0);
        float _1695 = clamp(dot(_932, _1689), 0.0, 1.0) * _959;
        float _1699 = _959 / (dot(_1690, _1690) + (_1695 * _1695));
        float _1763;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1763 = 1.0;
                break;
            }
            vec2 _1740 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1742 = abs(_1740 - vec2(0.5));
            _1763 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1740, 0.0).x, clamp((0.5 - max(_1742.x, _1742.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1767 = _1275 + ((((sunColor * clamp(_1686, 0.0, 1.0)) * (_948 + (_955 * min((_1699 * _1699) / (max(_1692 * _1692, 0.100000001490116119384765625) * ((_959 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _948) * (surfaceGlow.w * clamp(-_1686, 0.0, 1.0)))) * ((_1684 * _737) * _1763));
    }
    else
    {
        _1767 = _1275;
    }
    vec3 _1769;
    _1769 = _1767;
    vec3 _1770;
    int _1772 = 0;
    for (;;)
    {
        bool _1782;
        if (_1772 < 32)
        {
            _1782 = _1772 < lightCount;
        }
        else
        {
            _1782 = false;
        }
        if (_1782)
        {
            vec3 _1787 = lightPlace[_1772].xyz - pass_TEXCOORD0;
            float _1788 = dot(_1787, _1787);
            float _1791 = lightPlace[_1772].w * lightPlace[_1772].w;
            if (_1788 < _1791)
            {
                int _1803 = int(lightColor[_1772].w) & 3;
                vec3 _1816;
                if (_1803 >= 2)
                {
                    _1816 = _1787 + (lightSide[_1772].xyz * clamp((-dot(_1787, lightSide[_1772].xyz)) / max(dot(lightSide[_1772].xyz, lightSide[_1772].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1816 = _1787;
                }
                float _1817 = dot(_1816, _1816);
                vec3 _1820 = _1816 * inversesqrt(max(_1817, 9.9999999747524270787835121154785e-07));
                float _1821 = _1788 / _1791;
                float _1824 = clamp(1.0 - (_1821 * _1821), 0.0, 1.0);
                float _1830 = (_1824 * _1824) / max(_1817, max(lightAim[_1772].w * lightAim[_1772].w, 0.00999999977648258209228515625));
                float _1854;
                if (_1803 == 1)
                {
                    float _1842 = clamp((dot(-_1820, lightAim[_1772].xyz) - lightSide[_1772].x) * lightSide[_1772].y, 0.0, 1.0);
                    _1854 = _1830 * (_1842 * _1842);
                }
                else
                {
                    float _1853;
                    if (_1803 == 2)
                    {
                        _1853 = _1830 * clamp(-dot(_1820, lightAim[_1772].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1853 = _1830;
                    }
                    _1854 = _1853;
                }
                bvec3 _1863 = bvec3((int(lightColor[_1772].w) & 64) != 0);
                vec3 _1868 = normalize(_1820 + _836);
                vec3 _1869 = cross(_932, _1868);
                float _1871 = clamp(dot(_1820, _1868), 0.0, 1.0);
                float _1874 = clamp(dot(_932, _1868), 0.0, 1.0) * _959;
                float _1878 = _959 / (dot(_1869, _1869) + (_1874 * _1874));
                vec3 _1890 = (min(lightColor[_1772].xyz * _1854, vec3(1000.0)) * clamp(dot(_932, _1820), 0.0, 1.0)) * (vec3(_1863.x ? vec3(0.0).x : _948.x, _1863.y ? vec3(0.0).y : _948.y, _1863.z ? vec3(0.0).z : _948.z) + (_955 * min((_1878 * _1878) / (max(_1871 * _1871, 0.100000001490116119384765625) * ((_959 * 4.0) + 2.0)), 64.0)));
                bool _1896;
                if (lightColor[_1772].w >= 128.0)
                {
                    _1896 = any(greaterThan(_1890, vec3(0.0)));
                }
                else
                {
                    _1896 = false;
                }
                vec3 _2025;
                if (_1896)
                {
                    float _1900 = max(length(_1787), 0.001000000047497451305389404296875);
                    vec3 _1902 = _1787 / vec3(_1900);
                    float _1907 = max(max(lightAim[_1772].w, 0.0199999995529651641845703125) / _1900, 0.00200000009499490261077880859375);
                    float _1909;
                    _1909 = 1.0;
                    float _1910;
                    int _1912 = 0;
                    for (;;)
                    {
                        bool _1922;
                        if (_1912 < 16)
                        {
                            _1922 = _1912 < capsuleCount;
                        }
                        else
                        {
                            _1922 = false;
                        }
                        if (_1922)
                        {
                            vec3 _1927 = capsuleBodies[_1912].xyz - pass_TEXCOORD0;
                            vec3 _1931 = _1927 - (_1902 * clamp(dot(_1927, _1902), 0.0, _1900));
                            if (dot(_1931, _1931) > (capsuleParts[_1912].z * capsuleParts[_1912].z))
                            {
                                _1910 = _1909;
                                int _1913 = _1912 + 1;
                                _1909 = _1910;
                                _1912 = _1913;
                                continue;
                            }
                            int _1941 = int(capsuleParts[_1912].x);
                            int _1944 = int(capsuleParts[_1912].y);
                            float _1946;
                            _1946 = _1909;
                            float _1947;
                            int _1949 = _1941;
                            for (;;)
                            {
                                bool _1958;
                                if (_1949 < (_1941 + _1944))
                                {
                                    _1958 = _1949 < 96;
                                }
                                else
                                {
                                    _1958 = false;
                                }
                                if (_1958)
                                {
                                    float _2023;
                                    do
                                    {
                                        vec3 _1966 = capsuleFrom[_1949].xyz - pass_TEXCOORD0;
                                        vec3 _1970 = capsuleTo[_1949].xyz - capsuleFrom[_1949].xyz;
                                        float _1972 = max(dot(_1970, _1970), 9.9999999392252902907785028219223e-09);
                                        float _1973 = dot(_1902, _1970);
                                        float _1975 = dot(_1970, _1966);
                                        float _1977 = _1972 - (_1973 * _1973);
                                        vec3 _1982 = _1966 + (_1970 * clamp((-_1975) / _1972, 0.0, 1.0));
                                        if (dot(_1982, _1982) < ((2.25 * capsuleFrom[_1949].w) * capsuleFrom[_1949].w))
                                        {
                                            _2023 = 1.0;
                                            break;
                                        }
                                        float _1998;
                                        if (_1977 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1998 = clamp(((dot(_1902, _1966) * _1972) - (_1973 * _1975)) / _1977, 0.0, _1900);
                                        }
                                        else
                                        {
                                            _1998 = 0.0;
                                        }
                                        vec3 _2004 = _1966 + (_1970 * clamp(((_1973 * _1998) - _1975) / _1972, 0.0, 1.0));
                                        float _2006 = clamp(dot(_1902, _2004), 0.0, _1900);
                                        float _2007 = max(_2006, capsuleFrom[_1949].w);
                                        float _2011 = length(_2004 - (_1902 * _2006)) / _2007;
                                        float _2012 = capsuleFrom[_1949].w / _2007;
                                        _2023 = 1.0 - clamp((min(_2011 + _2012, _1907) - max(_2011 - _2012, -_1907)) / (2.0 * _1907), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1947 = _1946 * _2023;
                                    _1946 = _1947;
                                    _1949++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1910 = _1946;
                            int _1913 = _1912 + 1;
                            _1909 = _1910;
                            _1912 = _1913;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2025 = _1890 * _1909;
                }
                else
                {
                    _2025 = _1890;
                }
                _1770 = _1769 + _2025;
            }
            else
            {
                _1770 = _1769;
            }
            _1769 = _1770;
            _1772++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2045;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2038 = textureLod(texture5, _796, _303).xyz;
        _2045 = surfaceGlow.xyz * (_2038 * ((_2038 * ((_2038 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2045 = surfaceGlow.xyz;
    }
    vec3 _2049 = (_1769 + _2045) * exposure;
    vec3 _2124;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2124 = _2049;
            break;
        }
        vec3 _2059 = pass_TEXCOORD0 - viewPos;
        float _2061 = max(length(_2059), 0.001000000047497451305389404296875);
        float _2063 = dot(_2059, _309) / _2061;
        float _2066 = airAhead * airAhead;
        float _2072 = inversesqrt(max((1.0 + _2066) - ((2.0 * airAhead) * _2063), 9.9999997473787516355514526367188e-05));
        float _2101 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2104 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2105 = _2104 - _2101;
        float _2119;
        if (abs(_2105) > 0.001000000047497451305389404296875)
        {
            _2119 = (exp(-_2101) - exp(-_2104)) / _2105;
        }
        else
        {
            _2119 = exp(-_2101);
        }
        _2124 = mix(((airEven * (1.0 + (_2063 * _2063))) + (airForward * ((((1.0 - _2066) * _2072) * _2072) * _2072))) + airAround, _2049, exp((-airHides) * (_2061 * _2119)));
        break;
    } while(false);
    vec3 _2162;
    if (isUnbounded != 0)
    {
        _2162 = _2124;
    }
    else
    {
        vec3 _2161;
        do
        {
            float _2137 = max(_2124.x, max(_2124.y, _2124.z));
            if (_2137 < 0.7599999904632568359375)
            {
                _2161 = _2124;
                break;
            }
            float _2143 = 1.0 - (0.0576000027358531951904296875 / (_2137 + (-0.519999980926513671875)));
            _2161 = mix(mix(vec3(_2143), (_2124 * _2143) / vec3(_2137), vec3(1.0 / ((0.1500000059604644775390625 * (_2137 - _2143)) + 1.0))), mix(_2124, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2124, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2124)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2162 = _2161;
    }
    vec3 _2234;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2234 = _2162;
            break;
        }
        vec3 _2170 = pass_TEXCOORD0 - viewPos;
        float _2175 = sqrt(dot(_2170, _2170) * dot(_309.xz, _309.xz));
        float _2184;
        if (_2175 > 9.9999997473787516355514526367188e-05)
        {
            _2184 = clamp(dot(_2170.xz, _309.xz) / _2175, 0.0, 1.0);
        }
        else
        {
            _2184 = 0.0;
        }
        float _2211 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2214 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2215 = _2214 - _2211;
        float _2229;
        if (abs(_2215) > 0.001000000047497451305389404296875)
        {
            _2229 = (exp(-_2211) - exp(-_2214)) / _2215;
        }
        else
        {
            _2229 = exp(-_2211);
        }
        _2234 = mix(mix(fogColor, fogSunColor, vec3(_2184)) + (fogGlow * pow(clamp(dot(normalize(_2170), _309), 0.0, 1.0), 12.0)), _2162, vec3(exp(((-fogThickness) * length(_2170)) * _2229)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2234, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _825.w);
    gl_FragDepth = _740;
}
