// Made from lit_plain_rooms_capsules.frag.hlsl by tools/build_shaders.py; edit that file instead. a03315f332c876e3
vec3 _216;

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
    vec4 _235 = texture(texture0, pass_TEXCOORD1);
    vec4 _240 = (_235 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _241 = _240.xyz;
    vec3 _246 = _241 * ((_241 * ((_241 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _251 = normalize(pass_TEXCOORD3);
    vec3 _255 = normalize(viewPos - pass_TEXCOORD0);
    float _268;
    if ((surfaceMaps & 1) != 0)
    {
        _268 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _268 = surfaceNumbers.x;
    }
    float _279;
    if ((surfaceMaps & 4) != 0)
    {
        _279 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _279 = surfaceNumbers.y;
    }
    float _289;
    if ((surfaceMaps & 8) != 0)
    {
        _289 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _289 = 1.0;
    }
    vec3 _341;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _304 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _305 = dFdx(pass_TEXCOORD0);
        vec2 _307 = dFdx(pass_TEXCOORD1);
        vec2 _308 = dFdy(pass_TEXCOORD1);
        vec3 _309 = cross(dFdy(pass_TEXCOORD0), _251);
        vec3 _310 = cross(_251, _305);
        vec3 _315 = (_309 * _307.x) + (_310 * _308.x);
        vec3 _320 = (_309 * _307.y) + (_310 * _308.y);
        float _329 = inversesqrt(max(max(dot(_315, _315), dot(_320, _320)), 9.9999996826552253889678874634872e-21)) * ((dot(_305, _309) < 0.0) ? (-1.0) : 1.0);
        _341 = normalize((((_315 * _329) * _304.x) - ((_320 * _329) * _304.y)) + (_251 * _304.z));
    }
    else
    {
        _341 = _251;
    }
    float _342 = clamp(_279, 0.07999999821186065673828125, 1.0);
    vec3 _343 = dFdx(_341);
    vec3 _344 = dFdy(_341);
    float _349 = _342 * _342;
    float _355 = sqrt(sqrt(clamp((_349 * _349) + min(0.25 * (dot(_343, _343) + dot(_344, _344)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _357 = _246 * (1.0 - _268);
    vec3 _359 = mix(vec3(0.039999999105930328369140625), _246, vec3(_268));
    vec3 _364 = normalize(sunDirection);
    float _365 = _355 * _355;
    float _366 = max(_365, 0.02999999932944774627685546875);
    vec3 _367 = _341 * _341;
    vec3 _391 = (((ambientCube[int(_341.x < 0.0)] * _367.x) + (ambientCube[(_341.y < 0.0) ? 3 : 2] * _367.y)) + (ambientCube[(_341.z < 0.0) ? 5 : 4] * _367.z)).xyz;
    float _439;
    vec3 _440;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _400 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _405 = _251 * _251;
        vec3 _433 = ((_400 * _400) * bakedRange) * clamp(_391 / max((((ambientCube[int(_251.x < 0.0)] * _405.x) + (ambientCube[(_251.y < 0.0) ? 3 : 2] * _405.y)) + (ambientCube[(_251.z < 0.0) ? 5 : 4] * _405.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _439 = clamp(dot(_433, vec3(0.333000004291534423828125)) / max(dot(_391, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _440 = _433;
    }
    else
    {
        _439 = 1.0;
        _440 = _391;
    }
    vec3 _442 = reflect(-_255, _341);
    vec4 _444 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _355) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _445 = _444.x;
    vec2 _455 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_445 * _445, exp2((-9.27999973297119140625) * max(dot(_341, _255), 0.001000000047497451305389404296875))) * _445) + _444.y)) + _444.zw;
    float _466;
    _466 = 0.0;
    float _467;
    int _469 = 0;
    for (;;)
    {
        bool _479;
        if (_469 < 16)
        {
            _479 = _469 < capsuleCount;
        }
        else
        {
            _479 = false;
        }
        if (_479)
        {
            vec3 _484 = capsuleBodies[_469].xyz - pass_TEXCOORD0;
            if (dot(_484, _484) > (capsuleBodies[_469].w * capsuleBodies[_469].w))
            {
                _467 = _466;
                int _470 = _469 + 1;
                _466 = _467;
                _469 = _470;
                continue;
            }
            int _494 = int(capsuleParts[_469].x);
            int _497 = int(capsuleParts[_469].y);
            float _499;
            _499 = _466;
            float _500;
            int _502 = _494;
            for (;;)
            {
                bool _511;
                if (_502 < (_494 + _497))
                {
                    _511 = _502 < 96;
                }
                else
                {
                    _511 = false;
                }
                if (_511)
                {
                    vec3 _521 = ((capsuleFrom[_502].xyz + capsuleTo[_502].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_521, _521) < (capsuleTo[_502].w * capsuleTo[_502].w))
                    {
                        vec3 _530 = capsuleFrom[_502].xyz - pass_TEXCOORD0;
                        vec3 _531 = capsuleTo[_502].xyz - pass_TEXCOORD0;
                        vec3 _532 = _531 - _530;
                        float _534 = max(dot(_532, _532), 9.9999999392252902907785028219223e-09);
                        float _537 = (-dot(_530, _532)) / _534;
                        vec3 _540 = _530 + (_532 * clamp(_537, 0.0, 1.0));
                        float _542 = max(length(_540), capsuleFrom[_502].w);
                        float _547 = inversesqrt(_534);
                        vec3 _548 = _532 * _547;
                        float _550 = max(length(_530), capsuleFrom[_502].w);
                        float _552 = max(length(_531), capsuleFrom[_502].w);
                        float _578 = capsuleTo[_502].w - ((0.5 * _534) * _547);
                        _500 = _499 + ((clamp((((dot(_341, _530) / _550) + (dot(_341, _531) / _552)) + ((2.0 * dot(_341, _540)) / _542)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _542) * _542) / max(_578 * _578, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_502].w * capsuleFrom[_502].w) / (_542 * _542)) + (((0.6366198062896728515625 * capsuleFrom[_502].w) / max(length(_530 + (_532 * _537)), capsuleFrom[_502].w)) * abs((dot(_531, _548) / _552) - (dot(_530, _548) / _550)))));
                    }
                    else
                    {
                        _500 = _499;
                    }
                    _499 = _500;
                    _502++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _467 = _499;
            int _470 = _469 + 1;
            _466 = _467;
            _469 = _470;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _791;
    do
    {
        vec3 _738;
        bool _739;
        int _597 = 0;
        for (;;)
        {
            bool _608;
            if (_597 < 4)
            {
                _608 = _597 < roomCount;
            }
            else
            {
                _608 = false;
            }
            if (_608)
            {
                bool _624;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_597].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _624 = all(lessThan(pass_TEXCOORD0, roomHigh[_597].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _624 = false;
                }
                if (_624)
                {
                    float _631 = _442.x;
                    float _638;
                    if (_631 < 0.0)
                    {
                        _638 = min(_631, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _638 = max(_631, 9.9999997473787516355514526367188e-06);
                    }
                    float _639 = _442.y;
                    float _646;
                    if (_639 < 0.0)
                    {
                        _646 = min(_639, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _646 = max(_639, 9.9999997473787516355514526367188e-06);
                    }
                    float _647 = _442.z;
                    float _654;
                    if (_647 < 0.0)
                    {
                        _654 = min(_647, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _654 = max(_647, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _655 = vec3(_638, _646, _654);
                    vec3 _663 = max((roomLow[_597].xyz - pass_TEXCOORD0) / _655, (roomHigh[_597].xyz - pass_TEXCOORD0) / _655);
                    vec3 _676 = normalize((pass_TEXCOORD0 + (_655 * max(min(_663.x, min(_663.y, _663.z)), 0.0))) - roomPlace[_597].xyz);
                    float _680 = exp2(-floor((clamp((_355 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _686 = reflectionSize * _680;
                    vec3 _696 = _676 / vec3((abs(_676.x) + abs(_676.y)) + abs(_676.z));
                    vec2 _714;
                    if (_696.y >= 0.0)
                    {
                        _714 = _696.xz;
                    }
                    else
                    {
                        _714 = (vec2(1.0) - abs(_696.zx)) * vec2((_696.x < 0.0) ? (-1.0) : 1.0, (_696.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _738 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _680), float(_597)) + ((((((_714 * 0.5) + vec2(0.5)) * (_686 - 2.0)) + vec2(1.0)) / vec2(_686)) * _680)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _439, clamp(_355 * 2.0, 0.0, 1.0));
                    _739 = true;
                    break;
                }
                _597++;
                continue;
            }
            else
            {
                _738 = _216;
                _739 = false;
                break;
            }
        }
        if (_739)
        {
            _791 = _738;
            break;
        }
        vec3 _789;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _748 = _442 * _442;
                _789 = (((ambientCube[int(_442.x < 0.0)] * _748.x) + (ambientCube[(_442.y < 0.0) ? 3 : 2] * _748.y)) + (ambientCube[(_442.z < 0.0) ? 5 : 4] * _748.z)).xyz;
                break;
            }
            float _777 = _442.y;
            _789 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_777, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _365, 0.0199999995529651641845703125 + _365, _777)));
            break;
        } while(false);
        _791 = _789 * _439;
        break;
    } while(false);
    vec3 _794 = ((_440 * _357) + (_791 * ((_359 * _455.x) + vec3(_455.y * clamp(50.0 * _359.y, 0.0, 1.0))))) * (_289 * exp(-_466));
    vec3 _1279;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _809;
        int _813;
        float _1040;
        do
        {
            _809 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _810 = dFdx(_809);
            vec3 _811 = dFdy(_809);
            _813 = shadowsEnabled;
            if (_813 == 0)
            {
                _1040 = 0.0;
                break;
            }
            float _817 = dot(_251, _364);
            if (_817 <= 0.0)
            {
                _1040 = 1.0;
                break;
            }
            if (_809.z > 1.0)
            {
                _1040 = 0.0;
                break;
            }
            float _828 = 1.0 - (32.0 * shadowTexel);
            vec2 _832 = _809.xy - vec2(0.5);
            vec2 _837 = abs((_832 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _841 = max(_837.x, _837.y) * 2.0;
            bool _848;
            if (_841 >= _828)
            {
                _848 = shadowCount > 1;
            }
            else
            {
                _848 = false;
            }
            int _849 = int(_848);
            bool _850 = false;
            bool _851 = true;
            float _867;
            if (!_848)
            {
                _867 = _841;
            }
            else
            {
                vec2 _862 = abs((_832 * shadowAreas[1].x) + shadowAreas[1].yz);
                _867 = max(_862.x, _862.y) * 2.0;
            }
            if (_867 >= _828)
            {
                _1040 = 0.0;
                break;
            }
            float _876 = _810.x;
            float _877 = _811.y;
            float _879 = _810.y;
            float _880 = _811.x;
            float _883 = _810.z;
            float _885 = _811.z;
            vec3 _915 = vec3(_810.xy * shadowAreas[_849].x, _883);
            vec3 _920 = vec3(_811.xy * shadowAreas[_849].x, _885);
            int _923 = 0;
            int _924 = 0;
            float _930 = shadowTexel * 0.75;
            float _931 = _809.z - ((shadowTexelDepth / shadowAreas[_849].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_817 * _817, 1.0)) / _817, ((length(vec2((_883 * _877) - (_879 * _885), (_876 * _885) - (_883 * _880))) / max(abs((_876 * _877) - (_879 * _880)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _937 = abs(_915.xy) + abs(_920.xy);
            float _941 = max(max(_937.x, _937.y), 1.0000000116860974230803549289703e-07);
            float _944 = min(1.0, (10.0 * shadowTexel) / _941);
            float _945 = 0.560000002384185791015625 * _944;
            vec3 _946 = _915 * _945;
            float _947 = 0.189999997615814208984375 * _944;
            vec3 _948 = _915 * _947;
            vec3 _949 = _920 * _945;
            vec3 _950 = _920 * _947;
            float _952 = shadowTexel * (-0.75);
            vec3 _954 = (_948 + _949) + vec3(_952, _952, 0.0);
            vec2 _958 = vec2(float(_849 - 2 * (_849 / 2)), 0.0) + vec3(((_832 * shadowAreas[_849].x) + vec2(0.5)) + shadowAreas[_849].yz, _931).xy;
            vec3 _971 = (_946 - _950) + vec3(_930, _952, 0.0);
            vec3 _985 = (_950 - _946) + vec3(_952, _930, 0.0);
            vec3 _999 = (vec3(_930, _930, 0.0) - _948) - _949;
            float _1012 = 2.5 * shadowTexel;
            float _1023 = clamp(((((((textureLod(shadowMap, vec3((_958 + _954.xy) * shadowSpace, _931 + min(_954.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_958 + _971.xy) * shadowSpace, _931 + min(_971.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_958 + _985.xy) * shadowSpace, _931 + min(_985.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_958 + _999.xy) * shadowSpace, _931 + min(_999.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1012 / clamp(1.5 * _941, shadowTexel * 0.3125, _1012), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1024 = 2;
            int _1025 = 1;
            float _1039;
            if ((_848 ? 2 : 1) < shadowCount)
            {
                _1039 = 1.0 - _1023;
            }
            else
            {
                _1039 = (1.0 - _1023) * clamp((_828 - _867) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1040 = _1039;
            break;
        } while(false);
        float _1041 = 1.0 - _1040;
        bool _1048;
        if (_813 != 0)
        {
            _1048 = shadowCount == 0;
        }
        else
        {
            _1048 = true;
        }
        bool _1054;
        if (!_1048)
        {
            _1054 = _809.z > 1.0;
        }
        else
        {
            _1054 = true;
        }
        bool _1079;
        if (!_1054)
        {
            int _1060 = shadowCount - 1;
            vec2 _1069 = abs(((_809.xy - vec2(0.5)) * shadowAreas[_1060].x) + shadowAreas[_1060].yz);
            _1079 = (max(_1069.x, _1069.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1079 = true;
        }
        float _1203;
        if (_1079)
        {
            float _1085 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1087;
            _1087 = 1.0;
            float _1088;
            int _1090 = 0;
            for (;;)
            {
                bool _1100;
                if (_1090 < 16)
                {
                    _1100 = _1090 < capsuleCount;
                }
                else
                {
                    _1100 = false;
                }
                if (_1100)
                {
                    vec3 _1105 = capsuleBodies[_1090].xyz - pass_TEXCOORD0;
                    vec3 _1109 = _1105 - (_364 * clamp(dot(_1105, _364), 0.0, 10000.0));
                    if (dot(_1109, _1109) > (capsuleParts[_1090].z * capsuleParts[_1090].z))
                    {
                        _1088 = _1087;
                        int _1091 = _1090 + 1;
                        _1087 = _1088;
                        _1090 = _1091;
                        continue;
                    }
                    int _1119 = int(capsuleParts[_1090].x);
                    int _1122 = int(capsuleParts[_1090].y);
                    float _1124;
                    _1124 = _1087;
                    float _1125;
                    int _1127 = _1119;
                    for (;;)
                    {
                        bool _1136;
                        if (_1127 < (_1119 + _1122))
                        {
                            _1136 = _1127 < 96;
                        }
                        else
                        {
                            _1136 = false;
                        }
                        if (_1136)
                        {
                            float _1201;
                            do
                            {
                                vec3 _1144 = capsuleFrom[_1127].xyz - pass_TEXCOORD0;
                                vec3 _1148 = capsuleTo[_1127].xyz - capsuleFrom[_1127].xyz;
                                float _1150 = max(dot(_1148, _1148), 9.9999999392252902907785028219223e-09);
                                float _1151 = dot(_364, _1148);
                                float _1153 = dot(_1148, _1144);
                                float _1155 = _1150 - (_1151 * _1151);
                                vec3 _1160 = _1144 + (_1148 * clamp((-_1153) / _1150, 0.0, 1.0));
                                if (dot(_1160, _1160) < ((2.25 * capsuleFrom[_1127].w) * capsuleFrom[_1127].w))
                                {
                                    _1201 = 1.0;
                                    break;
                                }
                                float _1176;
                                if (_1155 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1176 = clamp(((dot(_364, _1144) * _1150) - (_1151 * _1153)) / _1155, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1176 = 0.0;
                                }
                                vec3 _1182 = _1144 + (_1148 * clamp(((_1151 * _1176) - _1153) / _1150, 0.0, 1.0));
                                float _1184 = clamp(dot(_364, _1182), 0.0, 10000.0);
                                float _1185 = max(_1184, capsuleFrom[_1127].w);
                                float _1189 = length(_1182 - (_364 * _1184)) / _1185;
                                float _1190 = capsuleFrom[_1127].w / _1185;
                                _1201 = 1.0 - clamp((min(_1189 + _1190, _1085) - max(_1189 - _1190, -_1085)) / (2.0 * _1085), 0.0, 1.0);
                                break;
                            } while(false);
                            _1125 = _1124 * _1201;
                            _1124 = _1125;
                            _1127++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1088 = _1124;
                    int _1091 = _1090 + 1;
                    _1087 = _1088;
                    _1090 = _1091;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1203 = _1041 * _1087;
        }
        else
        {
            _1203 = _1041;
        }
        vec3 _1207 = normalize(_364 + _255);
        vec3 _1208 = cross(_341, _1207);
        float _1210 = clamp(dot(_364, _1207), 0.0, 1.0);
        float _1213 = clamp(dot(_341, _1207), 0.0, 1.0) * _366;
        float _1217 = _366 / (dot(_1208, _1208) + (_1213 * _1213));
        float _1275;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1275 = 1.0;
                break;
            }
            vec2 _1252 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1254 = abs(_1252 - vec2(0.5));
            _1275 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1252, 0.0).x, clamp((0.5 - max(_1254.x, _1254.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1279 = _794 + (((sunColor * clamp(dot(_341, _364), 0.0, 1.0)) * (_357 + (_359 * min((_1217 * _1217) / (max(_1210 * _1210, 0.100000001490116119384765625) * ((_366 * 4.0) + 2.0)), 64.0)))) * (_1203 * _1275));
    }
    else
    {
        _1279 = _794;
    }
    vec3 _1281;
    _1281 = _1279;
    vec3 _1282;
    int _1284 = 0;
    for (;;)
    {
        bool _1294;
        if (_1284 < 32)
        {
            _1294 = _1284 < lightCount;
        }
        else
        {
            _1294 = false;
        }
        if (_1294)
        {
            vec3 _1299 = lightPlace[_1284].xyz - pass_TEXCOORD0;
            float _1300 = dot(_1299, _1299);
            float _1303 = lightPlace[_1284].w * lightPlace[_1284].w;
            if (_1300 < _1303)
            {
                int _1314 = int(lightColor[_1284].w);
                int _1315 = _1314 & 3;
                vec3 _1328;
                if (_1315 >= 2)
                {
                    _1328 = _1299 + (lightSide[_1284].xyz * clamp((-dot(_1299, lightSide[_1284].xyz)) / max(dot(lightSide[_1284].xyz, lightSide[_1284].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1328 = _1299;
                }
                float _1329 = dot(_1328, _1328);
                vec3 _1332 = _1328 * inversesqrt(max(_1329, 9.9999999747524270787835121154785e-07));
                float _1333 = _1300 / _1303;
                float _1336 = clamp(1.0 - (_1333 * _1333), 0.0, 1.0);
                float _1342 = (_1336 * _1336) / max(_1329, max(lightAim[_1284].w * lightAim[_1284].w, 0.00999999977648258209228515625));
                float _1366;
                if (_1315 == 1)
                {
                    float _1354 = clamp((dot(-_1332, lightAim[_1284].xyz) - lightSide[_1284].x) * lightSide[_1284].y, 0.0, 1.0);
                    _1366 = _1342 * (_1354 * _1354);
                }
                else
                {
                    float _1365;
                    if (_1315 == 2)
                    {
                        _1365 = _1342 * clamp(-dot(_1332, lightAim[_1284].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1365 = _1342;
                    }
                    _1366 = _1365;
                }
                bvec3 _1369 = bvec3((_1314 & 64) != 0);
                vec3 _1377 = normalize(_1332 + _255);
                vec3 _1378 = cross(_341, _1377);
                float _1380 = clamp(dot(_1332, _1377), 0.0, 1.0);
                float _1383 = clamp(dot(_341, _1377), 0.0, 1.0) * _366;
                float _1387 = _366 / (dot(_1378, _1378) + (_1383 * _1383));
                vec3 _1399 = (min(lightColor[_1284].xyz * _1366, vec3(1000.0)) * clamp(dot(_341, _1332), 0.0, 1.0)) * (vec3(_1369.x ? vec3(0.0).x : _357.x, _1369.y ? vec3(0.0).y : _357.y, _1369.z ? vec3(0.0).z : _357.z) + (_359 * min((_1387 * _1387) / (max(_1380 * _1380, 0.100000001490116119384765625) * ((_366 * 4.0) + 2.0)), 64.0)));
                bool _1407;
                if (lightColor[_1284].w >= 128.0)
                {
                    _1407 = any(greaterThan(_1399, vec3(0.0)));
                }
                else
                {
                    _1407 = false;
                }
                vec3 _1536;
                if (_1407)
                {
                    float _1411 = max(length(_1299), 0.001000000047497451305389404296875);
                    vec3 _1413 = _1299 / vec3(_1411);
                    float _1418 = max(max(lightAim[_1284].w, 0.0199999995529651641845703125) / _1411, 0.00200000009499490261077880859375);
                    float _1420;
                    _1420 = 1.0;
                    float _1421;
                    int _1423 = 0;
                    for (;;)
                    {
                        bool _1433;
                        if (_1423 < 16)
                        {
                            _1433 = _1423 < capsuleCount;
                        }
                        else
                        {
                            _1433 = false;
                        }
                        if (_1433)
                        {
                            vec3 _1438 = capsuleBodies[_1423].xyz - pass_TEXCOORD0;
                            vec3 _1442 = _1438 - (_1413 * clamp(dot(_1438, _1413), 0.0, _1411));
                            if (dot(_1442, _1442) > (capsuleParts[_1423].z * capsuleParts[_1423].z))
                            {
                                _1421 = _1420;
                                int _1424 = _1423 + 1;
                                _1420 = _1421;
                                _1423 = _1424;
                                continue;
                            }
                            int _1452 = int(capsuleParts[_1423].x);
                            int _1455 = int(capsuleParts[_1423].y);
                            float _1457;
                            _1457 = _1420;
                            float _1458;
                            int _1460 = _1452;
                            for (;;)
                            {
                                bool _1469;
                                if (_1460 < (_1452 + _1455))
                                {
                                    _1469 = _1460 < 96;
                                }
                                else
                                {
                                    _1469 = false;
                                }
                                if (_1469)
                                {
                                    float _1534;
                                    do
                                    {
                                        vec3 _1477 = capsuleFrom[_1460].xyz - pass_TEXCOORD0;
                                        vec3 _1481 = capsuleTo[_1460].xyz - capsuleFrom[_1460].xyz;
                                        float _1483 = max(dot(_1481, _1481), 9.9999999392252902907785028219223e-09);
                                        float _1484 = dot(_1413, _1481);
                                        float _1486 = dot(_1481, _1477);
                                        float _1488 = _1483 - (_1484 * _1484);
                                        vec3 _1493 = _1477 + (_1481 * clamp((-_1486) / _1483, 0.0, 1.0));
                                        if (dot(_1493, _1493) < ((2.25 * capsuleFrom[_1460].w) * capsuleFrom[_1460].w))
                                        {
                                            _1534 = 1.0;
                                            break;
                                        }
                                        float _1509;
                                        if (_1488 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1509 = clamp(((dot(_1413, _1477) * _1483) - (_1484 * _1486)) / _1488, 0.0, _1411);
                                        }
                                        else
                                        {
                                            _1509 = 0.0;
                                        }
                                        vec3 _1515 = _1477 + (_1481 * clamp(((_1484 * _1509) - _1486) / _1483, 0.0, 1.0));
                                        float _1517 = clamp(dot(_1413, _1515), 0.0, _1411);
                                        float _1518 = max(_1517, capsuleFrom[_1460].w);
                                        float _1522 = length(_1515 - (_1413 * _1517)) / _1518;
                                        float _1523 = capsuleFrom[_1460].w / _1518;
                                        _1534 = 1.0 - clamp((min(_1522 + _1523, _1418) - max(_1522 - _1523, -_1418)) / (2.0 * _1418), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1458 = _1457 * _1534;
                                    _1457 = _1458;
                                    _1460++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1421 = _1457;
                            int _1424 = _1423 + 1;
                            _1420 = _1421;
                            _1423 = _1424;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1536 = _1399 * _1420;
                }
                else
                {
                    _1536 = _1399;
                }
                _1282 = _1281 + _1536;
            }
            else
            {
                _1282 = _1281;
            }
            _1281 = _1282;
            _1284++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1556;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1549 = texture(texture5, pass_TEXCOORD1).xyz;
        _1556 = surfaceGlow.xyz * (_1549 * ((_1549 * ((_1549 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1556 = surfaceGlow.xyz;
    }
    vec3 _1560 = (_1281 + _1556) * exposure;
    vec3 _1633;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1633 = _1560;
            break;
        }
        vec3 _1568 = pass_TEXCOORD0 - viewPos;
        float _1570 = max(length(_1568), 0.001000000047497451305389404296875);
        float _1572 = dot(_1568, sunDirection) / _1570;
        float _1575 = airAhead * airAhead;
        float _1581 = inversesqrt(max((1.0 + _1575) - ((2.0 * airAhead) * _1572), 9.9999997473787516355514526367188e-05));
        float _1610 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1613 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1614 = _1613 - _1610;
        float _1628;
        if (abs(_1614) > 0.001000000047497451305389404296875)
        {
            _1628 = (exp(-_1610) - exp(-_1613)) / _1614;
        }
        else
        {
            _1628 = exp(-_1610);
        }
        _1633 = mix(((airEven * (1.0 + (_1572 * _1572))) + (airForward * ((((1.0 - _1575) * _1581) * _1581) * _1581))) + airAround, _1560, exp((-airHides) * (_1570 * _1628)));
        break;
    } while(false);
    vec3 _1671;
    if (isUnbounded != 0)
    {
        _1671 = _1633;
    }
    else
    {
        vec3 _1670;
        do
        {
            float _1646 = max(_1633.x, max(_1633.y, _1633.z));
            if (_1646 < 0.7599999904632568359375)
            {
                _1670 = _1633;
                break;
            }
            float _1652 = 1.0 - (0.0576000027358531951904296875 / (_1646 + (-0.519999980926513671875)));
            _1670 = mix(mix(vec3(_1652), (_1633 * _1652) / vec3(_1646), vec3(1.0 / ((0.1500000059604644775390625 * (_1646 - _1652)) + 1.0))), mix(_1633, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1633, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1633)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1671 = _1670;
    }
    vec3 _1743;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1743 = _1671;
            break;
        }
        vec3 _1679 = pass_TEXCOORD0 - viewPos;
        float _1684 = sqrt(dot(_1679, _1679) * dot(sunDirection.xz, sunDirection.xz));
        float _1693;
        if (_1684 > 9.9999997473787516355514526367188e-05)
        {
            _1693 = clamp(dot(_1679.xz, sunDirection.xz) / _1684, 0.0, 1.0);
        }
        else
        {
            _1693 = 0.0;
        }
        float _1720 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1723 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1724 = _1723 - _1720;
        float _1738;
        if (abs(_1724) > 0.001000000047497451305389404296875)
        {
            _1738 = (exp(-_1720) - exp(-_1723)) / _1724;
        }
        else
        {
            _1738 = exp(-_1720);
        }
        _1743 = mix(mix(fogColor, fogSunColor, vec3(_1693)) + (fogGlow * pow(clamp(dot(normalize(_1679), sunDirection), 0.0, 1.0), 12.0)), _1671, vec3(exp(((-fogThickness) * length(_1679)) * _1738)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1743, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _240.w);
}
