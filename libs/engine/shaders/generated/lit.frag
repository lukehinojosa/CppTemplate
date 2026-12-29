// Made from lit.frag.hlsl by tools/build_shaders.py; edit that file instead. b452160c8be33903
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
uniform vec4 waterLightPlace;
uniform vec3 waterTakes;
uniform float waterPattern;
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
uniform sampler2D nookMap;
uniform sampler2D waterLightMap;
uniform sampler2D waterPatternMap;
uniform sampler2D bakedMap;
uniform sampler2D reflectionMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2DShadow lightShadowMap;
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
    vec4 _323 = texture(texture0, pass_TEXCOORD1);
    vec4 _328 = (_323 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _329 = _328.w;
    if (_329 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _335 = _328.xyz;
    vec3 _340 = _335 * ((_335 * ((_335 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _345 = normalize(pass_TEXCOORD3);
    vec3 _349 = normalize(viewPos - pass_TEXCOORD0);
    float _362;
    if ((surfaceMaps & 1) != 0)
    {
        _362 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _362 = surfaceNumbers.x;
    }
    float _373;
    if ((surfaceMaps & 4) != 0)
    {
        _373 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _373 = surfaceNumbers.y;
    }
    float _383;
    if ((surfaceMaps & 8) != 0)
    {
        _383 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _383 = 1.0;
    }
    vec3 _435;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _398 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _399 = dFdx(pass_TEXCOORD1);
        vec2 _400 = dFdy(pass_TEXCOORD1);
        vec3 _401 = dFdx(pass_TEXCOORD0);
        vec3 _403 = cross(dFdy(pass_TEXCOORD0), _345);
        vec3 _404 = cross(_345, _401);
        vec3 _409 = (_403 * _399.x) + (_404 * _400.x);
        vec3 _414 = (_403 * _399.y) + (_404 * _400.y);
        float _423 = inversesqrt(max(max(dot(_409, _409), dot(_414, _414)), 9.9999996826552253889678874634872e-21)) * ((dot(_401, _403) < 0.0) ? (-1.0) : 1.0);
        _435 = normalize((((_409 * _423) * _398.x) - ((_414 * _423) * _398.y)) + (_345 * _398.z));
    }
    else
    {
        _435 = _345;
    }
    vec3 _483;
    float _484;
    if (surfaceWetness > 0.0)
    {
        vec3 _441 = pass_TEXCOORD0 * 9.0;
        float _442 = _441.x;
        float _443 = _441.z;
        float _451 = _441.y;
        float _476 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_442 + (2.099999904632568359375 * sin(_443 * 0.699999988079071044921875))) + sin((_443 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_442 * 0.800000011920928955078125) + _451)))) + (0.5 * sin(((_442 + _443) * 2.900000095367431640625) + (_451 * 2.0)))) * 0.01200000010430812835693359375)));
        _483 = _340 * mix(1.0, 0.5, _476 * (1.0 - _362));
        _484 = mix(_373, min(_373, 0.180000007152557373046875), _476);
    }
    else
    {
        _483 = _340;
        _484 = _373;
    }
    float _485 = clamp(_484, 0.07999999821186065673828125, 1.0);
    vec3 _486 = dFdx(_435);
    vec3 _487 = dFdy(_435);
    float _492 = _485 * _485;
    float _498 = sqrt(sqrt(clamp((_492 * _492) + min(0.25 * (dot(_486, _486) + dot(_487, _487)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _500 = _483 * (1.0 - _362);
    float _509 = max(dot(_435, _349), 0.001000000047497451305389404296875);
    vec3 _510 = pass_TEXCOORD0 - viewPos;
    float _513 = dot(_510, viewForward);
    float _571;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _571 = 1.0;
            break;
        }
        vec2 _528 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _529 = floor(_528);
        vec2 _530 = _528 - _529;
        float _532;
        float _535;
        _532 = 0.0;
        _535 = 0.0;
        for (int _537 = 0; _537 < 4; )
        {
            vec2 _545 = vec2(float(_537 - 2 * (_537 / 2)), float(_537 / 2));
            vec4 _554 = textureLod(nookMap, ((_529 + _545) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _556 = mix(vec2(1.0) - _530, _530, _545);
            float _567 = ((_556.x * _556.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_554.y - _513) / max(_513, 0.100000001490116119384765625)));
            _532 += _567;
            _535 += (_554.x * _567);
            _537++;
            continue;
        }
        _571 = _535 / _532;
        break;
    } while(false);
    vec3 _574 = normalize(sunDirection);
    vec2 _576 = dFdx(pass_TEXCOORD0.xz);
    vec2 _577 = dFdy(pass_TEXCOORD0.xz);
    vec3 _737;
    vec3 _738;
    float _739;
    do
    {
        vec2 _586 = (pass_TEXCOORD0.xz - waterLightPlace.xy) * waterLightPlace.z;
        bool _594;
        if (waterLightPlace.z > 0.0)
        {
            _594 = any(greaterThan(abs(_586 - vec2(0.5)), vec2(0.500500023365020751953125)));
        }
        else
        {
            _594 = true;
        }
        if (_594)
        {
            _737 = vec3(1.0);
            _738 = vec3(1.0);
            _739 = 1.0;
            break;
        }
        vec4 _600 = textureLod(waterLightMap, _586, 0.0);
        float _602 = _600.w;
        float _610 = ((_600.y / max(_602, 0.00999999977648258209228515625)) + waterLightPlace.w) - pass_TEXCOORD0.y;
        bool _615;
        if (_610 > 0.0)
        {
            _615 = _602 < 0.5;
        }
        else
        {
            _615 = true;
        }
        if (_615)
        {
            _737 = vec3(1.0);
            _738 = vec3(1.0);
            _739 = 1.0;
            break;
        }
        vec3 _625 = refract(-normalize(vec3(_574.x, max(_574.y, 0.0500000007450580596923828125), _574.z)), vec3(0.0, 1.0, 0.0), 0.750187575817108154296875);
        float _627 = _625.y;
        vec2 _631 = pass_TEXCOORD0.xz + ((_625.xz / vec2(_627)) * _610);
        vec4 _649 = textureGrad(waterPatternMap, _631 * vec2(0.4000000059604644775390625), _576 * vec2(0.4000000059604644775390625), _577 * vec2(0.4000000059604644775390625));
        float _653 = log2(max(_610 * 0.87999999523162841796875, 0.001000000047497451305389404296875) * 8.3333339691162109375);
        float _654 = _653 * 0.666666686534881591796875;
        float _665 = _649.w;
        float _668 = _649.x;
        float _676 = log2(max(_610, 0.001000000047497451305389404296875) * 8.3333339691162109375);
        float _677 = _676 * 0.666666686534881591796875;
        float _698 = log2(max(_610 * 1.13999998569488525390625, 0.001000000047497451305389404296875) * 8.3333339691162109375);
        float _699 = _698 * 0.666666686534881591796875;
        vec3 _722 = max(mix(vec3(1.0), vec3((dot(_649, clamp(vec4(1.0) - abs(vec4(_654) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_654 - 3.0, 0.0, 1.0) * _665)) + (clamp(_653 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _668, clamp(_610 * 7.3333339691162109375, 0.0, 1.0))), (dot(_649, clamp(vec4(1.0) - abs(vec4(_677) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_677 - 3.0, 0.0, 1.0) * _665)) + (clamp(_676 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _668, clamp(_610 * 8.3333339691162109375, 0.0, 1.0))), (dot(_649, clamp(vec4(1.0) - abs(vec4(_699) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_699 - 3.0, 0.0, 1.0) * _665)) + (clamp(_698 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _668, clamp(_610 * 9.50000095367431640625, 0.0, 1.0)))), vec3(waterPattern)), vec3(0.0));
        _737 = (_722 * mix(1.0, textureLod(waterLightMap, clamp((_631 - waterLightPlace.xy) * waterLightPlace.z, vec2(0.0), vec2(1.0)), 0.0).x, clamp(_610 * 10.0, 0.0, 1.0))) * exp(waterTakes * (_610 / _627));
        _738 = exp((waterTakes * (-1.2000000476837158203125)) * _610);
        _739 = 1.0 - (0.89999997615814208984375 * clamp(_610 * 100.0, 0.0, 1.0));
        break;
    } while(false);
    vec3 _740 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _483, vec3(_362)) * _739;
    bool _742 = (surfaceMaps & 32) != 0;
    float _747;
    if (_742)
    {
        _747 = mix(1.0, _571, 0.5);
    }
    else
    {
        _747 = _571;
    }
    float _748 = min(_383, _747);
    vec3 _749 = _435 * _435;
    bool _751 = _435.x < 0.0;
    float _755 = _749.x;
    bool _758 = _435.y < 0.0;
    float _762 = _749.y;
    bool _766 = _435.z < 0.0;
    float _770 = _749.z;
    vec3 _773 = (((ambientCube[int(_751)] * _755) + (ambientCube[_758 ? 3 : 2] * _762)) + (ambientCube[_766 ? 5 : 4] * _770)).xyz;
    vec3 _814;
    if (_742)
    {
        vec3 _780 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _781 = _345 * _345;
        _814 = ((_780 * _780) * bakedRange) * clamp(_773 / max((((ambientCube[int(_345.x < 0.0)] * _781.x) + (ambientCube[(_345.y < 0.0) ? 3 : 2] * _781.y)) + (ambientCube[(_345.z < 0.0) ? 5 : 4] * _781.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _814 = _773;
    }
    bool _821 = capsuleCount > 0;
    float _950;
    if (_821)
    {
        float _825;
        _825 = 0.0;
        float _826;
        int _828 = 0;
        for (;;)
        {
            bool _836;
            if (_828 < 16)
            {
                _836 = _828 < capsuleCount;
            }
            else
            {
                _836 = false;
            }
            if (_836)
            {
                vec3 _841 = capsuleBodies[_828].xyz - pass_TEXCOORD0;
                if (dot(_841, _841) > (capsuleBodies[_828].w * capsuleBodies[_828].w))
                {
                    _826 = _825;
                    int _829 = _828 + 1;
                    _825 = _826;
                    _828 = _829;
                    continue;
                }
                int _851 = int(capsuleParts[_828].x);
                int _854 = int(capsuleParts[_828].y);
                float _856;
                _856 = _825;
                float _857;
                int _859 = _851;
                for (;;)
                {
                    bool _868;
                    if (_859 < (_851 + _854))
                    {
                        _868 = _859 < 96;
                    }
                    else
                    {
                        _868 = false;
                    }
                    if (_868)
                    {
                        vec3 _878 = ((capsuleFrom[_859].xyz + capsuleTo[_859].xyz) * 0.5) - pass_TEXCOORD0;
                        if (dot(_878, _878) < (capsuleTo[_859].w * capsuleTo[_859].w))
                        {
                            vec3 _887 = capsuleFrom[_859].xyz - pass_TEXCOORD0;
                            vec3 _888 = capsuleTo[_859].xyz - pass_TEXCOORD0;
                            vec3 _889 = _888 - _887;
                            float _891 = max(dot(_889, _889), 9.9999999392252902907785028219223e-09);
                            float _894 = (-dot(_887, _889)) / _891;
                            vec3 _897 = _887 + (_889 * clamp(_894, 0.0, 1.0));
                            float _899 = max(length(_897), capsuleFrom[_859].w);
                            float _904 = inversesqrt(_891);
                            vec3 _905 = _889 * _904;
                            float _907 = max(length(_887), capsuleFrom[_859].w);
                            float _909 = max(length(_888), capsuleFrom[_859].w);
                            float _935 = capsuleTo[_859].w - ((0.5 * _891) * _904);
                            _857 = _856 + ((clamp((((dot(_435, _887) / _907) + (dot(_435, _888) / _909)) + ((2.0 * dot(_435, _897)) / _899)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _899) * _899) / max(_935 * _935, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_859].w * capsuleFrom[_859].w) / (_899 * _899)) + (((0.6366198062896728515625 * capsuleFrom[_859].w) / max(length(_887 + (_889 * _894)), capsuleFrom[_859].w)) * abs((dot(_888, _905) / _909) - (dot(_887, _905) / _907)))));
                        }
                        else
                        {
                            _857 = _856;
                        }
                        _856 = _857;
                        _859++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                _826 = _856;
                int _829 = _828 + 1;
                _825 = _826;
                _828 = _829;
                continue;
            }
            else
            {
                break;
            }
        }
        _950 = _748 * exp(-_825);
    }
    else
    {
        _950 = _748;
    }
    vec3 _951 = (_814 * (1.0 + surfaceMoreSky)) * _738;
    vec3 _953 = reflect(-_349, _435);
    float _957 = clamp((_498 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _959 = min(floor(_957), 4.0);
    vec4 _961;
    _961 = vec4(0.0);
    vec4 _962;
    int _964 = 0;
    for (;;)
    {
        bool _974;
        if (_964 < 4)
        {
            _974 = _964 < roomCount;
        }
        else
        {
            _974 = false;
        }
        if (_974)
        {
            vec3 _983 = roomHigh[_964].xyz - pass_TEXCOORD0;
            vec3 _984 = min(pass_TEXCOORD0 - roomLow[_964].xyz, _983);
            float _990 = min(_984.x, min(_984.y, _984.z)) + 0.0500000007450580596923828125;
            float _995 = clamp(_990 * 2.857142925262451171875, 0.0, 1.0) + ((_990 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_995 <= 0.0)
            {
                _962 = _961;
                int _965 = _964 + 1;
                _961 = _962;
                _964 = _965;
                continue;
            }
            float _999 = _953.x;
            float _1006;
            if (_999 < 0.0)
            {
                _1006 = min(_999, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1006 = max(_999, 9.9999997473787516355514526367188e-06);
            }
            float _1007 = _953.y;
            float _1014;
            if (_1007 < 0.0)
            {
                _1014 = min(_1007, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1014 = max(_1007, 9.9999997473787516355514526367188e-06);
            }
            float _1015 = _953.z;
            float _1022;
            if (_1015 < 0.0)
            {
                _1022 = min(_1015, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1022 = max(_1015, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1023 = vec3(_1006, _1014, _1022);
            vec3 _1027 = max((roomLow[_964].xyz - pass_TEXCOORD0) / _1023, _983 / _1023);
            vec3 _1040 = normalize((pass_TEXCOORD0 + (_1023 * max(min(_1027.x, min(_1027.y, _1027.z)), 0.0))) - roomPlace[_964].xyz);
            float _1042 = exp2(-_959);
            vec2 _1045 = vec2(2.0, reflectionRows);
            float _1048 = reflectionSize * _1042;
            vec3 _1058 = _1040 / vec3((abs(_1040.x) + abs(_1040.y)) + abs(_1040.z));
            vec2 _1065 = vec2((_1058.x < 0.0) ? (-1.0) : 1.0, (_1058.z < 0.0) ? (-1.0) : 1.0);
            bool _1067 = _1058.y >= 0.0;
            vec2 _1076;
            if (_1067)
            {
                _1076 = _1058.xz;
            }
            else
            {
                _1076 = (vec2(1.0) - abs(_1058.zx)) * _1065;
            }
            float _1086 = float(_964);
            float _1097 = exp2((-1.0) - _959);
            float _1098 = reflectionSize * _1097;
            vec2 _1107;
            if (_1067)
            {
                _1107 = _1058.xz;
            }
            else
            {
                _1107 = (vec2(1.0) - abs(_1058.zx)) * _1065;
            }
            vec3 _1128 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1042), _1086) + ((((((_1076 * 0.5) + vec2(0.5)) * (_1048 - 2.0)) + vec2(1.0)) / vec2(_1048)) * _1042)) / _1045, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1097), _1086) + ((((((_1107 * 0.5) + vec2(0.5)) * (_1098 - 2.0)) + vec2(1.0)) / vec2(_1098)) * _1097)) / _1045, 0.0).xyz, vec3(_957 - _959));
            _962 = _961 + (vec4(_1128, 1.0) * _995);
            int _965 = _964 + 1;
            _961 = _962;
            _964 = _965;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1149;
    if (_961.w > 0.0)
    {
        _1149 = vec4(_961.xyz / vec3(_961.w), clamp(_961.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1149 = vec4(0.0);
    }
    vec4 _1151;
    _1151 = vec4(0.0);
    vec4 _1152;
    int _1154 = 0;
    for (;;)
    {
        bool _1164;
        if (_1154 < 4)
        {
            _1164 = _1154 < roomCount;
        }
        else
        {
            _1164 = false;
        }
        if (_1164)
        {
            vec3 _1173 = roomHigh[_1154].xyz - pass_TEXCOORD0;
            vec3 _1174 = min(pass_TEXCOORD0 - roomLow[_1154].xyz, _1173);
            float _1180 = min(_1174.x, min(_1174.y, _1174.z)) + 0.0500000007450580596923828125;
            float _1185 = clamp(_1180 * 2.857142925262451171875, 0.0, 1.0) + ((_1180 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1185 <= 0.0)
            {
                _1152 = _1151;
                int _1155 = _1154 + 1;
                _1151 = _1152;
                _1154 = _1155;
                continue;
            }
            float _1194;
            if (_751)
            {
                _1194 = min(_435.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1194 = max(_435.x, 9.9999997473787516355514526367188e-06);
            }
            float _1200;
            if (_758)
            {
                _1200 = min(_435.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1200 = max(_435.y, 9.9999997473787516355514526367188e-06);
            }
            float _1206;
            if (_766)
            {
                _1206 = min(_435.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1206 = max(_435.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1207 = vec3(_1194, _1200, _1206);
            vec3 _1211 = max((roomLow[_1154].xyz - pass_TEXCOORD0) / _1207, _1173 / _1207);
            vec3 _1224 = normalize((pass_TEXCOORD0 + (_1207 * max(min(_1211.x, min(_1211.y, _1211.z)), 0.0))) - roomPlace[_1154].xyz);
            float _1230 = reflectionSize * 0.03125;
            vec3 _1240 = _1224 / vec3((abs(_1224.x) + abs(_1224.y)) + abs(_1224.z));
            vec2 _1258;
            if (_1240.y >= 0.0)
            {
                _1258 = _1240.xz;
            }
            else
            {
                _1258 = (vec2(1.0) - abs(_1240.zx)) * vec2((_1240.x < 0.0) ? (-1.0) : 1.0, (_1240.z < 0.0) ? (-1.0) : 1.0);
            }
            _1152 = _1151 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_1154)) + ((((((_1258 * 0.5) + vec2(0.5)) * (_1230 - 2.0)) + vec2(1.0)) / vec2(_1230)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _1185);
            int _1155 = _1154 + 1;
            _1151 = _1152;
            _1154 = _1155;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1295;
    if (_1151.w > 0.0)
    {
        _1295 = vec4(_1151.xyz / vec3(_1151.w), clamp(_1151.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1295 = vec4(0.0);
    }
    bool _1298 = skyRow >= 0;
    bool _1304;
    if (_1298)
    {
        _1304 = bakedRange <= 0.0;
    }
    else
    {
        _1304 = false;
    }
    vec3 _1377;
    if (_1304)
    {
        float _1334 = reflectionSize * 0.03125;
        vec3 _1341 = _435 / vec3((abs(_435.x) + abs(_435.y)) + abs(_435.z));
        vec2 _1359;
        if (_1341.y >= 0.0)
        {
            _1359 = _1341.xz;
        }
        else
        {
            _1359 = (vec2(1.0) - abs(_1341.zx)) * vec2((_1341.x < 0.0) ? (-1.0) : 1.0, (_1341.z < 0.0) ? (-1.0) : 1.0);
        }
        _1377 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_1359 * 0.5) + vec2(0.5)) * (_1334 - 2.0)) + vec2(1.0)) / vec2(_1334)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _1328;
        do
        {
            if (bakedRange > 0.0)
            {
                _1328 = _773;
                break;
            }
            _1328 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_435.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _435.y)));
            break;
        } while(false);
        _1377 = _1328;
    }
    float _1386 = clamp(dot(_951, vec3(0.333000004291534423828125)) / max(dot(mix(_1377, _1295.xyz, vec3(_1295.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _1388 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _498) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1389 = _1388.x;
    vec2 _1399 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1389 * _1389, exp2((-9.27999973297119140625) * _509)) * _1389) + _1388.y)) + _1388.zw;
    float _1405 = clamp(50.0 * _740.y, 0.0, 1.0);
    bool _1414;
    if (_1298)
    {
        _1414 = bakedRange <= 0.0;
    }
    else
    {
        _1414 = false;
    }
    vec3 _1556;
    if (_1414)
    {
        float _1469 = exp2(-_959);
        vec2 _1472 = vec2(2.0, reflectionRows);
        float _1475 = reflectionSize * _1469;
        vec3 _1485 = _953 / vec3((abs(_953.x) + abs(_953.y)) + abs(_953.z));
        vec2 _1492 = vec2((_1485.x < 0.0) ? (-1.0) : 1.0, (_1485.z < 0.0) ? (-1.0) : 1.0);
        bool _1494 = _1485.y >= 0.0;
        vec2 _1503;
        if (_1494)
        {
            _1503 = _1485.xz;
        }
        else
        {
            _1503 = (vec2(1.0) - abs(_1485.zx)) * _1492;
        }
        float _1513 = float(skyRow);
        float _1524 = exp2((-1.0) - _959);
        float _1525 = reflectionSize * _1524;
        vec2 _1534;
        if (_1494)
        {
            _1534 = _1485.xz;
        }
        else
        {
            _1534 = (vec2(1.0) - abs(_1485.zx)) * _1492;
        }
        _1556 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1469), _1513) + ((((((_1503 * 0.5) + vec2(0.5)) * (_1475 - 2.0)) + vec2(1.0)) / vec2(_1475)) * _1469)) / _1472, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1524), _1513) + ((((((_1534 * 0.5) + vec2(0.5)) * (_1525 - 2.0)) + vec2(1.0)) / vec2(_1525)) * _1524)) / _1472, 0.0).xyz, vec3(_957 - _959));
    }
    else
    {
        vec3 _1467;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1425 = _953 * _953;
                _1467 = (((ambientCube[int(_953.x < 0.0)] * _1425.x) + (ambientCube[(_953.y < 0.0) ? 3 : 2] * _1425.y)) + (ambientCube[(_953.z < 0.0) ? 5 : 4] * _1425.z)).xyz;
                break;
            }
            float _1454 = _953.y;
            float _1459 = _498 * _498;
            _1467 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1454, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1459, 0.0199999995529651641845703125 + _1459, _1454)));
            break;
        } while(false);
        _1556 = _1467;
    }
    vec3 _1578 = ((_951 * _500) * _950) + ((mix(_1556 * _1386, _1149.xyz * mix(1.0, _1386, clamp(_498 * 2.0, 0.0, 1.0)), vec3(_1149.w)) * ((_740 * _1399.x) + vec3(_1399.y * _1405))) * clamp((pow(_509 + _950, exp2(((-16.0) * _498) - 1.0)) - 1.0) + _950, 0.0, 1.0));
    vec3 _1610;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1584 = -_435;
        _1610 = _1578 + ((((((ambientCube[int(_1584.x < 0.0)] * _755) + (ambientCube[(_1584.y < 0.0) ? 3 : 2] * _762)) + (ambientCube[(_1584.z < 0.0) ? 5 : 4] * _770)).xyz * surfaceGlow.w) * _500) * _950);
    }
    else
    {
        _1610 = _1578;
    }
    vec3 _2583;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1625;
        int _1629;
        float _2276;
        do
        {
            _1625 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1626 = dFdx(_1625);
            vec3 _1627 = dFdy(_1625);
            _1629 = shadowsEnabled;
            if (_1629 == 0)
            {
                _2276 = 0.0;
                break;
            }
            float _1633 = dot(_345, _574);
            if (_1633 <= 0.0)
            {
                _2276 = 1.0;
                break;
            }
            if (_1625.z > 1.0)
            {
                _2276 = 0.0;
                break;
            }
            float _1644 = 1.0 - (32.0 * shadowTexel);
            vec2 _1648 = _1625.xy - vec2(0.5);
            vec2 _1653 = abs((_1648 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1657 = max(_1653.x, _1653.y) * 2.0;
            bool _1664;
            if (_1657 >= _1644)
            {
                _1664 = shadowCount > 1;
            }
            else
            {
                _1664 = false;
            }
            float _1678;
            if (_1664)
            {
                vec2 _1673 = abs((_1648 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1678 = max(_1673.x, _1673.y) * 2.0;
            }
            else
            {
                _1678 = _1657;
            }
            bool _1686;
            if (_1678 >= _1644)
            {
                _1686 = shadowCount > 2;
            }
            else
            {
                _1686 = false;
            }
            float _1700;
            if (_1686)
            {
                vec2 _1695 = abs((_1648 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1700 = max(_1695.x, _1695.y) * 2.0;
            }
            else
            {
                _1700 = _1678;
            }
            bool _1708;
            if (_1700 >= _1644)
            {
                _1708 = shadowCount > 3;
            }
            else
            {
                _1708 = false;
            }
            float _1722;
            if (_1708)
            {
                vec2 _1717 = abs((_1648 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1722 = max(_1717.x, _1717.y) * 2.0;
            }
            else
            {
                _1722 = _1700;
            }
            int _1723 = _1708 ? 3 : (_1686 ? 2 : int(_1664));
            if (_1722 >= _1644)
            {
                _2276 = 0.0;
                break;
            }
            float _1732 = _1626.x;
            float _1733 = _1627.y;
            float _1735 = _1626.y;
            float _1736 = _1627.x;
            float _1739 = _1626.z;
            float _1741 = _1627.z;
            float _1757 = min(max(sqrt(1.0 - min(_1633 * _1633, 1.0)) / _1633, ((length(vec2((_1739 * _1733) - (_1735 * _1741), (_1732 * _1741) - (_1739 * _1736))) / max(abs((_1732 * _1733) - (_1735 * _1736)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1761 = bvec3(abs(_574.y) > 0.9900000095367431640625);
            vec3 _1764 = normalize(cross(vec3(_1761.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1761.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1761.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _574));
            vec2 _1772 = (vec2(dot(_345, _1764), dot(_345, cross(_574, _1764))) * 1.5) * clamp(_1757 * 0.25, 0.0, 1.0);
            float _2129;
            if (softShadows != 0)
            {
                float _2128;
                do
                {
                    vec2 _1923 = vec2(float(_1723 - 2 * (_1723 / 2)), float(_1723 / 2));
                    vec2 _1930 = vec3(((_1648 * shadowAreas[_1723].x) + vec2(0.5)) + shadowAreas[_1723].yz, _1625.z).xy + (_1772 * shadowTexel);
                    float _1931 = _1625.z - ((shadowTexelDepth / shadowAreas[_1723].x) * (1.0 + (2.5 * _1757)));
                    vec3 _1934 = vec3(_1930, _1931);
                    float _1937 = tan(sunSize);
                    float _1944 = max(min(9.5 / max(_1937 * shadowAreas[_1723].x, 9.9999999747524270787835121154785e-07), _1931 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _1947 = ((_1944 * _1937) * shadowAreas[_1723].x) * shadowTexel;
                    float _1951 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _1955 = (((_1757 * _1947) / shadowTexel) * shadowTexelDepth) / shadowAreas[_1723].x;
                    vec2 _1959 = _1923 + _1934.xy;
                    float _1967;
                    _1967 = 1.0 - textureLod(shadowMap, vec3(_1959 * shadowSpace, _1931), 0.0);
                    for (int _1970 = 0; _1970 < 8; )
                    {
                        float _1974 = float(_1970);
                        float _1977 = (_1974 * 2.3999631404876708984375) + (_1951 * 6.283185482025146484375);
                        vec2 _1984 = vec2(cos(_1977), sin(_1977)) * sqrt((_1974 + 0.5) * 0.125);
                        float _1988 = (-_1955) * length(_1984);
                        _1967 += (1.0 - textureLod(shadowMap, vec3((_1959 + vec3(_1984 * _1947, _1988).xy) * shadowSpace, _1931 + min(_1988, 0.0)), 0.0));
                        _1970++;
                        continue;
                    }
                    bool _2006;
                    if (_1967 >= 0.00999999977648258209228515625)
                    {
                        _2006 = _1967 > 8.9899997711181640625;
                    }
                    else
                    {
                        _2006 = true;
                    }
                    if (_2006)
                    {
                        _2128 = float(_1967 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _2011 = _1626.xy;
                    vec2 _2014 = _1627.xy;
                    vec2 _2017 = abs(_2011 * shadowAreas[_1723].x) + abs(_2014 * shadowAreas[_1723].x);
                    float _2024 = min(1.0, (10.0 * shadowTexel) / max(max(_2017.x, _2017.y), 1.0000000116860974230803549289703e-07));
                    float _2026;
                    _2026 = 0.0;
                    float _2027;
                    for (int _2029 = 0; _2029 < 8; _2026 = _2027, _2029++)
                    {
                        float _2035 = float(_2029);
                        float _2036 = _2035 * 2.3999631404876708984375;
                        float _2038 = _2036 + ((1.0 - _1951) * 6.283185482025146484375);
                        float _2044 = sqrt((_2035 + 0.5) * 0.125);
                        vec2 _2047 = ((vec2(cos(_2038), sin(_2038)) * _2044) * 0.5) * _2024;
                        float _2048 = _2047.x;
                        float _2051 = _2047.y;
                        vec3 _2062 = _1934 + vec3(((_2011 * _2048) * shadowAreas[_1723].x) + ((_2014 * _2051) * shadowAreas[_1723].x), min((_2048 * _1739) + (_2051 * _1741), 0.0));
                        float _2064 = _2036 + (_1951 * 6.283185482025146484375);
                        vec2 _2071 = (((vec2(cos(_2064), sin(_2064)) * _2044) * _1937) * shadowAreas[_1723].x) * shadowTexel;
                        float _2076;
                        float _2078;
                        _2076 = 1.0;
                        _2078 = 1.0;
                        float _2073 = 0.0;
                        int _2080 = 0;
                        for (; _2080 < (4 + min(softShadows, 0)); )
                        {
                            float _2090 = ((float(_2080) + 0.5) + (0.5 * _1951)) * 0.25;
                            float _2093 = ((_1944 - 1.0) * _2090) * _2090;
                            float _2074 = 1.0 + _2093;
                            vec2 _2094 = _2071 * _2074;
                            float _2096 = ((-1.0) - _2093) * shadowTexelDepth;
                            float _2097 = _2094.x;
                            vec2 _2103 = _1923 + _2062.xy;
                            float _2077 = textureLod(shadowMap, vec3((_2103 + vec3(_2097, _2094.y, _2096).xy) * shadowSpace, _2062.z + min(_2096, 0.0)), 0.0);
                            float _2112 = (-_2073) * shadowTexelDepth;
                            _2073 = _2074;
                            _2076 = _2077;
                            _2078 *= (1.0 - clamp(_2077 - textureLod(shadowMap, vec3((_2103 + vec3(_2097, _2094.y, _2112).xy) * shadowSpace, _2062.z + min(_2112, 0.0)), 0.0), 0.0, 1.0));
                            _2080++;
                            continue;
                        }
                        _2027 = _2026 + (_2078 * _2076);
                    }
                    _2128 = _2026 * 0.125;
                    break;
                } while(false);
                _2129 = _2128;
            }
            else
            {
                vec3 _1793 = vec3(_1626.xy * shadowAreas[_1723].x, _1739);
                vec3 _1798 = vec3(_1627.xy * shadowAreas[_1723].x, _1741);
                float _1808 = shadowTexel * 0.75;
                vec2 _1811 = vec3(((_1648 * shadowAreas[_1723].x) + vec2(0.5)) + shadowAreas[_1723].yz, _1625.z).xy + (_1772 * shadowTexel);
                float _1812 = _1625.z - ((shadowTexelDepth / shadowAreas[_1723].x) * (1.0 + (2.5 * _1757)));
                vec2 _1820 = abs(_1793.xy) + abs(_1798.xy);
                float _1824 = max(max(_1820.x, _1820.y), 1.0000000116860974230803549289703e-07);
                float _1827 = min(1.0, (10.0 * shadowTexel) / _1824);
                float _1828 = 0.560000002384185791015625 * _1827;
                vec3 _1829 = _1793 * _1828;
                float _1830 = 0.189999997615814208984375 * _1827;
                vec3 _1831 = _1793 * _1830;
                vec3 _1832 = _1798 * _1828;
                vec3 _1833 = _1798 * _1830;
                float _1835 = shadowTexel * (-0.75);
                vec3 _1837 = (_1831 + _1832) + vec3(_1835, _1835, 0.0);
                vec2 _1841 = vec2(float(_1723 - 2 * (_1723 / 2)), float(_1723 / 2)) + vec3(_1811, _1812).xy;
                vec3 _1854 = (_1829 - _1833) + vec3(_1808, _1835, 0.0);
                vec3 _1868 = (_1833 - _1829) + vec3(_1835, _1808, 0.0);
                vec3 _1882 = (vec3(_1808, _1808, 0.0) - _1831) - _1832;
                float _1895 = 2.5 * shadowTexel;
                _2129 = clamp(((((((textureLod(shadowMap, vec3((_1841 + _1837.xy) * shadowSpace, _1812 + min(_1837.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1841 + _1854.xy) * shadowSpace, _1812 + min(_1854.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1841 + _1868.xy) * shadowSpace, _1812 + min(_1868.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1841 + _1882.xy) * shadowSpace, _1812 + min(_1882.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1895 / clamp(1.5 * _1824, shadowTexel * 0.3125, _1895), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _2133 = clamp(((_1722 - _1644) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _2274;
            if (_2133 > 0.0)
            {
                int _2137 = _1723 + 1;
                float _2272;
                if (_2137 < shadowCount)
                {
                    vec3 _2158 = vec3(_1626.xy * shadowAreas[_2137].x, _1739);
                    vec3 _2163 = vec3(_1627.xy * shadowAreas[_2137].x, _1741);
                    float _2173 = shadowTexel * 0.75;
                    vec2 _2176 = vec3(((_1648 * shadowAreas[_2137].x) + vec2(0.5)) + shadowAreas[_2137].yz, _1625.z).xy + (_1772 * shadowTexel);
                    float _2177 = _1625.z - ((shadowTexelDepth / shadowAreas[_2137].x) * (1.0 + (2.5 * _1757)));
                    vec2 _2185 = abs(_2158.xy) + abs(_2163.xy);
                    float _2189 = max(max(_2185.x, _2185.y), 1.0000000116860974230803549289703e-07);
                    float _2192 = min(1.0, (10.0 * shadowTexel) / _2189);
                    float _2193 = 0.560000002384185791015625 * _2192;
                    vec3 _2194 = _2158 * _2193;
                    float _2195 = 0.189999997615814208984375 * _2192;
                    vec3 _2196 = _2158 * _2195;
                    vec3 _2197 = _2163 * _2193;
                    vec3 _2198 = _2163 * _2195;
                    float _2200 = shadowTexel * (-0.75);
                    vec3 _2202 = (_2196 + _2197) + vec3(_2200, _2200, 0.0);
                    vec2 _2206 = vec2(float(_2137 - 2 * (_2137 / 2)), float(_2137 / 2)) + vec3(_2176, _2177).xy;
                    vec3 _2219 = (_2194 - _2198) + vec3(_2173, _2200, 0.0);
                    vec3 _2233 = (_2198 - _2194) + vec3(_2200, _2173, 0.0);
                    vec3 _2247 = (vec3(_2173, _2173, 0.0) - _2196) - _2197;
                    float _2260 = 2.5 * shadowTexel;
                    _2272 = clamp(((((((textureLod(shadowMap, vec3((_2206 + _2202.xy) * shadowSpace, _2177 + min(_2202.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2206 + _2219.xy) * shadowSpace, _2177 + min(_2219.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2206 + _2233.xy) * shadowSpace, _2177 + min(_2233.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2206 + _2247.xy) * shadowSpace, _2177 + min(_2247.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2260 / clamp(1.5 * _2189, shadowTexel * 0.3125, _2260), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _2272 = 1.0;
                }
                _2274 = mix(_2129, _2272, _2133);
            }
            else
            {
                _2274 = _2129;
            }
            _2276 = 1.0 - _2274;
            break;
        } while(false);
        float _2277 = 1.0 - _2276;
        float _2318;
        if (softShadows != 0)
        {
            float _2294 = (0.02999999932944774627685546875 * _513) + 0.0199999995529651641845703125;
            bool _2297 = abs(dFdx(_513)) < _2294;
            float _2302 = float(abs(dFdy(_513)) < _2294);
            float _2313 = 2.0;
            float _2314 = 1.0;
            _2318 = ((_2277 + (float(_2297) * (_2277 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_2277))))) + (_2302 * (_2277 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_2277))))) / ((_2297 ? 2.0 : 1.0) + _2302);
        }
        else
        {
            _2318 = _2277;
        }
        bool _2359;
        if (_821)
        {
            bool _2327;
            if (_1629 != 0)
            {
                _2327 = shadowCount == 0;
            }
            else
            {
                _2327 = true;
            }
            bool _2333;
            if (!_2327)
            {
                _2333 = _1625.z > 1.0;
            }
            else
            {
                _2333 = true;
            }
            bool _2358;
            if (!_2333)
            {
                int _2339 = shadowCount - 1;
                vec2 _2348 = abs(((_1625.xy - vec2(0.5)) * shadowAreas[_2339].x) + shadowAreas[_2339].yz);
                _2358 = (max(_2348.x, _2348.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
            }
            else
            {
                _2358 = true;
            }
            _2359 = _2358;
        }
        else
        {
            _2359 = false;
        }
        float _2481;
        if (_2359)
        {
            float _2365 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2367;
            _2367 = 1.0;
            float _2368;
            int _2370 = 0;
            for (;;)
            {
                bool _2378;
                if (_2370 < 16)
                {
                    _2378 = _2370 < capsuleCount;
                }
                else
                {
                    _2378 = false;
                }
                if (_2378)
                {
                    vec3 _2383 = capsuleBodies[_2370].xyz - pass_TEXCOORD0;
                    vec3 _2387 = _2383 - (_574 * clamp(dot(_2383, _574), 0.0, 10000.0));
                    if (dot(_2387, _2387) > (capsuleParts[_2370].z * capsuleParts[_2370].z))
                    {
                        _2368 = _2367;
                        int _2371 = _2370 + 1;
                        _2367 = _2368;
                        _2370 = _2371;
                        continue;
                    }
                    int _2397 = int(capsuleParts[_2370].x);
                    int _2400 = int(capsuleParts[_2370].y);
                    float _2402;
                    _2402 = _2367;
                    float _2403;
                    int _2405 = _2397;
                    for (;;)
                    {
                        bool _2414;
                        if (_2405 < (_2397 + _2400))
                        {
                            _2414 = _2405 < 96;
                        }
                        else
                        {
                            _2414 = false;
                        }
                        if (_2414)
                        {
                            float _2479;
                            do
                            {
                                vec3 _2422 = capsuleFrom[_2405].xyz - pass_TEXCOORD0;
                                vec3 _2426 = capsuleTo[_2405].xyz - capsuleFrom[_2405].xyz;
                                float _2428 = max(dot(_2426, _2426), 9.9999999392252902907785028219223e-09);
                                float _2429 = dot(_574, _2426);
                                float _2431 = dot(_2426, _2422);
                                float _2433 = _2428 - (_2429 * _2429);
                                vec3 _2438 = _2422 + (_2426 * clamp((-_2431) / _2428, 0.0, 1.0));
                                if (dot(_2438, _2438) < ((2.25 * capsuleFrom[_2405].w) * capsuleFrom[_2405].w))
                                {
                                    _2479 = 1.0;
                                    break;
                                }
                                float _2454;
                                if (_2433 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2454 = clamp(((dot(_574, _2422) * _2428) - (_2429 * _2431)) / _2433, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2454 = 0.0;
                                }
                                vec3 _2460 = _2422 + (_2426 * clamp(((_2429 * _2454) - _2431) / _2428, 0.0, 1.0));
                                float _2462 = clamp(dot(_574, _2460), 0.0, 10000.0);
                                float _2463 = max(_2462, capsuleFrom[_2405].w);
                                float _2467 = length(_2460 - (_574 * _2462)) / _2463;
                                float _2468 = capsuleFrom[_2405].w / _2463;
                                _2479 = 1.0 - clamp((min(_2467 + _2468, _2365) - max(_2467 - _2468, -_2365)) / (2.0 * _2365), 0.0, 1.0);
                                break;
                            } while(false);
                            _2403 = _2402 * _2479;
                            _2402 = _2403;
                            _2405++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2368 = _2402;
                    int _2371 = _2370 + 1;
                    _2367 = _2368;
                    _2370 = _2371;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2481 = _2318 * _2367;
        }
        else
        {
            _2481 = _2318;
        }
        float _2526;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2526 = 1.0;
                break;
            }
            vec2 _2503 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2505 = abs(_2503 - vec2(0.5));
            _2526 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2503, 0.0).x, clamp((0.5 - max(_2505.x, _2505.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _2529 = dot(_435, _574);
        float _2530 = clamp(_2529, 0.0, 1.0);
        vec3 _2532 = normalize(_574 + _349);
        float _2534 = clamp(dot(_435, _2532), 0.0, 1.0);
        float _2537 = _498 * _498;
        float _2538 = _2537 * _2537;
        float _2542 = (((_2534 * _2538) - _2534) * _2534) + 1.0;
        float _2544 = _2537 / clamp(_2537, 0.0, 1.0);
        float _2550 = 1.0 - _2538;
        _2583 = _1610 + ((_737 * (_2481 * _2526)) * (((sunColor * _2530) * (_500 + ((_740 + ((vec3(_1405) - _740) * pow(1.0 - clamp(dot(_349, _2532), 0.0, 1.0), 5.0))) * min((((_2538 / (_2542 * _2542)) * _2544) * _2544) * (0.5 / max((_2530 * sqrt(((_509 * _509) * _2550) + _2538)) + (_509 * sqrt(((_2530 * _2530) * _2550) + _2538)), 9.9999997473787516355514526367188e-05)), 64.0)))) + ((sunColor * _500) * (surfaceGlow.w * clamp(-_2529, 0.0, 1.0)))));
    }
    else
    {
        _2583 = _1610;
    }
    vec3 _2585;
    _2585 = _2583;
    vec3 _2586;
    int _2588 = 0;
    for (;;)
    {
        bool _2598;
        if (_2588 < 32)
        {
            _2598 = _2588 < lightCount;
        }
        else
        {
            _2598 = false;
        }
        if (_2598)
        {
            int _2610 = int(lightColor[_2588].w);
            int _2611 = _2610 & 3;
            int _2614 = ((_2610 >> 2) & 15) - 1;
            bvec3 _2625 = bvec3((_2610 & 64) != 0);
            vec3 _2626 = vec3(_2625.x ? vec3(0.0).x : _500.x, _2625.y ? vec3(0.0).y : _500.y, _2625.z ? vec3(0.0).z : _500.z);
            vec3 _3097;
            do
            {
                if (_2611 == 2)
                {
                    vec3 _2880;
                    do
                    {
                        vec3 _2634 = lightPlace[_2588].xyz - pass_TEXCOORD0;
                        float _2635 = dot(_2634, lightAim[_2588].xyz);
                        float _2637 = dot(_2634, _2634);
                        bool _2643;
                        if ((-_2635) > 0.0)
                        {
                            _2643 = _2637 > (lightPlace[_2588].w * lightPlace[_2588].w);
                        }
                        else
                        {
                            _2643 = true;
                        }
                        if (_2643)
                        {
                            _2880 = vec3(0.0);
                            break;
                        }
                        vec3 _2650 = normalize(cross(lightAim[_2588].xyz, lightSide[_2588].xyz)) * lightSide[_2588].w;
                        vec3 _2651 = lightPlace[_2588].xyz - lightSide[_2588].xyz;
                        vec3 _2654 = normalize((_2651 - _2650) - pass_TEXCOORD0);
                        vec3 _2655 = lightPlace[_2588].xyz + lightSide[_2588].xyz;
                        vec3 _2658 = normalize((_2655 - _2650) - pass_TEXCOORD0);
                        vec3 _2661 = normalize((_2655 + _2650) - pass_TEXCOORD0);
                        vec3 _2664 = normalize((_2651 + _2650) - pass_TEXCOORD0);
                        float _2666 = dot(_2654, _2658);
                        float _2667 = abs(_2666);
                        float _2675 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2667)) * _2667)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2667) * _2667));
                        float _2686;
                        if (_2666 > 0.0)
                        {
                            _2686 = _2675;
                        }
                        else
                        {
                            _2686 = (0.5 * inversesqrt(max(1.0 - (_2666 * _2666), 1.0000000116860974230803549289703e-07))) - _2675;
                        }
                        float _2689 = dot(_2658, _2661);
                        float _2690 = abs(_2689);
                        float _2698 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2690)) * _2690)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2690) * _2690));
                        float _2709;
                        if (_2689 > 0.0)
                        {
                            _2709 = _2698;
                        }
                        else
                        {
                            _2709 = (0.5 * inversesqrt(max(1.0 - (_2689 * _2689), 1.0000000116860974230803549289703e-07))) - _2698;
                        }
                        float _2713 = dot(_2661, _2664);
                        float _2714 = abs(_2713);
                        float _2722 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2714)) * _2714)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2714) * _2714));
                        float _2733;
                        if (_2713 > 0.0)
                        {
                            _2733 = _2722;
                        }
                        else
                        {
                            _2733 = (0.5 * inversesqrt(max(1.0 - (_2713 * _2713), 1.0000000116860974230803549289703e-07))) - _2722;
                        }
                        float _2737 = dot(_2664, _2654);
                        float _2738 = abs(_2737);
                        float _2746 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2738)) * _2738)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2738) * _2738));
                        float _2757;
                        if (_2737 > 0.0)
                        {
                            _2757 = _2746;
                        }
                        else
                        {
                            _2757 = (0.5 * inversesqrt(max(1.0 - (_2737 * _2737), 1.0000000116860974230803549289703e-07))) - _2746;
                        }
                        vec3 _2759 = (((cross(_2654, _2658) * _2686) + (cross(_2658, _2661) * _2709)) + (cross(_2661, _2664) * _2733)) + (cross(_2664, _2654) * _2757);
                        vec3 _2766;
                        if (dot(_2759, _2634) < 0.0)
                        {
                            _2766 = -_2759;
                        }
                        else
                        {
                            _2766 = _2759;
                        }
                        float _2767 = length(_2766);
                        float _2775 = _2637 / (lightPlace[_2588].w * lightPlace[_2588].w);
                        float _2778 = clamp(1.0 - (_2775 * _2775), 0.0, 1.0);
                        float _2781 = (4.0 * length(lightSide[_2588].xyz)) * lightSide[_2588].w;
                        float _2788 = dot(_953, lightAim[_2588].xyz);
                        float _2795;
                        if (_2788 < (-0.001000000047497451305389404296875))
                        {
                            _2795 = _2635 / _2788;
                        }
                        else
                        {
                            _2795 = sqrt(_2637);
                        }
                        vec3 _2798 = (pass_TEXCOORD0 + (_953 * _2795)) - lightPlace[_2588].xyz;
                        vec3 _2813 = ((lightPlace[_2588].xyz + (lightSide[_2588].xyz * clamp(dot(_2798, lightSide[_2588].xyz) / max(dot(lightSide[_2588].xyz, lightSide[_2588].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_2650 * clamp(dot(_2798, _2650) / max(dot(_2650, _2650), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _2815 = max(length(_2813), 0.001000000047497451305389404296875);
                        vec3 _2817 = vec3(_2815);
                        vec3 _2825 = _2813 / _2817;
                        float _2832 = clamp(dot(_435, _2825), 0.0, 1.0);
                        vec3 _2834 = normalize(_2825 + _349);
                        float _2836 = clamp(dot(_435, _2834), 0.0, 1.0);
                        float _2839 = _498 * _498;
                        float _2840 = _2839 * _2839;
                        float _2844 = (((_2836 * _2840) - _2836) * _2836) + 1.0;
                        float _2847 = _2839 / clamp(_2839 + clamp((sqrt(_2781) * 0.25) / _2815, 0.0, 1.0), 0.0, 1.0);
                        float _2853 = 1.0 - _2840;
                        vec3 _2878 = (((((_2626 * lightColor[_2588].xyz) * max(((_2767 * _2767) + dot(_435, _2766)) / (_2767 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_2781, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_2588].xyz * clamp(dot((-_2813) / _2817, lightAim[_2588].xyz), 0.0, 1.0)) / vec3(max(_2815 * _2815, 0.00999999977648258209228515625))) * _2832) * ((_740 + ((vec3(_1405) - _740) * pow(1.0 - clamp(dot(_349, _2834), 0.0, 1.0), 5.0))) * min((((_2840 / (_2844 * _2844)) * _2847) * _2847) * (0.5 / max((_2832 * sqrt(((_509 * _509) * _2853) + _2840)) + (_509 * sqrt(((_2832 * _2832) * _2853) + _2840)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _2778;
                        _2880 = _2878 * _2778;
                        break;
                    } while(false);
                    _3097 = _2880;
                    break;
                }
                vec3 _2881 = lightPlace[_2588].xyz - pass_TEXCOORD0;
                float _2882 = dot(_2881, _2881);
                bool _2883 = _2611 == 3;
                float _2890;
                if (_2883)
                {
                    _2890 = max(length(lightSide[_2588].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _2890 = 0.0;
                }
                float _2891 = lightPlace[_2588].w + _2890;
                if (_2882 > (_2891 * _2891))
                {
                    _3097 = vec3(0.0);
                    break;
                }
                vec3 _2942;
                float _2943;
                vec3 _2944;
                if (_2883)
                {
                    vec3 _2900 = lightSide[_2588].xyz / vec3(_2890);
                    float _2901 = dot(_2881, _2900);
                    float _2908 = max(sqrt(max(_2882 - (_2901 * _2901), 0.0)), max(lightAim[_2588].w, 0.0500000007450580596923828125));
                    vec3 _2912 = lightPlace[_2588].xyz + (_2900 * clamp(-_2901, -_2890, _2890));
                    vec3 _2913 = _2912 - pass_TEXCOORD0;
                    float _2929 = dot(lightSide[_2588].xyz, _953);
                    _2942 = lightPlace[_2588].xyz + (lightSide[_2588].xyz * clamp(((dot(_953, _2881) * _2929) - dot(_2881, lightSide[_2588].xyz)) / max(dot(lightSide[_2588].xyz, lightSide[_2588].xyz) - (_2929 * _2929), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _2943 = ((atan((_2890 + _2901) / _2908) + atan((_2890 - _2901) / _2908)) / ((2.0 * _2890) * _2908)) * max(dot(_2913, _2913), max(lightAim[_2588].w * lightAim[_2588].w, 0.00999999977648258209228515625));
                    _2944 = _2912;
                }
                else
                {
                    _2942 = lightPlace[_2588].xyz;
                    _2943 = 1.0;
                    _2944 = lightPlace[_2588].xyz;
                }
                vec3 _2945 = _2944 - pass_TEXCOORD0;
                float _2946 = dot(_2945, _2945);
                float _2948 = _2946 / (lightPlace[_2588].w * lightPlace[_2588].w);
                float _2951 = clamp(1.0 - (_2948 * _2948), 0.0, 1.0);
                vec3 _2958 = (lightColor[_2588].xyz * ((_2951 * _2951) / max(_2946, max(lightAim[_2588].w * lightAim[_2588].w, 0.00999999977648258209228515625)))) * _2943;
                vec3 _2961 = _2945 * inversesqrt(max(_2946, 9.9999999747524270787835121154785e-07));
                vec3 _2974;
                if (_2611 == 1)
                {
                    float _2971 = clamp((dot(-_2961, lightAim[_2588].xyz) - lightSide[_2588].x) * lightSide[_2588].y, 0.0, 1.0);
                    _2974 = _2958 * (_2971 * _2971);
                }
                else
                {
                    _2974 = _2958;
                }
                bool _2979;
                if (lightAim[_2588].w <= 0.0)
                {
                    _2979 = _2611 != 3;
                }
                else
                {
                    _2979 = false;
                }
                if (_2979)
                {
                    float _2983 = clamp(dot(_435, _2961), 0.0, 1.0);
                    vec3 _2985 = normalize(_2961 + _349);
                    float _2987 = clamp(dot(_435, _2985), 0.0, 1.0);
                    float _2990 = _498 * _498;
                    float _2991 = _2990 * _2990;
                    float _2995 = (((_2987 * _2991) - _2987) * _2987) + 1.0;
                    float _2997 = _2990 / clamp(_2990, 0.0, 1.0);
                    float _3003 = 1.0 - _2991;
                    _3097 = (_2974 * _2983) * (_2626 + ((_740 + ((vec3(_1405) - _740) * pow(1.0 - clamp(dot(_349, _2985), 0.0, 1.0), 5.0))) * min((((_2991 / (_2995 * _2995)) * _2997) * _2997) * (0.5 / max((_2983 * sqrt(((_509 * _509) * _3003) + _2991)) + (_509 * sqrt(((_2983 * _2983) * _3003) + _2991)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _3028 = _2942 - pass_TEXCOORD0;
                vec3 _3031 = (_953 * dot(_3028, _953)) - _3028;
                vec3 _3038 = _3028 + (_3031 * clamp(lightAim[_2588].w * inversesqrt(max(dot(_3031, _3031), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _3040 = max(length(_3038), 0.001000000047497451305389404296875);
                vec3 _3046 = _3038 / vec3(_3040);
                float _3051 = clamp(dot(_435, _3046), 0.0, 1.0);
                vec3 _3053 = normalize(_3046 + _349);
                float _3055 = clamp(dot(_435, _3053), 0.0, 1.0);
                float _3058 = _498 * _498;
                float _3059 = _3058 * _3058;
                float _3063 = (((_3055 * _3059) - _3055) * _3055) + 1.0;
                float _3066 = _3058 / clamp(_3058 + clamp((lightAim[_2588].w * 0.5) / _3040, 0.0, 1.0), 0.0, 1.0);
                float _3072 = 1.0 - _3059;
                _3097 = ((_2974 * clamp(dot(_435, _2961), 0.0, 1.0)) * _2626) + ((_2974 * _3051) * ((_740 + ((vec3(_1405) - _740) * pow(1.0 - clamp(dot(_349, _3053), 0.0, 1.0), 5.0))) * min((((_3059 / (_3063 * _3063)) * _3066) * _3066) * (0.5 / max((_3051 * sqrt(((_509 * _509) * _3072) + _3059)) + (_509 * sqrt(((_3051 * _3051) * _3072) + _3059)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _3104;
            if (_2614 >= 0)
            {
                _3104 = any(greaterThan(_3097, _2585 * 0.00999999977648258209228515625));
            }
            else
            {
                _3104 = false;
            }
            vec3 _3419;
            if (_3104)
            {
                float _3417;
                do
                {
                    vec3 _3244 = pass_TEXCOORD0 - lightPlace[_2588].xyz;
                    float _3253 = ((2.0 * lightShadowPlace[_2614].w) * length(_3244)) / (lightShadowPlace[_2614].z / lightShadowTexel);
                    vec3 _3263 = _3244 + ((_435 * _3253) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_435, -normalize(_3244)), 0.0, 1.0)))));
                    bool _3269;
                    if (_2611 != 0)
                    {
                        _3269 = _2611 == 3;
                    }
                    else
                    {
                        _3269 = true;
                    }
                    vec3 _3347;
                    vec2 _3348;
                    if (_3269)
                    {
                        int _3338;
                        vec3 _3339;
                        do
                        {
                            vec3 _3287 = abs(_3263);
                            float _3288 = _3287.x;
                            float _3289 = _3287.y;
                            bool _3295;
                            if (_3288 >= _3289)
                            {
                                _3295 = _3288 >= _3287.z;
                            }
                            else
                            {
                                _3295 = false;
                            }
                            if (_3295)
                            {
                                bool _3299 = _3263.x > 0.0;
                                float _3307;
                                if (_3299)
                                {
                                    _3307 = _3263.z;
                                }
                                else
                                {
                                    _3307 = -_3263.z;
                                }
                                _3338 = _3299 ? 0 : 1;
                                _3339 = vec3(_3307, _3263.y, _3288);
                                break;
                            }
                            float _3310 = _3287.z;
                            if (_3289 >= _3310)
                            {
                                bool _3315 = _3263.y > 0.0;
                                float _3323;
                                if (_3315)
                                {
                                    _3323 = _3263.x;
                                }
                                else
                                {
                                    _3323 = -_3263.x;
                                }
                                _3338 = _3315 ? 2 : 3;
                                _3339 = vec3(_3323, _3263.z, _3289);
                                break;
                            }
                            bool _3327 = _3263.z > 0.0;
                            float _3335;
                            if (_3327)
                            {
                                _3335 = -_3263.x;
                            }
                            else
                            {
                                _3335 = _3263.x;
                            }
                            _3338 = _3327 ? 4 : 5;
                            _3339 = vec3(_3335, _3263.y, _3310);
                            break;
                        } while(false);
                        _3347 = _3339;
                        _3348 = lightShadowPlace[_2614].xy + (vec2(float(_3338 - 3 * (_3338 / 3)), float(_3338 / 3)) * lightShadowPlace[_2614].z);
                    }
                    else
                    {
                        bvec3 _3276 = bvec3(abs(lightAim[_2588].y) > 0.9900000095367431640625);
                        vec3 _3279 = normalize(cross(lightAim[_2588].xyz, vec3(_3276.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _3276.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _3276.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _3347 = vec3(dot(_3263, _3279), dot(_3263, cross(_3279, lightAim[_2588].xyz)), dot(_3263, lightAim[_2588].xyz));
                        _3348 = lightShadowPlace[_2614].xy;
                    }
                    if (_3347.z <= 0.0500000007450580596923828125)
                    {
                        _3417 = 1.0;
                        break;
                    }
                    vec2 _3358 = ((_3347.xy / vec2(_3347.z * lightShadowPlace[_2614].w)) * 0.5) + vec2(0.5);
                    bool _3366;
                    if (!any(lessThan(_3358, vec2(0.0))))
                    {
                        _3366 = any(greaterThan(_3358, vec2(1.0)));
                    }
                    else
                    {
                        _3366 = true;
                    }
                    if (_3366)
                    {
                        _3417 = 1.0;
                        break;
                    }
                    float _3376 = (lightPlace[_2588].w / (lightPlace[_2588].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_3347.z - (_3253 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _3377 = vec2(lightShadowTexel);
                    vec2 _3378 = _3348 + _3377;
                    vec2 _3381 = (_3348 + vec2(lightShadowPlace[_2614].z)) - _3377;
                    vec2 _3383 = _3348 + (_3358 * lightShadowPlace[_2614].z);
                    float _3384 = lightShadowTexel * 1.7000000476837158203125;
                    float _3392;
                    _3392 = textureLod(lightShadowMap, vec3(clamp(_3383, _3378, _3381), _3376), 0.0) * 1.5;
                    for (int _3395 = 0; _3395 < 8; )
                    {
                        float _3401 = (float(_3395) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _3392 += textureLod(lightShadowMap, vec3(clamp(_3383 + ((vec2(cos(_3401), sin(_3401)) * (((_3395 - 2 * (_3395 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _3384), _3378, _3381), _3376), 0.0);
                        _3395++;
                        continue;
                    }
                    _3417 = _3392 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _3419 = _3097 * _3417;
            }
            else
            {
                bool _3113;
                if ((_2610 >= 128) ? _821 : false)
                {
                    _3113 = any(greaterThan(_3097, vec3(0.0)));
                }
                else
                {
                    _3113 = false;
                }
                vec3 _3239;
                if (_3113)
                {
                    vec3 _3116 = lightPlace[_2588].xyz - pass_TEXCOORD0;
                    float _3118 = max(length(_3116), 0.001000000047497451305389404296875);
                    vec3 _3120 = _3116 / vec3(_3118);
                    float _3123 = max(max(lightAim[_2588].w, 0.0199999995529651641845703125) / _3118, 0.00200000009499490261077880859375);
                    float _3125;
                    _3125 = 1.0;
                    float _3126;
                    int _3128 = 0;
                    for (;;)
                    {
                        bool _3136;
                        if (_3128 < 16)
                        {
                            _3136 = _3128 < capsuleCount;
                        }
                        else
                        {
                            _3136 = false;
                        }
                        if (_3136)
                        {
                            vec3 _3141 = capsuleBodies[_3128].xyz - pass_TEXCOORD0;
                            vec3 _3145 = _3141 - (_3120 * clamp(dot(_3141, _3120), 0.0, _3118));
                            if (dot(_3145, _3145) > (capsuleParts[_3128].z * capsuleParts[_3128].z))
                            {
                                _3126 = _3125;
                                int _3129 = _3128 + 1;
                                _3125 = _3126;
                                _3128 = _3129;
                                continue;
                            }
                            int _3155 = int(capsuleParts[_3128].x);
                            int _3158 = int(capsuleParts[_3128].y);
                            float _3160;
                            _3160 = _3125;
                            float _3161;
                            int _3163 = _3155;
                            for (;;)
                            {
                                bool _3172;
                                if (_3163 < (_3155 + _3158))
                                {
                                    _3172 = _3163 < 96;
                                }
                                else
                                {
                                    _3172 = false;
                                }
                                if (_3172)
                                {
                                    float _3237;
                                    do
                                    {
                                        vec3 _3180 = capsuleFrom[_3163].xyz - pass_TEXCOORD0;
                                        vec3 _3184 = capsuleTo[_3163].xyz - capsuleFrom[_3163].xyz;
                                        float _3186 = max(dot(_3184, _3184), 9.9999999392252902907785028219223e-09);
                                        float _3187 = dot(_3120, _3184);
                                        float _3189 = dot(_3184, _3180);
                                        float _3191 = _3186 - (_3187 * _3187);
                                        vec3 _3196 = _3180 + (_3184 * clamp((-_3189) / _3186, 0.0, 1.0));
                                        if (dot(_3196, _3196) < ((2.25 * capsuleFrom[_3163].w) * capsuleFrom[_3163].w))
                                        {
                                            _3237 = 1.0;
                                            break;
                                        }
                                        float _3212;
                                        if (_3191 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _3212 = clamp(((dot(_3120, _3180) * _3186) - (_3187 * _3189)) / _3191, 0.0, _3118);
                                        }
                                        else
                                        {
                                            _3212 = 0.0;
                                        }
                                        vec3 _3218 = _3180 + (_3184 * clamp(((_3187 * _3212) - _3189) / _3186, 0.0, 1.0));
                                        float _3220 = clamp(dot(_3120, _3218), 0.0, _3118);
                                        float _3221 = max(_3220, capsuleFrom[_3163].w);
                                        float _3225 = length(_3218 - (_3120 * _3220)) / _3221;
                                        float _3226 = capsuleFrom[_3163].w / _3221;
                                        _3237 = 1.0 - clamp((min(_3225 + _3226, _3123) - max(_3225 - _3226, -_3123)) / (2.0 * _3123), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _3161 = _3160 * _3237;
                                    _3160 = _3161;
                                    _3163++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _3126 = _3160;
                            int _3129 = _3128 + 1;
                            _3125 = _3126;
                            _3128 = _3129;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _3239 = _3097 * _3125;
                }
                else
                {
                    _3239 = _3097;
                }
                _3419 = _3239;
            }
            _2586 = _2585 + _3419;
            _2585 = _2586;
            _2588++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _3438;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _3431 = texture(texture5, pass_TEXCOORD1).xyz;
        _3438 = surfaceGlow.xyz * (_3431 * ((_3431 * ((_3431 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _3438 = surfaceGlow.xyz;
    }
    vec3 _3442 = (_2585 + _3438) * exposure;
    vec3 _3514;
    do
    {
        if (airHides.y <= 0.0)
        {
            _3514 = _3442;
            break;
        }
        float _3451 = max(length(_510), 0.001000000047497451305389404296875);
        float _3453 = dot(_510, sunDirection) / _3451;
        float _3456 = airAhead * airAhead;
        float _3462 = inversesqrt(max((1.0 + _3456) - ((2.0 * airAhead) * _3453), 9.9999997473787516355514526367188e-05));
        float _3491 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _3494 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _3495 = _3494 - _3491;
        float _3509;
        if (abs(_3495) > 0.001000000047497451305389404296875)
        {
            _3509 = (exp(-_3491) - exp(-_3494)) / _3495;
        }
        else
        {
            _3509 = exp(-_3491);
        }
        _3514 = mix(((airEven * (1.0 + (_3453 * _3453))) + (airForward * ((((1.0 - _3456) * _3462) * _3462) * _3462))) + airAround, _3442, exp((-airHides) * (_3451 * _3509)));
        break;
    } while(false);
    vec3 _3552;
    if (isUnbounded != 0)
    {
        _3552 = _3514;
    }
    else
    {
        vec3 _3551;
        do
        {
            float _3527 = max(_3514.x, max(_3514.y, _3514.z));
            if (_3527 < 0.7599999904632568359375)
            {
                _3551 = _3514;
                break;
            }
            float _3533 = 1.0 - (0.0576000027358531951904296875 / (_3527 + (-0.519999980926513671875)));
            _3551 = mix(mix(vec3(_3533), (_3514 * _3533) / vec3(_3527), vec3(1.0 / ((0.1500000059604644775390625 * (_3527 - _3533)) + 1.0))), mix(_3514, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3514, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3514)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _3552 = _3551;
    }
    bool _3557;
    vec3 _3575;
    do
    {
        _3557 = mistAhead.w <= 0.0;
        if (_3557)
        {
            _3575 = viewPos;
            break;
        }
        vec3 _3562 = pass_TEXCOORD0 - mistEye;
        _3575 = mistEye + (_3562 * min(1.0 / max(dot(_3562, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _3647;
    do
    {
        if (fogThickness <= 0.0)
        {
            _3647 = _3552;
            break;
        }
        vec3 _3583 = pass_TEXCOORD0 - _3575;
        float _3588 = sqrt(dot(_3583, _3583) * dot(sunDirection.xz, sunDirection.xz));
        float _3597;
        if (_3588 > 9.9999997473787516355514526367188e-05)
        {
            _3597 = clamp(dot(_3583.xz, sunDirection.xz) / _3588, 0.0, 1.0);
        }
        else
        {
            _3597 = 0.0;
        }
        float _3624 = max((_3575.y - fogFloor) * fogThinning, -4.0);
        float _3627 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _3628 = _3627 - _3624;
        float _3642;
        if (abs(_3628) > 0.001000000047497451305389404296875)
        {
            _3642 = (exp(-_3624) - exp(-_3627)) / _3628;
        }
        else
        {
            _3642 = exp(-_3624);
        }
        _3647 = mix(mix(fogColor, fogSunColor, vec3(_3597)) + (fogGlow * pow(clamp(dot(normalize(_3583), sunDirection), 0.0, 1.0), 12.0)), _3552, vec3(exp(((-fogThickness) * length(_3583)) * _3642)));
        break;
    } while(false);
    vec3 _3781;
    do
    {
        if (_3557)
        {
            _3781 = _3647;
            break;
        }
        vec3 _3654 = pass_TEXCOORD0 - mistEye;
        float _3658 = dot(_3654, mistAhead.xyz);
        vec2 _3672 = vec2(0.5) + ((vec2(dot(_3654, mistAcross.xyz), dot(_3654, mistUpward.xyz)) * 0.5) / vec2(max(_3658, 9.9999997473787516355514526367188e-05)));
        float _3680 = sqrt(clamp(_3658 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _3683 = floor(_3680 + (-0.5));
        float _3684 = (_3680 - 1.0) - _3683;
        float _3685 = _3683 - 1.0;
        vec4 _3710;
        do
        {
            if (_3685 < 0.0)
            {
                _3710 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3700 = mistTile.xy * 0.5;
            _3710 = textureLod(mistMap, (vec2(_3685 - mistTile.z * trunc(_3685 / mistTile.z), floor(_3685 / mistTile.z)) + clamp(_3672, _3700, vec2(1.0) - _3700)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3711 = 0.5 - _3684;
        float _3717 = min(_3683 + 1.0, mistUpward.w - 1.0);
        vec4 _3742;
        do
        {
            if (_3717 < 0.0)
            {
                _3742 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3732 = mistTile.xy * 0.5;
            _3742 = textureLod(mistMap, (vec2(_3717 - mistTile.z * trunc(_3717 / mistTile.z), floor(_3717 / mistTile.z)) + clamp(_3672, _3732, vec2(1.0) - _3732)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3743 = 0.5 + _3684;
        vec4 _3771;
        do
        {
            if (_3683 < 0.0)
            {
                _3771 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3761 = mistTile.xy * 0.5;
            _3771 = textureLod(mistMap, (vec2(_3683 - mistTile.z * trunc(_3683 / mistTile.z), floor(_3683 / mistTile.z)) + clamp(_3672, _3761, vec2(1.0) - _3761)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _3776 = ((_3710 * ((0.5 * _3711) * _3711)) + (_3771 * (0.75 - (_3684 * _3684)))) + (_3742 * ((0.5 * _3743) * _3743));
        _3781 = (_3647 * _3776.w) + _3776.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_3781, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _329);
}
