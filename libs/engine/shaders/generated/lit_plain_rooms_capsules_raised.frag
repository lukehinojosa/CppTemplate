// Made from lit_plain_rooms_capsules_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. 0d799e31ed67053e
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

vec3 _263;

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
    vec3 _318;
    vec3 _321;
    vec3 _322;
    float _323;
    vec2 _281 = dFdx(pass_TEXCOORD1);
    vec2 _282 = dFdy(pass_TEXCOORD1);
    float _285 = _281.x;
    float _286 = _282.y;
    float _288 = _281.y;
    float _289 = _282.x;
    float _294 = max(sqrt(abs((_285 * _286) - (_288 * _289))), 9.9999999392252902907785028219223e-09);
    float _299 = max(log2(_294 * surfaceRaise.w), 0.0);
    vec2 _306 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_294 * 1.5)))));
    float _311 = fract(52.98291778564453125 * fract(dot(_306 - vec2(4096.0) * trunc(_306 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _315 = floor(max(_299 - 0.5, 0.0) + _311);
    float _749;
    vec3 _750;
    float _751;
    float _752;
    vec2 _753;
    do
    {
        _318 = normalize(pass_TEXCOORD3);
        float _319 = length(pass_TEXCOORD6);
        _321 = sunDirection;
        _322 = normalize(_321);
        _323 = dot(_322, _318);
        float _329 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _319);
        vec3 _331 = pass_TEXCOORD6 / vec3(_319);
        float _332 = dot(_331, _318);
        float _333 = max(_332, 0.119999997317790985107421875);
        float _338 = _329 * mix(1.0, 0.4000000059604644775390625, smoothstep(3.0, 12.0, _319 / sqrt(_333)));
        float _409;
        SPIRV_CROSS_BRANCH
        if (_338 < 1.0)
        {
            vec2 _398;
            do
            {
                if (surfaceDetail.y <= 1.0)
                {
                    _398 = pass_TEXCOORD1;
                    break;
                }
                vec2 _351 = floor(pass_TEXCOORD1);
                vec4 _357 = vec4(_351, _351 + vec2(1.0));
                uvec4 _363 = uvec4(_357 - (floor(_357 / vec4(surfaceDetail.y)) * surfaceDetail.y));
                uvec4 _368 = (_363.xzxz * uvec4(2654435761u)) + (_363.yyww * uvec4(2246822519u));
                uvec4 _371 = (_368 ^ (_368 >> uvec4(15u))) * uvec4(739982445u);
                uint _387 = (2u * ((((_371.x >> 31u) + ((_371.y >> 31u) << 1u)) + ((_371.z >> 31u) << 2u)) + ((_371.w >> 31u) << 3u))) & 31u;
                _398 = ((vec2(float((825968358u >> _387) & 3u), float((259139418u >> _387) & 3u)) + pass_TEXCOORD1) - _351) * 0.25;
                break;
            } while(false);
            _409 = textureLod(texture2, _398, _315).w / max(textureLod(texture2, pass_TEXCOORD1, 20.0).w, 0.0500000007450580596923828125);
        }
        else
        {
            _409 = 1.0;
        }
        float _413 = clamp(1.0 + (1.5 * (_409 - 1.0)), 0.300000011920928955078125, 1.7000000476837158203125);
        float _414 = 1.39999997615814208984375 * _413;
        float _417 = (1.39999997615814208984375 * mix(0.75, 1.10000002384185791015625, clamp(_323, 0.0, 1.0))) * _413;
        if (_329 <= 0.0)
        {
            _749 = _417;
            _750 = vec3(0.0);
            _751 = _414;
            _752 = gl_FragCoord.z;
            _753 = pass_TEXCOORD1;
            break;
        }
        vec3 _421 = dFdx(pass_TEXCOORD0);
        vec3 _422 = dFdy(pass_TEXCOORD0);
        float _425 = surfaceRaise.x * _329;
        vec3 _429 = (_331 - (_318 * _332)) * (_425 / _333);
        float _430 = dot(_421, _421);
        float _431 = dot(_421, _422);
        float _432 = dot(_422, _422);
        float _436 = max((_430 * _432) - (_431 * _431), 1.0000000031710768509710513471353e-30);
        float _437 = dot(_429, _421);
        float _439 = dot(_429, _422);
        vec2 _449 = (_281 * (((_432 * _437) - (_431 * _439)) / _436)) + (_282 * (((_430 * _439) - (_431 * _437)) / _436));
        vec2 _456 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _461 = dot(_456, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _466 = dot(vec2(-_456.y, _456.x), pass_TEXCOORD0.xz);
        vec3 _488 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _461) + (0.100000001490116119384765625 * _466))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _461) - (0.23000000417232513427734375 * _466)) + 1.7000000476837158203125)))));
        vec3 _491 = _488 - (_318 * dot(_488, _318));
        float _492 = dot(_491, _421);
        float _494 = dot(_491, _422);
        vec2 _505 = ((_281 * (((_432 * _492) - (_431 * _494)) / _436)) + (_282 * (((_430 * _494) - (_431 * _492)) / _436))) * _329;
        float _522 = floor(max((0.5 * (max(log2(max(min(length(_281), length(_282)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _299)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _311);
        int _529 = int(max(surfaceBend.w * clamp(2.0 / _319, 0.0, 1.0), 3.0));
        float _534 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _318)) / max(_425, 9.9999997473787516355514526367188e-06), 1.0);
        float _535 = length(_449);
        float _541 = 24.0 / max((_535 + (2.0 * length(_505))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _545 = ((_535 * surfaceDetail.w) / exp2(_522)) * 1.39999997615814208984375;
        float _550 = 0.5 * float((_529 - 1) * (_529 + 2));
        float _555;
        _555 = _534;
        float _553;
        float _557;
        int _559;
        float _561;
        float _618;
        float _619;
        float _620;
        float _552 = _550;
        float _556 = _534;
        int _558 = 0;
        float _560 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_558 < _529)
            {
                vec4 _577 = textureLod(texture1, ((pass_TEXCOORD1 + (_449 * _556)) - ((_505 * _556) * _556)) / vec2(surfaceDetail.y), _522);
                _561 = clamp(sqrt((_555 - _556) * _545) - 1.0, 0.0, 1.0);
                if ((_577.w + ((_577.w * (1.0 - _577.w)) * _561)) >= _556)
                {
                    _618 = _561;
                    _619 = _577.w;
                    _620 = _556;
                    break;
                }
                vec3 _595 = min(max(vec3(_556) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _577.xyz * _541);
                _559 = _558 + 1;
                float _614;
                if (_559 < _529)
                {
                    _614 = max(_556 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_558 + 2) * (0.5 + _311)) / _552, 1.0);
                }
                else
                {
                    _614 = _556;
                }
                _557 = _556 - max(max(_595.x, max(_595.y, _595.z)), _614);
                _553 = _552 - float(_558 + 2);
                _552 = _553;
                _555 = _556;
                _556 = _557;
                _558 = _559;
                _560 = _561;
                continue;
            }
            else
            {
                _618 = _560;
                _619 = 0.0;
                _620 = 0.0;
                break;
            }
        }
        float _625;
        float _627;
        _625 = _619;
        _627 = _620;
        float _622 = _555;
        int _629 = 0;
        SPIRV_CROSS_LOOP
        for (; _629 < 2; )
        {
            float _633 = _622 + _627;
            float _634 = 0.5 * _633;
            vec4 _647 = textureLod(texture1, ((pass_TEXCOORD1 + (_449 * _634)) - ((_505 * _634) * _634)) / vec2(surfaceDetail.y), _522);
            float _648 = _647.w;
            bool _653 = (_648 + ((_648 * (1.0 - _648)) * _618)) >= _634;
            _622 = _653 ? _622 : _634;
            _625 = _653 ? _648 : _625;
            _627 = _653 ? _634 : _627;
            _629++;
            continue;
        }
        vec2 _655 = pass_TEXCOORD1 + (_449 * _627);
        float _656 = min(_625, _627);
        int _658 = max((_529 / 5), 1);
        float _722;
        do
        {
            bool _665;
            if (_323 > 0.0199999995529651641845703125)
            {
                _665 = _656 > 0.980000019073486328125;
            }
            else
            {
                _665 = true;
            }
            if (_665)
            {
                _722 = 1.0;
                break;
            }
            vec3 _669 = _322 - (_318 * _323);
            vec3 _671 = _669 * (surfaceRaise.x / _323);
            float _672 = dot(_671, _421);
            float _674 = dot(_671, _422);
            vec2 _684 = (_281 * (((_432 * _672) - (_431 * _674)) / _436)) + (_282 * (((_430 * _674) - (_431 * _672)) / _436));
            float _690 = min(1.0 - _656, (0.5 * _323) / max(length(_669), 0.00999999977648258209228515625));
            float _692;
            _692 = 0.0;
            SPIRV_CROSS_LOOP
            for (int _695 = 1; _695 <= _658; )
            {
                float _702 = (_690 * float(_695)) / float(_658);
                float _703 = _656 + _702;
                _692 = max(_692, clamp((textureLod(texture1, ((_655 + (_684 * _702)) - ((_505 * _703) * _703)) / vec2(surfaceDetail.y), _522).w - _703) * 3.0, 0.0, 1.0));
                _695++;
                continue;
            }
            _722 = 1.0 - _692;
            break;
        } while(false);
        float _734 = min(((0.5 * (_656 + _627)) * _425) / (_333 * _319), 0.89999997615814208984375);
        float _735 = 0.5 * _734;
        _749 = mix(_417, _722 * mix(surfaceRaise.y, 1.10000002384185791015625, _656), _338);
        _750 = pass_TEXCOORD7 * _735;
        _751 = mix(_414, _656, _338);
        _752 = gl_FragCoord.z + (((_735 / (1.0 - _734)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _753 = _655 - ((_505 * _627) * _627);
        break;
    } while(false);
    vec2 _808;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _808 = _753;
            break;
        }
        vec2 _761 = floor(_753);
        vec4 _767 = vec4(_761, _761 + vec2(1.0));
        uvec4 _773 = uvec4(_767 - (floor(_767 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _778 = (_773.xzxz * uvec4(2654435761u)) + (_773.yyww * uvec4(2246822519u));
        uvec4 _781 = (_778 ^ (_778 >> uvec4(15u))) * uvec4(739982445u);
        uint _797 = (2u * ((((_781.x >> 31u) + ((_781.y >> 31u) << 1u)) + ((_781.z >> 31u) << 2u)) + ((_781.w >> 31u) << 3u))) & 31u;
        _808 = ((vec2(float((825968358u >> _797) & 3u), float((259139418u >> _797) & 3u)) + _753) - _761) * 0.25;
        break;
    } while(false);
    vec4 _812 = textureLod(texture0, _808, _315);
    vec3 _817 = textureLod(texture0, _808, 20.0).xyz;
    vec4 _837 = (vec4(max(_817 + ((_812.xyz - _817) * (1.0 + clamp((_299 - 1.5) * 0.25, 0.0, 1.0))), _817 * 0.300000011920928955078125), _812.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _838 = _837.xyz;
    vec3 _843 = _838 * ((_838 * ((_838 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _848 = normalize(pass_TEXCOORD6);
    float _850 = clamp(5.0 - _299, 0.0, 1.0);
    float _863;
    if ((surfaceMaps & 1) != 0)
    {
        _863 = surfaceNumbers.x * textureLod(texture1, _808, _315).x;
    }
    else
    {
        _863 = surfaceNumbers.x;
    }
    bool _869;
    if ((surfaceMaps & 4) != 0)
    {
        _869 = _850 > 0.0;
    }
    else
    {
        _869 = false;
    }
    float _879;
    if (_869)
    {
        _879 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _808, _315).x, _850);
    }
    else
    {
        _879 = surfaceNumbers.y;
    }
    float _889;
    if ((surfaceMaps & 8) != 0)
    {
        _889 = textureLod(texture4, _808, _315).x;
    }
    else
    {
        _889 = 1.0;
    }
    bool _899;
    if ((surfaceMaps & 2) != 0)
    {
        _899 = _850 > 0.0;
    }
    else
    {
        _899 = false;
    }
    vec3 _944;
    if (_899)
    {
        float _904 = surfaceNumbers.z * _850;
        vec3 _913 = ((textureLod(texture2, _808, _315).xyz * 2.0) - vec3(1.0)) * vec3(_904, _904, 1.0);
        vec3 _914 = dFdx(pass_TEXCOORD0);
        vec3 _916 = cross(dFdy(pass_TEXCOORD0), _318);
        vec3 _917 = cross(_318, _914);
        vec3 _920 = (_916 * _285) + (_917 * _289);
        vec3 _923 = (_916 * _288) + (_917 * _286);
        float _932 = inversesqrt(max(max(dot(_920, _920), dot(_923, _923)), 9.9999996826552253889678874634872e-21)) * ((dot(_914, _916) < 0.0) ? (-1.0) : 1.0);
        _944 = normalize((((_920 * _932) * _913.x) - ((_923 * _932) * _913.y)) + (_318 * _913.z));
    }
    else
    {
        _944 = _318;
    }
    float _945 = clamp(_879, 0.07999999821186065673828125, 1.0);
    vec3 _946 = dFdx(_944);
    vec3 _947 = dFdy(_944);
    float _952 = _945 * _945;
    float _958 = sqrt(sqrt(clamp((_952 * _952) + min(0.25 * (dot(_946, _946) + dot(_947, _947)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _960 = _843 * (1.0 - _863);
    vec3 _967 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _843, vec3(_863));
    float _970 = _958 * _958;
    float _971 = max(_970, 0.02999999932944774627685546875);
    vec3 _972 = _944 * _944;
    float _978 = _972.x;
    float _985 = _972.y;
    float _993 = _972.z;
    vec3 _996 = (((ambientCube[int(_944.x < 0.0)] * _978) + (ambientCube[(_944.y < 0.0) ? 3 : 2] * _985)) + (ambientCube[(_944.z < 0.0) ? 5 : 4] * _993)).xyz;
    float _1044;
    vec3 _1045;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1005 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1010 = _318 * _318;
        vec3 _1038 = ((_1005 * _1005) * bakedRange) * clamp(_996 / max((((ambientCube[int(_318.x < 0.0)] * _1010.x) + (ambientCube[(_318.y < 0.0) ? 3 : 2] * _1010.y)) + (ambientCube[(_318.z < 0.0) ? 5 : 4] * _1010.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1044 = clamp(dot(_1038, vec3(0.333000004291534423828125)) / max(dot(_996, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1045 = _1038;
    }
    else
    {
        _1044 = 1.0;
        _1045 = _996;
    }
    vec3 _1051 = reflect(-_848, _944);
    vec4 _1053 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _958) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1054 = _1053.x;
    vec2 _1064 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1054 * _1054, exp2((-9.27999973297119140625) * max(dot(_944, _848), 0.001000000047497451305389404296875))) * _1054) + _1053.y)) + _1053.zw;
    float _1075;
    _1075 = 0.0;
    float _1076;
    int _1078 = 0;
    for (;;)
    {
        bool _1088;
        if (_1078 < 16)
        {
            _1088 = _1078 < capsuleCount;
        }
        else
        {
            _1088 = false;
        }
        if (_1088)
        {
            vec3 _1093 = capsuleBodies[_1078].xyz - pass_TEXCOORD0;
            if (dot(_1093, _1093) > (capsuleBodies[_1078].w * capsuleBodies[_1078].w))
            {
                _1076 = _1075;
                int _1079 = _1078 + 1;
                _1075 = _1076;
                _1078 = _1079;
                continue;
            }
            int _1103 = int(capsuleParts[_1078].x);
            int _1106 = int(capsuleParts[_1078].y);
            float _1108;
            _1108 = _1075;
            float _1109;
            int _1111 = _1103;
            for (;;)
            {
                bool _1120;
                if (_1111 < (_1103 + _1106))
                {
                    _1120 = _1111 < 96;
                }
                else
                {
                    _1120 = false;
                }
                if (_1120)
                {
                    vec3 _1130 = ((capsuleFrom[_1111].xyz + capsuleTo[_1111].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1130, _1130) < (capsuleTo[_1111].w * capsuleTo[_1111].w))
                    {
                        vec3 _1139 = capsuleFrom[_1111].xyz - pass_TEXCOORD0;
                        vec3 _1140 = capsuleTo[_1111].xyz - pass_TEXCOORD0;
                        vec3 _1141 = _1140 - _1139;
                        float _1143 = max(dot(_1141, _1141), 9.9999999392252902907785028219223e-09);
                        float _1146 = (-dot(_1139, _1141)) / _1143;
                        vec3 _1149 = _1139 + (_1141 * clamp(_1146, 0.0, 1.0));
                        float _1151 = max(length(_1149), capsuleFrom[_1111].w);
                        float _1156 = inversesqrt(_1143);
                        vec3 _1157 = _1141 * _1156;
                        float _1159 = max(length(_1139), capsuleFrom[_1111].w);
                        float _1161 = max(length(_1140), capsuleFrom[_1111].w);
                        float _1187 = capsuleTo[_1111].w - ((0.5 * _1143) * _1156);
                        _1109 = _1108 + ((clamp((((dot(_944, _1139) / _1159) + (dot(_944, _1140) / _1161)) + ((2.0 * dot(_944, _1149)) / _1151)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1151) * _1151) / max(_1187 * _1187, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1111].w * capsuleFrom[_1111].w) / (_1151 * _1151)) + (((0.6366198062896728515625 * capsuleFrom[_1111].w) / max(length(_1139 + (_1141 * _1146)), capsuleFrom[_1111].w)) * abs((dot(_1140, _1157) / _1161) - (dot(_1139, _1157) / _1159)))));
                    }
                    else
                    {
                        _1109 = _1108;
                    }
                    _1108 = _1109;
                    _1111++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1076 = _1108;
            int _1079 = _1078 + 1;
            _1075 = _1076;
            _1078 = _1079;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1201 = (_889 * mix(surfaceRaise.y, 1.0, _751)) * exp(-_1075);
    vec3 _1400;
    do
    {
        vec3 _1347;
        bool _1348;
        int _1206 = 0;
        for (;;)
        {
            bool _1217;
            if (_1206 < 4)
            {
                _1217 = _1206 < roomCount;
            }
            else
            {
                _1217 = false;
            }
            if (_1217)
            {
                bool _1233;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1206].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1233 = all(lessThan(pass_TEXCOORD0, roomHigh[_1206].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1233 = false;
                }
                if (_1233)
                {
                    float _1240 = _1051.x;
                    float _1247;
                    if (_1240 < 0.0)
                    {
                        _1247 = min(_1240, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1247 = max(_1240, 9.9999997473787516355514526367188e-06);
                    }
                    float _1248 = _1051.y;
                    float _1255;
                    if (_1248 < 0.0)
                    {
                        _1255 = min(_1248, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1255 = max(_1248, 9.9999997473787516355514526367188e-06);
                    }
                    float _1256 = _1051.z;
                    float _1263;
                    if (_1256 < 0.0)
                    {
                        _1263 = min(_1256, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1263 = max(_1256, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1264 = vec3(_1247, _1255, _1263);
                    vec3 _1272 = max((roomLow[_1206].xyz - pass_TEXCOORD0) / _1264, (roomHigh[_1206].xyz - pass_TEXCOORD0) / _1264);
                    vec3 _1285 = normalize((pass_TEXCOORD0 + (_1264 * max(min(_1272.x, min(_1272.y, _1272.z)), 0.0))) - roomPlace[_1206].xyz);
                    float _1289 = exp2(-floor((clamp((_958 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1295 = reflectionSize * _1289;
                    vec3 _1305 = _1285 / vec3((abs(_1285.x) + abs(_1285.y)) + abs(_1285.z));
                    vec2 _1323;
                    if (_1305.y >= 0.0)
                    {
                        _1323 = _1305.xz;
                    }
                    else
                    {
                        _1323 = (vec2(1.0) - abs(_1305.zx)) * vec2((_1305.x < 0.0) ? (-1.0) : 1.0, (_1305.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1347 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1289), float(_1206)) + ((((((_1323 * 0.5) + vec2(0.5)) * (_1295 - 2.0)) + vec2(1.0)) / vec2(_1295)) * _1289)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1044, clamp(_958 * 2.0, 0.0, 1.0));
                    _1348 = true;
                    break;
                }
                _1206++;
                continue;
            }
            else
            {
                _1347 = _263;
                _1348 = false;
                break;
            }
        }
        if (_1348)
        {
            _1400 = _1347;
            break;
        }
        vec3 _1398;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1357 = _1051 * _1051;
                _1398 = (((ambientCube[int(_1051.x < 0.0)] * _1357.x) + (ambientCube[(_1051.y < 0.0) ? 3 : 2] * _1357.y)) + (ambientCube[(_1051.z < 0.0) ? 5 : 4] * _1357.z)).xyz;
                break;
            }
            float _1386 = _1051.y;
            _1398 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1386, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _970, 0.0199999995529651641845703125 + _970, _1386)));
            break;
        } while(false);
        _1400 = _1398 * _1044;
        break;
    } while(false);
    vec3 _1403 = (((_1045 * (1.0 + surfaceMoreSky)) * _960) + (_1400 * ((_967 * _1064.x) + vec3(_1064.y * clamp(50.0 * _967.y, 0.0, 1.0))))) * _1201;
    vec3 _1435;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1409 = -_944;
        _1435 = _1403 + ((((((ambientCube[int(_1409.x < 0.0)] * _978) + (ambientCube[(_1409.y < 0.0) ? 3 : 2] * _985)) + (ambientCube[(_1409.z < 0.0) ? 5 : 4] * _993)).xyz * surfaceGlow.w) * _960) * _1201);
    }
    else
    {
        _1435 = _1403;
    }
    vec3 _1927;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1450;
        int _1455;
        float _1681;
        do
        {
            _1450 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1451 = dFdx(_1450);
            vec3 _1452 = dFdy(_1450);
            vec3 _1453 = _1450 + _750;
            _1455 = shadowsEnabled;
            if (_1455 == 0)
            {
                _1681 = 0.0;
                break;
            }
            if (_323 <= 0.0)
            {
                _1681 = 1.0;
                break;
            }
            float _1462 = _1453.z;
            if (_1462 > 1.0)
            {
                _1681 = 0.0;
                break;
            }
            float _1469 = 1.0 - (32.0 * shadowTexel);
            vec2 _1473 = _1453.xy - vec2(0.5);
            vec2 _1478 = abs((_1473 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1482 = max(_1478.x, _1478.y) * 2.0;
            bool _1489;
            if (_1482 >= _1469)
            {
                _1489 = shadowCount > 1;
            }
            else
            {
                _1489 = false;
            }
            int _1490 = int(_1489);
            bool _1491 = false;
            bool _1492 = true;
            float _1508;
            if (!_1489)
            {
                _1508 = _1482;
            }
            else
            {
                vec2 _1503 = abs((_1473 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1508 = max(_1503.x, _1503.y) * 2.0;
            }
            if (_1508 >= _1469)
            {
                _1681 = 0.0;
                break;
            }
            float _1517 = _1451.x;
            float _1518 = _1452.y;
            float _1520 = _1451.y;
            float _1521 = _1452.x;
            float _1524 = _1451.z;
            float _1526 = _1452.z;
            vec3 _1556 = vec3(_1451.xy * shadowAreas[_1490].x, _1524);
            vec3 _1561 = vec3(_1452.xy * shadowAreas[_1490].x, _1526);
            int _1564 = 0;
            int _1565 = 0;
            float _1571 = shadowTexel * 0.75;
            float _1572 = _1462 - ((shadowTexelDepth / shadowAreas[_1490].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_323 * _323, 1.0)) / _323, ((length(vec2((_1524 * _1518) - (_1520 * _1526), (_1517 * _1526) - (_1524 * _1521))) / max(abs((_1517 * _1518) - (_1520 * _1521)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1578 = abs(_1556.xy) + abs(_1561.xy);
            float _1582 = max(max(_1578.x, _1578.y), 1.0000000116860974230803549289703e-07);
            float _1585 = min(1.0, (10.0 * shadowTexel) / _1582);
            float _1586 = 0.560000002384185791015625 * _1585;
            vec3 _1587 = _1556 * _1586;
            float _1588 = 0.189999997615814208984375 * _1585;
            vec3 _1589 = _1556 * _1588;
            vec3 _1590 = _1561 * _1586;
            vec3 _1591 = _1561 * _1588;
            float _1593 = shadowTexel * (-0.75);
            vec3 _1595 = (_1589 + _1590) + vec3(_1593, _1593, 0.0);
            vec2 _1599 = vec2(float(_1490 - 2 * (_1490 / 2)), 0.0) + vec3(((_1473 * shadowAreas[_1490].x) + vec2(0.5)) + shadowAreas[_1490].yz, _1572).xy;
            vec3 _1612 = (_1587 - _1591) + vec3(_1571, _1593, 0.0);
            vec3 _1626 = (_1591 - _1587) + vec3(_1593, _1571, 0.0);
            vec3 _1640 = (vec3(_1571, _1571, 0.0) - _1589) - _1590;
            float _1653 = 2.5 * shadowTexel;
            float _1664 = clamp(((((((textureLod(shadowMap, vec3((_1599 + _1595.xy) * shadowSpace, _1572 + min(_1595.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1599 + _1612.xy) * shadowSpace, _1572 + min(_1612.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1599 + _1626.xy) * shadowSpace, _1572 + min(_1626.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1599 + _1640.xy) * shadowSpace, _1572 + min(_1640.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1653 / clamp(1.5 * _1582, shadowTexel * 0.3125, _1653), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1665 = 2;
            int _1666 = 1;
            float _1680;
            if ((_1489 ? 2 : 1) < shadowCount)
            {
                _1680 = 1.0 - _1664;
            }
            else
            {
                _1680 = (1.0 - _1664) * clamp((_1469 - _1508) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1681 = _1680;
            break;
        } while(false);
        float _1682 = 1.0 - _1681;
        bool _1689;
        if (_1455 != 0)
        {
            _1689 = shadowCount == 0;
        }
        else
        {
            _1689 = true;
        }
        bool _1695;
        if (!_1689)
        {
            _1695 = _1450.z > 1.0;
        }
        else
        {
            _1695 = true;
        }
        bool _1720;
        if (!_1695)
        {
            int _1701 = shadowCount - 1;
            vec2 _1710 = abs(((_1450.xy - vec2(0.5)) * shadowAreas[_1701].x) + shadowAreas[_1701].yz);
            _1720 = (max(_1710.x, _1710.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1720 = true;
        }
        float _1844;
        if (_1720)
        {
            float _1726 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1728;
            _1728 = 1.0;
            float _1729;
            int _1731 = 0;
            for (;;)
            {
                bool _1741;
                if (_1731 < 16)
                {
                    _1741 = _1731 < capsuleCount;
                }
                else
                {
                    _1741 = false;
                }
                if (_1741)
                {
                    vec3 _1746 = capsuleBodies[_1731].xyz - pass_TEXCOORD0;
                    vec3 _1750 = _1746 - (_322 * clamp(dot(_1746, _322), 0.0, 10000.0));
                    if (dot(_1750, _1750) > (capsuleParts[_1731].z * capsuleParts[_1731].z))
                    {
                        _1729 = _1728;
                        int _1732 = _1731 + 1;
                        _1728 = _1729;
                        _1731 = _1732;
                        continue;
                    }
                    int _1760 = int(capsuleParts[_1731].x);
                    int _1763 = int(capsuleParts[_1731].y);
                    float _1765;
                    _1765 = _1728;
                    float _1766;
                    int _1768 = _1760;
                    for (;;)
                    {
                        bool _1777;
                        if (_1768 < (_1760 + _1763))
                        {
                            _1777 = _1768 < 96;
                        }
                        else
                        {
                            _1777 = false;
                        }
                        if (_1777)
                        {
                            float _1842;
                            do
                            {
                                vec3 _1785 = capsuleFrom[_1768].xyz - pass_TEXCOORD0;
                                vec3 _1789 = capsuleTo[_1768].xyz - capsuleFrom[_1768].xyz;
                                float _1791 = max(dot(_1789, _1789), 9.9999999392252902907785028219223e-09);
                                float _1792 = dot(_322, _1789);
                                float _1794 = dot(_1789, _1785);
                                float _1796 = _1791 - (_1792 * _1792);
                                vec3 _1801 = _1785 + (_1789 * clamp((-_1794) / _1791, 0.0, 1.0));
                                if (dot(_1801, _1801) < ((2.25 * capsuleFrom[_1768].w) * capsuleFrom[_1768].w))
                                {
                                    _1842 = 1.0;
                                    break;
                                }
                                float _1817;
                                if (_1796 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1817 = clamp(((dot(_322, _1785) * _1791) - (_1792 * _1794)) / _1796, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1817 = 0.0;
                                }
                                vec3 _1823 = _1785 + (_1789 * clamp(((_1792 * _1817) - _1794) / _1791, 0.0, 1.0));
                                float _1825 = clamp(dot(_322, _1823), 0.0, 10000.0);
                                float _1826 = max(_1825, capsuleFrom[_1768].w);
                                float _1830 = length(_1823 - (_322 * _1825)) / _1826;
                                float _1831 = capsuleFrom[_1768].w / _1826;
                                _1842 = 1.0 - clamp((min(_1830 + _1831, _1726) - max(_1830 - _1831, -_1726)) / (2.0 * _1726), 0.0, 1.0);
                                break;
                            } while(false);
                            _1766 = _1765 * _1842;
                            _1765 = _1766;
                            _1768++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1729 = _1765;
                    int _1732 = _1731 + 1;
                    _1728 = _1729;
                    _1731 = _1732;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1844 = _1682 * _1728;
        }
        else
        {
            _1844 = _1682;
        }
        float _1846 = dot(_944, _322);
        vec3 _1849 = normalize(_322 + _848);
        vec3 _1850 = cross(_944, _1849);
        float _1852 = clamp(dot(_322, _1849), 0.0, 1.0);
        float _1855 = clamp(dot(_944, _1849), 0.0, 1.0) * _971;
        float _1859 = _971 / (dot(_1850, _1850) + (_1855 * _1855));
        float _1923;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1923 = 1.0;
                break;
            }
            vec2 _1900 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1902 = abs(_1900 - vec2(0.5));
            _1923 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1900, 0.0).x, clamp((0.5 - max(_1902.x, _1902.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1927 = _1435 + ((((sunColor * clamp(_1846, 0.0, 1.0)) * (_960 + (_967 * min((_1859 * _1859) / (max(_1852 * _1852, 0.100000001490116119384765625) * ((_971 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _960) * (surfaceGlow.w * clamp(-_1846, 0.0, 1.0)))) * ((_1844 * _749) * _1923));
    }
    else
    {
        _1927 = _1435;
    }
    vec3 _1929;
    _1929 = _1927;
    vec3 _1930;
    int _1932 = 0;
    for (;;)
    {
        bool _1942;
        if (_1932 < 32)
        {
            _1942 = _1932 < lightCount;
        }
        else
        {
            _1942 = false;
        }
        if (_1942)
        {
            vec3 _1947 = lightPlace[_1932].xyz - pass_TEXCOORD0;
            float _1948 = dot(_1947, _1947);
            float _1951 = lightPlace[_1932].w * lightPlace[_1932].w;
            if (_1948 < _1951)
            {
                int _1963 = int(lightColor[_1932].w) & 3;
                vec3 _1976;
                if (_1963 >= 2)
                {
                    _1976 = _1947 + (lightSide[_1932].xyz * clamp((-dot(_1947, lightSide[_1932].xyz)) / max(dot(lightSide[_1932].xyz, lightSide[_1932].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1976 = _1947;
                }
                float _1977 = dot(_1976, _1976);
                vec3 _1980 = _1976 * inversesqrt(max(_1977, 9.9999999747524270787835121154785e-07));
                float _1981 = _1948 / _1951;
                float _1984 = clamp(1.0 - (_1981 * _1981), 0.0, 1.0);
                float _1990 = (_1984 * _1984) / max(_1977, max(lightAim[_1932].w * lightAim[_1932].w, 0.00999999977648258209228515625));
                float _2014;
                if (_1963 == 1)
                {
                    float _2002 = clamp((dot(-_1980, lightAim[_1932].xyz) - lightSide[_1932].x) * lightSide[_1932].y, 0.0, 1.0);
                    _2014 = _1990 * (_2002 * _2002);
                }
                else
                {
                    float _2013;
                    if (_1963 == 2)
                    {
                        _2013 = _1990 * clamp(-dot(_1980, lightAim[_1932].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2013 = _1990;
                    }
                    _2014 = _2013;
                }
                bvec3 _2023 = bvec3((int(lightColor[_1932].w) & 64) != 0);
                vec3 _2028 = normalize(_1980 + _848);
                vec3 _2029 = cross(_944, _2028);
                float _2031 = clamp(dot(_1980, _2028), 0.0, 1.0);
                float _2034 = clamp(dot(_944, _2028), 0.0, 1.0) * _971;
                float _2038 = _971 / (dot(_2029, _2029) + (_2034 * _2034));
                vec3 _2050 = (min(lightColor[_1932].xyz * _2014, vec3(1000.0)) * clamp(dot(_944, _1980), 0.0, 1.0)) * (vec3(_2023.x ? vec3(0.0).x : _960.x, _2023.y ? vec3(0.0).y : _960.y, _2023.z ? vec3(0.0).z : _960.z) + (_967 * min((_2038 * _2038) / (max(_2031 * _2031, 0.100000001490116119384765625) * ((_971 * 4.0) + 2.0)), 64.0)));
                bool _2056;
                if (lightColor[_1932].w >= 128.0)
                {
                    _2056 = any(greaterThan(_2050, vec3(0.0)));
                }
                else
                {
                    _2056 = false;
                }
                vec3 _2185;
                if (_2056)
                {
                    float _2060 = max(length(_1947), 0.001000000047497451305389404296875);
                    vec3 _2062 = _1947 / vec3(_2060);
                    float _2067 = max(max(lightAim[_1932].w, 0.0199999995529651641845703125) / _2060, 0.00200000009499490261077880859375);
                    float _2069;
                    _2069 = 1.0;
                    float _2070;
                    int _2072 = 0;
                    for (;;)
                    {
                        bool _2082;
                        if (_2072 < 16)
                        {
                            _2082 = _2072 < capsuleCount;
                        }
                        else
                        {
                            _2082 = false;
                        }
                        if (_2082)
                        {
                            vec3 _2087 = capsuleBodies[_2072].xyz - pass_TEXCOORD0;
                            vec3 _2091 = _2087 - (_2062 * clamp(dot(_2087, _2062), 0.0, _2060));
                            if (dot(_2091, _2091) > (capsuleParts[_2072].z * capsuleParts[_2072].z))
                            {
                                _2070 = _2069;
                                int _2073 = _2072 + 1;
                                _2069 = _2070;
                                _2072 = _2073;
                                continue;
                            }
                            int _2101 = int(capsuleParts[_2072].x);
                            int _2104 = int(capsuleParts[_2072].y);
                            float _2106;
                            _2106 = _2069;
                            float _2107;
                            int _2109 = _2101;
                            for (;;)
                            {
                                bool _2118;
                                if (_2109 < (_2101 + _2104))
                                {
                                    _2118 = _2109 < 96;
                                }
                                else
                                {
                                    _2118 = false;
                                }
                                if (_2118)
                                {
                                    float _2183;
                                    do
                                    {
                                        vec3 _2126 = capsuleFrom[_2109].xyz - pass_TEXCOORD0;
                                        vec3 _2130 = capsuleTo[_2109].xyz - capsuleFrom[_2109].xyz;
                                        float _2132 = max(dot(_2130, _2130), 9.9999999392252902907785028219223e-09);
                                        float _2133 = dot(_2062, _2130);
                                        float _2135 = dot(_2130, _2126);
                                        float _2137 = _2132 - (_2133 * _2133);
                                        vec3 _2142 = _2126 + (_2130 * clamp((-_2135) / _2132, 0.0, 1.0));
                                        if (dot(_2142, _2142) < ((2.25 * capsuleFrom[_2109].w) * capsuleFrom[_2109].w))
                                        {
                                            _2183 = 1.0;
                                            break;
                                        }
                                        float _2158;
                                        if (_2137 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2158 = clamp(((dot(_2062, _2126) * _2132) - (_2133 * _2135)) / _2137, 0.0, _2060);
                                        }
                                        else
                                        {
                                            _2158 = 0.0;
                                        }
                                        vec3 _2164 = _2126 + (_2130 * clamp(((_2133 * _2158) - _2135) / _2132, 0.0, 1.0));
                                        float _2166 = clamp(dot(_2062, _2164), 0.0, _2060);
                                        float _2167 = max(_2166, capsuleFrom[_2109].w);
                                        float _2171 = length(_2164 - (_2062 * _2166)) / _2167;
                                        float _2172 = capsuleFrom[_2109].w / _2167;
                                        _2183 = 1.0 - clamp((min(_2171 + _2172, _2067) - max(_2171 - _2172, -_2067)) / (2.0 * _2067), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2107 = _2106 * _2183;
                                    _2106 = _2107;
                                    _2109++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2070 = _2106;
                            int _2073 = _2072 + 1;
                            _2069 = _2070;
                            _2072 = _2073;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2185 = _2050 * _2069;
                }
                else
                {
                    _2185 = _2050;
                }
                _1930 = _1929 + _2185;
            }
            else
            {
                _1930 = _1929;
            }
            _1929 = _1930;
            _1932++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2205;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2198 = textureLod(texture5, _808, _315).xyz;
        _2205 = surfaceGlow.xyz * (_2198 * ((_2198 * ((_2198 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2205 = surfaceGlow.xyz;
    }
    vec3 _2209 = (_1929 + _2205) * exposure;
    vec3 _2284;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2284 = _2209;
            break;
        }
        vec3 _2219 = pass_TEXCOORD0 - viewPos;
        float _2221 = max(length(_2219), 0.001000000047497451305389404296875);
        float _2223 = dot(_2219, _321) / _2221;
        float _2226 = airAhead * airAhead;
        float _2232 = inversesqrt(max((1.0 + _2226) - ((2.0 * airAhead) * _2223), 9.9999997473787516355514526367188e-05));
        float _2261 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2264 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2265 = _2264 - _2261;
        float _2279;
        if (abs(_2265) > 0.001000000047497451305389404296875)
        {
            _2279 = (exp(-_2261) - exp(-_2264)) / _2265;
        }
        else
        {
            _2279 = exp(-_2261);
        }
        _2284 = mix(((airEven * (1.0 + (_2223 * _2223))) + (airForward * ((((1.0 - _2226) * _2232) * _2232) * _2232))) + airAround, _2209, exp((-airHides) * (_2221 * _2279)));
        break;
    } while(false);
    vec3 _2322;
    if (isUnbounded != 0)
    {
        _2322 = _2284;
    }
    else
    {
        vec3 _2321;
        do
        {
            float _2297 = max(_2284.x, max(_2284.y, _2284.z));
            if (_2297 < 0.7599999904632568359375)
            {
                _2321 = _2284;
                break;
            }
            float _2303 = 1.0 - (0.0576000027358531951904296875 / (_2297 + (-0.519999980926513671875)));
            _2321 = mix(mix(vec3(_2303), (_2284 * _2303) / vec3(_2297), vec3(1.0 / ((0.1500000059604644775390625 * (_2297 - _2303)) + 1.0))), mix(_2284, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2284, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2284)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2322 = _2321;
    }
    vec3 _2394;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2394 = _2322;
            break;
        }
        vec3 _2330 = pass_TEXCOORD0 - viewPos;
        float _2335 = sqrt(dot(_2330, _2330) * dot(_321.xz, _321.xz));
        float _2344;
        if (_2335 > 9.9999997473787516355514526367188e-05)
        {
            _2344 = clamp(dot(_2330.xz, _321.xz) / _2335, 0.0, 1.0);
        }
        else
        {
            _2344 = 0.0;
        }
        float _2371 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2374 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2375 = _2374 - _2371;
        float _2389;
        if (abs(_2375) > 0.001000000047497451305389404296875)
        {
            _2389 = (exp(-_2371) - exp(-_2374)) / _2375;
        }
        else
        {
            _2389 = exp(-_2371);
        }
        _2394 = mix(mix(fogColor, fogSunColor, vec3(_2344)) + (fogGlow * pow(clamp(dot(normalize(_2330), _321), 0.0, 1.0), 12.0)), _2322, vec3(exp(((-fogThickness) * length(_2330)) * _2389)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2394, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _837.w);
    gl_FragDepth = _752;
}
