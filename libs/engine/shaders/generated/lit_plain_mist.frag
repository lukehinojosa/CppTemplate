// Made from lit_plain_mist.frag.hlsl by tools/build_shaders.py; edit that file instead. 388c8d92677f2845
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
    vec3 _224 = _223.xyz;
    vec3 _229 = _224 * ((_224 * ((_224 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _234 = normalize(pass_TEXCOORD3);
    vec3 _238 = normalize(viewPos - pass_TEXCOORD0);
    float _251;
    if ((surfaceMaps & 1) != 0)
    {
        _251 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _251 = surfaceNumbers.x;
    }
    float _262;
    if ((surfaceMaps & 4) != 0)
    {
        _262 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _262 = surfaceNumbers.y;
    }
    float _272;
    if ((surfaceMaps & 8) != 0)
    {
        _272 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _272 = 1.0;
    }
    vec3 _324;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _287 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _288 = dFdx(pass_TEXCOORD0);
        vec2 _290 = dFdx(pass_TEXCOORD1);
        vec2 _291 = dFdy(pass_TEXCOORD1);
        vec3 _292 = cross(dFdy(pass_TEXCOORD0), _234);
        vec3 _293 = cross(_234, _288);
        vec3 _298 = (_292 * _290.x) + (_293 * _291.x);
        vec3 _303 = (_292 * _290.y) + (_293 * _291.y);
        float _312 = inversesqrt(max(max(dot(_298, _298), dot(_303, _303)), 9.9999996826552253889678874634872e-21)) * ((dot(_288, _292) < 0.0) ? (-1.0) : 1.0);
        _324 = normalize((((_298 * _312) * _287.x) - ((_303 * _312) * _287.y)) + (_234 * _287.z));
    }
    else
    {
        _324 = _234;
    }
    float _325 = clamp(_262, 0.07999999821186065673828125, 1.0);
    vec3 _326 = dFdx(_324);
    vec3 _327 = dFdy(_324);
    float _332 = _325 * _325;
    float _338 = sqrt(sqrt(clamp((_332 * _332) + min(0.25 * (dot(_326, _326) + dot(_327, _327)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _340 = _229 * (1.0 - _251);
    vec3 _342 = mix(vec3(0.039999999105930328369140625), _229, vec3(_251));
    vec3 _347 = normalize(sunDirection);
    float _348 = _338 * _338;
    float _349 = max(_348, 0.02999999932944774627685546875);
    vec3 _350 = _324 * _324;
    vec3 _374 = (((ambientCube[int(_324.x < 0.0)] * _350.x) + (ambientCube[(_324.y < 0.0) ? 3 : 2] * _350.y)) + (ambientCube[(_324.z < 0.0) ? 5 : 4] * _350.z)).xyz;
    float _422;
    vec3 _423;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _383 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _388 = _234 * _234;
        vec3 _416 = ((_383 * _383) * bakedRange) * clamp(_374 / max((((ambientCube[int(_234.x < 0.0)] * _388.x) + (ambientCube[(_234.y < 0.0) ? 3 : 2] * _388.y)) + (ambientCube[(_234.z < 0.0) ? 5 : 4] * _388.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _422 = clamp(dot(_416, vec3(0.333000004291534423828125)) / max(dot(_374, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _423 = _416;
    }
    else
    {
        _422 = 1.0;
        _423 = _374;
    }
    vec3 _425 = reflect(-_238, _324);
    vec4 _427 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _338) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _428 = _427.x;
    vec2 _438 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_428 * _428, exp2((-9.27999973297119140625) * max(dot(_324, _238), 0.001000000047497451305389404296875))) * _428) + _427.y)) + _427.zw;
    vec3 _497;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _456 = _425 * _425;
            _497 = (((ambientCube[int(_425.x < 0.0)] * _456.x) + (ambientCube[(_425.y < 0.0) ? 3 : 2] * _456.y)) + (ambientCube[(_425.z < 0.0) ? 5 : 4] * _456.z)).xyz;
            break;
        }
        float _485 = _425.y;
        _497 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_485, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _348, 0.0199999995529651641845703125 + _348, _485)));
        break;
    } while(false);
    vec3 _501 = ((_423 * _340) + ((_497 * _422) * ((_342 * _438.x) + vec3(_438.y * clamp(50.0 * _342.y, 0.0, 1.0))))) * _272;
    vec3 _824;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _747;
        do
        {
            vec3 _516 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _517 = dFdx(_516);
            vec3 _518 = dFdy(_516);
            if (shadowsEnabled == 0)
            {
                _747 = 0.0;
                break;
            }
            float _524 = dot(_234, _347);
            if (_524 <= 0.0)
            {
                _747 = 1.0;
                break;
            }
            float _528 = _516.z;
            if (_528 > 1.0)
            {
                _747 = 0.0;
                break;
            }
            float _535 = 1.0 - (32.0 * shadowTexel);
            vec2 _539 = _516.xy - vec2(0.5);
            vec2 _544 = abs((_539 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _548 = max(_544.x, _544.y) * 2.0;
            bool _555;
            if (_548 >= _535)
            {
                _555 = shadowCount > 1;
            }
            else
            {
                _555 = false;
            }
            int _556 = int(_555);
            bool _557 = false;
            bool _558 = true;
            float _574;
            if (!_555)
            {
                _574 = _548;
            }
            else
            {
                vec2 _569 = abs((_539 * shadowAreas[1].x) + shadowAreas[1].yz);
                _574 = max(_569.x, _569.y) * 2.0;
            }
            if (_574 >= _535)
            {
                _747 = 0.0;
                break;
            }
            float _583 = _517.x;
            float _584 = _518.y;
            float _586 = _517.y;
            float _587 = _518.x;
            float _590 = _517.z;
            float _592 = _518.z;
            vec3 _622 = vec3(_517.xy * shadowAreas[_556].x, _590);
            vec3 _627 = vec3(_518.xy * shadowAreas[_556].x, _592);
            int _630 = 0;
            int _631 = 0;
            float _637 = shadowTexel * 0.75;
            float _638 = _528 - ((shadowTexelDepth / shadowAreas[_556].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_524 * _524, 1.0)) / _524, ((length(vec2((_590 * _584) - (_586 * _592), (_583 * _592) - (_590 * _587))) / max(abs((_583 * _584) - (_586 * _587)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _644 = abs(_622.xy) + abs(_627.xy);
            float _648 = max(max(_644.x, _644.y), 1.0000000116860974230803549289703e-07);
            float _651 = min(1.0, (10.0 * shadowTexel) / _648);
            float _652 = 0.560000002384185791015625 * _651;
            vec3 _653 = _622 * _652;
            float _654 = 0.189999997615814208984375 * _651;
            vec3 _655 = _622 * _654;
            vec3 _656 = _627 * _652;
            vec3 _657 = _627 * _654;
            float _659 = shadowTexel * (-0.75);
            vec3 _661 = (_655 + _656) + vec3(_659, _659, 0.0);
            vec2 _665 = vec2(float(_556 - 2 * (_556 / 2)), 0.0) + vec3(((_539 * shadowAreas[_556].x) + vec2(0.5)) + shadowAreas[_556].yz, _638).xy;
            vec3 _678 = (_653 - _657) + vec3(_637, _659, 0.0);
            vec3 _692 = (_657 - _653) + vec3(_659, _637, 0.0);
            vec3 _706 = (vec3(_637, _637, 0.0) - _655) - _656;
            float _719 = 2.5 * shadowTexel;
            float _730 = clamp(((((((textureLod(shadowMap, vec3((_665 + _661.xy) * shadowSpace, _638 + min(_661.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_665 + _678.xy) * shadowSpace, _638 + min(_678.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_665 + _692.xy) * shadowSpace, _638 + min(_692.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_665 + _706.xy) * shadowSpace, _638 + min(_706.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _719 / clamp(1.5 * _648, shadowTexel * 0.3125, _719), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _731 = 2;
            int _732 = 1;
            float _746;
            if ((_555 ? 2 : 1) < shadowCount)
            {
                _746 = 1.0 - _730;
            }
            else
            {
                _746 = (1.0 - _730) * clamp((_535 - _574) * 8.3333339691162109375, 0.0, 1.0);
            }
            _747 = _746;
            break;
        } while(false);
        vec3 _752 = normalize(_347 + _238);
        vec3 _753 = cross(_324, _752);
        float _755 = clamp(dot(_347, _752), 0.0, 1.0);
        float _758 = clamp(dot(_324, _752), 0.0, 1.0) * _349;
        float _762 = _349 / (dot(_753, _753) + (_758 * _758));
        float _820;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _820 = 1.0;
                break;
            }
            vec2 _797 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _799 = abs(_797 - vec2(0.5));
            _820 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _797, 0.0).x, clamp((0.5 - max(_799.x, _799.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _824 = _501 + (((sunColor * clamp(dot(_324, _347), 0.0, 1.0)) * (_340 + (_342 * min((_762 * _762) / (max(_755 * _755, 0.100000001490116119384765625) * ((_349 * 4.0) + 2.0)), 64.0)))) * ((1.0 - _747) * _820));
    }
    else
    {
        _824 = _501;
    }
    vec3 _826;
    _826 = _824;
    vec3 _827;
    int _829 = 0;
    for (;;)
    {
        bool _839;
        if (_829 < 32)
        {
            _839 = _829 < lightCount;
        }
        else
        {
            _839 = false;
        }
        if (_839)
        {
            vec3 _844 = lightPlace[_829].xyz - pass_TEXCOORD0;
            float _845 = dot(_844, _844);
            float _848 = lightPlace[_829].w * lightPlace[_829].w;
            if (_845 < _848)
            {
                int _859 = int(lightColor[_829].w);
                int _860 = _859 & 3;
                vec3 _873;
                if (_860 >= 2)
                {
                    _873 = _844 + (lightSide[_829].xyz * clamp((-dot(_844, lightSide[_829].xyz)) / max(dot(lightSide[_829].xyz, lightSide[_829].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _873 = _844;
                }
                float _874 = dot(_873, _873);
                vec3 _877 = _873 * inversesqrt(max(_874, 9.9999999747524270787835121154785e-07));
                float _878 = _845 / _848;
                float _881 = clamp(1.0 - (_878 * _878), 0.0, 1.0);
                float _887 = (_881 * _881) / max(_874, max(lightAim[_829].w * lightAim[_829].w, 0.00999999977648258209228515625));
                float _911;
                if (_860 == 1)
                {
                    float _899 = clamp((dot(-_877, lightAim[_829].xyz) - lightSide[_829].x) * lightSide[_829].y, 0.0, 1.0);
                    _911 = _887 * (_899 * _899);
                }
                else
                {
                    float _910;
                    if (_860 == 2)
                    {
                        _910 = _887 * clamp(-dot(_877, lightAim[_829].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _910 = _887;
                    }
                    _911 = _910;
                }
                bvec3 _914 = bvec3((_859 & 64) != 0);
                vec3 _922 = normalize(_877 + _238);
                vec3 _923 = cross(_324, _922);
                float _925 = clamp(dot(_877, _922), 0.0, 1.0);
                float _928 = clamp(dot(_324, _922), 0.0, 1.0) * _349;
                float _932 = _349 / (dot(_923, _923) + (_928 * _928));
                _827 = _826 + ((min(lightColor[_829].xyz * _911, vec3(1000.0)) * clamp(dot(_324, _877), 0.0, 1.0)) * (vec3(_914.x ? vec3(0.0).x : _340.x, _914.y ? vec3(0.0).y : _340.y, _914.z ? vec3(0.0).z : _340.z) + (_342 * min((_932 * _932) / (max(_925 * _925, 0.100000001490116119384765625) * ((_349 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _827 = _826;
            }
            _826 = _827;
            _829++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _964;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _957 = texture(texture5, pass_TEXCOORD1).xyz;
        _964 = surfaceGlow.xyz * (_957 * ((_957 * ((_957 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _964 = surfaceGlow.xyz;
    }
    vec3 _968 = (_826 + _964) * exposure;
    vec3 _1041;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1041 = _968;
            break;
        }
        vec3 _976 = pass_TEXCOORD0 - viewPos;
        float _978 = max(length(_976), 0.001000000047497451305389404296875);
        float _980 = dot(_976, sunDirection) / _978;
        float _983 = airAhead * airAhead;
        float _989 = inversesqrt(max((1.0 + _983) - ((2.0 * airAhead) * _980), 9.9999997473787516355514526367188e-05));
        float _1018 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1021 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1022 = _1021 - _1018;
        float _1036;
        if (abs(_1022) > 0.001000000047497451305389404296875)
        {
            _1036 = (exp(-_1018) - exp(-_1021)) / _1022;
        }
        else
        {
            _1036 = exp(-_1018);
        }
        _1041 = mix(((airEven * (1.0 + (_980 * _980))) + (airForward * ((((1.0 - _983) * _989) * _989) * _989))) + airAround, _968, exp((-airHides) * (_978 * _1036)));
        break;
    } while(false);
    vec3 _1079;
    if (isUnbounded != 0)
    {
        _1079 = _1041;
    }
    else
    {
        vec3 _1078;
        do
        {
            float _1054 = max(_1041.x, max(_1041.y, _1041.z));
            if (_1054 < 0.7599999904632568359375)
            {
                _1078 = _1041;
                break;
            }
            float _1060 = 1.0 - (0.0576000027358531951904296875 / (_1054 + (-0.519999980926513671875)));
            _1078 = mix(mix(vec3(_1060), (_1041 * _1060) / vec3(_1054), vec3(1.0 / ((0.1500000059604644775390625 * (_1054 - _1060)) + 1.0))), mix(_1041, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1041, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1041)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1079 = _1078;
    }
    bool _1084;
    vec3 _1102;
    do
    {
        _1084 = mistAhead.w <= 0.0;
        if (_1084)
        {
            _1102 = viewPos;
            break;
        }
        vec3 _1089 = pass_TEXCOORD0 - mistEye;
        _1102 = mistEye + (_1089 * min(1.0 / max(dot(_1089, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1174;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1174 = _1079;
            break;
        }
        vec3 _1110 = pass_TEXCOORD0 - _1102;
        float _1115 = sqrt(dot(_1110, _1110) * dot(sunDirection.xz, sunDirection.xz));
        float _1124;
        if (_1115 > 9.9999997473787516355514526367188e-05)
        {
            _1124 = clamp(dot(_1110.xz, sunDirection.xz) / _1115, 0.0, 1.0);
        }
        else
        {
            _1124 = 0.0;
        }
        float _1151 = max((_1102.y - fogFloor) * fogThinning, -4.0);
        float _1154 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1155 = _1154 - _1151;
        float _1169;
        if (abs(_1155) > 0.001000000047497451305389404296875)
        {
            _1169 = (exp(-_1151) - exp(-_1154)) / _1155;
        }
        else
        {
            _1169 = exp(-_1151);
        }
        _1174 = mix(mix(fogColor, fogSunColor, vec3(_1124)) + (fogGlow * pow(clamp(dot(normalize(_1110), sunDirection), 0.0, 1.0), 12.0)), _1079, vec3(exp(((-fogThickness) * length(_1110)) * _1169)));
        break;
    } while(false);
    vec3 _1308;
    do
    {
        if (_1084)
        {
            _1308 = _1174;
            break;
        }
        vec3 _1181 = pass_TEXCOORD0 - mistEye;
        float _1185 = dot(_1181, mistAhead.xyz);
        vec2 _1199 = vec2(0.5) + ((vec2(dot(_1181, mistAcross.xyz), dot(_1181, mistUpward.xyz)) * 0.5) / vec2(max(_1185, 9.9999997473787516355514526367188e-05)));
        float _1207 = sqrt(clamp(_1185 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1210 = floor(_1207 + (-0.5));
        float _1211 = (_1207 - 1.0) - _1210;
        float _1212 = _1210 - 1.0;
        vec4 _1237;
        do
        {
            if (_1212 < 0.0)
            {
                _1237 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1227 = mistTile.xy * 0.5;
            _1237 = textureLod(mistMap, (vec2(_1212 - mistTile.z * trunc(_1212 / mistTile.z), floor(_1212 / mistTile.z)) + clamp(_1199, _1227, vec2(1.0) - _1227)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1238 = 0.5 - _1211;
        float _1244 = min(_1210 + 1.0, mistUpward.w - 1.0);
        vec4 _1269;
        do
        {
            if (_1244 < 0.0)
            {
                _1269 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1259 = mistTile.xy * 0.5;
            _1269 = textureLod(mistMap, (vec2(_1244 - mistTile.z * trunc(_1244 / mistTile.z), floor(_1244 / mistTile.z)) + clamp(_1199, _1259, vec2(1.0) - _1259)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1270 = 0.5 + _1211;
        vec4 _1298;
        do
        {
            if (_1210 < 0.0)
            {
                _1298 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1288 = mistTile.xy * 0.5;
            _1298 = textureLod(mistMap, (vec2(_1210 - mistTile.z * trunc(_1210 / mistTile.z), floor(_1210 / mistTile.z)) + clamp(_1199, _1288, vec2(1.0) - _1288)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1303 = ((_1237 * ((0.5 * _1238) * _1238)) + (_1298 * (0.75 - (_1211 * _1211)))) + (_1269 * ((0.5 * _1270) * _1270));
        _1308 = (_1174 * _1303.w) + _1303.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1308, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _223.w);
}
