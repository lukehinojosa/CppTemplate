// Made from lit_plain_rooms_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. d504a05279e423fc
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

vec3 _251;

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
    float _881 = _877 * mix(surfaceRaise.y, 1.0, _739);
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
    vec3 _1260;
    do
    {
        vec3 _1207;
        bool _1208;
        int _1066 = 0;
        for (;;)
        {
            bool _1077;
            if (_1066 < 4)
            {
                _1077 = _1066 < roomCount;
            }
            else
            {
                _1077 = false;
            }
            if (_1077)
            {
                bool _1093;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1066].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1093 = all(lessThan(pass_TEXCOORD0, roomHigh[_1066].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1093 = false;
                }
                if (_1093)
                {
                    float _1100 = _1039.x;
                    float _1107;
                    if (_1100 < 0.0)
                    {
                        _1107 = min(_1100, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1107 = max(_1100, 9.9999997473787516355514526367188e-06);
                    }
                    float _1108 = _1039.y;
                    float _1115;
                    if (_1108 < 0.0)
                    {
                        _1115 = min(_1108, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1115 = max(_1108, 9.9999997473787516355514526367188e-06);
                    }
                    float _1116 = _1039.z;
                    float _1123;
                    if (_1116 < 0.0)
                    {
                        _1123 = min(_1116, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1123 = max(_1116, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1124 = vec3(_1107, _1115, _1123);
                    vec3 _1132 = max((roomLow[_1066].xyz - pass_TEXCOORD0) / _1124, (roomHigh[_1066].xyz - pass_TEXCOORD0) / _1124);
                    vec3 _1145 = normalize((pass_TEXCOORD0 + (_1124 * max(min(_1132.x, min(_1132.y, _1132.z)), 0.0))) - roomPlace[_1066].xyz);
                    float _1149 = exp2(-floor((clamp((_946 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1155 = reflectionSize * _1149;
                    vec3 _1165 = _1145 / vec3((abs(_1145.x) + abs(_1145.y)) + abs(_1145.z));
                    vec2 _1183;
                    if (_1165.y >= 0.0)
                    {
                        _1183 = _1165.xz;
                    }
                    else
                    {
                        _1183 = (vec2(1.0) - abs(_1165.zx)) * vec2((_1165.x < 0.0) ? (-1.0) : 1.0, (_1165.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1207 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1149), float(_1066)) + ((((((_1183 * 0.5) + vec2(0.5)) * (_1155 - 2.0)) + vec2(1.0)) / vec2(_1155)) * _1149)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1032, clamp(_946 * 2.0, 0.0, 1.0));
                    _1208 = true;
                    break;
                }
                _1066++;
                continue;
            }
            else
            {
                _1207 = _251;
                _1208 = false;
                break;
            }
        }
        if (_1208)
        {
            _1260 = _1207;
            break;
        }
        vec3 _1258;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1217 = _1039 * _1039;
                _1258 = (((ambientCube[int(_1039.x < 0.0)] * _1217.x) + (ambientCube[(_1039.y < 0.0) ? 3 : 2] * _1217.y)) + (ambientCube[(_1039.z < 0.0) ? 5 : 4] * _1217.z)).xyz;
                break;
            }
            float _1246 = _1039.y;
            _1258 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1246, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _958, 0.0199999995529651641845703125 + _958, _1246)));
            break;
        } while(false);
        _1260 = _1258 * _1032;
        break;
    } while(false);
    vec3 _1263 = (((_1033 * (1.0 + surfaceMoreSky)) * _948) + (_1260 * ((_955 * _1052.x) + vec3(_1052.y * clamp(50.0 * _955.y, 0.0, 1.0))))) * _881;
    vec3 _1295;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1269 = -_932;
        _1295 = _1263 + ((((((ambientCube[int(_1269.x < 0.0)] * _966) + (ambientCube[(_1269.y < 0.0) ? 3 : 2] * _973)) + (ambientCube[(_1269.z < 0.0) ? 5 : 4] * _981)).xyz * surfaceGlow.w) * _948) * _881);
    }
    else
    {
        _1295 = _1263;
    }
    vec3 _1625;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1541;
        do
        {
            vec3 _1310 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1311 = dFdx(_1310);
            vec3 _1312 = dFdy(_1310);
            vec3 _1313 = _1310 + _738;
            if (shadowsEnabled == 0)
            {
                _1541 = 0.0;
                break;
            }
            if (_311 <= 0.0)
            {
                _1541 = 1.0;
                break;
            }
            float _1322 = _1313.z;
            if (_1322 > 1.0)
            {
                _1541 = 0.0;
                break;
            }
            float _1329 = 1.0 - (32.0 * shadowTexel);
            vec2 _1333 = _1313.xy - vec2(0.5);
            vec2 _1338 = abs((_1333 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1342 = max(_1338.x, _1338.y) * 2.0;
            bool _1349;
            if (_1342 >= _1329)
            {
                _1349 = shadowCount > 1;
            }
            else
            {
                _1349 = false;
            }
            int _1350 = int(_1349);
            bool _1351 = false;
            bool _1352 = true;
            float _1368;
            if (!_1349)
            {
                _1368 = _1342;
            }
            else
            {
                vec2 _1363 = abs((_1333 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1368 = max(_1363.x, _1363.y) * 2.0;
            }
            if (_1368 >= _1329)
            {
                _1541 = 0.0;
                break;
            }
            float _1377 = _1311.x;
            float _1378 = _1312.y;
            float _1380 = _1311.y;
            float _1381 = _1312.x;
            float _1384 = _1311.z;
            float _1386 = _1312.z;
            vec3 _1416 = vec3(_1311.xy * shadowAreas[_1350].x, _1384);
            vec3 _1421 = vec3(_1312.xy * shadowAreas[_1350].x, _1386);
            int _1424 = 0;
            int _1425 = 0;
            float _1431 = shadowTexel * 0.75;
            float _1432 = _1322 - ((shadowTexelDepth / shadowAreas[_1350].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_311 * _311, 1.0)) / _311, ((length(vec2((_1384 * _1378) - (_1380 * _1386), (_1377 * _1386) - (_1384 * _1381))) / max(abs((_1377 * _1378) - (_1380 * _1381)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1438 = abs(_1416.xy) + abs(_1421.xy);
            float _1442 = max(max(_1438.x, _1438.y), 1.0000000116860974230803549289703e-07);
            float _1445 = min(1.0, (10.0 * shadowTexel) / _1442);
            float _1446 = 0.560000002384185791015625 * _1445;
            vec3 _1447 = _1416 * _1446;
            float _1448 = 0.189999997615814208984375 * _1445;
            vec3 _1449 = _1416 * _1448;
            vec3 _1450 = _1421 * _1446;
            vec3 _1451 = _1421 * _1448;
            float _1453 = shadowTexel * (-0.75);
            vec3 _1455 = (_1449 + _1450) + vec3(_1453, _1453, 0.0);
            vec2 _1459 = vec2(float(_1350 - 2 * (_1350 / 2)), 0.0) + vec3(((_1333 * shadowAreas[_1350].x) + vec2(0.5)) + shadowAreas[_1350].yz, _1432).xy;
            vec3 _1472 = (_1447 - _1451) + vec3(_1431, _1453, 0.0);
            vec3 _1486 = (_1451 - _1447) + vec3(_1453, _1431, 0.0);
            vec3 _1500 = (vec3(_1431, _1431, 0.0) - _1449) - _1450;
            float _1513 = 2.5 * shadowTexel;
            float _1524 = clamp(((((((textureLod(shadowMap, vec3((_1459 + _1455.xy) * shadowSpace, _1432 + min(_1455.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1459 + _1472.xy) * shadowSpace, _1432 + min(_1472.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1459 + _1486.xy) * shadowSpace, _1432 + min(_1486.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1459 + _1500.xy) * shadowSpace, _1432 + min(_1500.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1513 / clamp(1.5 * _1442, shadowTexel * 0.3125, _1513), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1525 = 2;
            int _1526 = 1;
            float _1540;
            if ((_1349 ? 2 : 1) < shadowCount)
            {
                _1540 = 1.0 - _1524;
            }
            else
            {
                _1540 = (1.0 - _1524) * clamp((_1329 - _1368) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1541 = _1540;
            break;
        } while(false);
        float _1544 = dot(_932, _310);
        vec3 _1547 = normalize(_310 + _836);
        vec3 _1548 = cross(_932, _1547);
        float _1550 = clamp(dot(_310, _1547), 0.0, 1.0);
        float _1553 = clamp(dot(_932, _1547), 0.0, 1.0) * _959;
        float _1557 = _959 / (dot(_1548, _1548) + (_1553 * _1553));
        float _1621;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1621 = 1.0;
                break;
            }
            vec2 _1598 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1600 = abs(_1598 - vec2(0.5));
            _1621 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1598, 0.0).x, clamp((0.5 - max(_1600.x, _1600.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1625 = _1295 + ((((sunColor * clamp(_1544, 0.0, 1.0)) * (_948 + (_955 * min((_1557 * _1557) / (max(_1550 * _1550, 0.100000001490116119384765625) * ((_959 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _948) * (surfaceGlow.w * clamp(-_1544, 0.0, 1.0)))) * (((1.0 - _1541) * _737) * _1621));
    }
    else
    {
        _1625 = _1295;
    }
    vec3 _1627;
    _1627 = _1625;
    vec3 _1628;
    int _1630 = 0;
    for (;;)
    {
        bool _1640;
        if (_1630 < 32)
        {
            _1640 = _1630 < lightCount;
        }
        else
        {
            _1640 = false;
        }
        if (_1640)
        {
            vec3 _1645 = lightPlace[_1630].xyz - pass_TEXCOORD0;
            float _1646 = dot(_1645, _1645);
            float _1649 = lightPlace[_1630].w * lightPlace[_1630].w;
            if (_1646 < _1649)
            {
                int _1661 = int(lightColor[_1630].w) & 3;
                vec3 _1674;
                if (_1661 >= 2)
                {
                    _1674 = _1645 + (lightSide[_1630].xyz * clamp((-dot(_1645, lightSide[_1630].xyz)) / max(dot(lightSide[_1630].xyz, lightSide[_1630].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1674 = _1645;
                }
                float _1675 = dot(_1674, _1674);
                vec3 _1678 = _1674 * inversesqrt(max(_1675, 9.9999999747524270787835121154785e-07));
                float _1679 = _1646 / _1649;
                float _1682 = clamp(1.0 - (_1679 * _1679), 0.0, 1.0);
                float _1688 = (_1682 * _1682) / max(_1675, max(lightAim[_1630].w * lightAim[_1630].w, 0.00999999977648258209228515625));
                float _1712;
                if (_1661 == 1)
                {
                    float _1700 = clamp((dot(-_1678, lightAim[_1630].xyz) - lightSide[_1630].x) * lightSide[_1630].y, 0.0, 1.0);
                    _1712 = _1688 * (_1700 * _1700);
                }
                else
                {
                    float _1711;
                    if (_1661 == 2)
                    {
                        _1711 = _1688 * clamp(-dot(_1678, lightAim[_1630].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1711 = _1688;
                    }
                    _1712 = _1711;
                }
                bvec3 _1721 = bvec3((int(lightColor[_1630].w) & 64) != 0);
                vec3 _1726 = normalize(_1678 + _836);
                vec3 _1727 = cross(_932, _1726);
                float _1729 = clamp(dot(_1678, _1726), 0.0, 1.0);
                float _1732 = clamp(dot(_932, _1726), 0.0, 1.0) * _959;
                float _1736 = _959 / (dot(_1727, _1727) + (_1732 * _1732));
                _1628 = _1627 + ((min(lightColor[_1630].xyz * _1712, vec3(1000.0)) * clamp(dot(_932, _1678), 0.0, 1.0)) * (vec3(_1721.x ? vec3(0.0).x : _948.x, _1721.y ? vec3(0.0).y : _948.y, _1721.z ? vec3(0.0).z : _948.z) + (_955 * min((_1736 * _1736) / (max(_1729 * _1729, 0.100000001490116119384765625) * ((_959 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1628 = _1627;
            }
            _1627 = _1628;
            _1630++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1768;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1761 = textureLod(texture5, _796, _303).xyz;
        _1768 = surfaceGlow.xyz * (_1761 * ((_1761 * ((_1761 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1768 = surfaceGlow.xyz;
    }
    vec3 _1772 = (_1627 + _1768) * exposure;
    vec3 _1847;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1847 = _1772;
            break;
        }
        vec3 _1782 = pass_TEXCOORD0 - viewPos;
        float _1784 = max(length(_1782), 0.001000000047497451305389404296875);
        float _1786 = dot(_1782, _309) / _1784;
        float _1789 = airAhead * airAhead;
        float _1795 = inversesqrt(max((1.0 + _1789) - ((2.0 * airAhead) * _1786), 9.9999997473787516355514526367188e-05));
        float _1824 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1827 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1828 = _1827 - _1824;
        float _1842;
        if (abs(_1828) > 0.001000000047497451305389404296875)
        {
            _1842 = (exp(-_1824) - exp(-_1827)) / _1828;
        }
        else
        {
            _1842 = exp(-_1824);
        }
        _1847 = mix(((airEven * (1.0 + (_1786 * _1786))) + (airForward * ((((1.0 - _1789) * _1795) * _1795) * _1795))) + airAround, _1772, exp((-airHides) * (_1784 * _1842)));
        break;
    } while(false);
    vec3 _1885;
    if (isUnbounded != 0)
    {
        _1885 = _1847;
    }
    else
    {
        vec3 _1884;
        do
        {
            float _1860 = max(_1847.x, max(_1847.y, _1847.z));
            if (_1860 < 0.7599999904632568359375)
            {
                _1884 = _1847;
                break;
            }
            float _1866 = 1.0 - (0.0576000027358531951904296875 / (_1860 + (-0.519999980926513671875)));
            _1884 = mix(mix(vec3(_1866), (_1847 * _1866) / vec3(_1860), vec3(1.0 / ((0.1500000059604644775390625 * (_1860 - _1866)) + 1.0))), mix(_1847, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1847, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1847)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1885 = _1884;
    }
    vec3 _1957;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1957 = _1885;
            break;
        }
        vec3 _1893 = pass_TEXCOORD0 - viewPos;
        float _1898 = sqrt(dot(_1893, _1893) * dot(_309.xz, _309.xz));
        float _1907;
        if (_1898 > 9.9999997473787516355514526367188e-05)
        {
            _1907 = clamp(dot(_1893.xz, _309.xz) / _1898, 0.0, 1.0);
        }
        else
        {
            _1907 = 0.0;
        }
        float _1934 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1937 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1938 = _1937 - _1934;
        float _1952;
        if (abs(_1938) > 0.001000000047497451305389404296875)
        {
            _1952 = (exp(-_1934) - exp(-_1937)) / _1938;
        }
        else
        {
            _1952 = exp(-_1934);
        }
        _1957 = mix(mix(fogColor, fogSunColor, vec3(_1907)) + (fogGlow * pow(clamp(dot(normalize(_1893), _309), 0.0, 1.0), 12.0)), _1885, vec3(exp(((-fogThickness) * length(_1893)) * _1952)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1957, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _825.w);
    gl_FragDepth = _740;
}
