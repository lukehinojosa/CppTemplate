// Made from lit_plain_rooms_capsules_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 942e32118e3e7267
vec3 _237;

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
    vec3 _256 = normalize(pass_TEXCOORD3);
    vec3 _257 = dFdx(pass_TEXCOORD0);
    vec3 _258 = dFdy(pass_TEXCOORD0);
    vec2 _262 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _264 = _257.xz * paintLook.x;
    vec2 _266 = _258.xz * paintLook.x;
    float _267 = _256.x;
    float _269 = _256.z;
    bool _271 = abs(_267) > abs(_269);
    vec2 _277;
    if (_271)
    {
        _277 = pass_TEXCOORD0.zy;
    }
    else
    {
        _277 = pass_TEXCOORD0.xy;
    }
    vec2 _278 = _277 * paintLook.x;
    vec2 _284;
    if (_271)
    {
        _284 = _257.zy;
    }
    else
    {
        _284 = _257.xy;
    }
    vec2 _285 = _284 * paintLook.x;
    vec2 _291;
    if (_271)
    {
        _291 = _258.zy;
    }
    else
    {
        _291 = _258.xy;
    }
    vec2 _292 = _291 * paintLook.x;
    float _293 = _256.y;
    float _294 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _293);
    float _295 = 1.0 - _294;
    float _296 = _262.x;
    float _298 = _262.y;
    vec2 _305 = vec2((_296 * 0.800000011920928955078125) - (_298 * 0.60000002384185791015625), (_296 * 0.60000002384185791015625) + (_298 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _306 = _264.x;
    float _308 = _264.y;
    vec2 _315 = vec2((_306 * 0.800000011920928955078125) - (_308 * 0.60000002384185791015625), (_306 * 0.60000002384185791015625) + (_308 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _316 = _266.x;
    float _318 = _266.y;
    vec2 _325 = vec2((_316 * 0.800000011920928955078125) - (_318 * 0.60000002384185791015625), (_316 * 0.60000002384185791015625) + (_318 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _247[5];
    _247[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _247[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _247[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _247[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _247[0] = clamp((((1.0 - _247[1]) - _247[2]) - _247[3]) - _247[4], 0.0, 1.0);
    float _353;
    _353 = 0.0;
    vec4 _248[5];
    vec3 _249[5];
    float _354;
    for (int _356 = 0; _356 < 5; _353 = _354, _356++)
    {
        _248[_356] = vec4(0.0);
        _249[_356] = vec3(0.0);
        if (_247[_356] > 0.0040000001899898052215576171875)
        {
            vec4 _407;
            if (_295 < 1.0)
            {
                vec4 _406;
                do
                {
                    if (_356 == 0)
                    {
                        _406 = textureGrad(texture0, _262, _264, _266);
                        break;
                    }
                    if (_356 == 1)
                    {
                        _406 = textureGrad(texture1, _262, _264, _266);
                        break;
                    }
                    if (_356 == 2)
                    {
                        _406 = textureGrad(texture2, _262, _264, _266);
                        break;
                    }
                    if (_356 == 3)
                    {
                        _406 = textureGrad(texture3, _262, _264, _266);
                        break;
                    }
                    _406 = textureGrad(texture4, _262, _264, _266);
                    break;
                } while(false);
                _407 = _406;
            }
            else
            {
                _407 = vec4(0.0);
            }
            vec4 _447;
            if (_295 > 0.0)
            {
                vec4 _446;
                do
                {
                    if (_356 == 0)
                    {
                        _446 = textureGrad(texture0, _278, _285, _292);
                        break;
                    }
                    if (_356 == 1)
                    {
                        _446 = textureGrad(texture1, _278, _285, _292);
                        break;
                    }
                    if (_356 == 2)
                    {
                        _446 = textureGrad(texture2, _278, _285, _292);
                        break;
                    }
                    if (_356 == 3)
                    {
                        _446 = textureGrad(texture3, _278, _285, _292);
                        break;
                    }
                    _446 = textureGrad(texture4, _278, _285, _292);
                    break;
                } while(false);
                _447 = _446;
            }
            else
            {
                _447 = vec4(0.0);
            }
            _248[_356] = mix(_407, _447, vec4(_295));
            vec4 _484;
            do
            {
                if (_356 == 0)
                {
                    _484 = textureGrad(texture0, _305, _315, _325);
                    break;
                }
                if (_356 == 1)
                {
                    _484 = textureGrad(texture1, _305, _315, _325);
                    break;
                }
                if (_356 == 2)
                {
                    _484 = textureGrad(texture2, _305, _315, _325);
                    break;
                }
                if (_356 == 3)
                {
                    _484 = textureGrad(texture3, _305, _315, _325);
                    break;
                }
                _484 = textureGrad(texture4, _305, _315, _325);
                break;
            } while(false);
            _248[_356].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _484.z));
            vec2 _495 = ((_407.xy * 2.0) - vec2(1.0)) * (_294 * 2.0);
            vec2 _500 = ((_447.xy * 2.0) - vec2(1.0)) * (_295 * 2.0);
            vec3 _513;
            if (_271)
            {
                _513 = vec3(0.0, _500.yx);
            }
            else
            {
                _513 = vec3(_500, 0.0);
            }
            _249[_356] = vec3(_495.x, 0.0, _495.y) + _513;
            _354 = max(_353, _248[_356].w + (_247[_356] * 1.60000002384185791015625));
        }
        else
        {
            _354 = _353;
        }
    }
    vec2 _522;
    vec3 _525;
    vec3 _527;
    float _529;
    _522 = vec2(0.0);
    _525 = vec3(0.0);
    _527 = vec3(0.0);
    _529 = 0.0;
    vec2 _523;
    vec3 _526;
    vec3 _528;
    float _530;
    for (int _531 = 0; _531 < 5; _522 = _523, _525 = _526, _527 = _528, _529 = _530, _531++)
    {
        float _550;
        if (_247[_531] > 0.0040000001899898052215576171875)
        {
            _550 = max(((_248[_531].w + (_247[_531] * 1.60000002384185791015625)) - _353) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _550 = 0.0;
        }
        _526 = _525 + (paintLayers[_531].xyz * ((_248[_531].z * 2.0) * _550));
        _528 = _527 + (_249[_531] * _550);
        _523 = _522 + (vec2(paintLayers[_531].w, _248[_531].w) * _550);
        _530 = _529 + _550;
    }
    float _568 = max(_529, 9.9999997473787516355514526367188e-05);
    float _571 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _572 = vec3(_568);
    float _574 = 1.0 - _571;
    vec3 _577 = normalize(_256 - ((_527 / _572) * _574));
    float _595;
    if (_247[0] > 0.0040000001899898052215576171875)
    {
        _595 = 0.5 + _248[0].z;
    }
    else
    {
        _595 = 1.0;
    }
    vec3 _597;
    _597 = vec3(0.0);
    for (int _600 = 0; _600 < 5; )
    {
        _597 += (max((pow(max(paintLayers[_600].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _247[_600]);
        _600++;
        continue;
    }
    vec3 _625 = clamp((pass_TEXCOORD2.xyz - (_597 * _574)) / vec3(max(_571, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _633 = mix(_525 / _572, (_625 * ((_625 * ((_625 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _595, vec3(_571));
    vec3 _639 = normalize(viewPos - pass_TEXCOORD0);
    float _652;
    if ((surfaceMaps & 1) != 0)
    {
        _652 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _652 = surfaceNumbers.x;
    }
    float _653 = clamp(mix(_522.x / _568, 1.0, _571), 0.07999999821186065673828125, 1.0);
    vec3 _654 = dFdx(_577);
    vec3 _655 = dFdy(_577);
    float _660 = _653 * _653;
    float _666 = sqrt(sqrt(clamp((_660 * _660) + min(0.25 * (dot(_654, _654) + dot(_655, _655)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _668 = _633 * (1.0 - _652);
    vec3 _676 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _633, vec3(_652)) * _574;
    vec3 _681 = normalize(sunDirection);
    float _682 = _666 * _666;
    float _683 = max(_682, 0.02999999932944774627685546875);
    vec3 _684 = _577 * _577;
    float _690 = _684.x;
    float _697 = _684.y;
    float _705 = _684.z;
    vec3 _708 = (((ambientCube[int(_577.x < 0.0)] * _690) + (ambientCube[(_577.y < 0.0) ? 3 : 2] * _697)) + (ambientCube[(_577.z < 0.0) ? 5 : 4] * _705)).xyz;
    float _753;
    vec3 _754;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _717 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _722 = _256 * _256;
        vec3 _747 = ((_717 * _717) * bakedRange) * clamp(_708 / max((((ambientCube[int(_267 < 0.0)] * _722.x) + (ambientCube[(_293 < 0.0) ? 3 : 2] * _722.y)) + (ambientCube[(_269 < 0.0) ? 5 : 4] * _722.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _753 = clamp(dot(_747, vec3(0.333000004291534423828125)) / max(dot(_708, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _754 = _747;
    }
    else
    {
        _753 = 1.0;
        _754 = _708;
    }
    vec3 _763 = -_577;
    vec3 _784 = (((ambientCube[int(_763.x < 0.0)] * _690) + (ambientCube[(_763.y < 0.0) ? 3 : 2] * _697)) + (ambientCube[(_763.z < 0.0) ? 5 : 4] * _705)).xyz;
    vec3 _791 = reflect(-_639, _577);
    vec4 _793 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _666) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _794 = _793.x;
    vec2 _804 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_794 * _794, exp2((-9.27999973297119140625) * max(dot(_577, _639), 0.001000000047497451305389404296875))) * _794) + _793.y)) + _793.zw;
    float _815;
    _815 = 0.0;
    float _816;
    int _818 = 0;
    for (;;)
    {
        bool _828;
        if (_818 < 16)
        {
            _828 = _818 < capsuleCount;
        }
        else
        {
            _828 = false;
        }
        if (_828)
        {
            vec3 _833 = capsuleBodies[_818].xyz - pass_TEXCOORD0;
            if (dot(_833, _833) > (capsuleBodies[_818].w * capsuleBodies[_818].w))
            {
                _816 = _815;
                int _819 = _818 + 1;
                _815 = _816;
                _818 = _819;
                continue;
            }
            int _843 = int(capsuleParts[_818].x);
            int _846 = int(capsuleParts[_818].y);
            float _848;
            _848 = _815;
            float _849;
            int _851 = _843;
            for (;;)
            {
                bool _860;
                if (_851 < (_843 + _846))
                {
                    _860 = _851 < 96;
                }
                else
                {
                    _860 = false;
                }
                if (_860)
                {
                    vec3 _870 = ((capsuleFrom[_851].xyz + capsuleTo[_851].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_870, _870) < (capsuleTo[_851].w * capsuleTo[_851].w))
                    {
                        vec3 _879 = capsuleFrom[_851].xyz - pass_TEXCOORD0;
                        vec3 _880 = capsuleTo[_851].xyz - pass_TEXCOORD0;
                        vec3 _881 = _880 - _879;
                        float _883 = max(dot(_881, _881), 9.9999999392252902907785028219223e-09);
                        float _886 = (-dot(_879, _881)) / _883;
                        vec3 _889 = _879 + (_881 * clamp(_886, 0.0, 1.0));
                        float _891 = max(length(_889), capsuleFrom[_851].w);
                        float _896 = inversesqrt(_883);
                        vec3 _897 = _881 * _896;
                        float _899 = max(length(_879), capsuleFrom[_851].w);
                        float _901 = max(length(_880), capsuleFrom[_851].w);
                        float _927 = capsuleTo[_851].w - ((0.5 * _883) * _896);
                        _849 = _848 + ((clamp((((dot(_577, _879) / _899) + (dot(_577, _880) / _901)) + ((2.0 * dot(_577, _889)) / _891)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _891) * _891) / max(_927 * _927, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_851].w * capsuleFrom[_851].w) / (_891 * _891)) + (((0.6366198062896728515625 * capsuleFrom[_851].w) / max(length(_879 + (_881 * _886)), capsuleFrom[_851].w)) * abs((dot(_880, _897) / _901) - (dot(_879, _897) / _899)))));
                    }
                    else
                    {
                        _849 = _848;
                    }
                    _848 = _849;
                    _851++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _816 = _848;
            int _819 = _818 + 1;
            _815 = _816;
            _818 = _819;
            continue;
        }
        else
        {
            break;
        }
    }
    float _941 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _522.y / _568)), 1.0, _571) * exp(-_815);
    vec3 _1140;
    do
    {
        vec3 _1087;
        bool _1088;
        int _946 = 0;
        for (;;)
        {
            bool _957;
            if (_946 < 4)
            {
                _957 = _946 < roomCount;
            }
            else
            {
                _957 = false;
            }
            if (_957)
            {
                bool _973;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_946].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _973 = all(lessThan(pass_TEXCOORD0, roomHigh[_946].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _973 = false;
                }
                if (_973)
                {
                    float _980 = _791.x;
                    float _987;
                    if (_980 < 0.0)
                    {
                        _987 = min(_980, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _987 = max(_980, 9.9999997473787516355514526367188e-06);
                    }
                    float _988 = _791.y;
                    float _995;
                    if (_988 < 0.0)
                    {
                        _995 = min(_988, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _995 = max(_988, 9.9999997473787516355514526367188e-06);
                    }
                    float _996 = _791.z;
                    float _1003;
                    if (_996 < 0.0)
                    {
                        _1003 = min(_996, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1003 = max(_996, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1004 = vec3(_987, _995, _1003);
                    vec3 _1012 = max((roomLow[_946].xyz - pass_TEXCOORD0) / _1004, (roomHigh[_946].xyz - pass_TEXCOORD0) / _1004);
                    vec3 _1025 = normalize((pass_TEXCOORD0 + (_1004 * max(min(_1012.x, min(_1012.y, _1012.z)), 0.0))) - roomPlace[_946].xyz);
                    float _1029 = exp2(-floor((clamp((_666 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1035 = reflectionSize * _1029;
                    vec3 _1045 = _1025 / vec3((abs(_1025.x) + abs(_1025.y)) + abs(_1025.z));
                    vec2 _1063;
                    if (_1045.y >= 0.0)
                    {
                        _1063 = _1045.xz;
                    }
                    else
                    {
                        _1063 = (vec2(1.0) - abs(_1045.zx)) * vec2((_1045.x < 0.0) ? (-1.0) : 1.0, (_1045.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1087 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1029), float(_946)) + ((((((_1063 * 0.5) + vec2(0.5)) * (_1035 - 2.0)) + vec2(1.0)) / vec2(_1035)) * _1029)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _753, clamp(_666 * 2.0, 0.0, 1.0));
                    _1088 = true;
                    break;
                }
                _946++;
                continue;
            }
            else
            {
                _1087 = _237;
                _1088 = false;
                break;
            }
        }
        if (_1088)
        {
            _1140 = _1087;
            break;
        }
        vec3 _1138;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1097 = _791 * _791;
                _1138 = (((ambientCube[int(_791.x < 0.0)] * _1097.x) + (ambientCube[(_791.y < 0.0) ? 3 : 2] * _1097.y)) + (ambientCube[(_791.z < 0.0) ? 5 : 4] * _1097.z)).xyz;
                break;
            }
            float _1126 = _791.y;
            _1138 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1126, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _682, 0.0199999995529651641845703125 + _682, _1126)));
            break;
        } while(false);
        _1140 = _1138 * _753;
        break;
    } while(false);
    vec3 _1143 = ((((_754 * (1.0 + (surfaceMoreSky + (_571 * paintLook.z)))) + (_784 * (_571 * paintLook.w))) * _668) + (_1140 * ((_676 * _804.x) + vec3(_804.y * clamp(50.0 * _676.y, 0.0, 1.0))))) * _941;
    vec3 _1153;
    if (surfaceGlow.w > 0.0)
    {
        _1153 = _1143 + (((_784 * surfaceGlow.w) * _668) * _941);
    }
    else
    {
        _1153 = _1143;
    }
    vec3 _1643;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1168;
        int _1172;
        float _1399;
        do
        {
            _1168 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1169 = dFdx(_1168);
            vec3 _1170 = dFdy(_1168);
            _1172 = shadowsEnabled;
            if (_1172 == 0)
            {
                _1399 = 0.0;
                break;
            }
            float _1176 = dot(_256, _681);
            if (_1176 <= 0.0)
            {
                _1399 = 1.0;
                break;
            }
            if (_1168.z > 1.0)
            {
                _1399 = 0.0;
                break;
            }
            float _1187 = 1.0 - (32.0 * shadowTexel);
            vec2 _1191 = _1168.xy - vec2(0.5);
            vec2 _1196 = abs((_1191 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1200 = max(_1196.x, _1196.y) * 2.0;
            bool _1207;
            if (_1200 >= _1187)
            {
                _1207 = shadowCount > 1;
            }
            else
            {
                _1207 = false;
            }
            int _1208 = int(_1207);
            bool _1209 = false;
            bool _1210 = true;
            float _1226;
            if (!_1207)
            {
                _1226 = _1200;
            }
            else
            {
                vec2 _1221 = abs((_1191 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1226 = max(_1221.x, _1221.y) * 2.0;
            }
            if (_1226 >= _1187)
            {
                _1399 = 0.0;
                break;
            }
            float _1235 = _1169.x;
            float _1236 = _1170.y;
            float _1238 = _1169.y;
            float _1239 = _1170.x;
            float _1242 = _1169.z;
            float _1244 = _1170.z;
            vec3 _1274 = vec3(_1169.xy * shadowAreas[_1208].x, _1242);
            vec3 _1279 = vec3(_1170.xy * shadowAreas[_1208].x, _1244);
            int _1282 = 0;
            int _1283 = 0;
            float _1289 = shadowTexel * 0.75;
            float _1290 = _1168.z - ((shadowTexelDepth / shadowAreas[_1208].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_1176 * _1176, 1.0)) / _1176, ((length(vec2((_1242 * _1236) - (_1238 * _1244), (_1235 * _1244) - (_1242 * _1239))) / max(abs((_1235 * _1236) - (_1238 * _1239)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1296 = abs(_1274.xy) + abs(_1279.xy);
            float _1300 = max(max(_1296.x, _1296.y), 1.0000000116860974230803549289703e-07);
            float _1303 = min(1.0, (10.0 * shadowTexel) / _1300);
            float _1304 = 0.560000002384185791015625 * _1303;
            vec3 _1305 = _1274 * _1304;
            float _1306 = 0.189999997615814208984375 * _1303;
            vec3 _1307 = _1274 * _1306;
            vec3 _1308 = _1279 * _1304;
            vec3 _1309 = _1279 * _1306;
            float _1311 = shadowTexel * (-0.75);
            vec3 _1313 = (_1307 + _1308) + vec3(_1311, _1311, 0.0);
            vec2 _1317 = vec2(float(_1208 - 2 * (_1208 / 2)), 0.0) + vec3(((_1191 * shadowAreas[_1208].x) + vec2(0.5)) + shadowAreas[_1208].yz, _1290).xy;
            vec3 _1330 = (_1305 - _1309) + vec3(_1289, _1311, 0.0);
            vec3 _1344 = (_1309 - _1305) + vec3(_1311, _1289, 0.0);
            vec3 _1358 = (vec3(_1289, _1289, 0.0) - _1307) - _1308;
            float _1371 = 2.5 * shadowTexel;
            float _1382 = clamp(((((((textureLod(shadowMap, vec3((_1317 + _1313.xy) * shadowSpace, _1290 + min(_1313.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1317 + _1330.xy) * shadowSpace, _1290 + min(_1330.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1317 + _1344.xy) * shadowSpace, _1290 + min(_1344.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1317 + _1358.xy) * shadowSpace, _1290 + min(_1358.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1371 / clamp(1.5 * _1300, shadowTexel * 0.3125, _1371), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1383 = 2;
            int _1384 = 1;
            float _1398;
            if ((_1207 ? 2 : 1) < shadowCount)
            {
                _1398 = 1.0 - _1382;
            }
            else
            {
                _1398 = (1.0 - _1382) * clamp((_1187 - _1226) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1399 = _1398;
            break;
        } while(false);
        float _1400 = 1.0 - _1399;
        bool _1407;
        if (_1172 != 0)
        {
            _1407 = shadowCount == 0;
        }
        else
        {
            _1407 = true;
        }
        bool _1413;
        if (!_1407)
        {
            _1413 = _1168.z > 1.0;
        }
        else
        {
            _1413 = true;
        }
        bool _1438;
        if (!_1413)
        {
            int _1419 = shadowCount - 1;
            vec2 _1428 = abs(((_1168.xy - vec2(0.5)) * shadowAreas[_1419].x) + shadowAreas[_1419].yz);
            _1438 = (max(_1428.x, _1428.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1438 = true;
        }
        float _1562;
        if (_1438)
        {
            float _1444 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1446;
            _1446 = 1.0;
            float _1447;
            int _1449 = 0;
            for (;;)
            {
                bool _1459;
                if (_1449 < 16)
                {
                    _1459 = _1449 < capsuleCount;
                }
                else
                {
                    _1459 = false;
                }
                if (_1459)
                {
                    vec3 _1464 = capsuleBodies[_1449].xyz - pass_TEXCOORD0;
                    vec3 _1468 = _1464 - (_681 * clamp(dot(_1464, _681), 0.0, 10000.0));
                    if (dot(_1468, _1468) > (capsuleParts[_1449].z * capsuleParts[_1449].z))
                    {
                        _1447 = _1446;
                        int _1450 = _1449 + 1;
                        _1446 = _1447;
                        _1449 = _1450;
                        continue;
                    }
                    int _1478 = int(capsuleParts[_1449].x);
                    int _1481 = int(capsuleParts[_1449].y);
                    float _1483;
                    _1483 = _1446;
                    float _1484;
                    int _1486 = _1478;
                    for (;;)
                    {
                        bool _1495;
                        if (_1486 < (_1478 + _1481))
                        {
                            _1495 = _1486 < 96;
                        }
                        else
                        {
                            _1495 = false;
                        }
                        if (_1495)
                        {
                            float _1560;
                            do
                            {
                                vec3 _1503 = capsuleFrom[_1486].xyz - pass_TEXCOORD0;
                                vec3 _1507 = capsuleTo[_1486].xyz - capsuleFrom[_1486].xyz;
                                float _1509 = max(dot(_1507, _1507), 9.9999999392252902907785028219223e-09);
                                float _1510 = dot(_681, _1507);
                                float _1512 = dot(_1507, _1503);
                                float _1514 = _1509 - (_1510 * _1510);
                                vec3 _1519 = _1503 + (_1507 * clamp((-_1512) / _1509, 0.0, 1.0));
                                if (dot(_1519, _1519) < ((2.25 * capsuleFrom[_1486].w) * capsuleFrom[_1486].w))
                                {
                                    _1560 = 1.0;
                                    break;
                                }
                                float _1535;
                                if (_1514 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1535 = clamp(((dot(_681, _1503) * _1509) - (_1510 * _1512)) / _1514, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1535 = 0.0;
                                }
                                vec3 _1541 = _1503 + (_1507 * clamp(((_1510 * _1535) - _1512) / _1509, 0.0, 1.0));
                                float _1543 = clamp(dot(_681, _1541), 0.0, 10000.0);
                                float _1544 = max(_1543, capsuleFrom[_1486].w);
                                float _1548 = length(_1541 - (_681 * _1543)) / _1544;
                                float _1549 = capsuleFrom[_1486].w / _1544;
                                _1560 = 1.0 - clamp((min(_1548 + _1549, _1444) - max(_1548 - _1549, -_1444)) / (2.0 * _1444), 0.0, 1.0);
                                break;
                            } while(false);
                            _1484 = _1483 * _1560;
                            _1483 = _1484;
                            _1486++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1447 = _1483;
                    int _1450 = _1449 + 1;
                    _1446 = _1447;
                    _1449 = _1450;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1562 = _1400 * _1446;
        }
        else
        {
            _1562 = _1400;
        }
        float _1563 = dot(_577, _681);
        vec3 _1566 = normalize(_681 + _639);
        vec3 _1567 = cross(_577, _1566);
        float _1569 = clamp(dot(_681, _1566), 0.0, 1.0);
        float _1572 = clamp(dot(_577, _1566), 0.0, 1.0) * _683;
        float _1576 = _683 / (dot(_1567, _1567) + (_1572 * _1572));
        float _1639;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1639 = 1.0;
                break;
            }
            vec2 _1616 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1618 = abs(_1616 - vec2(0.5));
            _1639 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1616, 0.0).x, clamp((0.5 - max(_1618.x, _1618.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1643 = _1153 + ((((sunColor * clamp(_1563, 0.0, 1.0)) * (_668 + (_676 * min((_1576 * _1576) / (max(_1569 * _1569, 0.100000001490116119384765625) * ((_683 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _668) * (surfaceGlow.w * clamp(-_1563, 0.0, 1.0)))) * (_1562 * _1639));
    }
    else
    {
        _1643 = _1153;
    }
    vec3 _1645;
    _1645 = _1643;
    vec3 _1646;
    int _1648 = 0;
    for (;;)
    {
        bool _1658;
        if (_1648 < 32)
        {
            _1658 = _1648 < lightCount;
        }
        else
        {
            _1658 = false;
        }
        if (_1658)
        {
            vec3 _1663 = lightPlace[_1648].xyz - pass_TEXCOORD0;
            float _1664 = dot(_1663, _1663);
            float _1667 = lightPlace[_1648].w * lightPlace[_1648].w;
            if (_1664 < _1667)
            {
                int _1679 = int(lightColor[_1648].w) & 3;
                vec3 _1692;
                if (_1679 >= 2)
                {
                    _1692 = _1663 + (lightSide[_1648].xyz * clamp((-dot(_1663, lightSide[_1648].xyz)) / max(dot(lightSide[_1648].xyz, lightSide[_1648].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1692 = _1663;
                }
                float _1693 = dot(_1692, _1692);
                vec3 _1696 = _1692 * inversesqrt(max(_1693, 9.9999999747524270787835121154785e-07));
                float _1697 = _1664 / _1667;
                float _1700 = clamp(1.0 - (_1697 * _1697), 0.0, 1.0);
                float _1706 = (_1700 * _1700) / max(_1693, max(lightAim[_1648].w * lightAim[_1648].w, 0.00999999977648258209228515625));
                float _1730;
                if (_1679 == 1)
                {
                    float _1718 = clamp((dot(-_1696, lightAim[_1648].xyz) - lightSide[_1648].x) * lightSide[_1648].y, 0.0, 1.0);
                    _1730 = _1706 * (_1718 * _1718);
                }
                else
                {
                    float _1729;
                    if (_1679 == 2)
                    {
                        _1729 = _1706 * clamp(-dot(_1696, lightAim[_1648].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1729 = _1706;
                    }
                    _1730 = _1729;
                }
                bvec3 _1739 = bvec3((int(lightColor[_1648].w) & 64) != 0);
                vec3 _1744 = normalize(_1696 + _639);
                vec3 _1745 = cross(_577, _1744);
                float _1747 = clamp(dot(_1696, _1744), 0.0, 1.0);
                float _1750 = clamp(dot(_577, _1744), 0.0, 1.0) * _683;
                float _1754 = _683 / (dot(_1745, _1745) + (_1750 * _1750));
                vec3 _1766 = (min(lightColor[_1648].xyz * _1730, vec3(1000.0)) * clamp(dot(_577, _1696), 0.0, 1.0)) * (vec3(_1739.x ? vec3(0.0).x : _668.x, _1739.y ? vec3(0.0).y : _668.y, _1739.z ? vec3(0.0).z : _668.z) + (_676 * min((_1754 * _1754) / (max(_1747 * _1747, 0.100000001490116119384765625) * ((_683 * 4.0) + 2.0)), 64.0)));
                bool _1772;
                if (lightColor[_1648].w >= 128.0)
                {
                    _1772 = any(greaterThan(_1766, vec3(0.0)));
                }
                else
                {
                    _1772 = false;
                }
                vec3 _1901;
                if (_1772)
                {
                    float _1776 = max(length(_1663), 0.001000000047497451305389404296875);
                    vec3 _1778 = _1663 / vec3(_1776);
                    float _1783 = max(max(lightAim[_1648].w, 0.0199999995529651641845703125) / _1776, 0.00200000009499490261077880859375);
                    float _1785;
                    _1785 = 1.0;
                    float _1786;
                    int _1788 = 0;
                    for (;;)
                    {
                        bool _1798;
                        if (_1788 < 16)
                        {
                            _1798 = _1788 < capsuleCount;
                        }
                        else
                        {
                            _1798 = false;
                        }
                        if (_1798)
                        {
                            vec3 _1803 = capsuleBodies[_1788].xyz - pass_TEXCOORD0;
                            vec3 _1807 = _1803 - (_1778 * clamp(dot(_1803, _1778), 0.0, _1776));
                            if (dot(_1807, _1807) > (capsuleParts[_1788].z * capsuleParts[_1788].z))
                            {
                                _1786 = _1785;
                                int _1789 = _1788 + 1;
                                _1785 = _1786;
                                _1788 = _1789;
                                continue;
                            }
                            int _1817 = int(capsuleParts[_1788].x);
                            int _1820 = int(capsuleParts[_1788].y);
                            float _1822;
                            _1822 = _1785;
                            float _1823;
                            int _1825 = _1817;
                            for (;;)
                            {
                                bool _1834;
                                if (_1825 < (_1817 + _1820))
                                {
                                    _1834 = _1825 < 96;
                                }
                                else
                                {
                                    _1834 = false;
                                }
                                if (_1834)
                                {
                                    float _1899;
                                    do
                                    {
                                        vec3 _1842 = capsuleFrom[_1825].xyz - pass_TEXCOORD0;
                                        vec3 _1846 = capsuleTo[_1825].xyz - capsuleFrom[_1825].xyz;
                                        float _1848 = max(dot(_1846, _1846), 9.9999999392252902907785028219223e-09);
                                        float _1849 = dot(_1778, _1846);
                                        float _1851 = dot(_1846, _1842);
                                        float _1853 = _1848 - (_1849 * _1849);
                                        vec3 _1858 = _1842 + (_1846 * clamp((-_1851) / _1848, 0.0, 1.0));
                                        if (dot(_1858, _1858) < ((2.25 * capsuleFrom[_1825].w) * capsuleFrom[_1825].w))
                                        {
                                            _1899 = 1.0;
                                            break;
                                        }
                                        float _1874;
                                        if (_1853 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1874 = clamp(((dot(_1778, _1842) * _1848) - (_1849 * _1851)) / _1853, 0.0, _1776);
                                        }
                                        else
                                        {
                                            _1874 = 0.0;
                                        }
                                        vec3 _1880 = _1842 + (_1846 * clamp(((_1849 * _1874) - _1851) / _1848, 0.0, 1.0));
                                        float _1882 = clamp(dot(_1778, _1880), 0.0, _1776);
                                        float _1883 = max(_1882, capsuleFrom[_1825].w);
                                        float _1887 = length(_1880 - (_1778 * _1882)) / _1883;
                                        float _1888 = capsuleFrom[_1825].w / _1883;
                                        _1899 = 1.0 - clamp((min(_1887 + _1888, _1783) - max(_1887 - _1888, -_1783)) / (2.0 * _1783), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1823 = _1822 * _1899;
                                    _1822 = _1823;
                                    _1825++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1786 = _1822;
                            int _1789 = _1788 + 1;
                            _1785 = _1786;
                            _1788 = _1789;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1901 = _1766 * _1785;
                }
                else
                {
                    _1901 = _1766;
                }
                _1646 = _1645 + _1901;
            }
            else
            {
                _1646 = _1645;
            }
            _1645 = _1646;
            _1648++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1921;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1914 = texture(texture5, pass_TEXCOORD1).xyz;
        _1921 = surfaceGlow.xyz * (_1914 * ((_1914 * ((_1914 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1921 = surfaceGlow.xyz;
    }
    vec3 _1925 = (_1645 + _1921) * exposure;
    vec3 _1998;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1998 = _1925;
            break;
        }
        vec3 _1933 = pass_TEXCOORD0 - viewPos;
        float _1935 = max(length(_1933), 0.001000000047497451305389404296875);
        float _1937 = dot(_1933, sunDirection) / _1935;
        float _1940 = airAhead * airAhead;
        float _1946 = inversesqrt(max((1.0 + _1940) - ((2.0 * airAhead) * _1937), 9.9999997473787516355514526367188e-05));
        float _1975 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1978 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1979 = _1978 - _1975;
        float _1993;
        if (abs(_1979) > 0.001000000047497451305389404296875)
        {
            _1993 = (exp(-_1975) - exp(-_1978)) / _1979;
        }
        else
        {
            _1993 = exp(-_1975);
        }
        _1998 = mix(((airEven * (1.0 + (_1937 * _1937))) + (airForward * ((((1.0 - _1940) * _1946) * _1946) * _1946))) + airAround, _1925, exp((-airHides) * (_1935 * _1993)));
        break;
    } while(false);
    vec3 _2036;
    if (isUnbounded != 0)
    {
        _2036 = _1998;
    }
    else
    {
        vec3 _2035;
        do
        {
            float _2011 = max(_1998.x, max(_1998.y, _1998.z));
            if (_2011 < 0.7599999904632568359375)
            {
                _2035 = _1998;
                break;
            }
            float _2017 = 1.0 - (0.0576000027358531951904296875 / (_2011 + (-0.519999980926513671875)));
            _2035 = mix(mix(vec3(_2017), (_1998 * _2017) / vec3(_2011), vec3(1.0 / ((0.1500000059604644775390625 * (_2011 - _2017)) + 1.0))), mix(_1998, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1998, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1998)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2036 = _2035;
    }
    vec3 _2108;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2108 = _2036;
            break;
        }
        vec3 _2044 = pass_TEXCOORD0 - viewPos;
        float _2049 = sqrt(dot(_2044, _2044) * dot(sunDirection.xz, sunDirection.xz));
        float _2058;
        if (_2049 > 9.9999997473787516355514526367188e-05)
        {
            _2058 = clamp(dot(_2044.xz, sunDirection.xz) / _2049, 0.0, 1.0);
        }
        else
        {
            _2058 = 0.0;
        }
        float _2085 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2088 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2089 = _2088 - _2085;
        float _2103;
        if (abs(_2089) > 0.001000000047497451305389404296875)
        {
            _2103 = (exp(-_2085) - exp(-_2088)) / _2089;
        }
        else
        {
            _2103 = exp(-_2085);
        }
        _2108 = mix(mix(fogColor, fogSunColor, vec3(_2058)) + (fogGlow * pow(clamp(dot(normalize(_2044), sunDirection), 0.0, 1.0), 12.0)), _2036, vec3(exp(((-fogThickness) * length(_2044)) * _2103)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2108, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
