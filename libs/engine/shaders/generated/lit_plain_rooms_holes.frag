// Made from lit_plain_rooms_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 5ef8b4a4308ec263
vec3 _194;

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
uniform int roomCount;
uniform float reflectionSize;
uniform float reflectionRows;
uniform int skyRow;
uniform vec4 roomPlace[4];
uniform vec4 roomLow[4];
uniform vec4 roomHigh[4];
uniform vec4 lightShadowPlace[8];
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
uniform sampler2D texture5;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
in vec4 pass_TEXCOORD2;
in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _213 = texture(texture0, pass_TEXCOORD1);
    vec4 _217 = (_213 * colDiffuse) * pass_TEXCOORD2;
    float _218 = _217.w;
    if (_218 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _224 = _217.xyz;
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
    vec3 _646;
    do
    {
        vec3 _593;
        bool _594;
        int _452 = 0;
        for (;;)
        {
            bool _463;
            if (_452 < 4)
            {
                _463 = _452 < roomCount;
            }
            else
            {
                _463 = false;
            }
            if (_463)
            {
                bool _479;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_452].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _479 = all(lessThan(pass_TEXCOORD0, roomHigh[_452].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _479 = false;
                }
                if (_479)
                {
                    float _486 = _425.x;
                    float _493;
                    if (_486 < 0.0)
                    {
                        _493 = min(_486, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _493 = max(_486, 9.9999997473787516355514526367188e-06);
                    }
                    float _494 = _425.y;
                    float _501;
                    if (_494 < 0.0)
                    {
                        _501 = min(_494, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _501 = max(_494, 9.9999997473787516355514526367188e-06);
                    }
                    float _502 = _425.z;
                    float _509;
                    if (_502 < 0.0)
                    {
                        _509 = min(_502, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _509 = max(_502, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _510 = vec3(_493, _501, _509);
                    vec3 _518 = max((roomLow[_452].xyz - pass_TEXCOORD0) / _510, (roomHigh[_452].xyz - pass_TEXCOORD0) / _510);
                    vec3 _531 = normalize((pass_TEXCOORD0 + (_510 * max(min(_518.x, min(_518.y, _518.z)), 0.0))) - roomPlace[_452].xyz);
                    float _535 = exp2(-floor((clamp((_338 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _541 = reflectionSize * _535;
                    vec3 _551 = _531 / vec3((abs(_531.x) + abs(_531.y)) + abs(_531.z));
                    vec2 _569;
                    if (_551.y >= 0.0)
                    {
                        _569 = _551.xz;
                    }
                    else
                    {
                        _569 = (vec2(1.0) - abs(_551.zx)) * vec2((_551.x < 0.0) ? (-1.0) : 1.0, (_551.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _593 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _535), float(_452)) + ((((((_569 * 0.5) + vec2(0.5)) * (_541 - 2.0)) + vec2(1.0)) / vec2(_541)) * _535)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _422, clamp(_338 * 2.0, 0.0, 1.0));
                    _594 = true;
                    break;
                }
                _452++;
                continue;
            }
            else
            {
                _593 = _194;
                _594 = false;
                break;
            }
        }
        if (_594)
        {
            _646 = _593;
            break;
        }
        vec3 _644;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _603 = _425 * _425;
                _644 = (((ambientCube[int(_425.x < 0.0)] * _603.x) + (ambientCube[(_425.y < 0.0) ? 3 : 2] * _603.y)) + (ambientCube[(_425.z < 0.0) ? 5 : 4] * _603.z)).xyz;
                break;
            }
            float _632 = _425.y;
            _644 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_632, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _348, 0.0199999995529651641845703125 + _348, _632)));
            break;
        } while(false);
        _646 = _644 * _422;
        break;
    } while(false);
    vec3 _649 = ((_423 * _340) + (_646 * ((_342 * _438.x) + vec3(_438.y * clamp(50.0 * _342.y, 0.0, 1.0))))) * _272;
    vec3 _925;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _659 = normalize(_347 + _238);
        vec3 _660 = cross(_324, _659);
        float _662 = clamp(dot(_347, _659), 0.0, 1.0);
        float _665 = clamp(dot(_324, _659), 0.0, 1.0) * _349;
        float _669 = _349 / (dot(_660, _660) + (_665 * _665));
        float _921;
        do
        {
            vec3 _690 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _691 = dFdx(_690);
            vec3 _692 = dFdy(_690);
            if (shadowsEnabled == 0)
            {
                _921 = 0.0;
                break;
            }
            float _698 = dot(_234, _347);
            if (_698 <= 0.0)
            {
                _921 = 1.0;
                break;
            }
            float _702 = _690.z;
            if (_702 > 1.0)
            {
                _921 = 0.0;
                break;
            }
            float _709 = 1.0 - (20.0 * shadowTexel);
            vec2 _713 = _690.xy - vec2(0.5);
            vec2 _718 = abs((_713 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _722 = max(_718.x, _718.y) * 2.0;
            bool _729;
            if (_722 >= _709)
            {
                _729 = shadowCount > 1;
            }
            else
            {
                _729 = false;
            }
            int _730 = int(_729);
            bool _731 = false;
            bool _732 = true;
            float _748;
            if (!_729)
            {
                _748 = _722;
            }
            else
            {
                vec2 _743 = abs((_713 * shadowAreas[1].x) + shadowAreas[1].yz);
                _748 = max(_743.x, _743.y) * 2.0;
            }
            if (_748 >= _709)
            {
                _921 = 0.0;
                break;
            }
            float _757 = _691.x;
            float _758 = _692.y;
            float _760 = _691.y;
            float _761 = _692.x;
            float _764 = _691.z;
            float _766 = _692.z;
            vec3 _796 = vec3(_691.xy * shadowAreas[_730].x, _764);
            vec3 _801 = vec3(_692.xy * shadowAreas[_730].x, _766);
            int _804 = 0;
            int _805 = 0;
            float _811 = shadowTexel * 0.75;
            float _812 = _702 - ((shadowTexelDepth / shadowAreas[_730].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_698 * _698, 1.0)) / _698, ((length(vec2((_764 * _758) - (_760 * _766), (_757 * _766) - (_764 * _761))) / max(abs((_757 * _758) - (_760 * _761)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _818 = abs(_796.xy) + abs(_801.xy);
            float _822 = max(max(_818.x, _818.y), 1.0000000116860974230803549289703e-07);
            float _825 = min(1.0, (10.0 * shadowTexel) / _822);
            float _826 = 0.560000002384185791015625 * _825;
            vec3 _827 = _796 * _826;
            float _828 = 0.189999997615814208984375 * _825;
            vec3 _829 = _796 * _828;
            vec3 _830 = _801 * _826;
            vec3 _831 = _801 * _828;
            float _833 = shadowTexel * (-0.75);
            vec3 _835 = (_829 + _830) + vec3(_833, _833, 0.0);
            vec2 _839 = vec2(float(_730 - 2 * (_730 / 2)), 0.0) + vec3(((_713 * shadowAreas[_730].x) + vec2(0.5)) + shadowAreas[_730].yz, _812).xy;
            vec3 _852 = (_827 - _831) + vec3(_811, _833, 0.0);
            vec3 _866 = (_831 - _827) + vec3(_833, _811, 0.0);
            vec3 _880 = (vec3(_811, _811, 0.0) - _829) - _830;
            float _893 = 2.5 * shadowTexel;
            float _904 = clamp(((((((textureLod(shadowMap, vec3((_839 + _835.xy) * shadowSpace, _812 + min(_835.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_839 + _852.xy) * shadowSpace, _812 + min(_852.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_839 + _866.xy) * shadowSpace, _812 + min(_866.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_839 + _880.xy) * shadowSpace, _812 + min(_880.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _893 / clamp(1.5 * _822, shadowTexel * 0.3125, _893), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _905 = 2;
            int _906 = 1;
            float _920;
            if ((_729 ? 2 : 1) < shadowCount)
            {
                _920 = 1.0 - _904;
            }
            else
            {
                _920 = (1.0 - _904) * clamp((_709 - _748) * 8.3333339691162109375, 0.0, 1.0);
            }
            _921 = _920;
            break;
        } while(false);
        _925 = _649 + (((sunColor * clamp(dot(_324, _347), 0.0, 1.0)) * (_340 + (_342 * min((_669 * _669) / (max(_662 * _662, 0.100000001490116119384765625) * ((_349 * 4.0) + 2.0)), 64.0)))) * (1.0 - _921));
    }
    else
    {
        _925 = _649;
    }
    vec3 _927;
    _927 = _925;
    vec3 _928;
    int _930 = 0;
    for (;;)
    {
        bool _940;
        if (_930 < 32)
        {
            _940 = _930 < lightCount;
        }
        else
        {
            _940 = false;
        }
        if (_940)
        {
            vec3 _945 = lightPlace[_930].xyz - pass_TEXCOORD0;
            float _946 = dot(_945, _945);
            float _949 = lightPlace[_930].w * lightPlace[_930].w;
            if (_946 < _949)
            {
                int _960 = int(lightColor[_930].w);
                int _961 = _960 & 3;
                vec3 _974;
                if (_961 >= 2)
                {
                    _974 = _945 + (lightSide[_930].xyz * clamp((-dot(_945, lightSide[_930].xyz)) / max(dot(lightSide[_930].xyz, lightSide[_930].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _974 = _945;
                }
                float _975 = dot(_974, _974);
                vec3 _978 = _974 * inversesqrt(max(_975, 9.9999999747524270787835121154785e-07));
                float _979 = _946 / _949;
                float _982 = clamp(1.0 - (_979 * _979), 0.0, 1.0);
                float _988 = (_982 * _982) / max(_975, max(lightAim[_930].w * lightAim[_930].w, 0.00999999977648258209228515625));
                float _1012;
                if (_961 == 1)
                {
                    float _1000 = clamp((dot(-_978, lightAim[_930].xyz) - lightSide[_930].x) * lightSide[_930].y, 0.0, 1.0);
                    _1012 = _988 * (_1000 * _1000);
                }
                else
                {
                    float _1011;
                    if (_961 == 2)
                    {
                        _1011 = _988 * clamp(-dot(_978, lightAim[_930].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1011 = _988;
                    }
                    _1012 = _1011;
                }
                bvec3 _1015 = bvec3((_960 & 64) != 0);
                vec3 _1023 = normalize(_978 + _238);
                vec3 _1024 = cross(_324, _1023);
                float _1026 = clamp(dot(_978, _1023), 0.0, 1.0);
                float _1029 = clamp(dot(_324, _1023), 0.0, 1.0) * _349;
                float _1033 = _349 / (dot(_1024, _1024) + (_1029 * _1029));
                _928 = _927 + ((min(lightColor[_930].xyz * _1012, vec3(1000.0)) * clamp(dot(_324, _978), 0.0, 1.0)) * (vec3(_1015.x ? vec3(0.0).x : _340.x, _1015.y ? vec3(0.0).y : _340.y, _1015.z ? vec3(0.0).z : _340.z) + (_342 * min((_1033 * _1033) / (max(_1026 * _1026, 0.100000001490116119384765625) * ((_349 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _928 = _927;
            }
            _927 = _928;
            _930++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1065;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1058 = texture(texture5, pass_TEXCOORD1).xyz;
        _1065 = surfaceGlow.xyz * (_1058 * ((_1058 * ((_1058 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1065 = surfaceGlow.xyz;
    }
    vec3 _1069 = (_927 + _1065) * exposure;
    vec3 _1142;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1142 = _1069;
            break;
        }
        vec3 _1077 = pass_TEXCOORD0 - viewPos;
        float _1079 = max(length(_1077), 0.001000000047497451305389404296875);
        float _1081 = dot(_1077, sunDirection) / _1079;
        float _1084 = airAhead * airAhead;
        float _1090 = inversesqrt(max((1.0 + _1084) - ((2.0 * airAhead) * _1081), 9.9999997473787516355514526367188e-05));
        float _1119 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1122 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1123 = _1122 - _1119;
        float _1137;
        if (abs(_1123) > 0.001000000047497451305389404296875)
        {
            _1137 = (exp(-_1119) - exp(-_1122)) / _1123;
        }
        else
        {
            _1137 = exp(-_1119);
        }
        _1142 = mix(((airEven * (1.0 + (_1081 * _1081))) + (airForward * ((((1.0 - _1084) * _1090) * _1090) * _1090))) + airAround, _1069, exp((-airHides) * (_1079 * _1137)));
        break;
    } while(false);
    vec3 _1180;
    if (isUnbounded != 0)
    {
        _1180 = _1142;
    }
    else
    {
        vec3 _1179;
        do
        {
            float _1155 = max(_1142.x, max(_1142.y, _1142.z));
            if (_1155 < 0.7599999904632568359375)
            {
                _1179 = _1142;
                break;
            }
            float _1161 = 1.0 - (0.0576000027358531951904296875 / (_1155 + (-0.519999980926513671875)));
            _1179 = mix(mix(vec3(_1161), (_1142 * _1161) / vec3(_1155), vec3(1.0 / ((0.1500000059604644775390625 * (_1155 - _1161)) + 1.0))), mix(_1142, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1142, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1142)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1180 = _1179;
    }
    vec3 _1252;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1252 = _1180;
            break;
        }
        vec3 _1188 = pass_TEXCOORD0 - viewPos;
        vec2 _1189 = _1188.xz;
        float _1194 = sqrt(dot(_1189, _1189) * dot(sunDirection.xz, sunDirection.xz));
        float _1202;
        if (_1194 > 9.9999997473787516355514526367188e-05)
        {
            _1202 = clamp(dot(_1189, sunDirection.xz) / _1194, 0.0, 1.0);
        }
        else
        {
            _1202 = 0.0;
        }
        float _1229 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1232 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1233 = _1232 - _1229;
        float _1247;
        if (abs(_1233) > 0.001000000047497451305389404296875)
        {
            _1247 = (exp(-_1229) - exp(-_1232)) / _1233;
        }
        else
        {
            _1247 = exp(-_1229);
        }
        _1252 = mix(mix(fogColor, fogSunColor, vec3(_1202)) + (fogGlow * pow(clamp(dot(normalize(_1188), sunDirection), 0.0, 1.0), 12.0)), _1180, vec3(exp(((-fogThickness) * length(_1188)) * _1247)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1252, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _218);
}
