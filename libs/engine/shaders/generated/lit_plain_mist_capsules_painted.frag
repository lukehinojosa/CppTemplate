// Made from lit_plain_mist_capsules_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 0ee39eb79df66514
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
    vec3 _315 = normalize(pass_TEXCOORD3);
    vec3 _316 = dFdx(pass_TEXCOORD0);
    vec3 _317 = dFdy(pass_TEXCOORD0);
    vec3 _318 = cross(_316, _317);
    vec3 _325;
    if (dot(_318, _315) < 0.0)
    {
        _325 = -_318;
    }
    else
    {
        _325 = _318;
    }
    vec2 _330 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _331 = _316.xz;
    vec2 _332 = _331 * paintLook.x;
    vec2 _333 = _317.xz;
    vec2 _334 = _333 * paintLook.x;
    float _335 = _315.x;
    float _337 = _315.z;
    bool _339 = abs(_335) > abs(_337);
    vec2 _345;
    if (_339)
    {
        _345 = pass_TEXCOORD0.zy;
    }
    else
    {
        _345 = pass_TEXCOORD0.xy;
    }
    vec2 _346 = _345 * paintLook.x;
    vec2 _352;
    if (_339)
    {
        _352 = _316.zy;
    }
    else
    {
        _352 = _316.xy;
    }
    vec2 _353 = _352 * paintLook.x;
    vec2 _359;
    if (_339)
    {
        _359 = _317.zy;
    }
    else
    {
        _359 = _317.xy;
    }
    vec2 _360 = _359 * paintLook.x;
    float _361 = _315.y;
    float _362 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _361);
    float _363 = 1.0 - _362;
    float _364 = _330.x;
    float _366 = _330.y;
    vec2 _373 = vec2((_364 * 0.800000011920928955078125) - (_366 * 0.60000002384185791015625), (_364 * 0.60000002384185791015625) + (_366 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _374 = _332.x;
    float _376 = _332.y;
    vec2 _383 = vec2((_374 * 0.800000011920928955078125) - (_376 * 0.60000002384185791015625), (_374 * 0.60000002384185791015625) + (_376 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _384 = _334.x;
    float _386 = _334.y;
    vec2 _393 = vec2((_384 * 0.800000011920928955078125) - (_386 * 0.60000002384185791015625), (_384 * 0.60000002384185791015625) + (_386 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _305[5];
    _305[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _305[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _305[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _305[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _305[0] = clamp((((1.0 - _305[1]) - _305[2]) - _305[3]) - _305[4], 0.0, 1.0);
    float _423;
    float _426;
    _423 = paintLayers[3].w;
    _426 = 0.0;
    vec4 _306[5];
    vec3 _307[5];
    vec3 _308[5];
    float _424;
    float _427;
    for (int _428 = 0; _428 < 5; _423 = _424, _426 = _427, _428++)
    {
        _306[_428] = vec4(0.0);
        _307[_428] = vec3(0.0);
        _308[_428] = vec3(1.0);
        if (_305[_428] > 0.0040000001899898052215576171875)
        {
            vec4 _480;
            if (_363 < 1.0)
            {
                vec4 _479;
                do
                {
                    if (_428 == 0)
                    {
                        _479 = textureGrad(texture0, _330, _332, _334);
                        break;
                    }
                    if (_428 == 1)
                    {
                        _479 = textureGrad(texture1, _330, _332, _334);
                        break;
                    }
                    if (_428 == 2)
                    {
                        _479 = textureGrad(texture2, _330, _332, _334);
                        break;
                    }
                    if (_428 == 3)
                    {
                        _479 = textureGrad(texture3, _330, _332, _334);
                        break;
                    }
                    _479 = textureGrad(texture4, _330, _332, _334);
                    break;
                } while(false);
                _480 = _479;
            }
            else
            {
                _480 = vec4(0.0);
            }
            vec4 _520;
            if (_363 > 0.0)
            {
                vec4 _519;
                do
                {
                    if (_428 == 0)
                    {
                        _519 = textureGrad(texture0, _346, _353, _360);
                        break;
                    }
                    if (_428 == 1)
                    {
                        _519 = textureGrad(texture1, _346, _353, _360);
                        break;
                    }
                    if (_428 == 2)
                    {
                        _519 = textureGrad(texture2, _346, _353, _360);
                        break;
                    }
                    if (_428 == 3)
                    {
                        _519 = textureGrad(texture3, _346, _353, _360);
                        break;
                    }
                    _519 = textureGrad(texture4, _346, _353, _360);
                    break;
                } while(false);
                _520 = _519;
            }
            else
            {
                _520 = vec4(0.0);
            }
            _306[_428] = mix(_480, _520, vec4(_363));
            vec4 _557;
            do
            {
                if (_428 == 0)
                {
                    _557 = textureGrad(texture0, _373, _383, _393);
                    break;
                }
                if (_428 == 1)
                {
                    _557 = textureGrad(texture1, _373, _383, _393);
                    break;
                }
                if (_428 == 2)
                {
                    _557 = textureGrad(texture2, _373, _383, _393);
                    break;
                }
                if (_428 == 3)
                {
                    _557 = textureGrad(texture3, _373, _383, _393);
                    break;
                }
                _557 = textureGrad(texture4, _373, _383, _393);
                break;
            } while(false);
            _306[_428].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _557.z));
            vec2 _568 = ((_480.xy * 2.0) - vec2(1.0)) * (_362 * 2.0);
            vec2 _573 = ((_520.xy * 2.0) - vec2(1.0)) * (_363 * 2.0);
            vec3 _586;
            if (_339)
            {
                _586 = vec3(0.0, _573.yx);
            }
            else
            {
                _586 = vec3(_573, 0.0);
            }
            _307[_428] = vec3(_568.x, 0.0, _568.y) + _586;
            float _1321;
            if (_428 == 3)
            {
                float _591 = length(_316);
                float _592 = length(_317);
                float _596 = max(min(_591, _592), max(_591, _592) * 0.300000011920928955078125);
                vec2 _600 = pass_TEXCOORD0.xz - paintSand[0].xy;
                vec3 _624;
                if (paintSand[1].x > 0.0)
                {
                    vec2 _608 = abs(_600 - paintSand[0].zw);
                    _624 = textureLod(texture5, _600 * paintSand[1].x, 0.0).xyz * (1.0 - smoothstep(0.85000002384185791015625, 1.0, max(_608.x, _608.y) / paintSand[1].y));
                }
                else
                {
                    _624 = vec3(0.0);
                }
                float _626 = smoothstep(0.0500000007450580596923828125, 0.60000002384185791015625, _624.x);
                float _628 = (1.0 - _626) * _362;
                vec2 _1033;
                float _1034;
                if (_628 > 0.0)
                {
                    vec3 _1025;
                    do
                    {
                        vec2 _637 = pass_TEXCOORD0.xz * 1.0499999523162841796875;
                        vec2 _638 = floor(_637);
                        ivec2 _639 = ivec2(_638);
                        vec2 _640 = _637 - _638;
                        vec2 _644 = (_640 * _640) * (vec2(3.0) - (_640 * 2.0));
                        uint _655 = ((uint(_639.x) * 73856093u) ^ (uint(_639.y) * 19349663u)) ^ 250478373u;
                        uint _658 = (_655 ^ (_655 >> 15u)) * 2246822519u;
                        uint _661 = (_658 ^ (_658 >> 13u)) * 3266489917u;
                        float _666 = float((_661 ^ (_661 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _667 = _639 + ivec2(1, 0);
                        uint _675 = ((uint(_667.x) * 73856093u) ^ (uint(_667.y) * 19349663u)) ^ 250478373u;
                        uint _678 = (_675 ^ (_675 >> 15u)) * 2246822519u;
                        uint _681 = (_678 ^ (_678 >> 13u)) * 3266489917u;
                        float _686 = float((_681 ^ (_681 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _687 = _639 + ivec2(0, 1);
                        uint _695 = ((uint(_687.x) * 73856093u) ^ (uint(_687.y) * 19349663u)) ^ 250478373u;
                        uint _698 = (_695 ^ (_695 >> 15u)) * 2246822519u;
                        uint _701 = (_698 ^ (_698 >> 13u)) * 3266489917u;
                        float _706 = float((_701 ^ (_701 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _709 = _639 + ivec2(1);
                        uint _717 = ((uint(_709.x) * 73856093u) ^ (uint(_709.y) * 19349663u)) ^ 250478373u;
                        uint _720 = (_717 ^ (_717 >> 15u)) * 2246822519u;
                        uint _723 = (_720 ^ (_720 >> 13u)) * 3266489917u;
                        float _729 = ((_666 - _686) - _706) + (float((_723 ^ (_723 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _730 = _686 - _666;
                        float _731 = _706 - _666;
                        float _738 = _644.x;
                        float _741 = _644.y;
                        float _748 = ((((_666 + (_730 * _738)) + (_731 * _741)) + ((_729 * _738) * _741)) * 2.0) - 1.0;
                        vec2 _752 = pass_TEXCOORD0.xz * 3.099999904632568359375;
                        vec2 _753 = floor(_752);
                        ivec2 _754 = ivec2(_753);
                        vec2 _755 = _752 - _753;
                        vec2 _759 = (_755 * _755) * (vec2(3.0) - (_755 * 2.0));
                        uint _770 = ((uint(_754.x) * 73856093u) ^ (uint(_754.y) * 19349663u)) ^ 417463955u;
                        uint _773 = (_770 ^ (_770 >> 15u)) * 2246822519u;
                        uint _776 = (_773 ^ (_773 >> 13u)) * 3266489917u;
                        float _781 = float((_776 ^ (_776 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _782 = _754 + ivec2(1, 0);
                        uint _790 = ((uint(_782.x) * 73856093u) ^ (uint(_782.y) * 19349663u)) ^ 417463955u;
                        uint _793 = (_790 ^ (_790 >> 15u)) * 2246822519u;
                        uint _796 = (_793 ^ (_793 >> 13u)) * 3266489917u;
                        float _801 = float((_796 ^ (_796 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _802 = _754 + ivec2(0, 1);
                        uint _810 = ((uint(_802.x) * 73856093u) ^ (uint(_802.y) * 19349663u)) ^ 417463955u;
                        uint _813 = (_810 ^ (_810 >> 15u)) * 2246822519u;
                        uint _816 = (_813 ^ (_813 >> 13u)) * 3266489917u;
                        float _821 = float((_816 ^ (_816 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _824 = _754 + ivec2(1);
                        uint _832 = ((uint(_824.x) * 73856093u) ^ (uint(_824.y) * 19349663u)) ^ 417463955u;
                        uint _835 = (_832 ^ (_832 >> 15u)) * 2246822519u;
                        uint _838 = (_835 ^ (_835 >> 13u)) * 3266489917u;
                        float _844 = ((_781 - _801) - _821) + (float((_838 ^ (_838 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                        float _845 = _801 - _781;
                        float _846 = _821 - _781;
                        float _853 = _759.x;
                        float _856 = _759.y;
                        float _863 = ((((_781 + (_845 * _853)) + (_846 * _856)) + ((_844 * _853) * _856)) * 2.0) - 1.0;
                        vec2 _879 = ((paintSand[1].zw * vec2(10.5263156890869140625)) + (vec3((((_640 * 6.0) * (vec2(1.0) - _640)) * (vec2(_730, _731) + (_644.yx * _729))) * 2.0, _748).xy * 1.5750000476837158203125)) + (vec3((((_755 * 6.0) * (vec2(1.0) - _755)) * (vec2(_845, _846) + (_759.yx * _844))) * 2.0, _863).xy * 0.99199998378753662109375);
                        float _884 = abs(dot(_879, _331)) + abs(dot(_879, _333));
                        float _886 = 1.0 - smoothstep(0.25, 0.699999988079071044921875, _884);
                        if (_886 <= 0.0)
                        {
                            _1025 = vec3(0.0, 0.0, 0.4000000059604644775390625);
                            break;
                        }
                        vec2 _890 = pass_TEXCOORD0.xz * 0.800000011920928955078125;
                        vec2 _891 = floor(_890);
                        ivec2 _892 = ivec2(_891);
                        vec2 _893 = _890 - _891;
                        vec2 _897 = (_893 * _893) * (vec2(3.0) - (_893 * 2.0));
                        uint _905 = ((uint(_892.x) * 73856093u) ^ (uint(_892.y) * 19349663u)) ^ 584449537u;
                        uint _908 = (_905 ^ (_905 >> 15u)) * 2246822519u;
                        uint _911 = (_908 ^ (_908 >> 13u)) * 3266489917u;
                        float _916 = float((_911 ^ (_911 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _917 = _892 + ivec2(1, 0);
                        uint _925 = ((uint(_917.x) * 73856093u) ^ (uint(_917.y) * 19349663u)) ^ 584449537u;
                        uint _928 = (_925 ^ (_925 >> 15u)) * 2246822519u;
                        uint _931 = (_928 ^ (_928 >> 13u)) * 3266489917u;
                        float _936 = float((_931 ^ (_931 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _937 = _892 + ivec2(0, 1);
                        uint _945 = ((uint(_937.x) * 73856093u) ^ (uint(_937.y) * 19349663u)) ^ 584449537u;
                        uint _948 = (_945 ^ (_945 >> 15u)) * 2246822519u;
                        uint _951 = (_948 ^ (_948 >> 13u)) * 3266489917u;
                        float _956 = float((_951 ^ (_951 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                        ivec2 _959 = _892 + ivec2(1);
                        uint _967 = ((uint(_959.x) * 73856093u) ^ (uint(_959.y) * 19349663u)) ^ 584449537u;
                        uint _970 = (_967 ^ (_967 >> 15u)) * 2246822519u;
                        uint _973 = (_970 ^ (_970 >> 13u)) * 3266489917u;
                        float _981 = _897.x;
                        float _985 = _897.y;
                        float _997 = 0.4000000059604644775390625 + (0.60000002384185791015625 * clamp(((((((_916 + ((_936 - _916) * _981)) + ((_956 - _916) * _985)) + (((((_916 - _936) - _956) + (float((_973 ^ (_973 >> 16u)) >> 8u) * 5.9604644775390625e-08)) * _981) * _985)) * 2.0) - 1.0) * 0.89999997615814208984375) + 0.550000011920928955078125, 0.0, 1.0));
                        float _998 = fract(((dot(pass_TEXCOORD0.xz, paintSand[1].zw) * 10.5263156890869140625) + (_748 * 1.5)) + (_863 * 0.319999992847442626953125));
                        float _1000 = clamp(_998 * 1.470588207244873046875, 0.0, 1.0);
                        float _1005 = max(0.0500000007450580596923828125, _884 * 0.5);
                        float _1008 = smoothstep(0.680000007152557373046875 - _1005, 0.680000007152557373046875 + _1005, _998);
                        float _1010 = 1.0 - clamp((_998 - 0.680000007152557373046875) * 3.125, 0.0, 1.0);
                        vec2 _1019 = _879 * (((mix(_1000 * 2.94117641448974609375, _1010 * (-6.25), _1008) * 0.0089999996125698089599609375) * _997) * _886);
                        _1025 = vec3(_1019, mix(0.4000000059604644775390625, mix(_1000 * _1000, _1010 * _1010, _1008), _997 * _886));
                        break;
                    } while(false);
                    vec3 _1026 = _1025 * _628;
                    _1033 = _1026.xy;
                    _1034 = 1.0 + ((_1026.z - (0.4000000059604644775390625 * _628)) * 0.119999997317790985107421875);
                }
                else
                {
                    _1033 = vec2(0.0);
                    _1034 = 1.0;
                }
                float _1038 = (_626 * mix(0.25, 1.0, _624.y)) * _361;
                float _1041 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _596 * 33.33333587646484375);
                vec3 _1162;
                if (_1041 > 0.0)
                {
                    vec2 _1046 = pass_TEXCOORD0.xz * vec2(33.33333587646484375);
                    vec2 _1047 = floor(_1046);
                    ivec2 _1048 = ivec2(_1047);
                    vec2 _1049 = _1046 - _1047;
                    vec2 _1053 = (_1049 * _1049) * (vec2(3.0) - (_1049 * 2.0));
                    uint _1064 = ((uint(_1048.x) * 73856093u) ^ (uint(_1048.y) * 19349663u)) ^ 918420701u;
                    uint _1067 = (_1064 ^ (_1064 >> 15u)) * 2246822519u;
                    uint _1070 = (_1067 ^ (_1067 >> 13u)) * 3266489917u;
                    float _1075 = float((_1070 ^ (_1070 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1076 = _1048 + ivec2(1, 0);
                    uint _1084 = ((uint(_1076.x) * 73856093u) ^ (uint(_1076.y) * 19349663u)) ^ 918420701u;
                    uint _1087 = (_1084 ^ (_1084 >> 15u)) * 2246822519u;
                    uint _1090 = (_1087 ^ (_1087 >> 13u)) * 3266489917u;
                    float _1095 = float((_1090 ^ (_1090 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1096 = _1048 + ivec2(0, 1);
                    uint _1104 = ((uint(_1096.x) * 73856093u) ^ (uint(_1096.y) * 19349663u)) ^ 918420701u;
                    uint _1107 = (_1104 ^ (_1104 >> 15u)) * 2246822519u;
                    uint _1110 = (_1107 ^ (_1107 >> 13u)) * 3266489917u;
                    float _1115 = float((_1110 ^ (_1110 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1118 = _1048 + ivec2(1);
                    uint _1126 = ((uint(_1118.x) * 73856093u) ^ (uint(_1118.y) * 19349663u)) ^ 918420701u;
                    uint _1129 = (_1126 ^ (_1126 >> 15u)) * 2246822519u;
                    uint _1132 = (_1129 ^ (_1129 >> 13u)) * 3266489917u;
                    float _1138 = ((_1075 - _1095) - _1115) + (float((_1132 ^ (_1132 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1139 = _1095 - _1075;
                    float _1140 = _1115 - _1075;
                    float _1147 = _1053.x;
                    float _1150 = _1053.y;
                    _1162 = vec3((((_1049 * 6.0) * (vec2(1.0) - _1049)) * (vec2(_1139, _1140) + (_1053.yx * _1138))) * 2.0, ((((_1075 + (_1139 * _1147)) + (_1140 * _1150)) + ((_1138 * _1147) * _1150)) * 2.0) - 1.0) * _1041;
                }
                else
                {
                    _1162 = vec3(0.0);
                }
                float _1169 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, _596 * 249.9999847412109375);
                vec3 _1290;
                if (_1169 > 0.0)
                {
                    vec2 _1174 = pass_TEXCOORD0.xz * vec2(249.9999847412109375);
                    vec2 _1175 = floor(_1174);
                    ivec2 _1176 = ivec2(_1175);
                    vec2 _1177 = _1174 - _1175;
                    vec2 _1181 = (_1177 * _1177) * (vec2(3.0) - (_1177 * 2.0));
                    uint _1192 = ((uint(_1176.x) * 73856093u) ^ (uint(_1176.y) * 19349663u)) ^ 1419377447u;
                    uint _1195 = (_1192 ^ (_1192 >> 15u)) * 2246822519u;
                    uint _1198 = (_1195 ^ (_1195 >> 13u)) * 3266489917u;
                    float _1203 = float((_1198 ^ (_1198 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1204 = _1176 + ivec2(1, 0);
                    uint _1212 = ((uint(_1204.x) * 73856093u) ^ (uint(_1204.y) * 19349663u)) ^ 1419377447u;
                    uint _1215 = (_1212 ^ (_1212 >> 15u)) * 2246822519u;
                    uint _1218 = (_1215 ^ (_1215 >> 13u)) * 3266489917u;
                    float _1223 = float((_1218 ^ (_1218 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1224 = _1176 + ivec2(0, 1);
                    uint _1232 = ((uint(_1224.x) * 73856093u) ^ (uint(_1224.y) * 19349663u)) ^ 1419377447u;
                    uint _1235 = (_1232 ^ (_1232 >> 15u)) * 2246822519u;
                    uint _1238 = (_1235 ^ (_1235 >> 13u)) * 3266489917u;
                    float _1243 = float((_1238 ^ (_1238 >> 16u)) >> 8u) * 5.9604644775390625e-08;
                    ivec2 _1246 = _1176 + ivec2(1);
                    uint _1254 = ((uint(_1246.x) * 73856093u) ^ (uint(_1246.y) * 19349663u)) ^ 1419377447u;
                    uint _1257 = (_1254 ^ (_1254 >> 15u)) * 2246822519u;
                    uint _1260 = (_1257 ^ (_1257 >> 13u)) * 3266489917u;
                    float _1266 = ((_1203 - _1223) - _1243) + (float((_1260 ^ (_1260 >> 16u)) >> 8u) * 5.9604644775390625e-08);
                    float _1267 = _1223 - _1203;
                    float _1268 = _1243 - _1203;
                    float _1275 = _1181.x;
                    float _1278 = _1181.y;
                    _1290 = vec3((((_1177 * 6.0) * (vec2(1.0) - _1177)) * (vec2(_1267, _1268) + (_1181.yx * _1266))) * 2.0, ((((_1203 + (_1267 * _1275)) + (_1268 * _1278)) + ((_1266 * _1275) * _1278)) * 2.0) - 1.0) * _1169;
                }
                else
                {
                    _1290 = vec3(0.0);
                }
                vec2 _1293 = (_1033 + (_1162.xy * mix(0.02999999932944774627685546875, 0.119999997317790985107421875, _1038))) + (_1290.xy * 0.100000001490116119384765625);
                float _1304 = smoothstep(0.0500000007450580596923828125, 0.75, _624.y + ((_1162.z * 0.1500000059604644775390625) * _624.y));
                _308[_428] = (mix(vec3(1.0), vec3(0.4699999988079071044921875, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(_1304)) * (_1034 + ((_1290.z * 0.0500000007450580596923828125) + (_1162.z * mix(0.014999999664723873138427734375, 0.0500000007450580596923828125, _1038))))) * mix(1.0, 0.87999999523162841796875, _624.z);
                _307[_428] += (vec3(_1293.x, 0.0, _1293.y) * (1.0 - (0.800000011920928955078125 * _624.z)));
                _1321 = mix(mix(paintLayers[3].w, 0.62000000476837158203125, _1304), 0.119999997317790985107421875, _624.z);
            }
            else
            {
                _1321 = _423;
            }
            _424 = _1321;
            _427 = max(_426, _306[_428].w + (_305[_428] * 1.60000002384185791015625));
        }
        else
        {
            _424 = _423;
            _427 = _426;
        }
    }
    vec2 _1329;
    vec3 _1332;
    vec3 _1334;
    float _1336;
    _1329 = vec2(0.0);
    _1332 = vec3(0.0);
    _1334 = vec3(0.0);
    _1336 = 0.0;
    vec2 _1330;
    vec3 _1333;
    vec3 _1335;
    float _1337;
    for (int _1338 = 0; _1338 < 5; _1329 = _1330, _1332 = _1333, _1334 = _1335, _1336 = _1337, _1338++)
    {
        float _1357;
        if (_305[_1338] > 0.0040000001899898052215576171875)
        {
            _1357 = max(((_306[_1338].w + (_305[_1338] * 1.60000002384185791015625)) - _426) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _1357 = 0.0;
        }
        _1333 = _1332 + ((paintLayers[_1338].xyz * _308[_1338]) * ((_306[_1338].z * 2.0) * _1357));
        _1335 = _1334 + (_307[_1338] * _1357);
        float _1378;
        if (_1338 == 3)
        {
            _1378 = _423;
        }
        else
        {
            _1378 = paintLayers[_1338].w;
        }
        _1330 = _1329 + (vec2(_1378, _306[_1338].w) * _1357);
        _1337 = _1336 + _1357;
    }
    float _1383 = max(_1336, 9.9999997473787516355514526367188e-05);
    float _1386 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _1387 = vec3(_1383);
    float _1389 = 1.0 - _1386;
    vec3 _1392 = normalize(_315 - ((_1334 / _1387) * _1389));
    float _1395 = mix(_1329.x / _1383, 1.0, _1386);
    float _1410;
    if (_305[0] > 0.0040000001899898052215576171875)
    {
        _1410 = 0.5 + _306[0].z;
    }
    else
    {
        _1410 = 1.0;
    }
    vec3 _1412;
    _1412 = vec3(0.0);
    for (int _1415 = 0; _1415 < 5; )
    {
        _1412 += (max((pow(max(paintLayers[_1415].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _305[_1415]);
        _1415++;
        continue;
    }
    vec3 _1440 = clamp((pass_TEXCOORD2.xyz - (_1412 * _1389)) / vec3(max(_1386, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _1448 = mix(_1332 / _1387, (_1440 * ((_1440 * ((_1440 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _1410, vec3(_1386));
    vec3 _1454 = normalize(viewPos - pass_TEXCOORD0);
    float _1467;
    if ((surfaceMaps & 1) != 0)
    {
        _1467 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _1467 = surfaceNumbers.x;
    }
    vec3 _1515;
    float _1516;
    if (surfaceWetness > 0.0)
    {
        vec3 _1473 = pass_TEXCOORD0 * 9.0;
        float _1474 = _1473.x;
        float _1475 = _1473.z;
        float _1483 = _1473.y;
        float _1508 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_1474 + (2.099999904632568359375 * sin(_1475 * 0.699999988079071044921875))) + sin((_1475 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_1474 * 0.800000011920928955078125) + _1483)))) + (0.5 * sin(((_1474 + _1475) * 2.900000095367431640625) + (_1483 * 2.0)))) * 0.01200000010430812835693359375)));
        _1515 = _1448 * mix(1.0, 0.5, _1508 * (1.0 - _1467));
        _1516 = mix(_1395, min(_1395, 0.180000007152557373046875), _1508);
    }
    else
    {
        _1515 = _1448;
        _1516 = _1395;
    }
    float _1517 = clamp(_1516, 0.07999999821186065673828125, 1.0);
    vec3 _1518 = dFdx(_1392);
    vec3 _1519 = dFdy(_1392);
    float _1524 = _1517 * _1517;
    float _1530 = sqrt(sqrt(clamp((_1524 * _1524) + min(0.25 * (dot(_1518, _1518) + dot(_1519, _1519)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _1532 = _1515 * (1.0 - _1467);
    vec3 _1540 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _1515, vec3(_1467)) * _1389;
    vec3 _1545 = normalize(sunDirection);
    float _1546 = _1530 * _1530;
    float _1547 = max(_1546, 0.02999999932944774627685546875);
    vec3 _1548 = _1392 * _1392;
    float _1554 = _1548.x;
    float _1561 = _1548.y;
    float _1569 = _1548.z;
    vec3 _1572 = (((ambientCube[int(_1392.x < 0.0)] * _1554) + (ambientCube[(_1392.y < 0.0) ? 3 : 2] * _1561)) + (ambientCube[(_1392.z < 0.0) ? 5 : 4] * _1569)).xyz;
    float _1617;
    vec3 _1618;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _1581 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _1586 = _315 * _315;
        vec3 _1611 = ((_1581 * _1581) * bakedRange) * clamp(_1572 / max((((ambientCube[int(_335 < 0.0)] * _1586.x) + (ambientCube[(_361 < 0.0) ? 3 : 2] * _1586.y)) + (ambientCube[(_337 < 0.0) ? 5 : 4] * _1586.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1617 = clamp(dot(_1611, vec3(0.333000004291534423828125)) / max(dot(_1572, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1618 = _1611;
    }
    else
    {
        _1617 = 1.0;
        _1618 = _1572;
    }
    vec3 _1627 = -_1392;
    vec3 _1648 = (((ambientCube[int(_1627.x < 0.0)] * _1554) + (ambientCube[(_1627.y < 0.0) ? 3 : 2] * _1561)) + (ambientCube[(_1627.z < 0.0) ? 5 : 4] * _1569)).xyz;
    vec3 _1655 = reflect(-_1454, _1392);
    vec4 _1657 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _1530) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1658 = _1657.x;
    vec2 _1668 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1658 * _1658, exp2((-9.27999973297119140625) * max(dot(_1392, _1454), 0.001000000047497451305389404296875))) * _1658) + _1657.y)) + _1657.zw;
    float _1679;
    _1679 = 0.0;
    float _1680;
    int _1682 = 0;
    for (;;)
    {
        bool _1692;
        if (_1682 < 16)
        {
            _1692 = _1682 < capsuleCount;
        }
        else
        {
            _1692 = false;
        }
        if (_1692)
        {
            vec3 _1697 = capsuleBodies[_1682].xyz - pass_TEXCOORD0;
            if (dot(_1697, _1697) > (capsuleBodies[_1682].w * capsuleBodies[_1682].w))
            {
                _1680 = _1679;
                int _1683 = _1682 + 1;
                _1679 = _1680;
                _1682 = _1683;
                continue;
            }
            int _1707 = int(capsuleParts[_1682].x);
            int _1710 = int(capsuleParts[_1682].y);
            float _1712;
            _1712 = _1679;
            float _1713;
            int _1715 = _1707;
            for (;;)
            {
                bool _1724;
                if (_1715 < (_1707 + _1710))
                {
                    _1724 = _1715 < 96;
                }
                else
                {
                    _1724 = false;
                }
                if (_1724)
                {
                    vec3 _1734 = ((capsuleFrom[_1715].xyz + capsuleTo[_1715].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_1734, _1734) < (capsuleTo[_1715].w * capsuleTo[_1715].w))
                    {
                        vec3 _1743 = capsuleFrom[_1715].xyz - pass_TEXCOORD0;
                        vec3 _1744 = capsuleTo[_1715].xyz - pass_TEXCOORD0;
                        vec3 _1745 = _1744 - _1743;
                        float _1747 = max(dot(_1745, _1745), 9.9999999392252902907785028219223e-09);
                        float _1750 = (-dot(_1743, _1745)) / _1747;
                        vec3 _1753 = _1743 + (_1745 * clamp(_1750, 0.0, 1.0));
                        float _1755 = max(length(_1753), capsuleFrom[_1715].w);
                        float _1760 = inversesqrt(_1747);
                        vec3 _1761 = _1745 * _1760;
                        float _1763 = max(length(_1743), capsuleFrom[_1715].w);
                        float _1765 = max(length(_1744), capsuleFrom[_1715].w);
                        float _1791 = capsuleTo[_1715].w - ((0.5 * _1747) * _1760);
                        _1713 = _1712 + ((clamp((((dot(_1392, _1743) / _1763) + (dot(_1392, _1744) / _1765)) + ((2.0 * dot(_1392, _1753)) / _1755)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _1755) * _1755) / max(_1791 * _1791, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_1715].w * capsuleFrom[_1715].w) / (_1755 * _1755)) + (((0.6366198062896728515625 * capsuleFrom[_1715].w) / max(length(_1743 + (_1745 * _1750)), capsuleFrom[_1715].w)) * abs((dot(_1744, _1761) / _1765) - (dot(_1743, _1761) / _1763)))));
                    }
                    else
                    {
                        _1713 = _1712;
                    }
                    _1712 = _1713;
                    _1715++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1680 = _1712;
            int _1683 = _1682 + 1;
            _1679 = _1680;
            _1682 = _1683;
            continue;
        }
        else
        {
            break;
        }
    }
    float _1805 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _1329.y / _1383)), 1.0, _1386) * exp(-_1679);
    vec3 _1855;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1814 = _1655 * _1655;
            _1855 = (((ambientCube[int(_1655.x < 0.0)] * _1814.x) + (ambientCube[(_1655.y < 0.0) ? 3 : 2] * _1814.y)) + (ambientCube[(_1655.z < 0.0) ? 5 : 4] * _1814.z)).xyz;
            break;
        }
        float _1843 = _1655.y;
        _1855 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1843, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1546, 0.0199999995529651641845703125 + _1546, _1843)));
        break;
    } while(false);
    vec3 _1859 = ((((_1618 * (1.0 + (surfaceMoreSky + (_1386 * paintLook.z)))) + (_1648 * (_1386 * paintLook.w))) * _1532) + ((_1855 * _1617) * ((_1540 * _1668.x) + vec3(_1668.y * clamp(50.0 * _1540.y, 0.0, 1.0))))) * _1805;
    vec3 _1869;
    if (surfaceGlow.w > 0.0)
    {
        _1869 = _1859 + (((_1648 * surfaceGlow.w) * _1532) * _1805);
    }
    else
    {
        _1869 = _1859;
    }
    vec3 _2373;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1884;
        int _1888;
        float _2118;
        do
        {
            _1884 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1885 = dFdx(_1884);
            vec3 _1886 = dFdy(_1884);
            _1888 = shadowsEnabled;
            if (_1888 == 0)
            {
                _2118 = 0.0;
                break;
            }
            float _1892 = dot(_315, _1545);
            if (_1892 <= 0.0)
            {
                _2118 = 1.0;
                break;
            }
            if (_1884.z > 1.0)
            {
                _2118 = 0.0;
                break;
            }
            float _1903 = 1.0 - (32.0 * shadowTexel);
            vec2 _1907 = _1884.xy - vec2(0.5);
            vec2 _1912 = abs((_1907 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1916 = max(_1912.x, _1912.y) * 2.0;
            bool _1923;
            if (_1916 >= _1903)
            {
                _1923 = shadowCount > 1;
            }
            else
            {
                _1923 = false;
            }
            int _1924 = int(_1923);
            bool _1925 = false;
            bool _1926 = true;
            float _1942;
            if (!_1923)
            {
                _1942 = _1916;
            }
            else
            {
                vec2 _1937 = abs((_1907 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1942 = max(_1937.x, _1937.y) * 2.0;
            }
            if (_1942 >= _1903)
            {
                _2118 = 0.0;
                break;
            }
            float _1950 = sqrt(1.0 - min(_1892 * _1892, 1.0)) / _1892;
            float _1951 = _1885.x;
            float _1952 = _1886.y;
            float _1954 = _1885.y;
            float _1955 = _1886.x;
            float _1958 = _1885.z;
            float _1960 = _1886.z;
            vec3 _1993 = vec3(_1885.xy * shadowAreas[_1924].x, _1958);
            vec3 _1998 = vec3(_1886.xy * shadowAreas[_1924].x, _1960);
            int _2001 = 0;
            int _2002 = 0;
            float _2008 = shadowTexel * 0.75;
            float _2009 = _1884.z - ((shadowTexelDepth / shadowAreas[_1924].x) * (1.0 + (2.5 * min(max(_1950, min(((length(vec2((_1958 * _1952) - (_1954 * _1960), (_1951 * _1960) - (_1958 * _1955))) / max(abs((_1951 * _1952) - (_1954 * _1955)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_1950 * 1.5) + 1.0)), 5.0))));
            vec2 _2015 = abs(_1993.xy) + abs(_1998.xy);
            float _2019 = max(max(_2015.x, _2015.y), 1.0000000116860974230803549289703e-07);
            float _2022 = min(1.0, (10.0 * shadowTexel) / _2019);
            float _2023 = 0.560000002384185791015625 * _2022;
            vec3 _2024 = _1993 * _2023;
            float _2025 = 0.189999997615814208984375 * _2022;
            vec3 _2026 = _1993 * _2025;
            vec3 _2027 = _1998 * _2023;
            vec3 _2028 = _1998 * _2025;
            float _2030 = shadowTexel * (-0.75);
            vec3 _2032 = (_2026 + _2027) + vec3(_2030, _2030, 0.0);
            vec2 _2036 = vec2(float(_1924 - 2 * (_1924 / 2)), 0.0) + vec3(((_1907 * shadowAreas[_1924].x) + vec2(0.5)) + shadowAreas[_1924].yz, _2009).xy;
            vec3 _2049 = (_2024 - _2028) + vec3(_2008, _2030, 0.0);
            vec3 _2063 = (_2028 - _2024) + vec3(_2030, _2008, 0.0);
            vec3 _2077 = (vec3(_2008, _2008, 0.0) - _2026) - _2027;
            float _2090 = 2.5 * shadowTexel;
            float _2101 = clamp(((((((textureLod(shadowMap, vec3((_2036 + _2032.xy) * shadowSpace, _2009 + min(_2032.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2036 + _2049.xy) * shadowSpace, _2009 + min(_2049.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2036 + _2063.xy) * shadowSpace, _2009 + min(_2063.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2036 + _2077.xy) * shadowSpace, _2009 + min(_2077.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2090 / clamp(1.5 * _2019, shadowTexel * 0.3125, _2090), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _2102 = 2;
            int _2103 = 1;
            float _2117;
            if ((_1923 ? 2 : 1) < shadowCount)
            {
                _2117 = 1.0 - _2101;
            }
            else
            {
                _2117 = (1.0 - _2101) * clamp((_1903 - _1942) * 8.3333339691162109375, 0.0, 1.0);
            }
            _2118 = _2117;
            break;
        } while(false);
        float _2123 = max(min(0.20000000298023223876953125, _1545.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _2130 = (1.0 - _2118) * (smoothstep(0.0, _2123, dot(_315, _1545)) * smoothstep(0.0, _2123 * 0.5, dot(normalize(_325), _1545)));
        bool _2137;
        if (_1888 != 0)
        {
            _2137 = shadowCount == 0;
        }
        else
        {
            _2137 = true;
        }
        bool _2143;
        if (!_2137)
        {
            _2143 = _1884.z > 1.0;
        }
        else
        {
            _2143 = true;
        }
        bool _2168;
        if (!_2143)
        {
            int _2149 = shadowCount - 1;
            vec2 _2158 = abs(((_1884.xy - vec2(0.5)) * shadowAreas[_2149].x) + shadowAreas[_2149].yz);
            _2168 = (max(_2158.x, _2158.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _2168 = true;
        }
        float _2292;
        if (_2168)
        {
            float _2174 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2176;
            _2176 = 1.0;
            float _2177;
            int _2179 = 0;
            for (;;)
            {
                bool _2189;
                if (_2179 < 16)
                {
                    _2189 = _2179 < capsuleCount;
                }
                else
                {
                    _2189 = false;
                }
                if (_2189)
                {
                    vec3 _2194 = capsuleBodies[_2179].xyz - pass_TEXCOORD0;
                    vec3 _2198 = _2194 - (_1545 * clamp(dot(_2194, _1545), 0.0, 10000.0));
                    if (dot(_2198, _2198) > (capsuleParts[_2179].z * capsuleParts[_2179].z))
                    {
                        _2177 = _2176;
                        int _2180 = _2179 + 1;
                        _2176 = _2177;
                        _2179 = _2180;
                        continue;
                    }
                    int _2208 = int(capsuleParts[_2179].x);
                    int _2211 = int(capsuleParts[_2179].y);
                    float _2213;
                    _2213 = _2176;
                    float _2214;
                    int _2216 = _2208;
                    for (;;)
                    {
                        bool _2225;
                        if (_2216 < (_2208 + _2211))
                        {
                            _2225 = _2216 < 96;
                        }
                        else
                        {
                            _2225 = false;
                        }
                        if (_2225)
                        {
                            float _2290;
                            do
                            {
                                vec3 _2233 = capsuleFrom[_2216].xyz - pass_TEXCOORD0;
                                vec3 _2237 = capsuleTo[_2216].xyz - capsuleFrom[_2216].xyz;
                                float _2239 = max(dot(_2237, _2237), 9.9999999392252902907785028219223e-09);
                                float _2240 = dot(_1545, _2237);
                                float _2242 = dot(_2237, _2233);
                                float _2244 = _2239 - (_2240 * _2240);
                                vec3 _2249 = _2233 + (_2237 * clamp((-_2242) / _2239, 0.0, 1.0));
                                if (dot(_2249, _2249) < ((2.25 * capsuleFrom[_2216].w) * capsuleFrom[_2216].w))
                                {
                                    _2290 = 1.0;
                                    break;
                                }
                                float _2265;
                                if (_2244 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2265 = clamp(((dot(_1545, _2233) * _2239) - (_2240 * _2242)) / _2244, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2265 = 0.0;
                                }
                                vec3 _2271 = _2233 + (_2237 * clamp(((_2240 * _2265) - _2242) / _2239, 0.0, 1.0));
                                float _2273 = clamp(dot(_1545, _2271), 0.0, 10000.0);
                                float _2274 = max(_2273, capsuleFrom[_2216].w);
                                float _2278 = length(_2271 - (_1545 * _2273)) / _2274;
                                float _2279 = capsuleFrom[_2216].w / _2274;
                                _2290 = 1.0 - clamp((min(_2278 + _2279, _2174) - max(_2278 - _2279, -_2174)) / (2.0 * _2174), 0.0, 1.0);
                                break;
                            } while(false);
                            _2214 = _2213 * _2290;
                            _2213 = _2214;
                            _2216++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2177 = _2213;
                    int _2180 = _2179 + 1;
                    _2176 = _2177;
                    _2179 = _2180;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2292 = _2130 * _2176;
        }
        else
        {
            _2292 = _2130;
        }
        float _2293 = dot(_1392, _1545);
        vec3 _2296 = normalize(_1545 + _1454);
        vec3 _2297 = cross(_1392, _2296);
        float _2299 = clamp(dot(_1545, _2296), 0.0, 1.0);
        float _2302 = clamp(dot(_1392, _2296), 0.0, 1.0) * _1547;
        float _2306 = _1547 / (dot(_2297, _2297) + (_2302 * _2302));
        float _2369;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2369 = 1.0;
                break;
            }
            vec2 _2346 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2348 = abs(_2346 - vec2(0.5));
            _2369 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2346, 0.0).x, clamp((0.5 - max(_2348.x, _2348.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2373 = _1869 + ((((sunColor * clamp(_2293, 0.0, 1.0)) * (_1532 + (_1540 * min((_2306 * _2306) / (max(_2299 * _2299, 0.100000001490116119384765625) * ((_1547 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1532) * (surfaceGlow.w * clamp(-_2293, 0.0, 1.0)))) * (_2292 * _2369));
    }
    else
    {
        _2373 = _1869;
    }
    vec3 _2375;
    _2375 = _2373;
    vec3 _2376;
    int _2378 = 0;
    for (;;)
    {
        bool _2388;
        if (_2378 < 32)
        {
            _2388 = _2378 < lightCount;
        }
        else
        {
            _2388 = false;
        }
        if (_2388)
        {
            vec3 _2393 = lightPlace[_2378].xyz - pass_TEXCOORD0;
            float _2394 = dot(_2393, _2393);
            float _2397 = lightPlace[_2378].w * lightPlace[_2378].w;
            if (_2394 < _2397)
            {
                int _2409 = int(lightColor[_2378].w) & 3;
                vec3 _2422;
                if (_2409 >= 2)
                {
                    _2422 = _2393 + (lightSide[_2378].xyz * clamp((-dot(_2393, lightSide[_2378].xyz)) / max(dot(lightSide[_2378].xyz, lightSide[_2378].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2422 = _2393;
                }
                float _2423 = dot(_2422, _2422);
                vec3 _2426 = _2422 * inversesqrt(max(_2423, 9.9999999747524270787835121154785e-07));
                float _2427 = _2394 / _2397;
                float _2430 = clamp(1.0 - (_2427 * _2427), 0.0, 1.0);
                float _2436 = (_2430 * _2430) / max(_2423, max(lightAim[_2378].w * lightAim[_2378].w, 0.00999999977648258209228515625));
                float _2460;
                if (_2409 == 1)
                {
                    float _2448 = clamp((dot(-_2426, lightAim[_2378].xyz) - lightSide[_2378].x) * lightSide[_2378].y, 0.0, 1.0);
                    _2460 = _2436 * (_2448 * _2448);
                }
                else
                {
                    float _2459;
                    if (_2409 == 2)
                    {
                        _2459 = _2436 * clamp(-dot(_2426, lightAim[_2378].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2459 = _2436;
                    }
                    _2460 = _2459;
                }
                bvec3 _2469 = bvec3((int(lightColor[_2378].w) & 64) != 0);
                vec3 _2474 = normalize(_2426 + _1454);
                vec3 _2475 = cross(_1392, _2474);
                float _2477 = clamp(dot(_2426, _2474), 0.0, 1.0);
                float _2480 = clamp(dot(_1392, _2474), 0.0, 1.0) * _1547;
                float _2484 = _1547 / (dot(_2475, _2475) + (_2480 * _2480));
                vec3 _2496 = (min(lightColor[_2378].xyz * _2460, vec3(1000.0)) * clamp(dot(_1392, _2426), 0.0, 1.0)) * (vec3(_2469.x ? vec3(0.0).x : _1532.x, _2469.y ? vec3(0.0).y : _1532.y, _2469.z ? vec3(0.0).z : _1532.z) + (_1540 * min((_2484 * _2484) / (max(_2477 * _2477, 0.100000001490116119384765625) * ((_1547 * 4.0) + 2.0)), 64.0)));
                bool _2502;
                if (lightColor[_2378].w >= 128.0)
                {
                    _2502 = any(greaterThan(_2496, vec3(0.0)));
                }
                else
                {
                    _2502 = false;
                }
                vec3 _2631;
                if (_2502)
                {
                    float _2506 = max(length(_2393), 0.001000000047497451305389404296875);
                    vec3 _2508 = _2393 / vec3(_2506);
                    float _2513 = max(max(lightAim[_2378].w, 0.0199999995529651641845703125) / _2506, 0.00200000009499490261077880859375);
                    float _2515;
                    _2515 = 1.0;
                    float _2516;
                    int _2518 = 0;
                    for (;;)
                    {
                        bool _2528;
                        if (_2518 < 16)
                        {
                            _2528 = _2518 < capsuleCount;
                        }
                        else
                        {
                            _2528 = false;
                        }
                        if (_2528)
                        {
                            vec3 _2533 = capsuleBodies[_2518].xyz - pass_TEXCOORD0;
                            vec3 _2537 = _2533 - (_2508 * clamp(dot(_2533, _2508), 0.0, _2506));
                            if (dot(_2537, _2537) > (capsuleParts[_2518].z * capsuleParts[_2518].z))
                            {
                                _2516 = _2515;
                                int _2519 = _2518 + 1;
                                _2515 = _2516;
                                _2518 = _2519;
                                continue;
                            }
                            int _2547 = int(capsuleParts[_2518].x);
                            int _2550 = int(capsuleParts[_2518].y);
                            float _2552;
                            _2552 = _2515;
                            float _2553;
                            int _2555 = _2547;
                            for (;;)
                            {
                                bool _2564;
                                if (_2555 < (_2547 + _2550))
                                {
                                    _2564 = _2555 < 96;
                                }
                                else
                                {
                                    _2564 = false;
                                }
                                if (_2564)
                                {
                                    float _2629;
                                    do
                                    {
                                        vec3 _2572 = capsuleFrom[_2555].xyz - pass_TEXCOORD0;
                                        vec3 _2576 = capsuleTo[_2555].xyz - capsuleFrom[_2555].xyz;
                                        float _2578 = max(dot(_2576, _2576), 9.9999999392252902907785028219223e-09);
                                        float _2579 = dot(_2508, _2576);
                                        float _2581 = dot(_2576, _2572);
                                        float _2583 = _2578 - (_2579 * _2579);
                                        vec3 _2588 = _2572 + (_2576 * clamp((-_2581) / _2578, 0.0, 1.0));
                                        if (dot(_2588, _2588) < ((2.25 * capsuleFrom[_2555].w) * capsuleFrom[_2555].w))
                                        {
                                            _2629 = 1.0;
                                            break;
                                        }
                                        float _2604;
                                        if (_2583 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2604 = clamp(((dot(_2508, _2572) * _2578) - (_2579 * _2581)) / _2583, 0.0, _2506);
                                        }
                                        else
                                        {
                                            _2604 = 0.0;
                                        }
                                        vec3 _2610 = _2572 + (_2576 * clamp(((_2579 * _2604) - _2581) / _2578, 0.0, 1.0));
                                        float _2612 = clamp(dot(_2508, _2610), 0.0, _2506);
                                        float _2613 = max(_2612, capsuleFrom[_2555].w);
                                        float _2617 = length(_2610 - (_2508 * _2612)) / _2613;
                                        float _2618 = capsuleFrom[_2555].w / _2613;
                                        _2629 = 1.0 - clamp((min(_2617 + _2618, _2513) - max(_2617 - _2618, -_2513)) / (2.0 * _2513), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2553 = _2552 * _2629;
                                    _2552 = _2553;
                                    _2555++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2516 = _2552;
                            int _2519 = _2518 + 1;
                            _2515 = _2516;
                            _2518 = _2519;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2631 = _2496 * _2515;
                }
                else
                {
                    _2631 = _2496;
                }
                _2376 = _2375 + _2631;
            }
            else
            {
                _2376 = _2375;
            }
            _2375 = _2376;
            _2378++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2651;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2644 = texture(texture5, pass_TEXCOORD1).xyz;
        _2651 = surfaceGlow.xyz * (_2644 * ((_2644 * ((_2644 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2651 = surfaceGlow.xyz;
    }
    vec3 _2655 = (_2375 + _2651) * exposure;
    vec3 _2728;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2728 = _2655;
            break;
        }
        vec3 _2663 = pass_TEXCOORD0 - viewPos;
        float _2665 = max(length(_2663), 0.001000000047497451305389404296875);
        float _2667 = dot(_2663, sunDirection) / _2665;
        float _2670 = airAhead * airAhead;
        float _2676 = inversesqrt(max((1.0 + _2670) - ((2.0 * airAhead) * _2667), 9.9999997473787516355514526367188e-05));
        float _2705 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2708 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2709 = _2708 - _2705;
        float _2723;
        if (abs(_2709) > 0.001000000047497451305389404296875)
        {
            _2723 = (exp(-_2705) - exp(-_2708)) / _2709;
        }
        else
        {
            _2723 = exp(-_2705);
        }
        _2728 = mix(((airEven * (1.0 + (_2667 * _2667))) + (airForward * ((((1.0 - _2670) * _2676) * _2676) * _2676))) + airAround, _2655, exp((-airHides) * (_2665 * _2723)));
        break;
    } while(false);
    vec3 _2766;
    if (isUnbounded != 0)
    {
        _2766 = _2728;
    }
    else
    {
        vec3 _2765;
        do
        {
            float _2741 = max(_2728.x, max(_2728.y, _2728.z));
            if (_2741 < 0.7599999904632568359375)
            {
                _2765 = _2728;
                break;
            }
            float _2747 = 1.0 - (0.0576000027358531951904296875 / (_2741 + (-0.519999980926513671875)));
            _2765 = mix(mix(vec3(_2747), (_2728 * _2747) / vec3(_2741), vec3(1.0 / ((0.1500000059604644775390625 * (_2741 - _2747)) + 1.0))), mix(_2728, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2728, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2728)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2766 = _2765;
    }
    bool _2771;
    vec3 _2789;
    do
    {
        _2771 = mistAhead.w <= 0.0;
        if (_2771)
        {
            _2789 = viewPos;
            break;
        }
        vec3 _2776 = pass_TEXCOORD0 - mistEye;
        _2789 = mistEye + (_2776 * min(1.0 / max(dot(_2776, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2861;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2861 = _2766;
            break;
        }
        vec3 _2797 = pass_TEXCOORD0 - _2789;
        float _2802 = sqrt(dot(_2797, _2797) * dot(sunDirection.xz, sunDirection.xz));
        float _2811;
        if (_2802 > 9.9999997473787516355514526367188e-05)
        {
            _2811 = clamp(dot(_2797.xz, sunDirection.xz) / _2802, 0.0, 1.0);
        }
        else
        {
            _2811 = 0.0;
        }
        float _2838 = max((_2789.y - fogFloor) * fogThinning, -4.0);
        float _2841 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2842 = _2841 - _2838;
        float _2856;
        if (abs(_2842) > 0.001000000047497451305389404296875)
        {
            _2856 = (exp(-_2838) - exp(-_2841)) / _2842;
        }
        else
        {
            _2856 = exp(-_2838);
        }
        _2861 = mix(mix(fogColor, fogSunColor, vec3(_2811)) + (fogGlow * pow(clamp(dot(normalize(_2797), sunDirection), 0.0, 1.0), 12.0)), _2766, vec3(exp(((-fogThickness) * length(_2797)) * _2856)));
        break;
    } while(false);
    vec3 _2995;
    do
    {
        if (_2771)
        {
            _2995 = _2861;
            break;
        }
        vec3 _2868 = pass_TEXCOORD0 - mistEye;
        float _2872 = dot(_2868, mistAhead.xyz);
        vec2 _2886 = vec2(0.5) + ((vec2(dot(_2868, mistAcross.xyz), dot(_2868, mistUpward.xyz)) * 0.5) / vec2(max(_2872, 9.9999997473787516355514526367188e-05)));
        float _2894 = sqrt(clamp(_2872 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2897 = floor(_2894 + (-0.5));
        float _2898 = (_2894 - 1.0) - _2897;
        float _2899 = _2897 - 1.0;
        vec4 _2924;
        do
        {
            if (_2899 < 0.0)
            {
                _2924 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2914 = mistTile.xy * 0.5;
            _2924 = textureLod(mistMap, (vec2(_2899 - mistTile.z * trunc(_2899 / mistTile.z), floor(_2899 / mistTile.z)) + clamp(_2886, _2914, vec2(1.0) - _2914)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2925 = 0.5 - _2898;
        float _2931 = min(_2897 + 1.0, mistUpward.w - 1.0);
        vec4 _2956;
        do
        {
            if (_2931 < 0.0)
            {
                _2956 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2946 = mistTile.xy * 0.5;
            _2956 = textureLod(mistMap, (vec2(_2931 - mistTile.z * trunc(_2931 / mistTile.z), floor(_2931 / mistTile.z)) + clamp(_2886, _2946, vec2(1.0) - _2946)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2957 = 0.5 + _2898;
        vec4 _2985;
        do
        {
            if (_2897 < 0.0)
            {
                _2985 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2975 = mistTile.xy * 0.5;
            _2985 = textureLod(mistMap, (vec2(_2897 - mistTile.z * trunc(_2897 / mistTile.z), floor(_2897 / mistTile.z)) + clamp(_2886, _2975, vec2(1.0) - _2975)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2990 = ((_2924 * ((0.5 * _2925) * _2925)) + (_2985 * (0.75 - (_2898 * _2898)))) + (_2956 * ((0.5 * _2957) * _2957));
        _2995 = (_2861 * _2990.w) + _2990.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2995, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
