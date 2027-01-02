// Made from lit_plain_mist_rooms_capsules.frag.hlsl by tools/build_shaders.py; edit that file instead. 8c28af8e49cb3cb2
vec3 _238;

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
uniform sampler2D texture3;
uniform sampler2D texture4;
uniform sampler2D texture2;
uniform sampler2D bakedMap;
uniform sampler2D reflectionMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2D texture5;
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
    vec4 _257 = texture(texture0, pass_TEXCOORD1);
    vec4 _262 = (_257 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _263 = _262.xyz;
    vec3 _268 = _263 * ((_263 * ((_263 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _273 = normalize(pass_TEXCOORD3);
    vec3 _277 = normalize(viewPos - pass_TEXCOORD0);
    float _290;
    if ((surfaceMaps & 1) != 0)
    {
        _290 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _290 = surfaceNumbers.x;
    }
    float _301;
    if ((surfaceMaps & 4) != 0)
    {
        _301 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _301 = surfaceNumbers.y;
    }
    float _311;
    if ((surfaceMaps & 8) != 0)
    {
        _311 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _311 = 1.0;
    }
    vec3 _363;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _326 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _327 = dFdx(pass_TEXCOORD1);
        vec2 _328 = dFdy(pass_TEXCOORD1);
        vec3 _329 = dFdx(pass_TEXCOORD0);
        vec3 _331 = cross(dFdy(pass_TEXCOORD0), _273);
        vec3 _332 = cross(_273, _329);
        vec3 _337 = (_331 * _327.x) + (_332 * _328.x);
        vec3 _342 = (_331 * _327.y) + (_332 * _328.y);
        float _351 = inversesqrt(max(max(dot(_337, _337), dot(_342, _342)), 9.9999996826552253889678874634872e-21)) * ((dot(_329, _331) < 0.0) ? (-1.0) : 1.0);
        _363 = normalize((((_337 * _351) * _326.x) - ((_342 * _351) * _326.y)) + (_273 * _326.z));
    }
    else
    {
        _363 = _273;
    }
    vec3 _411;
    float _412;
    if (surfaceWetness > 0.0)
    {
        vec3 _369 = pass_TEXCOORD0 * 9.0;
        float _370 = _369.x;
        float _371 = _369.z;
        float _379 = _369.y;
        float _404 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_370 + (2.099999904632568359375 * sin(_371 * 0.699999988079071044921875))) + sin((_371 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_370 * 0.800000011920928955078125) + _379)))) + (0.5 * sin(((_370 + _371) * 2.900000095367431640625) + (_379 * 2.0)))) * 0.01200000010430812835693359375)));
        _411 = _268 * mix(1.0, 0.5, _404 * (1.0 - _290));
        _412 = mix(_301, min(_301, 0.180000007152557373046875), _404);
    }
    else
    {
        _411 = _268;
        _412 = _301;
    }
    float _413 = clamp(_412, 0.07999999821186065673828125, 1.0);
    vec3 _414 = dFdx(_363);
    vec3 _415 = dFdy(_363);
    float _420 = _413 * _413;
    float _426 = sqrt(sqrt(clamp((_420 * _420) + min(0.25 * (dot(_414, _414) + dot(_415, _415)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _428 = _411 * (1.0 - _290);
    vec3 _435 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _411, vec3(_290));
    vec3 _440 = normalize(sunDirection);
    float _441 = _426 * _426;
    float _442 = max(_441, 0.02999999932944774627685546875);
    vec3 _443 = _363 * _363;
    float _449 = _443.x;
    float _456 = _443.y;
    float _464 = _443.z;
    vec3 _467 = (((ambientCube[int(_363.x < 0.0)] * _449) + (ambientCube[(_363.y < 0.0) ? 3 : 2] * _456)) + (ambientCube[(_363.z < 0.0) ? 5 : 4] * _464)).xyz;
    float _515;
    vec3 _516;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _476 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _481 = _273 * _273;
        vec3 _509 = ((_476 * _476) * bakedRange) * clamp(_467 / max((((ambientCube[int(_273.x < 0.0)] * _481.x) + (ambientCube[(_273.y < 0.0) ? 3 : 2] * _481.y)) + (ambientCube[(_273.z < 0.0) ? 5 : 4] * _481.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _515 = clamp(dot(_509, vec3(0.333000004291534423828125)) / max(dot(_467, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _516 = _509;
    }
    else
    {
        _515 = 1.0;
        _516 = _467;
    }
    vec3 _522 = reflect(-_277, _363);
    vec4 _524 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _426) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _525 = _524.x;
    vec2 _535 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_525 * _525, exp2((-9.27999973297119140625) * max(dot(_363, _277), 0.001000000047497451305389404296875))) * _525) + _524.y)) + _524.zw;
    float _546;
    _546 = 0.0;
    float _547;
    int _549 = 0;
    for (;;)
    {
        bool _559;
        if (_549 < 16)
        {
            _559 = _549 < capsuleCount;
        }
        else
        {
            _559 = false;
        }
        if (_559)
        {
            vec3 _564 = capsuleBodies[_549].xyz - pass_TEXCOORD0;
            if (dot(_564, _564) > (capsuleBodies[_549].w * capsuleBodies[_549].w))
            {
                _547 = _546;
                int _550 = _549 + 1;
                _546 = _547;
                _549 = _550;
                continue;
            }
            int _574 = int(capsuleParts[_549].x);
            int _577 = int(capsuleParts[_549].y);
            float _579;
            _579 = _546;
            float _580;
            int _582 = _574;
            for (;;)
            {
                bool _591;
                if (_582 < (_574 + _577))
                {
                    _591 = _582 < 96;
                }
                else
                {
                    _591 = false;
                }
                if (_591)
                {
                    vec3 _601 = ((capsuleFrom[_582].xyz + capsuleTo[_582].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_601, _601) < (capsuleTo[_582].w * capsuleTo[_582].w))
                    {
                        vec3 _610 = capsuleFrom[_582].xyz - pass_TEXCOORD0;
                        vec3 _611 = capsuleTo[_582].xyz - pass_TEXCOORD0;
                        vec3 _612 = _611 - _610;
                        float _614 = max(dot(_612, _612), 9.9999999392252902907785028219223e-09);
                        float _617 = (-dot(_610, _612)) / _614;
                        vec3 _620 = _610 + (_612 * clamp(_617, 0.0, 1.0));
                        float _622 = max(length(_620), capsuleFrom[_582].w);
                        float _627 = inversesqrt(_614);
                        vec3 _628 = _612 * _627;
                        float _630 = max(length(_610), capsuleFrom[_582].w);
                        float _632 = max(length(_611), capsuleFrom[_582].w);
                        float _658 = capsuleTo[_582].w - ((0.5 * _614) * _627);
                        _580 = _579 + ((clamp((((dot(_363, _610) / _630) + (dot(_363, _611) / _632)) + ((2.0 * dot(_363, _620)) / _622)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _622) * _622) / max(_658 * _658, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_582].w * capsuleFrom[_582].w) / (_622 * _622)) + (((0.6366198062896728515625 * capsuleFrom[_582].w) / max(length(_610 + (_612 * _617)), capsuleFrom[_582].w)) * abs((dot(_611, _628) / _632) - (dot(_610, _628) / _630)))));
                    }
                    else
                    {
                        _580 = _579;
                    }
                    _579 = _580;
                    _582++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _547 = _579;
            int _550 = _549 + 1;
            _546 = _547;
            _549 = _550;
            continue;
        }
        else
        {
            break;
        }
    }
    float _672 = _311 * exp(-_546);
    vec3 _871;
    do
    {
        vec3 _818;
        bool _819;
        int _677 = 0;
        for (;;)
        {
            bool _688;
            if (_677 < 4)
            {
                _688 = _677 < roomCount;
            }
            else
            {
                _688 = false;
            }
            if (_688)
            {
                bool _704;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_677].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _704 = all(lessThan(pass_TEXCOORD0, roomHigh[_677].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _704 = false;
                }
                if (_704)
                {
                    float _711 = _522.x;
                    float _718;
                    if (_711 < 0.0)
                    {
                        _718 = min(_711, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _718 = max(_711, 9.9999997473787516355514526367188e-06);
                    }
                    float _719 = _522.y;
                    float _726;
                    if (_719 < 0.0)
                    {
                        _726 = min(_719, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _726 = max(_719, 9.9999997473787516355514526367188e-06);
                    }
                    float _727 = _522.z;
                    float _734;
                    if (_727 < 0.0)
                    {
                        _734 = min(_727, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _734 = max(_727, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _735 = vec3(_718, _726, _734);
                    vec3 _743 = max((roomLow[_677].xyz - pass_TEXCOORD0) / _735, (roomHigh[_677].xyz - pass_TEXCOORD0) / _735);
                    vec3 _756 = normalize((pass_TEXCOORD0 + (_735 * max(min(_743.x, min(_743.y, _743.z)), 0.0))) - roomPlace[_677].xyz);
                    float _760 = exp2(-floor((clamp((_426 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _766 = reflectionSize * _760;
                    vec3 _776 = _756 / vec3((abs(_756.x) + abs(_756.y)) + abs(_756.z));
                    vec2 _794;
                    if (_776.y >= 0.0)
                    {
                        _794 = _776.xz;
                    }
                    else
                    {
                        _794 = (vec2(1.0) - abs(_776.zx)) * vec2((_776.x < 0.0) ? (-1.0) : 1.0, (_776.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _818 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _760), float(_677)) + ((((((_794 * 0.5) + vec2(0.5)) * (_766 - 2.0)) + vec2(1.0)) / vec2(_766)) * _760)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _515, clamp(_426 * 2.0, 0.0, 1.0));
                    _819 = true;
                    break;
                }
                _677++;
                continue;
            }
            else
            {
                _818 = _238;
                _819 = false;
                break;
            }
        }
        if (_819)
        {
            _871 = _818;
            break;
        }
        vec3 _869;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _828 = _522 * _522;
                _869 = (((ambientCube[int(_522.x < 0.0)] * _828.x) + (ambientCube[(_522.y < 0.0) ? 3 : 2] * _828.y)) + (ambientCube[(_522.z < 0.0) ? 5 : 4] * _828.z)).xyz;
                break;
            }
            float _857 = _522.y;
            _869 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_857, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _441, 0.0199999995529651641845703125 + _441, _857)));
            break;
        } while(false);
        _871 = _869 * _515;
        break;
    } while(false);
    vec3 _874 = (((_516 * (1.0 + surfaceMoreSky)) * _428) + (_871 * ((_435 * _535.x) + vec3(_535.y * clamp(50.0 * _435.y, 0.0, 1.0))))) * _672;
    vec3 _906;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _880 = -_363;
        _906 = _874 + ((((((ambientCube[int(_880.x < 0.0)] * _449) + (ambientCube[(_880.y < 0.0) ? 3 : 2] * _456)) + (ambientCube[(_880.z < 0.0) ? 5 : 4] * _464)).xyz * surfaceGlow.w) * _428) * _672);
    }
    else
    {
        _906 = _874;
    }
    vec3 _1397;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _921;
        int _925;
        float _1152;
        do
        {
            _921 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _922 = dFdx(_921);
            vec3 _923 = dFdy(_921);
            _925 = shadowsEnabled;
            if (_925 == 0)
            {
                _1152 = 0.0;
                break;
            }
            float _929 = dot(_273, _440);
            if (_929 <= 0.0)
            {
                _1152 = 1.0;
                break;
            }
            if (_921.z > 1.0)
            {
                _1152 = 0.0;
                break;
            }
            float _940 = 1.0 - (32.0 * shadowTexel);
            vec2 _944 = _921.xy - vec2(0.5);
            vec2 _949 = abs((_944 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _953 = max(_949.x, _949.y) * 2.0;
            bool _960;
            if (_953 >= _940)
            {
                _960 = shadowCount > 1;
            }
            else
            {
                _960 = false;
            }
            int _961 = int(_960);
            bool _962 = false;
            bool _963 = true;
            float _979;
            if (!_960)
            {
                _979 = _953;
            }
            else
            {
                vec2 _974 = abs((_944 * shadowAreas[1].x) + shadowAreas[1].yz);
                _979 = max(_974.x, _974.y) * 2.0;
            }
            if (_979 >= _940)
            {
                _1152 = 0.0;
                break;
            }
            float _988 = _922.x;
            float _989 = _923.y;
            float _991 = _922.y;
            float _992 = _923.x;
            float _995 = _922.z;
            float _997 = _923.z;
            vec3 _1027 = vec3(_922.xy * shadowAreas[_961].x, _995);
            vec3 _1032 = vec3(_923.xy * shadowAreas[_961].x, _997);
            int _1035 = 0;
            int _1036 = 0;
            float _1042 = shadowTexel * 0.75;
            float _1043 = _921.z - ((shadowTexelDepth / shadowAreas[_961].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_929 * _929, 1.0)) / _929, ((length(vec2((_995 * _989) - (_991 * _997), (_988 * _997) - (_995 * _992))) / max(abs((_988 * _989) - (_991 * _992)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1049 = abs(_1027.xy) + abs(_1032.xy);
            float _1053 = max(max(_1049.x, _1049.y), 1.0000000116860974230803549289703e-07);
            float _1056 = min(1.0, (10.0 * shadowTexel) / _1053);
            float _1057 = 0.560000002384185791015625 * _1056;
            vec3 _1058 = _1027 * _1057;
            float _1059 = 0.189999997615814208984375 * _1056;
            vec3 _1060 = _1027 * _1059;
            vec3 _1061 = _1032 * _1057;
            vec3 _1062 = _1032 * _1059;
            float _1064 = shadowTexel * (-0.75);
            vec3 _1066 = (_1060 + _1061) + vec3(_1064, _1064, 0.0);
            vec2 _1070 = vec2(float(_961 - 2 * (_961 / 2)), 0.0) + vec3(((_944 * shadowAreas[_961].x) + vec2(0.5)) + shadowAreas[_961].yz, _1043).xy;
            vec3 _1083 = (_1058 - _1062) + vec3(_1042, _1064, 0.0);
            vec3 _1097 = (_1062 - _1058) + vec3(_1064, _1042, 0.0);
            vec3 _1111 = (vec3(_1042, _1042, 0.0) - _1060) - _1061;
            float _1124 = 2.5 * shadowTexel;
            float _1135 = clamp(((((((textureLod(shadowMap, vec3((_1070 + _1066.xy) * shadowSpace, _1043 + min(_1066.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1070 + _1083.xy) * shadowSpace, _1043 + min(_1083.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1070 + _1097.xy) * shadowSpace, _1043 + min(_1097.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1070 + _1111.xy) * shadowSpace, _1043 + min(_1111.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1124 / clamp(1.5 * _1053, shadowTexel * 0.3125, _1124), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1136 = 2;
            int _1137 = 1;
            float _1151;
            if ((_960 ? 2 : 1) < shadowCount)
            {
                _1151 = 1.0 - _1135;
            }
            else
            {
                _1151 = (1.0 - _1135) * clamp((_940 - _979) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1152 = _1151;
            break;
        } while(false);
        float _1153 = 1.0 - _1152;
        bool _1160;
        if (_925 != 0)
        {
            _1160 = shadowCount == 0;
        }
        else
        {
            _1160 = true;
        }
        bool _1166;
        if (!_1160)
        {
            _1166 = _921.z > 1.0;
        }
        else
        {
            _1166 = true;
        }
        bool _1191;
        if (!_1166)
        {
            int _1172 = shadowCount - 1;
            vec2 _1181 = abs(((_921.xy - vec2(0.5)) * shadowAreas[_1172].x) + shadowAreas[_1172].yz);
            _1191 = (max(_1181.x, _1181.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1191 = true;
        }
        float _1315;
        if (_1191)
        {
            float _1197 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1199;
            _1199 = 1.0;
            float _1200;
            int _1202 = 0;
            for (;;)
            {
                bool _1212;
                if (_1202 < 16)
                {
                    _1212 = _1202 < capsuleCount;
                }
                else
                {
                    _1212 = false;
                }
                if (_1212)
                {
                    vec3 _1217 = capsuleBodies[_1202].xyz - pass_TEXCOORD0;
                    vec3 _1221 = _1217 - (_440 * clamp(dot(_1217, _440), 0.0, 10000.0));
                    if (dot(_1221, _1221) > (capsuleParts[_1202].z * capsuleParts[_1202].z))
                    {
                        _1200 = _1199;
                        int _1203 = _1202 + 1;
                        _1199 = _1200;
                        _1202 = _1203;
                        continue;
                    }
                    int _1231 = int(capsuleParts[_1202].x);
                    int _1234 = int(capsuleParts[_1202].y);
                    float _1236;
                    _1236 = _1199;
                    float _1237;
                    int _1239 = _1231;
                    for (;;)
                    {
                        bool _1248;
                        if (_1239 < (_1231 + _1234))
                        {
                            _1248 = _1239 < 96;
                        }
                        else
                        {
                            _1248 = false;
                        }
                        if (_1248)
                        {
                            float _1313;
                            do
                            {
                                vec3 _1256 = capsuleFrom[_1239].xyz - pass_TEXCOORD0;
                                vec3 _1260 = capsuleTo[_1239].xyz - capsuleFrom[_1239].xyz;
                                float _1262 = max(dot(_1260, _1260), 9.9999999392252902907785028219223e-09);
                                float _1263 = dot(_440, _1260);
                                float _1265 = dot(_1260, _1256);
                                float _1267 = _1262 - (_1263 * _1263);
                                vec3 _1272 = _1256 + (_1260 * clamp((-_1265) / _1262, 0.0, 1.0));
                                if (dot(_1272, _1272) < ((2.25 * capsuleFrom[_1239].w) * capsuleFrom[_1239].w))
                                {
                                    _1313 = 1.0;
                                    break;
                                }
                                float _1288;
                                if (_1267 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1288 = clamp(((dot(_440, _1256) * _1262) - (_1263 * _1265)) / _1267, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1288 = 0.0;
                                }
                                vec3 _1294 = _1256 + (_1260 * clamp(((_1263 * _1288) - _1265) / _1262, 0.0, 1.0));
                                float _1296 = clamp(dot(_440, _1294), 0.0, 10000.0);
                                float _1297 = max(_1296, capsuleFrom[_1239].w);
                                float _1301 = length(_1294 - (_440 * _1296)) / _1297;
                                float _1302 = capsuleFrom[_1239].w / _1297;
                                _1313 = 1.0 - clamp((min(_1301 + _1302, _1197) - max(_1301 - _1302, -_1197)) / (2.0 * _1197), 0.0, 1.0);
                                break;
                            } while(false);
                            _1237 = _1236 * _1313;
                            _1236 = _1237;
                            _1239++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1200 = _1236;
                    int _1203 = _1202 + 1;
                    _1199 = _1200;
                    _1202 = _1203;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1315 = _1153 * _1199;
        }
        else
        {
            _1315 = _1153;
        }
        float _1316 = dot(_363, _440);
        vec3 _1319 = normalize(_440 + _277);
        vec3 _1320 = cross(_363, _1319);
        float _1322 = clamp(dot(_440, _1319), 0.0, 1.0);
        float _1325 = clamp(dot(_363, _1319), 0.0, 1.0) * _442;
        float _1329 = _442 / (dot(_1320, _1320) + (_1325 * _1325));
        float _1393;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1393 = 1.0;
                break;
            }
            vec2 _1370 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1372 = abs(_1370 - vec2(0.5));
            _1393 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1370, 0.0).x, clamp((0.5 - max(_1372.x, _1372.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1397 = _906 + ((((sunColor * clamp(_1316, 0.0, 1.0)) * (_428 + (_435 * min((_1329 * _1329) / (max(_1322 * _1322, 0.100000001490116119384765625) * ((_442 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _428) * (surfaceGlow.w * clamp(-_1316, 0.0, 1.0)))) * (_1315 * _1393));
    }
    else
    {
        _1397 = _906;
    }
    vec3 _1399;
    _1399 = _1397;
    vec3 _1400;
    int _1402 = 0;
    for (;;)
    {
        bool _1412;
        if (_1402 < 32)
        {
            _1412 = _1402 < lightCount;
        }
        else
        {
            _1412 = false;
        }
        if (_1412)
        {
            vec3 _1417 = lightPlace[_1402].xyz - pass_TEXCOORD0;
            float _1418 = dot(_1417, _1417);
            float _1421 = lightPlace[_1402].w * lightPlace[_1402].w;
            if (_1418 < _1421)
            {
                int _1433 = int(lightColor[_1402].w) & 3;
                vec3 _1446;
                if (_1433 >= 2)
                {
                    _1446 = _1417 + (lightSide[_1402].xyz * clamp((-dot(_1417, lightSide[_1402].xyz)) / max(dot(lightSide[_1402].xyz, lightSide[_1402].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1446 = _1417;
                }
                float _1447 = dot(_1446, _1446);
                vec3 _1450 = _1446 * inversesqrt(max(_1447, 9.9999999747524270787835121154785e-07));
                float _1451 = _1418 / _1421;
                float _1454 = clamp(1.0 - (_1451 * _1451), 0.0, 1.0);
                float _1460 = (_1454 * _1454) / max(_1447, max(lightAim[_1402].w * lightAim[_1402].w, 0.00999999977648258209228515625));
                float _1484;
                if (_1433 == 1)
                {
                    float _1472 = clamp((dot(-_1450, lightAim[_1402].xyz) - lightSide[_1402].x) * lightSide[_1402].y, 0.0, 1.0);
                    _1484 = _1460 * (_1472 * _1472);
                }
                else
                {
                    float _1483;
                    if (_1433 == 2)
                    {
                        _1483 = _1460 * clamp(-dot(_1450, lightAim[_1402].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1483 = _1460;
                    }
                    _1484 = _1483;
                }
                bvec3 _1493 = bvec3((int(lightColor[_1402].w) & 64) != 0);
                vec3 _1498 = normalize(_1450 + _277);
                vec3 _1499 = cross(_363, _1498);
                float _1501 = clamp(dot(_1450, _1498), 0.0, 1.0);
                float _1504 = clamp(dot(_363, _1498), 0.0, 1.0) * _442;
                float _1508 = _442 / (dot(_1499, _1499) + (_1504 * _1504));
                vec3 _1520 = (min(lightColor[_1402].xyz * _1484, vec3(1000.0)) * clamp(dot(_363, _1450), 0.0, 1.0)) * (vec3(_1493.x ? vec3(0.0).x : _428.x, _1493.y ? vec3(0.0).y : _428.y, _1493.z ? vec3(0.0).z : _428.z) + (_435 * min((_1508 * _1508) / (max(_1501 * _1501, 0.100000001490116119384765625) * ((_442 * 4.0) + 2.0)), 64.0)));
                bool _1526;
                if (lightColor[_1402].w >= 128.0)
                {
                    _1526 = any(greaterThan(_1520, vec3(0.0)));
                }
                else
                {
                    _1526 = false;
                }
                vec3 _1655;
                if (_1526)
                {
                    float _1530 = max(length(_1417), 0.001000000047497451305389404296875);
                    vec3 _1532 = _1417 / vec3(_1530);
                    float _1537 = max(max(lightAim[_1402].w, 0.0199999995529651641845703125) / _1530, 0.00200000009499490261077880859375);
                    float _1539;
                    _1539 = 1.0;
                    float _1540;
                    int _1542 = 0;
                    for (;;)
                    {
                        bool _1552;
                        if (_1542 < 16)
                        {
                            _1552 = _1542 < capsuleCount;
                        }
                        else
                        {
                            _1552 = false;
                        }
                        if (_1552)
                        {
                            vec3 _1557 = capsuleBodies[_1542].xyz - pass_TEXCOORD0;
                            vec3 _1561 = _1557 - (_1532 * clamp(dot(_1557, _1532), 0.0, _1530));
                            if (dot(_1561, _1561) > (capsuleParts[_1542].z * capsuleParts[_1542].z))
                            {
                                _1540 = _1539;
                                int _1543 = _1542 + 1;
                                _1539 = _1540;
                                _1542 = _1543;
                                continue;
                            }
                            int _1571 = int(capsuleParts[_1542].x);
                            int _1574 = int(capsuleParts[_1542].y);
                            float _1576;
                            _1576 = _1539;
                            float _1577;
                            int _1579 = _1571;
                            for (;;)
                            {
                                bool _1588;
                                if (_1579 < (_1571 + _1574))
                                {
                                    _1588 = _1579 < 96;
                                }
                                else
                                {
                                    _1588 = false;
                                }
                                if (_1588)
                                {
                                    float _1653;
                                    do
                                    {
                                        vec3 _1596 = capsuleFrom[_1579].xyz - pass_TEXCOORD0;
                                        vec3 _1600 = capsuleTo[_1579].xyz - capsuleFrom[_1579].xyz;
                                        float _1602 = max(dot(_1600, _1600), 9.9999999392252902907785028219223e-09);
                                        float _1603 = dot(_1532, _1600);
                                        float _1605 = dot(_1600, _1596);
                                        float _1607 = _1602 - (_1603 * _1603);
                                        vec3 _1612 = _1596 + (_1600 * clamp((-_1605) / _1602, 0.0, 1.0));
                                        if (dot(_1612, _1612) < ((2.25 * capsuleFrom[_1579].w) * capsuleFrom[_1579].w))
                                        {
                                            _1653 = 1.0;
                                            break;
                                        }
                                        float _1628;
                                        if (_1607 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1628 = clamp(((dot(_1532, _1596) * _1602) - (_1603 * _1605)) / _1607, 0.0, _1530);
                                        }
                                        else
                                        {
                                            _1628 = 0.0;
                                        }
                                        vec3 _1634 = _1596 + (_1600 * clamp(((_1603 * _1628) - _1605) / _1602, 0.0, 1.0));
                                        float _1636 = clamp(dot(_1532, _1634), 0.0, _1530);
                                        float _1637 = max(_1636, capsuleFrom[_1579].w);
                                        float _1641 = length(_1634 - (_1532 * _1636)) / _1637;
                                        float _1642 = capsuleFrom[_1579].w / _1637;
                                        _1653 = 1.0 - clamp((min(_1641 + _1642, _1537) - max(_1641 - _1642, -_1537)) / (2.0 * _1537), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1577 = _1576 * _1653;
                                    _1576 = _1577;
                                    _1579++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1540 = _1576;
                            int _1543 = _1542 + 1;
                            _1539 = _1540;
                            _1542 = _1543;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1655 = _1520 * _1539;
                }
                else
                {
                    _1655 = _1520;
                }
                _1400 = _1399 + _1655;
            }
            else
            {
                _1400 = _1399;
            }
            _1399 = _1400;
            _1402++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1675;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1668 = texture(texture5, pass_TEXCOORD1).xyz;
        _1675 = surfaceGlow.xyz * (_1668 * ((_1668 * ((_1668 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1675 = surfaceGlow.xyz;
    }
    vec3 _1679 = (_1399 + _1675) * exposure;
    vec3 _1752;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1752 = _1679;
            break;
        }
        vec3 _1687 = pass_TEXCOORD0 - viewPos;
        float _1689 = max(length(_1687), 0.001000000047497451305389404296875);
        float _1691 = dot(_1687, sunDirection) / _1689;
        float _1694 = airAhead * airAhead;
        float _1700 = inversesqrt(max((1.0 + _1694) - ((2.0 * airAhead) * _1691), 9.9999997473787516355514526367188e-05));
        float _1729 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1732 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1733 = _1732 - _1729;
        float _1747;
        if (abs(_1733) > 0.001000000047497451305389404296875)
        {
            _1747 = (exp(-_1729) - exp(-_1732)) / _1733;
        }
        else
        {
            _1747 = exp(-_1729);
        }
        _1752 = mix(((airEven * (1.0 + (_1691 * _1691))) + (airForward * ((((1.0 - _1694) * _1700) * _1700) * _1700))) + airAround, _1679, exp((-airHides) * (_1689 * _1747)));
        break;
    } while(false);
    vec3 _1790;
    if (isUnbounded != 0)
    {
        _1790 = _1752;
    }
    else
    {
        vec3 _1789;
        do
        {
            float _1765 = max(_1752.x, max(_1752.y, _1752.z));
            if (_1765 < 0.7599999904632568359375)
            {
                _1789 = _1752;
                break;
            }
            float _1771 = 1.0 - (0.0576000027358531951904296875 / (_1765 + (-0.519999980926513671875)));
            _1789 = mix(mix(vec3(_1771), (_1752 * _1771) / vec3(_1765), vec3(1.0 / ((0.1500000059604644775390625 * (_1765 - _1771)) + 1.0))), mix(_1752, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1752, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1752)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1790 = _1789;
    }
    bool _1795;
    vec3 _1813;
    do
    {
        _1795 = mistAhead.w <= 0.0;
        if (_1795)
        {
            _1813 = viewPos;
            break;
        }
        vec3 _1800 = pass_TEXCOORD0 - mistEye;
        _1813 = mistEye + (_1800 * min(1.0 / max(dot(_1800, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1885;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1885 = _1790;
            break;
        }
        vec3 _1821 = pass_TEXCOORD0 - _1813;
        float _1826 = sqrt(dot(_1821, _1821) * dot(sunDirection.xz, sunDirection.xz));
        float _1835;
        if (_1826 > 9.9999997473787516355514526367188e-05)
        {
            _1835 = clamp(dot(_1821.xz, sunDirection.xz) / _1826, 0.0, 1.0);
        }
        else
        {
            _1835 = 0.0;
        }
        float _1862 = max((_1813.y - fogFloor) * fogThinning, -4.0);
        float _1865 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1866 = _1865 - _1862;
        float _1880;
        if (abs(_1866) > 0.001000000047497451305389404296875)
        {
            _1880 = (exp(-_1862) - exp(-_1865)) / _1866;
        }
        else
        {
            _1880 = exp(-_1862);
        }
        _1885 = mix(mix(fogColor, fogSunColor, vec3(_1835)) + (fogGlow * pow(clamp(dot(normalize(_1821), sunDirection), 0.0, 1.0), 12.0)), _1790, vec3(exp(((-fogThickness) * length(_1821)) * _1880)));
        break;
    } while(false);
    vec3 _2019;
    do
    {
        if (_1795)
        {
            _2019 = _1885;
            break;
        }
        vec3 _1892 = pass_TEXCOORD0 - mistEye;
        float _1896 = dot(_1892, mistAhead.xyz);
        vec2 _1910 = vec2(0.5) + ((vec2(dot(_1892, mistAcross.xyz), dot(_1892, mistUpward.xyz)) * 0.5) / vec2(max(_1896, 9.9999997473787516355514526367188e-05)));
        float _1918 = sqrt(clamp(_1896 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1921 = floor(_1918 + (-0.5));
        float _1922 = (_1918 - 1.0) - _1921;
        float _1923 = _1921 - 1.0;
        vec4 _1948;
        do
        {
            if (_1923 < 0.0)
            {
                _1948 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1938 = mistTile.xy * 0.5;
            _1948 = textureLod(mistMap, (vec2(_1923 - mistTile.z * trunc(_1923 / mistTile.z), floor(_1923 / mistTile.z)) + clamp(_1910, _1938, vec2(1.0) - _1938)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1949 = 0.5 - _1922;
        float _1955 = min(_1921 + 1.0, mistUpward.w - 1.0);
        vec4 _1980;
        do
        {
            if (_1955 < 0.0)
            {
                _1980 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1970 = mistTile.xy * 0.5;
            _1980 = textureLod(mistMap, (vec2(_1955 - mistTile.z * trunc(_1955 / mistTile.z), floor(_1955 / mistTile.z)) + clamp(_1910, _1970, vec2(1.0) - _1970)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1981 = 0.5 + _1922;
        vec4 _2009;
        do
        {
            if (_1921 < 0.0)
            {
                _2009 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1999 = mistTile.xy * 0.5;
            _2009 = textureLod(mistMap, (vec2(_1921 - mistTile.z * trunc(_1921 / mistTile.z), floor(_1921 / mistTile.z)) + clamp(_1910, _1999, vec2(1.0) - _1999)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2014 = ((_1948 * ((0.5 * _1949) * _1949)) + (_2009 * (0.75 - (_1922 * _1922)))) + (_1980 * ((0.5 * _1981) * _1981));
        _2019 = (_1885 * _2014.w) + _2014.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2019, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _262.w);
}
