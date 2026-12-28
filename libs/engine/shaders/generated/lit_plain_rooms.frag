// Made from lit_plain_rooms.frag.hlsl by tools/build_shaders.py; edit that file instead. 611339467019f9f5
vec3 _205;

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
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _224 = texture(texture0, pass_TEXCOORD1);
    vec4 _229 = (_224 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _230 = _229.xyz;
    vec3 _235 = _230 * ((_230 * ((_230 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _240 = normalize(pass_TEXCOORD3);
    vec3 _244 = normalize(viewPos - pass_TEXCOORD0);
    float _257;
    if ((surfaceMaps & 1) != 0)
    {
        _257 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _257 = surfaceNumbers.x;
    }
    float _268;
    if ((surfaceMaps & 4) != 0)
    {
        _268 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _268 = surfaceNumbers.y;
    }
    float _278;
    if ((surfaceMaps & 8) != 0)
    {
        _278 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _278 = 1.0;
    }
    vec3 _330;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _293 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _294 = dFdx(pass_TEXCOORD1);
        vec2 _295 = dFdy(pass_TEXCOORD1);
        vec3 _296 = dFdx(pass_TEXCOORD0);
        vec3 _298 = cross(dFdy(pass_TEXCOORD0), _240);
        vec3 _299 = cross(_240, _296);
        vec3 _304 = (_298 * _294.x) + (_299 * _295.x);
        vec3 _309 = (_298 * _294.y) + (_299 * _295.y);
        float _318 = inversesqrt(max(max(dot(_304, _304), dot(_309, _309)), 9.9999996826552253889678874634872e-21)) * ((dot(_296, _298) < 0.0) ? (-1.0) : 1.0);
        _330 = normalize((((_304 * _318) * _293.x) - ((_309 * _318) * _293.y)) + (_240 * _293.z));
    }
    else
    {
        _330 = _240;
    }
    float _331 = clamp(_268, 0.07999999821186065673828125, 1.0);
    vec3 _332 = dFdx(_330);
    vec3 _333 = dFdy(_330);
    float _338 = _331 * _331;
    float _344 = sqrt(sqrt(clamp((_338 * _338) + min(0.25 * (dot(_332, _332) + dot(_333, _333)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _346 = _235 * (1.0 - _257);
    vec3 _353 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _235, vec3(_257));
    vec3 _358 = normalize(sunDirection);
    float _359 = _344 * _344;
    float _360 = max(_359, 0.02999999932944774627685546875);
    vec3 _361 = _330 * _330;
    float _367 = _361.x;
    float _374 = _361.y;
    float _382 = _361.z;
    vec3 _385 = (((ambientCube[int(_330.x < 0.0)] * _367) + (ambientCube[(_330.y < 0.0) ? 3 : 2] * _374)) + (ambientCube[(_330.z < 0.0) ? 5 : 4] * _382)).xyz;
    float _433;
    vec3 _434;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _394 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _399 = _240 * _240;
        vec3 _427 = ((_394 * _394) * bakedRange) * clamp(_385 / max((((ambientCube[int(_240.x < 0.0)] * _399.x) + (ambientCube[(_240.y < 0.0) ? 3 : 2] * _399.y)) + (ambientCube[(_240.z < 0.0) ? 5 : 4] * _399.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _433 = clamp(dot(_427, vec3(0.333000004291534423828125)) / max(dot(_385, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _434 = _427;
    }
    else
    {
        _433 = 1.0;
        _434 = _385;
    }
    vec3 _440 = reflect(-_244, _330);
    vec4 _442 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _344) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _443 = _442.x;
    vec2 _453 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_443 * _443, exp2((-9.27999973297119140625) * max(dot(_330, _244), 0.001000000047497451305389404296875))) * _443) + _442.y)) + _442.zw;
    vec3 _661;
    do
    {
        vec3 _608;
        bool _609;
        int _467 = 0;
        for (;;)
        {
            bool _478;
            if (_467 < 4)
            {
                _478 = _467 < roomCount;
            }
            else
            {
                _478 = false;
            }
            if (_478)
            {
                bool _494;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_467].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _494 = all(lessThan(pass_TEXCOORD0, roomHigh[_467].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _494 = false;
                }
                if (_494)
                {
                    float _501 = _440.x;
                    float _508;
                    if (_501 < 0.0)
                    {
                        _508 = min(_501, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _508 = max(_501, 9.9999997473787516355514526367188e-06);
                    }
                    float _509 = _440.y;
                    float _516;
                    if (_509 < 0.0)
                    {
                        _516 = min(_509, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _516 = max(_509, 9.9999997473787516355514526367188e-06);
                    }
                    float _517 = _440.z;
                    float _524;
                    if (_517 < 0.0)
                    {
                        _524 = min(_517, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _524 = max(_517, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _525 = vec3(_508, _516, _524);
                    vec3 _533 = max((roomLow[_467].xyz - pass_TEXCOORD0) / _525, (roomHigh[_467].xyz - pass_TEXCOORD0) / _525);
                    vec3 _546 = normalize((pass_TEXCOORD0 + (_525 * max(min(_533.x, min(_533.y, _533.z)), 0.0))) - roomPlace[_467].xyz);
                    float _550 = exp2(-floor((clamp((_344 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _556 = reflectionSize * _550;
                    vec3 _566 = _546 / vec3((abs(_546.x) + abs(_546.y)) + abs(_546.z));
                    vec2 _584;
                    if (_566.y >= 0.0)
                    {
                        _584 = _566.xz;
                    }
                    else
                    {
                        _584 = (vec2(1.0) - abs(_566.zx)) * vec2((_566.x < 0.0) ? (-1.0) : 1.0, (_566.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _608 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _550), float(_467)) + ((((((_584 * 0.5) + vec2(0.5)) * (_556 - 2.0)) + vec2(1.0)) / vec2(_556)) * _550)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _433, clamp(_344 * 2.0, 0.0, 1.0));
                    _609 = true;
                    break;
                }
                _467++;
                continue;
            }
            else
            {
                _608 = _205;
                _609 = false;
                break;
            }
        }
        if (_609)
        {
            _661 = _608;
            break;
        }
        vec3 _659;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _618 = _440 * _440;
                _659 = (((ambientCube[int(_440.x < 0.0)] * _618.x) + (ambientCube[(_440.y < 0.0) ? 3 : 2] * _618.y)) + (ambientCube[(_440.z < 0.0) ? 5 : 4] * _618.z)).xyz;
                break;
            }
            float _647 = _440.y;
            _659 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_647, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _359, 0.0199999995529651641845703125 + _359, _647)));
            break;
        } while(false);
        _661 = _659 * _433;
        break;
    } while(false);
    vec3 _664 = (((_434 * (1.0 + surfaceMoreSky)) * _346) + (_661 * ((_353 * _453.x) + vec3(_453.y * clamp(50.0 * _353.y, 0.0, 1.0))))) * _278;
    vec3 _696;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _670 = -_330;
        _696 = _664 + ((((((ambientCube[int(_670.x < 0.0)] * _367) + (ambientCube[(_670.y < 0.0) ? 3 : 2] * _374)) + (ambientCube[(_670.z < 0.0) ? 5 : 4] * _382)).xyz * surfaceGlow.w) * _346) * _278);
    }
    else
    {
        _696 = _664;
    }
    vec3 _1025;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _942;
        do
        {
            vec3 _711 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _712 = dFdx(_711);
            vec3 _713 = dFdy(_711);
            if (shadowsEnabled == 0)
            {
                _942 = 0.0;
                break;
            }
            float _719 = dot(_240, _358);
            if (_719 <= 0.0)
            {
                _942 = 1.0;
                break;
            }
            float _723 = _711.z;
            if (_723 > 1.0)
            {
                _942 = 0.0;
                break;
            }
            float _730 = 1.0 - (32.0 * shadowTexel);
            vec2 _734 = _711.xy - vec2(0.5);
            vec2 _739 = abs((_734 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _743 = max(_739.x, _739.y) * 2.0;
            bool _750;
            if (_743 >= _730)
            {
                _750 = shadowCount > 1;
            }
            else
            {
                _750 = false;
            }
            int _751 = int(_750);
            bool _752 = false;
            bool _753 = true;
            float _769;
            if (!_750)
            {
                _769 = _743;
            }
            else
            {
                vec2 _764 = abs((_734 * shadowAreas[1].x) + shadowAreas[1].yz);
                _769 = max(_764.x, _764.y) * 2.0;
            }
            if (_769 >= _730)
            {
                _942 = 0.0;
                break;
            }
            float _778 = _712.x;
            float _779 = _713.y;
            float _781 = _712.y;
            float _782 = _713.x;
            float _785 = _712.z;
            float _787 = _713.z;
            vec3 _817 = vec3(_712.xy * shadowAreas[_751].x, _785);
            vec3 _822 = vec3(_713.xy * shadowAreas[_751].x, _787);
            int _825 = 0;
            int _826 = 0;
            float _832 = shadowTexel * 0.75;
            float _833 = _723 - ((shadowTexelDepth / shadowAreas[_751].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_719 * _719, 1.0)) / _719, ((length(vec2((_785 * _779) - (_781 * _787), (_778 * _787) - (_785 * _782))) / max(abs((_778 * _779) - (_781 * _782)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _839 = abs(_817.xy) + abs(_822.xy);
            float _843 = max(max(_839.x, _839.y), 1.0000000116860974230803549289703e-07);
            float _846 = min(1.0, (10.0 * shadowTexel) / _843);
            float _847 = 0.560000002384185791015625 * _846;
            vec3 _848 = _817 * _847;
            float _849 = 0.189999997615814208984375 * _846;
            vec3 _850 = _817 * _849;
            vec3 _851 = _822 * _847;
            vec3 _852 = _822 * _849;
            float _854 = shadowTexel * (-0.75);
            vec3 _856 = (_850 + _851) + vec3(_854, _854, 0.0);
            vec2 _860 = vec2(float(_751 - 2 * (_751 / 2)), 0.0) + vec3(((_734 * shadowAreas[_751].x) + vec2(0.5)) + shadowAreas[_751].yz, _833).xy;
            vec3 _873 = (_848 - _852) + vec3(_832, _854, 0.0);
            vec3 _887 = (_852 - _848) + vec3(_854, _832, 0.0);
            vec3 _901 = (vec3(_832, _832, 0.0) - _850) - _851;
            float _914 = 2.5 * shadowTexel;
            float _925 = clamp(((((((textureLod(shadowMap, vec3((_860 + _856.xy) * shadowSpace, _833 + min(_856.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_860 + _873.xy) * shadowSpace, _833 + min(_873.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_860 + _887.xy) * shadowSpace, _833 + min(_887.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_860 + _901.xy) * shadowSpace, _833 + min(_901.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _914 / clamp(1.5 * _843, shadowTexel * 0.3125, _914), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _926 = 2;
            int _927 = 1;
            float _941;
            if ((_750 ? 2 : 1) < shadowCount)
            {
                _941 = 1.0 - _925;
            }
            else
            {
                _941 = (1.0 - _925) * clamp((_730 - _769) * 8.3333339691162109375, 0.0, 1.0);
            }
            _942 = _941;
            break;
        } while(false);
        float _944 = dot(_330, _358);
        vec3 _947 = normalize(_358 + _244);
        vec3 _948 = cross(_330, _947);
        float _950 = clamp(dot(_358, _947), 0.0, 1.0);
        float _953 = clamp(dot(_330, _947), 0.0, 1.0) * _360;
        float _957 = _360 / (dot(_948, _948) + (_953 * _953));
        float _1021;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1021 = 1.0;
                break;
            }
            vec2 _998 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1000 = abs(_998 - vec2(0.5));
            _1021 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _998, 0.0).x, clamp((0.5 - max(_1000.x, _1000.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1025 = _696 + ((((sunColor * clamp(_944, 0.0, 1.0)) * (_346 + (_353 * min((_957 * _957) / (max(_950 * _950, 0.100000001490116119384765625) * ((_360 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _346) * (surfaceGlow.w * clamp(-_944, 0.0, 1.0)))) * ((1.0 - _942) * _1021));
    }
    else
    {
        _1025 = _696;
    }
    vec3 _1027;
    _1027 = _1025;
    vec3 _1028;
    int _1030 = 0;
    for (;;)
    {
        bool _1040;
        if (_1030 < 32)
        {
            _1040 = _1030 < lightCount;
        }
        else
        {
            _1040 = false;
        }
        if (_1040)
        {
            vec3 _1045 = lightPlace[_1030].xyz - pass_TEXCOORD0;
            float _1046 = dot(_1045, _1045);
            float _1049 = lightPlace[_1030].w * lightPlace[_1030].w;
            if (_1046 < _1049)
            {
                int _1061 = int(lightColor[_1030].w) & 3;
                vec3 _1074;
                if (_1061 >= 2)
                {
                    _1074 = _1045 + (lightSide[_1030].xyz * clamp((-dot(_1045, lightSide[_1030].xyz)) / max(dot(lightSide[_1030].xyz, lightSide[_1030].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1074 = _1045;
                }
                float _1075 = dot(_1074, _1074);
                vec3 _1078 = _1074 * inversesqrt(max(_1075, 9.9999999747524270787835121154785e-07));
                float _1079 = _1046 / _1049;
                float _1082 = clamp(1.0 - (_1079 * _1079), 0.0, 1.0);
                float _1088 = (_1082 * _1082) / max(_1075, max(lightAim[_1030].w * lightAim[_1030].w, 0.00999999977648258209228515625));
                float _1112;
                if (_1061 == 1)
                {
                    float _1100 = clamp((dot(-_1078, lightAim[_1030].xyz) - lightSide[_1030].x) * lightSide[_1030].y, 0.0, 1.0);
                    _1112 = _1088 * (_1100 * _1100);
                }
                else
                {
                    float _1111;
                    if (_1061 == 2)
                    {
                        _1111 = _1088 * clamp(-dot(_1078, lightAim[_1030].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1111 = _1088;
                    }
                    _1112 = _1111;
                }
                bvec3 _1121 = bvec3((int(lightColor[_1030].w) & 64) != 0);
                vec3 _1126 = normalize(_1078 + _244);
                vec3 _1127 = cross(_330, _1126);
                float _1129 = clamp(dot(_1078, _1126), 0.0, 1.0);
                float _1132 = clamp(dot(_330, _1126), 0.0, 1.0) * _360;
                float _1136 = _360 / (dot(_1127, _1127) + (_1132 * _1132));
                _1028 = _1027 + ((min(lightColor[_1030].xyz * _1112, vec3(1000.0)) * clamp(dot(_330, _1078), 0.0, 1.0)) * (vec3(_1121.x ? vec3(0.0).x : _346.x, _1121.y ? vec3(0.0).y : _346.y, _1121.z ? vec3(0.0).z : _346.z) + (_353 * min((_1136 * _1136) / (max(_1129 * _1129, 0.100000001490116119384765625) * ((_360 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1028 = _1027;
            }
            _1027 = _1028;
            _1030++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1168;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1161 = texture(texture5, pass_TEXCOORD1).xyz;
        _1168 = surfaceGlow.xyz * (_1161 * ((_1161 * ((_1161 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1168 = surfaceGlow.xyz;
    }
    vec3 _1172 = (_1027 + _1168) * exposure;
    vec3 _1245;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1245 = _1172;
            break;
        }
        vec3 _1180 = pass_TEXCOORD0 - viewPos;
        float _1182 = max(length(_1180), 0.001000000047497451305389404296875);
        float _1184 = dot(_1180, sunDirection) / _1182;
        float _1187 = airAhead * airAhead;
        float _1193 = inversesqrt(max((1.0 + _1187) - ((2.0 * airAhead) * _1184), 9.9999997473787516355514526367188e-05));
        float _1222 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1225 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1226 = _1225 - _1222;
        float _1240;
        if (abs(_1226) > 0.001000000047497451305389404296875)
        {
            _1240 = (exp(-_1222) - exp(-_1225)) / _1226;
        }
        else
        {
            _1240 = exp(-_1222);
        }
        _1245 = mix(((airEven * (1.0 + (_1184 * _1184))) + (airForward * ((((1.0 - _1187) * _1193) * _1193) * _1193))) + airAround, _1172, exp((-airHides) * (_1182 * _1240)));
        break;
    } while(false);
    vec3 _1283;
    if (isUnbounded != 0)
    {
        _1283 = _1245;
    }
    else
    {
        vec3 _1282;
        do
        {
            float _1258 = max(_1245.x, max(_1245.y, _1245.z));
            if (_1258 < 0.7599999904632568359375)
            {
                _1282 = _1245;
                break;
            }
            float _1264 = 1.0 - (0.0576000027358531951904296875 / (_1258 + (-0.519999980926513671875)));
            _1282 = mix(mix(vec3(_1264), (_1245 * _1264) / vec3(_1258), vec3(1.0 / ((0.1500000059604644775390625 * (_1258 - _1264)) + 1.0))), mix(_1245, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1245, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1245)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1283 = _1282;
    }
    vec3 _1355;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1355 = _1283;
            break;
        }
        vec3 _1291 = pass_TEXCOORD0 - viewPos;
        float _1296 = sqrt(dot(_1291, _1291) * dot(sunDirection.xz, sunDirection.xz));
        float _1305;
        if (_1296 > 9.9999997473787516355514526367188e-05)
        {
            _1305 = clamp(dot(_1291.xz, sunDirection.xz) / _1296, 0.0, 1.0);
        }
        else
        {
            _1305 = 0.0;
        }
        float _1332 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1335 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1336 = _1335 - _1332;
        float _1350;
        if (abs(_1336) > 0.001000000047497451305389404296875)
        {
            _1350 = (exp(-_1332) - exp(-_1335)) / _1336;
        }
        else
        {
            _1350 = exp(-_1332);
        }
        _1355 = mix(mix(fogColor, fogSunColor, vec3(_1305)) + (fogGlow * pow(clamp(dot(normalize(_1291), sunDirection), 0.0, 1.0), 12.0)), _1283, vec3(exp(((-fogThickness) * length(_1291)) * _1350)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1355, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _229.w);
}
