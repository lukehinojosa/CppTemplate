// Made from lit_plain_mist_rooms_capsules_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. 9f4e8c2bd1191075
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

vec3 _280;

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
    vec3 _335;
    vec3 _338;
    vec3 _339;
    float _340;
    vec2 _298 = dFdx(pass_TEXCOORD1);
    vec2 _299 = dFdy(pass_TEXCOORD1);
    float _302 = _298.x;
    float _303 = _299.y;
    float _305 = _298.y;
    float _306 = _299.x;
    float _311 = max(sqrt(abs((_302 * _303) - (_305 * _306))), 9.9999999392252902907785028219223e-09);
    float _316 = max(log2(_311 * surfaceRaise.w), 0.0);
    vec2 _323 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_311 * 1.5)))));
    float _328 = fract(52.98291778564453125 * fract(dot(_323 - vec2(4096.0) * trunc(_323 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _332 = floor(max(_316 - 0.5, 0.0) + _328);
    float _766;
    vec3 _767;
    float _768;
    float _769;
    vec2 _770;
    do
    {
        _335 = normalize(pass_TEXCOORD3);
        float _336 = length(pass_TEXCOORD6);
        _338 = sunDirection;
        _339 = normalize(_338);
        _340 = dot(_339, _335);
        float _346 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _336);
        vec3 _348 = pass_TEXCOORD6 / vec3(_336);
        float _349 = dot(_348, _335);
        float _350 = max(_349, 0.119999997317790985107421875);
        float _355 = _346 * mix(1.0, 0.4000000059604644775390625, smoothstep(3.0, 12.0, _336 / sqrt(_350)));
        float _426;
        SPIRV_CROSS_BRANCH
        if (_355 < 1.0)
        {
            vec2 _415;
            do
            {
                if (surfaceDetail.y <= 1.0)
                {
                    _415 = pass_TEXCOORD1;
                    break;
                }
                vec2 _368 = floor(pass_TEXCOORD1);
                vec4 _374 = vec4(_368, _368 + vec2(1.0));
                uvec4 _380 = uvec4(_374 - (floor(_374 / vec4(surfaceDetail.y)) * surfaceDetail.y));
                uvec4 _385 = (_380.xzxz * uvec4(2654435761u)) + (_380.yyww * uvec4(2246822519u));
                uvec4 _388 = (_385 ^ (_385 >> uvec4(15u))) * uvec4(739982445u);
                uint _404 = (2u * ((((_388.x >> 31u) + ((_388.y >> 31u) << 1u)) + ((_388.z >> 31u) << 2u)) + ((_388.w >> 31u) << 3u))) & 31u;
                _415 = ((vec2(float((825968358u >> _404) & 3u), float((259139418u >> _404) & 3u)) + pass_TEXCOORD1) - _368) * 0.25;
                break;
            } while(false);
            _426 = textureLod(texture2, _415, _332).w / max(textureLod(texture2, pass_TEXCOORD1, 20.0).w, 0.0500000007450580596923828125);
        }
        else
        {
            _426 = 1.0;
        }
        float _430 = clamp(1.0 + (1.5 * (_426 - 1.0)), 0.300000011920928955078125, 1.7000000476837158203125);
        float _431 = 1.39999997615814208984375 * _430;
        float _434 = (1.39999997615814208984375 * mix(0.75, 1.10000002384185791015625, clamp(_340, 0.0, 1.0))) * _430;
        if (_346 <= 0.0)
        {
            _766 = _434;
            _767 = vec3(0.0);
            _768 = _431;
            _769 = gl_FragCoord.z;
            _770 = pass_TEXCOORD1;
            break;
        }
        vec3 _438 = dFdx(pass_TEXCOORD0);
        vec3 _439 = dFdy(pass_TEXCOORD0);
        float _442 = surfaceRaise.x * _346;
        vec3 _446 = (_348 - (_335 * _349)) * (_442 / _350);
        float _447 = dot(_438, _438);
        float _448 = dot(_438, _439);
        float _449 = dot(_439, _439);
        float _453 = max((_447 * _449) - (_448 * _448), 1.0000000031710768509710513471353e-30);
        float _454 = dot(_446, _438);
        float _456 = dot(_446, _439);
        vec2 _466 = (_298 * (((_449 * _454) - (_448 * _456)) / _453)) + (_299 * (((_447 * _456) - (_448 * _454)) / _453));
        vec2 _473 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _478 = dot(_473, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _483 = dot(vec2(-_473.y, _473.x), pass_TEXCOORD0.xz);
        vec3 _505 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _478) + (0.100000001490116119384765625 * _483))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _478) - (0.23000000417232513427734375 * _483)) + 1.7000000476837158203125)))));
        vec3 _508 = _505 - (_335 * dot(_505, _335));
        float _509 = dot(_508, _438);
        float _511 = dot(_508, _439);
        vec2 _522 = ((_298 * (((_449 * _509) - (_448 * _511)) / _453)) + (_299 * (((_447 * _511) - (_448 * _509)) / _453))) * _346;
        float _539 = floor(max((0.5 * (max(log2(max(min(length(_298), length(_299)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _316)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _328);
        int _546 = int(max(surfaceBend.w * clamp(2.0 / _336, 0.0, 1.0), 3.0));
        float _551 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _335)) / max(_442, 9.9999997473787516355514526367188e-06), 1.0);
        float _552 = length(_466);
        float _558 = 24.0 / max((_552 + (2.0 * length(_522))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _562 = ((_552 * surfaceDetail.w) / exp2(_539)) * 1.39999997615814208984375;
        float _567 = 0.5 * float((_546 - 1) * (_546 + 2));
        float _572;
        _572 = _551;
        float _570;
        float _574;
        int _576;
        float _578;
        float _635;
        float _636;
        float _637;
        float _569 = _567;
        float _573 = _551;
        int _575 = 0;
        float _577 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_575 < _546)
            {
                vec4 _594 = textureLod(texture1, ((pass_TEXCOORD1 + (_466 * _573)) - ((_522 * _573) * _573)) / vec2(surfaceDetail.y), _539);
                _578 = clamp(sqrt((_572 - _573) * _562) - 1.0, 0.0, 1.0);
                if ((_594.w + ((_594.w * (1.0 - _594.w)) * _578)) >= _573)
                {
                    _635 = _578;
                    _636 = _594.w;
                    _637 = _573;
                    break;
                }
                vec3 _612 = min(max(vec3(_573) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _594.xyz * _558);
                _576 = _575 + 1;
                float _631;
                if (_576 < _546)
                {
                    _631 = max(_573 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_575 + 2) * (0.5 + _328)) / _569, 1.0);
                }
                else
                {
                    _631 = _573;
                }
                _574 = _573 - max(max(_612.x, max(_612.y, _612.z)), _631);
                _570 = _569 - float(_575 + 2);
                _569 = _570;
                _572 = _573;
                _573 = _574;
                _575 = _576;
                _577 = _578;
                continue;
            }
            else
            {
                _635 = _577;
                _636 = 0.0;
                _637 = 0.0;
                break;
            }
        }
        float _642;
        float _644;
        _642 = _636;
        _644 = _637;
        float _639 = _572;
        int _646 = 0;
        SPIRV_CROSS_LOOP
        for (; _646 < 2; )
        {
            float _650 = _639 + _644;
            float _651 = 0.5 * _650;
            vec4 _664 = textureLod(texture1, ((pass_TEXCOORD1 + (_466 * _651)) - ((_522 * _651) * _651)) / vec2(surfaceDetail.y), _539);
            float _665 = _664.w;
            bool _670 = (_665 + ((_665 * (1.0 - _665)) * _635)) >= _651;
            _639 = _670 ? _639 : _651;
            _642 = _670 ? _665 : _642;
            _644 = _670 ? _651 : _644;
            _646++;
            continue;
        }
        vec2 _672 = pass_TEXCOORD1 + (_466 * _644);
        float _673 = min(_642, _644);
        int _675 = max((_546 / 5), 1);
        float _739;
        do
        {
            bool _682;
            if (_340 > 0.0199999995529651641845703125)
            {
                _682 = _673 > 0.980000019073486328125;
            }
            else
            {
                _682 = true;
            }
            if (_682)
            {
                _739 = 1.0;
                break;
            }
            vec3 _686 = _339 - (_335 * _340);
            vec3 _688 = _686 * (surfaceRaise.x / _340);
            float _689 = dot(_688, _438);
            float _691 = dot(_688, _439);
            vec2 _701 = (_298 * (((_449 * _689) - (_448 * _691)) / _453)) + (_299 * (((_447 * _691) - (_448 * _689)) / _453));
            float _707 = min(1.0 - _673, (0.5 * _340) / max(length(_686), 0.00999999977648258209228515625));
            float _709;
            _709 = 0.0;
            SPIRV_CROSS_LOOP
            for (int _712 = 1; _712 <= _675; )
            {
                float _719 = (_707 * float(_712)) / float(_675);
                float _720 = _673 + _719;
                _709 = max(_709, clamp((textureLod(texture1, ((_672 + (_701 * _719)) - ((_522 * _720) * _720)) / vec2(surfaceDetail.y), _539).w - _720) * 3.0, 0.0, 1.0));
                _712++;
                continue;
            }
            _739 = 1.0 - _709;
            break;
        } while(false);
        float _751 = min(((0.5 * (_673 + _644)) * _442) / (_350 * _336), 0.89999997615814208984375);
        float _752 = 0.5 * _751;
        _766 = mix(_434, _739 * mix(surfaceRaise.y, 1.10000002384185791015625, _673), _355);
        _767 = pass_TEXCOORD7 * _752;
        _768 = mix(_431, _673, _355);
        _769 = gl_FragCoord.z + (((_752 / (1.0 - _751)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _770 = _672 - ((_522 * _644) * _644);
        break;
    } while(false);
    vec2 _825;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _825 = _770;
            break;
        }
        vec2 _778 = floor(_770);
        vec4 _784 = vec4(_778, _778 + vec2(1.0));
        uvec4 _790 = uvec4(_784 - (floor(_784 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _795 = (_790.xzxz * uvec4(2654435761u)) + (_790.yyww * uvec4(2246822519u));
        uvec4 _798 = (_795 ^ (_795 >> uvec4(15u))) * uvec4(739982445u);
        uint _814 = (2u * ((((_798.x >> 31u) + ((_798.y >> 31u) << 1u)) + ((_798.z >> 31u) << 2u)) + ((_798.w >> 31u) << 3u))) & 31u;
        _825 = ((vec2(float((825968358u >> _814) & 3u), float((259139418u >> _814) & 3u)) + _770) - _778) * 0.25;
        break;
    } while(false);
    vec4 _829 = textureLod(texture0, _825, _332);
    vec3 _834 = textureLod(texture0, _825, 20.0).xyz;
    vec4 _854 = (vec4(max(_834 + ((_829.xyz - _834) * (1.0 + clamp((_316 - 1.5) * 0.25, 0.0, 1.0))), _834 * 0.300000011920928955078125), _829.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _855 = _854.xyz;
    vec3 _860 = _855 * ((_855 * ((_855 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _865 = normalize(pass_TEXCOORD6);
    float _867 = clamp(5.0 - _316, 0.0, 1.0);
    float _880;
    if ((surfaceMaps & 1) != 0)
    {
        _880 = surfaceNumbers.x * textureLod(texture1, _825, _332).x;
    }
    else
    {
        _880 = surfaceNumbers.x;
    }
    bool _886;
    if ((surfaceMaps & 4) != 0)
    {
        _886 = _867 > 0.0;
    }
    else
    {
        _886 = false;
    }
    float _896;
    if (_886)
    {
        _896 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _825, _332).x, _867);
    }
    else
    {
        _896 = surfaceNumbers.y;
    }
    float _906;
    if ((surfaceMaps & 8) != 0)
    {
        _906 = textureLod(texture4, _825, _332).x;
    }
    else
    {
        _906 = 1.0;
    }
    bool _916;
    if ((surfaceMaps & 2) != 0)
    {
        _916 = _867 > 0.0;
    }
    else
    {
        _916 = false;
    }
    vec3 _961;
    if (_916)
    {
        float _921 = surfaceNumbers.z * _867;
        vec3 _930 = ((textureLod(texture2, _825, _332).xyz * 2.0) - vec3(1.0)) * vec3(_921, _921, 1.0);
        vec3 _931 = dFdx(pass_TEXCOORD0);
        vec3 _933 = cross(dFdy(pass_TEXCOORD0), _335);
        vec3 _934 = cross(_335, _931);
        vec3 _937 = (_933 * _302) + (_934 * _306);
        vec3 _940 = (_933 * _305) + (_934 * _303);
        float _949 = inversesqrt(max(max(dot(_937, _937), dot(_940, _940)), 9.9999996826552253889678874634872e-21)) * ((dot(_931, _933) < 0.0) ? (-1.0) : 1.0);
        _961 = normalize((((_937 * _949) * _930.x) - ((_940 * _949) * _930.y)) + (_335 * _930.z));
    }
    else
    {
        _961 = _335;
    }
    vec3 _1009;
    float _1010;
    if (surfaceWetness > 0.0)
    {
        vec3 _967 = pass_TEXCOORD0 * 9.0;
        float _968 = _967.x;
        float _969 = _967.z;
        float _977 = _967.y;
        float _1002 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_968 + (2.099999904632568359375 * sin(_969 * 0.699999988079071044921875))) + sin((_969 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_968 * 0.800000011920928955078125) + _977)))) + (0.5 * sin(((_968 + _969) * 2.900000095367431640625) + (_977 * 2.0)))) * 0.01200000010430812835693359375)));
        _1009 = _860 * mix(1.0, 0.5, _1002 * (1.0 - _880));
        _1010 = mix(_896, min(_896, 0.180000007152557373046875), _1002);
    }
    else
    {
        _1009 = _860;
        _1010 = _896;
    }
    float _1011 = clamp(_1010, 0.07999999821186065673828125, 1.0);
    vec3 _1012 = dFdx(_961);
    vec3 _1013 = dFdy(_961);
    float _1018 = _1011 * _1011;
    float _1024 = sqrt(sqrt(clamp((_1018 * _1018) + min(0.25 * (dot(_1012, _1012) + dot(_1013, _1013)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1026 = _1009 * (1.0 - _880);
    vec3 _1033 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1009, vec3(_880));
    float _1036 = _1024 * _1024;
    float _1037 = max(_1036, 0.02999999932944774627685546875);
    vec3 _1038 = _961 * _961;
    float _1044 = _1038.x;
    float _1051 = _1038.y;
    float _1059 = _1038.z;
    vec3 _1062 = (((ambientCube[int(_961.x < 0.0)] * _1044) + (ambientCube[(_961.y < 0.0) ? 3 : 2] * _1051)) + (ambientCube[(_961.z < 0.0) ? 5 : 4] * _1059)).xyz;
    float _1110;
    vec3 _1111;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1071 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1076 = _335 * _335;
        vec3 _1104 = ((_1071 * _1071) * bakedRange) * clamp(_1062 / max((((ambientCube[int(_335.x < 0.0)] * _1076.x) + (ambientCube[(_335.y < 0.0) ? 3 : 2] * _1076.y)) + (ambientCube[(_335.z < 0.0) ? 5 : 4] * _1076.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1110 = clamp(dot(_1104, vec3(0.333000004291534423828125)) / max(dot(_1062, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1111 = _1104;
    }
    else
    {
        _1110 = 1.0;
        _1111 = _1062;
    }
    vec3 _1117 = reflect(-_865, _961);
    vec4 _1119 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1024) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1120 = _1119.x;
    vec2 _1130 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1120 * _1120, exp2((-9.27999973297119140625) * max(dot(_961, _865), 0.001000000047497451305389404296875))) * _1120) + _1119.y)) + _1119.zw;
    float _1141;
    _1141 = 0.0;
    float _1142;
    int _1144 = 0;
    for (;;)
    {
        bool _1154;
        if (_1144 < 16)
        {
            _1154 = _1144 < capsuleCount;
        }
        else
        {
            _1154 = false;
        }
        if (_1154)
        {
            vec3 _1159 = capsuleBodies[_1144].xyz - pass_TEXCOORD0;
            if (dot(_1159, _1159) > (capsuleBodies[_1144].w * capsuleBodies[_1144].w))
            {
                _1142 = _1141;
                int _1145 = _1144 + 1;
                _1141 = _1142;
                _1144 = _1145;
                continue;
            }
            int _1169 = int(capsuleParts[_1144].x);
            int _1172 = int(capsuleParts[_1144].y);
            float _1174;
            _1174 = _1141;
            float _1175;
            int _1177 = _1169;
            for (;;)
            {
                bool _1186;
                if (_1177 < (_1169 + _1172))
                {
                    _1186 = _1177 < 96;
                }
                else
                {
                    _1186 = false;
                }
                if (_1186)
                {
                    vec3 _1196 = ((capsuleFrom[_1177].xyz + capsuleTo[_1177].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1196, _1196) < (capsuleTo[_1177].w * capsuleTo[_1177].w))
                    {
                        vec3 _1205 = capsuleFrom[_1177].xyz - pass_TEXCOORD0;
                        vec3 _1206 = capsuleTo[_1177].xyz - pass_TEXCOORD0;
                        vec3 _1207 = _1206 - _1205;
                        float _1209 = max(dot(_1207, _1207), 9.9999999392252902907785028219223e-09);
                        float _1212 = (-dot(_1205, _1207)) / _1209;
                        vec3 _1215 = _1205 + (_1207 * clamp(_1212, 0.0, 1.0));
                        float _1217 = max(length(_1215), capsuleFrom[_1177].w);
                        float _1222 = inversesqrt(_1209);
                        vec3 _1223 = _1207 * _1222;
                        float _1225 = max(length(_1205), capsuleFrom[_1177].w);
                        float _1227 = max(length(_1206), capsuleFrom[_1177].w);
                        float _1253 = capsuleTo[_1177].w - ((0.5 * _1209) * _1222);
                        _1175 = _1174 + ((clamp((((dot(_961, _1205) / _1225) + (dot(_961, _1206) / _1227)) + ((2.0 * dot(_961, _1215)) / _1217)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1217) * _1217) / max(_1253 * _1253, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1177].w * capsuleFrom[_1177].w) / (_1217 * _1217)) + (((0.6366198062896728515625 * capsuleFrom[_1177].w) / max(length(_1205 + (_1207 * _1212)), capsuleFrom[_1177].w)) * abs((dot(_1206, _1223) / _1227) - (dot(_1205, _1223) / _1225)))));
                    }
                    else
                    {
                        _1175 = _1174;
                    }
                    _1174 = _1175;
                    _1177++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1142 = _1174;
            int _1145 = _1144 + 1;
            _1141 = _1142;
            _1144 = _1145;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1267 = (_906 * mix(surfaceRaise.y, 1.0, _768)) * exp(-_1141);
    vec3 _1466;
    do
    {
        vec3 _1413;
        bool _1414;
        int _1272 = 0;
        for (;;)
        {
            bool _1283;
            if (_1272 < 4)
            {
                _1283 = _1272 < roomCount;
            }
            else
            {
                _1283 = false;
            }
            if (_1283)
            {
                bool _1299;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1272].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1299 = all(lessThan(pass_TEXCOORD0, roomHigh[_1272].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1299 = false;
                }
                if (_1299)
                {
                    float _1306 = _1117.x;
                    float _1313;
                    if (_1306 < 0.0)
                    {
                        _1313 = min(_1306, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1313 = max(_1306, 9.9999997473787516355514526367188e-06);
                    }
                    float _1314 = _1117.y;
                    float _1321;
                    if (_1314 < 0.0)
                    {
                        _1321 = min(_1314, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1321 = max(_1314, 9.9999997473787516355514526367188e-06);
                    }
                    float _1322 = _1117.z;
                    float _1329;
                    if (_1322 < 0.0)
                    {
                        _1329 = min(_1322, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1329 = max(_1322, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1330 = vec3(_1313, _1321, _1329);
                    vec3 _1338 = max((roomLow[_1272].xyz - pass_TEXCOORD0) / _1330, (roomHigh[_1272].xyz - pass_TEXCOORD0) / _1330);
                    vec3 _1351 = normalize((pass_TEXCOORD0 + (_1330 * max(min(_1338.x, min(_1338.y, _1338.z)), 0.0))) - roomPlace[_1272].xyz);
                    float _1355 = exp2(-floor((clamp((_1024 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1361 = reflectionSize * _1355;
                    vec3 _1371 = _1351 / vec3((abs(_1351.x) + abs(_1351.y)) + abs(_1351.z));
                    vec2 _1389;
                    if (_1371.y >= 0.0)
                    {
                        _1389 = _1371.xz;
                    }
                    else
                    {
                        _1389 = (vec2(1.0) - abs(_1371.zx)) * vec2((_1371.x < 0.0) ? (-1.0) : 1.0, (_1371.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1413 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1355), float(_1272)) + ((((((_1389 * 0.5) + vec2(0.5)) * (_1361 - 2.0)) + vec2(1.0)) / vec2(_1361)) * _1355)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1110, clamp(_1024 * 2.0, 0.0, 1.0));
                    _1414 = true;
                    break;
                }
                _1272++;
                continue;
            }
            else
            {
                _1413 = _280;
                _1414 = false;
                break;
            }
        }
        if (_1414)
        {
            _1466 = _1413;
            break;
        }
        vec3 _1464;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1423 = _1117 * _1117;
                _1464 = (((ambientCube[int(_1117.x < 0.0)] * _1423.x) + (ambientCube[(_1117.y < 0.0) ? 3 : 2] * _1423.y)) + (ambientCube[(_1117.z < 0.0) ? 5 : 4] * _1423.z)).xyz;
                break;
            }
            float _1452 = _1117.y;
            _1464 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1452, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1036, 0.0199999995529651641845703125 + _1036, _1452)));
            break;
        } while(false);
        _1466 = _1464 * _1110;
        break;
    } while(false);
    vec3 _1469 = (((_1111 * (1.0 + surfaceMoreSky)) * _1026) + (_1466 * ((_1033 * _1130.x) + vec3(_1130.y * clamp(50.0 * _1033.y, 0.0, 1.0))))) * _1267;
    vec3 _1501;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1475 = -_961;
        _1501 = _1469 + ((((((ambientCube[int(_1475.x < 0.0)] * _1044) + (ambientCube[(_1475.y < 0.0) ? 3 : 2] * _1051)) + (ambientCube[(_1475.z < 0.0) ? 5 : 4] * _1059)).xyz * surfaceGlow.w) * _1026) * _1267);
    }
    else
    {
        _1501 = _1469;
    }
    vec3 _1993;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1516;
        int _1521;
        float _1747;
        do
        {
            _1516 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1517 = dFdx(_1516);
            vec3 _1518 = dFdy(_1516);
            vec3 _1519 = _1516 + _767;
            _1521 = shadowsEnabled;
            if (_1521 == 0)
            {
                _1747 = 0.0;
                break;
            }
            if (_340 <= 0.0)
            {
                _1747 = 1.0;
                break;
            }
            float _1528 = _1519.z;
            if (_1528 > 1.0)
            {
                _1747 = 0.0;
                break;
            }
            float _1535 = 1.0 - (32.0 * shadowTexel);
            vec2 _1539 = _1519.xy - vec2(0.5);
            vec2 _1544 = abs((_1539 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1548 = max(_1544.x, _1544.y) * 2.0;
            bool _1555;
            if (_1548 >= _1535)
            {
                _1555 = shadowCount > 1;
            }
            else
            {
                _1555 = false;
            }
            int _1556 = int(_1555);
            bool _1557 = false;
            bool _1558 = true;
            float _1574;
            if (!_1555)
            {
                _1574 = _1548;
            }
            else
            {
                vec2 _1569 = abs((_1539 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1574 = max(_1569.x, _1569.y) * 2.0;
            }
            if (_1574 >= _1535)
            {
                _1747 = 0.0;
                break;
            }
            float _1583 = _1517.x;
            float _1584 = _1518.y;
            float _1586 = _1517.y;
            float _1587 = _1518.x;
            float _1590 = _1517.z;
            float _1592 = _1518.z;
            vec3 _1622 = vec3(_1517.xy * shadowAreas[_1556].x, _1590);
            vec3 _1627 = vec3(_1518.xy * shadowAreas[_1556].x, _1592);
            int _1630 = 0;
            int _1631 = 0;
            float _1637 = shadowTexel * 0.75;
            float _1638 = _1528 - ((shadowTexelDepth / shadowAreas[_1556].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_340 * _340, 1.0)) / _340, ((length(vec2((_1590 * _1584) - (_1586 * _1592), (_1583 * _1592) - (_1590 * _1587))) / max(abs((_1583 * _1584) - (_1586 * _1587)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1644 = abs(_1622.xy) + abs(_1627.xy);
            float _1648 = max(max(_1644.x, _1644.y), 1.0000000116860974230803549289703e-07);
            float _1651 = min(1.0, (10.0 * shadowTexel) / _1648);
            float _1652 = 0.560000002384185791015625 * _1651;
            vec3 _1653 = _1622 * _1652;
            float _1654 = 0.189999997615814208984375 * _1651;
            vec3 _1655 = _1622 * _1654;
            vec3 _1656 = _1627 * _1652;
            vec3 _1657 = _1627 * _1654;
            float _1659 = shadowTexel * (-0.75);
            vec3 _1661 = (_1655 + _1656) + vec3(_1659, _1659, 0.0);
            vec2 _1665 = vec2(float(_1556 - 2 * (_1556 / 2)), 0.0) + vec3(((_1539 * shadowAreas[_1556].x) + vec2(0.5)) + shadowAreas[_1556].yz, _1638).xy;
            vec3 _1678 = (_1653 - _1657) + vec3(_1637, _1659, 0.0);
            vec3 _1692 = (_1657 - _1653) + vec3(_1659, _1637, 0.0);
            vec3 _1706 = (vec3(_1637, _1637, 0.0) - _1655) - _1656;
            float _1719 = 2.5 * shadowTexel;
            float _1730 = clamp(((((((textureLod(shadowMap, vec3((_1665 + _1661.xy) * shadowSpace, _1638 + min(_1661.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1665 + _1678.xy) * shadowSpace, _1638 + min(_1678.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1665 + _1692.xy) * shadowSpace, _1638 + min(_1692.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1665 + _1706.xy) * shadowSpace, _1638 + min(_1706.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1719 / clamp(1.5 * _1648, shadowTexel * 0.3125, _1719), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1731 = 2;
            int _1732 = 1;
            float _1746;
            if ((_1555 ? 2 : 1) < shadowCount)
            {
                _1746 = 1.0 - _1730;
            }
            else
            {
                _1746 = (1.0 - _1730) * clamp((_1535 - _1574) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1747 = _1746;
            break;
        } while(false);
        float _1748 = 1.0 - _1747;
        bool _1755;
        if (_1521 != 0)
        {
            _1755 = shadowCount == 0;
        }
        else
        {
            _1755 = true;
        }
        bool _1761;
        if (!_1755)
        {
            _1761 = _1516.z > 1.0;
        }
        else
        {
            _1761 = true;
        }
        bool _1786;
        if (!_1761)
        {
            int _1767 = shadowCount - 1;
            vec2 _1776 = abs(((_1516.xy - vec2(0.5)) * shadowAreas[_1767].x) + shadowAreas[_1767].yz);
            _1786 = (max(_1776.x, _1776.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1786 = true;
        }
        float _1910;
        if (_1786)
        {
            float _1792 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1794;
            _1794 = 1.0;
            float _1795;
            int _1797 = 0;
            for (;;)
            {
                bool _1807;
                if (_1797 < 16)
                {
                    _1807 = _1797 < capsuleCount;
                }
                else
                {
                    _1807 = false;
                }
                if (_1807)
                {
                    vec3 _1812 = capsuleBodies[_1797].xyz - pass_TEXCOORD0;
                    vec3 _1816 = _1812 - (_339 * clamp(dot(_1812, _339), 0.0, 10000.0));
                    if (dot(_1816, _1816) > (capsuleParts[_1797].z * capsuleParts[_1797].z))
                    {
                        _1795 = _1794;
                        int _1798 = _1797 + 1;
                        _1794 = _1795;
                        _1797 = _1798;
                        continue;
                    }
                    int _1826 = int(capsuleParts[_1797].x);
                    int _1829 = int(capsuleParts[_1797].y);
                    float _1831;
                    _1831 = _1794;
                    float _1832;
                    int _1834 = _1826;
                    for (;;)
                    {
                        bool _1843;
                        if (_1834 < (_1826 + _1829))
                        {
                            _1843 = _1834 < 96;
                        }
                        else
                        {
                            _1843 = false;
                        }
                        if (_1843)
                        {
                            float _1908;
                            do
                            {
                                vec3 _1851 = capsuleFrom[_1834].xyz - pass_TEXCOORD0;
                                vec3 _1855 = capsuleTo[_1834].xyz - capsuleFrom[_1834].xyz;
                                float _1857 = max(dot(_1855, _1855), 9.9999999392252902907785028219223e-09);
                                float _1858 = dot(_339, _1855);
                                float _1860 = dot(_1855, _1851);
                                float _1862 = _1857 - (_1858 * _1858);
                                vec3 _1867 = _1851 + (_1855 * clamp((-_1860) / _1857, 0.0, 1.0));
                                if (dot(_1867, _1867) < ((2.25 * capsuleFrom[_1834].w) * capsuleFrom[_1834].w))
                                {
                                    _1908 = 1.0;
                                    break;
                                }
                                float _1883;
                                if (_1862 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1883 = clamp(((dot(_339, _1851) * _1857) - (_1858 * _1860)) / _1862, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1883 = 0.0;
                                }
                                vec3 _1889 = _1851 + (_1855 * clamp(((_1858 * _1883) - _1860) / _1857, 0.0, 1.0));
                                float _1891 = clamp(dot(_339, _1889), 0.0, 10000.0);
                                float _1892 = max(_1891, capsuleFrom[_1834].w);
                                float _1896 = length(_1889 - (_339 * _1891)) / _1892;
                                float _1897 = capsuleFrom[_1834].w / _1892;
                                _1908 = 1.0 - clamp((min(_1896 + _1897, _1792) - max(_1896 - _1897, -_1792)) / (2.0 * _1792), 0.0, 1.0);
                                break;
                            } while(false);
                            _1832 = _1831 * _1908;
                            _1831 = _1832;
                            _1834++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1795 = _1831;
                    int _1798 = _1797 + 1;
                    _1794 = _1795;
                    _1797 = _1798;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1910 = _1748 * _1794;
        }
        else
        {
            _1910 = _1748;
        }
        float _1912 = dot(_961, _339);
        vec3 _1915 = normalize(_339 + _865);
        vec3 _1916 = cross(_961, _1915);
        float _1918 = clamp(dot(_339, _1915), 0.0, 1.0);
        float _1921 = clamp(dot(_961, _1915), 0.0, 1.0) * _1037;
        float _1925 = _1037 / (dot(_1916, _1916) + (_1921 * _1921));
        float _1989;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1989 = 1.0;
                break;
            }
            vec2 _1966 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1968 = abs(_1966 - vec2(0.5));
            _1989 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1966, 0.0).x, clamp((0.5 - max(_1968.x, _1968.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1993 = _1501 + ((((sunColor * clamp(_1912, 0.0, 1.0)) * (_1026 + (_1033 * min((_1925 * _1925) / (max(_1918 * _1918, 0.100000001490116119384765625) * ((_1037 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1026) * (surfaceGlow.w * clamp(-_1912, 0.0, 1.0)))) * ((_1910 * _766) * _1989));
    }
    else
    {
        _1993 = _1501;
    }
    vec3 _1995;
    _1995 = _1993;
    vec3 _1996;
    int _1998 = 0;
    for (;;)
    {
        bool _2008;
        if (_1998 < 32)
        {
            _2008 = _1998 < lightCount;
        }
        else
        {
            _2008 = false;
        }
        if (_2008)
        {
            vec3 _2013 = lightPlace[_1998].xyz - pass_TEXCOORD0;
            float _2014 = dot(_2013, _2013);
            float _2017 = lightPlace[_1998].w * lightPlace[_1998].w;
            if (_2014 < _2017)
            {
                int _2029 = int(lightColor[_1998].w) & 3;
                vec3 _2042;
                if (_2029 >= 2)
                {
                    _2042 = _2013 + (lightSide[_1998].xyz * clamp((-dot(_2013, lightSide[_1998].xyz)) / max(dot(lightSide[_1998].xyz, lightSide[_1998].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2042 = _2013;
                }
                float _2043 = dot(_2042, _2042);
                vec3 _2046 = _2042 * inversesqrt(max(_2043, 9.9999999747524270787835121154785e-07));
                float _2047 = _2014 / _2017;
                float _2050 = clamp(1.0 - (_2047 * _2047), 0.0, 1.0);
                float _2056 = (_2050 * _2050) / max(_2043, max(lightAim[_1998].w * lightAim[_1998].w, 0.00999999977648258209228515625));
                float _2080;
                if (_2029 == 1)
                {
                    float _2068 = clamp((dot(-_2046, lightAim[_1998].xyz) - lightSide[_1998].x) * lightSide[_1998].y, 0.0, 1.0);
                    _2080 = _2056 * (_2068 * _2068);
                }
                else
                {
                    float _2079;
                    if (_2029 == 2)
                    {
                        _2079 = _2056 * clamp(-dot(_2046, lightAim[_1998].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2079 = _2056;
                    }
                    _2080 = _2079;
                }
                bvec3 _2089 = bvec3((int(lightColor[_1998].w) & 64) != 0);
                vec3 _2094 = normalize(_2046 + _865);
                vec3 _2095 = cross(_961, _2094);
                float _2097 = clamp(dot(_2046, _2094), 0.0, 1.0);
                float _2100 = clamp(dot(_961, _2094), 0.0, 1.0) * _1037;
                float _2104 = _1037 / (dot(_2095, _2095) + (_2100 * _2100));
                vec3 _2116 = (min(lightColor[_1998].xyz * _2080, vec3(1000.0)) * clamp(dot(_961, _2046), 0.0, 1.0)) * (vec3(_2089.x ? vec3(0.0).x : _1026.x, _2089.y ? vec3(0.0).y : _1026.y, _2089.z ? vec3(0.0).z : _1026.z) + (_1033 * min((_2104 * _2104) / (max(_2097 * _2097, 0.100000001490116119384765625) * ((_1037 * 4.0) + 2.0)), 64.0)));
                bool _2122;
                if (lightColor[_1998].w >= 128.0)
                {
                    _2122 = any(greaterThan(_2116, vec3(0.0)));
                }
                else
                {
                    _2122 = false;
                }
                vec3 _2251;
                if (_2122)
                {
                    float _2126 = max(length(_2013), 0.001000000047497451305389404296875);
                    vec3 _2128 = _2013 / vec3(_2126);
                    float _2133 = max(max(lightAim[_1998].w, 0.0199999995529651641845703125) / _2126, 0.00200000009499490261077880859375);
                    float _2135;
                    _2135 = 1.0;
                    float _2136;
                    int _2138 = 0;
                    for (;;)
                    {
                        bool _2148;
                        if (_2138 < 16)
                        {
                            _2148 = _2138 < capsuleCount;
                        }
                        else
                        {
                            _2148 = false;
                        }
                        if (_2148)
                        {
                            vec3 _2153 = capsuleBodies[_2138].xyz - pass_TEXCOORD0;
                            vec3 _2157 = _2153 - (_2128 * clamp(dot(_2153, _2128), 0.0, _2126));
                            if (dot(_2157, _2157) > (capsuleParts[_2138].z * capsuleParts[_2138].z))
                            {
                                _2136 = _2135;
                                int _2139 = _2138 + 1;
                                _2135 = _2136;
                                _2138 = _2139;
                                continue;
                            }
                            int _2167 = int(capsuleParts[_2138].x);
                            int _2170 = int(capsuleParts[_2138].y);
                            float _2172;
                            _2172 = _2135;
                            float _2173;
                            int _2175 = _2167;
                            for (;;)
                            {
                                bool _2184;
                                if (_2175 < (_2167 + _2170))
                                {
                                    _2184 = _2175 < 96;
                                }
                                else
                                {
                                    _2184 = false;
                                }
                                if (_2184)
                                {
                                    float _2249;
                                    do
                                    {
                                        vec3 _2192 = capsuleFrom[_2175].xyz - pass_TEXCOORD0;
                                        vec3 _2196 = capsuleTo[_2175].xyz - capsuleFrom[_2175].xyz;
                                        float _2198 = max(dot(_2196, _2196), 9.9999999392252902907785028219223e-09);
                                        float _2199 = dot(_2128, _2196);
                                        float _2201 = dot(_2196, _2192);
                                        float _2203 = _2198 - (_2199 * _2199);
                                        vec3 _2208 = _2192 + (_2196 * clamp((-_2201) / _2198, 0.0, 1.0));
                                        if (dot(_2208, _2208) < ((2.25 * capsuleFrom[_2175].w) * capsuleFrom[_2175].w))
                                        {
                                            _2249 = 1.0;
                                            break;
                                        }
                                        float _2224;
                                        if (_2203 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2224 = clamp(((dot(_2128, _2192) * _2198) - (_2199 * _2201)) / _2203, 0.0, _2126);
                                        }
                                        else
                                        {
                                            _2224 = 0.0;
                                        }
                                        vec3 _2230 = _2192 + (_2196 * clamp(((_2199 * _2224) - _2201) / _2198, 0.0, 1.0));
                                        float _2232 = clamp(dot(_2128, _2230), 0.0, _2126);
                                        float _2233 = max(_2232, capsuleFrom[_2175].w);
                                        float _2237 = length(_2230 - (_2128 * _2232)) / _2233;
                                        float _2238 = capsuleFrom[_2175].w / _2233;
                                        _2249 = 1.0 - clamp((min(_2237 + _2238, _2133) - max(_2237 - _2238, -_2133)) / (2.0 * _2133), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2173 = _2172 * _2249;
                                    _2172 = _2173;
                                    _2175++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2136 = _2172;
                            int _2139 = _2138 + 1;
                            _2135 = _2136;
                            _2138 = _2139;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2251 = _2116 * _2135;
                }
                else
                {
                    _2251 = _2116;
                }
                _1996 = _1995 + _2251;
            }
            else
            {
                _1996 = _1995;
            }
            _1995 = _1996;
            _1998++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2271;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2264 = textureLod(texture5, _825, _332).xyz;
        _2271 = surfaceGlow.xyz * (_2264 * ((_2264 * ((_2264 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2271 = surfaceGlow.xyz;
    }
    vec3 _2275 = (_1995 + _2271) * exposure;
    vec3 _2350;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2350 = _2275;
            break;
        }
        vec3 _2285 = pass_TEXCOORD0 - viewPos;
        float _2287 = max(length(_2285), 0.001000000047497451305389404296875);
        float _2289 = dot(_2285, _338) / _2287;
        float _2292 = airAhead * airAhead;
        float _2298 = inversesqrt(max((1.0 + _2292) - ((2.0 * airAhead) * _2289), 9.9999997473787516355514526367188e-05));
        float _2327 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2330 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2331 = _2330 - _2327;
        float _2345;
        if (abs(_2331) > 0.001000000047497451305389404296875)
        {
            _2345 = (exp(-_2327) - exp(-_2330)) / _2331;
        }
        else
        {
            _2345 = exp(-_2327);
        }
        _2350 = mix(((airEven * (1.0 + (_2289 * _2289))) + (airForward * ((((1.0 - _2292) * _2298) * _2298) * _2298))) + airAround, _2275, exp((-airHides) * (_2287 * _2345)));
        break;
    } while(false);
    vec3 _2388;
    if (isUnbounded != 0)
    {
        _2388 = _2350;
    }
    else
    {
        vec3 _2387;
        do
        {
            float _2363 = max(_2350.x, max(_2350.y, _2350.z));
            if (_2363 < 0.7599999904632568359375)
            {
                _2387 = _2350;
                break;
            }
            float _2369 = 1.0 - (0.0576000027358531951904296875 / (_2363 + (-0.519999980926513671875)));
            _2387 = mix(mix(vec3(_2369), (_2350 * _2369) / vec3(_2363), vec3(1.0 / ((0.1500000059604644775390625 * (_2363 - _2369)) + 1.0))), mix(_2350, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2350, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2350)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2388 = _2387;
    }
    bool _2393;
    vec3 _2411;
    do
    {
        _2393 = mistAhead.w <= 0.0;
        if (_2393)
        {
            _2411 = viewPos;
            break;
        }
        vec3 _2398 = pass_TEXCOORD0 - mistEye;
        _2411 = mistEye + (_2398 * min(1.0 / max(dot(_2398, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2483;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2483 = _2388;
            break;
        }
        vec3 _2419 = pass_TEXCOORD0 - _2411;
        float _2424 = sqrt(dot(_2419, _2419) * dot(_338.xz, _338.xz));
        float _2433;
        if (_2424 > 9.9999997473787516355514526367188e-05)
        {
            _2433 = clamp(dot(_2419.xz, _338.xz) / _2424, 0.0, 1.0);
        }
        else
        {
            _2433 = 0.0;
        }
        float _2460 = max((_2411.y - fogFloor) * fogThinning, -4.0);
        float _2463 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2464 = _2463 - _2460;
        float _2478;
        if (abs(_2464) > 0.001000000047497451305389404296875)
        {
            _2478 = (exp(-_2460) - exp(-_2463)) / _2464;
        }
        else
        {
            _2478 = exp(-_2460);
        }
        _2483 = mix(mix(fogColor, fogSunColor, vec3(_2433)) + (fogGlow * pow(clamp(dot(normalize(_2419), _338), 0.0, 1.0), 12.0)), _2388, vec3(exp(((-fogThickness) * length(_2419)) * _2478)));
        break;
    } while(false);
    vec3 _2617;
    do
    {
        if (_2393)
        {
            _2617 = _2483;
            break;
        }
        vec3 _2490 = pass_TEXCOORD0 - mistEye;
        float _2494 = dot(_2490, mistAhead.xyz);
        vec2 _2508 = vec2(0.5) + ((vec2(dot(_2490, mistAcross.xyz), dot(_2490, mistUpward.xyz)) * 0.5) / vec2(max(_2494, 9.9999997473787516355514526367188e-05)));
        float _2516 = sqrt(clamp(_2494 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2519 = floor(_2516 + (-0.5));
        float _2520 = (_2516 - 1.0) - _2519;
        float _2521 = _2519 - 1.0;
        vec4 _2546;
        do
        {
            if (_2521 < 0.0)
            {
                _2546 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2536 = mistTile.xy * 0.5;
            _2546 = textureLod(mistMap, (vec2(_2521 - mistTile.z * trunc(_2521 / mistTile.z), floor(_2521 / mistTile.z)) + clamp(_2508, _2536, vec2(1.0) - _2536)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2547 = 0.5 - _2520;
        float _2553 = min(_2519 + 1.0, mistUpward.w - 1.0);
        vec4 _2578;
        do
        {
            if (_2553 < 0.0)
            {
                _2578 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2568 = mistTile.xy * 0.5;
            _2578 = textureLod(mistMap, (vec2(_2553 - mistTile.z * trunc(_2553 / mistTile.z), floor(_2553 / mistTile.z)) + clamp(_2508, _2568, vec2(1.0) - _2568)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2579 = 0.5 + _2520;
        vec4 _2607;
        do
        {
            if (_2519 < 0.0)
            {
                _2607 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2597 = mistTile.xy * 0.5;
            _2607 = textureLod(mistMap, (vec2(_2519 - mistTile.z * trunc(_2519 / mistTile.z), floor(_2519 / mistTile.z)) + clamp(_2508, _2597, vec2(1.0) - _2597)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2612 = ((_2546 * ((0.5 * _2547) * _2547)) + (_2607 * (0.75 - (_2520 * _2520)))) + (_2578 * ((0.5 * _2579) * _2579));
        _2617 = (_2483 * _2612.w) + _2612.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2617, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _854.w);
    gl_FragDepth = _769;
}
