// Made from lit_plain_rooms.frag.hlsl by tools/build_shaders.py; edit that file instead. d03318cb3b542870
vec3 _218;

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

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _236 = texture(texture0, pass_TEXCOORD1);
    vec4 _241 = (_236 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _242 = _241.xyz;
    vec3 _247 = _242 * ((_242 * ((_242 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _252 = normalize(pass_TEXCOORD3);
    vec3 _256 = normalize(viewPos - pass_TEXCOORD0);
    float _269;
    if ((surfaceMaps & 1) != 0)
    {
        _269 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _269 = surfaceNumbers.x;
    }
    float _280;
    if ((surfaceMaps & 4) != 0)
    {
        _280 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _280 = surfaceNumbers.y;
    }
    float _290;
    if ((surfaceMaps & 8) != 0)
    {
        _290 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _290 = 1.0;
    }
    vec3 _342;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _305 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _306 = dFdx(pass_TEXCOORD1);
        vec2 _307 = dFdy(pass_TEXCOORD1);
        vec3 _308 = dFdx(pass_TEXCOORD0);
        vec3 _310 = cross(dFdy(pass_TEXCOORD0), _252);
        vec3 _311 = cross(_252, _308);
        vec3 _316 = (_310 * _306.x) + (_311 * _307.x);
        vec3 _321 = (_310 * _306.y) + (_311 * _307.y);
        float _330 = inversesqrt(max(max(dot(_316, _316), dot(_321, _321)), 9.9999996826552253889678874634872e-21)) * ((dot(_308, _310) < 0.0) ? (-1.0) : 1.0);
        _342 = normalize((((_316 * _330) * _305.x) - ((_321 * _330) * _305.y)) + (_252 * _305.z));
    }
    else
    {
        _342 = _252;
    }
    vec3 _390;
    float _391;
    if (surfaceWetness > 0.0)
    {
        vec3 _348 = pass_TEXCOORD0 * 9.0;
        float _349 = _348.x;
        float _350 = _348.z;
        float _358 = _348.y;
        float _383 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_349 + (2.099999904632568359375 * sin(_350 * 0.699999988079071044921875))) + sin((_350 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_349 * 0.800000011920928955078125) + _358)))) + (0.5 * sin(((_349 + _350) * 2.900000095367431640625) + (_358 * 2.0)))) * 0.01200000010430812835693359375)));
        _390 = _247 * mix(1.0, 0.5, _383 * (1.0 - _269));
        _391 = mix(_280, min(_280, 0.180000007152557373046875), _383);
    }
    else
    {
        _390 = _247;
        _391 = _280;
    }
    float _392 = clamp(_391, 0.07999999821186065673828125, 1.0);
    vec3 _393 = dFdx(_342);
    vec3 _394 = dFdy(_342);
    float _399 = _392 * _392;
    float _405 = sqrt(sqrt(clamp((_399 * _399) + min(0.25 * (dot(_393, _393) + dot(_394, _394)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _407 = _390 * (1.0 - _269);
    vec3 _414 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _390, vec3(_269));
    vec3 _419 = normalize(sunDirection);
    float _420 = _405 * _405;
    float _421 = max(_420, 0.02999999932944774627685546875);
    vec3 _422 = _342 * _342;
    float _428 = _422.x;
    float _435 = _422.y;
    float _443 = _422.z;
    vec3 _446 = (((ambientCube[int(_342.x < 0.0)] * _428) + (ambientCube[(_342.y < 0.0) ? 3 : 2] * _435)) + (ambientCube[(_342.z < 0.0) ? 5 : 4] * _443)).xyz;
    float _494;
    vec3 _495;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _455 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _460 = _252 * _252;
        vec3 _488 = ((_455 * _455) * bakedRange) * clamp(_446 / max((((ambientCube[int(_252.x < 0.0)] * _460.x) + (ambientCube[(_252.y < 0.0) ? 3 : 2] * _460.y)) + (ambientCube[(_252.z < 0.0) ? 5 : 4] * _460.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _494 = clamp(dot(_488, vec3(0.333000004291534423828125)) / max(dot(_446, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _495 = _488;
    }
    else
    {
        _494 = 1.0;
        _495 = _446;
    }
    vec3 _501 = reflect(-_256, _342);
    vec4 _503 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _405) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _504 = _503.x;
    vec2 _514 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_504 * _504, exp2((-9.27999973297119140625) * max(dot(_342, _256), 0.001000000047497451305389404296875))) * _504) + _503.y)) + _503.zw;
    vec3 _722;
    do
    {
        vec3 _669;
        bool _670;
        int _528 = 0;
        for (;;)
        {
            bool _539;
            if (_528 < 4)
            {
                _539 = _528 < roomCount;
            }
            else
            {
                _539 = false;
            }
            if (_539)
            {
                bool _555;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_528].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _555 = all(lessThan(pass_TEXCOORD0, roomHigh[_528].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _555 = false;
                }
                if (_555)
                {
                    float _562 = _501.x;
                    float _569;
                    if (_562 < 0.0)
                    {
                        _569 = min(_562, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _569 = max(_562, 9.9999997473787516355514526367188e-06);
                    }
                    float _570 = _501.y;
                    float _577;
                    if (_570 < 0.0)
                    {
                        _577 = min(_570, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _577 = max(_570, 9.9999997473787516355514526367188e-06);
                    }
                    float _578 = _501.z;
                    float _585;
                    if (_578 < 0.0)
                    {
                        _585 = min(_578, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _585 = max(_578, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _586 = vec3(_569, _577, _585);
                    vec3 _594 = max((roomLow[_528].xyz - pass_TEXCOORD0) / _586, (roomHigh[_528].xyz - pass_TEXCOORD0) / _586);
                    vec3 _607 = normalize((pass_TEXCOORD0 + (_586 * max(min(_594.x, min(_594.y, _594.z)), 0.0))) - roomPlace[_528].xyz);
                    float _611 = exp2(-floor((clamp((_405 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _617 = reflectionSize * _611;
                    vec3 _627 = _607 / vec3((abs(_607.x) + abs(_607.y)) + abs(_607.z));
                    vec2 _645;
                    if (_627.y >= 0.0)
                    {
                        _645 = _627.xz;
                    }
                    else
                    {
                        _645 = (vec2(1.0) - abs(_627.zx)) * vec2((_627.x < 0.0) ? (-1.0) : 1.0, (_627.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _669 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _611), float(_528)) + ((((((_645 * 0.5) + vec2(0.5)) * (_617 - 2.0)) + vec2(1.0)) / vec2(_617)) * _611)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _494, clamp(_405 * 2.0, 0.0, 1.0));
                    _670 = true;
                    break;
                }
                _528++;
                continue;
            }
            else
            {
                _669 = _218;
                _670 = false;
                break;
            }
        }
        if (_670)
        {
            _722 = _669;
            break;
        }
        vec3 _720;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _679 = _501 * _501;
                _720 = (((ambientCube[int(_501.x < 0.0)] * _679.x) + (ambientCube[(_501.y < 0.0) ? 3 : 2] * _679.y)) + (ambientCube[(_501.z < 0.0) ? 5 : 4] * _679.z)).xyz;
                break;
            }
            float _708 = _501.y;
            _720 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_708, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _420, 0.0199999995529651641845703125 + _420, _708)));
            break;
        } while(false);
        _722 = _720 * _494;
        break;
    } while(false);
    vec3 _725 = (((_495 * (1.0 + surfaceMoreSky)) * _407) + (_722 * ((_414 * _514.x) + vec3(_514.y * clamp(50.0 * _414.y, 0.0, 1.0))))) * _290;
    vec3 _757;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _731 = -_342;
        _757 = _725 + ((((((ambientCube[int(_731.x < 0.0)] * _428) + (ambientCube[(_731.y < 0.0) ? 3 : 2] * _435)) + (ambientCube[(_731.z < 0.0) ? 5 : 4] * _443)).xyz * surfaceGlow.w) * _407) * _290);
    }
    else
    {
        _757 = _725;
    }
    vec3 _1086;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1003;
        do
        {
            vec3 _772 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _773 = dFdx(_772);
            vec3 _774 = dFdy(_772);
            if (shadowsEnabled == 0)
            {
                _1003 = 0.0;
                break;
            }
            float _780 = dot(_252, _419);
            if (_780 <= 0.0)
            {
                _1003 = 1.0;
                break;
            }
            float _784 = _772.z;
            if (_784 > 1.0)
            {
                _1003 = 0.0;
                break;
            }
            float _791 = 1.0 - (32.0 * shadowTexel);
            vec2 _795 = _772.xy - vec2(0.5);
            vec2 _800 = abs((_795 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _804 = max(_800.x, _800.y) * 2.0;
            bool _811;
            if (_804 >= _791)
            {
                _811 = shadowCount > 1;
            }
            else
            {
                _811 = false;
            }
            int _812 = int(_811);
            bool _813 = false;
            bool _814 = true;
            float _830;
            if (!_811)
            {
                _830 = _804;
            }
            else
            {
                vec2 _825 = abs((_795 * shadowAreas[1].x) + shadowAreas[1].yz);
                _830 = max(_825.x, _825.y) * 2.0;
            }
            if (_830 >= _791)
            {
                _1003 = 0.0;
                break;
            }
            float _839 = _773.x;
            float _840 = _774.y;
            float _842 = _773.y;
            float _843 = _774.x;
            float _846 = _773.z;
            float _848 = _774.z;
            vec3 _878 = vec3(_773.xy * shadowAreas[_812].x, _846);
            vec3 _883 = vec3(_774.xy * shadowAreas[_812].x, _848);
            int _886 = 0;
            int _887 = 0;
            float _893 = shadowTexel * 0.75;
            float _894 = _784 - ((shadowTexelDepth / shadowAreas[_812].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_780 * _780, 1.0)) / _780, ((length(vec2((_846 * _840) - (_842 * _848), (_839 * _848) - (_846 * _843))) / max(abs((_839 * _840) - (_842 * _843)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _900 = abs(_878.xy) + abs(_883.xy);
            float _904 = max(max(_900.x, _900.y), 1.0000000116860974230803549289703e-07);
            float _907 = min(1.0, (10.0 * shadowTexel) / _904);
            float _908 = 0.560000002384185791015625 * _907;
            vec3 _909 = _878 * _908;
            float _910 = 0.189999997615814208984375 * _907;
            vec3 _911 = _878 * _910;
            vec3 _912 = _883 * _908;
            vec3 _913 = _883 * _910;
            float _915 = shadowTexel * (-0.75);
            vec3 _917 = (_911 + _912) + vec3(_915, _915, 0.0);
            vec2 _921 = vec2(float(_812 - 2 * (_812 / 2)), 0.0) + vec3(((_795 * shadowAreas[_812].x) + vec2(0.5)) + shadowAreas[_812].yz, _894).xy;
            vec3 _934 = (_909 - _913) + vec3(_893, _915, 0.0);
            vec3 _948 = (_913 - _909) + vec3(_915, _893, 0.0);
            vec3 _962 = (vec3(_893, _893, 0.0) - _911) - _912;
            float _975 = 2.5 * shadowTexel;
            float _986 = clamp(((((((textureLod(shadowMap, vec3((_921 + _917.xy) * shadowSpace, _894 + min(_917.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_921 + _934.xy) * shadowSpace, _894 + min(_934.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_921 + _948.xy) * shadowSpace, _894 + min(_948.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_921 + _962.xy) * shadowSpace, _894 + min(_962.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _975 / clamp(1.5 * _904, shadowTexel * 0.3125, _975), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _987 = 2;
            int _988 = 1;
            float _1002;
            if ((_811 ? 2 : 1) < shadowCount)
            {
                _1002 = 1.0 - _986;
            }
            else
            {
                _1002 = (1.0 - _986) * clamp((_791 - _830) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1003 = _1002;
            break;
        } while(false);
        float _1005 = dot(_342, _419);
        vec3 _1008 = normalize(_419 + _256);
        vec3 _1009 = cross(_342, _1008);
        float _1011 = clamp(dot(_419, _1008), 0.0, 1.0);
        float _1014 = clamp(dot(_342, _1008), 0.0, 1.0) * _421;
        float _1018 = _421 / (dot(_1009, _1009) + (_1014 * _1014));
        float _1082;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1082 = 1.0;
                break;
            }
            vec2 _1059 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1061 = abs(_1059 - vec2(0.5));
            _1082 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1059, 0.0).x, clamp((0.5 - max(_1061.x, _1061.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1086 = _757 + ((((sunColor * clamp(_1005, 0.0, 1.0)) * (_407 + (_414 * min((_1018 * _1018) / (max(_1011 * _1011, 0.100000001490116119384765625) * ((_421 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _407) * (surfaceGlow.w * clamp(-_1005, 0.0, 1.0)))) * ((1.0 - _1003) * _1082));
    }
    else
    {
        _1086 = _757;
    }
    vec3 _1088;
    _1088 = _1086;
    vec3 _1089;
    int _1091 = 0;
    for (;;)
    {
        bool _1101;
        if (_1091 < 32)
        {
            _1101 = _1091 < lightCount;
        }
        else
        {
            _1101 = false;
        }
        if (_1101)
        {
            vec3 _1106 = lightPlace[_1091].xyz - pass_TEXCOORD0;
            float _1107 = dot(_1106, _1106);
            float _1110 = lightPlace[_1091].w * lightPlace[_1091].w;
            if (_1107 < _1110)
            {
                int _1122 = int(lightColor[_1091].w) & 3;
                vec3 _1135;
                if (_1122 >= 2)
                {
                    _1135 = _1106 + (lightSide[_1091].xyz * clamp((-dot(_1106, lightSide[_1091].xyz)) / max(dot(lightSide[_1091].xyz, lightSide[_1091].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1135 = _1106;
                }
                float _1136 = dot(_1135, _1135);
                vec3 _1139 = _1135 * inversesqrt(max(_1136, 9.9999999747524270787835121154785e-07));
                float _1140 = _1107 / _1110;
                float _1143 = clamp(1.0 - (_1140 * _1140), 0.0, 1.0);
                float _1149 = (_1143 * _1143) / max(_1136, max(lightAim[_1091].w * lightAim[_1091].w, 0.00999999977648258209228515625));
                float _1173;
                if (_1122 == 1)
                {
                    float _1161 = clamp((dot(-_1139, lightAim[_1091].xyz) - lightSide[_1091].x) * lightSide[_1091].y, 0.0, 1.0);
                    _1173 = _1149 * (_1161 * _1161);
                }
                else
                {
                    float _1172;
                    if (_1122 == 2)
                    {
                        _1172 = _1149 * clamp(-dot(_1139, lightAim[_1091].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1172 = _1149;
                    }
                    _1173 = _1172;
                }
                bvec3 _1182 = bvec3((int(lightColor[_1091].w) & 64) != 0);
                vec3 _1187 = normalize(_1139 + _256);
                vec3 _1188 = cross(_342, _1187);
                float _1190 = clamp(dot(_1139, _1187), 0.0, 1.0);
                float _1193 = clamp(dot(_342, _1187), 0.0, 1.0) * _421;
                float _1197 = _421 / (dot(_1188, _1188) + (_1193 * _1193));
                _1089 = _1088 + ((min(lightColor[_1091].xyz * _1173, vec3(1000.0)) * clamp(dot(_342, _1139), 0.0, 1.0)) * (vec3(_1182.x ? vec3(0.0).x : _407.x, _1182.y ? vec3(0.0).y : _407.y, _1182.z ? vec3(0.0).z : _407.z) + (_414 * min((_1197 * _1197) / (max(_1190 * _1190, 0.100000001490116119384765625) * ((_421 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1089 = _1088;
            }
            _1088 = _1089;
            _1091++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1229;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1222 = texture(texture5, pass_TEXCOORD1).xyz;
        _1229 = surfaceGlow.xyz * (_1222 * ((_1222 * ((_1222 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1229 = surfaceGlow.xyz;
    }
    vec3 _1233 = (_1088 + _1229) * exposure;
    vec3 _1306;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1306 = _1233;
            break;
        }
        vec3 _1241 = pass_TEXCOORD0 - viewPos;
        float _1243 = max(length(_1241), 0.001000000047497451305389404296875);
        float _1245 = dot(_1241, sunDirection) / _1243;
        float _1248 = airAhead * airAhead;
        float _1254 = inversesqrt(max((1.0 + _1248) - ((2.0 * airAhead) * _1245), 9.9999997473787516355514526367188e-05));
        float _1283 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1286 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1287 = _1286 - _1283;
        float _1301;
        if (abs(_1287) > 0.001000000047497451305389404296875)
        {
            _1301 = (exp(-_1283) - exp(-_1286)) / _1287;
        }
        else
        {
            _1301 = exp(-_1283);
        }
        _1306 = mix(((airEven * (1.0 + (_1245 * _1245))) + (airForward * ((((1.0 - _1248) * _1254) * _1254) * _1254))) + airAround, _1233, exp((-airHides) * (_1243 * _1301)));
        break;
    } while(false);
    vec3 _1344;
    if (isUnbounded != 0)
    {
        _1344 = _1306;
    }
    else
    {
        vec3 _1343;
        do
        {
            float _1319 = max(_1306.x, max(_1306.y, _1306.z));
            if (_1319 < 0.7599999904632568359375)
            {
                _1343 = _1306;
                break;
            }
            float _1325 = 1.0 - (0.0576000027358531951904296875 / (_1319 + (-0.519999980926513671875)));
            _1343 = mix(mix(vec3(_1325), (_1306 * _1325) / vec3(_1319), vec3(1.0 / ((0.1500000059604644775390625 * (_1319 - _1325)) + 1.0))), mix(_1306, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1306, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1306)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1344 = _1343;
    }
    vec3 _1416;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1416 = _1344;
            break;
        }
        vec3 _1352 = pass_TEXCOORD0 - viewPos;
        float _1357 = sqrt(dot(_1352, _1352) * dot(sunDirection.xz, sunDirection.xz));
        float _1366;
        if (_1357 > 9.9999997473787516355514526367188e-05)
        {
            _1366 = clamp(dot(_1352.xz, sunDirection.xz) / _1357, 0.0, 1.0);
        }
        else
        {
            _1366 = 0.0;
        }
        float _1393 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1396 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1397 = _1396 - _1393;
        float _1411;
        if (abs(_1397) > 0.001000000047497451305389404296875)
        {
            _1411 = (exp(-_1393) - exp(-_1396)) / _1397;
        }
        else
        {
            _1411 = exp(-_1393);
        }
        _1416 = mix(mix(fogColor, fogSunColor, vec3(_1366)) + (fogGlow * pow(clamp(dot(normalize(_1352), sunDirection), 0.0, 1.0), 12.0)), _1344, vec3(exp(((-fogThickness) * length(_1352)) * _1411)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1416, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _241.w);
}
