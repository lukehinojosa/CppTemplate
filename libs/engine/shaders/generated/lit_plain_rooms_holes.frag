// Made from lit_plain_rooms_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 52bf896b4bb057b7
vec3 _199;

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
uniform int roomCount;
uniform float reflectionSize;
uniform float reflectionRows;
uniform int skyRow;
uniform vec4 roomPlace[4];
uniform vec4 roomLow[4];
uniform vec4 roomHigh[4];
uniform vec4 lightShadowPlace[8];
uniform vec4 cloudShadePlace;
uniform vec4 cloudShadeLook;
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
in vec4 pass_TEXCOORD2;
in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _218 = texture(texture0, pass_TEXCOORD1);
    vec4 _222 = (_218 * colDiffuse) * pass_TEXCOORD2;
    float _223 = _222.w;
    if (_223 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _229 = _222.xyz;
    vec3 _234 = _229 * ((_229 * ((_229 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _239 = normalize(pass_TEXCOORD3);
    vec3 _243 = normalize(viewPos - pass_TEXCOORD0);
    float _256;
    if ((surfaceMaps & 1) != 0)
    {
        _256 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _256 = surfaceNumbers.x;
    }
    float _267;
    if ((surfaceMaps & 4) != 0)
    {
        _267 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _267 = surfaceNumbers.y;
    }
    float _277;
    if ((surfaceMaps & 8) != 0)
    {
        _277 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _277 = 1.0;
    }
    vec3 _329;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _292 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _293 = dFdx(pass_TEXCOORD0);
        vec2 _295 = dFdx(pass_TEXCOORD1);
        vec2 _296 = dFdy(pass_TEXCOORD1);
        vec3 _297 = cross(dFdy(pass_TEXCOORD0), _239);
        vec3 _298 = cross(_239, _293);
        vec3 _303 = (_297 * _295.x) + (_298 * _296.x);
        vec3 _308 = (_297 * _295.y) + (_298 * _296.y);
        float _317 = inversesqrt(max(max(dot(_303, _303), dot(_308, _308)), 9.9999996826552253889678874634872e-21)) * ((dot(_293, _297) < 0.0) ? (-1.0) : 1.0);
        _329 = normalize((((_303 * _317) * _292.x) - ((_308 * _317) * _292.y)) + (_239 * _292.z));
    }
    else
    {
        _329 = _239;
    }
    float _330 = clamp(_267, 0.07999999821186065673828125, 1.0);
    vec3 _331 = dFdx(_329);
    vec3 _332 = dFdy(_329);
    float _337 = _330 * _330;
    float _343 = sqrt(sqrt(clamp((_337 * _337) + min(0.25 * (dot(_331, _331) + dot(_332, _332)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _345 = _234 * (1.0 - _256);
    vec3 _347 = mix(vec3(0.039999999105930328369140625), _234, vec3(_256));
    vec3 _352 = normalize(sunDirection);
    float _353 = _343 * _343;
    float _354 = max(_353, 0.02999999932944774627685546875);
    vec3 _355 = _329 * _329;
    vec3 _379 = (((ambientCube[int(_329.x < 0.0)] * _355.x) + (ambientCube[(_329.y < 0.0) ? 3 : 2] * _355.y)) + (ambientCube[(_329.z < 0.0) ? 5 : 4] * _355.z)).xyz;
    float _427;
    vec3 _428;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _388 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _393 = _239 * _239;
        vec3 _421 = ((_388 * _388) * bakedRange) * clamp(_379 / max((((ambientCube[int(_239.x < 0.0)] * _393.x) + (ambientCube[(_239.y < 0.0) ? 3 : 2] * _393.y)) + (ambientCube[(_239.z < 0.0) ? 5 : 4] * _393.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _427 = clamp(dot(_421, vec3(0.333000004291534423828125)) / max(dot(_379, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _428 = _421;
    }
    else
    {
        _427 = 1.0;
        _428 = _379;
    }
    vec3 _430 = reflect(-_243, _329);
    vec4 _432 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _343) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _433 = _432.x;
    vec2 _443 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_433 * _433, exp2((-9.27999973297119140625) * max(dot(_329, _243), 0.001000000047497451305389404296875))) * _433) + _432.y)) + _432.zw;
    vec3 _651;
    do
    {
        vec3 _598;
        bool _599;
        int _457 = 0;
        for (;;)
        {
            bool _468;
            if (_457 < 4)
            {
                _468 = _457 < roomCount;
            }
            else
            {
                _468 = false;
            }
            if (_468)
            {
                bool _484;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_457].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _484 = all(lessThan(pass_TEXCOORD0, roomHigh[_457].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _484 = false;
                }
                if (_484)
                {
                    float _491 = _430.x;
                    float _498;
                    if (_491 < 0.0)
                    {
                        _498 = min(_491, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _498 = max(_491, 9.9999997473787516355514526367188e-06);
                    }
                    float _499 = _430.y;
                    float _506;
                    if (_499 < 0.0)
                    {
                        _506 = min(_499, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _506 = max(_499, 9.9999997473787516355514526367188e-06);
                    }
                    float _507 = _430.z;
                    float _514;
                    if (_507 < 0.0)
                    {
                        _514 = min(_507, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _514 = max(_507, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _515 = vec3(_498, _506, _514);
                    vec3 _523 = max((roomLow[_457].xyz - pass_TEXCOORD0) / _515, (roomHigh[_457].xyz - pass_TEXCOORD0) / _515);
                    vec3 _536 = normalize((pass_TEXCOORD0 + (_515 * max(min(_523.x, min(_523.y, _523.z)), 0.0))) - roomPlace[_457].xyz);
                    float _540 = exp2(-floor((clamp((_343 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _546 = reflectionSize * _540;
                    vec3 _556 = _536 / vec3((abs(_536.x) + abs(_536.y)) + abs(_536.z));
                    vec2 _574;
                    if (_556.y >= 0.0)
                    {
                        _574 = _556.xz;
                    }
                    else
                    {
                        _574 = (vec2(1.0) - abs(_556.zx)) * vec2((_556.x < 0.0) ? (-1.0) : 1.0, (_556.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _598 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _540), float(_457)) + ((((((_574 * 0.5) + vec2(0.5)) * (_546 - 2.0)) + vec2(1.0)) / vec2(_546)) * _540)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _427, clamp(_343 * 2.0, 0.0, 1.0));
                    _599 = true;
                    break;
                }
                _457++;
                continue;
            }
            else
            {
                _598 = _199;
                _599 = false;
                break;
            }
        }
        if (_599)
        {
            _651 = _598;
            break;
        }
        vec3 _649;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _608 = _430 * _430;
                _649 = (((ambientCube[int(_430.x < 0.0)] * _608.x) + (ambientCube[(_430.y < 0.0) ? 3 : 2] * _608.y)) + (ambientCube[(_430.z < 0.0) ? 5 : 4] * _608.z)).xyz;
                break;
            }
            float _637 = _430.y;
            _649 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_637, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _353, 0.0199999995529651641845703125 + _353, _637)));
            break;
        } while(false);
        _651 = _649 * _427;
        break;
    } while(false);
    vec3 _654 = ((_428 * _345) + (_651 * ((_347 * _443.x) + vec3(_443.y * clamp(50.0 * _347.y, 0.0, 1.0))))) * _277;
    vec3 _977;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _664 = normalize(_352 + _243);
        vec3 _665 = cross(_329, _664);
        float _667 = clamp(dot(_352, _664), 0.0, 1.0);
        float _670 = clamp(dot(_329, _664), 0.0, 1.0) * _354;
        float _674 = _354 / (dot(_665, _665) + (_670 * _670));
        float _926;
        do
        {
            vec3 _695 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _696 = dFdx(_695);
            vec3 _697 = dFdy(_695);
            if (shadowsEnabled == 0)
            {
                _926 = 0.0;
                break;
            }
            float _703 = dot(_239, _352);
            if (_703 <= 0.0)
            {
                _926 = 1.0;
                break;
            }
            float _707 = _695.z;
            if (_707 > 1.0)
            {
                _926 = 0.0;
                break;
            }
            float _714 = 1.0 - (20.0 * shadowTexel);
            vec2 _718 = _695.xy - vec2(0.5);
            vec2 _723 = abs((_718 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _727 = max(_723.x, _723.y) * 2.0;
            bool _734;
            if (_727 >= _714)
            {
                _734 = shadowCount > 1;
            }
            else
            {
                _734 = false;
            }
            int _735 = int(_734);
            bool _736 = false;
            bool _737 = true;
            float _753;
            if (!_734)
            {
                _753 = _727;
            }
            else
            {
                vec2 _748 = abs((_718 * shadowAreas[1].x) + shadowAreas[1].yz);
                _753 = max(_748.x, _748.y) * 2.0;
            }
            if (_753 >= _714)
            {
                _926 = 0.0;
                break;
            }
            float _762 = _696.x;
            float _763 = _697.y;
            float _765 = _696.y;
            float _766 = _697.x;
            float _769 = _696.z;
            float _771 = _697.z;
            vec3 _801 = vec3(_696.xy * shadowAreas[_735].x, _769);
            vec3 _806 = vec3(_697.xy * shadowAreas[_735].x, _771);
            int _809 = 0;
            int _810 = 0;
            float _816 = shadowTexel * 0.75;
            float _817 = _707 - ((shadowTexelDepth / shadowAreas[_735].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_703 * _703, 1.0)) / _703, ((length(vec2((_769 * _763) - (_765 * _771), (_762 * _771) - (_769 * _766))) / max(abs((_762 * _763) - (_765 * _766)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _823 = abs(_801.xy) + abs(_806.xy);
            float _827 = max(max(_823.x, _823.y), 1.0000000116860974230803549289703e-07);
            float _830 = min(1.0, (10.0 * shadowTexel) / _827);
            float _831 = 0.560000002384185791015625 * _830;
            vec3 _832 = _801 * _831;
            float _833 = 0.189999997615814208984375 * _830;
            vec3 _834 = _801 * _833;
            vec3 _835 = _806 * _831;
            vec3 _836 = _806 * _833;
            float _838 = shadowTexel * (-0.75);
            vec3 _840 = (_834 + _835) + vec3(_838, _838, 0.0);
            vec2 _844 = vec2(float(_735 - 2 * (_735 / 2)), 0.0) + vec3(((_718 * shadowAreas[_735].x) + vec2(0.5)) + shadowAreas[_735].yz, _817).xy;
            vec3 _857 = (_832 - _836) + vec3(_816, _838, 0.0);
            vec3 _871 = (_836 - _832) + vec3(_838, _816, 0.0);
            vec3 _885 = (vec3(_816, _816, 0.0) - _834) - _835;
            float _898 = 2.5 * shadowTexel;
            float _909 = clamp(((((((textureLod(shadowMap, vec3((_844 + _840.xy) * shadowSpace, _817 + min(_840.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_844 + _857.xy) * shadowSpace, _817 + min(_857.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_844 + _871.xy) * shadowSpace, _817 + min(_871.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_844 + _885.xy) * shadowSpace, _817 + min(_885.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _898 / clamp(1.5 * _827, shadowTexel * 0.3125, _898), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _910 = 2;
            int _911 = 1;
            float _925;
            if ((_734 ? 2 : 1) < shadowCount)
            {
                _925 = 1.0 - _909;
            }
            else
            {
                _925 = (1.0 - _909) * clamp((_714 - _753) * 8.3333339691162109375, 0.0, 1.0);
            }
            _926 = _925;
            break;
        } while(false);
        float _973;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _973 = 1.0;
                break;
            }
            vec2 _950 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _952 = abs(_950 - vec2(0.5));
            _973 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _950, 0.0).x, clamp((0.5 - max(_952.x, _952.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _977 = _654 + (((sunColor * clamp(dot(_329, _352), 0.0, 1.0)) * (_345 + (_347 * min((_674 * _674) / (max(_667 * _667, 0.100000001490116119384765625) * ((_354 * 4.0) + 2.0)), 64.0)))) * ((1.0 - _926) * _973));
    }
    else
    {
        _977 = _654;
    }
    vec3 _979;
    _979 = _977;
    vec3 _980;
    int _982 = 0;
    for (;;)
    {
        bool _992;
        if (_982 < 32)
        {
            _992 = _982 < lightCount;
        }
        else
        {
            _992 = false;
        }
        if (_992)
        {
            vec3 _997 = lightPlace[_982].xyz - pass_TEXCOORD0;
            float _998 = dot(_997, _997);
            float _1001 = lightPlace[_982].w * lightPlace[_982].w;
            if (_998 < _1001)
            {
                int _1012 = int(lightColor[_982].w);
                int _1013 = _1012 & 3;
                vec3 _1026;
                if (_1013 >= 2)
                {
                    _1026 = _997 + (lightSide[_982].xyz * clamp((-dot(_997, lightSide[_982].xyz)) / max(dot(lightSide[_982].xyz, lightSide[_982].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1026 = _997;
                }
                float _1027 = dot(_1026, _1026);
                vec3 _1030 = _1026 * inversesqrt(max(_1027, 9.9999999747524270787835121154785e-07));
                float _1031 = _998 / _1001;
                float _1034 = clamp(1.0 - (_1031 * _1031), 0.0, 1.0);
                float _1040 = (_1034 * _1034) / max(_1027, max(lightAim[_982].w * lightAim[_982].w, 0.00999999977648258209228515625));
                float _1064;
                if (_1013 == 1)
                {
                    float _1052 = clamp((dot(-_1030, lightAim[_982].xyz) - lightSide[_982].x) * lightSide[_982].y, 0.0, 1.0);
                    _1064 = _1040 * (_1052 * _1052);
                }
                else
                {
                    float _1063;
                    if (_1013 == 2)
                    {
                        _1063 = _1040 * clamp(-dot(_1030, lightAim[_982].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1063 = _1040;
                    }
                    _1064 = _1063;
                }
                bvec3 _1067 = bvec3((_1012 & 64) != 0);
                vec3 _1075 = normalize(_1030 + _243);
                vec3 _1076 = cross(_329, _1075);
                float _1078 = clamp(dot(_1030, _1075), 0.0, 1.0);
                float _1081 = clamp(dot(_329, _1075), 0.0, 1.0) * _354;
                float _1085 = _354 / (dot(_1076, _1076) + (_1081 * _1081));
                _980 = _979 + ((min(lightColor[_982].xyz * _1064, vec3(1000.0)) * clamp(dot(_329, _1030), 0.0, 1.0)) * (vec3(_1067.x ? vec3(0.0).x : _345.x, _1067.y ? vec3(0.0).y : _345.y, _1067.z ? vec3(0.0).z : _345.z) + (_347 * min((_1085 * _1085) / (max(_1078 * _1078, 0.100000001490116119384765625) * ((_354 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _980 = _979;
            }
            _979 = _980;
            _982++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1117;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1110 = texture(texture5, pass_TEXCOORD1).xyz;
        _1117 = surfaceGlow.xyz * (_1110 * ((_1110 * ((_1110 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1117 = surfaceGlow.xyz;
    }
    vec3 _1121 = (_979 + _1117) * exposure;
    vec3 _1194;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1194 = _1121;
            break;
        }
        vec3 _1129 = pass_TEXCOORD0 - viewPos;
        float _1131 = max(length(_1129), 0.001000000047497451305389404296875);
        float _1133 = dot(_1129, sunDirection) / _1131;
        float _1136 = airAhead * airAhead;
        float _1142 = inversesqrt(max((1.0 + _1136) - ((2.0 * airAhead) * _1133), 9.9999997473787516355514526367188e-05));
        float _1171 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1174 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1175 = _1174 - _1171;
        float _1189;
        if (abs(_1175) > 0.001000000047497451305389404296875)
        {
            _1189 = (exp(-_1171) - exp(-_1174)) / _1175;
        }
        else
        {
            _1189 = exp(-_1171);
        }
        _1194 = mix(((airEven * (1.0 + (_1133 * _1133))) + (airForward * ((((1.0 - _1136) * _1142) * _1142) * _1142))) + airAround, _1121, exp((-airHides) * (_1131 * _1189)));
        break;
    } while(false);
    vec3 _1232;
    if (isUnbounded != 0)
    {
        _1232 = _1194;
    }
    else
    {
        vec3 _1231;
        do
        {
            float _1207 = max(_1194.x, max(_1194.y, _1194.z));
            if (_1207 < 0.7599999904632568359375)
            {
                _1231 = _1194;
                break;
            }
            float _1213 = 1.0 - (0.0576000027358531951904296875 / (_1207 + (-0.519999980926513671875)));
            _1231 = mix(mix(vec3(_1213), (_1194 * _1213) / vec3(_1207), vec3(1.0 / ((0.1500000059604644775390625 * (_1207 - _1213)) + 1.0))), mix(_1194, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1194, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1194)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1232 = _1231;
    }
    vec3 _1304;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1304 = _1232;
            break;
        }
        vec3 _1240 = pass_TEXCOORD0 - viewPos;
        vec2 _1241 = _1240.xz;
        float _1246 = sqrt(dot(_1241, _1241) * dot(sunDirection.xz, sunDirection.xz));
        float _1254;
        if (_1246 > 9.9999997473787516355514526367188e-05)
        {
            _1254 = clamp(dot(_1241, sunDirection.xz) / _1246, 0.0, 1.0);
        }
        else
        {
            _1254 = 0.0;
        }
        float _1281 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1284 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1285 = _1284 - _1281;
        float _1299;
        if (abs(_1285) > 0.001000000047497451305389404296875)
        {
            _1299 = (exp(-_1281) - exp(-_1284)) / _1285;
        }
        else
        {
            _1299 = exp(-_1281);
        }
        _1304 = mix(mix(fogColor, fogSunColor, vec3(_1254)) + (fogGlow * pow(clamp(dot(normalize(_1240), sunDirection), 0.0, 1.0), 12.0)), _1232, vec3(exp(((-fogThickness) * length(_1240)) * _1299)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1304, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _223);
}
