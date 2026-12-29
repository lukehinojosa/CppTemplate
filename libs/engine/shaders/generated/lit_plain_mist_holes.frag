// Made from lit_plain_mist_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 3955bc63d8ab630e
uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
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

uniform sampler2D texture0;
uniform sampler2D texture1;
uniform sampler2D texture3;
uniform sampler2D texture4;
uniform sampler2D texture2;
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
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _230 = texture(texture0, pass_TEXCOORD1);
    vec4 _235 = (_230 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _236 = _235.w;
    if (_236 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _242 = _235.xyz;
    vec3 _247 = _242 * ((_242 * ((_242 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _252 = normalize(pass_TEXCOORD3);
    vec3 _256 = normalize(viewPos - pass_TEXCOORD0);
    float _269;
    if ((surfaceMaps & 1) != 0)
    {
        _269 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _269 = surfaceNumbers.x;
    }
    float _280;
    if ((surfaceMaps & 4) != 0)
    {
        _280 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _280 = surfaceNumbers.y;
    }
    float _290;
    if ((surfaceMaps & 8) != 0)
    {
        _290 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _290 = 1.0;
    }
    vec3 _342;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _305 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _306 = dFdx(pass_TEXCOORD1);
        vec2 _307 = dFdy(pass_TEXCOORD1);
        vec3 _308 = dFdx(pass_TEXCOORD0);
        vec3 _310 = cross(dFdy(pass_TEXCOORD0), _252);
        vec3 _311 = cross(_252, _308);
        vec3 _316 = (_310 * _306.x) + (_311 * _307.x);
        vec3 _321 = (_310 * _306.y) + (_311 * _307.y);
        float _330 = inversesqrt(max(max(dot(_316, _316), dot(_321, _321)), 9.9999996826552253889678874634872e-21)) * ((dot(_308, _310) < 0.0) ? (-1.0) : 1.0);
        _342 = normalize((((_316 * _330) * _305.x) - ((_321 * _330) * _305.y)) + (_252 * _305.z));
    }
    else
    {
        _342 = _252;
    }
    vec3 _390;
    float _391;
    if (surfaceWetness > 0.0)
    {
        vec3 _348 = pass_TEXCOORD0 * 9.0;
        float _349 = _348.x;
        float _350 = _348.z;
        float _358 = _348.y;
        float _383 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_349 + (2.099999904632568359375 * sin(_350 * 0.699999988079071044921875))) + sin((_350 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_349 * 0.800000011920928955078125) + _358)))) + (0.5 * sin(((_349 + _350) * 2.900000095367431640625) + (_358 * 2.0)))) * 0.01200000010430812835693359375)));
        _390 = _247 * mix(1.0, 0.5, _383 * (1.0 - _269));
        _391 = mix(_280, min(_280, 0.180000007152557373046875), _383);
    }
    else
    {
        _390 = _247;
        _391 = _280;
    }
    float _392 = clamp(_391, 0.07999999821186065673828125, 1.0);
    vec3 _393 = dFdx(_342);
    vec3 _394 = dFdy(_342);
    float _399 = _392 * _392;
    float _405 = sqrt(sqrt(clamp((_399 * _399) + min(0.25 * (dot(_393, _393) + dot(_394, _394)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _407 = _390 * (1.0 - _269);
    vec3 _414 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _390, vec3(_269));
    vec3 _419 = normalize(sunDirection);
    float _420 = _405 * _405;
    float _421 = max(_420, 0.02999999932944774627685546875);
    vec3 _422 = _342 * _342;
    float _428 = _422.x;
    float _435 = _422.y;
    float _443 = _422.z;
    vec3 _446 = (((ambientCube[int(_342.x < 0.0)] * _428) + (ambientCube[(_342.y < 0.0) ? 3 : 2] * _435)) + (ambientCube[(_342.z < 0.0) ? 5 : 4] * _443)).xyz;
    float _494;
    vec3 _495;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _455 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _460 = _252 * _252;
        vec3 _488 = ((_455 * _455) * bakedRange) * clamp(_446 / max((((ambientCube[int(_252.x < 0.0)] * _460.x) + (ambientCube[(_252.y < 0.0) ? 3 : 2] * _460.y)) + (ambientCube[(_252.z < 0.0) ? 5 : 4] * _460.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _494 = clamp(dot(_488, vec3(0.333000004291534423828125)) / max(dot(_446, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _495 = _488;
    }
    else
    {
        _494 = 1.0;
        _495 = _446;
    }
    vec3 _501 = reflect(-_256, _342);
    vec4 _503 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _405) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _504 = _503.x;
    vec2 _514 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_504 * _504, exp2((-9.27999973297119140625) * max(dot(_342, _256), 0.001000000047497451305389404296875))) * _504) + _503.y)) + _503.zw;
    vec3 _573;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _532 = _501 * _501;
            _573 = (((ambientCube[int(_501.x < 0.0)] * _532.x) + (ambientCube[(_501.y < 0.0) ? 3 : 2] * _532.y)) + (ambientCube[(_501.z < 0.0) ? 5 : 4] * _532.z)).xyz;
            break;
        }
        float _561 = _501.y;
        _573 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_561, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _420, 0.0199999995529651641845703125 + _420, _561)));
        break;
    } while(false);
    vec3 _577 = (((_495 * (1.0 + surfaceMoreSky)) * _407) + ((_573 * _494) * ((_414 * _514.x) + vec3(_514.y * clamp(50.0 * _414.y, 0.0, 1.0))))) * _290;
    vec3 _609;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _583 = -_342;
        _609 = _577 + ((((((ambientCube[int(_583.x < 0.0)] * _428) + (ambientCube[(_583.y < 0.0) ? 3 : 2] * _435)) + (ambientCube[(_583.z < 0.0) ? 5 : 4] * _443)).xyz * surfaceGlow.w) * _407) * _290);
    }
    else
    {
        _609 = _577;
    }
    vec3 _938;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _855;
        do
        {
            vec3 _624 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _625 = dFdx(_624);
            vec3 _626 = dFdy(_624);
            if (shadowsEnabled == 0)
            {
                _855 = 0.0;
                break;
            }
            float _632 = dot(_252, _419);
            if (_632 <= 0.0)
            {
                _855 = 1.0;
                break;
            }
            float _636 = _624.z;
            if (_636 > 1.0)
            {
                _855 = 0.0;
                break;
            }
            float _643 = 1.0 - (32.0 * shadowTexel);
            vec2 _647 = _624.xy - vec2(0.5);
            vec2 _652 = abs((_647 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _656 = max(_652.x, _652.y) * 2.0;
            bool _663;
            if (_656 >= _643)
            {
                _663 = shadowCount > 1;
            }
            else
            {
                _663 = false;
            }
            int _664 = int(_663);
            bool _665 = false;
            bool _666 = true;
            float _682;
            if (!_663)
            {
                _682 = _656;
            }
            else
            {
                vec2 _677 = abs((_647 * shadowAreas[1].x) + shadowAreas[1].yz);
                _682 = max(_677.x, _677.y) * 2.0;
            }
            if (_682 >= _643)
            {
                _855 = 0.0;
                break;
            }
            float _691 = _625.x;
            float _692 = _626.y;
            float _694 = _625.y;
            float _695 = _626.x;
            float _698 = _625.z;
            float _700 = _626.z;
            vec3 _730 = vec3(_625.xy * shadowAreas[_664].x, _698);
            vec3 _735 = vec3(_626.xy * shadowAreas[_664].x, _700);
            int _738 = 0;
            int _739 = 0;
            float _745 = shadowTexel * 0.75;
            float _746 = _636 - ((shadowTexelDepth / shadowAreas[_664].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_632 * _632, 1.0)) / _632, ((length(vec2((_698 * _692) - (_694 * _700), (_691 * _700) - (_698 * _695))) / max(abs((_691 * _692) - (_694 * _695)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _752 = abs(_730.xy) + abs(_735.xy);
            float _756 = max(max(_752.x, _752.y), 1.0000000116860974230803549289703e-07);
            float _759 = min(1.0, (10.0 * shadowTexel) / _756);
            float _760 = 0.560000002384185791015625 * _759;
            vec3 _761 = _730 * _760;
            float _762 = 0.189999997615814208984375 * _759;
            vec3 _763 = _730 * _762;
            vec3 _764 = _735 * _760;
            vec3 _765 = _735 * _762;
            float _767 = shadowTexel * (-0.75);
            vec3 _769 = (_763 + _764) + vec3(_767, _767, 0.0);
            vec2 _773 = vec2(float(_664 - 2 * (_664 / 2)), 0.0) + vec3(((_647 * shadowAreas[_664].x) + vec2(0.5)) + shadowAreas[_664].yz, _746).xy;
            vec3 _786 = (_761 - _765) + vec3(_745, _767, 0.0);
            vec3 _800 = (_765 - _761) + vec3(_767, _745, 0.0);
            vec3 _814 = (vec3(_745, _745, 0.0) - _763) - _764;
            float _827 = 2.5 * shadowTexel;
            float _838 = clamp(((((((textureLod(shadowMap, vec3((_773 + _769.xy) * shadowSpace, _746 + min(_769.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_773 + _786.xy) * shadowSpace, _746 + min(_786.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_773 + _800.xy) * shadowSpace, _746 + min(_800.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_773 + _814.xy) * shadowSpace, _746 + min(_814.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _827 / clamp(1.5 * _756, shadowTexel * 0.3125, _827), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _839 = 2;
            int _840 = 1;
            float _854;
            if ((_663 ? 2 : 1) < shadowCount)
            {
                _854 = 1.0 - _838;
            }
            else
            {
                _854 = (1.0 - _838) * clamp((_643 - _682) * 8.3333339691162109375, 0.0, 1.0);
            }
            _855 = _854;
            break;
        } while(false);
        float _857 = dot(_342, _419);
        vec3 _860 = normalize(_419 + _256);
        vec3 _861 = cross(_342, _860);
        float _863 = clamp(dot(_419, _860), 0.0, 1.0);
        float _866 = clamp(dot(_342, _860), 0.0, 1.0) * _421;
        float _870 = _421 / (dot(_861, _861) + (_866 * _866));
        float _934;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _934 = 1.0;
                break;
            }
            vec2 _911 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _913 = abs(_911 - vec2(0.5));
            _934 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _911, 0.0).x, clamp((0.5 - max(_913.x, _913.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _938 = _609 + ((((sunColor * clamp(_857, 0.0, 1.0)) * (_407 + (_414 * min((_870 * _870) / (max(_863 * _863, 0.100000001490116119384765625) * ((_421 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _407) * (surfaceGlow.w * clamp(-_857, 0.0, 1.0)))) * ((1.0 - _855) * _934));
    }
    else
    {
        _938 = _609;
    }
    vec3 _940;
    _940 = _938;
    vec3 _941;
    int _943 = 0;
    for (;;)
    {
        bool _953;
        if (_943 < 32)
        {
            _953 = _943 < lightCount;
        }
        else
        {
            _953 = false;
        }
        if (_953)
        {
            vec3 _958 = lightPlace[_943].xyz - pass_TEXCOORD0;
            float _959 = dot(_958, _958);
            float _962 = lightPlace[_943].w * lightPlace[_943].w;
            if (_959 < _962)
            {
                int _974 = int(lightColor[_943].w) & 3;
                vec3 _987;
                if (_974 >= 2)
                {
                    _987 = _958 + (lightSide[_943].xyz * clamp((-dot(_958, lightSide[_943].xyz)) / max(dot(lightSide[_943].xyz, lightSide[_943].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _987 = _958;
                }
                float _988 = dot(_987, _987);
                vec3 _991 = _987 * inversesqrt(max(_988, 9.9999999747524270787835121154785e-07));
                float _992 = _959 / _962;
                float _995 = clamp(1.0 - (_992 * _992), 0.0, 1.0);
                float _1001 = (_995 * _995) / max(_988, max(lightAim[_943].w * lightAim[_943].w, 0.00999999977648258209228515625));
                float _1025;
                if (_974 == 1)
                {
                    float _1013 = clamp((dot(-_991, lightAim[_943].xyz) - lightSide[_943].x) * lightSide[_943].y, 0.0, 1.0);
                    _1025 = _1001 * (_1013 * _1013);
                }
                else
                {
                    float _1024;
                    if (_974 == 2)
                    {
                        _1024 = _1001 * clamp(-dot(_991, lightAim[_943].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1024 = _1001;
                    }
                    _1025 = _1024;
                }
                bvec3 _1034 = bvec3((int(lightColor[_943].w) & 64) != 0);
                vec3 _1039 = normalize(_991 + _256);
                vec3 _1040 = cross(_342, _1039);
                float _1042 = clamp(dot(_991, _1039), 0.0, 1.0);
                float _1045 = clamp(dot(_342, _1039), 0.0, 1.0) * _421;
                float _1049 = _421 / (dot(_1040, _1040) + (_1045 * _1045));
                _941 = _940 + ((min(lightColor[_943].xyz * _1025, vec3(1000.0)) * clamp(dot(_342, _991), 0.0, 1.0)) * (vec3(_1034.x ? vec3(0.0).x : _407.x, _1034.y ? vec3(0.0).y : _407.y, _1034.z ? vec3(0.0).z : _407.z) + (_414 * min((_1049 * _1049) / (max(_1042 * _1042, 0.100000001490116119384765625) * ((_421 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _941 = _940;
            }
            _940 = _941;
            _943++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1081;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1074 = texture(texture5, pass_TEXCOORD1).xyz;
        _1081 = surfaceGlow.xyz * (_1074 * ((_1074 * ((_1074 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1081 = surfaceGlow.xyz;
    }
    vec3 _1085 = (_940 + _1081) * exposure;
    vec3 _1158;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1158 = _1085;
            break;
        }
        vec3 _1093 = pass_TEXCOORD0 - viewPos;
        float _1095 = max(length(_1093), 0.001000000047497451305389404296875);
        float _1097 = dot(_1093, sunDirection) / _1095;
        float _1100 = airAhead * airAhead;
        float _1106 = inversesqrt(max((1.0 + _1100) - ((2.0 * airAhead) * _1097), 9.9999997473787516355514526367188e-05));
        float _1135 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1138 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1139 = _1138 - _1135;
        float _1153;
        if (abs(_1139) > 0.001000000047497451305389404296875)
        {
            _1153 = (exp(-_1135) - exp(-_1138)) / _1139;
        }
        else
        {
            _1153 = exp(-_1135);
        }
        _1158 = mix(((airEven * (1.0 + (_1097 * _1097))) + (airForward * ((((1.0 - _1100) * _1106) * _1106) * _1106))) + airAround, _1085, exp((-airHides) * (_1095 * _1153)));
        break;
    } while(false);
    vec3 _1196;
    if (isUnbounded != 0)
    {
        _1196 = _1158;
    }
    else
    {
        vec3 _1195;
        do
        {
            float _1171 = max(_1158.x, max(_1158.y, _1158.z));
            if (_1171 < 0.7599999904632568359375)
            {
                _1195 = _1158;
                break;
            }
            float _1177 = 1.0 - (0.0576000027358531951904296875 / (_1171 + (-0.519999980926513671875)));
            _1195 = mix(mix(vec3(_1177), (_1158 * _1177) / vec3(_1171), vec3(1.0 / ((0.1500000059604644775390625 * (_1171 - _1177)) + 1.0))), mix(_1158, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1158, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1158)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1196 = _1195;
    }
    bool _1201;
    vec3 _1219;
    do
    {
        _1201 = mistAhead.w <= 0.0;
        if (_1201)
        {
            _1219 = viewPos;
            break;
        }
        vec3 _1206 = pass_TEXCOORD0 - mistEye;
        _1219 = mistEye + (_1206 * min(1.0 / max(dot(_1206, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1291;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1291 = _1196;
            break;
        }
        vec3 _1227 = pass_TEXCOORD0 - _1219;
        float _1232 = sqrt(dot(_1227, _1227) * dot(sunDirection.xz, sunDirection.xz));
        float _1241;
        if (_1232 > 9.9999997473787516355514526367188e-05)
        {
            _1241 = clamp(dot(_1227.xz, sunDirection.xz) / _1232, 0.0, 1.0);
        }
        else
        {
            _1241 = 0.0;
        }
        float _1268 = max((_1219.y - fogFloor) * fogThinning, -4.0);
        float _1271 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1272 = _1271 - _1268;
        float _1286;
        if (abs(_1272) > 0.001000000047497451305389404296875)
        {
            _1286 = (exp(-_1268) - exp(-_1271)) / _1272;
        }
        else
        {
            _1286 = exp(-_1268);
        }
        _1291 = mix(mix(fogColor, fogSunColor, vec3(_1241)) + (fogGlow * pow(clamp(dot(normalize(_1227), sunDirection), 0.0, 1.0), 12.0)), _1196, vec3(exp(((-fogThickness) * length(_1227)) * _1286)));
        break;
    } while(false);
    vec3 _1425;
    do
    {
        if (_1201)
        {
            _1425 = _1291;
            break;
        }
        vec3 _1298 = pass_TEXCOORD0 - mistEye;
        float _1302 = dot(_1298, mistAhead.xyz);
        vec2 _1316 = vec2(0.5) + ((vec2(dot(_1298, mistAcross.xyz), dot(_1298, mistUpward.xyz)) * 0.5) / vec2(max(_1302, 9.9999997473787516355514526367188e-05)));
        float _1324 = sqrt(clamp(_1302 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1327 = floor(_1324 + (-0.5));
        float _1328 = (_1324 - 1.0) - _1327;
        float _1329 = _1327 - 1.0;
        vec4 _1354;
        do
        {
            if (_1329 < 0.0)
            {
                _1354 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1344 = mistTile.xy * 0.5;
            _1354 = textureLod(mistMap, (vec2(_1329 - mistTile.z * trunc(_1329 / mistTile.z), floor(_1329 / mistTile.z)) + clamp(_1316, _1344, vec2(1.0) - _1344)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1355 = 0.5 - _1328;
        float _1361 = min(_1327 + 1.0, mistUpward.w - 1.0);
        vec4 _1386;
        do
        {
            if (_1361 < 0.0)
            {
                _1386 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1376 = mistTile.xy * 0.5;
            _1386 = textureLod(mistMap, (vec2(_1361 - mistTile.z * trunc(_1361 / mistTile.z), floor(_1361 / mistTile.z)) + clamp(_1316, _1376, vec2(1.0) - _1376)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1387 = 0.5 + _1328;
        vec4 _1415;
        do
        {
            if (_1327 < 0.0)
            {
                _1415 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1405 = mistTile.xy * 0.5;
            _1415 = textureLod(mistMap, (vec2(_1327 - mistTile.z * trunc(_1327 / mistTile.z), floor(_1327 / mistTile.z)) + clamp(_1316, _1405, vec2(1.0) - _1405)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1420 = ((_1354 * ((0.5 * _1355) * _1355)) + (_1415 * (0.75 - (_1328 * _1328)))) + (_1386 * ((0.5 * _1387) * _1387));
        _1425 = (_1291 * _1420.w) + _1420.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1425, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _236);
}
