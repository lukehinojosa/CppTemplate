// Made from lit_plain_rooms.frag.hlsl by tools/build_shaders.py; edit that file instead. d9a8e5dfcad323ff
vec3 _187;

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
    vec4 _206 = texture(texture0, pass_TEXCOORD1);
    vec4 _210 = (_206 * colDiffuse) * pass_TEXCOORD2;
    vec3 _211 = _210.xyz;
    vec3 _216 = _211 * ((_211 * ((_211 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _221 = normalize(pass_TEXCOORD3);
    vec3 _225 = normalize(viewPos - pass_TEXCOORD0);
    float _238;
    if ((surfaceMaps & 1) != 0)
    {
        _238 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _238 = surfaceNumbers.x;
    }
    float _249;
    if ((surfaceMaps & 4) != 0)
    {
        _249 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _249 = surfaceNumbers.y;
    }
    float _259;
    if ((surfaceMaps & 8) != 0)
    {
        _259 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _259 = 1.0;
    }
    vec3 _311;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _274 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _275 = dFdx(pass_TEXCOORD0);
        vec2 _277 = dFdx(pass_TEXCOORD1);
        vec2 _278 = dFdy(pass_TEXCOORD1);
        vec3 _279 = cross(dFdy(pass_TEXCOORD0), _221);
        vec3 _280 = cross(_221, _275);
        vec3 _285 = (_279 * _277.x) + (_280 * _278.x);
        vec3 _290 = (_279 * _277.y) + (_280 * _278.y);
        float _299 = inversesqrt(max(max(dot(_285, _285), dot(_290, _290)), 9.9999996826552253889678874634872e-21)) * ((dot(_275, _279) < 0.0) ? (-1.0) : 1.0);
        _311 = normalize((((_285 * _299) * _274.x) - ((_290 * _299) * _274.y)) + (_221 * _274.z));
    }
    else
    {
        _311 = _221;
    }
    float _312 = clamp(_249, 0.07999999821186065673828125, 1.0);
    vec3 _313 = dFdx(_311);
    vec3 _314 = dFdy(_311);
    float _319 = _312 * _312;
    float _325 = sqrt(sqrt(clamp((_319 * _319) + min(0.25 * (dot(_313, _313) + dot(_314, _314)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _327 = _216 * (1.0 - _238);
    vec3 _329 = mix(vec3(0.039999999105930328369140625), _216, vec3(_238));
    vec3 _334 = normalize(sunDirection);
    float _335 = _325 * _325;
    float _336 = max(_335, 0.02999999932944774627685546875);
    vec3 _337 = _311 * _311;
    vec3 _361 = (((ambientCube[int(_311.x < 0.0)] * _337.x) + (ambientCube[(_311.y < 0.0) ? 3 : 2] * _337.y)) + (ambientCube[(_311.z < 0.0) ? 5 : 4] * _337.z)).xyz;
    float _409;
    vec3 _410;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _370 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _375 = _221 * _221;
        vec3 _403 = ((_370 * _370) * bakedRange) * clamp(_361 / max((((ambientCube[int(_221.x < 0.0)] * _375.x) + (ambientCube[(_221.y < 0.0) ? 3 : 2] * _375.y)) + (ambientCube[(_221.z < 0.0) ? 5 : 4] * _375.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _409 = clamp(dot(_403, vec3(0.333000004291534423828125)) / max(dot(_361, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _410 = _403;
    }
    else
    {
        _409 = 1.0;
        _410 = _361;
    }
    vec3 _412 = reflect(-_225, _311);
    vec4 _414 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _325) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _415 = _414.x;
    vec2 _425 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_415 * _415, exp2((-9.27999973297119140625) * max(dot(_311, _225), 0.001000000047497451305389404296875))) * _415) + _414.y)) + _414.zw;
    vec3 _633;
    do
    {
        vec3 _580;
        bool _581;
        int _439 = 0;
        for (;;)
        {
            bool _450;
            if (_439 < 4)
            {
                _450 = _439 < roomCount;
            }
            else
            {
                _450 = false;
            }
            if (_450)
            {
                bool _466;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_439].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _466 = all(lessThan(pass_TEXCOORD0, roomHigh[_439].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _466 = false;
                }
                if (_466)
                {
                    float _473 = _412.x;
                    float _480;
                    if (_473 < 0.0)
                    {
                        _480 = min(_473, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _480 = max(_473, 9.9999997473787516355514526367188e-06);
                    }
                    float _481 = _412.y;
                    float _488;
                    if (_481 < 0.0)
                    {
                        _488 = min(_481, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _488 = max(_481, 9.9999997473787516355514526367188e-06);
                    }
                    float _489 = _412.z;
                    float _496;
                    if (_489 < 0.0)
                    {
                        _496 = min(_489, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _496 = max(_489, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _497 = vec3(_480, _488, _496);
                    vec3 _505 = max((roomLow[_439].xyz - pass_TEXCOORD0) / _497, (roomHigh[_439].xyz - pass_TEXCOORD0) / _497);
                    vec3 _518 = normalize((pass_TEXCOORD0 + (_497 * max(min(_505.x, min(_505.y, _505.z)), 0.0))) - roomPlace[_439].xyz);
                    float _522 = exp2(-floor((clamp((_325 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _528 = reflectionSize * _522;
                    vec3 _538 = _518 / vec3((abs(_518.x) + abs(_518.y)) + abs(_518.z));
                    vec2 _556;
                    if (_538.y >= 0.0)
                    {
                        _556 = _538.xz;
                    }
                    else
                    {
                        _556 = (vec2(1.0) - abs(_538.zx)) * vec2((_538.x < 0.0) ? (-1.0) : 1.0, (_538.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _580 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _522), float(_439)) + ((((((_556 * 0.5) + vec2(0.5)) * (_528 - 2.0)) + vec2(1.0)) / vec2(_528)) * _522)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _409, clamp(_325 * 2.0, 0.0, 1.0));
                    _581 = true;
                    break;
                }
                _439++;
                continue;
            }
            else
            {
                _580 = _187;
                _581 = false;
                break;
            }
        }
        if (_581)
        {
            _633 = _580;
            break;
        }
        vec3 _631;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _590 = _412 * _412;
                _631 = (((ambientCube[int(_412.x < 0.0)] * _590.x) + (ambientCube[(_412.y < 0.0) ? 3 : 2] * _590.y)) + (ambientCube[(_412.z < 0.0) ? 5 : 4] * _590.z)).xyz;
                break;
            }
            float _619 = _412.y;
            _631 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_619, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _335, 0.0199999995529651641845703125 + _335, _619)));
            break;
        } while(false);
        _633 = _631 * _409;
        break;
    } while(false);
    vec3 _636 = ((_410 * _327) + (_633 * ((_329 * _425.x) + vec3(_425.y * clamp(50.0 * _329.y, 0.0, 1.0))))) * _259;
    vec3 _912;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _646 = normalize(_334 + _225);
        vec3 _647 = cross(_311, _646);
        float _649 = clamp(dot(_334, _646), 0.0, 1.0);
        float _652 = clamp(dot(_311, _646), 0.0, 1.0) * _336;
        float _656 = _336 / (dot(_647, _647) + (_652 * _652));
        float _908;
        do
        {
            vec3 _677 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _678 = dFdx(_677);
            vec3 _679 = dFdy(_677);
            if (shadowsEnabled == 0)
            {
                _908 = 0.0;
                break;
            }
            float _685 = dot(_221, _334);
            if (_685 <= 0.0)
            {
                _908 = 1.0;
                break;
            }
            float _689 = _677.z;
            if (_689 > 1.0)
            {
                _908 = 0.0;
                break;
            }
            float _696 = 1.0 - (20.0 * shadowTexel);
            vec2 _700 = _677.xy - vec2(0.5);
            vec2 _705 = abs((_700 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _709 = max(_705.x, _705.y) * 2.0;
            bool _716;
            if (_709 >= _696)
            {
                _716 = shadowCount > 1;
            }
            else
            {
                _716 = false;
            }
            int _717 = int(_716);
            bool _718 = false;
            bool _719 = true;
            float _735;
            if (!_716)
            {
                _735 = _709;
            }
            else
            {
                vec2 _730 = abs((_700 * shadowAreas[1].x) + shadowAreas[1].yz);
                _735 = max(_730.x, _730.y) * 2.0;
            }
            if (_735 >= _696)
            {
                _908 = 0.0;
                break;
            }
            float _744 = _678.x;
            float _745 = _679.y;
            float _747 = _678.y;
            float _748 = _679.x;
            float _751 = _678.z;
            float _753 = _679.z;
            vec3 _783 = vec3(_678.xy * shadowAreas[_717].x, _751);
            vec3 _788 = vec3(_679.xy * shadowAreas[_717].x, _753);
            int _791 = 0;
            int _792 = 0;
            float _798 = shadowTexel * 0.75;
            float _799 = _689 - ((shadowTexelDepth / shadowAreas[_717].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_685 * _685, 1.0)) / _685, ((length(vec2((_751 * _745) - (_747 * _753), (_744 * _753) - (_751 * _748))) / max(abs((_744 * _745) - (_747 * _748)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _805 = abs(_783.xy) + abs(_788.xy);
            float _809 = max(max(_805.x, _805.y), 1.0000000116860974230803549289703e-07);
            float _812 = min(1.0, (10.0 * shadowTexel) / _809);
            float _813 = 0.560000002384185791015625 * _812;
            vec3 _814 = _783 * _813;
            float _815 = 0.189999997615814208984375 * _812;
            vec3 _816 = _783 * _815;
            vec3 _817 = _788 * _813;
            vec3 _818 = _788 * _815;
            float _820 = shadowTexel * (-0.75);
            vec3 _822 = (_816 + _817) + vec3(_820, _820, 0.0);
            vec2 _826 = vec2(float(_717 - 2 * (_717 / 2)), 0.0) + vec3(((_700 * shadowAreas[_717].x) + vec2(0.5)) + shadowAreas[_717].yz, _799).xy;
            vec3 _839 = (_814 - _818) + vec3(_798, _820, 0.0);
            vec3 _853 = (_818 - _814) + vec3(_820, _798, 0.0);
            vec3 _867 = (vec3(_798, _798, 0.0) - _816) - _817;
            float _880 = 2.5 * shadowTexel;
            float _891 = clamp(((((((textureLod(shadowMap, vec3((_826 + _822.xy) * shadowSpace, _799 + min(_822.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_826 + _839.xy) * shadowSpace, _799 + min(_839.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_826 + _853.xy) * shadowSpace, _799 + min(_853.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_826 + _867.xy) * shadowSpace, _799 + min(_867.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _880 / clamp(1.5 * _809, shadowTexel * 0.3125, _880), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _892 = 2;
            int _893 = 1;
            float _907;
            if ((_716 ? 2 : 1) < shadowCount)
            {
                _907 = 1.0 - _891;
            }
            else
            {
                _907 = (1.0 - _891) * clamp((_696 - _735) * 8.3333339691162109375, 0.0, 1.0);
            }
            _908 = _907;
            break;
        } while(false);
        _912 = _636 + (((sunColor * clamp(dot(_311, _334), 0.0, 1.0)) * (_327 + (_329 * min((_656 * _656) / (max(_649 * _649, 0.100000001490116119384765625) * ((_336 * 4.0) + 2.0)), 64.0)))) * (1.0 - _908));
    }
    else
    {
        _912 = _636;
    }
    vec3 _914;
    _914 = _912;
    vec3 _915;
    int _917 = 0;
    for (;;)
    {
        bool _927;
        if (_917 < 32)
        {
            _927 = _917 < lightCount;
        }
        else
        {
            _927 = false;
        }
        if (_927)
        {
            vec3 _932 = lightPlace[_917].xyz - pass_TEXCOORD0;
            float _933 = dot(_932, _932);
            float _936 = lightPlace[_917].w * lightPlace[_917].w;
            if (_933 < _936)
            {
                int _947 = int(lightColor[_917].w);
                int _948 = _947 & 3;
                vec3 _961;
                if (_948 >= 2)
                {
                    _961 = _932 + (lightSide[_917].xyz * clamp((-dot(_932, lightSide[_917].xyz)) / max(dot(lightSide[_917].xyz, lightSide[_917].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _961 = _932;
                }
                float _962 = dot(_961, _961);
                vec3 _965 = _961 * inversesqrt(max(_962, 9.9999999747524270787835121154785e-07));
                float _966 = _933 / _936;
                float _969 = clamp(1.0 - (_966 * _966), 0.0, 1.0);
                float _975 = (_969 * _969) / max(_962, max(lightAim[_917].w * lightAim[_917].w, 0.00999999977648258209228515625));
                float _999;
                if (_948 == 1)
                {
                    float _987 = clamp((dot(-_965, lightAim[_917].xyz) - lightSide[_917].x) * lightSide[_917].y, 0.0, 1.0);
                    _999 = _975 * (_987 * _987);
                }
                else
                {
                    float _998;
                    if (_948 == 2)
                    {
                        _998 = _975 * clamp(-dot(_965, lightAim[_917].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _998 = _975;
                    }
                    _999 = _998;
                }
                bvec3 _1002 = bvec3((_947 & 64) != 0);
                vec3 _1010 = normalize(_965 + _225);
                vec3 _1011 = cross(_311, _1010);
                float _1013 = clamp(dot(_965, _1010), 0.0, 1.0);
                float _1016 = clamp(dot(_311, _1010), 0.0, 1.0) * _336;
                float _1020 = _336 / (dot(_1011, _1011) + (_1016 * _1016));
                _915 = _914 + ((min(lightColor[_917].xyz * _999, vec3(1000.0)) * clamp(dot(_311, _965), 0.0, 1.0)) * (vec3(_1002.x ? vec3(0.0).x : _327.x, _1002.y ? vec3(0.0).y : _327.y, _1002.z ? vec3(0.0).z : _327.z) + (_329 * min((_1020 * _1020) / (max(_1013 * _1013, 0.100000001490116119384765625) * ((_336 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _915 = _914;
            }
            _914 = _915;
            _917++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1052;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1045 = texture(texture5, pass_TEXCOORD1).xyz;
        _1052 = surfaceGlow.xyz * (_1045 * ((_1045 * ((_1045 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1052 = surfaceGlow.xyz;
    }
    vec3 _1056 = (_914 + _1052) * exposure;
    vec3 _1094;
    if (isUnbounded != 0)
    {
        _1094 = _1056;
    }
    else
    {
        vec3 _1093;
        do
        {
            float _1069 = max(_1056.x, max(_1056.y, _1056.z));
            if (_1069 < 0.7599999904632568359375)
            {
                _1093 = _1056;
                break;
            }
            float _1075 = 1.0 - (0.0576000027358531951904296875 / (_1069 + (-0.519999980926513671875)));
            _1093 = mix(mix(vec3(_1075), (_1056 * _1075) / vec3(_1069), vec3(1.0 / ((0.1500000059604644775390625 * (_1069 - _1075)) + 1.0))), mix(_1056, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1056, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1056)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1094 = _1093;
    }
    vec3 _1166;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1166 = _1094;
            break;
        }
        vec3 _1102 = pass_TEXCOORD0 - viewPos;
        vec2 _1103 = _1102.xz;
        float _1108 = sqrt(dot(_1103, _1103) * dot(sunDirection.xz, sunDirection.xz));
        float _1116;
        if (_1108 > 9.9999997473787516355514526367188e-05)
        {
            _1116 = clamp(dot(_1103, sunDirection.xz) / _1108, 0.0, 1.0);
        }
        else
        {
            _1116 = 0.0;
        }
        float _1138 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1143 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1144 = _1143 - _1138;
        float _1158;
        if (abs(_1144) > 0.001000000047497451305389404296875)
        {
            _1158 = (exp(-_1138) - exp(-_1143)) / _1144;
        }
        else
        {
            _1158 = exp(-_1138);
        }
        _1166 = mix(mix(fogColor, fogSunColor, vec3(_1116)) + (fogGlow * pow(clamp(dot(normalize(_1102), sunDirection), 0.0, 1.0), 12.0)), _1094, vec3(exp(((-fogThickness) * length(_1102)) * _1158)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1166, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _210.w);
}
