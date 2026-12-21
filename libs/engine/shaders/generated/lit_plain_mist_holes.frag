// Made from lit_plain_mist_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. a4772773220ef582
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
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2D texture5;
uniform sampler2D mistMap;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
INSIDE in vec4 pass_TEXCOORD2;
INSIDE in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _218 = texture(texture0, pass_TEXCOORD1);
    vec4 _223 = (_218 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _224 = _223.w;
    if (_224 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _230 = _223.xyz;
    vec3 _235 = _230 * ((_230 * ((_230 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _240 = normalize(pass_TEXCOORD3);
    vec3 _244 = normalize(viewPos - pass_TEXCOORD0);
    float _257;
    if ((surfaceMaps & 1) != 0)
    {
        _257 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _257 = surfaceNumbers.x;
    }
    float _268;
    if ((surfaceMaps & 4) != 0)
    {
        _268 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _268 = surfaceNumbers.y;
    }
    float _278;
    if ((surfaceMaps & 8) != 0)
    {
        _278 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _278 = 1.0;
    }
    vec3 _330;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _293 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _294 = dFdx(pass_TEXCOORD0);
        vec2 _296 = dFdx(pass_TEXCOORD1);
        vec2 _297 = dFdy(pass_TEXCOORD1);
        vec3 _298 = cross(dFdy(pass_TEXCOORD0), _240);
        vec3 _299 = cross(_240, _294);
        vec3 _304 = (_298 * _296.x) + (_299 * _297.x);
        vec3 _309 = (_298 * _296.y) + (_299 * _297.y);
        float _318 = inversesqrt(max(max(dot(_304, _304), dot(_309, _309)), 9.9999996826552253889678874634872e-21)) * ((dot(_294, _298) < 0.0) ? (-1.0) : 1.0);
        _330 = normalize((((_304 * _318) * _293.x) - ((_309 * _318) * _293.y)) + (_240 * _293.z));
    }
    else
    {
        _330 = _240;
    }
    float _331 = clamp(_268, 0.07999999821186065673828125, 1.0);
    vec3 _332 = dFdx(_330);
    vec3 _333 = dFdy(_330);
    float _338 = _331 * _331;
    float _344 = sqrt(sqrt(clamp((_338 * _338) + min(0.25 * (dot(_332, _332) + dot(_333, _333)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _346 = _235 * (1.0 - _257);
    vec3 _348 = mix(vec3(0.039999999105930328369140625), _235, vec3(_257));
    vec3 _353 = normalize(sunDirection);
    float _354 = _344 * _344;
    float _355 = max(_354, 0.02999999932944774627685546875);
    vec3 _356 = _330 * _330;
    vec3 _380 = (((ambientCube[int(_330.x < 0.0)] * _356.x) + (ambientCube[(_330.y < 0.0) ? 3 : 2] * _356.y)) + (ambientCube[(_330.z < 0.0) ? 5 : 4] * _356.z)).xyz;
    float _428;
    vec3 _429;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _389 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _394 = _240 * _240;
        vec3 _422 = ((_389 * _389) * bakedRange) * clamp(_380 / max((((ambientCube[int(_240.x < 0.0)] * _394.x) + (ambientCube[(_240.y < 0.0) ? 3 : 2] * _394.y)) + (ambientCube[(_240.z < 0.0) ? 5 : 4] * _394.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _428 = clamp(dot(_422, vec3(0.333000004291534423828125)) / max(dot(_380, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _429 = _422;
    }
    else
    {
        _428 = 1.0;
        _429 = _380;
    }
    vec3 _431 = reflect(-_244, _330);
    vec4 _433 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _344) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _434 = _433.x;
    vec2 _444 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_434 * _434, exp2((-9.27999973297119140625) * max(dot(_330, _244), 0.001000000047497451305389404296875))) * _434) + _433.y)) + _433.zw;
    vec3 _503;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _462 = _431 * _431;
            _503 = (((ambientCube[int(_431.x < 0.0)] * _462.x) + (ambientCube[(_431.y < 0.0) ? 3 : 2] * _462.y)) + (ambientCube[(_431.z < 0.0) ? 5 : 4] * _462.z)).xyz;
            break;
        }
        float _491 = _431.y;
        _503 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_491, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _354, 0.0199999995529651641845703125 + _354, _491)));
        break;
    } while(false);
    vec3 _507 = ((_429 * _346) + ((_503 * _428) * ((_348 * _444.x) + vec3(_444.y * clamp(50.0 * _348.y, 0.0, 1.0))))) * _278;
    vec3 _830;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _753;
        do
        {
            vec3 _522 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _523 = dFdx(_522);
            vec3 _524 = dFdy(_522);
            if (shadowsEnabled == 0)
            {
                _753 = 0.0;
                break;
            }
            float _530 = dot(_240, _353);
            if (_530 <= 0.0)
            {
                _753 = 1.0;
                break;
            }
            float _534 = _522.z;
            if (_534 > 1.0)
            {
                _753 = 0.0;
                break;
            }
            float _541 = 1.0 - (32.0 * shadowTexel);
            vec2 _545 = _522.xy - vec2(0.5);
            vec2 _550 = abs((_545 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _554 = max(_550.x, _550.y) * 2.0;
            bool _561;
            if (_554 >= _541)
            {
                _561 = shadowCount > 1;
            }
            else
            {
                _561 = false;
            }
            int _562 = int(_561);
            bool _563 = false;
            bool _564 = true;
            float _580;
            if (!_561)
            {
                _580 = _554;
            }
            else
            {
                vec2 _575 = abs((_545 * shadowAreas[1].x) + shadowAreas[1].yz);
                _580 = max(_575.x, _575.y) * 2.0;
            }
            if (_580 >= _541)
            {
                _753 = 0.0;
                break;
            }
            float _589 = _523.x;
            float _590 = _524.y;
            float _592 = _523.y;
            float _593 = _524.x;
            float _596 = _523.z;
            float _598 = _524.z;
            vec3 _628 = vec3(_523.xy * shadowAreas[_562].x, _596);
            vec3 _633 = vec3(_524.xy * shadowAreas[_562].x, _598);
            int _636 = 0;
            int _637 = 0;
            float _643 = shadowTexel * 0.75;
            float _644 = _534 - ((shadowTexelDepth / shadowAreas[_562].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_530 * _530, 1.0)) / _530, ((length(vec2((_596 * _590) - (_592 * _598), (_589 * _598) - (_596 * _593))) / max(abs((_589 * _590) - (_592 * _593)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _650 = abs(_628.xy) + abs(_633.xy);
            float _654 = max(max(_650.x, _650.y), 1.0000000116860974230803549289703e-07);
            float _657 = min(1.0, (10.0 * shadowTexel) / _654);
            float _658 = 0.560000002384185791015625 * _657;
            vec3 _659 = _628 * _658;
            float _660 = 0.189999997615814208984375 * _657;
            vec3 _661 = _628 * _660;
            vec3 _662 = _633 * _658;
            vec3 _663 = _633 * _660;
            float _665 = shadowTexel * (-0.75);
            vec3 _667 = (_661 + _662) + vec3(_665, _665, 0.0);
            vec2 _671 = vec2(float(_562 - 2 * (_562 / 2)), 0.0) + vec3(((_545 * shadowAreas[_562].x) + vec2(0.5)) + shadowAreas[_562].yz, _644).xy;
            vec3 _684 = (_659 - _663) + vec3(_643, _665, 0.0);
            vec3 _698 = (_663 - _659) + vec3(_665, _643, 0.0);
            vec3 _712 = (vec3(_643, _643, 0.0) - _661) - _662;
            float _725 = 2.5 * shadowTexel;
            float _736 = clamp(((((((textureLod(shadowMap, vec3((_671 + _667.xy) * shadowSpace, _644 + min(_667.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_671 + _684.xy) * shadowSpace, _644 + min(_684.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_671 + _698.xy) * shadowSpace, _644 + min(_698.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_671 + _712.xy) * shadowSpace, _644 + min(_712.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _725 / clamp(1.5 * _654, shadowTexel * 0.3125, _725), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _737 = 2;
            int _738 = 1;
            float _752;
            if ((_561 ? 2 : 1) < shadowCount)
            {
                _752 = 1.0 - _736;
            }
            else
            {
                _752 = (1.0 - _736) * clamp((_541 - _580) * 8.3333339691162109375, 0.0, 1.0);
            }
            _753 = _752;
            break;
        } while(false);
        vec3 _758 = normalize(_353 + _244);
        vec3 _759 = cross(_330, _758);
        float _761 = clamp(dot(_353, _758), 0.0, 1.0);
        float _764 = clamp(dot(_330, _758), 0.0, 1.0) * _355;
        float _768 = _355 / (dot(_759, _759) + (_764 * _764));
        float _826;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _826 = 1.0;
                break;
            }
            vec2 _803 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _805 = abs(_803 - vec2(0.5));
            _826 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _803, 0.0).x, clamp((0.5 - max(_805.x, _805.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _830 = _507 + (((sunColor * clamp(dot(_330, _353), 0.0, 1.0)) * (_346 + (_348 * min((_768 * _768) / (max(_761 * _761, 0.100000001490116119384765625) * ((_355 * 4.0) + 2.0)), 64.0)))) * ((1.0 - _753) * _826));
    }
    else
    {
        _830 = _507;
    }
    vec3 _832;
    _832 = _830;
    vec3 _833;
    int _835 = 0;
    for (;;)
    {
        bool _845;
        if (_835 < 32)
        {
            _845 = _835 < lightCount;
        }
        else
        {
            _845 = false;
        }
        if (_845)
        {
            vec3 _850 = lightPlace[_835].xyz - pass_TEXCOORD0;
            float _851 = dot(_850, _850);
            float _854 = lightPlace[_835].w * lightPlace[_835].w;
            if (_851 < _854)
            {
                int _865 = int(lightColor[_835].w);
                int _866 = _865 & 3;
                vec3 _879;
                if (_866 >= 2)
                {
                    _879 = _850 + (lightSide[_835].xyz * clamp((-dot(_850, lightSide[_835].xyz)) / max(dot(lightSide[_835].xyz, lightSide[_835].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _879 = _850;
                }
                float _880 = dot(_879, _879);
                vec3 _883 = _879 * inversesqrt(max(_880, 9.9999999747524270787835121154785e-07));
                float _884 = _851 / _854;
                float _887 = clamp(1.0 - (_884 * _884), 0.0, 1.0);
                float _893 = (_887 * _887) / max(_880, max(lightAim[_835].w * lightAim[_835].w, 0.00999999977648258209228515625));
                float _917;
                if (_866 == 1)
                {
                    float _905 = clamp((dot(-_883, lightAim[_835].xyz) - lightSide[_835].x) * lightSide[_835].y, 0.0, 1.0);
                    _917 = _893 * (_905 * _905);
                }
                else
                {
                    float _916;
                    if (_866 == 2)
                    {
                        _916 = _893 * clamp(-dot(_883, lightAim[_835].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _916 = _893;
                    }
                    _917 = _916;
                }
                bvec3 _920 = bvec3((_865 & 64) != 0);
                vec3 _928 = normalize(_883 + _244);
                vec3 _929 = cross(_330, _928);
                float _931 = clamp(dot(_883, _928), 0.0, 1.0);
                float _934 = clamp(dot(_330, _928), 0.0, 1.0) * _355;
                float _938 = _355 / (dot(_929, _929) + (_934 * _934));
                _833 = _832 + ((min(lightColor[_835].xyz * _917, vec3(1000.0)) * clamp(dot(_330, _883), 0.0, 1.0)) * (vec3(_920.x ? vec3(0.0).x : _346.x, _920.y ? vec3(0.0).y : _346.y, _920.z ? vec3(0.0).z : _346.z) + (_348 * min((_938 * _938) / (max(_931 * _931, 0.100000001490116119384765625) * ((_355 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _833 = _832;
            }
            _832 = _833;
            _835++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _970;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _963 = texture(texture5, pass_TEXCOORD1).xyz;
        _970 = surfaceGlow.xyz * (_963 * ((_963 * ((_963 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _970 = surfaceGlow.xyz;
    }
    vec3 _974 = (_832 + _970) * exposure;
    vec3 _1047;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1047 = _974;
            break;
        }
        vec3 _982 = pass_TEXCOORD0 - viewPos;
        float _984 = max(length(_982), 0.001000000047497451305389404296875);
        float _986 = dot(_982, sunDirection) / _984;
        float _989 = airAhead * airAhead;
        float _995 = inversesqrt(max((1.0 + _989) - ((2.0 * airAhead) * _986), 9.9999997473787516355514526367188e-05));
        float _1024 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1027 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1028 = _1027 - _1024;
        float _1042;
        if (abs(_1028) > 0.001000000047497451305389404296875)
        {
            _1042 = (exp(-_1024) - exp(-_1027)) / _1028;
        }
        else
        {
            _1042 = exp(-_1024);
        }
        _1047 = mix(((airEven * (1.0 + (_986 * _986))) + (airForward * ((((1.0 - _989) * _995) * _995) * _995))) + airAround, _974, exp((-airHides) * (_984 * _1042)));
        break;
    } while(false);
    vec3 _1085;
    if (isUnbounded != 0)
    {
        _1085 = _1047;
    }
    else
    {
        vec3 _1084;
        do
        {
            float _1060 = max(_1047.x, max(_1047.y, _1047.z));
            if (_1060 < 0.7599999904632568359375)
            {
                _1084 = _1047;
                break;
            }
            float _1066 = 1.0 - (0.0576000027358531951904296875 / (_1060 + (-0.519999980926513671875)));
            _1084 = mix(mix(vec3(_1066), (_1047 * _1066) / vec3(_1060), vec3(1.0 / ((0.1500000059604644775390625 * (_1060 - _1066)) + 1.0))), mix(_1047, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1047, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1047)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1085 = _1084;
    }
    bool _1090;
    vec3 _1108;
    do
    {
        _1090 = mistAhead.w <= 0.0;
        if (_1090)
        {
            _1108 = viewPos;
            break;
        }
        vec3 _1095 = pass_TEXCOORD0 - mistEye;
        _1108 = mistEye + (_1095 * min(1.0 / max(dot(_1095, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1180;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1180 = _1085;
            break;
        }
        vec3 _1116 = pass_TEXCOORD0 - _1108;
        float _1121 = sqrt(dot(_1116, _1116) * dot(sunDirection.xz, sunDirection.xz));
        float _1130;
        if (_1121 > 9.9999997473787516355514526367188e-05)
        {
            _1130 = clamp(dot(_1116.xz, sunDirection.xz) / _1121, 0.0, 1.0);
        }
        else
        {
            _1130 = 0.0;
        }
        float _1157 = max((_1108.y - fogFloor) * fogThinning, -4.0);
        float _1160 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1161 = _1160 - _1157;
        float _1175;
        if (abs(_1161) > 0.001000000047497451305389404296875)
        {
            _1175 = (exp(-_1157) - exp(-_1160)) / _1161;
        }
        else
        {
            _1175 = exp(-_1157);
        }
        _1180 = mix(mix(fogColor, fogSunColor, vec3(_1130)) + (fogGlow * pow(clamp(dot(normalize(_1116), sunDirection), 0.0, 1.0), 12.0)), _1085, vec3(exp(((-fogThickness) * length(_1116)) * _1175)));
        break;
    } while(false);
    vec3 _1314;
    do
    {
        if (_1090)
        {
            _1314 = _1180;
            break;
        }
        vec3 _1187 = pass_TEXCOORD0 - mistEye;
        float _1191 = dot(_1187, mistAhead.xyz);
        vec2 _1205 = vec2(0.5) + ((vec2(dot(_1187, mistAcross.xyz), dot(_1187, mistUpward.xyz)) * 0.5) / vec2(max(_1191, 9.9999997473787516355514526367188e-05)));
        float _1213 = sqrt(clamp(_1191 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1216 = floor(_1213 + (-0.5));
        float _1217 = (_1213 - 1.0) - _1216;
        float _1218 = _1216 - 1.0;
        vec4 _1243;
        do
        {
            if (_1218 < 0.0)
            {
                _1243 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1233 = mistTile.xy * 0.5;
            _1243 = textureLod(mistMap, (vec2(_1218 - mistTile.z * trunc(_1218 / mistTile.z), floor(_1218 / mistTile.z)) + clamp(_1205, _1233, vec2(1.0) - _1233)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1244 = 0.5 - _1217;
        float _1250 = min(_1216 + 1.0, mistUpward.w - 1.0);
        vec4 _1275;
        do
        {
            if (_1250 < 0.0)
            {
                _1275 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1265 = mistTile.xy * 0.5;
            _1275 = textureLod(mistMap, (vec2(_1250 - mistTile.z * trunc(_1250 / mistTile.z), floor(_1250 / mistTile.z)) + clamp(_1205, _1265, vec2(1.0) - _1265)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1276 = 0.5 + _1217;
        vec4 _1304;
        do
        {
            if (_1216 < 0.0)
            {
                _1304 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1294 = mistTile.xy * 0.5;
            _1304 = textureLod(mistMap, (vec2(_1216 - mistTile.z * trunc(_1216 / mistTile.z), floor(_1216 / mistTile.z)) + clamp(_1205, _1294, vec2(1.0) - _1294)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1309 = ((_1243 * ((0.5 * _1244) * _1244)) + (_1304 * (0.75 - (_1217 * _1217)))) + (_1275 * ((0.5 * _1276) * _1276));
        _1314 = (_1180 * _1309.w) + _1309.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1314, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _224);
}
