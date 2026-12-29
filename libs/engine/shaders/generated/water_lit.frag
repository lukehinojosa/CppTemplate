// Made from water_lit.frag.hlsl by tools/build_shaders.py; edit that file instead. d34953a8dbb15eb5
bool _250;
float _251;
vec2 _252;

uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
uniform mat4 toClip;
uniform mat4 lightViewProj;
uniform vec4 sceneSpan;
uniform vec4 sceneEnds;
uniform vec4 distancePlace;
uniform vec2 distanceScale;
uniform float ripplesSteep;
uniform float ripplesSeconds;
uniform vec3 waterColor;
uniform float lookPad1;
uniform vec3 lookTakes;
uniform float lookPad2;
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

uniform sampler2D texture2;
uniform sampler2D texture1;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2D reflectionMap;
uniform sampler2D texture0;
uniform sampler2DShadow lightShadowMap;
uniform sampler2D mistMap;

in vec4 pass_TEXCOORD0;
in vec3 pass_TEXCOORD1;
in vec4 pass_TEXCOORD2;
layout(location = 0) out vec4 finalColor;

void main()
{
    if ((pass_TEXCOORD0.w - 9.9999997473787516355514526367188e-05) < 0.0)
    {
        discard;
    }
    vec3 _298 = viewPos - pass_TEXCOORD0.xyz;
    float _299 = length(_298);
    vec3 _301 = _298 / vec3(_299);
    vec3 _302 = normalize(pass_TEXCOORD1);
    bool _311;
    if (dot(_302, _301) < 0.0)
    {
        _311 = viewPos.y < pass_TEXCOORD0.y;
    }
    else
    {
        _311 = false;
    }
    vec2 _315 = ((pass_TEXCOORD2.yz * 2.0) - vec2(1.0)) * 4.0;
    float _326 = (ripplesSteep * clamp((pass_TEXCOORD0.w - 0.004999999888241291046142578125) * 16.666667938232421875, 0.0, 1.0)) * (1.0 + clamp(length(_315) * 0.5, 0.0, 1.0));
    float _330 = ripplesSeconds * 0.666666686534881591796875;
    float _331 = fract(_330);
    float _332 = _330 + 0.5;
    vec2 _343 = (pass_TEXCOORD0.xz - (_315 * ((_331 - 0.5) * 1.5))) + (vec2(0.730000019073486328125, 1.309999942779541015625) * floor(_330));
    float _344 = _343.x;
    float _346 = _343.y;
    vec4 _357 = texture(texture2, _343 * vec2(0.4000000059604644775390625));
    vec4 _363 = texture(texture2, (vec2((_344 * 0.790000021457672119140625) - (_346 * 0.612999975681304931640625), (_344 * 0.612999975681304931640625) + (_346 * 0.790000021457672119140625)) * vec2(0.108108110725879669189453125)) + vec2(0.37000000476837158203125));
    float _364 = _363.x;
    float _366 = _363.y;
    vec4 _386 = texture(texture2, ((vec2((_344 * 0.36000001430511474609375) + (_346 * 0.933000028133392333984375), (_346 * 0.36000001430511474609375) - (_344 * 0.933000028133392333984375)) * 3.099999904632568359375) * vec2(0.4000000059604644775390625)) + vec2(0.61000001430511474609375));
    float _387 = _386.x;
    float _389 = _386.y;
    vec2 _400 = (_357.xy + (vec2((_364 * 0.790000021457672119140625) + (_366 * 0.612999975681304931640625), (_366 * 0.790000021457672119140625) - (_364 * 0.612999975681304931640625)) * 0.800000011920928955078125)) + (vec2((_387 * 0.36000001430511474609375) - (_389 * 0.933000028133392333984375), (_389 * 0.36000001430511474609375) + (_387 * 0.933000028133392333984375)) * 0.60000002384185791015625);
    vec2 _420 = ((pass_TEXCOORD0.xz - (_315 * ((fract(_332) - 0.5) * 1.5))) + (vec2(0.730000019073486328125, 1.309999942779541015625) * floor(_332))) + vec2(1.10000002384185791015625, 0.4000000059604644775390625);
    float _421 = _420.x;
    float _423 = _420.y;
    vec4 _434 = texture(texture2, _420 * vec2(0.4000000059604644775390625));
    vec4 _440 = texture(texture2, (vec2((_421 * 0.790000021457672119140625) - (_423 * 0.612999975681304931640625), (_421 * 0.612999975681304931640625) + (_423 * 0.790000021457672119140625)) * vec2(0.108108110725879669189453125)) + vec2(0.37000000476837158203125));
    float _441 = _440.x;
    float _443 = _440.y;
    vec4 _463 = texture(texture2, ((vec2((_421 * 0.36000001430511474609375) + (_423 * 0.933000028133392333984375), (_423 * 0.36000001430511474609375) - (_421 * 0.933000028133392333984375)) * 3.099999904632568359375) * vec2(0.4000000059604644775390625)) + vec2(0.61000001430511474609375));
    float _464 = _463.x;
    float _466 = _463.y;
    vec2 _477 = (_434.xy + (vec2((_441 * 0.790000021457672119140625) + (_443 * 0.612999975681304931640625), (_443 * 0.790000021457672119140625) - (_441 * 0.612999975681304931640625)) * 0.800000011920928955078125)) + (vec2((_464 * 0.36000001430511474609375) - (_466 * 0.933000028133392333984375), (_466 * 0.36000001430511474609375) + (_464 * 0.933000028133392333984375)) * 0.60000002384185791015625);
    vec4 _491 = mix(vec4(_400, (_357.zw + (_363.zw * 0.63999998569488525390625)) + (_386.zw * 0.36000001430511474609375)), vec4(_477, (_434.zw + (_440.zw * 0.63999998569488525390625)) + (_463.zw * 0.36000001430511474609375)), vec4(abs((_331 * 2.0) - 1.0)));
    vec2 _500 = ((-_302.xz) / vec2(max(_302.y, 0.100000001490116119384765625))) + (_491.xy * _326);
    vec2 _506 = max(_491.zw - (_491.xy * _491.xy), vec2(0.0)) * (_326 * _326);
    vec3 _512 = normalize(vec3(-_500.x, 1.0, -_500.y));
    vec3 _517;
    if (_311)
    {
        _517 = -_512;
    }
    else
    {
        _517 = _512;
    }
    vec3 _523 = normalize(_517 + (_301 * max(0.02999999932944774627685546875 - dot(_517, _301), 0.0)));
    float _528 = sqrt((6.2499998421117197722196578979492e-06 + _506.x) + _506.y);
    float _529 = sqrt(_528);
    vec3 _530 = dFdx(_523);
    vec3 _531 = dFdy(_523);
    float _536 = _529 * _529;
    float _543 = clamp(sqrt(sqrt(clamp((_536 * _536) + min(0.25 * (dot(_530, _530) + dot(_531, _531)), 0.180000007152557373046875), 0.0, 1.0))), 0.0500000007450580596923828125, 0.3499999940395355224609375);
    float _545 = max(dot(_523, _301), 0.001000000047497451305389404296875);
    vec4 _549 = vec4(pass_TEXCOORD0.xyz, 1.0);
    vec4 _552 = toClip * _549;
    float _555 = _552.w;
    vec2 _557 = _552.xy / vec2(_555);
    bvec3 _558 = bvec3(_311);
    vec3 _559 = vec3(_558.x ? vec3(0.0, -1.0, 0.0).x : vec3(0.0, 1.0, 0.0).x, _558.y ? vec3(0.0, -1.0, 0.0).y : vec3(0.0, 1.0, 0.0).y, _558.z ? vec3(0.0, -1.0, 0.0).z : vec3(0.0, 1.0, 0.0).z);
    vec3 _560 = -_301;
    vec3 _562 = refract(_560, _523, _311 ? 1.3329999446868896484375 : 0.750187575817108154296875);
    bool _567;
    if (_311)
    {
        _567 = dot(_562, _562) < 0.5;
    }
    else
    {
        _567 = false;
    }
    bool _570 = distanceScale.x != 0.0;
    bool _574;
    if (_570)
    {
        _574 = !_311;
    }
    else
    {
        _574 = false;
    }
    float _606;
    if (_574)
    {
        float _594 = ((distanceScale.x / max(distanceScale.y - textureLod(texture1, (gl_FragCoord.xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07)) / _555) - 1.0;
        float _605;
        if (_594 > (-0.0500000007450580596923828125))
        {
            _605 = min(pass_TEXCOORD0.w, ((max(_594, 0.0) * _299) * _301.y) + 0.0199999995529651641845703125);
        }
        else
        {
            _605 = pass_TEXCOORD0.w;
        }
        _606 = _605;
    }
    else
    {
        _606 = pass_TEXCOORD0.w;
    }
    float _614;
    if (_311)
    {
        _614 = 0.0;
    }
    else
    {
        _614 = _606 / max(-_562.y, 0.20000000298023223876953125);
    }
    vec2 _663;
    if (_311)
    {
        vec4 _624 = toClip * vec4(pass_TEXCOORD0.xyz + (_562 * 3.0), 1.0);
        float _626 = max(_624.w, 0.00999999977648258209228515625);
        _663 = vec3(gl_FragCoord.xy + (((_624.xy / vec2(_626)) - _557) * sceneSpan.zw), _626).xy;
    }
    else
    {
        vec4 _647 = toClip * vec4(pass_TEXCOORD0.xyz + (_562 * min(_614, 30.0)), 1.0);
        float _649 = max(_647.w, 0.00999999977648258209228515625);
        _663 = vec3(gl_FragCoord.xy + (((_647.xy / vec2(_649)) - _557) * sceneSpan.zw), _649).xy;
    }
    bool _667;
    if (_570)
    {
        _667 = !_311;
    }
    else
    {
        _667 = false;
    }
    float _852;
    vec2 _853;
    if (_667)
    {
        float _672 = min((_614 * 1.60000002384185791015625) + 0.100000001490116119384765625, 30.0);
        vec2 _827;
        float _828;
        bool _829;
        do
        {
            float _677;
            float _682;
            vec2 _820;
            float _821;
            bool _822;
            vec2 _823;
            float _824;
            bool _825;
            float _676 = _555;
            int _679 = 1;
            float _681 = 0.0;
            for (;;)
            {
                if (_679 <= 8)
                {
                    float _687 = float(_679) * 0.125;
                    _682 = (_672 * _687) * sqrt(_687);
                    vec4 _696 = toClip * vec4(pass_TEXCOORD0.xyz + (_562 * _682), 1.0);
                    _677 = max(_696.w, 0.00999999977648258209228515625);
                    vec2 _710 = vec3(gl_FragCoord.xy + (((_696.xy / vec2(_677)) - _557) * sceneSpan.zw), _677).xy;
                    bool _721;
                    if (all(greaterThan(_710, sceneEnds.xy)))
                    {
                        _721 = all(lessThan(_710, sceneEnds.zw));
                    }
                    else
                    {
                        _721 = false;
                    }
                    if (!_721)
                    {
                        _820 = _252;
                        _821 = _251;
                        _822 = _250;
                        _823 = gl_FragCoord.xy;
                        _824 = _672;
                        _825 = false;
                        break;
                    }
                    float _740 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_710 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                    bool _745;
                    if (_740 < _677)
                    {
                        _745 = _740 > _555;
                    }
                    else
                    {
                        _745 = false;
                    }
                    bool _751;
                    if (_745)
                    {
                        _751 = _740 > (min(_677, _676) - 1000000.0);
                    }
                    else
                    {
                        _751 = false;
                    }
                    if (_751)
                    {
                        float _758;
                        _758 = _682;
                        float _756;
                        float _759;
                        float _755 = _681;
                        int _760 = 0;
                        for (; _760 < 4; _755 = _756, _758 = _759, _760++)
                        {
                            float _766 = 0.5 * (_755 + _758);
                            vec4 _773 = toClip * vec4(pass_TEXCOORD0.xyz + (_562 * _766), 1.0);
                            float _775 = max(_773.w, 0.00999999977648258209228515625);
                            float _795 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_773.xy / vec2(_775)) - _557) * sceneSpan.zw), _775).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                            bool _800;
                            if (_795 < _775)
                            {
                                _800 = _795 > _555;
                            }
                            else
                            {
                                _800 = false;
                            }
                            _759 = _800 ? _766 : _758;
                            _756 = _800 ? _755 : _766;
                        }
                        vec4 _807 = toClip * vec4(pass_TEXCOORD0.xyz + (_562 * _758), 1.0);
                        float _809 = max(_807.w, 0.00999999977648258209228515625);
                        vec2 _819 = vec3(gl_FragCoord.xy + (((_807.xy / vec2(_809)) - _557) * sceneSpan.zw), _809).xy;
                        _820 = _819;
                        _821 = _758;
                        _822 = true;
                        _823 = _819;
                        _824 = _758;
                        _825 = true;
                        break;
                    }
                    _676 = _677;
                    _679++;
                    _681 = _682;
                    continue;
                }
                else
                {
                    _820 = _252;
                    _821 = _251;
                    _822 = _250;
                    _823 = gl_FragCoord.xy;
                    _824 = _672;
                    _825 = false;
                    break;
                }
            }
            if (_825)
            {
                _827 = _820;
                _828 = _821;
                _829 = _822;
                break;
            }
            _827 = _823;
            _828 = _824;
            _829 = _825;
            break;
        } while(false);
        bvec2 _831 = bvec2(_829);
        vec2 _832 = vec2(_831.x ? _827.x : _663.x, _831.y ? _827.y : _663.y);
        bvec2 _850 = bvec2((distanceScale.x / max(distanceScale.y - textureLod(texture1, (_832 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07)) < _555);
        _852 = _829 ? _828 : _614;
        _853 = vec2(_850.x ? gl_FragCoord.xy.x : _832.x, _850.y ? gl_FragCoord.xy.y : _832.y);
    }
    else
    {
        _852 = _614;
        _853 = _663;
    }
    vec2 _854 = _853 - gl_FragCoord.xy;
    float _868;
    if (_854.x < 0.0)
    {
        _868 = gl_FragCoord.x - sceneEnds.x;
    }
    else
    {
        _868 = sceneEnds.z - gl_FragCoord.x;
    }
    float _882;
    if (_854.y < 0.0)
    {
        _882 = gl_FragCoord.y - sceneEnds.y;
    }
    else
    {
        _882 = sceneEnds.w - gl_FragCoord.y;
    }
    vec3 _899;
    if (_567)
    {
        _899 = vec3(0.0);
    }
    else
    {
        _899 = exp((-lookTakes) * _852);
    }
    float _914;
    if (_567)
    {
        _914 = 1.0;
    }
    else
    {
        _914 = 0.0199999995529651641845703125 + (0.980000019073486328125 * (pow(1.0 - _545, 5.0 * exp((-1.89999997615814208984375) * _528)) / (1.0 + ((13.5 * _528) * _529))));
    }
    vec3 _917 = normalize(sunDirection);
    float _1673;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec4 _927 = lightViewProj * _549;
        float _1586;
        do
        {
            vec3 _935 = ((_927.xyz / vec3(_927.w)) * 0.5) + vec3(0.5);
            vec3 _936 = dFdx(_935);
            vec3 _937 = dFdy(_935);
            if (shadowsEnabled == 0)
            {
                _1586 = 0.0;
                break;
            }
            float _943 = dot(_559, _917);
            if (_943 <= 0.0)
            {
                _1586 = 1.0;
                break;
            }
            float _947 = _935.z;
            if (_947 > 1.0)
            {
                _1586 = 0.0;
                break;
            }
            float _954 = 1.0 - (32.0 * shadowTexel);
            vec2 _958 = _935.xy - vec2(0.5);
            vec2 _963 = abs((_958 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _967 = max(_963.x, _963.y) * 2.0;
            bool _974;
            if (_967 >= _954)
            {
                _974 = shadowCount > 1;
            }
            else
            {
                _974 = false;
            }
            float _988;
            if (_974)
            {
                vec2 _983 = abs((_958 * shadowAreas[1].x) + shadowAreas[1].yz);
                _988 = max(_983.x, _983.y) * 2.0;
            }
            else
            {
                _988 = _967;
            }
            bool _996;
            if (_988 >= _954)
            {
                _996 = shadowCount > 2;
            }
            else
            {
                _996 = false;
            }
            float _1010;
            if (_996)
            {
                vec2 _1005 = abs((_958 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1010 = max(_1005.x, _1005.y) * 2.0;
            }
            else
            {
                _1010 = _988;
            }
            bool _1018;
            if (_1010 >= _954)
            {
                _1018 = shadowCount > 3;
            }
            else
            {
                _1018 = false;
            }
            float _1032;
            if (_1018)
            {
                vec2 _1027 = abs((_958 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1032 = max(_1027.x, _1027.y) * 2.0;
            }
            else
            {
                _1032 = _1010;
            }
            int _1033 = _1018 ? 3 : (_996 ? 2 : int(_974));
            if (_1032 >= _954)
            {
                _1586 = 0.0;
                break;
            }
            float _1042 = _936.x;
            float _1043 = _937.y;
            float _1045 = _936.y;
            float _1046 = _937.x;
            float _1049 = _936.z;
            float _1051 = _937.z;
            float _1067 = min(max(sqrt(1.0 - min(_943 * _943, 1.0)) / _943, ((length(vec2((_1049 * _1043) - (_1045 * _1051), (_1042 * _1051) - (_1049 * _1046))) / max(abs((_1042 * _1043) - (_1045 * _1046)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1071 = bvec3(abs(_917.y) > 0.9900000095367431640625);
            vec3 _1074 = normalize(cross(vec3(_1071.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1071.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1071.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _917));
            vec2 _1082 = (vec2(dot(_559, _1074), dot(_559, cross(_917, _1074))) * 1.5) * clamp(_1067 * 0.25, 0.0, 1.0);
            float _1439;
            if (softShadows != 0)
            {
                float _1310;
                do
                {
                    vec2 _1105 = vec2(float(_1033 - 2 * (_1033 / 2)), float(_1033 / 2));
                    float _1113 = _947 - ((shadowTexelDepth / shadowAreas[_1033].x) * (1.0 + (2.5 * _1067)));
                    vec3 _1116 = vec3(vec3(((_958 * shadowAreas[_1033].x) + vec2(0.5)) + shadowAreas[_1033].yz, _947).xy + (_1082 * shadowTexel), _1113);
                    float _1119 = tan(sunSize);
                    float _1126 = max(min(9.5 / max(_1119 * shadowAreas[_1033].x, 9.9999999747524270787835121154785e-07), _1113 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _1129 = ((_1126 * _1119) * shadowAreas[_1033].x) * shadowTexel;
                    float _1133 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _1137 = (((_1067 * _1129) / shadowTexel) * shadowTexelDepth) / shadowAreas[_1033].x;
                    vec2 _1141 = _1105 + _1116.xy;
                    float _1149;
                    _1149 = 1.0 - textureLod(shadowMap, vec3(_1141 * shadowSpace, _1113), 0.0);
                    for (int _1152 = 0; _1152 < 8; )
                    {
                        float _1156 = float(_1152);
                        float _1159 = (_1156 * 2.3999631404876708984375) + (_1133 * 6.283185482025146484375);
                        vec2 _1166 = vec2(cos(_1159), sin(_1159)) * sqrt((_1156 + 0.5) * 0.125);
                        float _1170 = (-_1137) * length(_1166);
                        _1149 += (1.0 - textureLod(shadowMap, vec3((_1141 + vec3(_1166 * _1129, _1170).xy) * shadowSpace, _1113 + min(_1170, 0.0)), 0.0));
                        _1152++;
                        continue;
                    }
                    bool _1188;
                    if (_1149 >= 0.00999999977648258209228515625)
                    {
                        _1188 = _1149 > 8.9899997711181640625;
                    }
                    else
                    {
                        _1188 = true;
                    }
                    if (_1188)
                    {
                        _1310 = float(_1149 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _1193 = _936.xy;
                    vec2 _1196 = _937.xy;
                    vec2 _1199 = abs(_1193 * shadowAreas[_1033].x) + abs(_1196 * shadowAreas[_1033].x);
                    float _1206 = min(1.0, (10.0 * shadowTexel) / max(max(_1199.x, _1199.y), 1.0000000116860974230803549289703e-07));
                    float _1208;
                    _1208 = 0.0;
                    float _1209;
                    for (int _1211 = 0; _1211 < 8; _1208 = _1209, _1211++)
                    {
                        float _1217 = float(_1211);
                        float _1218 = _1217 * 2.3999631404876708984375;
                        float _1220 = _1218 + ((1.0 - _1133) * 6.283185482025146484375);
                        float _1226 = sqrt((_1217 + 0.5) * 0.125);
                        vec2 _1229 = ((vec2(cos(_1220), sin(_1220)) * _1226) * 0.5) * _1206;
                        float _1230 = _1229.x;
                        float _1233 = _1229.y;
                        vec2 _1236 = ((_1193 * _1230) * shadowAreas[_1033].x) + ((_1196 * _1233) * shadowAreas[_1033].x);
                        vec3 _1244 = _1116 + vec3(_1236, min((_1230 * _1049) + (_1233 * _1051), 0.0));
                        float _1246 = _1218 + (_1133 * 6.283185482025146484375);
                        vec2 _1253 = (((vec2(cos(_1246), sin(_1246)) * _1226) * _1119) * shadowAreas[_1033].x) * shadowTexel;
                        float _1258;
                        float _1260;
                        _1258 = 1.0;
                        _1260 = 1.0;
                        float _1255 = 0.0;
                        int _1262 = 0;
                        for (; _1262 < (4 + min(softShadows, 0)); )
                        {
                            float _1272 = ((float(_1262) + 0.5) + (0.5 * _1133)) * 0.25;
                            float _1275 = ((_1126 - 1.0) * _1272) * _1272;
                            float _1256 = 1.0 + _1275;
                            vec2 _1276 = _1253 * _1256;
                            float _1278 = ((-1.0) - _1275) * shadowTexelDepth;
                            float _1279 = _1276.x;
                            vec2 _1285 = _1105 + _1244.xy;
                            float _1289 = _1244.z;
                            float _1259 = textureLod(shadowMap, vec3((_1285 + vec3(_1279, _1276.y, _1278).xy) * shadowSpace, _1289 + min(_1278, 0.0)), 0.0);
                            float _1293 = -_1255;
                            float _1294 = _1293 * shadowTexelDepth;
                            _1255 = _1256;
                            _1258 = _1259;
                            _1260 *= (1.0 - clamp(_1259 - textureLod(shadowMap, vec3((_1285 + vec3(_1279, _1276.y, _1294).xy) * shadowSpace, _1289 + min(_1294, 0.0)), 0.0), 0.0, 1.0));
                            _1262++;
                            continue;
                        }
                        _1209 = _1208 + (_1260 * _1258);
                    }
                    _1310 = _1208 * 0.125;
                    break;
                } while(false);
                _1439 = _1310;
            }
            else
            {
                vec3 _1325 = vec3(_936.xy * shadowAreas[_1033].x, _1049);
                vec3 _1330 = vec3(_937.xy * shadowAreas[_1033].x, _1051);
                float _1340 = shadowTexel * 0.75;
                float _1344 = _947 - ((shadowTexelDepth / shadowAreas[_1033].x) * (1.0 + (2.5 * _1067)));
                vec2 _1352 = abs(_1325.xy) + abs(_1330.xy);
                float _1356 = max(max(_1352.x, _1352.y), 1.0000000116860974230803549289703e-07);
                float _1359 = min(1.0, (10.0 * shadowTexel) / _1356);
                float _1360 = 0.560000002384185791015625 * _1359;
                vec3 _1361 = _1325 * _1360;
                float _1362 = 0.189999997615814208984375 * _1359;
                vec3 _1363 = _1325 * _1362;
                vec3 _1364 = _1330 * _1360;
                vec3 _1365 = _1330 * _1362;
                float _1367 = shadowTexel * (-0.75);
                vec3 _1369 = (_1363 + _1364) + vec3(_1367, _1367, 0.0);
                vec2 _1373 = vec2(float(_1033 - 2 * (_1033 / 2)), float(_1033 / 2)) + vec3(vec3(((_958 * shadowAreas[_1033].x) + vec2(0.5)) + shadowAreas[_1033].yz, _947).xy + (_1082 * shadowTexel), _1344).xy;
                vec3 _1386 = (_1361 - _1365) + vec3(_1340, _1367, 0.0);
                vec3 _1400 = (_1365 - _1361) + vec3(_1367, _1340, 0.0);
                vec3 _1414 = (vec3(_1340, _1340, 0.0) - _1363) - _1364;
                float _1427 = 2.5 * shadowTexel;
                _1439 = clamp(((((((textureLod(shadowMap, vec3((_1373 + _1369.xy) * shadowSpace, _1344 + min(_1369.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1373 + _1386.xy) * shadowSpace, _1344 + min(_1386.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1373 + _1400.xy) * shadowSpace, _1344 + min(_1400.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1373 + _1414.xy) * shadowSpace, _1344 + min(_1414.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1427 / clamp(1.5 * _1356, shadowTexel * 0.3125, _1427), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _1443 = clamp(((_1032 - _954) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _1584;
            if (_1443 > 0.0)
            {
                int _1447 = _1033 + 1;
                float _1582;
                if (_1447 < shadowCount)
                {
                    vec3 _1468 = vec3(_936.xy * shadowAreas[_1447].x, _1049);
                    vec3 _1473 = vec3(_937.xy * shadowAreas[_1447].x, _1051);
                    float _1483 = shadowTexel * 0.75;
                    float _1487 = _947 - ((shadowTexelDepth / shadowAreas[_1447].x) * (1.0 + (2.5 * _1067)));
                    vec2 _1495 = abs(_1468.xy) + abs(_1473.xy);
                    float _1499 = max(max(_1495.x, _1495.y), 1.0000000116860974230803549289703e-07);
                    float _1502 = min(1.0, (10.0 * shadowTexel) / _1499);
                    float _1503 = 0.560000002384185791015625 * _1502;
                    vec3 _1504 = _1468 * _1503;
                    float _1505 = 0.189999997615814208984375 * _1502;
                    vec3 _1506 = _1468 * _1505;
                    vec3 _1507 = _1473 * _1503;
                    vec3 _1508 = _1473 * _1505;
                    float _1510 = shadowTexel * (-0.75);
                    vec3 _1512 = (_1506 + _1507) + vec3(_1510, _1510, 0.0);
                    vec2 _1516 = vec2(float(_1447 - 2 * (_1447 / 2)), float(_1447 / 2)) + vec3(vec3(((_958 * shadowAreas[_1447].x) + vec2(0.5)) + shadowAreas[_1447].yz, _947).xy + (_1082 * shadowTexel), _1487).xy;
                    vec3 _1529 = (_1504 - _1508) + vec3(_1483, _1510, 0.0);
                    vec3 _1543 = (_1508 - _1504) + vec3(_1510, _1483, 0.0);
                    vec3 _1557 = (vec3(_1483, _1483, 0.0) - _1506) - _1507;
                    float _1570 = 2.5 * shadowTexel;
                    _1582 = clamp(((((((textureLod(shadowMap, vec3((_1516 + _1512.xy) * shadowSpace, _1487 + min(_1512.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1516 + _1529.xy) * shadowSpace, _1487 + min(_1529.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1516 + _1543.xy) * shadowSpace, _1487 + min(_1543.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1516 + _1557.xy) * shadowSpace, _1487 + min(_1557.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1570 / clamp(1.5 * _1499, shadowTexel * 0.3125, _1570), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _1582 = 1.0;
                }
                _1584 = mix(_1439, _1582, _1443);
            }
            else
            {
                _1584 = _1439;
            }
            _1586 = 1.0 - _1584;
            break;
        } while(false);
        float _1587 = 1.0 - _1586;
        float _1628;
        if (softShadows != 0)
        {
            float _1604 = (0.02999999932944774627685546875 * _555) + 0.0199999995529651641845703125;
            bool _1607 = abs(dFdx(_555)) < _1604;
            float _1612 = float(abs(dFdy(_555)) < _1604);
            float _1623 = 2.0;
            float _1624 = 1.0;
            _1628 = ((_1587 + (float(_1607) * (_1587 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_1587))))) + (_1612 * (_1587 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_1587))))) / ((_1607 ? 2.0 : 1.0) + _1612);
        }
        else
        {
            _1628 = _1587;
        }
        float _1671;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1671 = 1.0;
                break;
            }
            vec2 _1648 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1650 = abs(_1648 - vec2(0.5));
            _1671 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1648, 0.0).x, clamp((0.5 - max(_1650.x, _1650.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1673 = _1628 * _1671;
    }
    else
    {
        _1673 = 0.0;
    }
    vec3 _1687 = waterColor * (((ambientCube[2] * 1.0).xyz * 0.89999997615814208984375) + (sunColor * ((_1673 * clamp(_917.y, 0.0, 1.0)) * 0.5)));
    float _1690 = 1.0 - _914;
    vec3 _2275;
    if (_311)
    {
        _2275 = _1687 * _914;
    }
    else
    {
        vec3 _1696 = reflect(_560, _523);
        _1696.y = (abs(_1696.y) + 0.004999999888241291046142578125) + ((2.5 * _543) * _543);
        vec3 _1704 = normalize(_1696);
        float _1708 = clamp((_543 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
        float _1710 = min(floor(_1708), 4.0);
        vec4 _1712;
        _1712 = vec4(0.0);
        vec4 _1713;
        int _1715 = 0;
        for (;;)
        {
            bool _1725;
            if (_1715 < 4)
            {
                _1725 = _1715 < roomCount;
            }
            else
            {
                _1725 = false;
            }
            if (_1725)
            {
                vec3 _1734 = roomHigh[_1715].xyz - pass_TEXCOORD0.xyz;
                vec3 _1735 = min(pass_TEXCOORD0.xyz - roomLow[_1715].xyz, _1734);
                float _1741 = min(_1735.x, min(_1735.y, _1735.z)) + 0.0500000007450580596923828125;
                float _1746 = clamp(_1741 * 2.857142925262451171875, 0.0, 1.0) + ((_1741 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
                if (_1746 <= 0.0)
                {
                    _1713 = _1712;
                    int _1716 = _1715 + 1;
                    _1712 = _1713;
                    _1715 = _1716;
                    continue;
                }
                float _1750 = _1704.x;
                float _1757;
                if (_1750 < 0.0)
                {
                    _1757 = min(_1750, -9.9999997473787516355514526367188e-06);
                }
                else
                {
                    _1757 = max(_1750, 9.9999997473787516355514526367188e-06);
                }
                float _1758 = _1704.y;
                float _1765;
                if (_1758 < 0.0)
                {
                    _1765 = min(_1758, -9.9999997473787516355514526367188e-06);
                }
                else
                {
                    _1765 = max(_1758, 9.9999997473787516355514526367188e-06);
                }
                float _1766 = _1704.z;
                float _1773;
                if (_1766 < 0.0)
                {
                    _1773 = min(_1766, -9.9999997473787516355514526367188e-06);
                }
                else
                {
                    _1773 = max(_1766, 9.9999997473787516355514526367188e-06);
                }
                vec3 _1774 = vec3(_1757, _1765, _1773);
                vec3 _1778 = max((roomLow[_1715].xyz - pass_TEXCOORD0.xyz) / _1774, _1734 / _1774);
                vec3 _1791 = normalize((pass_TEXCOORD0.xyz + (_1774 * max(min(_1778.x, min(_1778.y, _1778.z)), 0.0))) - roomPlace[_1715].xyz);
                float _1793 = exp2(-_1710);
                vec2 _1796 = vec2(2.0, reflectionRows);
                float _1799 = reflectionSize * _1793;
                vec3 _1809 = _1791 / vec3((abs(_1791.x) + abs(_1791.y)) + abs(_1791.z));
                vec2 _1816 = vec2((_1809.x < 0.0) ? (-1.0) : 1.0, (_1809.z < 0.0) ? (-1.0) : 1.0);
                bool _1818 = _1809.y >= 0.0;
                vec2 _1827;
                if (_1818)
                {
                    _1827 = _1809.xz;
                }
                else
                {
                    _1827 = (vec2(1.0) - abs(_1809.zx)) * _1816;
                }
                float _1837 = float(_1715);
                float _1848 = exp2((-1.0) - _1710);
                float _1849 = reflectionSize * _1848;
                vec2 _1858;
                if (_1818)
                {
                    _1858 = _1809.xz;
                }
                else
                {
                    _1858 = (vec2(1.0) - abs(_1809.zx)) * _1816;
                }
                _1713 = _1712 + (vec4(mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1793), _1837) + ((((((_1827 * 0.5) + vec2(0.5)) * (_1799 - 2.0)) + vec2(1.0)) / vec2(_1799)) * _1793)) / _1796, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1848), _1837) + ((((((_1858 * 0.5) + vec2(0.5)) * (_1849 - 2.0)) + vec2(1.0)) / vec2(_1849)) * _1848)) / _1796, 0.0).xyz, vec3(_1708 - _1710)), 1.0) * _1746);
                int _1716 = _1715 + 1;
                _1712 = _1713;
                _1715 = _1716;
                continue;
            }
            else
            {
                break;
            }
        }
        vec4 _1900;
        if (_1712.w > 0.0)
        {
            _1900 = vec4(_1712.xyz / vec3(_1712.w), clamp(_1712.w * 4.0, 0.0, 1.0));
        }
        else
        {
            _1900 = vec4(0.0);
        }
        float _1901 = _543 * _543;
        vec3 _1904 = normalize(_1704 + vec3(0.0, _1901, 0.0));
        bool _1914;
        if (skyRow >= 0)
        {
            _1914 = bakedRange <= 0.0;
        }
        else
        {
            _1914 = false;
        }
        vec3 _2062;
        if (_1914)
        {
            float _1921 = clamp(((_543 * 0.5) - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
            float _1923 = min(floor(_1921), 4.0);
            float _1925 = exp2(-_1923);
            vec2 _1928 = vec2(2.0, reflectionRows);
            float _1931 = reflectionSize * _1925;
            vec3 _1941 = _1904 / vec3((abs(_1904.x) + abs(_1904.y)) + abs(_1904.z));
            vec2 _1948 = vec2((_1941.x < 0.0) ? (-1.0) : 1.0, (_1941.z < 0.0) ? (-1.0) : 1.0);
            bool _1950 = _1941.y >= 0.0;
            vec2 _1959;
            if (_1950)
            {
                _1959 = _1941.xz;
            }
            else
            {
                _1959 = (vec2(1.0) - abs(_1941.zx)) * _1948;
            }
            float _1969 = float(skyRow);
            float _1980 = exp2((-1.0) - _1923);
            float _1981 = reflectionSize * _1980;
            vec2 _1990;
            if (_1950)
            {
                _1990 = _1941.xz;
            }
            else
            {
                _1990 = (vec2(1.0) - abs(_1941.zx)) * _1948;
            }
            _2062 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1925), _1969) + ((((((_1959 * 0.5) + vec2(0.5)) * (_1931 - 2.0)) + vec2(1.0)) / vec2(_1931)) * _1925)) / _1928, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1980), _1969) + ((((((_1990 * 0.5) + vec2(0.5)) * (_1981 - 2.0)) + vec2(1.0)) / vec2(_1981)) * _1980)) / _1928, 0.0).xyz, vec3(_1921 - _1923));
        }
        else
        {
            vec3 _2061;
            do
            {
                if (bakedRange > 0.0)
                {
                    vec3 _2019 = _1904 * _1904;
                    _2061 = (((ambientCube[int(_1904.x < 0.0)] * _2019.x) + (ambientCube[(_1904.y < 0.0) ? 3 : 2] * _2019.y)) + (ambientCube[(_1904.z < 0.0) ? 5 : 4] * _2019.z)).xyz;
                    break;
                }
                float _2053 = 0.25 * _1901;
                _2061 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1904.y, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _2053, 0.0199999995529651641845703125 + _2053, _1904.y)));
                break;
            } while(false);
            _2062 = _2061;
        }
        vec3 _2066 = mix(_2062, _1900.xyz, vec3(_1900.w));
        vec3 _2273;
        if (_570)
        {
            vec3 _2069 = vec3(0.0, -0.00999999977648258209228515625, 0.0);
            vec3 _2070 = vec3(0.0, 0.00999999977648258209228515625, 0.0);
            vec3 _2072 = pass_TEXCOORD0.xyz + vec3(_558.x ? vec3(0.0, -0.00999999977648258209228515625, 0.0).x : vec3(0.0, 0.00999999977648258209228515625, 0.0).x, _558.y ? vec3(0.0, -0.00999999977648258209228515625, 0.0).y : vec3(0.0, 0.00999999977648258209228515625, 0.0).y, _558.z ? vec3(0.0, -0.00999999977648258209228515625, 0.0).z : vec3(0.0, 0.00999999977648258209228515625, 0.0).z);
            float _2074 = (0.60000002384185791015625 * _555) + 4.0;
            float _2076 = 0.1500000059604644775390625 + (0.0199999995529651641845703125 * _555);
            vec2 _2229;
            bool _2230;
            do
            {
                float _2081;
                float _2086;
                vec2 _2224;
                bool _2225;
                vec2 _2226;
                bool _2227;
                float _2080 = _555;
                int _2083 = 1;
                float _2085 = 0.0;
                for (;;)
                {
                    if (_2083 <= 14)
                    {
                        float _2091 = float(_2083) * 0.071428574621677398681640625;
                        _2086 = (_2074 * _2091) * sqrt(_2091);
                        vec4 _2100 = toClip * vec4(_2072 + (_1704 * _2086), 1.0);
                        _2081 = max(_2100.w, 0.00999999977648258209228515625);
                        vec2 _2114 = vec3(gl_FragCoord.xy + (((_2100.xy / vec2(_2081)) - _557) * sceneSpan.zw), _2081).xy;
                        bool _2125;
                        if (all(greaterThan(_2114, sceneEnds.xy)))
                        {
                            _2125 = all(lessThan(_2114, sceneEnds.zw));
                        }
                        else
                        {
                            _2125 = false;
                        }
                        if (!_2125)
                        {
                            _2224 = _252;
                            _2225 = _250;
                            _2226 = gl_FragCoord.xy;
                            _2227 = false;
                            break;
                        }
                        float _2144 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_2114 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                        bool _2149;
                        if (_2144 < _2081)
                        {
                            _2149 = _2144 > 0.0;
                        }
                        else
                        {
                            _2149 = false;
                        }
                        bool _2155;
                        if (_2149)
                        {
                            _2155 = _2144 > (min(_2081, _2080) - _2076);
                        }
                        else
                        {
                            _2155 = false;
                        }
                        if (_2155)
                        {
                            float _2162;
                            _2162 = _2086;
                            float _2160;
                            float _2163;
                            float _2159 = _2085;
                            int _2164 = 0;
                            for (; _2164 < 4; _2159 = _2160, _2162 = _2163, _2164++)
                            {
                                float _2170 = 0.5 * (_2159 + _2162);
                                vec4 _2177 = toClip * vec4(_2072 + (_1704 * _2170), 1.0);
                                float _2179 = max(_2177.w, 0.00999999977648258209228515625);
                                float _2199 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_2177.xy / vec2(_2179)) - _557) * sceneSpan.zw), _2179).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                                bool _2204;
                                if (_2199 < _2179)
                                {
                                    _2204 = _2199 > 0.0;
                                }
                                else
                                {
                                    _2204 = false;
                                }
                                _2163 = _2204 ? _2170 : _2162;
                                _2160 = _2204 ? _2159 : _2170;
                            }
                            vec4 _2211 = toClip * vec4(_2072 + (_1704 * _2162), 1.0);
                            float _2213 = max(_2211.w, 0.00999999977648258209228515625);
                            vec2 _2223 = vec3(gl_FragCoord.xy + (((_2211.xy / vec2(_2213)) - _557) * sceneSpan.zw), _2213).xy;
                            _2224 = _2223;
                            _2225 = true;
                            _2226 = _2223;
                            _2227 = true;
                            break;
                        }
                        _2080 = _2081;
                        _2083++;
                        _2085 = _2086;
                        continue;
                    }
                    else
                    {
                        _2224 = _252;
                        _2225 = _250;
                        _2226 = gl_FragCoord.xy;
                        _2227 = false;
                        break;
                    }
                }
                if (_2227)
                {
                    _2229 = _2224;
                    _2230 = _2225;
                    break;
                }
                _2229 = _2226;
                _2230 = _2227;
                break;
            } while(false);
            vec3 _2272;
            if (_2230)
            {
                vec2 _2244 = min(_2229 - sceneEnds.xy, sceneEnds.zw - _2229) / abs(sceneSpan.zw);
                vec3 _2252 = textureLod(texture0, clamp(_2229, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
                _2272 = mix(_2066, mix(_2252 * vec3(0.077399380505084991455078125), pow(max((_2252 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _2252)) / vec3(max(exposure, 9.9999997473787516355514526367188e-05)), vec3(clamp(min(_2244.x, _2244.y) * 8.0, 0.0, 1.0)));
            }
            else
            {
                _2272 = _2066;
            }
            _2273 = _2272;
        }
        else
        {
            _2273 = _2066;
        }
        _2275 = _2273 * _914;
    }
    float _2278 = clamp(dot(_523, _917), 0.0, 1.0);
    vec3 _2280 = normalize(_917 + _301);
    float _2282 = clamp(dot(_523, _2280), 0.0, 1.0);
    float _2285 = _543 * _543;
    float _2286 = _2285 * _2285;
    float _2290 = (((_2282 * _2286) - _2282) * _2282) + 1.0;
    float _2292 = _2285 / clamp(_2285, 0.0, 1.0);
    float _2298 = 1.0 - _2286;
    float _2301 = sqrt(((_545 * _545) * _2298) + _2286);
    vec3 _2322;
    _2322 = vec3(0.0);
    vec3 _2323;
    int _2325 = 0;
    for (;;)
    {
        bool _2335;
        if (_2325 < 32)
        {
            _2335 = _2325 < lightCount;
        }
        else
        {
            _2335 = false;
        }
        if (_2335)
        {
            int _2347 = int(lightColor[_2325].w);
            int _2348 = _2347 & 3;
            int _2351 = ((_2347 >> 2) & 15) - 1;
            vec3 _2666;
            do
            {
                if (_2348 == 2)
                {
                    vec3 _2474;
                    do
                    {
                        vec3 _2366 = lightPlace[_2325].xyz - pass_TEXCOORD0.xyz;
                        float _2367 = dot(_2366, lightAim[_2325].xyz);
                        float _2369 = dot(_2366, _2366);
                        bool _2375;
                        if ((-_2367) > 0.0)
                        {
                            _2375 = _2369 > (lightPlace[_2325].w * lightPlace[_2325].w);
                        }
                        else
                        {
                            _2375 = true;
                        }
                        if (_2375)
                        {
                            _2474 = vec3(0.0);
                            break;
                        }
                        vec3 _2382 = normalize(cross(lightAim[_2325].xyz, lightSide[_2325].xyz)) * lightSide[_2325].w;
                        float _2384 = _2369 / (lightPlace[_2325].w * lightPlace[_2325].w);
                        float _2387 = clamp(1.0 - (_2384 * _2384), 0.0, 1.0);
                        vec3 _2391 = reflect(_560, _523);
                        float _2392 = dot(_2391, lightAim[_2325].xyz);
                        float _2399;
                        if (_2392 < (-0.001000000047497451305389404296875))
                        {
                            _2399 = _2367 / _2392;
                        }
                        else
                        {
                            _2399 = sqrt(_2369);
                        }
                        vec3 _2402 = (pass_TEXCOORD0.xyz + (_2391 * _2399)) - lightPlace[_2325].xyz;
                        vec3 _2417 = ((lightPlace[_2325].xyz + (lightSide[_2325].xyz * clamp(dot(_2402, lightSide[_2325].xyz) / max(dot(lightSide[_2325].xyz, lightSide[_2325].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_2382 * clamp(dot(_2402, _2382) / max(dot(_2382, _2382), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0.xyz;
                        float _2419 = max(length(_2417), 0.001000000047497451305389404296875);
                        vec3 _2421 = vec3(_2419);
                        vec3 _2429 = _2417 / _2421;
                        float _2436 = clamp(dot(_523, _2429), 0.0, 1.0);
                        vec3 _2438 = normalize(_2429 + _301);
                        float _2440 = clamp(dot(_523, _2438), 0.0, 1.0);
                        float _2446 = (((_2440 * _2286) - _2440) * _2440) + 1.0;
                        float _2449 = _2285 / clamp(_2285 + clamp((sqrt((4.0 * length(lightSide[_2325].xyz)) * lightSide[_2325].w) * 0.25) / _2419, 0.0, 1.0), 0.0, 1.0);
                        _2474 = (((((lightColor[_2325].xyz * clamp(dot((-_2417) / _2421, lightAim[_2325].xyz), 0.0, 1.0)) / vec3(max(_2419 * _2419, 0.00999999977648258209228515625))) * _2436) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_301, _2438), 0.0, 1.0), 5.0))) * min((((_2286 / (_2446 * _2446)) * _2449) * _2449) * (0.5 / max((_2436 * _2301) + (_545 * sqrt(((_2436 * _2436) * _2298) + _2286)), 9.9999997473787516355514526367188e-05)), 64.0))) * _2387) * _2387;
                        break;
                    } while(false);
                    _2666 = _2474;
                    break;
                }
                vec3 _2475 = lightPlace[_2325].xyz - pass_TEXCOORD0.xyz;
                float _2476 = dot(_2475, _2475);
                bool _2477 = _2348 == 3;
                float _2484;
                if (_2477)
                {
                    _2484 = max(length(lightSide[_2325].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _2484 = 0.0;
                }
                float _2485 = lightPlace[_2325].w + _2484;
                if (_2476 > (_2485 * _2485))
                {
                    _2666 = vec3(0.0);
                    break;
                }
                vec3 _2490 = reflect(_560, _523);
                vec3 _2537;
                float _2538;
                vec3 _2539;
                if (_2477)
                {
                    vec3 _2495 = lightSide[_2325].xyz / vec3(_2484);
                    float _2496 = dot(_2475, _2495);
                    float _2503 = max(sqrt(max(_2476 - (_2496 * _2496), 0.0)), max(lightAim[_2325].w, 0.0500000007450580596923828125));
                    vec3 _2507 = lightPlace[_2325].xyz + (_2495 * clamp(-_2496, -_2484, _2484));
                    vec3 _2508 = _2507 - pass_TEXCOORD0.xyz;
                    float _2524 = dot(lightSide[_2325].xyz, _2490);
                    _2537 = lightPlace[_2325].xyz + (lightSide[_2325].xyz * clamp(((dot(_2490, _2475) * _2524) - dot(_2475, lightSide[_2325].xyz)) / max(dot(lightSide[_2325].xyz, lightSide[_2325].xyz) - (_2524 * _2524), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _2538 = ((atan((_2484 + _2496) / _2503) + atan((_2484 - _2496) / _2503)) / ((2.0 * _2484) * _2503)) * max(dot(_2508, _2508), max(lightAim[_2325].w * lightAim[_2325].w, 0.00999999977648258209228515625));
                    _2539 = _2507;
                }
                else
                {
                    _2537 = lightPlace[_2325].xyz;
                    _2538 = 1.0;
                    _2539 = lightPlace[_2325].xyz;
                }
                vec3 _2540 = _2539 - pass_TEXCOORD0.xyz;
                float _2541 = dot(_2540, _2540);
                float _2543 = _2541 / (lightPlace[_2325].w * lightPlace[_2325].w);
                float _2546 = clamp(1.0 - (_2543 * _2543), 0.0, 1.0);
                vec3 _2553 = (lightColor[_2325].xyz * ((_2546 * _2546) / max(_2541, max(lightAim[_2325].w * lightAim[_2325].w, 0.00999999977648258209228515625)))) * _2538;
                vec3 _2556 = _2540 * inversesqrt(max(_2541, 9.9999999747524270787835121154785e-07));
                vec3 _2569;
                if (_2348 == 1)
                {
                    float _2566 = clamp((dot(-_2556, lightAim[_2325].xyz) - lightSide[_2325].x) * lightSide[_2325].y, 0.0, 1.0);
                    _2569 = _2553 * (_2566 * _2566);
                }
                else
                {
                    _2569 = _2553;
                }
                bool _2574;
                if (lightAim[_2325].w <= 0.0)
                {
                    _2574 = _2348 != 3;
                }
                else
                {
                    _2574 = false;
                }
                if (_2574)
                {
                    float _2578 = clamp(dot(_523, _2556), 0.0, 1.0);
                    vec3 _2580 = normalize(_2556 + _301);
                    float _2582 = clamp(dot(_523, _2580), 0.0, 1.0);
                    float _2588 = (((_2582 * _2286) - _2582) * _2582) + 1.0;
                    _2666 = (_2569 * _2578) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_301, _2580), 0.0, 1.0), 5.0))) * min((((_2286 / (_2588 * _2588)) * _2292) * _2292) * (0.5 / max((_2578 * _2301) + (_545 * sqrt(((_2578 * _2578) * _2298) + _2286)), 9.9999997473787516355514526367188e-05)), 64.0));
                    break;
                }
                vec3 _2611 = _2537 - pass_TEXCOORD0.xyz;
                vec3 _2614 = (_2490 * dot(_2611, _2490)) - _2611;
                vec3 _2621 = _2611 + (_2614 * clamp(lightAim[_2325].w * inversesqrt(max(dot(_2614, _2614), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _2623 = max(length(_2621), 0.001000000047497451305389404296875);
                vec3 _2625 = _2621 / vec3(_2623);
                float _2630 = clamp(dot(_523, _2625), 0.0, 1.0);
                vec3 _2632 = normalize(_2625 + _301);
                float _2634 = clamp(dot(_523, _2632), 0.0, 1.0);
                float _2640 = (((_2634 * _2286) - _2634) * _2634) + 1.0;
                float _2643 = _2285 / clamp(_2285 + clamp((lightAim[_2325].w * 0.5) / _2623, 0.0, 1.0), 0.0, 1.0);
                _2666 = (_2569 * _2630) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_301, _2632), 0.0, 1.0), 5.0))) * min((((_2286 / (_2640 * _2640)) * _2643) * _2643) * (0.5 / max((_2630 * _2301) + (_545 * sqrt(((_2630 * _2630) * _2298) + _2286)), 9.9999997473787516355514526367188e-05)), 64.0));
                break;
            } while(false);
            bool _2672;
            if (_2351 >= 0)
            {
                _2672 = any(greaterThan(_2666, vec3(0.00200000009499490261077880859375)));
            }
            else
            {
                _2672 = false;
            }
            vec3 _2854;
            if (_2672)
            {
                float _2852;
                do
                {
                    vec3 _2679 = pass_TEXCOORD0.xyz - lightPlace[_2325].xyz;
                    float _2688 = ((2.0 * lightShadowPlace[_2351].w) * length(_2679)) / (lightShadowPlace[_2351].z / lightShadowTexel);
                    vec3 _2698 = _2679 + ((_523 * _2688) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_523, -normalize(_2679)), 0.0, 1.0)))));
                    bool _2704;
                    if (_2348 != 0)
                    {
                        _2704 = _2348 == 3;
                    }
                    else
                    {
                        _2704 = true;
                    }
                    vec3 _2782;
                    vec2 _2783;
                    if (_2704)
                    {
                        int _2761;
                        vec3 _2762;
                        do
                        {
                            vec3 _2710 = abs(_2698);
                            float _2711 = _2710.x;
                            float _2712 = _2710.y;
                            bool _2718;
                            if (_2711 >= _2712)
                            {
                                _2718 = _2711 >= _2710.z;
                            }
                            else
                            {
                                _2718 = false;
                            }
                            if (_2718)
                            {
                                bool _2722 = _2698.x > 0.0;
                                float _2730;
                                if (_2722)
                                {
                                    _2730 = _2698.z;
                                }
                                else
                                {
                                    _2730 = -_2698.z;
                                }
                                _2761 = _2722 ? 0 : 1;
                                _2762 = vec3(_2730, _2698.y, _2711);
                                break;
                            }
                            float _2733 = _2710.z;
                            if (_2712 >= _2733)
                            {
                                bool _2738 = _2698.y > 0.0;
                                float _2746;
                                if (_2738)
                                {
                                    _2746 = _2698.x;
                                }
                                else
                                {
                                    _2746 = -_2698.x;
                                }
                                _2761 = _2738 ? 2 : 3;
                                _2762 = vec3(_2746, _2698.z, _2712);
                                break;
                            }
                            bool _2750 = _2698.z > 0.0;
                            float _2758;
                            if (_2750)
                            {
                                _2758 = -_2698.x;
                            }
                            else
                            {
                                _2758 = _2698.x;
                            }
                            _2761 = _2750 ? 4 : 5;
                            _2762 = vec3(_2758, _2698.y, _2733);
                            break;
                        } while(false);
                        _2782 = _2762;
                        _2783 = lightShadowPlace[_2351].xy + (vec2(float(_2761 - 3 * (_2761 / 3)), float(_2761 / 3)) * lightShadowPlace[_2351].z);
                    }
                    else
                    {
                        bvec3 _2773 = bvec3(abs(lightAim[_2325].y) > 0.9900000095367431640625);
                        vec3 _2776 = normalize(cross(lightAim[_2325].xyz, vec3(_2773.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _2773.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _2773.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _2782 = vec3(dot(_2698, _2776), dot(_2698, cross(_2776, lightAim[_2325].xyz)), dot(_2698, lightAim[_2325].xyz));
                        _2783 = lightShadowPlace[_2351].xy;
                    }
                    if (_2782.z <= 0.0500000007450580596923828125)
                    {
                        _2852 = 1.0;
                        break;
                    }
                    vec2 _2793 = ((_2782.xy / vec2(_2782.z * lightShadowPlace[_2351].w)) * 0.5) + vec2(0.5);
                    bool _2801;
                    if (!any(lessThan(_2793, vec2(0.0))))
                    {
                        _2801 = any(greaterThan(_2793, vec2(1.0)));
                    }
                    else
                    {
                        _2801 = true;
                    }
                    if (_2801)
                    {
                        _2852 = 1.0;
                        break;
                    }
                    float _2811 = (lightPlace[_2325].w / (lightPlace[_2325].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_2782.z - (_2688 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _2812 = vec2(lightShadowTexel);
                    vec2 _2813 = _2783 + _2812;
                    vec2 _2816 = (_2783 + vec2(lightShadowPlace[_2351].z)) - _2812;
                    vec2 _2818 = _2783 + (_2793 * lightShadowPlace[_2351].z);
                    float _2819 = lightShadowTexel * 1.7000000476837158203125;
                    float _2827;
                    _2827 = textureLod(lightShadowMap, vec3(clamp(_2818, _2813, _2816), _2811), 0.0) * 1.5;
                    for (int _2830 = 0; _2830 < 8; )
                    {
                        float _2836 = (float(_2830) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _2827 += textureLod(lightShadowMap, vec3(clamp(_2818 + ((vec2(cos(_2836), sin(_2836)) * (((_2830 - 2 * (_2830 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _2819), _2813, _2816), _2811), 0.0);
                        _2830++;
                        continue;
                    }
                    _2852 = _2827 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _2854 = _2666 * _2852;
            }
            else
            {
                _2854 = _2666;
            }
            _2323 = _2322 + _2854;
            _2322 = _2323;
            _2325++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2857 = _899 * _1690;
    vec3 _2859 = max(vec3(1.0) - _2857, vec3(0.001000000047497451305389404296875));
    vec3 _2863 = (((((_1687 * (vec3(1.0) - _899)) * _1690) + _2275) + ((((sunColor * _2278) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_301, _2280), 0.0, 1.0), 5.0))) * min((((_2286 / (_2290 * _2290)) * _2292) * _2292) * (0.5 / max((_2278 * _2301) + (_545 * sqrt(((_2278 * _2278) * _2298) + _2286)), 9.9999997473787516355514526367188e-05)), 64.0))) * _1673) + _2322)) / _2859) * exposure;
    vec3 _2934;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2934 = _2863;
            break;
        }
        vec3 _2871 = pass_TEXCOORD0.xyz - viewPos;
        float _2873 = max(length(_2871), 0.001000000047497451305389404296875);
        float _2875 = dot(_2871, sunDirection) / _2873;
        float _2878 = airAhead * airAhead;
        float _2884 = inversesqrt(max((1.0 + _2878) - ((2.0 * airAhead) * _2875), 9.9999997473787516355514526367188e-05));
        float _2911 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2914 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2915 = _2914 - _2911;
        float _2929;
        if (abs(_2915) > 0.001000000047497451305389404296875)
        {
            _2929 = (exp(-_2911) - exp(-_2914)) / _2915;
        }
        else
        {
            _2929 = exp(-_2911);
        }
        _2934 = mix(((airEven * (1.0 + (_2875 * _2875))) + (airForward * ((((1.0 - _2878) * _2884) * _2884) * _2884))) + airAround, _2863, exp((-airHides) * (_2873 * _2929)));
        break;
    } while(false);
    vec3 _2972;
    if (isUnbounded != 0)
    {
        _2972 = _2934;
    }
    else
    {
        vec3 _2971;
        do
        {
            float _2947 = max(_2934.x, max(_2934.y, _2934.z));
            if (_2947 < 0.7599999904632568359375)
            {
                _2971 = _2934;
                break;
            }
            float _2953 = 1.0 - (0.0576000027358531951904296875 / (_2947 + (-0.519999980926513671875)));
            _2971 = mix(mix(vec3(_2953), (_2934 * _2953) / vec3(_2947), vec3(1.0 / ((0.1500000059604644775390625 * (_2947 - _2953)) + 1.0))), mix(_2934, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2934, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2934)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2972 = _2971;
    }
    bool _2977;
    vec3 _2995;
    do
    {
        _2977 = mistAhead.w <= 0.0;
        if (_2977)
        {
            _2995 = viewPos;
            break;
        }
        vec3 _2982 = pass_TEXCOORD0.xyz - mistEye;
        _2995 = mistEye + (_2982 * min(1.0 / max(dot(_2982, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _3065;
    do
    {
        if (fogThickness <= 0.0)
        {
            _3065 = _2972;
            break;
        }
        vec3 _3003 = pass_TEXCOORD0.xyz - _2995;
        float _3008 = sqrt(dot(_3003, _3003) * dot(sunDirection.xz, sunDirection.xz));
        float _3017;
        if (_3008 > 9.9999997473787516355514526367188e-05)
        {
            _3017 = clamp(dot(_3003.xz, sunDirection.xz) / _3008, 0.0, 1.0);
        }
        else
        {
            _3017 = 0.0;
        }
        float _3042 = max((_2995.y - fogFloor) * fogThinning, -4.0);
        float _3045 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _3046 = _3045 - _3042;
        float _3060;
        if (abs(_3046) > 0.001000000047497451305389404296875)
        {
            _3060 = (exp(-_3042) - exp(-_3045)) / _3046;
        }
        else
        {
            _3060 = exp(-_3042);
        }
        _3065 = mix(mix(fogColor, fogSunColor, vec3(_3017)) + (fogGlow * pow(clamp(dot(normalize(_3003), sunDirection), 0.0, 1.0), 12.0)), _2972, vec3(exp(((-fogThickness) * length(_3003)) * _3060)));
        break;
    } while(false);
    vec3 _3199;
    do
    {
        if (_2977)
        {
            _3199 = _3065;
            break;
        }
        vec3 _3072 = pass_TEXCOORD0.xyz - mistEye;
        float _3076 = dot(_3072, mistAhead.xyz);
        vec2 _3090 = vec2(0.5) + ((vec2(dot(_3072, mistAcross.xyz), dot(_3072, mistUpward.xyz)) * 0.5) / vec2(max(_3076, 9.9999997473787516355514526367188e-05)));
        float _3098 = sqrt(clamp(_3076 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _3101 = floor(_3098 + (-0.5));
        float _3102 = (_3098 - 1.0) - _3101;
        float _3103 = _3101 - 1.0;
        vec4 _3128;
        do
        {
            if (_3103 < 0.0)
            {
                _3128 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3118 = mistTile.xy * 0.5;
            _3128 = textureLod(mistMap, (vec2(_3103 - mistTile.z * trunc(_3103 / mistTile.z), floor(_3103 / mistTile.z)) + clamp(_3090, _3118, vec2(1.0) - _3118)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3129 = 0.5 - _3102;
        float _3135 = min(_3101 + 1.0, mistUpward.w - 1.0);
        vec4 _3160;
        do
        {
            if (_3135 < 0.0)
            {
                _3160 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3150 = mistTile.xy * 0.5;
            _3160 = textureLod(mistMap, (vec2(_3135 - mistTile.z * trunc(_3135 / mistTile.z), floor(_3135 / mistTile.z)) + clamp(_3090, _3150, vec2(1.0) - _3150)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3161 = 0.5 + _3102;
        vec4 _3189;
        do
        {
            if (_3101 < 0.0)
            {
                _3189 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3179 = mistTile.xy * 0.5;
            _3189 = textureLod(mistMap, (vec2(_3101 - mistTile.z * trunc(_3101 / mistTile.z), floor(_3101 / mistTile.z)) + clamp(_3090, _3179, vec2(1.0) - _3179)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _3194 = ((_3128 * ((0.5 * _3129) * _3129)) + (_3189 * (0.75 - (_3102 * _3102)))) + (_3160 * ((0.5 * _3161) * _3161));
        _3199 = (_3065 * _3194.w) + _3194.xyz;
        break;
    } while(false);
    vec3 _3214 = textureLod(texture0, clamp(gl_FragCoord.xy + (_854 * clamp(vec2(_868, _882) / max(abs(_854) * 3.0, vec2(0.001000000047497451305389404296875)), vec2(0.0), vec2(1.0))), sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
    finalColor = vec4(max((pow(max((_3199 * _2859) + (mix(_3214 * vec3(0.077399380505084991455078125), pow(max((_3214 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _3214)) * _2857), vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), clamp(pass_TEXCOORD0.w * 249.9999847412109375, 0.0, 1.0));
}
