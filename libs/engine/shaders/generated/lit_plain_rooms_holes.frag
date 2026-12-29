// Made from lit_plain_rooms_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. c4fe4b8ac5a44b12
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
        vec2 _300 = dFdx(pass_TEXCOORD1);
        vec2 _301 = dFdy(pass_TEXCOORD1);
        vec3 _302 = dFdx(pass_TEXCOORD0);
        vec3 _304 = cross(dFdy(pass_TEXCOORD0), _246);
        vec3 _305 = cross(_246, _302);
        vec3 _310 = (_304 * _300.x) + (_305 * _301.x);
        vec3 _315 = (_304 * _300.y) + (_305 * _301.y);
        float _324 = inversesqrt(max(max(dot(_310, _310), dot(_315, _315)), 9.9999996826552253889678874634872e-21)) * ((dot(_302, _304) < 0.0) ? (-1.0) : 1.0);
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
    vec3 _359 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _241, vec3(_263));
    vec3 _364 = normalize(sunDirection);
    float _365 = _350 * _350;
    float _366 = max(_365, 0.02999999932944774627685546875);
    vec3 _367 = _336 * _336;
    float _373 = _367.x;
    float _380 = _367.y;
    float _388 = _367.z;
    vec3 _391 = (((ambientCube[int(_336.x < 0.0)] * _373) + (ambientCube[(_336.y < 0.0) ? 3 : 2] * _380)) + (ambientCube[(_336.z < 0.0) ? 5 : 4] * _388)).xyz;
    float _439;
    vec3 _440;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _400 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _405 = _246 * _246;
        vec3 _433 = ((_400 * _400) * bakedRange) * clamp(_391 / max((((ambientCube[int(_246.x < 0.0)] * _405.x) + (ambientCube[(_246.y < 0.0) ? 3 : 2] * _405.y)) + (ambientCube[(_246.z < 0.0) ? 5 : 4] * _405.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _439 = clamp(dot(_433, vec3(0.333000004291534423828125)) / max(dot(_391, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _440 = _433;
    }
    else
    {
        _439 = 1.0;
        _440 = _391;
    }
    vec3 _446 = reflect(-_250, _336);
    vec4 _448 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _350) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _449 = _448.x;
    vec2 _459 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_449 * _449, exp2((-9.27999973297119140625) * max(dot(_336, _250), 0.001000000047497451305389404296875))) * _449) + _448.y)) + _448.zw;
    vec3 _667;
    do
    {
        vec3 _614;
        bool _615;
        int _473 = 0;
        for (;;)
        {
            bool _484;
            if (_473 < 4)
            {
                _484 = _473 < roomCount;
            }
            else
            {
                _484 = false;
            }
            if (_484)
            {
                bool _500;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_473].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _500 = all(lessThan(pass_TEXCOORD0, roomHigh[_473].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _500 = false;
                }
                if (_500)
                {
                    float _507 = _446.x;
                    float _514;
                    if (_507 < 0.0)
                    {
                        _514 = min(_507, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _514 = max(_507, 9.9999997473787516355514526367188e-06);
                    }
                    float _515 = _446.y;
                    float _522;
                    if (_515 < 0.0)
                    {
                        _522 = min(_515, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _522 = max(_515, 9.9999997473787516355514526367188e-06);
                    }
                    float _523 = _446.z;
                    float _530;
                    if (_523 < 0.0)
                    {
                        _530 = min(_523, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _530 = max(_523, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _531 = vec3(_514, _522, _530);
                    vec3 _539 = max((roomLow[_473].xyz - pass_TEXCOORD0) / _531, (roomHigh[_473].xyz - pass_TEXCOORD0) / _531);
                    vec3 _552 = normalize((pass_TEXCOORD0 + (_531 * max(min(_539.x, min(_539.y, _539.z)), 0.0))) - roomPlace[_473].xyz);
                    float _556 = exp2(-floor((clamp((_350 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _562 = reflectionSize * _556;
                    vec3 _572 = _552 / vec3((abs(_552.x) + abs(_552.y)) + abs(_552.z));
                    vec2 _590;
                    if (_572.y >= 0.0)
                    {
                        _590 = _572.xz;
                    }
                    else
                    {
                        _590 = (vec2(1.0) - abs(_572.zx)) * vec2((_572.x < 0.0) ? (-1.0) : 1.0, (_572.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _614 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _556), float(_473)) + ((((((_590 * 0.5) + vec2(0.5)) * (_562 - 2.0)) + vec2(1.0)) / vec2(_562)) * _556)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _439, clamp(_350 * 2.0, 0.0, 1.0));
                    _615 = true;
                    break;
                }
                _473++;
                continue;
            }
            else
            {
                _614 = _205;
                _615 = false;
                break;
            }
        }
        if (_615)
        {
            _667 = _614;
            break;
        }
        vec3 _665;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _624 = _446 * _446;
                _665 = (((ambientCube[int(_446.x < 0.0)] * _624.x) + (ambientCube[(_446.y < 0.0) ? 3 : 2] * _624.y)) + (ambientCube[(_446.z < 0.0) ? 5 : 4] * _624.z)).xyz;
                break;
            }
            float _653 = _446.y;
            _665 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_653, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _365, 0.0199999995529651641845703125 + _365, _653)));
            break;
        } while(false);
        _667 = _665 * _439;
        break;
    } while(false);
    vec3 _670 = (((_440 * (1.0 + surfaceMoreSky)) * _352) + (_667 * ((_359 * _459.x) + vec3(_459.y * clamp(50.0 * _359.y, 0.0, 1.0))))) * _284;
    vec3 _702;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _676 = -_336;
        _702 = _670 + ((((((ambientCube[int(_676.x < 0.0)] * _373) + (ambientCube[(_676.y < 0.0) ? 3 : 2] * _380)) + (ambientCube[(_676.z < 0.0) ? 5 : 4] * _388)).xyz * surfaceGlow.w) * _352) * _284);
    }
    else
    {
        _702 = _670;
    }
    vec3 _1031;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _948;
        do
        {
            vec3 _717 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _718 = dFdx(_717);
            vec3 _719 = dFdy(_717);
            if (shadowsEnabled == 0)
            {
                _948 = 0.0;
                break;
            }
            float _725 = dot(_246, _364);
            if (_725 <= 0.0)
            {
                _948 = 1.0;
                break;
            }
            float _729 = _717.z;
            if (_729 > 1.0)
            {
                _948 = 0.0;
                break;
            }
            float _736 = 1.0 - (32.0 * shadowTexel);
            vec2 _740 = _717.xy - vec2(0.5);
            vec2 _745 = abs((_740 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _749 = max(_745.x, _745.y) * 2.0;
            bool _756;
            if (_749 >= _736)
            {
                _756 = shadowCount > 1;
            }
            else
            {
                _756 = false;
            }
            int _757 = int(_756);
            bool _758 = false;
            bool _759 = true;
            float _775;
            if (!_756)
            {
                _775 = _749;
            }
            else
            {
                vec2 _770 = abs((_740 * shadowAreas[1].x) + shadowAreas[1].yz);
                _775 = max(_770.x, _770.y) * 2.0;
            }
            if (_775 >= _736)
            {
                _948 = 0.0;
                break;
            }
            float _784 = _718.x;
            float _785 = _719.y;
            float _787 = _718.y;
            float _788 = _719.x;
            float _791 = _718.z;
            float _793 = _719.z;
            vec3 _823 = vec3(_718.xy * shadowAreas[_757].x, _791);
            vec3 _828 = vec3(_719.xy * shadowAreas[_757].x, _793);
            int _831 = 0;
            int _832 = 0;
            float _838 = shadowTexel * 0.75;
            float _839 = _729 - ((shadowTexelDepth / shadowAreas[_757].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_725 * _725, 1.0)) / _725, ((length(vec2((_791 * _785) - (_787 * _793), (_784 * _793) - (_791 * _788))) / max(abs((_784 * _785) - (_787 * _788)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _845 = abs(_823.xy) + abs(_828.xy);
            float _849 = max(max(_845.x, _845.y), 1.0000000116860974230803549289703e-07);
            float _852 = min(1.0, (10.0 * shadowTexel) / _849);
            float _853 = 0.560000002384185791015625 * _852;
            vec3 _854 = _823 * _853;
            float _855 = 0.189999997615814208984375 * _852;
            vec3 _856 = _823 * _855;
            vec3 _857 = _828 * _853;
            vec3 _858 = _828 * _855;
            float _860 = shadowTexel * (-0.75);
            vec3 _862 = (_856 + _857) + vec3(_860, _860, 0.0);
            vec2 _866 = vec2(float(_757 - 2 * (_757 / 2)), 0.0) + vec3(((_740 * shadowAreas[_757].x) + vec2(0.5)) + shadowAreas[_757].yz, _839).xy;
            vec3 _879 = (_854 - _858) + vec3(_838, _860, 0.0);
            vec3 _893 = (_858 - _854) + vec3(_860, _838, 0.0);
            vec3 _907 = (vec3(_838, _838, 0.0) - _856) - _857;
            float _920 = 2.5 * shadowTexel;
            float _931 = clamp(((((((textureLod(shadowMap, vec3((_866 + _862.xy) * shadowSpace, _839 + min(_862.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_866 + _879.xy) * shadowSpace, _839 + min(_879.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_866 + _893.xy) * shadowSpace, _839 + min(_893.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_866 + _907.xy) * shadowSpace, _839 + min(_907.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _920 / clamp(1.5 * _849, shadowTexel * 0.3125, _920), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _932 = 2;
            int _933 = 1;
            float _947;
            if ((_756 ? 2 : 1) < shadowCount)
            {
                _947 = 1.0 - _931;
            }
            else
            {
                _947 = (1.0 - _931) * clamp((_736 - _775) * 8.3333339691162109375, 0.0, 1.0);
            }
            _948 = _947;
            break;
        } while(false);
        float _950 = dot(_336, _364);
        vec3 _953 = normalize(_364 + _250);
        vec3 _954 = cross(_336, _953);
        float _956 = clamp(dot(_364, _953), 0.0, 1.0);
        float _959 = clamp(dot(_336, _953), 0.0, 1.0) * _366;
        float _963 = _366 / (dot(_954, _954) + (_959 * _959));
        float _1027;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1027 = 1.0;
                break;
            }
            vec2 _1004 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1006 = abs(_1004 - vec2(0.5));
            _1027 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1004, 0.0).x, clamp((0.5 - max(_1006.x, _1006.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1031 = _702 + ((((sunColor * clamp(_950, 0.0, 1.0)) * (_352 + (_359 * min((_963 * _963) / (max(_956 * _956, 0.100000001490116119384765625) * ((_366 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _352) * (surfaceGlow.w * clamp(-_950, 0.0, 1.0)))) * ((1.0 - _948) * _1027));
    }
    else
    {
        _1031 = _702;
    }
    vec3 _1033;
    _1033 = _1031;
    vec3 _1034;
    int _1036 = 0;
    for (;;)
    {
        bool _1046;
        if (_1036 < 32)
        {
            _1046 = _1036 < lightCount;
        }
        else
        {
            _1046 = false;
        }
        if (_1046)
        {
            vec3 _1051 = lightPlace[_1036].xyz - pass_TEXCOORD0;
            float _1052 = dot(_1051, _1051);
            float _1055 = lightPlace[_1036].w * lightPlace[_1036].w;
            if (_1052 < _1055)
            {
                int _1067 = int(lightColor[_1036].w) & 3;
                vec3 _1080;
                if (_1067 >= 2)
                {
                    _1080 = _1051 + (lightSide[_1036].xyz * clamp((-dot(_1051, lightSide[_1036].xyz)) / max(dot(lightSide[_1036].xyz, lightSide[_1036].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1080 = _1051;
                }
                float _1081 = dot(_1080, _1080);
                vec3 _1084 = _1080 * inversesqrt(max(_1081, 9.9999999747524270787835121154785e-07));
                float _1085 = _1052 / _1055;
                float _1088 = clamp(1.0 - (_1085 * _1085), 0.0, 1.0);
                float _1094 = (_1088 * _1088) / max(_1081, max(lightAim[_1036].w * lightAim[_1036].w, 0.00999999977648258209228515625));
                float _1118;
                if (_1067 == 1)
                {
                    float _1106 = clamp((dot(-_1084, lightAim[_1036].xyz) - lightSide[_1036].x) * lightSide[_1036].y, 0.0, 1.0);
                    _1118 = _1094 * (_1106 * _1106);
                }
                else
                {
                    float _1117;
                    if (_1067 == 2)
                    {
                        _1117 = _1094 * clamp(-dot(_1084, lightAim[_1036].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1117 = _1094;
                    }
                    _1118 = _1117;
                }
                bvec3 _1127 = bvec3((int(lightColor[_1036].w) & 64) != 0);
                vec3 _1132 = normalize(_1084 + _250);
                vec3 _1133 = cross(_336, _1132);
                float _1135 = clamp(dot(_1084, _1132), 0.0, 1.0);
                float _1138 = clamp(dot(_336, _1132), 0.0, 1.0) * _366;
                float _1142 = _366 / (dot(_1133, _1133) + (_1138 * _1138));
                _1034 = _1033 + ((min(lightColor[_1036].xyz * _1118, vec3(1000.0)) * clamp(dot(_336, _1084), 0.0, 1.0)) * (vec3(_1127.x ? vec3(0.0).x : _352.x, _1127.y ? vec3(0.0).y : _352.y, _1127.z ? vec3(0.0).z : _352.z) + (_359 * min((_1142 * _1142) / (max(_1135 * _1135, 0.100000001490116119384765625) * ((_366 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1034 = _1033;
            }
            _1033 = _1034;
            _1036++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1174;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1167 = texture(texture5, pass_TEXCOORD1).xyz;
        _1174 = surfaceGlow.xyz * (_1167 * ((_1167 * ((_1167 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1174 = surfaceGlow.xyz;
    }
    vec3 _1178 = (_1033 + _1174) * exposure;
    vec3 _1251;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1251 = _1178;
            break;
        }
        vec3 _1186 = pass_TEXCOORD0 - viewPos;
        float _1188 = max(length(_1186), 0.001000000047497451305389404296875);
        float _1190 = dot(_1186, sunDirection) / _1188;
        float _1193 = airAhead * airAhead;
        float _1199 = inversesqrt(max((1.0 + _1193) - ((2.0 * airAhead) * _1190), 9.9999997473787516355514526367188e-05));
        float _1228 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1231 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1232 = _1231 - _1228;
        float _1246;
        if (abs(_1232) > 0.001000000047497451305389404296875)
        {
            _1246 = (exp(-_1228) - exp(-_1231)) / _1232;
        }
        else
        {
            _1246 = exp(-_1228);
        }
        _1251 = mix(((airEven * (1.0 + (_1190 * _1190))) + (airForward * ((((1.0 - _1193) * _1199) * _1199) * _1199))) + airAround, _1178, exp((-airHides) * (_1188 * _1246)));
        break;
    } while(false);
    vec3 _1289;
    if (isUnbounded != 0)
    {
        _1289 = _1251;
    }
    else
    {
        vec3 _1288;
        do
        {
            float _1264 = max(_1251.x, max(_1251.y, _1251.z));
            if (_1264 < 0.7599999904632568359375)
            {
                _1288 = _1251;
                break;
            }
            float _1270 = 1.0 - (0.0576000027358531951904296875 / (_1264 + (-0.519999980926513671875)));
            _1288 = mix(mix(vec3(_1270), (_1251 * _1270) / vec3(_1264), vec3(1.0 / ((0.1500000059604644775390625 * (_1264 - _1270)) + 1.0))), mix(_1251, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1251, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1251)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1289 = _1288;
    }
    vec3 _1361;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1361 = _1289;
            break;
        }
        vec3 _1297 = pass_TEXCOORD0 - viewPos;
        float _1302 = sqrt(dot(_1297, _1297) * dot(sunDirection.xz, sunDirection.xz));
        float _1311;
        if (_1302 > 9.9999997473787516355514526367188e-05)
        {
            _1311 = clamp(dot(_1297.xz, sunDirection.xz) / _1302, 0.0, 1.0);
        }
        else
        {
            _1311 = 0.0;
        }
        float _1338 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1341 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1342 = _1341 - _1338;
        float _1356;
        if (abs(_1342) > 0.001000000047497451305389404296875)
        {
            _1356 = (exp(-_1338) - exp(-_1341)) / _1342;
        }
        else
        {
            _1356 = exp(-_1338);
        }
        _1361 = mix(mix(fogColor, fogSunColor, vec3(_1311)) + (fogGlow * pow(clamp(dot(normalize(_1297), sunDirection), 0.0, 1.0), 12.0)), _1289, vec3(exp(((-fogThickness) * length(_1297)) * _1356)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1361, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _230);
}
