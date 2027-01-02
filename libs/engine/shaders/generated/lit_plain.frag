// Made from lit_plain.frag.hlsl by tools/build_shaders.py; edit that file instead. 69073937a4e1eb19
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
    vec4 _220 = texture(texture0, pass_TEXCOORD1);
    vec4 _225 = (_220 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _226 = _225.xyz;
    vec3 _231 = _226 * ((_226 * ((_226 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _236 = normalize(pass_TEXCOORD3);
    vec3 _240 = normalize(viewPos - pass_TEXCOORD0);
    float _253;
    if ((surfaceMaps & 1) != 0)
    {
        _253 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _253 = surfaceNumbers.x;
    }
    float _264;
    if ((surfaceMaps & 4) != 0)
    {
        _264 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _264 = surfaceNumbers.y;
    }
    float _274;
    if ((surfaceMaps & 8) != 0)
    {
        _274 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _274 = 1.0;
    }
    vec3 _326;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _289 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _290 = dFdx(pass_TEXCOORD1);
        vec2 _291 = dFdy(pass_TEXCOORD1);
        vec3 _292 = dFdx(pass_TEXCOORD0);
        vec3 _294 = cross(dFdy(pass_TEXCOORD0), _236);
        vec3 _295 = cross(_236, _292);
        vec3 _300 = (_294 * _290.x) + (_295 * _291.x);
        vec3 _305 = (_294 * _290.y) + (_295 * _291.y);
        float _314 = inversesqrt(max(max(dot(_300, _300), dot(_305, _305)), 9.9999996826552253889678874634872e-21)) * ((dot(_292, _294) < 0.0) ? (-1.0) : 1.0);
        _326 = normalize((((_300 * _314) * _289.x) - ((_305 * _314) * _289.y)) + (_236 * _289.z));
    }
    else
    {
        _326 = _236;
    }
    vec3 _374;
    float _375;
    if (surfaceWetness > 0.0)
    {
        vec3 _332 = pass_TEXCOORD0 * 9.0;
        float _333 = _332.x;
        float _334 = _332.z;
        float _342 = _332.y;
        float _367 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_333 + (2.099999904632568359375 * sin(_334 * 0.699999988079071044921875))) + sin((_334 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_333 * 0.800000011920928955078125) + _342)))) + (0.5 * sin(((_333 + _334) * 2.900000095367431640625) + (_342 * 2.0)))) * 0.01200000010430812835693359375)));
        _374 = _231 * mix(1.0, 0.5, _367 * (1.0 - _253));
        _375 = mix(_264, min(_264, 0.180000007152557373046875), _367);
    }
    else
    {
        _374 = _231;
        _375 = _264;
    }
    float _376 = clamp(_375, 0.07999999821186065673828125, 1.0);
    vec3 _377 = dFdx(_326);
    vec3 _378 = dFdy(_326);
    float _383 = _376 * _376;
    float _389 = sqrt(sqrt(clamp((_383 * _383) + min(0.25 * (dot(_377, _377) + dot(_378, _378)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _391 = _374 * (1.0 - _253);
    vec3 _398 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _374, vec3(_253));
    vec3 _403 = normalize(sunDirection);
    float _404 = _389 * _389;
    float _405 = max(_404, 0.02999999932944774627685546875);
    vec3 _406 = _326 * _326;
    float _412 = _406.x;
    float _419 = _406.y;
    float _427 = _406.z;
    vec3 _430 = (((ambientCube[int(_326.x < 0.0)] * _412) + (ambientCube[(_326.y < 0.0) ? 3 : 2] * _419)) + (ambientCube[(_326.z < 0.0) ? 5 : 4] * _427)).xyz;
    float _478;
    vec3 _479;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _439 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _444 = _236 * _236;
        vec3 _472 = ((_439 * _439) * bakedRange) * clamp(_430 / max((((ambientCube[int(_236.x < 0.0)] * _444.x) + (ambientCube[(_236.y < 0.0) ? 3 : 2] * _444.y)) + (ambientCube[(_236.z < 0.0) ? 5 : 4] * _444.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _478 = clamp(dot(_472, vec3(0.333000004291534423828125)) / max(dot(_430, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _479 = _472;
    }
    else
    {
        _478 = 1.0;
        _479 = _430;
    }
    vec3 _485 = reflect(-_240, _326);
    vec4 _487 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _389) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _488 = _487.x;
    vec2 _498 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_488 * _488, exp2((-9.27999973297119140625) * max(dot(_326, _240), 0.001000000047497451305389404296875))) * _488) + _487.y)) + _487.zw;
    vec3 _557;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _516 = _485 * _485;
            _557 = (((ambientCube[int(_485.x < 0.0)] * _516.x) + (ambientCube[(_485.y < 0.0) ? 3 : 2] * _516.y)) + (ambientCube[(_485.z < 0.0) ? 5 : 4] * _516.z)).xyz;
            break;
        }
        float _545 = _485.y;
        _557 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_545, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _404, 0.0199999995529651641845703125 + _404, _545)));
        break;
    } while(false);
    vec3 _561 = (((_479 * (1.0 + surfaceMoreSky)) * _391) + ((_557 * _478) * ((_398 * _498.x) + vec3(_498.y * clamp(50.0 * _398.y, 0.0, 1.0))))) * _274;
    vec3 _593;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _567 = -_326;
        _593 = _561 + ((((((ambientCube[int(_567.x < 0.0)] * _412) + (ambientCube[(_567.y < 0.0) ? 3 : 2] * _419)) + (ambientCube[(_567.z < 0.0) ? 5 : 4] * _427)).xyz * surfaceGlow.w) * _391) * _274);
    }
    else
    {
        _593 = _561;
    }
    vec3 _922;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _839;
        do
        {
            vec3 _608 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _609 = dFdx(_608);
            vec3 _610 = dFdy(_608);
            if (shadowsEnabled == 0)
            {
                _839 = 0.0;
                break;
            }
            float _616 = dot(_236, _403);
            if (_616 <= 0.0)
            {
                _839 = 1.0;
                break;
            }
            float _620 = _608.z;
            if (_620 > 1.0)
            {
                _839 = 0.0;
                break;
            }
            float _627 = 1.0 - (32.0 * shadowTexel);
            vec2 _631 = _608.xy - vec2(0.5);
            vec2 _636 = abs((_631 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _640 = max(_636.x, _636.y) * 2.0;
            bool _647;
            if (_640 >= _627)
            {
                _647 = shadowCount > 1;
            }
            else
            {
                _647 = false;
            }
            int _648 = int(_647);
            bool _649 = false;
            bool _650 = true;
            float _666;
            if (!_647)
            {
                _666 = _640;
            }
            else
            {
                vec2 _661 = abs((_631 * shadowAreas[1].x) + shadowAreas[1].yz);
                _666 = max(_661.x, _661.y) * 2.0;
            }
            if (_666 >= _627)
            {
                _839 = 0.0;
                break;
            }
            float _675 = _609.x;
            float _676 = _610.y;
            float _678 = _609.y;
            float _679 = _610.x;
            float _682 = _609.z;
            float _684 = _610.z;
            vec3 _714 = vec3(_609.xy * shadowAreas[_648].x, _682);
            vec3 _719 = vec3(_610.xy * shadowAreas[_648].x, _684);
            int _722 = 0;
            int _723 = 0;
            float _729 = shadowTexel * 0.75;
            float _730 = _620 - ((shadowTexelDepth / shadowAreas[_648].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_616 * _616, 1.0)) / _616, ((length(vec2((_682 * _676) - (_678 * _684), (_675 * _684) - (_682 * _679))) / max(abs((_675 * _676) - (_678 * _679)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _736 = abs(_714.xy) + abs(_719.xy);
            float _740 = max(max(_736.x, _736.y), 1.0000000116860974230803549289703e-07);
            float _743 = min(1.0, (10.0 * shadowTexel) / _740);
            float _744 = 0.560000002384185791015625 * _743;
            vec3 _745 = _714 * _744;
            float _746 = 0.189999997615814208984375 * _743;
            vec3 _747 = _714 * _746;
            vec3 _748 = _719 * _744;
            vec3 _749 = _719 * _746;
            float _751 = shadowTexel * (-0.75);
            vec3 _753 = (_747 + _748) + vec3(_751, _751, 0.0);
            vec2 _757 = vec2(float(_648 - 2 * (_648 / 2)), 0.0) + vec3(((_631 * shadowAreas[_648].x) + vec2(0.5)) + shadowAreas[_648].yz, _730).xy;
            vec3 _770 = (_745 - _749) + vec3(_729, _751, 0.0);
            vec3 _784 = (_749 - _745) + vec3(_751, _729, 0.0);
            vec3 _798 = (vec3(_729, _729, 0.0) - _747) - _748;
            float _811 = 2.5 * shadowTexel;
            float _822 = clamp(((((((textureLod(shadowMap, vec3((_757 + _753.xy) * shadowSpace, _730 + min(_753.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_757 + _770.xy) * shadowSpace, _730 + min(_770.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_757 + _784.xy) * shadowSpace, _730 + min(_784.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_757 + _798.xy) * shadowSpace, _730 + min(_798.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _811 / clamp(1.5 * _740, shadowTexel * 0.3125, _811), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _823 = 2;
            int _824 = 1;
            float _838;
            if ((_647 ? 2 : 1) < shadowCount)
            {
                _838 = 1.0 - _822;
            }
            else
            {
                _838 = (1.0 - _822) * clamp((_627 - _666) * 8.3333339691162109375, 0.0, 1.0);
            }
            _839 = _838;
            break;
        } while(false);
        float _841 = dot(_326, _403);
        vec3 _844 = normalize(_403 + _240);
        vec3 _845 = cross(_326, _844);
        float _847 = clamp(dot(_403, _844), 0.0, 1.0);
        float _850 = clamp(dot(_326, _844), 0.0, 1.0) * _405;
        float _854 = _405 / (dot(_845, _845) + (_850 * _850));
        float _918;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _918 = 1.0;
                break;
            }
            vec2 _895 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _897 = abs(_895 - vec2(0.5));
            _918 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _895, 0.0).x, clamp((0.5 - max(_897.x, _897.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _922 = _593 + ((((sunColor * clamp(_841, 0.0, 1.0)) * (_391 + (_398 * min((_854 * _854) / (max(_847 * _847, 0.100000001490116119384765625) * ((_405 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _391) * (surfaceGlow.w * clamp(-_841, 0.0, 1.0)))) * ((1.0 - _839) * _918));
    }
    else
    {
        _922 = _593;
    }
    vec3 _924;
    _924 = _922;
    vec3 _925;
    int _927 = 0;
    for (;;)
    {
        bool _937;
        if (_927 < 32)
        {
            _937 = _927 < lightCount;
        }
        else
        {
            _937 = false;
        }
        if (_937)
        {
            vec3 _942 = lightPlace[_927].xyz - pass_TEXCOORD0;
            float _943 = dot(_942, _942);
            float _946 = lightPlace[_927].w * lightPlace[_927].w;
            if (_943 < _946)
            {
                int _958 = int(lightColor[_927].w) & 3;
                vec3 _971;
                if (_958 >= 2)
                {
                    _971 = _942 + (lightSide[_927].xyz * clamp((-dot(_942, lightSide[_927].xyz)) / max(dot(lightSide[_927].xyz, lightSide[_927].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _971 = _942;
                }
                float _972 = dot(_971, _971);
                vec3 _975 = _971 * inversesqrt(max(_972, 9.9999999747524270787835121154785e-07));
                float _976 = _943 / _946;
                float _979 = clamp(1.0 - (_976 * _976), 0.0, 1.0);
                float _985 = (_979 * _979) / max(_972, max(lightAim[_927].w * lightAim[_927].w, 0.00999999977648258209228515625));
                float _1009;
                if (_958 == 1)
                {
                    float _997 = clamp((dot(-_975, lightAim[_927].xyz) - lightSide[_927].x) * lightSide[_927].y, 0.0, 1.0);
                    _1009 = _985 * (_997 * _997);
                }
                else
                {
                    float _1008;
                    if (_958 == 2)
                    {
                        _1008 = _985 * clamp(-dot(_975, lightAim[_927].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1008 = _985;
                    }
                    _1009 = _1008;
                }
                bvec3 _1018 = bvec3((int(lightColor[_927].w) & 64) != 0);
                vec3 _1023 = normalize(_975 + _240);
                vec3 _1024 = cross(_326, _1023);
                float _1026 = clamp(dot(_975, _1023), 0.0, 1.0);
                float _1029 = clamp(dot(_326, _1023), 0.0, 1.0) * _405;
                float _1033 = _405 / (dot(_1024, _1024) + (_1029 * _1029));
                _925 = _924 + ((min(lightColor[_927].xyz * _1009, vec3(1000.0)) * clamp(dot(_326, _975), 0.0, 1.0)) * (vec3(_1018.x ? vec3(0.0).x : _391.x, _1018.y ? vec3(0.0).y : _391.y, _1018.z ? vec3(0.0).z : _391.z) + (_398 * min((_1033 * _1033) / (max(_1026 * _1026, 0.100000001490116119384765625) * ((_405 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _925 = _924;
            }
            _924 = _925;
            _927++;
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
    vec3 _1069 = (_924 + _1065) * exposure;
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
        float _1193 = sqrt(dot(_1188, _1188) * dot(sunDirection.xz, sunDirection.xz));
        float _1202;
        if (_1193 > 9.9999997473787516355514526367188e-05)
        {
            _1202 = clamp(dot(_1188.xz, sunDirection.xz) / _1193, 0.0, 1.0);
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
    finalColor = vec4(max((pow(max(_1252, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _225.w);
}
