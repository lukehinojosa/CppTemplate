// Made from lit_plain_rooms_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. a623e724f8071035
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
INSIDE in vec4 pass_TEXCOORD2;
INSIDE in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _224 = texture(texture0, pass_TEXCOORD1);
    vec4 _229 = (_224 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _230 = _229.w;
    if (_230 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _236 = _229.xyz;
    vec3 _241 = _236 * ((_236 * ((_236 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _246 = normalize(pass_TEXCOORD3);
    vec3 _250 = normalize(viewPos - pass_TEXCOORD0);
    float _263;
    if ((surfaceMaps & 1) != 0)
    {
        _263 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _263 = surfaceNumbers.x;
    }
    float _274;
    if ((surfaceMaps & 4) != 0)
    {
        _274 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _274 = surfaceNumbers.y;
    }
    float _284;
    if ((surfaceMaps & 8) != 0)
    {
        _284 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _284 = 1.0;
    }
    vec3 _336;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _299 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _300 = dFdx(pass_TEXCOORD0);
        vec2 _302 = dFdx(pass_TEXCOORD1);
        vec2 _303 = dFdy(pass_TEXCOORD1);
        vec3 _304 = cross(dFdy(pass_TEXCOORD0), _246);
        vec3 _305 = cross(_246, _300);
        vec3 _310 = (_304 * _302.x) + (_305 * _303.x);
        vec3 _315 = (_304 * _302.y) + (_305 * _303.y);
        float _324 = inversesqrt(max(max(dot(_310, _310), dot(_315, _315)), 9.9999996826552253889678874634872e-21)) * ((dot(_300, _304) < 0.0) ? (-1.0) : 1.0);
        _336 = normalize((((_310 * _324) * _299.x) - ((_315 * _324) * _299.y)) + (_246 * _299.z));
    }
    else
    {
        _336 = _246;
    }
    float _337 = clamp(_274, 0.07999999821186065673828125, 1.0);
    vec3 _338 = dFdx(_336);
    vec3 _339 = dFdy(_336);
    float _344 = _337 * _337;
    float _350 = sqrt(sqrt(clamp((_344 * _344) + min(0.25 * (dot(_338, _338) + dot(_339, _339)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _352 = _241 * (1.0 - _263);
    vec3 _354 = mix(vec3(0.039999999105930328369140625), _241, vec3(_263));
    vec3 _359 = normalize(sunDirection);
    float _360 = _350 * _350;
    float _361 = max(_360, 0.02999999932944774627685546875);
    vec3 _362 = _336 * _336;
    vec3 _386 = (((ambientCube[int(_336.x < 0.0)] * _362.x) + (ambientCube[(_336.y < 0.0) ? 3 : 2] * _362.y)) + (ambientCube[(_336.z < 0.0) ? 5 : 4] * _362.z)).xyz;
    float _434;
    vec3 _435;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _395 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _400 = _246 * _246;
        vec3 _428 = ((_395 * _395) * bakedRange) * clamp(_386 / max((((ambientCube[int(_246.x < 0.0)] * _400.x) + (ambientCube[(_246.y < 0.0) ? 3 : 2] * _400.y)) + (ambientCube[(_246.z < 0.0) ? 5 : 4] * _400.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _434 = clamp(dot(_428, vec3(0.333000004291534423828125)) / max(dot(_386, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _435 = _428;
    }
    else
    {
        _434 = 1.0;
        _435 = _386;
    }
    vec3 _437 = reflect(-_250, _336);
    vec4 _439 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _350) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _440 = _439.x;
    vec2 _450 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_440 * _440, exp2((-9.27999973297119140625) * max(dot(_336, _250), 0.001000000047497451305389404296875))) * _440) + _439.y)) + _439.zw;
    vec3 _658;
    do
    {
        vec3 _605;
        bool _606;
        int _464 = 0;
        for (;;)
        {
            bool _475;
            if (_464 < 4)
            {
                _475 = _464 < roomCount;
            }
            else
            {
                _475 = false;
            }
            if (_475)
            {
                bool _491;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_464].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _491 = all(lessThan(pass_TEXCOORD0, roomHigh[_464].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _491 = false;
                }
                if (_491)
                {
                    float _498 = _437.x;
                    float _505;
                    if (_498 < 0.0)
                    {
                        _505 = min(_498, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _505 = max(_498, 9.9999997473787516355514526367188e-06);
                    }
                    float _506 = _437.y;
                    float _513;
                    if (_506 < 0.0)
                    {
                        _513 = min(_506, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _513 = max(_506, 9.9999997473787516355514526367188e-06);
                    }
                    float _514 = _437.z;
                    float _521;
                    if (_514 < 0.0)
                    {
                        _521 = min(_514, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _521 = max(_514, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _522 = vec3(_505, _513, _521);
                    vec3 _530 = max((roomLow[_464].xyz - pass_TEXCOORD0) / _522, (roomHigh[_464].xyz - pass_TEXCOORD0) / _522);
                    vec3 _543 = normalize((pass_TEXCOORD0 + (_522 * max(min(_530.x, min(_530.y, _530.z)), 0.0))) - roomPlace[_464].xyz);
                    float _547 = exp2(-floor((clamp((_350 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _553 = reflectionSize * _547;
                    vec3 _563 = _543 / vec3((abs(_543.x) + abs(_543.y)) + abs(_543.z));
                    vec2 _581;
                    if (_563.y >= 0.0)
                    {
                        _581 = _563.xz;
                    }
                    else
                    {
                        _581 = (vec2(1.0) - abs(_563.zx)) * vec2((_563.x < 0.0) ? (-1.0) : 1.0, (_563.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _605 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _547), float(_464)) + ((((((_581 * 0.5) + vec2(0.5)) * (_553 - 2.0)) + vec2(1.0)) / vec2(_553)) * _547)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _434, clamp(_350 * 2.0, 0.0, 1.0));
                    _606 = true;
                    break;
                }
                _464++;
                continue;
            }
            else
            {
                _605 = _205;
                _606 = false;
                break;
            }
        }
        if (_606)
        {
            _658 = _605;
            break;
        }
        vec3 _656;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _615 = _437 * _437;
                _656 = (((ambientCube[int(_437.x < 0.0)] * _615.x) + (ambientCube[(_437.y < 0.0) ? 3 : 2] * _615.y)) + (ambientCube[(_437.z < 0.0) ? 5 : 4] * _615.z)).xyz;
                break;
            }
            float _644 = _437.y;
            _656 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_644, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _360, 0.0199999995529651641845703125 + _360, _644)));
            break;
        } while(false);
        _658 = _656 * _434;
        break;
    } while(false);
    vec3 _661 = ((_435 * _352) + (_658 * ((_354 * _450.x) + vec3(_450.y * clamp(50.0 * _354.y, 0.0, 1.0))))) * _284;
    vec3 _984;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _907;
        do
        {
            vec3 _676 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _677 = dFdx(_676);
            vec3 _678 = dFdy(_676);
            if (shadowsEnabled == 0)
            {
                _907 = 0.0;
                break;
            }
            float _684 = dot(_246, _359);
            if (_684 <= 0.0)
            {
                _907 = 1.0;
                break;
            }
            float _688 = _676.z;
            if (_688 > 1.0)
            {
                _907 = 0.0;
                break;
            }
            float _695 = 1.0 - (32.0 * shadowTexel);
            vec2 _699 = _676.xy - vec2(0.5);
            vec2 _704 = abs((_699 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _708 = max(_704.x, _704.y) * 2.0;
            bool _715;
            if (_708 >= _695)
            {
                _715 = shadowCount > 1;
            }
            else
            {
                _715 = false;
            }
            int _716 = int(_715);
            bool _717 = false;
            bool _718 = true;
            float _734;
            if (!_715)
            {
                _734 = _708;
            }
            else
            {
                vec2 _729 = abs((_699 * shadowAreas[1].x) + shadowAreas[1].yz);
                _734 = max(_729.x, _729.y) * 2.0;
            }
            if (_734 >= _695)
            {
                _907 = 0.0;
                break;
            }
            float _743 = _677.x;
            float _744 = _678.y;
            float _746 = _677.y;
            float _747 = _678.x;
            float _750 = _677.z;
            float _752 = _678.z;
            vec3 _782 = vec3(_677.xy * shadowAreas[_716].x, _750);
            vec3 _787 = vec3(_678.xy * shadowAreas[_716].x, _752);
            int _790 = 0;
            int _791 = 0;
            float _797 = shadowTexel * 0.75;
            float _798 = _688 - ((shadowTexelDepth / shadowAreas[_716].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_684 * _684, 1.0)) / _684, ((length(vec2((_750 * _744) - (_746 * _752), (_743 * _752) - (_750 * _747))) / max(abs((_743 * _744) - (_746 * _747)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _804 = abs(_782.xy) + abs(_787.xy);
            float _808 = max(max(_804.x, _804.y), 1.0000000116860974230803549289703e-07);
            float _811 = min(1.0, (10.0 * shadowTexel) / _808);
            float _812 = 0.560000002384185791015625 * _811;
            vec3 _813 = _782 * _812;
            float _814 = 0.189999997615814208984375 * _811;
            vec3 _815 = _782 * _814;
            vec3 _816 = _787 * _812;
            vec3 _817 = _787 * _814;
            float _819 = shadowTexel * (-0.75);
            vec3 _821 = (_815 + _816) + vec3(_819, _819, 0.0);
            vec2 _825 = vec2(float(_716 - 2 * (_716 / 2)), 0.0) + vec3(((_699 * shadowAreas[_716].x) + vec2(0.5)) + shadowAreas[_716].yz, _798).xy;
            vec3 _838 = (_813 - _817) + vec3(_797, _819, 0.0);
            vec3 _852 = (_817 - _813) + vec3(_819, _797, 0.0);
            vec3 _866 = (vec3(_797, _797, 0.0) - _815) - _816;
            float _879 = 2.5 * shadowTexel;
            float _890 = clamp(((((((textureLod(shadowMap, vec3((_825 + _821.xy) * shadowSpace, _798 + min(_821.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_825 + _838.xy) * shadowSpace, _798 + min(_838.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_825 + _852.xy) * shadowSpace, _798 + min(_852.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_825 + _866.xy) * shadowSpace, _798 + min(_866.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _879 / clamp(1.5 * _808, shadowTexel * 0.3125, _879), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _891 = 2;
            int _892 = 1;
            float _906;
            if ((_715 ? 2 : 1) < shadowCount)
            {
                _906 = 1.0 - _890;
            }
            else
            {
                _906 = (1.0 - _890) * clamp((_695 - _734) * 8.3333339691162109375, 0.0, 1.0);
            }
            _907 = _906;
            break;
        } while(false);
        vec3 _912 = normalize(_359 + _250);
        vec3 _913 = cross(_336, _912);
        float _915 = clamp(dot(_359, _912), 0.0, 1.0);
        float _918 = clamp(dot(_336, _912), 0.0, 1.0) * _361;
        float _922 = _361 / (dot(_913, _913) + (_918 * _918));
        float _980;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _980 = 1.0;
                break;
            }
            vec2 _957 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _959 = abs(_957 - vec2(0.5));
            _980 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _957, 0.0).x, clamp((0.5 - max(_959.x, _959.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _984 = _661 + (((sunColor * clamp(dot(_336, _359), 0.0, 1.0)) * (_352 + (_354 * min((_922 * _922) / (max(_915 * _915, 0.100000001490116119384765625) * ((_361 * 4.0) + 2.0)), 64.0)))) * ((1.0 - _907) * _980));
    }
    else
    {
        _984 = _661;
    }
    vec3 _986;
    _986 = _984;
    vec3 _987;
    int _989 = 0;
    for (;;)
    {
        bool _999;
        if (_989 < 32)
        {
            _999 = _989 < lightCount;
        }
        else
        {
            _999 = false;
        }
        if (_999)
        {
            vec3 _1004 = lightPlace[_989].xyz - pass_TEXCOORD0;
            float _1005 = dot(_1004, _1004);
            float _1008 = lightPlace[_989].w * lightPlace[_989].w;
            if (_1005 < _1008)
            {
                int _1019 = int(lightColor[_989].w);
                int _1020 = _1019 & 3;
                vec3 _1033;
                if (_1020 >= 2)
                {
                    _1033 = _1004 + (lightSide[_989].xyz * clamp((-dot(_1004, lightSide[_989].xyz)) / max(dot(lightSide[_989].xyz, lightSide[_989].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1033 = _1004;
                }
                float _1034 = dot(_1033, _1033);
                vec3 _1037 = _1033 * inversesqrt(max(_1034, 9.9999999747524270787835121154785e-07));
                float _1038 = _1005 / _1008;
                float _1041 = clamp(1.0 - (_1038 * _1038), 0.0, 1.0);
                float _1047 = (_1041 * _1041) / max(_1034, max(lightAim[_989].w * lightAim[_989].w, 0.00999999977648258209228515625));
                float _1071;
                if (_1020 == 1)
                {
                    float _1059 = clamp((dot(-_1037, lightAim[_989].xyz) - lightSide[_989].x) * lightSide[_989].y, 0.0, 1.0);
                    _1071 = _1047 * (_1059 * _1059);
                }
                else
                {
                    float _1070;
                    if (_1020 == 2)
                    {
                        _1070 = _1047 * clamp(-dot(_1037, lightAim[_989].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1070 = _1047;
                    }
                    _1071 = _1070;
                }
                bvec3 _1074 = bvec3((_1019 & 64) != 0);
                vec3 _1082 = normalize(_1037 + _250);
                vec3 _1083 = cross(_336, _1082);
                float _1085 = clamp(dot(_1037, _1082), 0.0, 1.0);
                float _1088 = clamp(dot(_336, _1082), 0.0, 1.0) * _361;
                float _1092 = _361 / (dot(_1083, _1083) + (_1088 * _1088));
                _987 = _986 + ((min(lightColor[_989].xyz * _1071, vec3(1000.0)) * clamp(dot(_336, _1037), 0.0, 1.0)) * (vec3(_1074.x ? vec3(0.0).x : _352.x, _1074.y ? vec3(0.0).y : _352.y, _1074.z ? vec3(0.0).z : _352.z) + (_354 * min((_1092 * _1092) / (max(_1085 * _1085, 0.100000001490116119384765625) * ((_361 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _987 = _986;
            }
            _986 = _987;
            _989++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1124;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1117 = texture(texture5, pass_TEXCOORD1).xyz;
        _1124 = surfaceGlow.xyz * (_1117 * ((_1117 * ((_1117 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1124 = surfaceGlow.xyz;
    }
    vec3 _1128 = (_986 + _1124) * exposure;
    vec3 _1201;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1201 = _1128;
            break;
        }
        vec3 _1136 = pass_TEXCOORD0 - viewPos;
        float _1138 = max(length(_1136), 0.001000000047497451305389404296875);
        float _1140 = dot(_1136, sunDirection) / _1138;
        float _1143 = airAhead * airAhead;
        float _1149 = inversesqrt(max((1.0 + _1143) - ((2.0 * airAhead) * _1140), 9.9999997473787516355514526367188e-05));
        float _1178 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1181 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1182 = _1181 - _1178;
        float _1196;
        if (abs(_1182) > 0.001000000047497451305389404296875)
        {
            _1196 = (exp(-_1178) - exp(-_1181)) / _1182;
        }
        else
        {
            _1196 = exp(-_1178);
        }
        _1201 = mix(((airEven * (1.0 + (_1140 * _1140))) + (airForward * ((((1.0 - _1143) * _1149) * _1149) * _1149))) + airAround, _1128, exp((-airHides) * (_1138 * _1196)));
        break;
    } while(false);
    vec3 _1239;
    if (isUnbounded != 0)
    {
        _1239 = _1201;
    }
    else
    {
        vec3 _1238;
        do
        {
            float _1214 = max(_1201.x, max(_1201.y, _1201.z));
            if (_1214 < 0.7599999904632568359375)
            {
                _1238 = _1201;
                break;
            }
            float _1220 = 1.0 - (0.0576000027358531951904296875 / (_1214 + (-0.519999980926513671875)));
            _1238 = mix(mix(vec3(_1220), (_1201 * _1220) / vec3(_1214), vec3(1.0 / ((0.1500000059604644775390625 * (_1214 - _1220)) + 1.0))), mix(_1201, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1201, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1201)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1239 = _1238;
    }
    vec3 _1311;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1311 = _1239;
            break;
        }
        vec3 _1247 = pass_TEXCOORD0 - viewPos;
        float _1252 = sqrt(dot(_1247, _1247) * dot(sunDirection.xz, sunDirection.xz));
        float _1261;
        if (_1252 > 9.9999997473787516355514526367188e-05)
        {
            _1261 = clamp(dot(_1247.xz, sunDirection.xz) / _1252, 0.0, 1.0);
        }
        else
        {
            _1261 = 0.0;
        }
        float _1288 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1291 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1292 = _1291 - _1288;
        float _1306;
        if (abs(_1292) > 0.001000000047497451305389404296875)
        {
            _1306 = (exp(-_1288) - exp(-_1291)) / _1292;
        }
        else
        {
            _1306 = exp(-_1288);
        }
        _1311 = mix(mix(fogColor, fogSunColor, vec3(_1261)) + (fogGlow * pow(clamp(dot(normalize(_1247), sunDirection), 0.0, 1.0), 12.0)), _1239, vec3(exp(((-fogThickness) * length(_1247)) * _1306)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1311, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _230);
}
