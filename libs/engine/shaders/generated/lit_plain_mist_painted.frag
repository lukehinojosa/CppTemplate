// Made from lit_plain_mist_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. a5e4c0a0745c7c92
uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
uniform vec4 paintLayers[5];
uniform vec4 paintLook;
uniform vec4 paintSand[2];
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
uniform sampler2D texture2;
uniform sampler2D texture3;
uniform sampler2D texture4;
uniform sampler2D texture5;
uniform sampler2D bakedMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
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
    vec3 _303 = normalize(pass_TEXCOORD3);
    vec3 _304 = dFdx(pass_TEXCOORD0);
    vec3 _305 = dFdy(pass_TEXCOORD0);
    vec3 _306 = cross(_304, _305);
    vec3 _313;
    if (dot(_306, _303) < 0.0)
    {
        _313 = -_306;
    }
    else
    {
        _313 = _306;
    }
    vec2 _318 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _319 = _304.xz;
    vec2 _320 = _319 * paintLook.x;
    vec2 _321 = _305.xz;
    vec2 _322 = _321 * paintLook.x;
    float _323 = _303.x;
    float _325 = _303.z;
    bool _327 = abs(_323) > abs(_325);
    vec2 _333;
    if (_327)
    {
        _333 = pass_TEXCOORD0.zy;
    }
    else
    {
        _333 = pass_TEXCOORD0.xy;
    }
    vec2 _334 = _333 * paintLook.x;
    vec2 _340;
    if (_327)
    {
        _340 = _304.zy;
    }
    else
    {
        _340 = _304.xy;
    }
    vec2 _341 = _340 * paintLook.x;
    vec2 _347;
    if (_327)
    {
        _347 = _305.zy;
    }
    else
    {
        _347 = _305.xy;
    }
    vec2 _348 = _347 * paintLook.x;
    float _349 = _303.y;
    float _350 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _349);
    float _351 = 1.0 - _350;
    float _352 = _318.x;
    float _354 = _318.y;
    vec2 _361 = vec2((_352 * 0.800000011920928955078125) - (_354 * 0.60000002384185791015625), (_352 * 0.60000002384185791015625) + (_354 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _362 = _320.x;
    float _364 = _320.y;
    vec2 _371 = vec2((_362 * 0.800000011920928955078125) - (_364 * 0.60000002384185791015625), (_362 * 0.60000002384185791015625) + (_364 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _372 = _322.x;
    float _374 = _322.y;
    vec2 _381 = vec2((_372 * 0.800000011920928955078125) - (_374 * 0.60000002384185791015625), (_372 * 0.60000002384185791015625) + (_374 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _293[5];
    _293[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _293[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _293[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _293[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _293[0] = clamp((((1.0 - _293[1]) - _293[2]) - _293[3]) - _293[4], 0.0, 1.0);
    float _411;
    float _414;
    _411 = paintLayers[3].w;
    _414 = 0.0;
    vec4 _294[5];
    vec3 _295[5];
    vec3 _296[5];
    float _412;
    float _415;
    for (int _416 = 0; _416 < 5; _411 = _412, _414 = _415, _416++)
    {
        _294[_416] = vec4(0.0);
        _295[_416] = vec3(0.0);
        _296[_416] = vec3(1.0);
        if (_293[_416] > 0.0040000001899898052215576171875)
        {
            vec4 _468;
            if (_351 < 1.0)
            {
                vec4 _467;
                do
                {
                    if (_416 == 0)
                    {
                        _467 = textureGrad(texture0, _318, _320, _322);
                        break;
                    }
                    if (_416 == 1)
                    {
                        _467 = textureGrad(texture1, _318, _320, _322);
                        break;
                    }
                    if (_416 == 2)
                    {
                        _467 = textureGrad(texture2, _318, _320, _322);
                        break;
                    }
                    if (_416 == 3)
                    {
                        _467 = textureGrad(texture3, _318, _320, _322);
                        break;
                    }
                    _467 = textureGrad(texture4, _318, _320, _322);
                    break;
                } while(false);
                _468 = _467;
            }
            else
            {
                _468 = vec4(0.0);
            }
            vec4 _508;
            if (_351 > 0.0)
            {
                vec4 _507;
                do
                {
                    if (_416 == 0)
                    {
                        _507 = textureGrad(texture0, _334, _341, _348);
                        break;
                    }
                    if (_416 == 1)
                    {
                        _507 = textureGrad(texture1, _334, _341, _348);
                        break;
                    }
                    if (_416 == 2)
                    {
                        _507 = textureGrad(texture2, _334, _341, _348);
                        break;
                    }
                    if (_416 == 3)
                    {
                        _507 = textureGrad(texture3, _334, _341, _348);
                        break;
                    }
                    _507 = textureGrad(texture4, _334, _341, _348);
                    break;
                } while(false);
                _508 = _507;
            }
            else
            {
                _508 = vec4(0.0);
            }
            _294[_416] = mix(_468, _508, vec4(_351));
            vec4 _545;
            do
            {
                if (_416 == 0)
                {
                    _545 = textureGrad(texture0, _361, _371, _381);
                    break;
                }
                if (_416 == 1)
                {
                    _545 = textureGrad(texture1, _361, _371, _381);
                    break;
                }
                if (_416 == 2)
                {
                    _545 = textureGrad(texture2, _361, _371, _381);
                    break;
                }
                if (_416 == 3)
                {
                    _545 = textureGrad(texture3, _361, _371, _381);
                    break;
                }
                _545 = textureGrad(texture4, _361, _371, _381);
                break;
            } while(false);
            _294[_416].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _545.z));
            vec2 _556 = ((_468.xy * 2.0) - vec2(1.0)) * (_350 * 2.0);
            vec2 _561 = ((_508.xy * 2.0) - vec2(1.0)) * (_351 * 2.0);
            vec3 _574;
            if (_327)
            {
                _574 = vec3(0.0, _561.yx);
            }
            else
            {
                _574 = vec3(_561, 0.0);
            }
            _295[_416] = vec3(_556.x, 0.0, _556.y) + _574;
            float _1309;
            if (_416 == 3)
            {
                float _579 = length(_304);
                float _580 = length(_305);
                float _584 = max(min(_579, _580), max(_579, _580) * 0.300000011920928955078125);
                vec2 _588 = pass_TEXCOORD0.xz - paintSand[0].xy;
                vec3 _612;
                if (paintSand[1].x > 0.0)
                {
                    vec2 _596 = abs(_588 - paintSand[0].zw);
                    _612 = textureLod(texture5, _588 * paintSand[1].x, 0.0).xyz * (1.0 - smoothstep(0.85000002384185791015625, 1.0, max(_596.x, _596.y) / paintSand[1].y));
                }
                else
                {
                    _612 = vec3(0.0);
                }
                float _614 = smoothstep(0.0500000007450580596923828125, 0.60000002384185791015625, _612.x);
                float _616 = (1.0 - _614) * _350;
                vec2 _1021;
                float _1022;
                if (_616 > 0.0)
                {
                    vec3 _1013;
                    do
                    {
                        vec2 _625 = pass_TEXCOORD0.xz * 1.0499999523162841796875;
                        vec2 _626 = floor(_625);
                        ivec2 _627 = ivec2(_626);
                        vec2 _628 = _625 - _626;
                        vec2 _632 = (_628 * _628) * (vec2(3.0) - (_628 * 2.0));
                        uint _643 = ((uint(_627.x) * 73856093u) ^ (uint(_627.y) * 19349663u)) ^ 250478373u;
                        uint _646 = (_643 ^ (_643 >> 15u)) * 2246822519u;
                        uint _649 = (_646 ^ (_646 >> 13u)) * 3266489917u;
                        float _654 = float((_649 ^ (_649 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _655 = _627 + ivec2(1, 0);
                        uint _663 = ((uint(_655.x) * 73856093u) ^ (uint(_655.y) * 19349663u)) ^ 250478373u;
                        uint _666 = (_663 ^ (_663 >> 15u)) * 2246822519u;
                        uint _669 = (_666 ^ (_666 >> 13u)) * 3266489917u;
                        float _674 = float((_669 ^ (_669 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _675 = _627 + ivec2(0, 1);
                        uint _683 = ((uint(_675.x) * 73856093u) ^ (uint(_675.y) * 19349663u)) ^ 250478373u;
                        uint _686 = (_683 ^ (_683 >> 15u)) * 2246822519u;
                        uint _689 = (_686 ^ (_686 >> 13u)) * 3266489917u;
                        float _694 = float((_689 ^ (_689 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _697 = _627 + ivec2(1);
                        uint _705 = ((uint(_697.x) * 73856093u) ^ (uint(_697.y) * 19349663u)) ^ 250478373u;
                        uint _708 = (_705 ^ (_705 >> 15u)) * 2246822519u;
                        uint _711 = (_708 ^ (_708 >> 13u)) * 3266489917u;
                        float _717 = ((_654 - _674) - _694) + (float((_711 ^ (_711 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _718 = _674 - _654;
                        float _719 = _694 - _654;
                        float _726 = _632.x;
                        float _729 = _632.y;
                        float _736 = ((((_654 + (_718 * _726)) + (_719 * _729)) + ((_717 * _726) * _729)) * 2.0) - 1.0;
                        vec2 _740 = pass_TEXCOORD0.xz * 3.099999904632568359375;
                        vec2 _741 = floor(_740);
                        ivec2 _742 = ivec2(_741);
                        vec2 _743 = _740 - _741;
                        vec2 _747 = (_743 * _743) * (vec2(3.0) - (_743 * 2.0));
                        uint _758 = ((uint(_742.x) * 73856093u) ^ (uint(_742.y) * 19349663u)) ^ 417463955u;
                        uint _761 = (_758 ^ (_758 >> 15u)) * 2246822519u;
                        uint _764 = (_761 ^ (_761 >> 13u)) * 3266489917u;
                        float _769 = float((_764 ^ (_764 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _770 = _742 + ivec2(1, 0);
                        uint _778 = ((uint(_770.x) * 73856093u) ^ (uint(_770.y) * 19349663u)) ^ 417463955u;
                        uint _781 = (_778 ^ (_778 >> 15u)) * 2246822519u;
                        uint _784 = (_781 ^ (_781 >> 13u)) * 3266489917u;
                        float _789 = float((_784 ^ (_784 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _790 = _742 + ivec2(0, 1);
                        uint _798 = ((uint(_790.x) * 73856093u) ^ (uint(_790.y) * 19349663u)) ^ 417463955u;
                        uint _801 = (_798 ^ (_798 >> 15u)) * 2246822519u;
                        uint _804 = (_801 ^ (_801 >> 13u)) * 3266489917u;
                        float _809 = float((_804 ^ (_804 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _812 = _742 + ivec2(1);
                        uint _820 = ((uint(_812.x) * 73856093u) ^ (uint(_812.y) * 19349663u)) ^ 417463955u;
                        uint _823 = (_820 ^ (_820 >> 15u)) * 2246822519u;
                        uint _826 = (_823 ^ (_823 >> 13u)) * 3266489917u;
                        float _832 = ((_769 - _789) - _809) + (float((_826 ^ (_826 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _833 = _789 - _769;
                        float _834 = _809 - _769;
                        float _841 = _747.x;
                        float _844 = _747.y;
                        float _851 = ((((_769 + (_833 * _841)) + (_834 * _844)) + ((_832 * _841) * _844)) * 2.0) - 1.0;
                        vec2 _867 = ((paintSand[1].zw * vec2(10.5263156890869140625)) + (vec3((((_628 * 6.0) * (vec2(1.0) - _628)) * (vec2(_718, _719) + (_632.yx * _717))) * 2.0, _736).xy * 1.5750000476837158203125)) + (vec3((((_743 * 6.0) * (vec2(1.0) - _743)) * (vec2(_833, _834) + (_747.yx * _832))) * 2.0, _851).xy * 0.99199998378753662109375);
                        float _872 = abs(dot(_867, _319)) + abs(dot(_867, _321));
                        float _874 = 1.0 - smoothstep(0.25, 0.699999988079071044921875, _872);
                        if (_874 <= 0.0)
                        {
                            _1013 = vec3(0.0, 0.0, 0.4000000059604644775390625);
                            break;
                        }
                        vec2 _878 = pass_TEXCOORD0.xz * 0.800000011920928955078125;
                        vec2 _879 = floor(_878);
                        ivec2 _880 = ivec2(_879);
                        vec2 _881 = _878 - _879;
                        vec2 _885 = (_881 * _881) * (vec2(3.0) - (_881 * 2.0));
                        uint _893 = ((uint(_880.x) * 73856093u) ^ (uint(_880.y) * 19349663u)) ^ 584449537u;
                        uint _896 = (_893 ^ (_893 >> 15u)) * 2246822519u;
                        uint _899 = (_896 ^ (_896 >> 13u)) * 3266489917u;
                        float _904 = float((_899 ^ (_899 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _905 = _880 + ivec2(1, 0);
                        uint _913 = ((uint(_905.x) * 73856093u) ^ (uint(_905.y) * 19349663u)) ^ 584449537u;
                        uint _916 = (_913 ^ (_913 >> 15u)) * 2246822519u;
                        uint _919 = (_916 ^ (_916 >> 13u)) * 3266489917u;
                        float _924 = float((_919 ^ (_919 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _925 = _880 + ivec2(0, 1);
                        uint _933 = ((uint(_925.x) * 73856093u) ^ (uint(_925.y) * 19349663u)) ^ 584449537u;
                        uint _936 = (_933 ^ (_933 >> 15u)) * 2246822519u;
                        uint _939 = (_936 ^ (_936 >> 13u)) * 3266489917u;
                        float _944 = float((_939 ^ (_939 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _947 = _880 + ivec2(1);
                        uint _955 = ((uint(_947.x) * 73856093u) ^ (uint(_947.y) * 19349663u)) ^ 584449537u;
                        uint _958 = (_955 ^ (_955 >> 15u)) * 2246822519u;
                        uint _961 = (_958 ^ (_958 >> 13u)) * 3266489917u;
                        float _969 = _885.x;
                        float _973 = _885.y;
                        float _985 = 0.4000000059604644775390625 + (0.60000002384185791015625 * clamp(((((((_904 + ((_924 - _904) * _969)) + ((_944 - _904) * _973)) + (((((_904 - _924) - _944) + (float((_961 ^ (_961 >> 16u)) >> 8u) * 5.9604644775390625e-08)) * _969) * _973)) * 2.0) - 1.0) * 0.89999997615814208984375) + 0.550000011920928955078125, 0.0, 1.0));
                        float _986 = fract(((dot(pass_TEXCOORD0.xz, paintSand[1].zw) * 10.5263156890869140625) + (_736 * 1.5)) + (_851 * 0.319999992847442626953125));
                        float _988 = clamp(_986 * 1.470588207244873046875, 0.0, 1.0);
                        float _993 = max(0.0500000007450580596923828125, _872 * 0.5);
                        float _996 = smoothstep(0.680000007152557373046875 - _993, 0.680000007152557373046875 + _993, _986);
                        float _998 = 1.0 - clamp((_986 - 0.680000007152557373046875) * 3.125, 0.0, 1.0);
                        vec2 _1007 = _867 * (((mix(_988 * 2.94117641448974609375, _998 * (-6.25), _996) * 0.0089999996125698089599609375) * _985) * _874);
                        _1013 = vec3(_1007, mix(0.4000000059604644775390625, mix(_988 * _988, _998 * _998, _996), _985 * _874));
                        break;
                    } while(false);
                    vec3 _1014 = _1013 * _616;
                    _1021 = _1014.xy;
                    _1022 = 1.0 + ((_1014.z - (0.4000000059604644775390625 * _616)) * 0.119999997317790985107421875);
                }
                else
                {
                    _1021 = vec2(0.0);
                    _1022 = 1.0;
                }
                float _1026 = (_614 * mix(0.25, 1.0, _612.y)) * _349;
                float _1029 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _584 * 33.33333587646484375);
                vec3 _1150;
                if (_1029 > 0.0)
                {
                    vec2 _1034 = pass_TEXCOORD0.xz * vec2(33.33333587646484375);
                    vec2 _1035 = floor(_1034);
                    ivec2 _1036 = ivec2(_1035);
                    vec2 _1037 = _1034 - _1035;
                    vec2 _1041 = (_1037 * _1037) * (vec2(3.0) - (_1037 * 2.0));
                    uint _1052 = ((uint(_1036.x) * 73856093u) ^ (uint(_1036.y) * 19349663u)) ^ 918420701u;
                    uint _1055 = (_1052 ^ (_1052 >> 15u)) * 2246822519u;
                    uint _1058 = (_1055 ^ (_1055 >> 13u)) * 3266489917u;
                    float _1063 = float((_1058 ^ (_1058 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1064 = _1036 + ivec2(1, 0);
                    uint _1072 = ((uint(_1064.x) * 73856093u) ^ (uint(_1064.y) * 19349663u)) ^ 918420701u;
                    uint _1075 = (_1072 ^ (_1072 >> 15u)) * 2246822519u;
                    uint _1078 = (_1075 ^ (_1075 >> 13u)) * 3266489917u;
                    float _1083 = float((_1078 ^ (_1078 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1084 = _1036 + ivec2(0, 1);
                    uint _1092 = ((uint(_1084.x) * 73856093u) ^ (uint(_1084.y) * 19349663u)) ^ 918420701u;
                    uint _1095 = (_1092 ^ (_1092 >> 15u)) * 2246822519u;
                    uint _1098 = (_1095 ^ (_1095 >> 13u)) * 3266489917u;
                    float _1103 = float((_1098 ^ (_1098 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1106 = _1036 + ivec2(1);
                    uint _1114 = ((uint(_1106.x) * 73856093u) ^ (uint(_1106.y) * 19349663u)) ^ 918420701u;
                    uint _1117 = (_1114 ^ (_1114 >> 15u)) * 2246822519u;
                    uint _1120 = (_1117 ^ (_1117 >> 13u)) * 3266489917u;
                    float _1126 = ((_1063 - _1083) - _1103) + (float((_1120 ^ (_1120 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1127 = _1083 - _1063;
                    float _1128 = _1103 - _1063;
                    float _1135 = _1041.x;
                    float _1138 = _1041.y;
                    _1150 = vec3((((_1037 * 6.0) * (vec2(1.0) - _1037)) * (vec2(_1127, _1128) + (_1041.yx * _1126))) * 2.0, ((((_1063 + (_1127 * _1135)) + (_1128 * _1138)) + ((_1126 * _1135) * _1138)) * 2.0) - 1.0) * _1029;
                }
                else
                {
                    _1150 = vec3(0.0);
                }
                float _1157 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _584 * 249.9999847412109375);
                vec3 _1278;
                if (_1157 > 0.0)
                {
                    vec2 _1162 = pass_TEXCOORD0.xz * vec2(249.9999847412109375);
                    vec2 _1163 = floor(_1162);
                    ivec2 _1164 = ivec2(_1163);
                    vec2 _1165 = _1162 - _1163;
                    vec2 _1169 = (_1165 * _1165) * (vec2(3.0) - (_1165 * 2.0));
                    uint _1180 = ((uint(_1164.x) * 73856093u) ^ (uint(_1164.y) * 19349663u)) ^ 1419377447u;
                    uint _1183 = (_1180 ^ (_1180 >> 15u)) * 2246822519u;
                    uint _1186 = (_1183 ^ (_1183 >> 13u)) * 3266489917u;
                    float _1191 = float((_1186 ^ (_1186 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1192 = _1164 + ivec2(1, 0);
                    uint _1200 = ((uint(_1192.x) * 73856093u) ^ (uint(_1192.y) * 19349663u)) ^ 1419377447u;
                    uint _1203 = (_1200 ^ (_1200 >> 15u)) * 2246822519u;
                    uint _1206 = (_1203 ^ (_1203 >> 13u)) * 3266489917u;
                    float _1211 = float((_1206 ^ (_1206 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1212 = _1164 + ivec2(0, 1);
                    uint _1220 = ((uint(_1212.x) * 73856093u) ^ (uint(_1212.y) * 19349663u)) ^ 1419377447u;
                    uint _1223 = (_1220 ^ (_1220 >> 15u)) * 2246822519u;
                    uint _1226 = (_1223 ^ (_1223 >> 13u)) * 3266489917u;
                    float _1231 = float((_1226 ^ (_1226 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1234 = _1164 + ivec2(1);
                    uint _1242 = ((uint(_1234.x) * 73856093u) ^ (uint(_1234.y) * 19349663u)) ^ 1419377447u;
                    uint _1245 = (_1242 ^ (_1242 >> 15u)) * 2246822519u;
                    uint _1248 = (_1245 ^ (_1245 >> 13u)) * 3266489917u;
                    float _1254 = ((_1191 - _1211) - _1231) + (float((_1248 ^ (_1248 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1255 = _1211 - _1191;
                    float _1256 = _1231 - _1191;
                    float _1263 = _1169.x;
                    float _1266 = _1169.y;
                    _1278 = vec3((((_1165 * 6.0) * (vec2(1.0) - _1165)) * (vec2(_1255, _1256) + (_1169.yx * _1254))) * 2.0, ((((_1191 + (_1255 * _1263)) + (_1256 * _1266)) + ((_1254 * _1263) * _1266)) * 2.0) - 1.0) * _1157;
                }
                else
                {
                    _1278 = vec3(0.0);
                }
                vec2 _1281 = (_1021 + (_1150.xy * mix(0.02999999932944774627685546875, 0.119999997317790985107421875, _1026))) + (_1278.xy * 0.100000001490116119384765625);
                float _1292 = smoothstep(0.0500000007450580596923828125, 0.75, _612.y + ((_1150.z * 0.1500000059604644775390625) * _612.y));
                _296[_416] = (mix(vec3(1.0), vec3(0.4699999988079071044921875, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(_1292)) * (_1022 + ((_1278.z * 0.0500000007450580596923828125) + (_1150.z * mix(0.014999999664723873138427734375, 0.0500000007450580596923828125, _1026))))) * mix(1.0, 0.87999999523162841796875, _612.z);
                _295[_416] += (vec3(_1281.x, 0.0, _1281.y) * (1.0 - (0.800000011920928955078125 * _612.z)));
                _1309 = mix(mix(paintLayers[3].w, 0.62000000476837158203125, _1292), 0.119999997317790985107421875, _612.z);
            }
            else
            {
                _1309 = _411;
            }
            _412 = _1309;
            _415 = max(_414, _294[_416].w + (_293[_416] * 1.60000002384185791015625));
        }
        else
        {
            _412 = _411;
            _415 = _414;
        }
    }
    vec2 _1317;
    vec3 _1320;
    vec3 _1322;
    float _1324;
    _1317 = vec2(0.0);
    _1320 = vec3(0.0);
    _1322 = vec3(0.0);
    _1324 = 0.0;
    vec2 _1318;
    vec3 _1321;
    vec3 _1323;
    float _1325;
    for (int _1326 = 0; _1326 < 5; _1317 = _1318, _1320 = _1321, _1322 = _1323, _1324 = _1325, _1326++)
    {
        float _1345;
        if (_293[_1326] > 0.0040000001899898052215576171875)
        {
            _1345 = max(((_294[_1326].w + (_293[_1326] * 1.60000002384185791015625)) - _414) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _1345 = 0.0;
        }
        _1321 = _1320 + ((paintLayers[_1326].xyz * _296[_1326]) * ((_294[_1326].z * 2.0) * _1345));
        _1323 = _1322 + (_295[_1326] * _1345);
        float _1366;
        if (_1326 == 3)
        {
            _1366 = _411;
        }
        else
        {
            _1366 = paintLayers[_1326].w;
        }
        _1318 = _1317 + (vec2(_1366, _294[_1326].w) * _1345);
        _1325 = _1324 + _1345;
    }
    float _1371 = max(_1324, 9.9999997473787516355514526367188e-05);
    float _1374 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _1375 = vec3(_1371);
    float _1377 = 1.0 - _1374;
    vec3 _1380 = normalize(_303 - ((_1322 / _1375) * _1377));
    float _1383 = mix(_1317.x / _1371, 1.0, _1374);
    float _1389 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _1317.y / _1371)), 1.0, _1374);
    float _1398;
    if (_293[0] > 0.0040000001899898052215576171875)
    {
        _1398 = 0.5 + _294[0].z;
    }
    else
    {
        _1398 = 1.0;
    }
    vec3 _1400;
    _1400 = vec3(0.0);
    for (int _1403 = 0; _1403 < 5; )
    {
        _1400 += (max((pow(max(paintLayers[_1403].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _293[_1403]);
        _1403++;
        continue;
    }
    vec3 _1428 = clamp((pass_TEXCOORD2.xyz - (_1400 * _1377)) / vec3(max(_1374, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _1436 = mix(_1320 / _1375, (_1428 * ((_1428 * ((_1428 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _1398, vec3(_1374));
    vec3 _1442 = normalize(viewPos - pass_TEXCOORD0);
    float _1455;
    if ((surfaceMaps & 1) != 0)
    {
        _1455 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _1455 = surfaceNumbers.x;
    }
    vec3 _1503;
    float _1504;
    if (surfaceWetness > 0.0)
    {
        vec3 _1461 = pass_TEXCOORD0 * 9.0;
        float _1462 = _1461.x;
        float _1463 = _1461.z;
        float _1471 = _1461.y;
        float _1496 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_1462 + (2.099999904632568359375 * sin(_1463 * 0.699999988079071044921875))) + sin((_1463 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_1462 * 0.800000011920928955078125) + _1471)))) + (0.5 * sin(((_1462 + _1463) * 2.900000095367431640625) + (_1471 * 2.0)))) * 0.01200000010430812835693359375)));
        _1503 = _1436 * mix(1.0, 0.5, _1496 * (1.0 - _1455));
        _1504 = mix(_1383, min(_1383, 0.180000007152557373046875), _1496);
    }
    else
    {
        _1503 = _1436;
        _1504 = _1383;
    }
    float _1505 = clamp(_1504, 0.07999999821186065673828125, 1.0);
    vec3 _1506 = dFdx(_1380);
    vec3 _1507 = dFdy(_1380);
    float _1512 = _1505 * _1505;
    float _1518 = sqrt(sqrt(clamp((_1512 * _1512) + min(0.25 * (dot(_1506, _1506) + dot(_1507, _1507)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1520 = _1503 * (1.0 - _1455);
    vec3 _1528 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1503, vec3(_1455)) * _1377;
    vec3 _1533 = normalize(sunDirection);
    float _1534 = _1518 * _1518;
    float _1535 = max(_1534, 0.02999999932944774627685546875);
    vec3 _1536 = _1380 * _1380;
    float _1542 = _1536.x;
    float _1549 = _1536.y;
    float _1557 = _1536.z;
    vec3 _1560 = (((ambientCube[int(_1380.x < 0.0)] * _1542) + (ambientCube[(_1380.y < 0.0) ? 3 : 2] * _1549)) + (ambientCube[(_1380.z < 0.0) ? 5 : 4] * _1557)).xyz;
    float _1605;
    vec3 _1606;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1569 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1574 = _303 * _303;
        vec3 _1599 = ((_1569 * _1569) * bakedRange) * clamp(_1560 / max((((ambientCube[int(_323 < 0.0)] * _1574.x) + (ambientCube[(_349 < 0.0) ? 3 : 2] * _1574.y)) + (ambientCube[(_325 < 0.0) ? 5 : 4] * _1574.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1605 = clamp(dot(_1599, vec3(0.333000004291534423828125)) / max(dot(_1560, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1606 = _1599;
    }
    else
    {
        _1605 = 1.0;
        _1606 = _1560;
    }
    vec3 _1615 = -_1380;
    vec3 _1636 = (((ambientCube[int(_1615.x < 0.0)] * _1542) + (ambientCube[(_1615.y < 0.0) ? 3 : 2] * _1549)) + (ambientCube[(_1615.z < 0.0) ? 5 : 4] * _1557)).xyz;
    vec3 _1643 = reflect(-_1442, _1380);
    vec4 _1645 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1518) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1646 = _1645.x;
    vec2 _1656 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1646 * _1646, exp2((-9.27999973297119140625) * max(dot(_1380, _1442), 0.001000000047497451305389404296875))) * _1646) + _1645.y)) + _1645.zw;
    vec3 _1715;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1674 = _1643 * _1643;
            _1715 = (((ambientCube[int(_1643.x < 0.0)] * _1674.x) + (ambientCube[(_1643.y < 0.0) ? 3 : 2] * _1674.y)) + (ambientCube[(_1643.z < 0.0) ? 5 : 4] * _1674.z)).xyz;
            break;
        }
        float _1703 = _1643.y;
        _1715 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1703, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1534, 0.0199999995529651641845703125 + _1534, _1703)));
        break;
    } while(false);
    vec3 _1719 = ((((_1606 * (1.0 + (surfaceMoreSky + (_1374 * paintLook.z)))) + (_1636 * (_1374 * paintLook.w))) * _1520) + ((_1715 * _1605) * ((_1528 * _1656.x) + vec3(_1656.y * clamp(50.0 * _1528.y, 0.0, 1.0))))) * _1389;
    vec3 _1729;
    if (surfaceGlow.w > 0.0)
    {
        _1729 = _1719 + (((_1636 * surfaceGlow.w) * _1520) * _1389);
    }
    else
    {
        _1729 = _1719;
    }
    vec3 _2071;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1978;
        do
        {
            vec3 _1744 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1745 = dFdx(_1744);
            vec3 _1746 = dFdy(_1744);
            if (shadowsEnabled == 0)
            {
                _1978 = 0.0;
                break;
            }
            float _1752 = dot(_303, _1533);
            if (_1752 <= 0.0)
            {
                _1978 = 1.0;
                break;
            }
            float _1756 = _1744.z;
            if (_1756 > 1.0)
            {
                _1978 = 0.0;
                break;
            }
            float _1763 = 1.0 - (32.0 * shadowTexel);
            vec2 _1767 = _1744.xy - vec2(0.5);
            vec2 _1772 = abs((_1767 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1776 = max(_1772.x, _1772.y) * 2.0;
            bool _1783;
            if (_1776 >= _1763)
            {
                _1783 = shadowCount > 1;
            }
            else
            {
                _1783 = false;
            }
            int _1784 = int(_1783);
            bool _1785 = false;
            bool _1786 = true;
            float _1802;
            if (!_1783)
            {
                _1802 = _1776;
            }
            else
            {
                vec2 _1797 = abs((_1767 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1802 = max(_1797.x, _1797.y) * 2.0;
            }
            if (_1802 >= _1763)
            {
                _1978 = 0.0;
                break;
            }
            float _1810 = sqrt(1.0 - min(_1752 * _1752, 1.0)) / _1752;
            float _1811 = _1745.x;
            float _1812 = _1746.y;
            float _1814 = _1745.y;
            float _1815 = _1746.x;
            float _1818 = _1745.z;
            float _1820 = _1746.z;
            vec3 _1853 = vec3(_1745.xy * shadowAreas[_1784].x, _1818);
            vec3 _1858 = vec3(_1746.xy * shadowAreas[_1784].x, _1820);
            int _1861 = 0;
            int _1862 = 0;
            float _1868 = shadowTexel * 0.75;
            float _1869 = _1756 - ((shadowTexelDepth / shadowAreas[_1784].x) * (1.0 + (2.5 * min(max(_1810, min(((length(vec2((_1818 * _1812) - (_1814 * _1820), (_1811 * _1820) - (_1818 * _1815))) / max(abs((_1811 * _1812) - (_1814 * _1815)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_1810 * 1.5) + 1.0)), 5.0))));
            vec2 _1875 = abs(_1853.xy) + abs(_1858.xy);
            float _1879 = max(max(_1875.x, _1875.y), 1.0000000116860974230803549289703e-07);
            float _1882 = min(1.0, (10.0 * shadowTexel) / _1879);
            float _1883 = 0.560000002384185791015625 * _1882;
            vec3 _1884 = _1853 * _1883;
            float _1885 = 0.189999997615814208984375 * _1882;
            vec3 _1886 = _1853 * _1885;
            vec3 _1887 = _1858 * _1883;
            vec3 _1888 = _1858 * _1885;
            float _1890 = shadowTexel * (-0.75);
            vec3 _1892 = (_1886 + _1887) + vec3(_1890, _1890, 0.0);
            vec2 _1896 = vec2(float(_1784 - 2 * (_1784 / 2)), 0.0) + vec3(((_1767 * shadowAreas[_1784].x) + vec2(0.5)) + shadowAreas[_1784].yz, _1869).xy;
            vec3 _1909 = (_1884 - _1888) + vec3(_1868, _1890, 0.0);
            vec3 _1923 = (_1888 - _1884) + vec3(_1890, _1868, 0.0);
            vec3 _1937 = (vec3(_1868, _1868, 0.0) - _1886) - _1887;
            float _1950 = 2.5 * shadowTexel;
            float _1961 = clamp(((((((textureLod(shadowMap, vec3((_1896 + _1892.xy) * shadowSpace, _1869 + min(_1892.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1896 + _1909.xy) * shadowSpace, _1869 + min(_1909.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1896 + _1923.xy) * shadowSpace, _1869 + min(_1923.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1896 + _1937.xy) * shadowSpace, _1869 + min(_1937.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1950 / clamp(1.5 * _1879, shadowTexel * 0.3125, _1950), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1962 = 2;
            int _1963 = 1;
            float _1977;
            if ((_1783 ? 2 : 1) < shadowCount)
            {
                _1977 = 1.0 - _1961;
            }
            else
            {
                _1977 = (1.0 - _1961) * clamp((_1763 - _1802) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1978 = _1977;
            break;
        } while(false);
        float _1983 = max(min(0.20000000298023223876953125, _1533.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _1991 = dot(_1380, _1533);
        vec3 _1994 = normalize(_1533 + _1442);
        vec3 _1995 = cross(_1380, _1994);
        float _1997 = clamp(dot(_1533, _1994), 0.0, 1.0);
        float _2000 = clamp(dot(_1380, _1994), 0.0, 1.0) * _1535;
        float _2004 = _1535 / (dot(_1995, _1995) + (_2000 * _2000));
        float _2067;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2067 = 1.0;
                break;
            }
            vec2 _2044 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2046 = abs(_2044 - vec2(0.5));
            _2067 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2044, 0.0).x, clamp((0.5 - max(_2046.x, _2046.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2071 = _1729 + ((((sunColor * clamp(_1991, 0.0, 1.0)) * (_1520 + (_1528 * min((_2004 * _2004) / (max(_1997 * _1997, 0.100000001490116119384765625) * ((_1535 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1520) * (surfaceGlow.w * clamp(-_1991, 0.0, 1.0)))) * (((1.0 - _1978) * (smoothstep(0.0, _1983, dot(_303, _1533)) * smoothstep(0.0, _1983 * 0.5, dot(normalize(_313), _1533)))) * _2067));
    }
    else
    {
        _2071 = _1729;
    }
    vec3 _2073;
    _2073 = _2071;
    vec3 _2074;
    int _2076 = 0;
    for (;;)
    {
        bool _2086;
        if (_2076 < 32)
        {
            _2086 = _2076 < lightCount;
        }
        else
        {
            _2086 = false;
        }
        if (_2086)
        {
            vec3 _2091 = lightPlace[_2076].xyz - pass_TEXCOORD0;
            float _2092 = dot(_2091, _2091);
            float _2095 = lightPlace[_2076].w * lightPlace[_2076].w;
            if (_2092 < _2095)
            {
                int _2107 = int(lightColor[_2076].w) & 3;
                vec3 _2120;
                if (_2107 >= 2)
                {
                    _2120 = _2091 + (lightSide[_2076].xyz * clamp((-dot(_2091, lightSide[_2076].xyz)) / max(dot(lightSide[_2076].xyz, lightSide[_2076].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2120 = _2091;
                }
                float _2121 = dot(_2120, _2120);
                vec3 _2124 = _2120 * inversesqrt(max(_2121, 9.9999999747524270787835121154785e-07));
                float _2125 = _2092 / _2095;
                float _2128 = clamp(1.0 - (_2125 * _2125), 0.0, 1.0);
                float _2134 = (_2128 * _2128) / max(_2121, max(lightAim[_2076].w * lightAim[_2076].w, 0.00999999977648258209228515625));
                float _2158;
                if (_2107 == 1)
                {
                    float _2146 = clamp((dot(-_2124, lightAim[_2076].xyz) - lightSide[_2076].x) * lightSide[_2076].y, 0.0, 1.0);
                    _2158 = _2134 * (_2146 * _2146);
                }
                else
                {
                    float _2157;
                    if (_2107 == 2)
                    {
                        _2157 = _2134 * clamp(-dot(_2124, lightAim[_2076].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2157 = _2134;
                    }
                    _2158 = _2157;
                }
                bvec3 _2167 = bvec3((int(lightColor[_2076].w) & 64) != 0);
                vec3 _2172 = normalize(_2124 + _1442);
                vec3 _2173 = cross(_1380, _2172);
                float _2175 = clamp(dot(_2124, _2172), 0.0, 1.0);
                float _2178 = clamp(dot(_1380, _2172), 0.0, 1.0) * _1535;
                float _2182 = _1535 / (dot(_2173, _2173) + (_2178 * _2178));
                _2074 = _2073 + ((min(lightColor[_2076].xyz * _2158, vec3(1000.0)) * clamp(dot(_1380, _2124), 0.0, 1.0)) * (vec3(_2167.x ? vec3(0.0).x : _1520.x, _2167.y ? vec3(0.0).y : _1520.y, _2167.z ? vec3(0.0).z : _1520.z) + (_1528 * min((_2182 * _2182) / (max(_2175 * _2175, 0.100000001490116119384765625) * ((_1535 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _2074 = _2073;
            }
            _2073 = _2074;
            _2076++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2214;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2207 = texture(texture5, pass_TEXCOORD1).xyz;
        _2214 = surfaceGlow.xyz * (_2207 * ((_2207 * ((_2207 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2214 = surfaceGlow.xyz;
    }
    vec3 _2218 = (_2073 + _2214) * exposure;
    vec3 _2291;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2291 = _2218;
            break;
        }
        vec3 _2226 = pass_TEXCOORD0 - viewPos;
        float _2228 = max(length(_2226), 0.001000000047497451305389404296875);
        float _2230 = dot(_2226, sunDirection) / _2228;
        float _2233 = airAhead * airAhead;
        float _2239 = inversesqrt(max((1.0 + _2233) - ((2.0 * airAhead) * _2230), 9.9999997473787516355514526367188e-05));
        float _2268 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2271 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2272 = _2271 - _2268;
        float _2286;
        if (abs(_2272) > 0.001000000047497451305389404296875)
        {
            _2286 = (exp(-_2268) - exp(-_2271)) / _2272;
        }
        else
        {
            _2286 = exp(-_2268);
        }
        _2291 = mix(((airEven * (1.0 + (_2230 * _2230))) + (airForward * ((((1.0 - _2233) * _2239) * _2239) * _2239))) + airAround, _2218, exp((-airHides) * (_2228 * _2286)));
        break;
    } while(false);
    vec3 _2329;
    if (isUnbounded != 0)
    {
        _2329 = _2291;
    }
    else
    {
        vec3 _2328;
        do
        {
            float _2304 = max(_2291.x, max(_2291.y, _2291.z));
            if (_2304 < 0.7599999904632568359375)
            {
                _2328 = _2291;
                break;
            }
            float _2310 = 1.0 - (0.0576000027358531951904296875 / (_2304 + (-0.519999980926513671875)));
            _2328 = mix(mix(vec3(_2310), (_2291 * _2310) / vec3(_2304), vec3(1.0 / ((0.1500000059604644775390625 * (_2304 - _2310)) + 1.0))), mix(_2291, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2291, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2291)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2329 = _2328;
    }
    bool _2334;
    vec3 _2352;
    do
    {
        _2334 = mistAhead.w <= 0.0;
        if (_2334)
        {
            _2352 = viewPos;
            break;
        }
        vec3 _2339 = pass_TEXCOORD0 - mistEye;
        _2352 = mistEye + (_2339 * min(1.0 / max(dot(_2339, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2424;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2424 = _2329;
            break;
        }
        vec3 _2360 = pass_TEXCOORD0 - _2352;
        float _2365 = sqrt(dot(_2360, _2360) * dot(sunDirection.xz, sunDirection.xz));
        float _2374;
        if (_2365 > 9.9999997473787516355514526367188e-05)
        {
            _2374 = clamp(dot(_2360.xz, sunDirection.xz) / _2365, 0.0, 1.0);
        }
        else
        {
            _2374 = 0.0;
        }
        float _2401 = max((_2352.y - fogFloor) * fogThinning, -4.0);
        float _2404 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2405 = _2404 - _2401;
        float _2419;
        if (abs(_2405) > 0.001000000047497451305389404296875)
        {
            _2419 = (exp(-_2401) - exp(-_2404)) / _2405;
        }
        else
        {
            _2419 = exp(-_2401);
        }
        _2424 = mix(mix(fogColor, fogSunColor, vec3(_2374)) + (fogGlow * pow(clamp(dot(normalize(_2360), sunDirection), 0.0, 1.0), 12.0)), _2329, vec3(exp(((-fogThickness) * length(_2360)) * _2419)));
        break;
    } while(false);
    vec3 _2558;
    do
    {
        if (_2334)
        {
            _2558 = _2424;
            break;
        }
        vec3 _2431 = pass_TEXCOORD0 - mistEye;
        float _2435 = dot(_2431, mistAhead.xyz);
        vec2 _2449 = vec2(0.5) + ((vec2(dot(_2431, mistAcross.xyz), dot(_2431, mistUpward.xyz)) * 0.5) / vec2(max(_2435, 9.9999997473787516355514526367188e-05)));
        float _2457 = sqrt(clamp(_2435 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2460 = floor(_2457 + (-0.5));
        float _2461 = (_2457 - 1.0) - _2460;
        float _2462 = _2460 - 1.0;
        vec4 _2487;
        do
        {
            if (_2462 < 0.0)
            {
                _2487 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2477 = mistTile.xy * 0.5;
            _2487 = textureLod(mistMap, (vec2(_2462 - mistTile.z * trunc(_2462 / mistTile.z), floor(_2462 / mistTile.z)) + clamp(_2449, _2477, vec2(1.0) - _2477)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2488 = 0.5 - _2461;
        float _2494 = min(_2460 + 1.0, mistUpward.w - 1.0);
        vec4 _2519;
        do
        {
            if (_2494 < 0.0)
            {
                _2519 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2509 = mistTile.xy * 0.5;
            _2519 = textureLod(mistMap, (vec2(_2494 - mistTile.z * trunc(_2494 / mistTile.z), floor(_2494 / mistTile.z)) + clamp(_2449, _2509, vec2(1.0) - _2509)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2520 = 0.5 + _2461;
        vec4 _2548;
        do
        {
            if (_2460 < 0.0)
            {
                _2548 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2538 = mistTile.xy * 0.5;
            _2548 = textureLod(mistMap, (vec2(_2460 - mistTile.z * trunc(_2460 / mistTile.z), floor(_2460 / mistTile.z)) + clamp(_2449, _2538, vec2(1.0) - _2538)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2553 = ((_2487 * ((0.5 * _2488) * _2488)) + (_2548 * (0.75 - (_2461 * _2461)))) + (_2519 * ((0.5 * _2520) * _2520));
        _2558 = (_2424 * _2553.w) + _2553.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2558, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
