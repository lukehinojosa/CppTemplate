// Made from lit_plain_mist_rooms_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. af3e1619e1e4d522
vec3 _279;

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
uniform sampler2D reflectionMap;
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
    float _1401 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _1329.y / _1383)), 1.0, _1386);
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
    vec3 _1876;
    do
    {
        vec3 _1823;
        bool _1824;
        int _1682 = 0;
        for (;;)
        {
            bool _1693;
            if (_1682 < 4)
            {
                _1693 = _1682 < roomCount;
            }
            else
            {
                _1693 = false;
            }
            if (_1693)
            {
                bool _1709;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_1682].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _1709 = all(lessThan(pass_TEXCOORD0, roomHigh[_1682].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _1709 = false;
                }
                if (_1709)
                {
                    float _1716 = _1655.x;
                    float _1723;
                    if (_1716 < 0.0)
                    {
                        _1723 = min(_1716, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1723 = max(_1716, 9.9999997473787516355514526367188e-06);
                    }
                    float _1724 = _1655.y;
                    float _1731;
                    if (_1724 < 0.0)
                    {
                        _1731 = min(_1724, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1731 = max(_1724, 9.9999997473787516355514526367188e-06);
                    }
                    float _1732 = _1655.z;
                    float _1739;
                    if (_1732 < 0.0)
                    {
                        _1739 = min(_1732, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1739 = max(_1732, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1740 = vec3(_1723, _1731, _1739);
                    vec3 _1748 = max((roomLow[_1682].xyz - pass_TEXCOORD0) / _1740, (roomHigh[_1682].xyz - pass_TEXCOORD0) / _1740);
                    vec3 _1761 = normalize((pass_TEXCOORD0 + (_1740 * max(min(_1748.x, min(_1748.y, _1748.z)), 0.0))) - roomPlace[_1682].xyz);
                    float _1765 = exp2(-floor((clamp((_1530 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1771 = reflectionSize * _1765;
                    vec3 _1781 = _1761 / vec3((abs(_1761.x) + abs(_1761.y)) + abs(_1761.z));
                    vec2 _1799;
                    if (_1781.y >= 0.0)
                    {
                        _1799 = _1781.xz;
                    }
                    else
                    {
                        _1799 = (vec2(1.0) - abs(_1781.zx)) * vec2((_1781.x < 0.0) ? (-1.0) : 1.0, (_1781.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1823 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1765), float(_1682)) + ((((((_1799 * 0.5) + vec2(0.5)) * (_1771 - 2.0)) + vec2(1.0)) / vec2(_1771)) * _1765)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _1617, clamp(_1530 * 2.0, 0.0, 1.0));
                    _1824 = true;
                    break;
                }
                _1682++;
                continue;
            }
            else
            {
                _1823 = _279;
                _1824 = false;
                break;
            }
        }
        if (_1824)
        {
            _1876 = _1823;
            break;
        }
        vec3 _1874;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1833 = _1655 * _1655;
                _1874 = (((ambientCube[int(_1655.x < 0.0)] * _1833.x) + (ambientCube[(_1655.y < 0.0) ? 3 : 2] * _1833.y)) + (ambientCube[(_1655.z < 0.0) ? 5 : 4] * _1833.z)).xyz;
                break;
            }
            float _1862 = _1655.y;
            _1874 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1862, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1546, 0.0199999995529651641845703125 + _1546, _1862)));
            break;
        } while(false);
        _1876 = _1874 * _1617;
        break;
    } while(false);
    vec3 _1879 = ((((_1618 * (1.0 + (surfaceMoreSky + (_1386 * paintLook.z)))) + (_1648 * (_1386 * paintLook.w))) * _1532) + (_1876 * ((_1540 * _1668.x) + vec3(_1668.y * clamp(50.0 * _1540.y, 0.0, 1.0))))) * _1401;
    vec3 _1889;
    if (surfaceGlow.w > 0.0)
    {
        _1889 = _1879 + (((_1648 * surfaceGlow.w) * _1532) * _1401);
    }
    else
    {
        _1889 = _1879;
    }
    vec3 _2231;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _2138;
        do
        {
            vec3 _1904 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1905 = dFdx(_1904);
            vec3 _1906 = dFdy(_1904);
            if (shadowsEnabled == 0)
            {
                _2138 = 0.0;
                break;
            }
            float _1912 = dot(_315, _1545);
            if (_1912 <= 0.0)
            {
                _2138 = 1.0;
                break;
            }
            float _1916 = _1904.z;
            if (_1916 > 1.0)
            {
                _2138 = 0.0;
                break;
            }
            float _1923 = 1.0 - (32.0 * shadowTexel);
            vec2 _1927 = _1904.xy - vec2(0.5);
            vec2 _1932 = abs((_1927 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1936 = max(_1932.x, _1932.y) * 2.0;
            bool _1943;
            if (_1936 >= _1923)
            {
                _1943 = shadowCount > 1;
            }
            else
            {
                _1943 = false;
            }
            int _1944 = int(_1943);
            bool _1945 = false;
            bool _1946 = true;
            float _1962;
            if (!_1943)
            {
                _1962 = _1936;
            }
            else
            {
                vec2 _1957 = abs((_1927 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1962 = max(_1957.x, _1957.y) * 2.0;
            }
            if (_1962 >= _1923)
            {
                _2138 = 0.0;
                break;
            }
            float _1970 = sqrt(1.0 - min(_1912 * _1912, 1.0)) / _1912;
            float _1971 = _1905.x;
            float _1972 = _1906.y;
            float _1974 = _1905.y;
            float _1975 = _1906.x;
            float _1978 = _1905.z;
            float _1980 = _1906.z;
            vec3 _2013 = vec3(_1905.xy * shadowAreas[_1944].x, _1978);
            vec3 _2018 = vec3(_1906.xy * shadowAreas[_1944].x, _1980);
            int _2021 = 0;
            int _2022 = 0;
            float _2028 = shadowTexel * 0.75;
            float _2029 = _1916 - ((shadowTexelDepth / shadowAreas[_1944].x) * (1.0 + (2.5 * min(max(_1970, min(((length(vec2((_1978 * _1972) - (_1974 * _1980), (_1971 * _1980) - (_1978 * _1975))) / max(abs((_1971 * _1972) - (_1974 * _1975)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth, (_1970 * 1.5) + 1.0)), 5.0))));
            vec2 _2035 = abs(_2013.xy) + abs(_2018.xy);
            float _2039 = max(max(_2035.x, _2035.y), 1.0000000116860974230803549289703e-07);
            float _2042 = min(1.0, (10.0 * shadowTexel) / _2039);
            float _2043 = 0.560000002384185791015625 * _2042;
            vec3 _2044 = _2013 * _2043;
            float _2045 = 0.189999997615814208984375 * _2042;
            vec3 _2046 = _2013 * _2045;
            vec3 _2047 = _2018 * _2043;
            vec3 _2048 = _2018 * _2045;
            float _2050 = shadowTexel * (-0.75);
            vec3 _2052 = (_2046 + _2047) + vec3(_2050, _2050, 0.0);
            vec2 _2056 = vec2(float(_1944 - 2 * (_1944 / 2)), 0.0) + vec3(((_1927 * shadowAreas[_1944].x) + vec2(0.5)) + shadowAreas[_1944].yz, _2029).xy;
            vec3 _2069 = (_2044 - _2048) + vec3(_2028, _2050, 0.0);
            vec3 _2083 = (_2048 - _2044) + vec3(_2050, _2028, 0.0);
            vec3 _2097 = (vec3(_2028, _2028, 0.0) - _2046) - _2047;
            float _2110 = 2.5 * shadowTexel;
            float _2121 = clamp(((((((textureLod(shadowMap, vec3((_2056 + _2052.xy) * shadowSpace, _2029 + min(_2052.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2056 + _2069.xy) * shadowSpace, _2029 + min(_2069.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2056 + _2083.xy) * shadowSpace, _2029 + min(_2083.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2056 + _2097.xy) * shadowSpace, _2029 + min(_2097.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2110 / clamp(1.5 * _2039, shadowTexel * 0.3125, _2110), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _2122 = 2;
            int _2123 = 1;
            float _2137;
            if ((_1943 ? 2 : 1) < shadowCount)
            {
                _2137 = 1.0 - _2121;
            }
            else
            {
                _2137 = (1.0 - _2121) * clamp((_1923 - _1962) * 8.3333339691162109375, 0.0, 1.0);
            }
            _2138 = _2137;
            break;
        } while(false);
        float _2143 = max(min(0.20000000298023223876953125, _1545.y * 0.800000011920928955078125), 0.004999999888241291046142578125);
        float _2151 = dot(_1392, _1545);
        vec3 _2154 = normalize(_1545 + _1454);
        vec3 _2155 = cross(_1392, _2154);
        float _2157 = clamp(dot(_1545, _2154), 0.0, 1.0);
        float _2160 = clamp(dot(_1392, _2154), 0.0, 1.0) * _1547;
        float _2164 = _1547 / (dot(_2155, _2155) + (_2160 * _2160));
        float _2227;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2227 = 1.0;
                break;
            }
            vec2 _2204 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2206 = abs(_2204 - vec2(0.5));
            _2227 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2204, 0.0).x, clamp((0.5 - max(_2206.x, _2206.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2231 = _1889 + ((((sunColor * clamp(_2151, 0.0, 1.0)) * (_1532 + (_1540 * min((_2164 * _2164) / (max(_2157 * _2157, 0.100000001490116119384765625) * ((_1547 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _1532) * (surfaceGlow.w * clamp(-_2151, 0.0, 1.0)))) * (((1.0 - _2138) * (smoothstep(0.0, _2143, dot(_315, _1545)) * smoothstep(0.0, _2143 * 0.5, dot(normalize(_325), _1545)))) * _2227));
    }
    else
    {
        _2231 = _1889;
    }
    vec3 _2233;
    _2233 = _2231;
    vec3 _2234;
    int _2236 = 0;
    for (;;)
    {
        bool _2246;
        if (_2236 < 32)
        {
            _2246 = _2236 < lightCount;
        }
        else
        {
            _2246 = false;
        }
        if (_2246)
        {
            vec3 _2251 = lightPlace[_2236].xyz - pass_TEXCOORD0;
            float _2252 = dot(_2251, _2251);
            float _2255 = lightPlace[_2236].w * lightPlace[_2236].w;
            if (_2252 < _2255)
            {
                int _2267 = int(lightColor[_2236].w) & 3;
                vec3 _2280;
                if (_2267 >= 2)
                {
                    _2280 = _2251 + (lightSide[_2236].xyz * clamp((-dot(_2251, lightSide[_2236].xyz)) / max(dot(lightSide[_2236].xyz, lightSide[_2236].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _2280 = _2251;
                }
                float _2281 = dot(_2280, _2280);
                vec3 _2284 = _2280 * inversesqrt(max(_2281, 9.9999999747524270787835121154785e-07));
                float _2285 = _2252 / _2255;
                float _2288 = clamp(1.0 - (_2285 * _2285), 0.0, 1.0);
                float _2294 = (_2288 * _2288) / max(_2281, max(lightAim[_2236].w * lightAim[_2236].w, 0.00999999977648258209228515625));
                float _2318;
                if (_2267 == 1)
                {
                    float _2306 = clamp((dot(-_2284, lightAim[_2236].xyz) - lightSide[_2236].x) * lightSide[_2236].y, 0.0, 1.0);
                    _2318 = _2294 * (_2306 * _2306);
                }
                else
                {
                    float _2317;
                    if (_2267 == 2)
                    {
                        _2317 = _2294 * clamp(-dot(_2284, lightAim[_2236].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _2317 = _2294;
                    }
                    _2318 = _2317;
                }
                bvec3 _2327 = bvec3((int(lightColor[_2236].w) & 64) != 0);
                vec3 _2332 = normalize(_2284 + _1454);
                vec3 _2333 = cross(_1392, _2332);
                float _2335 = clamp(dot(_2284, _2332), 0.0, 1.0);
                float _2338 = clamp(dot(_1392, _2332), 0.0, 1.0) * _1547;
                float _2342 = _1547 / (dot(_2333, _2333) + (_2338 * _2338));
                _2234 = _2233 + ((min(lightColor[_2236].xyz * _2318, vec3(1000.0)) * clamp(dot(_1392, _2284), 0.0, 1.0)) * (vec3(_2327.x ? vec3(0.0).x : _1532.x, _2327.y ? vec3(0.0).y : _1532.y, _2327.z ? vec3(0.0).z : _1532.z) + (_1540 * min((_2342 * _2342) / (max(_2335 * _2335, 0.100000001490116119384765625) * ((_1547 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _2234 = _2233;
            }
            _2233 = _2234;
            _2236++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2374;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2367 = texture(texture5, pass_TEXCOORD1).xyz;
        _2374 = surfaceGlow.xyz * (_2367 * ((_2367 * ((_2367 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2374 = surfaceGlow.xyz;
    }
    vec3 _2378 = (_2233 + _2374) * exposure;
    vec3 _2451;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2451 = _2378;
            break;
        }
        vec3 _2386 = pass_TEXCOORD0 - viewPos;
        float _2388 = max(length(_2386), 0.001000000047497451305389404296875);
        float _2390 = dot(_2386, sunDirection) / _2388;
        float _2393 = airAhead * airAhead;
        float _2399 = inversesqrt(max((1.0 + _2393) - ((2.0 * airAhead) * _2390), 9.9999997473787516355514526367188e-05));
        float _2428 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2431 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2432 = _2431 - _2428;
        float _2446;
        if (abs(_2432) > 0.001000000047497451305389404296875)
        {
            _2446 = (exp(-_2428) - exp(-_2431)) / _2432;
        }
        else
        {
            _2446 = exp(-_2428);
        }
        _2451 = mix(((airEven * (1.0 + (_2390 * _2390))) + (airForward * ((((1.0 - _2393) * _2399) * _2399) * _2399))) + airAround, _2378, exp((-airHides) * (_2388 * _2446)));
        break;
    } while(false);
    vec3 _2489;
    if (isUnbounded != 0)
    {
        _2489 = _2451;
    }
    else
    {
        vec3 _2488;
        do
        {
            float _2464 = max(_2451.x, max(_2451.y, _2451.z));
            if (_2464 < 0.7599999904632568359375)
            {
                _2488 = _2451;
                break;
            }
            float _2470 = 1.0 - (0.0576000027358531951904296875 / (_2464 + (-0.519999980926513671875)));
            _2488 = mix(mix(vec3(_2470), (_2451 * _2470) / vec3(_2464), vec3(1.0 / ((0.1500000059604644775390625 * (_2464 - _2470)) + 1.0))), mix(_2451, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2451, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2451)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2489 = _2488;
    }
    bool _2494;
    vec3 _2512;
    do
    {
        _2494 = mistAhead.w <= 0.0;
        if (_2494)
        {
            _2512 = viewPos;
            break;
        }
        vec3 _2499 = pass_TEXCOORD0 - mistEye;
        _2512 = mistEye + (_2499 * min(1.0 / max(dot(_2499, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2584;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2584 = _2489;
            break;
        }
        vec3 _2520 = pass_TEXCOORD0 - _2512;
        float _2525 = sqrt(dot(_2520, _2520) * dot(sunDirection.xz, sunDirection.xz));
        float _2534;
        if (_2525 > 9.9999997473787516355514526367188e-05)
        {
            _2534 = clamp(dot(_2520.xz, sunDirection.xz) / _2525, 0.0, 1.0);
        }
        else
        {
            _2534 = 0.0;
        }
        float _2561 = max((_2512.y - fogFloor) * fogThinning, -4.0);
        float _2564 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2565 = _2564 - _2561;
        float _2579;
        if (abs(_2565) > 0.001000000047497451305389404296875)
        {
            _2579 = (exp(-_2561) - exp(-_2564)) / _2565;
        }
        else
        {
            _2579 = exp(-_2561);
        }
        _2584 = mix(mix(fogColor, fogSunColor, vec3(_2534)) + (fogGlow * pow(clamp(dot(normalize(_2520), sunDirection), 0.0, 1.0), 12.0)), _2489, vec3(exp(((-fogThickness) * length(_2520)) * _2579)));
        break;
    } while(false);
    vec3 _2718;
    do
    {
        if (_2494)
        {
            _2718 = _2584;
            break;
        }
        vec3 _2591 = pass_TEXCOORD0 - mistEye;
        float _2595 = dot(_2591, mistAhead.xyz);
        vec2 _2609 = vec2(0.5) + ((vec2(dot(_2591, mistAcross.xyz), dot(_2591, mistUpward.xyz)) * 0.5) / vec2(max(_2595, 9.9999997473787516355514526367188e-05)));
        float _2617 = sqrt(clamp(_2595 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2620 = floor(_2617 + (-0.5));
        float _2621 = (_2617 - 1.0) - _2620;
        float _2622 = _2620 - 1.0;
        vec4 _2647;
        do
        {
            if (_2622 < 0.0)
            {
                _2647 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2637 = mistTile.xy * 0.5;
            _2647 = textureLod(mistMap, (vec2(_2622 - mistTile.z * trunc(_2622 / mistTile.z), floor(_2622 / mistTile.z)) + clamp(_2609, _2637, vec2(1.0) - _2637)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2648 = 0.5 - _2621;
        float _2654 = min(_2620 + 1.0, mistUpward.w - 1.0);
        vec4 _2679;
        do
        {
            if (_2654 < 0.0)
            {
                _2679 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2669 = mistTile.xy * 0.5;
            _2679 = textureLod(mistMap, (vec2(_2654 - mistTile.z * trunc(_2654 / mistTile.z), floor(_2654 / mistTile.z)) + clamp(_2609, _2669, vec2(1.0) - _2669)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2680 = 0.5 + _2621;
        vec4 _2708;
        do
        {
            if (_2620 < 0.0)
            {
                _2708 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2698 = mistTile.xy * 0.5;
            _2708 = textureLod(mistMap, (vec2(_2620 - mistTile.z * trunc(_2620 / mistTile.z), floor(_2620 / mistTile.z)) + clamp(_2609, _2698, vec2(1.0) - _2698)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2713 = ((_2647 * ((0.5 * _2648) * _2648)) + (_2708 * (0.75 - (_2621 * _2621)))) + (_2679 * ((0.5 * _2680) * _2680));
        _2718 = (_2584 * _2713.w) + _2713.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2718, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
