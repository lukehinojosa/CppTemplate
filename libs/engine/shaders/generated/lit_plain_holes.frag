// Made from lit_plain_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. f3ac79ec2741a2bf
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

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _220 = texture(texture0, pass_TEXCOORD1);
    vec4 _225 = (_220 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _226 = _225.w;
    if (_226 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _232 = _225.xyz;
    vec3 _237 = _232 * ((_232 * ((_232 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _242 = normalize(pass_TEXCOORD3);
    vec3 _246 = normalize(viewPos - pass_TEXCOORD0);
    float _259;
    if ((surfaceMaps & 1) != 0)
    {
        _259 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _259 = surfaceNumbers.x;
    }
    float _270;
    if ((surfaceMaps & 4) != 0)
    {
        _270 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _270 = surfaceNumbers.y;
    }
    float _280;
    if ((surfaceMaps & 8) != 0)
    {
        _280 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _280 = 1.0;
    }
    vec3 _332;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _295 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _296 = dFdx(pass_TEXCOORD1);
        vec2 _297 = dFdy(pass_TEXCOORD1);
        vec3 _298 = dFdx(pass_TEXCOORD0);
        vec3 _300 = cross(dFdy(pass_TEXCOORD0), _242);
        vec3 _301 = cross(_242, _298);
        vec3 _306 = (_300 * _296.x) + (_301 * _297.x);
        vec3 _311 = (_300 * _296.y) + (_301 * _297.y);
        float _320 = inversesqrt(max(max(dot(_306, _306), dot(_311, _311)), 9.9999996826552253889678874634872e-21)) * ((dot(_298, _300) < 0.0) ? (-1.0) : 1.0);
        _332 = normalize((((_306 * _320) * _295.x) - ((_311 * _320) * _295.y)) + (_242 * _295.z));
    }
    else
    {
        _332 = _242;
    }
    vec3 _380;
    float _381;
    if (surfaceWetness > 0.0)
    {
        vec3 _338 = pass_TEXCOORD0 * 9.0;
        float _339 = _338.x;
        float _340 = _338.z;
        float _348 = _338.y;
        float _373 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_339 + (2.099999904632568359375 * sin(_340 * 0.699999988079071044921875))) + sin((_340 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_339 * 0.800000011920928955078125) + _348)))) + (0.5 * sin(((_339 + _340) * 2.900000095367431640625) + (_348 * 2.0)))) * 0.01200000010430812835693359375)));
        _380 = _237 * mix(1.0, 0.5, _373 * (1.0 - _259));
        _381 = mix(_270, min(_270, 0.180000007152557373046875), _373);
    }
    else
    {
        _380 = _237;
        _381 = _270;
    }
    float _382 = clamp(_381, 0.07999999821186065673828125, 1.0);
    vec3 _383 = dFdx(_332);
    vec3 _384 = dFdy(_332);
    float _389 = _382 * _382;
    float _395 = sqrt(sqrt(clamp((_389 * _389) + min(0.25 * (dot(_383, _383) + dot(_384, _384)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _397 = _380 * (1.0 - _259);
    vec3 _404 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _380, vec3(_259));
    vec3 _409 = normalize(sunDirection);
    float _410 = _395 * _395;
    float _411 = max(_410, 0.02999999932944774627685546875);
    vec3 _412 = _332 * _332;
    float _418 = _412.x;
    float _425 = _412.y;
    float _433 = _412.z;
    vec3 _436 = (((ambientCube[int(_332.x < 0.0)] * _418) + (ambientCube[(_332.y < 0.0) ? 3 : 2] * _425)) + (ambientCube[(_332.z < 0.0) ? 5 : 4] * _433)).xyz;
    float _484;
    vec3 _485;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _445 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _450 = _242 * _242;
        vec3 _478 = ((_445 * _445) * bakedRange) * clamp(_436 / max((((ambientCube[int(_242.x < 0.0)] * _450.x) + (ambientCube[(_242.y < 0.0) ? 3 : 2] * _450.y)) + (ambientCube[(_242.z < 0.0) ? 5 : 4] * _450.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _484 = clamp(dot(_478, vec3(0.333000004291534423828125)) / max(dot(_436, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _485 = _478;
    }
    else
    {
        _484 = 1.0;
        _485 = _436;
    }
    vec3 _491 = reflect(-_246, _332);
    vec4 _493 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _395) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _494 = _493.x;
    vec2 _504 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_494 * _494, exp2((-9.27999973297119140625) * max(dot(_332, _246), 0.001000000047497451305389404296875))) * _494) + _493.y)) + _493.zw;
    vec3 _563;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _522 = _491 * _491;
            _563 = (((ambientCube[int(_491.x < 0.0)] * _522.x) + (ambientCube[(_491.y < 0.0) ? 3 : 2] * _522.y)) + (ambientCube[(_491.z < 0.0) ? 5 : 4] * _522.z)).xyz;
            break;
        }
        float _551 = _491.y;
        _563 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_551, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _410, 0.0199999995529651641845703125 + _410, _551)));
        break;
    } while(false);
    vec3 _567 = (((_485 * (1.0 + surfaceMoreSky)) * _397) + ((_563 * _484) * ((_404 * _504.x) + vec3(_504.y * clamp(50.0 * _404.y, 0.0, 1.0))))) * _280;
    vec3 _599;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _573 = -_332;
        _599 = _567 + ((((((ambientCube[int(_573.x < 0.0)] * _418) + (ambientCube[(_573.y < 0.0) ? 3 : 2] * _425)) + (ambientCube[(_573.z < 0.0) ? 5 : 4] * _433)).xyz * surfaceGlow.w) * _397) * _280);
    }
    else
    {
        _599 = _567;
    }
    vec3 _928;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _845;
        do
        {
            vec3 _614 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _615 = dFdx(_614);
            vec3 _616 = dFdy(_614);
            if (shadowsEnabled == 0)
            {
                _845 = 0.0;
                break;
            }
            float _622 = dot(_242, _409);
            if (_622 <= 0.0)
            {
                _845 = 1.0;
                break;
            }
            float _626 = _614.z;
            if (_626 > 1.0)
            {
                _845 = 0.0;
                break;
            }
            float _633 = 1.0 - (32.0 * shadowTexel);
            vec2 _637 = _614.xy - vec2(0.5);
            vec2 _642 = abs((_637 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _646 = max(_642.x, _642.y) * 2.0;
            bool _653;
            if (_646 >= _633)
            {
                _653 = shadowCount > 1;
            }
            else
            {
                _653 = false;
            }
            int _654 = int(_653);
            bool _655 = false;
            bool _656 = true;
            float _672;
            if (!_653)
            {
                _672 = _646;
            }
            else
            {
                vec2 _667 = abs((_637 * shadowAreas[1].x) + shadowAreas[1].yz);
                _672 = max(_667.x, _667.y) * 2.0;
            }
            if (_672 >= _633)
            {
                _845 = 0.0;
                break;
            }
            float _681 = _615.x;
            float _682 = _616.y;
            float _684 = _615.y;
            float _685 = _616.x;
            float _688 = _615.z;
            float _690 = _616.z;
            vec3 _720 = vec3(_615.xy * shadowAreas[_654].x, _688);
            vec3 _725 = vec3(_616.xy * shadowAreas[_654].x, _690);
            int _728 = 0;
            int _729 = 0;
            float _735 = shadowTexel * 0.75;
            float _736 = _626 - ((shadowTexelDepth / shadowAreas[_654].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_622 * _622, 1.0)) / _622, ((length(vec2((_688 * _682) - (_684 * _690), (_681 * _690) - (_688 * _685))) / max(abs((_681 * _682) - (_684 * _685)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _742 = abs(_720.xy) + abs(_725.xy);
            float _746 = max(max(_742.x, _742.y), 1.0000000116860974230803549289703e-07);
            float _749 = min(1.0, (10.0 * shadowTexel) / _746);
            float _750 = 0.560000002384185791015625 * _749;
            vec3 _751 = _720 * _750;
            float _752 = 0.189999997615814208984375 * _749;
            vec3 _753 = _720 * _752;
            vec3 _754 = _725 * _750;
            vec3 _755 = _725 * _752;
            float _757 = shadowTexel * (-0.75);
            vec3 _759 = (_753 + _754) + vec3(_757, _757, 0.0);
            vec2 _763 = vec2(float(_654 - 2 * (_654 / 2)), 0.0) + vec3(((_637 * shadowAreas[_654].x) + vec2(0.5)) + shadowAreas[_654].yz, _736).xy;
            vec3 _776 = (_751 - _755) + vec3(_735, _757, 0.0);
            vec3 _790 = (_755 - _751) + vec3(_757, _735, 0.0);
            vec3 _804 = (vec3(_735, _735, 0.0) - _753) - _754;
            float _817 = 2.5 * shadowTexel;
            float _828 = clamp(((((((textureLod(shadowMap, vec3((_763 + _759.xy) * shadowSpace, _736 + min(_759.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_763 + _776.xy) * shadowSpace, _736 + min(_776.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_763 + _790.xy) * shadowSpace, _736 + min(_790.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_763 + _804.xy) * shadowSpace, _736 + min(_804.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _817 / clamp(1.5 * _746, shadowTexel * 0.3125, _817), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _829 = 2;
            int _830 = 1;
            float _844;
            if ((_653 ? 2 : 1) < shadowCount)
            {
                _844 = 1.0 - _828;
            }
            else
            {
                _844 = (1.0 - _828) * clamp((_633 - _672) * 8.3333339691162109375, 0.0, 1.0);
            }
            _845 = _844;
            break;
        } while(false);
        float _847 = dot(_332, _409);
        vec3 _850 = normalize(_409 + _246);
        vec3 _851 = cross(_332, _850);
        float _853 = clamp(dot(_409, _850), 0.0, 1.0);
        float _856 = clamp(dot(_332, _850), 0.0, 1.0) * _411;
        float _860 = _411 / (dot(_851, _851) + (_856 * _856));
        float _924;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _924 = 1.0;
                break;
            }
            vec2 _901 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _903 = abs(_901 - vec2(0.5));
            _924 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _901, 0.0).x, clamp((0.5 - max(_903.x, _903.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _928 = _599 + ((((sunColor * clamp(_847, 0.0, 1.0)) * (_397 + (_404 * min((_860 * _860) / (max(_853 * _853, 0.100000001490116119384765625) * ((_411 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _397) * (surfaceGlow.w * clamp(-_847, 0.0, 1.0)))) * ((1.0 - _845) * _924));
    }
    else
    {
        _928 = _599;
    }
    vec3 _930;
    _930 = _928;
    vec3 _931;
    int _933 = 0;
    for (;;)
    {
        bool _943;
        if (_933 < 32)
        {
            _943 = _933 < lightCount;
        }
        else
        {
            _943 = false;
        }
        if (_943)
        {
            vec3 _948 = lightPlace[_933].xyz - pass_TEXCOORD0;
            float _949 = dot(_948, _948);
            float _952 = lightPlace[_933].w * lightPlace[_933].w;
            if (_949 < _952)
            {
                int _964 = int(lightColor[_933].w) & 3;
                vec3 _977;
                if (_964 >= 2)
                {
                    _977 = _948 + (lightSide[_933].xyz * clamp((-dot(_948, lightSide[_933].xyz)) / max(dot(lightSide[_933].xyz, lightSide[_933].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _977 = _948;
                }
                float _978 = dot(_977, _977);
                vec3 _981 = _977 * inversesqrt(max(_978, 9.9999999747524270787835121154785e-07));
                float _982 = _949 / _952;
                float _985 = clamp(1.0 - (_982 * _982), 0.0, 1.0);
                float _991 = (_985 * _985) / max(_978, max(lightAim[_933].w * lightAim[_933].w, 0.00999999977648258209228515625));
                float _1015;
                if (_964 == 1)
                {
                    float _1003 = clamp((dot(-_981, lightAim[_933].xyz) - lightSide[_933].x) * lightSide[_933].y, 0.0, 1.0);
                    _1015 = _991 * (_1003 * _1003);
                }
                else
                {
                    float _1014;
                    if (_964 == 2)
                    {
                        _1014 = _991 * clamp(-dot(_981, lightAim[_933].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1014 = _991;
                    }
                    _1015 = _1014;
                }
                bvec3 _1024 = bvec3((int(lightColor[_933].w) & 64) != 0);
                vec3 _1029 = normalize(_981 + _246);
                vec3 _1030 = cross(_332, _1029);
                float _1032 = clamp(dot(_981, _1029), 0.0, 1.0);
                float _1035 = clamp(dot(_332, _1029), 0.0, 1.0) * _411;
                float _1039 = _411 / (dot(_1030, _1030) + (_1035 * _1035));
                _931 = _930 + ((min(lightColor[_933].xyz * _1015, vec3(1000.0)) * clamp(dot(_332, _981), 0.0, 1.0)) * (vec3(_1024.x ? vec3(0.0).x : _397.x, _1024.y ? vec3(0.0).y : _397.y, _1024.z ? vec3(0.0).z : _397.z) + (_404 * min((_1039 * _1039) / (max(_1032 * _1032, 0.100000001490116119384765625) * ((_411 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _931 = _930;
            }
            _930 = _931;
            _933++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1071;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1064 = texture(texture5, pass_TEXCOORD1).xyz;
        _1071 = surfaceGlow.xyz * (_1064 * ((_1064 * ((_1064 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1071 = surfaceGlow.xyz;
    }
    vec3 _1075 = (_930 + _1071) * exposure;
    vec3 _1148;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1148 = _1075;
            break;
        }
        vec3 _1083 = pass_TEXCOORD0 - viewPos;
        float _1085 = max(length(_1083), 0.001000000047497451305389404296875);
        float _1087 = dot(_1083, sunDirection) / _1085;
        float _1090 = airAhead * airAhead;
        float _1096 = inversesqrt(max((1.0 + _1090) - ((2.0 * airAhead) * _1087), 9.9999997473787516355514526367188e-05));
        float _1125 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1128 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1129 = _1128 - _1125;
        float _1143;
        if (abs(_1129) > 0.001000000047497451305389404296875)
        {
            _1143 = (exp(-_1125) - exp(-_1128)) / _1129;
        }
        else
        {
            _1143 = exp(-_1125);
        }
        _1148 = mix(((airEven * (1.0 + (_1087 * _1087))) + (airForward * ((((1.0 - _1090) * _1096) * _1096) * _1096))) + airAround, _1075, exp((-airHides) * (_1085 * _1143)));
        break;
    } while(false);
    vec3 _1186;
    if (isUnbounded != 0)
    {
        _1186 = _1148;
    }
    else
    {
        vec3 _1185;
        do
        {
            float _1161 = max(_1148.x, max(_1148.y, _1148.z));
            if (_1161 < 0.7599999904632568359375)
            {
                _1185 = _1148;
                break;
            }
            float _1167 = 1.0 - (0.0576000027358531951904296875 / (_1161 + (-0.519999980926513671875)));
            _1185 = mix(mix(vec3(_1167), (_1148 * _1167) / vec3(_1161), vec3(1.0 / ((0.1500000059604644775390625 * (_1161 - _1167)) + 1.0))), mix(_1148, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1148, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1148)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1186 = _1185;
    }
    vec3 _1258;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1258 = _1186;
            break;
        }
        vec3 _1194 = pass_TEXCOORD0 - viewPos;
        float _1199 = sqrt(dot(_1194, _1194) * dot(sunDirection.xz, sunDirection.xz));
        float _1208;
        if (_1199 > 9.9999997473787516355514526367188e-05)
        {
            _1208 = clamp(dot(_1194.xz, sunDirection.xz) / _1199, 0.0, 1.0);
        }
        else
        {
            _1208 = 0.0;
        }
        float _1235 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1238 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1239 = _1238 - _1235;
        float _1253;
        if (abs(_1239) > 0.001000000047497451305389404296875)
        {
            _1253 = (exp(-_1235) - exp(-_1238)) / _1239;
        }
        else
        {
            _1253 = exp(-_1235);
        }
        _1258 = mix(mix(fogColor, fogSunColor, vec3(_1208)) + (fogGlow * pow(clamp(dot(normalize(_1194), sunDirection), 0.0, 1.0), 12.0)), _1186, vec3(exp(((-fogThickness) * length(_1194)) * _1253)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1258, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _226);
}
