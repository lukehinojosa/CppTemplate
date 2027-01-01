// Made from water_lit.frag.hlsl by tools/build_shaders.py; edit that file instead. f411949985b58354
float _316;
bool _317;
vec2 _318;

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
uniform float waterTurn;
uniform vec3 waterColor;
uniform float insideNearest;
uniform vec3 lookTakes;
uniform float insideAcross;
uniform vec3 insideLevel;
uniform float insidePlain;
uniform vec4 windWaves[8];
uniform vec4 windBlow;
uniform vec4 windHigher[4];
uniform vec4 windSpans[4];
uniform vec4 capMoves;
uniform vec2 capLines;
uniform float capWind;
uniform float capCover;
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
uniform vec4 waterLightPlaces[4];
uniform vec4 waterTiles[4];
uniform vec4 waterTakes[4];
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
uniform sampler2D texture3;
uniform sampler2D reflectionMap;
uniform sampler2D texture0;
uniform sampler2DShadow lightShadowMap;
uniform sampler2D mistMap;

in vec4 pass_TEXCOORD0;
in vec3 pass_TEXCOORD1;
in vec4 pass_TEXCOORD2;
in vec4 pass_TEXCOORD3;
layout(location = 0) out vec4 finalColor;

void main()
{
    if ((pass_TEXCOORD0.w - 9.9999997473787516355514526367188e-05) < 0.0)
    {
        discard;
    }
    vec3 _394 = viewPos - pass_TEXCOORD0.xyz;
    float _395 = length(_394);
    vec3 _397 = _394 / vec3(_395);
    vec3 _398 = normalize(pass_TEXCOORD1);
    vec3 _399 = pass_TEXCOORD0.xyz - viewPos;
    vec4 _405 = vec4(pass_TEXCOORD0.xyz, 1.0);
    vec4 _408 = toClip * _405;
    float _409 = _408.w;
    vec3 _412 = _399 * (insideNearest / max(_409, insideNearest));
    bool _430;
    if ((viewPos.y + _412.y) < (insideLevel.x + clamp(dot(_412.xz, insideLevel.yz), -0.300000011920928955078125, 0.300000011920928955078125)))
    {
        _430 = _395 > 0.5;
    }
    else
    {
        _430 = false;
    }
    bool _444;
    if (insideNearest > 0.0)
    {
        bool _443;
        if (!_430)
        {
            bool _442;
            if (dot(_398, _397) < 0.0)
            {
                _442 = viewPos.y < pass_TEXCOORD0.y;
            }
            else
            {
                _442 = false;
            }
            _443 = _442;
        }
        else
        {
            _443 = true;
        }
        _444 = _443;
    }
    else
    {
        _444 = false;
    }
    bool _446 = true;
    bool _447 = false;
    if (_444)
    {
        discard;
    }
    bool _456 = capWind > 0.0;
    vec2 _528;
    if (_456)
    {
        vec2 _462;
        _462 = vec2(0.0);
        vec2 _463;
        for (int _465 = 0; _465 < 8; _462 = _463, _465++)
        {
            float _476 = dot(windWaves[_465].xy, pass_TEXCOORD0.xz) + windWaves[_465].z;
            float _478 = cos(_476);
            float _486;
            if (windWaves[_465].x > 0.0)
            {
                _486 = _478;
            }
            else
            {
                _486 = -_478;
            }
            _463 = _462 + (vec2(sin(_476), _486) * windWaves[_465].w);
        }
        vec3 _495;
        _495 = windBlow.xyz;
        for (int _498 = 0; _498 < 4; )
        {
            _495 = mix(_495, windHigher[_498].xyz, vec3(clamp((pass_TEXCOORD0.y - windSpans[_498].x) * windSpans[_498].y, 0.0, 1.0)));
            _498++;
            continue;
        }
        vec2 _515 = clamp(_462, vec2(-1.0), vec2(1.0)) * _495.z;
        _528 = (_495.xy * (1.0 + _515.x)) + (vec2(-_495.y, _495.x) * (_515.y * 0.3499999940395355224609375));
    }
    else
    {
        _528 = vec2(0.0);
    }
    float _540;
    if (_456)
    {
        _540 = sqrt((0.000600000028498470783233642578125 + (0.00511999987065792083740234375 * length(_528))) * 47.438327789306640625) * capWind;
    }
    else
    {
        _540 = 1.0;
    }
    float _550 = ((ripplesSteep * _540) * clamp((pass_TEXCOORD0.w - 0.004999999888241291046142578125) * 16.666667938232421875, 0.0, 1.0)) * (1.0 + clamp(length(((pass_TEXCOORD2.yz * 2.0) - vec2(1.0)) * 4.0) * 0.5, 0.0, 1.0));
    float _557 = abs((fract(waterTurn) * 2.0) - 1.0);
    vec2 _559 = pass_TEXCOORD0.xz - pass_TEXCOORD3.xy;
    float _560 = floor(waterTurn);
    vec2 _562 = _559 + (vec2(0.730000019073486328125, 1.309999942779541015625) * _560);
    vec2 _564 = pass_TEXCOORD0.xz - pass_TEXCOORD3.zw;
    float _566 = floor(waterTurn + 0.5);
    vec2 _569 = (_564 + (vec2(0.730000019073486328125, 1.309999942779541015625) * _566)) + vec2(1.10000002384185791015625, 0.4000000059604644775390625);
    float _570 = _562.x;
    float _572 = _562.y;
    vec4 _583 = texture(texture2, _562 * vec2(0.4000000059604644775390625));
    vec4 _589 = texture(texture2, (vec2((_570 * 0.790000021457672119140625) - (_572 * 0.612999975681304931640625), (_570 * 0.612999975681304931640625) + (_572 * 0.790000021457672119140625)) * vec2(0.108108110725879669189453125)) + vec2(0.37000000476837158203125));
    float _590 = _589.x;
    float _592 = _589.y;
    vec4 _612 = texture(texture2, ((vec2((_570 * 0.36000001430511474609375) + (_572 * 0.933000028133392333984375), (_572 * 0.36000001430511474609375) - (_570 * 0.933000028133392333984375)) * 3.099999904632568359375) * vec2(0.4000000059604644775390625)) + vec2(0.61000001430511474609375));
    float _613 = _612.x;
    float _615 = _612.y;
    float _639 = 1.0 - _557;
    vec2 _640 = dFdx(pass_TEXCOORD0.xz);
    vec2 _641 = dFdy(pass_TEXCOORD0.xz);
    float _642 = _640.x;
    float _643 = _641.y;
    float _645 = _640.y;
    float _646 = _641.x;
    float _648 = (_642 * _643) - (_645 * _646);
    vec2 _657 = vec2((abs(_648) > 9.9999999600419720025001879548654e-13) ? _648 : 9.9999999600419720025001879548654e-13);
    vec2 _658 = ((dFdx(_562) * _643) - (dFdy(_562) * _645)) / _657;
    vec2 _664 = ((dFdy(_562) * _642) - (dFdx(_562) * _646)) / _657;
    float _684 = _569.x;
    float _686 = _569.y;
    vec4 _697 = texture(texture2, _569 * vec2(0.4000000059604644775390625));
    vec4 _703 = texture(texture2, (vec2((_684 * 0.790000021457672119140625) - (_686 * 0.612999975681304931640625), (_684 * 0.612999975681304931640625) + (_686 * 0.790000021457672119140625)) * vec2(0.108108110725879669189453125)) + vec2(0.37000000476837158203125));
    float _704 = _703.x;
    float _706 = _703.y;
    vec4 _726 = texture(texture2, ((vec2((_684 * 0.36000001430511474609375) + (_686 * 0.933000028133392333984375), (_686 * 0.36000001430511474609375) - (_684 * 0.933000028133392333984375)) * 3.099999904632568359375) * vec2(0.4000000059604644775390625)) + vec2(0.61000001430511474609375));
    float _727 = _726.x;
    float _729 = _726.y;
    vec2 _753 = dFdx(pass_TEXCOORD0.xz);
    vec2 _754 = dFdy(pass_TEXCOORD0.xz);
    float _755 = _753.x;
    float _756 = _754.y;
    float _758 = _753.y;
    float _759 = _754.x;
    float _761 = (_755 * _756) - (_758 * _759);
    vec2 _770 = vec2((abs(_761) > 9.9999999600419720025001879548654e-13) ? _761 : 9.9999999600419720025001879548654e-13);
    vec2 _771 = ((dFdx(_569) * _756) - (dFdy(_569) * _758)) / _770;
    vec2 _777 = ((dFdy(_569) * _755) - (dFdx(_569) * _759)) / _770;
    vec4 _797 = (vec4((_583.xy + (vec2((_590 * 0.790000021457672119140625) + (_592 * 0.612999975681304931640625), (_592 * 0.790000021457672119140625) - (_590 * 0.612999975681304931640625)) * 0.800000011920928955078125)) + (vec2((_613 * 0.36000001430511474609375) - (_615 * 0.933000028133392333984375), (_615 * 0.36000001430511474609375) + (_613 * 0.933000028133392333984375)) * 0.60000002384185791015625), (_583.zw + (_589.zw * 0.63999998569488525390625)) + (_612.zw * 0.36000001430511474609375)) * (_639 * (0.20000000298023223876953125 + (0.800000011920928955078125 * smoothstep(0.25, 0.75, (2.0 * abs((_658.x * _664.y) - (_658.y * _664.x))) / max(dot(_658, _658) + dot(_664, _664), 9.9999999747524270787835121154785e-07)))))) + (vec4((_697.xy + (vec2((_704 * 0.790000021457672119140625) + (_706 * 0.612999975681304931640625), (_706 * 0.790000021457672119140625) - (_704 * 0.612999975681304931640625)) * 0.800000011920928955078125)) + (vec2((_727 * 0.36000001430511474609375) - (_729 * 0.933000028133392333984375), (_729 * 0.36000001430511474609375) + (_727 * 0.933000028133392333984375)) * 0.60000002384185791015625), (_697.zw + (_703.zw * 0.63999998569488525390625)) + (_726.zw * 0.36000001430511474609375)) * (_557 * (0.20000000298023223876953125 + (0.800000011920928955078125 * smoothstep(0.25, 0.75, (2.0 * abs((_771.x * _777.y) - (_771.y * _777.x))) / max(dot(_771, _771) + dot(_777, _777), 9.9999999747524270787835121154785e-07))))));
    vec2 _804 = _797.xy;
    vec2 _806 = ((-_398.xz) / vec2(max(_398.y, 0.100000001490116119384765625))) + (_804 * _550);
    vec2 _812 = max(_797.zw - (_804 * _804), vec2(0.0)) * (_550 * _550);
    vec3 _818 = normalize(vec3(-_806.x, 1.0, -_806.y));
    vec3 _824 = normalize(_818 + (_397 * max(0.02999999932944774627685546875 - dot(_818, _397), 0.0)));
    float _829 = sqrt((6.2499998421117197722196578979492e-06 + _812.x) + _812.y);
    float _830 = sqrt(_829);
    vec3 _831 = dFdx(_824);
    vec3 _832 = dFdy(_824);
    float _837 = _830 * _830;
    float _844 = clamp(sqrt(sqrt(clamp((_837 * _837) + min(0.25 * (dot(_831, _831) + dot(_832, _832)), 0.180000007152557373046875), 0.0, 1.0))), 0.0500000007450580596923828125, 0.3499999940395355224609375);
    float _846 = max(dot(_824, _397), 0.001000000047497451305389404296875);
    vec2 _850 = _408.xy / vec2(_409);
    vec3 _851 = -_397;
    vec3 _852 = refract(_851, _824, 0.750187575817108154296875);
    bool _855 = distanceScale.x != 0.0;
    float _888;
    if (_855)
    {
        float _875 = ((distanceScale.x / max(distanceScale.y - textureLod(texture1, (gl_FragCoord.xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07)) / _409) - 1.0;
        float _887;
        if (_875 > (-0.0500000007450580596923828125))
        {
            _887 = min(pass_TEXCOORD0.w, ((max(_875, 0.0) * _395) * max(_397.y, 0.0)) + 0.0199999995529651641845703125);
        }
        else
        {
            _887 = pass_TEXCOORD0.w;
        }
        _888 = _887;
    }
    else
    {
        _888 = pass_TEXCOORD0.w;
    }
    float _892 = _888 / max(-_852.y, 0.20000000298023223876953125);
    vec4 _900 = toClip * vec4(pass_TEXCOORD0.xyz + (_852 * min(_892, 30.0)), 1.0);
    float _902 = max(_900.w, 0.00999999977648258209228515625);
    vec2 _915 = vec3(gl_FragCoord.xy + (((_900.xy / vec2(_902)) - _850) * sceneSpan.zw), _902).xy;
    bool _923;
    if (all(lessThan(abs(_915 - gl_FragCoord.xy), vec2(1.5))))
    {
        _923 = _892 < 0.25;
    }
    else
    {
        _923 = false;
    }
    bool _934;
    if (_855)
    {
        _934 = !_923;
    }
    else
    {
        _934 = false;
    }
    bool _938;
    if (_934)
    {
        _938 = !all(lessThan(exp((-lookTakes) * _892), vec3(0.0030000000260770320892333984375)));
    }
    else
    {
        _938 = false;
    }
    float _1090;
    vec2 _1091;
    if (_938)
    {
        float _943 = min((_892 * 1.60000002384185791015625) + 0.100000001490116119384765625, 30.0);
        vec2 _1084;
        float _1085;
        bool _1086;
        do
        {
            vec4 _949 = toClip * vec4(_852, 0.0);
            float _952;
            float _957;
            vec2 _1077;
            float _1078;
            bool _1079;
            vec2 _1080;
            float _1081;
            bool _1082;
            float _951 = _409;
            int _954 = 1;
            float _956 = 0.0;
            for (;;)
            {
                if (_954 <= 8)
                {
                    float _962 = float(_954) * 0.125;
                    _957 = (_943 * _962) * sqrt(_962);
                    vec4 _966 = _408 + (_949 * _957);
                    _952 = max(_966.w, 0.00999999977648258209228515625);
                    vec2 _977 = vec3(gl_FragCoord.xy + (((_966.xy / vec2(_952)) - _850) * sceneSpan.zw), _952).xy;
                    bool _988;
                    if (all(greaterThan(_977, sceneEnds.xy)))
                    {
                        _988 = all(lessThan(_977, sceneEnds.zw));
                    }
                    else
                    {
                        _988 = false;
                    }
                    if (!_988)
                    {
                        _1077 = _318;
                        _1078 = _316;
                        _1079 = _317;
                        _1080 = gl_FragCoord.xy;
                        _1081 = _943;
                        _1082 = false;
                        break;
                    }
                    float _1007 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_977 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                    bool _1012;
                    if (_1007 < _952)
                    {
                        _1012 = _1007 > _409;
                    }
                    else
                    {
                        _1012 = false;
                    }
                    bool _1018;
                    if (_1012)
                    {
                        _1018 = _1007 > (min(_952, _951) - 1000000.0);
                    }
                    else
                    {
                        _1018 = false;
                    }
                    if (_1018)
                    {
                        float _1025;
                        _1025 = _957;
                        float _1023;
                        float _1026;
                        float _1022 = _956;
                        int _1027 = 0;
                        for (; _1027 < 4; _1022 = _1023, _1025 = _1026, _1027++)
                        {
                            float _1033 = 0.5 * (_1022 + _1025);
                            vec4 _1035 = _408 + (_949 * _1033);
                            float _1037 = max(_1035.w, 0.00999999977648258209228515625);
                            float _1057 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_1035.xy / vec2(_1037)) - _850) * sceneSpan.zw), _1037).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                            bool _1062;
                            if (_1057 < _1037)
                            {
                                _1062 = _1057 > _409;
                            }
                            else
                            {
                                _1062 = false;
                            }
                            _1026 = _1062 ? _1033 : _1025;
                            _1023 = _1062 ? _1022 : _1033;
                        }
                        vec4 _1064 = _408 + (_949 * _1025);
                        float _1066 = max(_1064.w, 0.00999999977648258209228515625);
                        vec2 _1076 = vec3(gl_FragCoord.xy + (((_1064.xy / vec2(_1066)) - _850) * sceneSpan.zw), _1066).xy;
                        _1077 = _1076;
                        _1078 = _1025;
                        _1079 = true;
                        _1080 = _1076;
                        _1081 = _1025;
                        _1082 = true;
                        break;
                    }
                    _951 = _952;
                    _954++;
                    _956 = _957;
                    continue;
                }
                else
                {
                    _1077 = _318;
                    _1078 = _316;
                    _1079 = _317;
                    _1080 = gl_FragCoord.xy;
                    _1081 = _943;
                    _1082 = false;
                    break;
                }
            }
            if (_1082)
            {
                _1084 = _1077;
                _1085 = _1078;
                _1086 = _1079;
                break;
            }
            _1084 = _1080;
            _1085 = _1081;
            _1086 = _1082;
            break;
        } while(false);
        bvec2 _1088 = bvec2(_1086);
        _1090 = _1086 ? _1085 : _892;
        _1091 = vec2(_1088.x ? _1084.x : _915.x, _1088.y ? _1084.y : _915.y);
    }
    else
    {
        _1090 = _892;
        _1091 = _915;
    }
    vec2 _1092 = _1091 - gl_FragCoord.xy;
    float _1106;
    if (_1092.x < 0.0)
    {
        _1106 = gl_FragCoord.x - sceneEnds.x;
    }
    else
    {
        _1106 = sceneEnds.z - gl_FragCoord.x;
    }
    float _1120;
    if (_1092.y < 0.0)
    {
        _1120 = gl_FragCoord.y - sceneEnds.y;
    }
    else
    {
        _1120 = sceneEnds.w - gl_FragCoord.y;
    }
    vec2 _1128 = gl_FragCoord.xy + (_1092 * clamp(vec2(_1106, _1120) / max(abs(_1092) * 3.0, vec2(0.001000000047497451305389404296875)), vec2(0.0), vec2(1.0)));
    bool _1185;
    if (_855)
    {
        _1185 = min(min(distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1128 + vec2(-1.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07), distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1128 + vec2(1.0, -1.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07)), min(distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1128 + vec2(-1.0, 1.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07), distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1128 + vec2(1.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07))) < _409;
    }
    else
    {
        _1185 = false;
    }
    bvec2 _1186 = bvec2(_1185);
    float _1197 = 0.980000019073486328125 * (pow(1.0 - _846, 5.0 * exp((-1.89999997615814208984375) * _829)) / (1.0 + ((13.5 * _829) * _830)));
    vec3 _1201 = normalize(sunDirection);
    float _1960;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec4 _1211 = lightViewProj * _405;
        float _1869;
        do
        {
            vec3 _1219 = ((_1211.xyz / vec3(_1211.w)) * 0.5) + vec3(0.5);
            vec3 _1220 = dFdx(_1219);
            vec3 _1221 = dFdy(_1219);
            if (shadowsEnabled == 0)
            {
                _1869 = 0.0;
                break;
            }
            float _1227 = _1201.y;
            if (_1227 <= 0.0)
            {
                _1869 = 1.0;
                break;
            }
            float _1231 = _1219.z;
            if (_1231 > 1.0)
            {
                _1869 = 0.0;
                break;
            }
            float _1238 = 1.0 - (32.0 * shadowTexel);
            vec2 _1242 = _1219.xy - vec2(0.5);
            vec2 _1247 = abs((_1242 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1251 = max(_1247.x, _1247.y) * 2.0;
            bool _1258;
            if (_1251 >= _1238)
            {
                _1258 = shadowCount > 1;
            }
            else
            {
                _1258 = false;
            }
            float _1272;
            if (_1258)
            {
                vec2 _1267 = abs((_1242 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1272 = max(_1267.x, _1267.y) * 2.0;
            }
            else
            {
                _1272 = _1251;
            }
            bool _1280;
            if (_1272 >= _1238)
            {
                _1280 = shadowCount > 2;
            }
            else
            {
                _1280 = false;
            }
            float _1294;
            if (_1280)
            {
                vec2 _1289 = abs((_1242 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1294 = max(_1289.x, _1289.y) * 2.0;
            }
            else
            {
                _1294 = _1272;
            }
            bool _1302;
            if (_1294 >= _1238)
            {
                _1302 = shadowCount > 3;
            }
            else
            {
                _1302 = false;
            }
            float _1316;
            if (_1302)
            {
                vec2 _1311 = abs((_1242 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1316 = max(_1311.x, _1311.y) * 2.0;
            }
            else
            {
                _1316 = _1294;
            }
            int _1317 = _1302 ? 3 : (_1280 ? 2 : int(_1258));
            if (_1316 >= _1238)
            {
                _1869 = 0.0;
                break;
            }
            float _1326 = _1220.x;
            float _1327 = _1221.y;
            float _1329 = _1220.y;
            float _1330 = _1221.x;
            float _1333 = _1220.z;
            float _1335 = _1221.z;
            float _1351 = min(max(sqrt(1.0 - min(_1227 * _1227, 1.0)) / _1227, ((length(vec2((_1333 * _1327) - (_1329 * _1335), (_1326 * _1335) - (_1333 * _1330))) / max(abs((_1326 * _1327) - (_1329 * _1330)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1354 = bvec3(abs(_1227) > 0.9900000095367431640625);
            vec3 _1357 = normalize(cross(vec3(_1354.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1354.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1354.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _1201));
            vec2 _1365 = (vec2(_1357.y, cross(_1201, _1357).y) * 1.5) * clamp(_1351 * 0.25, 0.0, 1.0);
            float _1722;
            if (softShadows != 0)
            {
                float _1593;
                do
                {
                    vec2 _1388 = vec2(float(_1317 - 2 * (_1317 / 2)), float(_1317 / 2));
                    float _1396 = _1231 - ((shadowTexelDepth / shadowAreas[_1317].x) * (1.0 + (2.5 * _1351)));
                    vec3 _1399 = vec3(vec3(((_1242 * shadowAreas[_1317].x) + vec2(0.5)) + shadowAreas[_1317].yz, _1231).xy + (_1365 * shadowTexel), _1396);
                    float _1402 = tan(sunSize);
                    float _1409 = max(min(9.5 / max(_1402 * shadowAreas[_1317].x, 9.9999999747524270787835121154785e-07), _1396 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _1412 = ((_1409 * _1402) * shadowAreas[_1317].x) * shadowTexel;
                    float _1416 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _1420 = (((_1351 * _1412) / shadowTexel) * shadowTexelDepth) / shadowAreas[_1317].x;
                    vec2 _1424 = _1388 + _1399.xy;
                    float _1432;
                    _1432 = 1.0 - textureLod(shadowMap, vec3(_1424 * shadowSpace, _1396), 0.0);
                    for (int _1435 = 0; _1435 < 8; )
                    {
                        float _1439 = float(_1435);
                        float _1442 = (_1439 * 2.3999631404876708984375) + (_1416 * 6.283185482025146484375);
                        vec2 _1449 = vec2(cos(_1442), sin(_1442)) * sqrt((_1439 + 0.5) * 0.125);
                        float _1453 = (-_1420) * length(_1449);
                        _1432 += (1.0 - textureLod(shadowMap, vec3((_1424 + vec3(_1449 * _1412, _1453).xy) * shadowSpace, _1396 + min(_1453, 0.0)), 0.0));
                        _1435++;
                        continue;
                    }
                    bool _1471;
                    if (_1432 >= 0.00999999977648258209228515625)
                    {
                        _1471 = _1432 > 8.9899997711181640625;
                    }
                    else
                    {
                        _1471 = true;
                    }
                    if (_1471)
                    {
                        _1593 = float(_1432 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _1476 = _1220.xy;
                    vec2 _1479 = _1221.xy;
                    vec2 _1482 = abs(_1476 * shadowAreas[_1317].x) + abs(_1479 * shadowAreas[_1317].x);
                    float _1489 = min(1.0, (10.0 * shadowTexel) / max(max(_1482.x, _1482.y), 1.0000000116860974230803549289703e-07));
                    float _1491;
                    _1491 = 0.0;
                    float _1492;
                    for (int _1494 = 0; _1494 < 8; _1491 = _1492, _1494++)
                    {
                        float _1500 = float(_1494);
                        float _1501 = _1500 * 2.3999631404876708984375;
                        float _1503 = _1501 + ((1.0 - _1416) * 6.283185482025146484375);
                        float _1509 = sqrt((_1500 + 0.5) * 0.125);
                        vec2 _1512 = ((vec2(cos(_1503), sin(_1503)) * _1509) * 0.5) * _1489;
                        float _1513 = _1512.x;
                        float _1516 = _1512.y;
                        vec2 _1519 = ((_1476 * _1513) * shadowAreas[_1317].x) + ((_1479 * _1516) * shadowAreas[_1317].x);
                        vec3 _1527 = _1399 + vec3(_1519, min((_1513 * _1333) + (_1516 * _1335), 0.0));
                        float _1529 = _1501 + (_1416 * 6.283185482025146484375);
                        vec2 _1536 = (((vec2(cos(_1529), sin(_1529)) * _1509) * _1402) * shadowAreas[_1317].x) * shadowTexel;
                        float _1541;
                        float _1543;
                        _1541 = 1.0;
                        _1543 = 1.0;
                        float _1538 = 0.0;
                        int _1545 = 0;
                        for (; _1545 < (4 + min(softShadows, 0)); )
                        {
                            float _1555 = ((float(_1545) + 0.5) + (0.5 * _1416)) * 0.25;
                            float _1558 = ((_1409 - 1.0) * _1555) * _1555;
                            float _1539 = 1.0 + _1558;
                            vec2 _1559 = _1536 * _1539;
                            float _1561 = ((-1.0) - _1558) * shadowTexelDepth;
                            float _1562 = _1559.x;
                            vec2 _1568 = _1388 + _1527.xy;
                            float _1572 = _1527.z;
                            float _1542 = textureLod(shadowMap, vec3((_1568 + vec3(_1562, _1559.y, _1561).xy) * shadowSpace, _1572 + min(_1561, 0.0)), 0.0);
                            float _1576 = -_1538;
                            float _1577 = _1576 * shadowTexelDepth;
                            _1538 = _1539;
                            _1541 = _1542;
                            _1543 *= (1.0 - clamp(_1542 - textureLod(shadowMap, vec3((_1568 + vec3(_1562, _1559.y, _1577).xy) * shadowSpace, _1572 + min(_1577, 0.0)), 0.0), 0.0, 1.0));
                            _1545++;
                            continue;
                        }
                        _1492 = _1491 + (_1543 * _1541);
                    }
                    _1593 = _1491 * 0.125;
                    break;
                } while(false);
                _1722 = _1593;
            }
            else
            {
                vec3 _1608 = vec3(_1220.xy * shadowAreas[_1317].x, _1333);
                vec3 _1613 = vec3(_1221.xy * shadowAreas[_1317].x, _1335);
                float _1623 = shadowTexel * 0.75;
                float _1627 = _1231 - ((shadowTexelDepth / shadowAreas[_1317].x) * (1.0 + (2.5 * _1351)));
                vec2 _1635 = abs(_1608.xy) + abs(_1613.xy);
                float _1639 = max(max(_1635.x, _1635.y), 1.0000000116860974230803549289703e-07);
                float _1642 = min(1.0, (10.0 * shadowTexel) / _1639);
                float _1643 = 0.560000002384185791015625 * _1642;
                vec3 _1644 = _1608 * _1643;
                float _1645 = 0.189999997615814208984375 * _1642;
                vec3 _1646 = _1608 * _1645;
                vec3 _1647 = _1613 * _1643;
                vec3 _1648 = _1613 * _1645;
                float _1650 = shadowTexel * (-0.75);
                vec3 _1652 = (_1646 + _1647) + vec3(_1650, _1650, 0.0);
                vec2 _1656 = vec2(float(_1317 - 2 * (_1317 / 2)), float(_1317 / 2)) + vec3(vec3(((_1242 * shadowAreas[_1317].x) + vec2(0.5)) + shadowAreas[_1317].yz, _1231).xy + (_1365 * shadowTexel), _1627).xy;
                vec3 _1669 = (_1644 - _1648) + vec3(_1623, _1650, 0.0);
                vec3 _1683 = (_1648 - _1644) + vec3(_1650, _1623, 0.0);
                vec3 _1697 = (vec3(_1623, _1623, 0.0) - _1646) - _1647;
                float _1710 = 2.5 * shadowTexel;
                _1722 = clamp(((((((textureLod(shadowMap, vec3((_1656 + _1652.xy) * shadowSpace, _1627 + min(_1652.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1656 + _1669.xy) * shadowSpace, _1627 + min(_1669.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1656 + _1683.xy) * shadowSpace, _1627 + min(_1683.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1656 + _1697.xy) * shadowSpace, _1627 + min(_1697.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1710 / clamp(1.5 * _1639, shadowTexel * 0.3125, _1710), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _1726 = clamp(((_1316 - _1238) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _1867;
            if (_1726 > 0.0)
            {
                int _1730 = _1317 + 1;
                float _1865;
                if (_1730 < shadowCount)
                {
                    vec3 _1751 = vec3(_1220.xy * shadowAreas[_1730].x, _1333);
                    vec3 _1756 = vec3(_1221.xy * shadowAreas[_1730].x, _1335);
                    float _1766 = shadowTexel * 0.75;
                    float _1770 = _1231 - ((shadowTexelDepth / shadowAreas[_1730].x) * (1.0 + (2.5 * _1351)));
                    vec2 _1778 = abs(_1751.xy) + abs(_1756.xy);
                    float _1782 = max(max(_1778.x, _1778.y), 1.0000000116860974230803549289703e-07);
                    float _1785 = min(1.0, (10.0 * shadowTexel) / _1782);
                    float _1786 = 0.560000002384185791015625 * _1785;
                    vec3 _1787 = _1751 * _1786;
                    float _1788 = 0.189999997615814208984375 * _1785;
                    vec3 _1789 = _1751 * _1788;
                    vec3 _1790 = _1756 * _1786;
                    vec3 _1791 = _1756 * _1788;
                    float _1793 = shadowTexel * (-0.75);
                    vec3 _1795 = (_1789 + _1790) + vec3(_1793, _1793, 0.0);
                    vec2 _1799 = vec2(float(_1730 - 2 * (_1730 / 2)), float(_1730 / 2)) + vec3(vec3(((_1242 * shadowAreas[_1730].x) + vec2(0.5)) + shadowAreas[_1730].yz, _1231).xy + (_1365 * shadowTexel), _1770).xy;
                    vec3 _1812 = (_1787 - _1791) + vec3(_1766, _1793, 0.0);
                    vec3 _1826 = (_1791 - _1787) + vec3(_1793, _1766, 0.0);
                    vec3 _1840 = (vec3(_1766, _1766, 0.0) - _1789) - _1790;
                    float _1853 = 2.5 * shadowTexel;
                    _1865 = clamp(((((((textureLod(shadowMap, vec3((_1799 + _1795.xy) * shadowSpace, _1770 + min(_1795.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1799 + _1812.xy) * shadowSpace, _1770 + min(_1812.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1799 + _1826.xy) * shadowSpace, _1770 + min(_1826.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1799 + _1840.xy) * shadowSpace, _1770 + min(_1840.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1853 / clamp(1.5 * _1782, shadowTexel * 0.3125, _1853), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _1865 = 1.0;
                }
                _1867 = mix(_1722, _1865, _1726);
            }
            else
            {
                _1867 = _1722;
            }
            _1869 = 1.0 - _1867;
            break;
        } while(false);
        float _1870 = 1.0 - _1869;
        bool _1877;
        if (softShadows != 0)
        {
            _1877 = _409 > 0.0;
        }
        else
        {
            _1877 = false;
        }
        float _1915;
        if (_1877)
        {
            float _1891 = (0.02999999932944774627685546875 * _409) + 0.0199999995529651641845703125;
            bool _1894 = abs(dFdx(_409)) < _1891;
            float _1899 = float(abs(dFdy(_409)) < _1891);
            float _1910 = 2.0;
            float _1911 = 1.0;
            _1915 = ((_1870 + (float(_1894) * (_1870 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_1870))))) + (_1899 * (_1870 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_1870))))) / ((_1894 ? 2.0 : 1.0) + _1899);
        }
        else
        {
            _1915 = _1870;
        }
        float _1958;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1958 = 1.0;
                break;
            }
            vec2 _1935 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1937 = abs(_1935 - vec2(0.5));
            _1958 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1935, 0.0).x, clamp((0.5 - max(_1937.x, _1937.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1960 = _1915 * _1958;
    }
    else
    {
        _1960 = 0.0;
    }
    vec2 _1963 = dFdx(pass_TEXCOORD0.xz);
    vec2 _1964 = dFdy(pass_TEXCOORD0.xz);
    float _1966 = max(length(_528), 0.00999999977648258209228515625);
    float _1974 = (min(3.8399998629756737500429153442383e-06 * pow(_1966, 3.4100000858306884765625), 0.2199999988079071044921875) * capMoves.w) * smoothstep(0.300000011920928955078125, 1.5, pass_TEXCOORD0.w);
    vec2 _1976 = _528 / vec2(_1966);
    vec2 _1980 = pass_TEXCOORD0.xz - capMoves.xy;
    float _1982 = clamp(_1974 * 14.28571414947509765625, 0.0, 1.0);
    float _1989 = clamp((sqrt(length(_1963) * length(_1964)) * 1.60000002384185791015625) - 0.4000000059604644775390625, 0.0, 1.0);
    bool _1993;
    if (_456)
    {
        _1993 = _1974 >= 0.0003000000142492353916168212890625;
    }
    else
    {
        _1993 = false;
    }
    bool _1997;
    if (_1993)
    {
        _1997 = _1989 < 1.0;
    }
    else
    {
        _1997 = false;
    }
    float _2485;
    if (_1997)
    {
        vec4 _2004 = textureGrad(texture3, _1980 * 0.12999999523162841796875, _1963 * 0.12999999523162841796875, _1964 * 0.12999999523162841796875);
        vec4 _2013 = textureGrad(texture3, (_1980.yx * 0.4099999964237213134765625) + vec2(0.300000011920928955078125), _1963.yx * 0.4099999964237213134765625, _1964.yx * 0.4099999964237213134765625);
        float _2014 = _2004.x;
        float _2015 = _2013.x;
        vec2 _2022 = ((vec2(_2014, _2015) - vec2(0.4199999868869781494140625)) * 0.60000002384185791015625) + ((vec2(_2015, _2014) - vec2(0.4199999868869781494140625)) * vec2(0.300000011920928955078125, -0.300000011920928955078125));
        float _2023 = _1980.x;
        float _2025 = _1980.y;
        float _2032 = _1976.x;
        float _2034 = _1976.y;
        float _2036 = (_2032 * 0.800000011920928955078125) - (_2034 * 0.60000002384185791015625);
        float _2039 = (_2032 * 0.60000002384185791015625) + (_2034 * 0.800000011920928955078125);
        vec2 _2042 = (_1980 + _2022) * vec2(0.25);
        vec2 _2043 = floor(_2042);
        vec2 _2047 = _2043 - (floor(_2043 * vec2(0.00390625)) * 256.0);
        float _2051 = _2047.x;
        vec3 _2055 = fract(vec3(_2051, _2047.y, 1.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2060 = _2055 + vec3(dot(_2055, _2055.yxz + vec3(33.3300018310546875)));
        float _2068 = (capMoves.z * 0.25) + fract((_2060.xxy + _2060.yxx) * _2060.zyx).x;
        float _2069 = fract(_2068);
        float _2070 = floor(_2068);
        vec3 _2075 = fract(vec3(_2051, _2047.y, 8.0 + (_2070 - 256.0 * trunc(_2070 / 256.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2080 = _2075 + vec3(dot(_2075, _2075.yxz + vec3(33.3300018310546875)));
        vec3 _2086 = fract((_2080.xxy + _2080.yxx) * _2080.zyx);
        vec3 _2090 = fract(((_2086 * 91.0) + vec3(1.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2095 = _2090 + vec3(dot(_2090, _2090.yxz + vec3(33.3300018310546875)));
        vec3 _2101 = fract((_2095.xxy + _2095.yxx) * _2095.zyx);
        float _2105 = (0.300000011920928955078125 * _1982) + 0.0199999995529651641845703125;
        float _2112 = mix(0.449999988079071044921875, 1.0, _2101.x);
        float _2114 = _2101.y - 0.5;
        vec2 _2116 = vec2(-_2034, _2032);
        vec2 _2119 = normalize(_1976 + (_2116 * _2114));
        vec2 _2126 = (((_2042 - _2043) - vec2(0.5)) - ((_2086.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 4.0;
        float _2133 = dot(_2126, vec2(-_2119.y, _2119.x)) / (1.2799999713897705078125 * _2112);
        float _2138 = (1.440000057220458984375 * _2112) * (1.0 - exp(_2069 * (-6.0)));
        float _2148 = dot(_2126, _2119) + ((4.0 * _2112) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2133) * _2114)) + ((0.0500000007450580596923828125 * _2133) * _2133)));
        vec2 _2177 = (vec2((_2023 * 0.800000011920928955078125) - (_2025 * 0.60000002384185791015625), (_2023 * 0.60000002384185791015625) + (_2025 * 0.800000011920928955078125)) + (_2022 * 0.800000011920928955078125)) * vec2(0.3125);
        vec2 _2178 = floor(_2177);
        vec2 _2182 = _2178 - (floor(_2178 * vec2(0.00312500004656612873077392578125)) * 320.0);
        float _2184 = _2182.x;
        vec3 _2188 = fract(vec3(_2184, _2182.y, 2.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2193 = _2188 + vec3(dot(_2188, _2188.yxz + vec3(33.3300018310546875)));
        float _2201 = (capMoves.z * 0.3125) + fract((_2193.xxy + _2193.yxx) * _2193.zyx).x;
        float _2202 = fract(_2201);
        float _2203 = floor(_2201);
        vec3 _2208 = fract(vec3(_2184, _2182.y, 9.0 + (_2203 - 320.0 * trunc(_2203 / 320.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2213 = _2208 + vec3(dot(_2208, _2208.yxz + vec3(33.3300018310546875)));
        vec3 _2219 = fract((_2213.xxy + _2213.yxx) * _2213.zyx);
        vec3 _2223 = fract(((_2219 * 91.0) + vec3(2.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2228 = _2223 + vec3(dot(_2223, _2223.yxz + vec3(33.3300018310546875)));
        vec3 _2234 = fract((_2228.xxy + _2228.yxx) * _2228.zyx);
        float _2243 = mix(0.449999988079071044921875, 1.0, _2234.x);
        float _2245 = _2234.y - 0.5;
        vec2 _2250 = normalize(vec2(_2036, _2039) + (vec2(-_2039, _2036) * _2245));
        vec2 _2257 = (((_2177 - _2178) - vec2(0.5)) - ((_2219.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 3.2000000476837158203125;
        float _2264 = dot(_2257, vec2(-_2250.y, _2250.x)) / (1.02400004863739013671875 * _2243);
        float _2269 = (1.15200006961822509765625 * _2243) * (1.0 - exp(_2202 * (-6.0)));
        float _2279 = dot(_2257, _2250) + ((3.2000000476837158203125 * _2243) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2264) * _2245)) + ((0.0500000007450580596923828125 * _2264) * _2264)));
        float _2310 = _1982 * _1982;
        vec2 _2311 = ((_1980 + vec2(1.7000000476837158203125)) + (_2022 * 1.60000002384185791015625)) * vec2(0.125);
        vec2 _2312 = floor(_2311);
        vec2 _2316 = _2312 - (floor(_2312 * vec2(0.0078125)) * 128.0);
        float _2318 = _2316.x;
        vec3 _2322 = fract(vec3(_2318, _2316.y, 3.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2327 = _2322 + vec3(dot(_2322, _2322.yxz + vec3(33.3300018310546875)));
        float _2335 = (capMoves.z * 0.15625) + fract((_2327.xxy + _2327.yxx) * _2327.zyx).x;
        float _2336 = fract(_2335);
        float _2337 = floor(_2335);
        vec3 _2342 = fract(vec3(_2318, _2316.y, 10.0 + (_2337 - 160.0 * trunc(_2337 / 160.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2347 = _2342 + vec3(dot(_2342, _2342.yxz + vec3(33.3300018310546875)));
        vec3 _2353 = fract((_2347.xxy + _2347.yxx) * _2347.zyx);
        vec3 _2357 = fract(((_2353 * 91.0) + vec3(3.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2362 = _2357 + vec3(dot(_2357, _2357.yxz + vec3(33.3300018310546875)));
        vec3 _2368 = fract((_2362.xxy + _2362.yxx) * _2362.zyx);
        float _2379 = mix(0.449999988079071044921875, 1.0, _2368.x);
        float _2381 = _2368.y - 0.5;
        vec2 _2384 = normalize(_1976 + (_2116 * _2381));
        vec2 _2391 = (((_2311 - _2312) - vec2(0.5)) - ((_2353.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 8.0;
        float _2398 = dot(_2391, vec2(-_2384.y, _2384.x)) / (2.559999942779541015625 * _2379);
        float _2403 = (2.88000011444091796875 * _2379) * (1.0 - exp(_2336 * (-6.0)));
        float _2413 = dot(_2391, _2384) + ((8.0 * _2379) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2398) * _2381)) + ((0.0500000007450580596923828125 * _2398) * _2398)));
        float _2440 = max(max((((((clamp((_1982 - _2086.z) / _2105, 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2101.z)) * ((clamp((_2138 - _2148) / (_2112 * 0.16000001132488250732421875), 0.0, 1.0) * clamp((_2148 / (0.4000000059604644775390625 * _2112)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2148 / max(_2138, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2133)), 0.0, 1.0)) * clamp(_2069 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2069), (((((clamp((_1982 - _2219.z) / _2105, 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2234.z)) * ((clamp((_2269 - _2279) / (_2243 * 0.12800000607967376708984375), 0.0, 1.0) * clamp((_2279 / (0.3200000226497650146484375 * _2243)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2279 / max(_2269, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2264)), 0.0, 1.0)) * clamp(_2202 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2202)), (((((clamp((_2310 - _2353.z) / ((0.300000011920928955078125 * _2310) + 0.0199999995529651641845703125), 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2368.z)) * ((clamp((_2403 - _2413) / (_2379 * 0.3200000226497650146484375), 0.0, 1.0) * clamp((_2413 / (0.800000011920928955078125 * _2379)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2413 / max(_2403, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2398)), 0.0, 1.0)) * clamp(_2336 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2336));
        vec2 _2450 = vec2(-capLines.y, capLines.x);
        _2485 = max(_2440, (clamp((((capCover * capMoves.w) * clamp(_1974 * 100.0, 0.0, 1.0)) - 0.0199999995529651641845703125) * 12.0, 0.0, 1.0) * clamp((textureGrad(texture3, vec2(dot(_1980, capLines) * 0.039999999105930328369140625, (dot(_1980, _2450) * 0.3300000131130218505859375) + ((_2014 - 0.4199999868869781494140625) * 0.25)), vec2(dot(_1963, capLines) * 0.039999999105930328369140625, dot(_1963, _2450) * 0.3300000131130218505859375), vec2(dot(_1964, capLines) * 0.039999999105930328369140625, dot(_1964, _2450) * 0.3300000131130218505859375)).x * 2.2000000476837158203125) - 0.75, 0.0, 1.0)) * 0.800000011920928955078125);
    }
    else
    {
        _2485 = 0.0;
    }
    float _2487 = _2485 * (1.0 - _1989);
    float _2493;
    if (_1993)
    {
        _2493 = (_1974 * _1989) * 1.5;
    }
    else
    {
        _2493 = 0.0;
    }
    float _2496 = 1.0 - pass_TEXCOORD2.x;
    float _2502;
    if (_2496 > 0.01200000010430812835693359375)
    {
        _2502 = _2496 * 1.14999997615814208984375;
    }
    else
    {
        _2502 = 0.0;
    }
    float _2503 = max(_2502, _2487);
    float _2506 = max(_2502, (_2487 * _2487) * 0.60000002384185791015625);
    bool _2511;
    if (_2503 <= 0.0)
    {
        _2511 = _2493 > 0.0;
    }
    else
    {
        _2511 = true;
    }
    float _2729;
    vec3 _2730;
    if (_2511)
    {
        vec2 _2518 = (_559 + (vec2(0.37000000476837158203125, 0.709999978542327880859375) * _560)) * vec2(0.58823525905609130859375);
        vec2 _2522 = ((_564 + (vec2(0.589999973773956298828125, 0.23000000417232513427734375) * _566)) + vec2(0.800000011920928955078125)) * vec2(0.58823525905609130859375);
        vec4 _2524 = texture(texture3, _2518);
        vec4 _2526 = texture(texture3, _2522);
        float _2536 = 0.4199999868869781494140625 + ((mix(_2524.x, _2526.x, _557) - 0.4199999868869781494140625) * inversesqrt((_557 * _557) + (_639 * _639)));
        bool _2537 = _557 > 0.5;
        float _2624;
        if (_2537)
        {
            vec2 _2544 = dFdx(pass_TEXCOORD0.xz);
            vec2 _2545 = dFdy(pass_TEXCOORD0.xz);
            float _2546 = _2544.x;
            float _2547 = _2545.y;
            float _2549 = _2544.y;
            float _2550 = _2545.x;
            float _2552 = (_2546 * _2547) - (_2549 * _2550);
            vec2 _2561 = vec2((abs(_2552) > 9.9999999600419720025001879548654e-13) ? _2552 : 9.9999999600419720025001879548654e-13);
            vec2 _2562 = ((dFdx(_2522) * _2547) - (dFdy(_2522) * _2549)) / _2561;
            vec2 _2568 = ((dFdy(_2522) * _2546) - (dFdx(_2522) * _2550)) / _2561;
            _2624 = smoothstep(0.25, 0.75, (2.0 * abs((_2562.x * _2568.y) - (_2562.y * _2568.x))) / max(dot(_2562, _2562) + dot(_2568, _2568), 9.9999999747524270787835121154785e-07));
        }
        else
        {
            vec2 _2584 = dFdx(pass_TEXCOORD0.xz);
            vec2 _2585 = dFdy(pass_TEXCOORD0.xz);
            float _2586 = _2584.x;
            float _2587 = _2585.y;
            float _2589 = _2584.y;
            float _2590 = _2585.x;
            float _2592 = (_2586 * _2587) - (_2589 * _2590);
            vec2 _2601 = vec2((abs(_2592) > 9.9999999600419720025001879548654e-13) ? _2592 : 9.9999999600419720025001879548654e-13);
            vec2 _2602 = ((dFdx(_2518) * _2587) - (dFdy(_2518) * _2589)) / _2601;
            vec2 _2608 = ((dFdy(_2518) * _2586) - (dFdx(_2518) * _2590)) / _2601;
            _2624 = smoothstep(0.25, 0.75, (2.0 * abs((_2602.x * _2608.y) - (_2602.y * _2608.x))) / max(dot(_2602, _2602) + dot(_2608, _2608), 9.9999999747524270787835121154785e-07));
        }
        vec4 _2626 = mix(vec4(0.0, 0.60000002384185791015625, 0.5, 0.5), mix(_2524, _2526, vec4(float(_2537))), vec4(_2624));
        float _2647 = (_2503 * mix(1.0, 0.449999988079071044921875 + (1.2999999523162841796875 * texture(texture3, vec2((pass_TEXCOORD0.x * 0.800000011920928955078125) - (pass_TEXCOORD0.z * 0.60000002384185791015625), (pass_TEXCOORD0.x * 0.60000002384185791015625) + (pass_TEXCOORD0.z * 0.800000011920928955078125)) * 0.1369999945163726806640625).x), clamp(1.60000002384185791015625 - _2503, 0.0, 1.0))) + (0.0599999986588954925537109375 * clamp(_2503 * 2.0, 0.0, 1.0));
        float _2652 = max(length(dFdx(pass_TEXCOORD0.xz)), length(dFdy(pass_TEXCOORD0.xz)));
        float _2669 = _2626.y;
        float _2671 = clamp((_2647 - _2536) + 0.20000000298023223876953125, 0.0, 1.0) * mix(0.699999988079071044921875, 1.0, _2669);
        vec2 _2677 = ((_2626.zw * 2.0) - vec2(1.0)) * (1.0 - (_2671 * 0.4000000059604644775390625));
        vec3 _2692 = normalize(_398 + (vec3(_2677.x, 0.0, _2677.y) * 0.60000002384185791015625));
        vec3 _2697 = _2692 * _2692;
        _2729 = mix((smoothstep(_2536, _2536 + ((mix(0.2199999988079071044921875, 0.119999997317790985107421875, clamp(_2503, 0.0, 1.0)) + (0.4000000059604644775390625 * clamp(_2652 * 12.0, 0.0, 1.0))) * 2.0), _2647) * clamp((_2503 * 6.0) - 0.20000000298023223876953125, 0.0, 1.0)) * mix((_2669 > 0.1500000059604644775390625) ? 1.0 : 0.3499999940395355224609375, 1.0, clamp((_2671 * 2.0) + (_2652 * 300.0), 0.0, 1.0)), 1.0, _2493);
        _2730 = (((((ambientCube[int(_2692.x < 0.0)] * _2697.x) + (ambientCube[(_2692.y < 0.0) ? 3 : 2] * _2697.y)) + (ambientCube[(_2692.z < 0.0) ? 5 : 4] * _2697.z)).xyz * mix(0.550000011920928955078125, 1.0, _2671)) + (sunColor * (_1960 * clamp((dot(_2692, _1201) + 0.1500000059604644775390625) * 0.8695652484893798828125, 0.0, 1.0)))) * mix(0.4199999868869781494140625, 0.7200000286102294921875, _2671);
    }
    else
    {
        _2729 = 0.0;
        _2730 = vec3(0.0);
    }
    vec3 _2742 = exp((-(lookTakes + vec3(_2506 * 2.5))) * _1090);
    float _2757 = 0.980000019073486328125 - _1197;
    vec3 _2759 = reflect(_851, _824);
    vec3 _2766 = _2759;
    _2766.y = (abs(_2759.y) + 0.004999999888241291046142578125) + ((2.5 * _844) * _844);
    vec3 _2767 = normalize(_2766);
    float _2771 = clamp((_844 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _2773 = min(floor(_2771), 4.0);
    vec4 _2775;
    _2775 = vec4(0.0);
    vec4 _2776;
    int _2778 = 0;
    for (;;)
    {
        bool _2788;
        if (_2778 < 4)
        {
            _2788 = _2778 < roomCount;
        }
        else
        {
            _2788 = false;
        }
        if (_2788)
        {
            vec3 _2797 = roomHigh[_2778].xyz - pass_TEXCOORD0.xyz;
            vec3 _2798 = min(pass_TEXCOORD0.xyz - roomLow[_2778].xyz, _2797);
            float _2804 = min(_2798.x, min(_2798.y, _2798.z)) + 0.0500000007450580596923828125;
            float _2809 = clamp(_2804 * 2.857142925262451171875, 0.0, 1.0) + ((_2804 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_2809 <= 0.0)
            {
                _2776 = _2775;
                int _2779 = _2778 + 1;
                _2775 = _2776;
                _2778 = _2779;
                continue;
            }
            float _2813 = _2767.x;
            float _2820;
            if (_2813 < 0.0)
            {
                _2820 = min(_2813, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _2820 = max(_2813, 9.9999997473787516355514526367188e-06);
            }
            float _2821 = _2767.y;
            float _2828;
            if (_2821 < 0.0)
            {
                _2828 = min(_2821, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _2828 = max(_2821, 9.9999997473787516355514526367188e-06);
            }
            float _2829 = _2767.z;
            float _2836;
            if (_2829 < 0.0)
            {
                _2836 = min(_2829, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _2836 = max(_2829, 9.9999997473787516355514526367188e-06);
            }
            vec3 _2837 = vec3(_2820, _2828, _2836);
            vec3 _2841 = max((roomLow[_2778].xyz - pass_TEXCOORD0.xyz) / _2837, _2797 / _2837);
            vec3 _2854 = normalize((pass_TEXCOORD0.xyz + (_2837 * max(min(_2841.x, min(_2841.y, _2841.z)), 0.0))) - roomPlace[_2778].xyz);
            float _2856 = exp2(-_2773);
            vec2 _2859 = vec2(2.0, reflectionRows);
            float _2862 = reflectionSize * _2856;
            vec3 _2872 = _2854 / vec3((abs(_2854.x) + abs(_2854.y)) + abs(_2854.z));
            vec2 _2879 = vec2((_2872.x < 0.0) ? (-1.0) : 1.0, (_2872.z < 0.0) ? (-1.0) : 1.0);
            bool _2881 = _2872.y >= 0.0;
            vec2 _2890;
            if (_2881)
            {
                _2890 = _2872.xz;
            }
            else
            {
                _2890 = (vec2(1.0) - abs(_2872.zx)) * _2879;
            }
            float _2900 = float(_2778);
            float _2911 = exp2((-1.0) - _2773);
            float _2912 = reflectionSize * _2911;
            vec2 _2921;
            if (_2881)
            {
                _2921 = _2872.xz;
            }
            else
            {
                _2921 = (vec2(1.0) - abs(_2872.zx)) * _2879;
            }
            _2776 = _2775 + (vec4(mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _2856), _2900) + ((((((_2890 * 0.5) + vec2(0.5)) * (_2862 - 2.0)) + vec2(1.0)) / vec2(_2862)) * _2856)) / _2859, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _2911), _2900) + ((((((_2921 * 0.5) + vec2(0.5)) * (_2912 - 2.0)) + vec2(1.0)) / vec2(_2912)) * _2911)) / _2859, 0.0).xyz, vec3(_2771 - _2773)), 1.0) * _2809);
            int _2779 = _2778 + 1;
            _2775 = _2776;
            _2778 = _2779;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _2963;
    if (_2775.w > 0.0)
    {
        _2963 = vec4(_2775.xyz / vec3(_2775.w), clamp(_2775.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _2963 = vec4(0.0);
    }
    float _2964 = _844 * _844;
    vec3 _2967 = normalize(_2767 + vec3(0.0, _2964, 0.0));
    bool _2977;
    if (skyRow >= 0)
    {
        _2977 = bakedRange <= 0.0;
    }
    else
    {
        _2977 = false;
    }
    vec3 _3125;
    if (_2977)
    {
        float _2984 = clamp(((_844 * 0.5) - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
        float _2986 = min(floor(_2984), 4.0);
        float _2988 = exp2(-_2986);
        vec2 _2991 = vec2(2.0, reflectionRows);
        float _2994 = reflectionSize * _2988;
        vec3 _3004 = _2967 / vec3((abs(_2967.x) + abs(_2967.y)) + abs(_2967.z));
        vec2 _3011 = vec2((_3004.x < 0.0) ? (-1.0) : 1.0, (_3004.z < 0.0) ? (-1.0) : 1.0);
        bool _3013 = _3004.y >= 0.0;
        vec2 _3022;
        if (_3013)
        {
            _3022 = _3004.xz;
        }
        else
        {
            _3022 = (vec2(1.0) - abs(_3004.zx)) * _3011;
        }
        float _3032 = float(skyRow);
        float _3043 = exp2((-1.0) - _2986);
        float _3044 = reflectionSize * _3043;
        vec2 _3053;
        if (_3013)
        {
            _3053 = _3004.xz;
        }
        else
        {
            _3053 = (vec2(1.0) - abs(_3004.zx)) * _3011;
        }
        _3125 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _2988), _3032) + ((((((_3022 * 0.5) + vec2(0.5)) * (_2994 - 2.0)) + vec2(1.0)) / vec2(_2994)) * _2988)) / _2991, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _3043), _3032) + ((((((_3053 * 0.5) + vec2(0.5)) * (_3044 - 2.0)) + vec2(1.0)) / vec2(_3044)) * _3043)) / _2991, 0.0).xyz, vec3(_2984 - _2986));
    }
    else
    {
        vec3 _3124;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _3082 = _2967 * _2967;
                _3124 = (((ambientCube[int(_2967.x < 0.0)] * _3082.x) + (ambientCube[(_2967.y < 0.0) ? 3 : 2] * _3082.y)) + (ambientCube[(_2967.z < 0.0) ? 5 : 4] * _3082.z)).xyz;
                break;
            }
            float _3111 = _2967.y;
            float _3116 = 0.25 * _2964;
            _3124 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_3111, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _3116, 0.0199999995529651641845703125 + _3116, _3111)));
            break;
        } while(false);
        _3125 = _3124;
    }
    vec3 _3129 = mix(_3125, _2963.xyz, vec3(_2963.w));
    vec3 _3322;
    if (_855)
    {
        float _3134 = (0.60000002384185791015625 * _409) + 4.0;
        float _3136 = 0.1500000059604644775390625 + (0.0199999995529651641845703125 * _409);
        vec2 _3281;
        bool _3282;
        do
        {
            vec4 _3143 = toClip * vec4(pass_TEXCOORD0.xyz + vec3(0.0, 0.00999999977648258209228515625, 0.0), 1.0);
            vec4 _3148 = toClip * vec4(_2767, 0.0);
            float _3151;
            float _3156;
            vec2 _3276;
            bool _3277;
            vec2 _3278;
            bool _3279;
            float _3150 = _409;
            int _3153 = 1;
            float _3155 = 0.0;
            for (;;)
            {
                if (_3153 <= 14)
                {
                    float _3161 = float(_3153) * 0.071428574621677398681640625;
                    _3156 = (_3134 * _3161) * sqrt(_3161);
                    vec4 _3165 = _3143 + (_3148 * _3156);
                    _3151 = max(_3165.w, 0.00999999977648258209228515625);
                    vec2 _3176 = vec3(gl_FragCoord.xy + (((_3165.xy / vec2(_3151)) - _850) * sceneSpan.zw), _3151).xy;
                    bool _3187;
                    if (all(greaterThan(_3176, sceneEnds.xy)))
                    {
                        _3187 = all(lessThan(_3176, sceneEnds.zw));
                    }
                    else
                    {
                        _3187 = false;
                    }
                    if (!_3187)
                    {
                        _3276 = _318;
                        _3277 = _317;
                        _3278 = gl_FragCoord.xy;
                        _3279 = false;
                        break;
                    }
                    float _3206 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_3176 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                    bool _3211;
                    if (_3206 < _3151)
                    {
                        _3211 = _3206 > 0.0;
                    }
                    else
                    {
                        _3211 = false;
                    }
                    bool _3217;
                    if (_3211)
                    {
                        _3217 = _3206 > (min(_3151, _3150) - _3136);
                    }
                    else
                    {
                        _3217 = false;
                    }
                    if (_3217)
                    {
                        float _3224;
                        _3224 = _3156;
                        float _3222;
                        float _3225;
                        float _3221 = _3155;
                        int _3226 = 0;
                        for (; _3226 < 4; _3221 = _3222, _3224 = _3225, _3226++)
                        {
                            float _3232 = 0.5 * (_3221 + _3224);
                            vec4 _3234 = _3143 + (_3148 * _3232);
                            float _3236 = max(_3234.w, 0.00999999977648258209228515625);
                            float _3256 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_3234.xy / vec2(_3236)) - _850) * sceneSpan.zw), _3236).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                            bool _3261;
                            if (_3256 < _3236)
                            {
                                _3261 = _3256 > 0.0;
                            }
                            else
                            {
                                _3261 = false;
                            }
                            _3225 = _3261 ? _3232 : _3224;
                            _3222 = _3261 ? _3221 : _3232;
                        }
                        vec4 _3263 = _3143 + (_3148 * _3224);
                        float _3265 = max(_3263.w, 0.00999999977648258209228515625);
                        vec2 _3275 = vec3(gl_FragCoord.xy + (((_3263.xy / vec2(_3265)) - _850) * sceneSpan.zw), _3265).xy;
                        _3276 = _3275;
                        _3277 = true;
                        _3278 = _3275;
                        _3279 = true;
                        break;
                    }
                    _3150 = _3151;
                    _3153++;
                    _3155 = _3156;
                    continue;
                }
                else
                {
                    _3276 = _318;
                    _3277 = _317;
                    _3278 = gl_FragCoord.xy;
                    _3279 = false;
                    break;
                }
            }
            if (_3279)
            {
                _3281 = _3276;
                _3282 = _3277;
                break;
            }
            _3281 = _3278;
            _3282 = _3279;
            break;
        } while(false);
        vec3 _3321;
        if (_3282)
        {
            vec2 _3293 = min(_3281 - sceneEnds.xy, sceneEnds.zw - _3281) / abs(sceneSpan.zw);
            vec3 _3301 = textureLod(texture0, clamp(_3281, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
            _3321 = mix(_3129, mix(_3301 * vec3(0.077399380505084991455078125), pow(max((_3301 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _3301)) / vec3(max(exposure, 9.9999997473787516355514526367188e-05)), vec3(clamp(min(_3293.x, _3293.y) * 8.0, 0.0, 1.0)));
        }
        else
        {
            _3321 = _3129;
        }
        _3322 = _3321;
    }
    else
    {
        _3322 = _3129;
    }
    float _3326 = clamp(dot(_824, _1201), 0.0, 1.0);
    vec3 _3328 = normalize(_1201 + _397);
    float _3330 = clamp(dot(_824, _3328), 0.0, 1.0);
    float _3333 = _2964 * _2964;
    float _3337 = (((_3330 * _3333) - _3330) * _3330) + 1.0;
    float _3339 = _2964 / clamp(_2964, 0.0, 1.0);
    float _3345 = 1.0 - _3333;
    float _3348 = sqrt(((_846 * _846) * _3345) + _3333);
    vec3 _3369;
    _3369 = vec3(0.0);
    vec3 _3370;
    int _3372 = 0;
    for (;;)
    {
        bool _3382;
        if (_3372 < 32)
        {
            _3382 = _3372 < lightCount;
        }
        else
        {
            _3382 = false;
        }
        if (_3382)
        {
            int _3394 = int(lightColor[_3372].w);
            int _3395 = _3394 & 3;
            int _3398 = ((_3394 >> 2) & 15) - 1;
            vec3 _3711;
            do
            {
                if (_3395 == 2)
                {
                    vec3 _3520;
                    do
                    {
                        vec3 _3413 = lightPlace[_3372].xyz - pass_TEXCOORD0.xyz;
                        float _3414 = dot(_3413, lightAim[_3372].xyz);
                        float _3416 = dot(_3413, _3413);
                        bool _3422;
                        if ((-_3414) > 0.0)
                        {
                            _3422 = _3416 > (lightPlace[_3372].w * lightPlace[_3372].w);
                        }
                        else
                        {
                            _3422 = true;
                        }
                        if (_3422)
                        {
                            _3520 = vec3(0.0);
                            break;
                        }
                        vec3 _3429 = normalize(cross(lightAim[_3372].xyz, lightSide[_3372].xyz)) * lightSide[_3372].w;
                        float _3431 = _3416 / (lightPlace[_3372].w * lightPlace[_3372].w);
                        float _3434 = clamp(1.0 - (_3431 * _3431), 0.0, 1.0);
                        float _3438 = dot(_2759, lightAim[_3372].xyz);
                        float _3445;
                        if (_3438 < (-0.001000000047497451305389404296875))
                        {
                            _3445 = _3414 / _3438;
                        }
                        else
                        {
                            _3445 = sqrt(_3416);
                        }
                        vec3 _3448 = (pass_TEXCOORD0.xyz + (_2759 * _3445)) - lightPlace[_3372].xyz;
                        vec3 _3463 = ((lightPlace[_3372].xyz + (lightSide[_3372].xyz * clamp(dot(_3448, lightSide[_3372].xyz) / max(dot(lightSide[_3372].xyz, lightSide[_3372].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_3429 * clamp(dot(_3448, _3429) / max(dot(_3429, _3429), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0.xyz;
                        float _3465 = max(length(_3463), 0.001000000047497451305389404296875);
                        vec3 _3467 = vec3(_3465);
                        vec3 _3475 = _3463 / _3467;
                        float _3482 = clamp(dot(_824, _3475), 0.0, 1.0);
                        vec3 _3484 = normalize(_3475 + _397);
                        float _3486 = clamp(dot(_824, _3484), 0.0, 1.0);
                        float _3492 = (((_3486 * _3333) - _3486) * _3486) + 1.0;
                        float _3495 = _2964 / clamp(_2964 + clamp((sqrt((4.0 * length(lightSide[_3372].xyz)) * lightSide[_3372].w) * 0.25) / _3465, 0.0, 1.0), 0.0, 1.0);
                        _3520 = (((((lightColor[_3372].xyz * clamp(dot((-_3463) / _3467, lightAim[_3372].xyz), 0.0, 1.0)) / vec3(max(_3465 * _3465, 0.00999999977648258209228515625))) * _3482) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_397, _3484), 0.0, 1.0), 5.0))) * min((((_3333 / (_3492 * _3492)) * _3495) * _3495) * (0.5 / max((_3482 * _3348) + (_846 * sqrt(((_3482 * _3482) * _3345) + _3333)), 9.9999997473787516355514526367188e-05)), 64.0))) * _3434) * _3434;
                        break;
                    } while(false);
                    _3711 = _3520;
                    break;
                }
                vec3 _3521 = lightPlace[_3372].xyz - pass_TEXCOORD0.xyz;
                float _3522 = dot(_3521, _3521);
                bool _3523 = _3395 == 3;
                float _3530;
                if (_3523)
                {
                    _3530 = max(length(lightSide[_3372].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _3530 = 0.0;
                }
                float _3531 = lightPlace[_3372].w + _3530;
                if (_3522 > (_3531 * _3531))
                {
                    _3711 = vec3(0.0);
                    break;
                }
                vec3 _3582;
                float _3583;
                vec3 _3584;
                if (_3523)
                {
                    vec3 _3540 = lightSide[_3372].xyz / vec3(_3530);
                    float _3541 = dot(_3521, _3540);
                    float _3548 = max(sqrt(max(_3522 - (_3541 * _3541), 0.0)), max(lightAim[_3372].w, 0.0500000007450580596923828125));
                    vec3 _3552 = lightPlace[_3372].xyz + (_3540 * clamp(-_3541, -_3530, _3530));
                    vec3 _3553 = _3552 - pass_TEXCOORD0.xyz;
                    float _3569 = dot(lightSide[_3372].xyz, _2759);
                    _3582 = lightPlace[_3372].xyz + (lightSide[_3372].xyz * clamp(((dot(_2759, _3521) * _3569) - dot(_3521, lightSide[_3372].xyz)) / max(dot(lightSide[_3372].xyz, lightSide[_3372].xyz) - (_3569 * _3569), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _3583 = ((atan((_3530 + _3541) / _3548) + atan((_3530 - _3541) / _3548)) / ((2.0 * _3530) * _3548)) * max(dot(_3553, _3553), max(lightAim[_3372].w * lightAim[_3372].w, 0.00999999977648258209228515625));
                    _3584 = _3552;
                }
                else
                {
                    _3582 = lightPlace[_3372].xyz;
                    _3583 = 1.0;
                    _3584 = lightPlace[_3372].xyz;
                }
                vec3 _3585 = _3584 - pass_TEXCOORD0.xyz;
                float _3586 = dot(_3585, _3585);
                float _3588 = _3586 / (lightPlace[_3372].w * lightPlace[_3372].w);
                float _3591 = clamp(1.0 - (_3588 * _3588), 0.0, 1.0);
                vec3 _3598 = (lightColor[_3372].xyz * ((_3591 * _3591) / max(_3586, max(lightAim[_3372].w * lightAim[_3372].w, 0.00999999977648258209228515625)))) * _3583;
                vec3 _3601 = _3585 * inversesqrt(max(_3586, 9.9999999747524270787835121154785e-07));
                vec3 _3614;
                if (_3395 == 1)
                {
                    float _3611 = clamp((dot(-_3601, lightAim[_3372].xyz) - lightSide[_3372].x) * lightSide[_3372].y, 0.0, 1.0);
                    _3614 = _3598 * (_3611 * _3611);
                }
                else
                {
                    _3614 = _3598;
                }
                bool _3619;
                if (lightAim[_3372].w <= 0.0)
                {
                    _3619 = _3395 != 3;
                }
                else
                {
                    _3619 = false;
                }
                if (_3619)
                {
                    float _3623 = clamp(dot(_824, _3601), 0.0, 1.0);
                    vec3 _3625 = normalize(_3601 + _397);
                    float _3627 = clamp(dot(_824, _3625), 0.0, 1.0);
                    float _3633 = (((_3627 * _3333) - _3627) * _3627) + 1.0;
                    _3711 = (_3614 * _3623) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_397, _3625), 0.0, 1.0), 5.0))) * min((((_3333 / (_3633 * _3633)) * _3339) * _3339) * (0.5 / max((_3623 * _3348) + (_846 * sqrt(((_3623 * _3623) * _3345) + _3333)), 9.9999997473787516355514526367188e-05)), 64.0));
                    break;
                }
                vec3 _3656 = _3582 - pass_TEXCOORD0.xyz;
                vec3 _3659 = (_2759 * dot(_3656, _2759)) - _3656;
                vec3 _3666 = _3656 + (_3659 * clamp(lightAim[_3372].w * inversesqrt(max(dot(_3659, _3659), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _3668 = max(length(_3666), 0.001000000047497451305389404296875);
                vec3 _3670 = _3666 / vec3(_3668);
                float _3675 = clamp(dot(_824, _3670), 0.0, 1.0);
                vec3 _3677 = normalize(_3670 + _397);
                float _3679 = clamp(dot(_824, _3677), 0.0, 1.0);
                float _3685 = (((_3679 * _3333) - _3679) * _3679) + 1.0;
                float _3688 = _2964 / clamp(_2964 + clamp((lightAim[_3372].w * 0.5) / _3668, 0.0, 1.0), 0.0, 1.0);
                _3711 = (_3614 * _3675) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_397, _3677), 0.0, 1.0), 5.0))) * min((((_3333 / (_3685 * _3685)) * _3688) * _3688) * (0.5 / max((_3675 * _3348) + (_846 * sqrt(((_3675 * _3675) * _3345) + _3333)), 9.9999997473787516355514526367188e-05)), 64.0));
                break;
            } while(false);
            bool _3717;
            if (_3398 >= 0)
            {
                _3717 = any(greaterThan(_3711, vec3(0.00200000009499490261077880859375)));
            }
            else
            {
                _3717 = false;
            }
            vec3 _3899;
            if (_3717)
            {
                float _3897;
                do
                {
                    vec3 _3724 = pass_TEXCOORD0.xyz - lightPlace[_3372].xyz;
                    float _3733 = ((2.0 * lightShadowPlace[_3398].w) * length(_3724)) / (lightShadowPlace[_3398].z / lightShadowTexel);
                    vec3 _3743 = _3724 + ((_824 * _3733) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_824, -normalize(_3724)), 0.0, 1.0)))));
                    bool _3749;
                    if (_3395 != 0)
                    {
                        _3749 = _3395 == 3;
                    }
                    else
                    {
                        _3749 = true;
                    }
                    vec3 _3827;
                    vec2 _3828;
                    if (_3749)
                    {
                        int _3806;
                        vec3 _3807;
                        do
                        {
                            vec3 _3755 = abs(_3743);
                            float _3756 = _3755.x;
                            float _3757 = _3755.y;
                            bool _3763;
                            if (_3756 >= _3757)
                            {
                                _3763 = _3756 >= _3755.z;
                            }
                            else
                            {
                                _3763 = false;
                            }
                            if (_3763)
                            {
                                bool _3767 = _3743.x > 0.0;
                                float _3775;
                                if (_3767)
                                {
                                    _3775 = _3743.z;
                                }
                                else
                                {
                                    _3775 = -_3743.z;
                                }
                                _3806 = _3767 ? 0 : 1;
                                _3807 = vec3(_3775, _3743.y, _3756);
                                break;
                            }
                            float _3778 = _3755.z;
                            if (_3757 >= _3778)
                            {
                                bool _3783 = _3743.y > 0.0;
                                float _3791;
                                if (_3783)
                                {
                                    _3791 = _3743.x;
                                }
                                else
                                {
                                    _3791 = -_3743.x;
                                }
                                _3806 = _3783 ? 2 : 3;
                                _3807 = vec3(_3791, _3743.z, _3757);
                                break;
                            }
                            bool _3795 = _3743.z > 0.0;
                            float _3803;
                            if (_3795)
                            {
                                _3803 = -_3743.x;
                            }
                            else
                            {
                                _3803 = _3743.x;
                            }
                            _3806 = _3795 ? 4 : 5;
                            _3807 = vec3(_3803, _3743.y, _3778);
                            break;
                        } while(false);
                        _3827 = _3807;
                        _3828 = lightShadowPlace[_3398].xy + (vec2(float(_3806 - 3 * (_3806 / 3)), float(_3806 / 3)) * lightShadowPlace[_3398].z);
                    }
                    else
                    {
                        bvec3 _3818 = bvec3(abs(lightAim[_3372].y) > 0.9900000095367431640625);
                        vec3 _3821 = normalize(cross(lightAim[_3372].xyz, vec3(_3818.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _3818.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _3818.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _3827 = vec3(dot(_3743, _3821), dot(_3743, cross(_3821, lightAim[_3372].xyz)), dot(_3743, lightAim[_3372].xyz));
                        _3828 = lightShadowPlace[_3398].xy;
                    }
                    if (_3827.z <= 0.0500000007450580596923828125)
                    {
                        _3897 = 1.0;
                        break;
                    }
                    vec2 _3838 = ((_3827.xy / vec2(_3827.z * lightShadowPlace[_3398].w)) * 0.5) + vec2(0.5);
                    bool _3846;
                    if (!any(lessThan(_3838, vec2(0.0))))
                    {
                        _3846 = any(greaterThan(_3838, vec2(1.0)));
                    }
                    else
                    {
                        _3846 = true;
                    }
                    if (_3846)
                    {
                        _3897 = 1.0;
                        break;
                    }
                    float _3856 = (lightPlace[_3372].w / (lightPlace[_3372].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_3827.z - (_3733 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _3857 = vec2(lightShadowTexel);
                    vec2 _3858 = _3828 + _3857;
                    vec2 _3861 = (_3828 + vec2(lightShadowPlace[_3398].z)) - _3857;
                    vec2 _3863 = _3828 + (_3838 * lightShadowPlace[_3398].z);
                    float _3864 = lightShadowTexel * 1.7000000476837158203125;
                    float _3872;
                    _3872 = textureLod(lightShadowMap, vec3(clamp(_3863, _3858, _3861), _3856), 0.0) * 1.5;
                    for (int _3875 = 0; _3875 < 8; )
                    {
                        float _3881 = (float(_3875) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _3872 += textureLod(lightShadowMap, vec3(clamp(_3863 + ((vec2(cos(_3881), sin(_3881)) * (((_3875 - 2 * (_3875 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _3864), _3858, _3861), _3856), 0.0);
                        _3875++;
                        continue;
                    }
                    _3897 = _3872 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _3899 = _3711 * _3897;
            }
            else
            {
                _3899 = _3711;
            }
            _3370 = _3369 + _3899;
            _3369 = _3370;
            _3372++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _3903 = mix(((((mix(waterColor, vec3(0.36000001430511474609375, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(clamp(_2506, 0.0, 1.0) * 0.449999988079071044921875)) * (((ambientCube[2] * 1.0).xyz * 0.89999997615814208984375) + (sunColor * ((_1960 * clamp(_1201.y, 0.0, 1.0)) * 0.5)))) * (vec3(1.0) - _2742)) * _2757) + (_3322 * (0.0199999995529651641845703125 + _1197))) + ((((sunColor * _3326) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_397, _3328), 0.0, 1.0), 5.0))) * min((((_3333 / (_3337 * _3337)) * _3339) * _3339) * (0.5 / max((_3326 * _3348) + (_846 * sqrt(((_3326 * _3326) * _3345) + _3333)), 9.9999997473787516355514526367188e-05)), 64.0))) * _1960) + _3369), _2730, vec3(_2729));
    vec3 _3906 = (_2742 * _2757) * (1.0 - _2729);
    vec3 _3908 = max(vec3(1.0) - _3906, vec3(0.001000000047497451305389404296875));
    vec3 _3912 = (_3903 / _3908) * exposure;
    vec3 _3982;
    do
    {
        if (airHides.y <= 0.0)
        {
            _3982 = _3912;
            break;
        }
        float _3921 = max(length(_399), 0.001000000047497451305389404296875);
        float _3923 = dot(_399, sunDirection) / _3921;
        float _3926 = airAhead * airAhead;
        float _3932 = inversesqrt(max((1.0 + _3926) - ((2.0 * airAhead) * _3923), 9.9999997473787516355514526367188e-05));
        float _3959 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _3962 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _3963 = _3962 - _3959;
        float _3977;
        if (abs(_3963) > 0.001000000047497451305389404296875)
        {
            _3977 = (exp(-_3959) - exp(-_3962)) / _3963;
        }
        else
        {
            _3977 = exp(-_3959);
        }
        _3982 = mix(((airEven * (1.0 + (_3923 * _3923))) + (airForward * ((((1.0 - _3926) * _3932) * _3932) * _3932))) + airAround, _3912, exp((-airHides) * (_3921 * _3977)));
        break;
    } while(false);
    vec3 _4020;
    if (isUnbounded != 0)
    {
        _4020 = _3982;
    }
    else
    {
        vec3 _4019;
        do
        {
            float _3995 = max(_3982.x, max(_3982.y, _3982.z));
            if (_3995 < 0.7599999904632568359375)
            {
                _4019 = _3982;
                break;
            }
            float _4001 = 1.0 - (0.0576000027358531951904296875 / (_3995 + (-0.519999980926513671875)));
            _4019 = mix(mix(vec3(_4001), (_3982 * _4001) / vec3(_3995), vec3(1.0 / ((0.1500000059604644775390625 * (_3995 - _4001)) + 1.0))), mix(_3982, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3982, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3982)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _4020 = _4019;
    }
    bool _4025;
    vec3 _4043;
    do
    {
        _4025 = mistAhead.w <= 0.0;
        if (_4025)
        {
            _4043 = viewPos;
            break;
        }
        vec3 _4030 = pass_TEXCOORD0.xyz - mistEye;
        _4043 = mistEye + (_4030 * min(1.0 / max(dot(_4030, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _4113;
    do
    {
        if (fogThickness <= 0.0)
        {
            _4113 = _4020;
            break;
        }
        vec3 _4051 = pass_TEXCOORD0.xyz - _4043;
        float _4056 = sqrt(dot(_4051, _4051) * dot(sunDirection.xz, sunDirection.xz));
        float _4065;
        if (_4056 > 9.9999997473787516355514526367188e-05)
        {
            _4065 = clamp(dot(_4051.xz, sunDirection.xz) / _4056, 0.0, 1.0);
        }
        else
        {
            _4065 = 0.0;
        }
        float _4090 = max((_4043.y - fogFloor) * fogThinning, -4.0);
        float _4093 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _4094 = _4093 - _4090;
        float _4108;
        if (abs(_4094) > 0.001000000047497451305389404296875)
        {
            _4108 = (exp(-_4090) - exp(-_4093)) / _4094;
        }
        else
        {
            _4108 = exp(-_4090);
        }
        _4113 = mix(mix(fogColor, fogSunColor, vec3(_4065)) + (fogGlow * pow(clamp(dot(normalize(_4051), sunDirection), 0.0, 1.0), 12.0)), _4020, vec3(exp(((-fogThickness) * length(_4051)) * _4108)));
        break;
    } while(false);
    vec3 _4247;
    do
    {
        if (_4025)
        {
            _4247 = _4113;
            break;
        }
        vec3 _4120 = pass_TEXCOORD0.xyz - mistEye;
        float _4124 = dot(_4120, mistAhead.xyz);
        vec2 _4138 = vec2(0.5) + ((vec2(dot(_4120, mistAcross.xyz), dot(_4120, mistUpward.xyz)) * 0.5) / vec2(max(_4124, 9.9999997473787516355514526367188e-05)));
        float _4146 = sqrt(clamp(_4124 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _4149 = floor(_4146 + (-0.5));
        float _4150 = (_4146 - 1.0) - _4149;
        float _4151 = _4149 - 1.0;
        vec4 _4176;
        do
        {
            if (_4151 < 0.0)
            {
                _4176 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4166 = mistTile.xy * 0.5;
            _4176 = textureLod(mistMap, (vec2(_4151 - mistTile.z * trunc(_4151 / mistTile.z), floor(_4151 / mistTile.z)) + clamp(_4138, _4166, vec2(1.0) - _4166)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _4177 = 0.5 - _4150;
        float _4183 = min(_4149 + 1.0, mistUpward.w - 1.0);
        vec4 _4208;
        do
        {
            if (_4183 < 0.0)
            {
                _4208 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4198 = mistTile.xy * 0.5;
            _4208 = textureLod(mistMap, (vec2(_4183 - mistTile.z * trunc(_4183 / mistTile.z), floor(_4183 / mistTile.z)) + clamp(_4138, _4198, vec2(1.0) - _4198)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _4209 = 0.5 + _4150;
        vec4 _4237;
        do
        {
            if (_4149 < 0.0)
            {
                _4237 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4227 = mistTile.xy * 0.5;
            _4237 = textureLod(mistMap, (vec2(_4149 - mistTile.z * trunc(_4149 / mistTile.z), floor(_4149 / mistTile.z)) + clamp(_4138, _4227, vec2(1.0) - _4227)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _4242 = ((_4176 * ((0.5 * _4177) * _4177)) + (_4237 * (0.75 - (_4150 * _4150)))) + (_4208 * ((0.5 * _4209) * _4209));
        _4247 = (_4113 * _4242.w) + _4242.xyz;
        break;
    } while(false);
    vec3 _4260 = textureLod(texture0, clamp(vec2(_1186.x ? gl_FragCoord.xy.x : _1128.x, _1186.y ? gl_FragCoord.xy.y : _1128.y), sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
    finalColor = vec4(max((pow(max((_4247 * _3908) + (mix(_4260 * vec3(0.077399380505084991455078125), pow(max((_4260 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _4260)) * _3906), vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), clamp(pass_TEXCOORD0.w * 249.9999847412109375, 0.0, 1.0) * pass_TEXCOORD2.w);
}
