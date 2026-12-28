// Made from lit_plain_rooms_capsules_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 42f6c3051b620b4f
vec3 _238;

uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
uniform vec4 paintLayers[5];
uniform vec4 paintLook;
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
uniform sampler2D texture2;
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
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _257 = normalize(pass_TEXCOORD3);
    vec3 _258 = dFdx(pass_TEXCOORD0);
    vec3 _259 = dFdy(pass_TEXCOORD0);
    vec2 _263 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _265 = _258.xz * paintLook.x;
    vec2 _267 = _259.xz * paintLook.x;
    float _268 = _257.x;
    float _270 = _257.z;
    bool _272 = abs(_268) > abs(_270);
    vec2 _278;
    if (_272)
    {
        _278 = pass_TEXCOORD0.zy;
    }
    else
    {
        _278 = pass_TEXCOORD0.xy;
    }
    vec2 _279 = _278 * paintLook.x;
    vec2 _285;
    if (_272)
    {
        _285 = _258.zy;
    }
    else
    {
        _285 = _258.xy;
    }
    vec2 _286 = _285 * paintLook.x;
    vec2 _292;
    if (_272)
    {
        _292 = _259.zy;
    }
    else
    {
        _292 = _259.xy;
    }
    vec2 _293 = _292 * paintLook.x;
    float _294 = _257.y;
    float _295 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _294);
    float _296 = 1.0 - _295;
    float _297 = _263.x;
    float _299 = _263.y;
    vec2 _306 = vec2((_297 * 0.800000011920928955078125) - (_299 * 0.60000002384185791015625), (_297 * 0.60000002384185791015625) + (_299 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _307 = _265.x;
    float _309 = _265.y;
    vec2 _316 = vec2((_307 * 0.800000011920928955078125) - (_309 * 0.60000002384185791015625), (_307 * 0.60000002384185791015625) + (_309 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _317 = _267.x;
    float _319 = _267.y;
    vec2 _326 = vec2((_317 * 0.800000011920928955078125) - (_319 * 0.60000002384185791015625), (_317 * 0.60000002384185791015625) + (_319 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _248[5];
    _248[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _248[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _248[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _248[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _248[0] = clamp((((1.0 - _248[1]) - _248[2]) - _248[3]) - _248[4], 0.0, 1.0);
    float _354;
    _354 = 0.0;
    vec4 _249[5];
    vec3 _250[5];
    float _355;
    for (int _357 = 0; _357 < 5; _354 = _355, _357++)
    {
        _249[_357] = vec4(0.0);
        _250[_357] = vec3(0.0);
        if (_248[_357] > 0.0040000001899898052215576171875)
        {
            vec4 _408;
            if (_296 < 1.0)
            {
                vec4 _407;
                do
                {
                    if (_357 == 0)
                    {
                        _407 = textureGrad(texture0, _263, _265, _267);
                        break;
                    }
                    if (_357 == 1)
                    {
                        _407 = textureGrad(texture1, _263, _265, _267);
                        break;
                    }
                    if (_357 == 2)
                    {
                        _407 = textureGrad(texture2, _263, _265, _267);
                        break;
                    }
                    if (_357 == 3)
                    {
                        _407 = textureGrad(texture3, _263, _265, _267);
                        break;
                    }
                    _407 = textureGrad(texture4, _263, _265, _267);
                    break;
                } while(false);
                _408 = _407;
            }
            else
            {
                _408 = vec4(0.0);
            }
            vec4 _448;
            if (_296 > 0.0)
            {
                vec4 _447;
                do
                {
                    if (_357 == 0)
                    {
                        _447 = textureGrad(texture0, _279, _286, _293);
                        break;
                    }
                    if (_357 == 1)
                    {
                        _447 = textureGrad(texture1, _279, _286, _293);
                        break;
                    }
                    if (_357 == 2)
                    {
                        _447 = textureGrad(texture2, _279, _286, _293);
                        break;
                    }
                    if (_357 == 3)
                    {
                        _447 = textureGrad(texture3, _279, _286, _293);
                        break;
                    }
                    _447 = textureGrad(texture4, _279, _286, _293);
                    break;
                } while(false);
                _448 = _447;
            }
            else
            {
                _448 = vec4(0.0);
            }
            _249[_357] = mix(_408, _448, vec4(_296));
            vec4 _485;
            do
            {
                if (_357 == 0)
                {
                    _485 = textureGrad(texture0, _306, _316, _326);
                    break;
                }
                if (_357 == 1)
                {
                    _485 = textureGrad(texture1, _306, _316, _326);
                    break;
                }
                if (_357 == 2)
                {
                    _485 = textureGrad(texture2, _306, _316, _326);
                    break;
                }
                if (_357 == 3)
                {
                    _485 = textureGrad(texture3, _306, _316, _326);
                    break;
                }
                _485 = textureGrad(texture4, _306, _316, _326);
                break;
            } while(false);
            _249[_357].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _485.z));
            vec2 _496 = ((_408.xy * 2.0) - vec2(1.0)) * (_295 * 2.0);
            vec2 _501 = ((_448.xy * 2.0) - vec2(1.0)) * (_296 * 2.0);
            vec3 _514;
            if (_272)
            {
                _514 = vec3(0.0, _501.yx);
            }
            else
            {
                _514 = vec3(_501, 0.0);
            }
            _250[_357] = vec3(_496.x, 0.0, _496.y) + _514;
            _355 = max(_354, _249[_357].w + (_248[_357] * 1.60000002384185791015625));
        }
        else
        {
            _355 = _354;
        }
    }
    vec2 _523;
    vec3 _526;
    vec3 _528;
    float _530;
    _523 = vec2(0.0);
    _526 = vec3(0.0);
    _528 = vec3(0.0);
    _530 = 0.0;
    vec2 _524;
    vec3 _527;
    vec3 _529;
    float _531;
    for (int _532 = 0; _532 < 5; _523 = _524, _526 = _527, _528 = _529, _530 = _531, _532++)
    {
        float _551;
        if (_248[_532] > 0.0040000001899898052215576171875)
        {
            _551 = max(((_249[_532].w + (_248[_532] * 1.60000002384185791015625)) - _354) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _551 = 0.0;
        }
        _527 = _526 + (paintLayers[_532].xyz * ((_249[_532].z * 2.0) * _551));
        _529 = _528 + (_250[_532] * _551);
        _524 = _523 + (vec2(paintLayers[_532].w, _249[_532].w) * _551);
        _531 = _530 + _551;
    }
    float _569 = max(_530, 9.9999997473787516355514526367188e-05);
    float _572 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _573 = vec3(_569);
    float _575 = 1.0 - _572;
    vec3 _578 = normalize(_257 - ((_528 / _573) * _575));
    float _596;
    if (_248[0] > 0.0040000001899898052215576171875)
    {
        _596 = 0.5 + _249[0].z;
    }
    else
    {
        _596 = 1.0;
    }
    vec3 _598;
    _598 = vec3(0.0);
    for (int _601 = 0; _601 < 5; )
    {
        _598 += (max((pow(max(paintLayers[_601].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _248[_601]);
        _601++;
        continue;
    }
    vec3 _626 = clamp((pass_TEXCOORD2.xyz - (_598 * _575)) / vec3(max(_572, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _634 = mix(_526 / _573, (_626 * ((_626 * ((_626 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _596, vec3(_572));
    vec3 _640 = normalize(viewPos - pass_TEXCOORD0);
    float _653;
    if ((surfaceMaps & 1) != 0)
    {
        _653 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _653 = surfaceNumbers.x;
    }
    float _654 = clamp(mix(_523.x / _569, 1.0, _572), 0.07999999821186065673828125, 1.0);
    vec3 _655 = dFdx(_578);
    vec3 _656 = dFdy(_578);
    float _661 = _654 * _654;
    float _667 = sqrt(sqrt(clamp((_661 * _661) + min(0.25 * (dot(_655, _655) + dot(_656, _656)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _669 = _634 * (1.0 - _653);
    vec3 _677 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _634, vec3(_653)) * _575;
    vec3 _682 = normalize(sunDirection);
    float _683 = _667 * _667;
    float _684 = max(_683, 0.02999999932944774627685546875);
    vec3 _685 = _578 * _578;
    float _691 = _685.x;
    float _698 = _685.y;
    float _706 = _685.z;
    vec3 _709 = (((ambientCube[int(_578.x < 0.0)] * _691) + (ambientCube[(_578.y < 0.0) ? 3 : 2] * _698)) + (ambientCube[(_578.z < 0.0) ? 5 : 4] * _706)).xyz;
    float _754;
    vec3 _755;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _718 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _723 = _257 * _257;
        vec3 _748 = ((_718 * _718) * bakedRange) * clamp(_709 / max((((ambientCube[int(_268 < 0.0)] * _723.x) + (ambientCube[(_294 < 0.0) ? 3 : 2] * _723.y)) + (ambientCube[(_270 < 0.0) ? 5 : 4] * _723.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _754 = clamp(dot(_748, vec3(0.333000004291534423828125)) / max(dot(_709, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _755 = _748;
    }
    else
    {
        _754 = 1.0;
        _755 = _709;
    }
    vec3 _764 = -_578;
    vec3 _785 = (((ambientCube[int(_764.x < 0.0)] * _691) + (ambientCube[(_764.y < 0.0) ? 3 : 2] * _698)) + (ambientCube[(_764.z < 0.0) ? 5 : 4] * _706)).xyz;
    vec3 _792 = reflect(-_640, _578);
    vec4 _794 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _667) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _795 = _794.x;
    vec2 _805 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_795 * _795, exp2((-9.27999973297119140625) * max(dot(_578, _640), 0.001000000047497451305389404296875))) * _795) + _794.y)) + _794.zw;
    float _816;
    _816 = 0.0;
    float _817;
    int _819 = 0;
    for (;;)
    {
        bool _829;
        if (_819 < 16)
        {
            _829 = _819 < capsuleCount;
        }
        else
        {
            _829 = false;
        }
        if (_829)
        {
            vec3 _834 = capsuleBodies[_819].xyz - pass_TEXCOORD0;
            if (dot(_834, _834) > (capsuleBodies[_819].w * capsuleBodies[_819].w))
            {
                _817 = _816;
                int _820 = _819 + 1;
                _816 = _817;
                _819 = _820;
                continue;
            }
            int _844 = int(capsuleParts[_819].x);
            int _847 = int(capsuleParts[_819].y);
            float _849;
            _849 = _816;
            float _850;
            int _852 = _844;
            for (;;)
            {
                bool _861;
                if (_852 < (_844 + _847))
                {
                    _861 = _852 < 96;
                }
                else
                {
                    _861 = false;
                }
                if (_861)
                {
                    vec3 _871 = ((capsuleFrom[_852].xyz + capsuleTo[_852].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_871, _871) < (capsuleTo[_852].w * capsuleTo[_852].w))
                    {
                        vec3 _880 = capsuleFrom[_852].xyz - pass_TEXCOORD0;
                        vec3 _881 = capsuleTo[_852].xyz - pass_TEXCOORD0;
                        vec3 _882 = _881 - _880;
                        float _884 = max(dot(_882, _882), 9.9999999392252902907785028219223e-09);
                        float _887 = (-dot(_880, _882)) / _884;
                        vec3 _890 = _880 + (_882 * clamp(_887, 0.0, 1.0));
                        float _892 = max(length(_890), capsuleFrom[_852].w);
                        float _897 = inversesqrt(_884);
                        vec3 _898 = _882 * _897;
                        float _900 = max(length(_880), capsuleFrom[_852].w);
                        float _902 = max(length(_881), capsuleFrom[_852].w);
                        float _928 = capsuleTo[_852].w - ((0.5 * _884) * _897);
                        _850 = _849 + ((clamp((((dot(_578, _880) / _900) + (dot(_578, _881) / _902)) + ((2.0 * dot(_578, _890)) / _892)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _892) * _892) / max(_928 * _928, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_852].w * capsuleFrom[_852].w) / (_892 * _892)) + (((0.6366198062896728515625 * capsuleFrom[_852].w) / max(length(_880 + (_882 * _887)), capsuleFrom[_852].w)) * abs((dot(_881, _898) / _902) - (dot(_880, _898) / _900)))));
                    }
                    else
                    {
                        _850 = _849;
                    }
                    _849 = _850;
                    _852++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _817 = _849;
            int _820 = _819 + 1;
            _816 = _817;
            _819 = _820;
            continue;
        }
        else
        {
            break;
        }
    }
    float _942 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _523.y / _569)), 1.0, _572) * exp(-_816);
    vec3 _1141;
    do
    {
        vec3 _1088;
        bool _1089;
        int _947 = 0;
        for (;;)
        {
            bool _958;
            if (_947 < 4)
            {
                _958 = _947 < roomCount;
            }
            else
            {
                _958 = false;
            }
            if (_958)
            {
                bool _974;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_947].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _974 = all(lessThan(pass_TEXCOORD0, roomHigh[_947].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _974 = false;
                }
                if (_974)
                {
                    float _981 = _792.x;
                    float _988;
                    if (_981 < 0.0)
                    {
                        _988 = min(_981, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _988 = max(_981, 9.9999997473787516355514526367188e-06);
                    }
                    float _989 = _792.y;
                    float _996;
                    if (_989 < 0.0)
                    {
                        _996 = min(_989, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _996 = max(_989, 9.9999997473787516355514526367188e-06);
                    }
                    float _997 = _792.z;
                    float _1004;
                    if (_997 < 0.0)
                    {
                        _1004 = min(_997, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1004 = max(_997, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1005 = vec3(_988, _996, _1004);
                    vec3 _1013 = max((roomLow[_947].xyz - pass_TEXCOORD0) / _1005, (roomHigh[_947].xyz - pass_TEXCOORD0) / _1005);
                    vec3 _1026 = normalize((pass_TEXCOORD0 + (_1005 * max(min(_1013.x, min(_1013.y, _1013.z)), 0.0))) - roomPlace[_947].xyz);
                    float _1030 = exp2(-floor((clamp((_667 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1036 = reflectionSize * _1030;
                    vec3 _1046 = _1026 / vec3((abs(_1026.x) + abs(_1026.y)) + abs(_1026.z));
                    vec2 _1064;
                    if (_1046.y >= 0.0)
                    {
                        _1064 = _1046.xz;
                    }
                    else
                    {
                        _1064 = (vec2(1.0) - abs(_1046.zx)) * vec2((_1046.x < 0.0) ? (-1.0) : 1.0, (_1046.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1088 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1030), float(_947)) + ((((((_1064 * 0.5) + vec2(0.5)) * (_1036 - 2.0)) + vec2(1.0)) / vec2(_1036)) * _1030)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _754, clamp(_667 * 2.0, 0.0, 1.0));
                    _1089 = true;
                    break;
                }
                _947++;
                continue;
            }
            else
            {
                _1088 = _238;
                _1089 = false;
                break;
            }
        }
        if (_1089)
        {
            _1141 = _1088;
            break;
        }
        vec3 _1139;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1098 = _792 * _792;
                _1139 = (((ambientCube[int(_792.x < 0.0)] * _1098.x) + (ambientCube[(_792.y < 0.0) ? 3 : 2] * _1098.y)) + (ambientCube[(_792.z < 0.0) ? 5 : 4] * _1098.z)).xyz;
                break;
            }
            float _1127 = _792.y;
            _1139 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1127, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _683, 0.0199999995529651641845703125 + _683, _1127)));
            break;
        } while(false);
        _1141 = _1139 * _754;
        break;
    } while(false);
    vec3 _1144 = ((((_755 * (1.0 + (surfaceMoreSky + (_572 * paintLook.z)))) + (_785 * (_572 * paintLook.w))) * _669) + (_1141 * ((_677 * _805.x) + vec3(_805.y * clamp(50.0 * _677.y, 0.0, 1.0))))) * _942;
    vec3 _1154;
    if (surfaceGlow.w > 0.0)
    {
        _1154 = _1144 + (((_785 * surfaceGlow.w) * _669) * _942);
    }
    else
    {
        _1154 = _1144;
    }
    vec3 _1644;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1169;
        int _1173;
        float _1400;
        do
        {
            _1169 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1170 = dFdx(_1169);
            vec3 _1171 = dFdy(_1169);
            _1173 = shadowsEnabled;
            if (_1173 == 0)
            {
                _1400 = 0.0;
                break;
            }
            float _1177 = dot(_257, _682);
            if (_1177 <= 0.0)
            {
                _1400 = 1.0;
                break;
            }
            if (_1169.z > 1.0)
            {
                _1400 = 0.0;
                break;
            }
            float _1188 = 1.0 - (32.0 * shadowTexel);
            vec2 _1192 = _1169.xy - vec2(0.5);
            vec2 _1197 = abs((_1192 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1201 = max(_1197.x, _1197.y) * 2.0;
            bool _1208;
            if (_1201 >= _1188)
            {
                _1208 = shadowCount > 1;
            }
            else
            {
                _1208 = false;
            }
            int _1209 = int(_1208);
            bool _1210 = false;
            bool _1211 = true;
            float _1227;
            if (!_1208)
            {
                _1227 = _1201;
            }
            else
            {
                vec2 _1222 = abs((_1192 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1227 = max(_1222.x, _1222.y) * 2.0;
            }
            if (_1227 >= _1188)
            {
                _1400 = 0.0;
                break;
            }
            float _1236 = _1170.x;
            float _1237 = _1171.y;
            float _1239 = _1170.y;
            float _1240 = _1171.x;
            float _1243 = _1170.z;
            float _1245 = _1171.z;
            vec3 _1275 = vec3(_1170.xy * shadowAreas[_1209].x, _1243);
            vec3 _1280 = vec3(_1171.xy * shadowAreas[_1209].x, _1245);
            int _1283 = 0;
            int _1284 = 0;
            float _1290 = shadowTexel * 0.75;
            float _1291 = _1169.z - ((shadowTexelDepth / shadowAreas[_1209].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_1177 * _1177, 1.0)) / _1177, ((length(vec2((_1243 * _1237) - (_1239 * _1245), (_1236 * _1245) - (_1243 * _1240))) / max(abs((_1236 * _1237) - (_1239 * _1240)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1297 = abs(_1275.xy) + abs(_1280.xy);
            float _1301 = max(max(_1297.x, _1297.y), 1.0000000116860974230803549289703e-07);
            float _1304 = min(1.0, (10.0 * shadowTexel) / _1301);
            float _1305 = 0.560000002384185791015625 * _1304;
            vec3 _1306 = _1275 * _1305;
            float _1307 = 0.189999997615814208984375 * _1304;
            vec3 _1308 = _1275 * _1307;
            vec3 _1309 = _1280 * _1305;
            vec3 _1310 = _1280 * _1307;
            float _1312 = shadowTexel * (-0.75);
            vec3 _1314 = (_1308 + _1309) + vec3(_1312, _1312, 0.0);
            vec2 _1318 = vec2(float(_1209 - 2 * (_1209 / 2)), 0.0) + vec3(((_1192 * shadowAreas[_1209].x) + vec2(0.5)) + shadowAreas[_1209].yz, _1291).xy;
            vec3 _1331 = (_1306 - _1310) + vec3(_1290, _1312, 0.0);
            vec3 _1345 = (_1310 - _1306) + vec3(_1312, _1290, 0.0);
            vec3 _1359 = (vec3(_1290, _1290, 0.0) - _1308) - _1309;
            float _1372 = 2.5 * shadowTexel;
            float _1383 = clamp(((((((textureLod(shadowMap, vec3((_1318 + _1314.xy) * shadowSpace, _1291 + min(_1314.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1318 + _1331.xy) * shadowSpace, _1291 + min(_1331.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1318 + _1345.xy) * shadowSpace, _1291 + min(_1345.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1318 + _1359.xy) * shadowSpace, _1291 + min(_1359.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1372 / clamp(1.5 * _1301, shadowTexel * 0.3125, _1372), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1384 = 2;
            int _1385 = 1;
            float _1399;
            if ((_1208 ? 2 : 1) < shadowCount)
            {
                _1399 = 1.0 - _1383;
            }
            else
            {
                _1399 = (1.0 - _1383) * clamp((_1188 - _1227) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1400 = _1399;
            break;
        } while(false);
        float _1401 = 1.0 - _1400;
        bool _1408;
        if (_1173 != 0)
        {
            _1408 = shadowCount == 0;
        }
        else
        {
            _1408 = true;
        }
        bool _1414;
        if (!_1408)
        {
            _1414 = _1169.z > 1.0;
        }
        else
        {
            _1414 = true;
        }
        bool _1439;
        if (!_1414)
        {
            int _1420 = shadowCount - 1;
            vec2 _1429 = abs(((_1169.xy - vec2(0.5)) * shadowAreas[_1420].x) + shadowAreas[_1420].yz);
            _1439 = (max(_1429.x, _1429.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1439 = true;
        }
        float _1563;
        if (_1439)
        {
            float _1445 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1447;
            _1447 = 1.0;
            float _1448;
            int _1450 = 0;
            for (;;)
            {
                bool _1460;
                if (_1450 < 16)
                {
                    _1460 = _1450 < capsuleCount;
                }
                else
                {
                    _1460 = false;
                }
                if (_1460)
                {
                    vec3 _1465 = capsuleBodies[_1450].xyz - pass_TEXCOORD0;
                    vec3 _1469 = _1465 - (_682 * clamp(dot(_1465, _682), 0.0, 10000.0));
                    if (dot(_1469, _1469) > (capsuleParts[_1450].z * capsuleParts[_1450].z))
                    {
                        _1448 = _1447;
                        int _1451 = _1450 + 1;
                        _1447 = _1448;
                        _1450 = _1451;
                        continue;
                    }
                    int _1479 = int(capsuleParts[_1450].x);
                    int _1482 = int(capsuleParts[_1450].y);
                    float _1484;
                    _1484 = _1447;
                    float _1485;
                    int _1487 = _1479;
                    for (;;)
                    {
                        bool _1496;
                        if (_1487 < (_1479 + _1482))
                        {
                            _1496 = _1487 < 96;
                        }
                        else
                        {
                            _1496 = false;
                        }
                        if (_1496)
                        {
                            float _1561;
                            do
                            {
                                vec3 _1504 = capsuleFrom[_1487].xyz - pass_TEXCOORD0;
                                vec3 _1508 = capsuleTo[_1487].xyz - capsuleFrom[_1487].xyz;
                                float _1510 = max(dot(_1508, _1508), 9.9999999392252902907785028219223e-09);
                                float _1511 = dot(_682, _1508);
                                float _1513 = dot(_1508, _1504);
                                float _1515 = _1510 - (_1511 * _1511);
                                vec3 _1520 = _1504 + (_1508 * clamp((-_1513) / _1510, 0.0, 1.0));
                                if (dot(_1520, _1520) < ((2.25 * capsuleFrom[_1487].w) * capsuleFrom[_1487].w))
                                {
                                    _1561 = 1.0;
                                    break;
                                }
                                float _1536;
                                if (_1515 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1536 = clamp(((dot(_682, _1504) * _1510) - (_1511 * _1513)) / _1515, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1536 = 0.0;
                                }
                                vec3 _1542 = _1504 + (_1508 * clamp(((_1511 * _1536) - _1513) / _1510, 0.0, 1.0));
                                float _1544 = clamp(dot(_682, _1542), 0.0, 10000.0);
                                float _1545 = max(_1544, capsuleFrom[_1487].w);
                                float _1549 = length(_1542 - (_682 * _1544)) / _1545;
                                float _1550 = capsuleFrom[_1487].w / _1545;
                                _1561 = 1.0 - clamp((min(_1549 + _1550, _1445) - max(_1549 - _1550, -_1445)) / (2.0 * _1445), 0.0, 1.0);
                                break;
                            } while(false);
                            _1485 = _1484 * _1561;
                            _1484 = _1485;
                            _1487++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1448 = _1484;
                    int _1451 = _1450 + 1;
                    _1447 = _1448;
                    _1450 = _1451;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1563 = _1401 * _1447;
        }
        else
        {
            _1563 = _1401;
        }
        float _1564 = dot(_578, _682);
        vec3 _1567 = normalize(_682 + _640);
        vec3 _1568 = cross(_578, _1567);
        float _1570 = clamp(dot(_682, _1567), 0.0, 1.0);
        float _1573 = clamp(dot(_578, _1567), 0.0, 1.0) * _684;
        float _1577 = _684 / (dot(_1568, _1568) + (_1573 * _1573));
        float _1640;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1640 = 1.0;
                break;
            }
            vec2 _1617 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1619 = abs(_1617 - vec2(0.5));
            _1640 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1617, 0.0).x, clamp((0.5 - max(_1619.x, _1619.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1644 = _1154 + ((((sunColor * clamp(_1564, 0.0, 1.0)) * (_669 + (_677 * min((_1577 * _1577) / (max(_1570 * _1570, 0.100000001490116119384765625) * ((_684 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _669) * (surfaceGlow.w * clamp(-_1564, 0.0, 1.0)))) * (_1563 * _1640));
    }
    else
    {
        _1644 = _1154;
    }
    vec3 _1646;
    _1646 = _1644;
    vec3 _1647;
    int _1649 = 0;
    for (;;)
    {
        bool _1659;
        if (_1649 < 32)
        {
            _1659 = _1649 < lightCount;
        }
        else
        {
            _1659 = false;
        }
        if (_1659)
        {
            vec3 _1664 = lightPlace[_1649].xyz - pass_TEXCOORD0;
            float _1665 = dot(_1664, _1664);
            float _1668 = lightPlace[_1649].w * lightPlace[_1649].w;
            if (_1665 < _1668)
            {
                int _1680 = int(lightColor[_1649].w) & 3;
                vec3 _1693;
                if (_1680 >= 2)
                {
                    _1693 = _1664 + (lightSide[_1649].xyz * clamp((-dot(_1664, lightSide[_1649].xyz)) / max(dot(lightSide[_1649].xyz, lightSide[_1649].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1693 = _1664;
                }
                float _1694 = dot(_1693, _1693);
                vec3 _1697 = _1693 * inversesqrt(max(_1694, 9.9999999747524270787835121154785e-07));
                float _1698 = _1665 / _1668;
                float _1701 = clamp(1.0 - (_1698 * _1698), 0.0, 1.0);
                float _1707 = (_1701 * _1701) / max(_1694, max(lightAim[_1649].w * lightAim[_1649].w, 0.00999999977648258209228515625));
                float _1731;
                if (_1680 == 1)
                {
                    float _1719 = clamp((dot(-_1697, lightAim[_1649].xyz) - lightSide[_1649].x) * lightSide[_1649].y, 0.0, 1.0);
                    _1731 = _1707 * (_1719 * _1719);
                }
                else
                {
                    float _1730;
                    if (_1680 == 2)
                    {
                        _1730 = _1707 * clamp(-dot(_1697, lightAim[_1649].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1730 = _1707;
                    }
                    _1731 = _1730;
                }
                bvec3 _1740 = bvec3((int(lightColor[_1649].w) & 64) != 0);
                vec3 _1745 = normalize(_1697 + _640);
                vec3 _1746 = cross(_578, _1745);
                float _1748 = clamp(dot(_1697, _1745), 0.0, 1.0);
                float _1751 = clamp(dot(_578, _1745), 0.0, 1.0) * _684;
                float _1755 = _684 / (dot(_1746, _1746) + (_1751 * _1751));
                vec3 _1767 = (min(lightColor[_1649].xyz * _1731, vec3(1000.0)) * clamp(dot(_578, _1697), 0.0, 1.0)) * (vec3(_1740.x ? vec3(0.0).x : _669.x, _1740.y ? vec3(0.0).y : _669.y, _1740.z ? vec3(0.0).z : _669.z) + (_677 * min((_1755 * _1755) / (max(_1748 * _1748, 0.100000001490116119384765625) * ((_684 * 4.0) + 2.0)), 64.0)));
                bool _1773;
                if (lightColor[_1649].w >= 128.0)
                {
                    _1773 = any(greaterThan(_1767, vec3(0.0)));
                }
                else
                {
                    _1773 = false;
                }
                vec3 _1902;
                if (_1773)
                {
                    float _1777 = max(length(_1664), 0.001000000047497451305389404296875);
                    vec3 _1779 = _1664 / vec3(_1777);
                    float _1784 = max(max(lightAim[_1649].w, 0.0199999995529651641845703125) / _1777, 0.00200000009499490261077880859375);
                    float _1786;
                    _1786 = 1.0;
                    float _1787;
                    int _1789 = 0;
                    for (;;)
                    {
                        bool _1799;
                        if (_1789 < 16)
                        {
                            _1799 = _1789 < capsuleCount;
                        }
                        else
                        {
                            _1799 = false;
                        }
                        if (_1799)
                        {
                            vec3 _1804 = capsuleBodies[_1789].xyz - pass_TEXCOORD0;
                            vec3 _1808 = _1804 - (_1779 * clamp(dot(_1804, _1779), 0.0, _1777));
                            if (dot(_1808, _1808) > (capsuleParts[_1789].z * capsuleParts[_1789].z))
                            {
                                _1787 = _1786;
                                int _1790 = _1789 + 1;
                                _1786 = _1787;
                                _1789 = _1790;
                                continue;
                            }
                            int _1818 = int(capsuleParts[_1789].x);
                            int _1821 = int(capsuleParts[_1789].y);
                            float _1823;
                            _1823 = _1786;
                            float _1824;
                            int _1826 = _1818;
                            for (;;)
                            {
                                bool _1835;
                                if (_1826 < (_1818 + _1821))
                                {
                                    _1835 = _1826 < 96;
                                }
                                else
                                {
                                    _1835 = false;
                                }
                                if (_1835)
                                {
                                    float _1900;
                                    do
                                    {
                                        vec3 _1843 = capsuleFrom[_1826].xyz - pass_TEXCOORD0;
                                        vec3 _1847 = capsuleTo[_1826].xyz - capsuleFrom[_1826].xyz;
                                        float _1849 = max(dot(_1847, _1847), 9.9999999392252902907785028219223e-09);
                                        float _1850 = dot(_1779, _1847);
                                        float _1852 = dot(_1847, _1843);
                                        float _1854 = _1849 - (_1850 * _1850);
                                        vec3 _1859 = _1843 + (_1847 * clamp((-_1852) / _1849, 0.0, 1.0));
                                        if (dot(_1859, _1859) < ((2.25 * capsuleFrom[_1826].w) * capsuleFrom[_1826].w))
                                        {
                                            _1900 = 1.0;
                                            break;
                                        }
                                        float _1875;
                                        if (_1854 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1875 = clamp(((dot(_1779, _1843) * _1849) - (_1850 * _1852)) / _1854, 0.0, _1777);
                                        }
                                        else
                                        {
                                            _1875 = 0.0;
                                        }
                                        vec3 _1881 = _1843 + (_1847 * clamp(((_1850 * _1875) - _1852) / _1849, 0.0, 1.0));
                                        float _1883 = clamp(dot(_1779, _1881), 0.0, _1777);
                                        float _1884 = max(_1883, capsuleFrom[_1826].w);
                                        float _1888 = length(_1881 - (_1779 * _1883)) / _1884;
                                        float _1889 = capsuleFrom[_1826].w / _1884;
                                        _1900 = 1.0 - clamp((min(_1888 + _1889, _1784) - max(_1888 - _1889, -_1784)) / (2.0 * _1784), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1824 = _1823 * _1900;
                                    _1823 = _1824;
                                    _1826++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1787 = _1823;
                            int _1790 = _1789 + 1;
                            _1786 = _1787;
                            _1789 = _1790;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1902 = _1767 * _1786;
                }
                else
                {
                    _1902 = _1767;
                }
                _1647 = _1646 + _1902;
            }
            else
            {
                _1647 = _1646;
            }
            _1646 = _1647;
            _1649++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1922;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1915 = texture(texture5, pass_TEXCOORD1).xyz;
        _1922 = surfaceGlow.xyz * (_1915 * ((_1915 * ((_1915 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1922 = surfaceGlow.xyz;
    }
    vec3 _1926 = (_1646 + _1922) * exposure;
    vec3 _1999;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1999 = _1926;
            break;
        }
        vec3 _1934 = pass_TEXCOORD0 - viewPos;
        float _1936 = max(length(_1934), 0.001000000047497451305389404296875);
        float _1938 = dot(_1934, sunDirection) / _1936;
        float _1941 = airAhead * airAhead;
        float _1947 = inversesqrt(max((1.0 + _1941) - ((2.0 * airAhead) * _1938), 9.9999997473787516355514526367188e-05));
        float _1976 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1979 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1980 = _1979 - _1976;
        float _1994;
        if (abs(_1980) > 0.001000000047497451305389404296875)
        {
            _1994 = (exp(-_1976) - exp(-_1979)) / _1980;
        }
        else
        {
            _1994 = exp(-_1976);
        }
        _1999 = mix(((airEven * (1.0 + (_1938 * _1938))) + (airForward * ((((1.0 - _1941) * _1947) * _1947) * _1947))) + airAround, _1926, exp((-airHides) * (_1936 * _1994)));
        break;
    } while(false);
    vec3 _2037;
    if (isUnbounded != 0)
    {
        _2037 = _1999;
    }
    else
    {
        vec3 _2036;
        do
        {
            float _2012 = max(_1999.x, max(_1999.y, _1999.z));
            if (_2012 < 0.7599999904632568359375)
            {
                _2036 = _1999;
                break;
            }
            float _2018 = 1.0 - (0.0576000027358531951904296875 / (_2012 + (-0.519999980926513671875)));
            _2036 = mix(mix(vec3(_2018), (_1999 * _2018) / vec3(_2012), vec3(1.0 / ((0.1500000059604644775390625 * (_2012 - _2018)) + 1.0))), mix(_1999, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1999, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1999)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2037 = _2036;
    }
    vec3 _2109;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2109 = _2037;
            break;
        }
        vec3 _2045 = pass_TEXCOORD0 - viewPos;
        float _2050 = sqrt(dot(_2045, _2045) * dot(sunDirection.xz, sunDirection.xz));
        float _2059;
        if (_2050 > 9.9999997473787516355514526367188e-05)
        {
            _2059 = clamp(dot(_2045.xz, sunDirection.xz) / _2050, 0.0, 1.0);
        }
        else
        {
            _2059 = 0.0;
        }
        float _2086 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2089 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2090 = _2089 - _2086;
        float _2104;
        if (abs(_2090) > 0.001000000047497451305389404296875)
        {
            _2104 = (exp(-_2086) - exp(-_2089)) / _2090;
        }
        else
        {
            _2104 = exp(-_2086);
        }
        _2109 = mix(mix(fogColor, fogSunColor, vec3(_2059)) + (fogGlow * pow(clamp(dot(normalize(_2045), sunDirection), 0.0, 1.0), 12.0)), _2037, vec3(exp(((-fogThickness) * length(_2045)) * _2104)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2109, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
