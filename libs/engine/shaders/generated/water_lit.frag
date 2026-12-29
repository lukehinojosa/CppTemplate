// Made from water_lit.frag.hlsl by tools/build_shaders.py; edit that file instead. 55598c346ef6e7bc
bool _313;
float _314;
vec2 _315;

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
uniform float lookPad1;
uniform vec3 lookTakes;
uniform float lookPad2;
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
    bool _407;
    if (dot(_398, _397) < 0.0)
    {
        _407 = viewPos.y < pass_TEXCOORD0.y;
    }
    else
    {
        _407 = false;
    }
    bool _414 = capWind > 0.0;
    vec2 _487;
    if (_414)
    {
        vec2 _420;
        _420 = vec2(0.0);
        vec2 _421;
        for (int _423 = 0; _423 < 8; _420 = _421, _423++)
        {
            float _434 = dot(windWaves[_423].xy, pass_TEXCOORD0.xz) + windWaves[_423].z;
            float _436 = cos(_434);
            float _444;
            if (windWaves[_423].x > 0.0)
            {
                _444 = _436;
            }
            else
            {
                _444 = -_436;
            }
            _421 = _420 + (vec2(sin(_434), _444) * windWaves[_423].w);
        }
        vec3 _453;
        _453 = windBlow.xyz;
        for (int _456 = 0; _456 < 4; )
        {
            _453 = mix(_453, windHigher[_456].xyz, vec3(clamp((pass_TEXCOORD0.y - windSpans[_456].x) * windSpans[_456].y, 0.0, 1.0)));
            _456++;
            continue;
        }
        vec2 _474 = clamp(_420, vec2(-1.0), vec2(1.0)) * _453.z;
        _487 = (_453.xy * (1.0 + _474.x)) + (vec2(-_453.y, _453.x) * (_474.y * 0.3499999940395355224609375));
    }
    else
    {
        _487 = vec2(0.0);
    }
    float _499;
    if (_414)
    {
        _499 = sqrt((0.000600000028498470783233642578125 + (0.00511999987065792083740234375 * length(_487))) * 47.438327789306640625) * capWind;
    }
    else
    {
        _499 = 1.0;
    }
    float _509 = ((ripplesSteep * _499) * clamp((pass_TEXCOORD0.w - 0.004999999888241291046142578125) * 16.666667938232421875, 0.0, 1.0)) * (1.0 + clamp(length(((pass_TEXCOORD2.yz * 2.0) - vec2(1.0)) * 4.0) * 0.5, 0.0, 1.0));
    float _516 = abs((fract(waterTurn) * 2.0) - 1.0);
    vec2 _518 = pass_TEXCOORD0.xz - pass_TEXCOORD3.xy;
    float _519 = floor(waterTurn);
    vec2 _521 = _518 + (vec2(0.730000019073486328125, 1.309999942779541015625) * _519);
    vec2 _523 = pass_TEXCOORD0.xz - pass_TEXCOORD3.zw;
    float _525 = floor(waterTurn + 0.5);
    vec2 _528 = (_523 + (vec2(0.730000019073486328125, 1.309999942779541015625) * _525)) + vec2(1.10000002384185791015625, 0.4000000059604644775390625);
    float _529 = _521.x;
    float _531 = _521.y;
    vec4 _542 = texture(texture2, _521 * vec2(0.4000000059604644775390625));
    vec4 _548 = texture(texture2, (vec2((_529 * 0.790000021457672119140625) - (_531 * 0.612999975681304931640625), (_529 * 0.612999975681304931640625) + (_531 * 0.790000021457672119140625)) * vec2(0.108108110725879669189453125)) + vec2(0.37000000476837158203125));
    float _549 = _548.x;
    float _551 = _548.y;
    vec4 _571 = texture(texture2, ((vec2((_529 * 0.36000001430511474609375) + (_531 * 0.933000028133392333984375), (_531 * 0.36000001430511474609375) - (_529 * 0.933000028133392333984375)) * 3.099999904632568359375) * vec2(0.4000000059604644775390625)) + vec2(0.61000001430511474609375));
    float _572 = _571.x;
    float _574 = _571.y;
    float _598 = 1.0 - _516;
    vec2 _599 = dFdx(pass_TEXCOORD0.xz);
    vec2 _600 = dFdy(pass_TEXCOORD0.xz);
    float _601 = _599.x;
    float _602 = _600.y;
    float _604 = _599.y;
    float _605 = _600.x;
    float _607 = (_601 * _602) - (_604 * _605);
    vec2 _616 = vec2((abs(_607) > 9.9999999600419720025001879548654e-13) ? _607 : 9.9999999600419720025001879548654e-13);
    vec2 _617 = ((dFdx(_521) * _602) - (dFdy(_521) * _604)) / _616;
    vec2 _623 = ((dFdy(_521) * _601) - (dFdx(_521) * _605)) / _616;
    float _643 = _528.x;
    float _645 = _528.y;
    vec4 _656 = texture(texture2, _528 * vec2(0.4000000059604644775390625));
    vec4 _662 = texture(texture2, (vec2((_643 * 0.790000021457672119140625) - (_645 * 0.612999975681304931640625), (_643 * 0.612999975681304931640625) + (_645 * 0.790000021457672119140625)) * vec2(0.108108110725879669189453125)) + vec2(0.37000000476837158203125));
    float _663 = _662.x;
    float _665 = _662.y;
    vec4 _685 = texture(texture2, ((vec2((_643 * 0.36000001430511474609375) + (_645 * 0.933000028133392333984375), (_645 * 0.36000001430511474609375) - (_643 * 0.933000028133392333984375)) * 3.099999904632568359375) * vec2(0.4000000059604644775390625)) + vec2(0.61000001430511474609375));
    float _686 = _685.x;
    float _688 = _685.y;
    vec2 _712 = dFdx(pass_TEXCOORD0.xz);
    vec2 _713 = dFdy(pass_TEXCOORD0.xz);
    float _714 = _712.x;
    float _715 = _713.y;
    float _717 = _712.y;
    float _718 = _713.x;
    float _720 = (_714 * _715) - (_717 * _718);
    vec2 _729 = vec2((abs(_720) > 9.9999999600419720025001879548654e-13) ? _720 : 9.9999999600419720025001879548654e-13);
    vec2 _730 = ((dFdx(_528) * _715) - (dFdy(_528) * _717)) / _729;
    vec2 _736 = ((dFdy(_528) * _714) - (dFdx(_528) * _718)) / _729;
    vec4 _756 = (vec4((_542.xy + (vec2((_549 * 0.790000021457672119140625) + (_551 * 0.612999975681304931640625), (_551 * 0.790000021457672119140625) - (_549 * 0.612999975681304931640625)) * 0.800000011920928955078125)) + (vec2((_572 * 0.36000001430511474609375) - (_574 * 0.933000028133392333984375), (_574 * 0.36000001430511474609375) + (_572 * 0.933000028133392333984375)) * 0.60000002384185791015625), (_542.zw + (_548.zw * 0.63999998569488525390625)) + (_571.zw * 0.36000001430511474609375)) * (_598 * (0.20000000298023223876953125 + (0.800000011920928955078125 * smoothstep(0.25, 0.75, (2.0 * abs((_617.x * _623.y) - (_617.y * _623.x))) / max(dot(_617, _617) + dot(_623, _623), 9.9999999747524270787835121154785e-07)))))) + (vec4((_656.xy + (vec2((_663 * 0.790000021457672119140625) + (_665 * 0.612999975681304931640625), (_665 * 0.790000021457672119140625) - (_663 * 0.612999975681304931640625)) * 0.800000011920928955078125)) + (vec2((_686 * 0.36000001430511474609375) - (_688 * 0.933000028133392333984375), (_688 * 0.36000001430511474609375) + (_686 * 0.933000028133392333984375)) * 0.60000002384185791015625), (_656.zw + (_662.zw * 0.63999998569488525390625)) + (_685.zw * 0.36000001430511474609375)) * (_516 * (0.20000000298023223876953125 + (0.800000011920928955078125 * smoothstep(0.25, 0.75, (2.0 * abs((_730.x * _736.y) - (_730.y * _736.x))) / max(dot(_730, _730) + dot(_736, _736), 9.9999999747524270787835121154785e-07))))));
    vec2 _763 = _756.xy;
    vec2 _765 = ((-_398.xz) / vec2(max(_398.y, 0.100000001490116119384765625))) + (_763 * _509);
    vec2 _771 = max(_756.zw - (_763 * _763), vec2(0.0)) * (_509 * _509);
    vec3 _777 = normalize(vec3(-_765.x, 1.0, -_765.y));
    vec3 _782;
    if (_407)
    {
        _782 = -_777;
    }
    else
    {
        _782 = _777;
    }
    vec3 _788 = normalize(_782 + (_397 * max(0.02999999932944774627685546875 - dot(_782, _397), 0.0)));
    float _793 = sqrt((6.2499998421117197722196578979492e-06 + _771.x) + _771.y);
    float _794 = sqrt(_793);
    vec3 _795 = dFdx(_788);
    vec3 _796 = dFdy(_788);
    float _801 = _794 * _794;
    float _808 = clamp(sqrt(sqrt(clamp((_801 * _801) + min(0.25 * (dot(_795, _795) + dot(_796, _796)), 0.180000007152557373046875), 0.0, 1.0))), 0.0500000007450580596923828125, 0.3499999940395355224609375);
    float _810 = max(dot(_788, _397), 0.001000000047497451305389404296875);
    vec4 _814 = vec4(pass_TEXCOORD0.xyz, 1.0);
    vec4 _817 = toClip * _814;
    float _820 = _817.w;
    vec2 _822 = _817.xy / vec2(_820);
    bvec3 _823 = bvec3(_407);
    vec3 _824 = vec3(_823.x ? vec3(0.0, -1.0, 0.0).x : vec3(0.0, 1.0, 0.0).x, _823.y ? vec3(0.0, -1.0, 0.0).y : vec3(0.0, 1.0, 0.0).y, _823.z ? vec3(0.0, -1.0, 0.0).z : vec3(0.0, 1.0, 0.0).z);
    vec3 _825 = -_397;
    vec3 _827 = refract(_825, _788, _407 ? 1.3329999446868896484375 : 0.750187575817108154296875);
    bool _832;
    if (_407)
    {
        _832 = dot(_827, _827) < 0.5;
    }
    else
    {
        _832 = false;
    }
    bool _835 = distanceScale.x != 0.0;
    bool _839;
    if (_835)
    {
        _839 = !_407;
    }
    else
    {
        _839 = false;
    }
    float _871;
    if (_839)
    {
        float _859 = ((distanceScale.x / max(distanceScale.y - textureLod(texture1, (gl_FragCoord.xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07)) / _820) - 1.0;
        float _870;
        if (_859 > (-0.0500000007450580596923828125))
        {
            _870 = min(pass_TEXCOORD0.w, ((max(_859, 0.0) * _395) * _397.y) + 0.0199999995529651641845703125);
        }
        else
        {
            _870 = pass_TEXCOORD0.w;
        }
        _871 = _870;
    }
    else
    {
        _871 = pass_TEXCOORD0.w;
    }
    float _879;
    if (_407)
    {
        _879 = 0.0;
    }
    else
    {
        _879 = _871 / max(-_827.y, 0.20000000298023223876953125);
    }
    vec2 _928;
    if (_407)
    {
        vec4 _889 = toClip * vec4(pass_TEXCOORD0.xyz + (_827 * 3.0), 1.0);
        float _891 = max(_889.w, 0.00999999977648258209228515625);
        _928 = vec3(gl_FragCoord.xy + (((_889.xy / vec2(_891)) - _822) * sceneSpan.zw), _891).xy;
    }
    else
    {
        vec4 _912 = toClip * vec4(pass_TEXCOORD0.xyz + (_827 * min(_879, 30.0)), 1.0);
        float _914 = max(_912.w, 0.00999999977648258209228515625);
        _928 = vec3(gl_FragCoord.xy + (((_912.xy / vec2(_914)) - _822) * sceneSpan.zw), _914).xy;
    }
    bool _932;
    if (_835)
    {
        _932 = !_407;
    }
    else
    {
        _932 = false;
    }
    float _1098;
    vec2 _1099;
    if (_932)
    {
        float _937 = min((_879 * 1.60000002384185791015625) + 0.100000001490116119384765625, 30.0);
        vec2 _1092;
        float _1093;
        bool _1094;
        do
        {
            float _942;
            float _947;
            vec2 _1085;
            float _1086;
            bool _1087;
            vec2 _1088;
            float _1089;
            bool _1090;
            float _941 = _820;
            int _944 = 1;
            float _946 = 0.0;
            for (;;)
            {
                if (_944 <= 8)
                {
                    float _952 = float(_944) * 0.125;
                    _947 = (_937 * _952) * sqrt(_952);
                    vec4 _961 = toClip * vec4(pass_TEXCOORD0.xyz + (_827 * _947), 1.0);
                    _942 = max(_961.w, 0.00999999977648258209228515625);
                    vec2 _975 = vec3(gl_FragCoord.xy + (((_961.xy / vec2(_942)) - _822) * sceneSpan.zw), _942).xy;
                    bool _986;
                    if (all(greaterThan(_975, sceneEnds.xy)))
                    {
                        _986 = all(lessThan(_975, sceneEnds.zw));
                    }
                    else
                    {
                        _986 = false;
                    }
                    if (!_986)
                    {
                        _1085 = _315;
                        _1086 = _314;
                        _1087 = _313;
                        _1088 = gl_FragCoord.xy;
                        _1089 = _937;
                        _1090 = false;
                        break;
                    }
                    float _1005 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_975 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                    bool _1010;
                    if (_1005 < _942)
                    {
                        _1010 = _1005 > _820;
                    }
                    else
                    {
                        _1010 = false;
                    }
                    bool _1016;
                    if (_1010)
                    {
                        _1016 = _1005 > (min(_942, _941) - 1000000.0);
                    }
                    else
                    {
                        _1016 = false;
                    }
                    if (_1016)
                    {
                        float _1023;
                        _1023 = _947;
                        float _1021;
                        float _1024;
                        float _1020 = _946;
                        int _1025 = 0;
                        for (; _1025 < 4; _1020 = _1021, _1023 = _1024, _1025++)
                        {
                            float _1031 = 0.5 * (_1020 + _1023);
                            vec4 _1038 = toClip * vec4(pass_TEXCOORD0.xyz + (_827 * _1031), 1.0);
                            float _1040 = max(_1038.w, 0.00999999977648258209228515625);
                            float _1060 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_1038.xy / vec2(_1040)) - _822) * sceneSpan.zw), _1040).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                            bool _1065;
                            if (_1060 < _1040)
                            {
                                _1065 = _1060 > _820;
                            }
                            else
                            {
                                _1065 = false;
                            }
                            _1024 = _1065 ? _1031 : _1023;
                            _1021 = _1065 ? _1020 : _1031;
                        }
                        vec4 _1072 = toClip * vec4(pass_TEXCOORD0.xyz + (_827 * _1023), 1.0);
                        float _1074 = max(_1072.w, 0.00999999977648258209228515625);
                        vec2 _1084 = vec3(gl_FragCoord.xy + (((_1072.xy / vec2(_1074)) - _822) * sceneSpan.zw), _1074).xy;
                        _1085 = _1084;
                        _1086 = _1023;
                        _1087 = true;
                        _1088 = _1084;
                        _1089 = _1023;
                        _1090 = true;
                        break;
                    }
                    _941 = _942;
                    _944++;
                    _946 = _947;
                    continue;
                }
                else
                {
                    _1085 = _315;
                    _1086 = _314;
                    _1087 = _313;
                    _1088 = gl_FragCoord.xy;
                    _1089 = _937;
                    _1090 = false;
                    break;
                }
            }
            if (_1090)
            {
                _1092 = _1085;
                _1093 = _1086;
                _1094 = _1087;
                break;
            }
            _1092 = _1088;
            _1093 = _1089;
            _1094 = _1090;
            break;
        } while(false);
        bvec2 _1096 = bvec2(_1094);
        _1098 = _1094 ? _1093 : _879;
        _1099 = vec2(_1096.x ? _1092.x : _928.x, _1096.y ? _1092.y : _928.y);
    }
    else
    {
        _1098 = _879;
        _1099 = _928;
    }
    vec2 _1100 = _1099 - gl_FragCoord.xy;
    float _1114;
    if (_1100.x < 0.0)
    {
        _1114 = gl_FragCoord.x - sceneEnds.x;
    }
    else
    {
        _1114 = sceneEnds.z - gl_FragCoord.x;
    }
    float _1128;
    if (_1100.y < 0.0)
    {
        _1128 = gl_FragCoord.y - sceneEnds.y;
    }
    else
    {
        _1128 = sceneEnds.w - gl_FragCoord.y;
    }
    vec2 _1136 = gl_FragCoord.xy + (_1100 * clamp(vec2(_1114, _1128) / max(abs(_1100) * 3.0, vec2(0.001000000047497451305389404296875)), vec2(0.0), vec2(1.0)));
    bool _1193;
    if (_835)
    {
        _1193 = min(min(distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1136 + vec2(-1.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07), distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1136 + vec2(1.0, -1.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07)), min(distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1136 + vec2(-1.0, 1.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07), distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1136 + vec2(1.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07))) < _820;
    }
    else
    {
        _1193 = false;
    }
    bvec2 _1194 = bvec2(_1193);
    float _1210;
    if (_832)
    {
        _1210 = 1.0;
    }
    else
    {
        _1210 = 0.0199999995529651641845703125 + (0.980000019073486328125 * (pow(1.0 - _810, 5.0 * exp((-1.89999997615814208984375) * _793)) / (1.0 + ((13.5 * _793) * _794))));
    }
    vec3 _1213 = normalize(sunDirection);
    float _1973;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec4 _1223 = lightViewProj * _814;
        float _1882;
        do
        {
            vec3 _1231 = ((_1223.xyz / vec3(_1223.w)) * 0.5) + vec3(0.5);
            vec3 _1232 = dFdx(_1231);
            vec3 _1233 = dFdy(_1231);
            if (shadowsEnabled == 0)
            {
                _1882 = 0.0;
                break;
            }
            float _1239 = dot(_824, _1213);
            if (_1239 <= 0.0)
            {
                _1882 = 1.0;
                break;
            }
            float _1243 = _1231.z;
            if (_1243 > 1.0)
            {
                _1882 = 0.0;
                break;
            }
            float _1250 = 1.0 - (32.0 * shadowTexel);
            vec2 _1254 = _1231.xy - vec2(0.5);
            vec2 _1259 = abs((_1254 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1263 = max(_1259.x, _1259.y) * 2.0;
            bool _1270;
            if (_1263 >= _1250)
            {
                _1270 = shadowCount > 1;
            }
            else
            {
                _1270 = false;
            }
            float _1284;
            if (_1270)
            {
                vec2 _1279 = abs((_1254 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1284 = max(_1279.x, _1279.y) * 2.0;
            }
            else
            {
                _1284 = _1263;
            }
            bool _1292;
            if (_1284 >= _1250)
            {
                _1292 = shadowCount > 2;
            }
            else
            {
                _1292 = false;
            }
            float _1306;
            if (_1292)
            {
                vec2 _1301 = abs((_1254 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1306 = max(_1301.x, _1301.y) * 2.0;
            }
            else
            {
                _1306 = _1284;
            }
            bool _1314;
            if (_1306 >= _1250)
            {
                _1314 = shadowCount > 3;
            }
            else
            {
                _1314 = false;
            }
            float _1328;
            if (_1314)
            {
                vec2 _1323 = abs((_1254 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1328 = max(_1323.x, _1323.y) * 2.0;
            }
            else
            {
                _1328 = _1306;
            }
            int _1329 = _1314 ? 3 : (_1292 ? 2 : int(_1270));
            if (_1328 >= _1250)
            {
                _1882 = 0.0;
                break;
            }
            float _1338 = _1232.x;
            float _1339 = _1233.y;
            float _1341 = _1232.y;
            float _1342 = _1233.x;
            float _1345 = _1232.z;
            float _1347 = _1233.z;
            float _1363 = min(max(sqrt(1.0 - min(_1239 * _1239, 1.0)) / _1239, ((length(vec2((_1345 * _1339) - (_1341 * _1347), (_1338 * _1347) - (_1345 * _1342))) / max(abs((_1338 * _1339) - (_1341 * _1342)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1367 = bvec3(abs(_1213.y) > 0.9900000095367431640625);
            vec3 _1370 = normalize(cross(vec3(_1367.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1367.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1367.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _1213));
            vec2 _1378 = (vec2(dot(_824, _1370), dot(_824, cross(_1213, _1370))) * 1.5) * clamp(_1363 * 0.25, 0.0, 1.0);
            float _1735;
            if (softShadows != 0)
            {
                float _1606;
                do
                {
                    vec2 _1401 = vec2(float(_1329 - 2 * (_1329 / 2)), float(_1329 / 2));
                    float _1409 = _1243 - ((shadowTexelDepth / shadowAreas[_1329].x) * (1.0 + (2.5 * _1363)));
                    vec3 _1412 = vec3(vec3(((_1254 * shadowAreas[_1329].x) + vec2(0.5)) + shadowAreas[_1329].yz, _1243).xy + (_1378 * shadowTexel), _1409);
                    float _1415 = tan(sunSize);
                    float _1422 = max(min(9.5 / max(_1415 * shadowAreas[_1329].x, 9.9999999747524270787835121154785e-07), _1409 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _1425 = ((_1422 * _1415) * shadowAreas[_1329].x) * shadowTexel;
                    float _1429 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _1433 = (((_1363 * _1425) / shadowTexel) * shadowTexelDepth) / shadowAreas[_1329].x;
                    vec2 _1437 = _1401 + _1412.xy;
                    float _1445;
                    _1445 = 1.0 - textureLod(shadowMap, vec3(_1437 * shadowSpace, _1409), 0.0);
                    for (int _1448 = 0; _1448 < 8; )
                    {
                        float _1452 = float(_1448);
                        float _1455 = (_1452 * 2.3999631404876708984375) + (_1429 * 6.283185482025146484375);
                        vec2 _1462 = vec2(cos(_1455), sin(_1455)) * sqrt((_1452 + 0.5) * 0.125);
                        float _1466 = (-_1433) * length(_1462);
                        _1445 += (1.0 - textureLod(shadowMap, vec3((_1437 + vec3(_1462 * _1425, _1466).xy) * shadowSpace, _1409 + min(_1466, 0.0)), 0.0));
                        _1448++;
                        continue;
                    }
                    bool _1484;
                    if (_1445 >= 0.00999999977648258209228515625)
                    {
                        _1484 = _1445 > 8.9899997711181640625;
                    }
                    else
                    {
                        _1484 = true;
                    }
                    if (_1484)
                    {
                        _1606 = float(_1445 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _1489 = _1232.xy;
                    vec2 _1492 = _1233.xy;
                    vec2 _1495 = abs(_1489 * shadowAreas[_1329].x) + abs(_1492 * shadowAreas[_1329].x);
                    float _1502 = min(1.0, (10.0 * shadowTexel) / max(max(_1495.x, _1495.y), 1.0000000116860974230803549289703e-07));
                    float _1504;
                    _1504 = 0.0;
                    float _1505;
                    for (int _1507 = 0; _1507 < 8; _1504 = _1505, _1507++)
                    {
                        float _1513 = float(_1507);
                        float _1514 = _1513 * 2.3999631404876708984375;
                        float _1516 = _1514 + ((1.0 - _1429) * 6.283185482025146484375);
                        float _1522 = sqrt((_1513 + 0.5) * 0.125);
                        vec2 _1525 = ((vec2(cos(_1516), sin(_1516)) * _1522) * 0.5) * _1502;
                        float _1526 = _1525.x;
                        float _1529 = _1525.y;
                        vec2 _1532 = ((_1489 * _1526) * shadowAreas[_1329].x) + ((_1492 * _1529) * shadowAreas[_1329].x);
                        vec3 _1540 = _1412 + vec3(_1532, min((_1526 * _1345) + (_1529 * _1347), 0.0));
                        float _1542 = _1514 + (_1429 * 6.283185482025146484375);
                        vec2 _1549 = (((vec2(cos(_1542), sin(_1542)) * _1522) * _1415) * shadowAreas[_1329].x) * shadowTexel;
                        float _1554;
                        float _1556;
                        _1554 = 1.0;
                        _1556 = 1.0;
                        float _1551 = 0.0;
                        int _1558 = 0;
                        for (; _1558 < (4 + min(softShadows, 0)); )
                        {
                            float _1568 = ((float(_1558) + 0.5) + (0.5 * _1429)) * 0.25;
                            float _1571 = ((_1422 - 1.0) * _1568) * _1568;
                            float _1552 = 1.0 + _1571;
                            vec2 _1572 = _1549 * _1552;
                            float _1574 = ((-1.0) - _1571) * shadowTexelDepth;
                            float _1575 = _1572.x;
                            vec2 _1581 = _1401 + _1540.xy;
                            float _1585 = _1540.z;
                            float _1555 = textureLod(shadowMap, vec3((_1581 + vec3(_1575, _1572.y, _1574).xy) * shadowSpace, _1585 + min(_1574, 0.0)), 0.0);
                            float _1589 = -_1551;
                            float _1590 = _1589 * shadowTexelDepth;
                            _1551 = _1552;
                            _1554 = _1555;
                            _1556 *= (1.0 - clamp(_1555 - textureLod(shadowMap, vec3((_1581 + vec3(_1575, _1572.y, _1590).xy) * shadowSpace, _1585 + min(_1590, 0.0)), 0.0), 0.0, 1.0));
                            _1558++;
                            continue;
                        }
                        _1505 = _1504 + (_1556 * _1554);
                    }
                    _1606 = _1504 * 0.125;
                    break;
                } while(false);
                _1735 = _1606;
            }
            else
            {
                vec3 _1621 = vec3(_1232.xy * shadowAreas[_1329].x, _1345);
                vec3 _1626 = vec3(_1233.xy * shadowAreas[_1329].x, _1347);
                float _1636 = shadowTexel * 0.75;
                float _1640 = _1243 - ((shadowTexelDepth / shadowAreas[_1329].x) * (1.0 + (2.5 * _1363)));
                vec2 _1648 = abs(_1621.xy) + abs(_1626.xy);
                float _1652 = max(max(_1648.x, _1648.y), 1.0000000116860974230803549289703e-07);
                float _1655 = min(1.0, (10.0 * shadowTexel) / _1652);
                float _1656 = 0.560000002384185791015625 * _1655;
                vec3 _1657 = _1621 * _1656;
                float _1658 = 0.189999997615814208984375 * _1655;
                vec3 _1659 = _1621 * _1658;
                vec3 _1660 = _1626 * _1656;
                vec3 _1661 = _1626 * _1658;
                float _1663 = shadowTexel * (-0.75);
                vec3 _1665 = (_1659 + _1660) + vec3(_1663, _1663, 0.0);
                vec2 _1669 = vec2(float(_1329 - 2 * (_1329 / 2)), float(_1329 / 2)) + vec3(vec3(((_1254 * shadowAreas[_1329].x) + vec2(0.5)) + shadowAreas[_1329].yz, _1243).xy + (_1378 * shadowTexel), _1640).xy;
                vec3 _1682 = (_1657 - _1661) + vec3(_1636, _1663, 0.0);
                vec3 _1696 = (_1661 - _1657) + vec3(_1663, _1636, 0.0);
                vec3 _1710 = (vec3(_1636, _1636, 0.0) - _1659) - _1660;
                float _1723 = 2.5 * shadowTexel;
                _1735 = clamp(((((((textureLod(shadowMap, vec3((_1669 + _1665.xy) * shadowSpace, _1640 + min(_1665.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1669 + _1682.xy) * shadowSpace, _1640 + min(_1682.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1669 + _1696.xy) * shadowSpace, _1640 + min(_1696.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1669 + _1710.xy) * shadowSpace, _1640 + min(_1710.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1723 / clamp(1.5 * _1652, shadowTexel * 0.3125, _1723), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _1739 = clamp(((_1328 - _1250) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _1880;
            if (_1739 > 0.0)
            {
                int _1743 = _1329 + 1;
                float _1878;
                if (_1743 < shadowCount)
                {
                    vec3 _1764 = vec3(_1232.xy * shadowAreas[_1743].x, _1345);
                    vec3 _1769 = vec3(_1233.xy * shadowAreas[_1743].x, _1347);
                    float _1779 = shadowTexel * 0.75;
                    float _1783 = _1243 - ((shadowTexelDepth / shadowAreas[_1743].x) * (1.0 + (2.5 * _1363)));
                    vec2 _1791 = abs(_1764.xy) + abs(_1769.xy);
                    float _1795 = max(max(_1791.x, _1791.y), 1.0000000116860974230803549289703e-07);
                    float _1798 = min(1.0, (10.0 * shadowTexel) / _1795);
                    float _1799 = 0.560000002384185791015625 * _1798;
                    vec3 _1800 = _1764 * _1799;
                    float _1801 = 0.189999997615814208984375 * _1798;
                    vec3 _1802 = _1764 * _1801;
                    vec3 _1803 = _1769 * _1799;
                    vec3 _1804 = _1769 * _1801;
                    float _1806 = shadowTexel * (-0.75);
                    vec3 _1808 = (_1802 + _1803) + vec3(_1806, _1806, 0.0);
                    vec2 _1812 = vec2(float(_1743 - 2 * (_1743 / 2)), float(_1743 / 2)) + vec3(vec3(((_1254 * shadowAreas[_1743].x) + vec2(0.5)) + shadowAreas[_1743].yz, _1243).xy + (_1378 * shadowTexel), _1783).xy;
                    vec3 _1825 = (_1800 - _1804) + vec3(_1779, _1806, 0.0);
                    vec3 _1839 = (_1804 - _1800) + vec3(_1806, _1779, 0.0);
                    vec3 _1853 = (vec3(_1779, _1779, 0.0) - _1802) - _1803;
                    float _1866 = 2.5 * shadowTexel;
                    _1878 = clamp(((((((textureLod(shadowMap, vec3((_1812 + _1808.xy) * shadowSpace, _1783 + min(_1808.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1812 + _1825.xy) * shadowSpace, _1783 + min(_1825.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1812 + _1839.xy) * shadowSpace, _1783 + min(_1839.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1812 + _1853.xy) * shadowSpace, _1783 + min(_1853.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1866 / clamp(1.5 * _1795, shadowTexel * 0.3125, _1866), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _1878 = 1.0;
                }
                _1880 = mix(_1735, _1878, _1739);
            }
            else
            {
                _1880 = _1735;
            }
            _1882 = 1.0 - _1880;
            break;
        } while(false);
        float _1883 = 1.0 - _1882;
        bool _1890;
        if (softShadows != 0)
        {
            _1890 = _820 > 0.0;
        }
        else
        {
            _1890 = false;
        }
        float _1928;
        if (_1890)
        {
            float _1904 = (0.02999999932944774627685546875 * _820) + 0.0199999995529651641845703125;
            bool _1907 = abs(dFdx(_820)) < _1904;
            float _1912 = float(abs(dFdy(_820)) < _1904);
            float _1923 = 2.0;
            float _1924 = 1.0;
            _1928 = ((_1883 + (float(_1907) * (_1883 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_1883))))) + (_1912 * (_1883 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_1883))))) / ((_1907 ? 2.0 : 1.0) + _1912);
        }
        else
        {
            _1928 = _1883;
        }
        float _1971;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1971 = 1.0;
                break;
            }
            vec2 _1948 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1950 = abs(_1948 - vec2(0.5));
            _1971 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1948, 0.0).x, clamp((0.5 - max(_1950.x, _1950.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1973 = _1928 * _1971;
    }
    else
    {
        _1973 = 0.0;
    }
    vec2 _1976 = dFdx(pass_TEXCOORD0.xz);
    vec2 _1977 = dFdy(pass_TEXCOORD0.xz);
    float _1979 = max(length(_487), 0.00999999977648258209228515625);
    float _1987 = (min(3.8399998629756737500429153442383e-06 * pow(_1979, 3.4100000858306884765625), 0.2199999988079071044921875) * capMoves.w) * smoothstep(0.300000011920928955078125, 1.5, pass_TEXCOORD0.w);
    vec2 _1989 = _487 / vec2(_1979);
    vec2 _1993 = pass_TEXCOORD0.xz - capMoves.xy;
    float _1995 = clamp(_1987 * 14.28571414947509765625, 0.0, 1.0);
    float _2002 = clamp((sqrt(length(_1976) * length(_1977)) * 1.60000002384185791015625) - 0.4000000059604644775390625, 0.0, 1.0);
    bool _2006;
    if (_414)
    {
        _2006 = _1987 >= 0.0003000000142492353916168212890625;
    }
    else
    {
        _2006 = false;
    }
    bool _2010;
    if (_2006)
    {
        _2010 = _2002 < 1.0;
    }
    else
    {
        _2010 = false;
    }
    float _2498;
    if (_2010)
    {
        vec4 _2017 = textureGrad(texture3, _1993 * 0.12999999523162841796875, _1976 * 0.12999999523162841796875, _1977 * 0.12999999523162841796875);
        vec4 _2026 = textureGrad(texture3, (_1993.yx * 0.4099999964237213134765625) + vec2(0.300000011920928955078125), _1976.yx * 0.4099999964237213134765625, _1977.yx * 0.4099999964237213134765625);
        float _2027 = _2017.x;
        float _2028 = _2026.x;
        vec2 _2035 = ((vec2(_2027, _2028) - vec2(0.4199999868869781494140625)) * 0.60000002384185791015625) + ((vec2(_2028, _2027) - vec2(0.4199999868869781494140625)) * vec2(0.300000011920928955078125, -0.300000011920928955078125));
        float _2036 = _1993.x;
        float _2038 = _1993.y;
        float _2045 = _1989.x;
        float _2047 = _1989.y;
        float _2049 = (_2045 * 0.800000011920928955078125) - (_2047 * 0.60000002384185791015625);
        float _2052 = (_2045 * 0.60000002384185791015625) + (_2047 * 0.800000011920928955078125);
        vec2 _2055 = (_1993 + _2035) * vec2(0.25);
        vec2 _2056 = floor(_2055);
        vec2 _2060 = _2056 - (floor(_2056 * vec2(0.00390625)) * 256.0);
        float _2064 = _2060.x;
        vec3 _2068 = fract(vec3(_2064, _2060.y, 1.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2073 = _2068 + vec3(dot(_2068, _2068.yxz + vec3(33.3300018310546875)));
        float _2081 = (capMoves.z * 0.25) + fract((_2073.xxy + _2073.yxx) * _2073.zyx).x;
        float _2082 = fract(_2081);
        float _2083 = floor(_2081);
        vec3 _2088 = fract(vec3(_2064, _2060.y, 8.0 + (_2083 - 256.0 * trunc(_2083 / 256.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2093 = _2088 + vec3(dot(_2088, _2088.yxz + vec3(33.3300018310546875)));
        vec3 _2099 = fract((_2093.xxy + _2093.yxx) * _2093.zyx);
        vec3 _2103 = fract(((_2099 * 91.0) + vec3(1.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2108 = _2103 + vec3(dot(_2103, _2103.yxz + vec3(33.3300018310546875)));
        vec3 _2114 = fract((_2108.xxy + _2108.yxx) * _2108.zyx);
        float _2118 = (0.300000011920928955078125 * _1995) + 0.0199999995529651641845703125;
        float _2125 = mix(0.449999988079071044921875, 1.0, _2114.x);
        float _2127 = _2114.y - 0.5;
        vec2 _2129 = vec2(-_2047, _2045);
        vec2 _2132 = normalize(_1989 + (_2129 * _2127));
        vec2 _2139 = (((_2055 - _2056) - vec2(0.5)) - ((_2099.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 4.0;
        float _2146 = dot(_2139, vec2(-_2132.y, _2132.x)) / (1.2799999713897705078125 * _2125);
        float _2151 = (1.440000057220458984375 * _2125) * (1.0 - exp(_2082 * (-6.0)));
        float _2161 = dot(_2139, _2132) + ((4.0 * _2125) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2146) * _2127)) + ((0.0500000007450580596923828125 * _2146) * _2146)));
        vec2 _2190 = (vec2((_2036 * 0.800000011920928955078125) - (_2038 * 0.60000002384185791015625), (_2036 * 0.60000002384185791015625) + (_2038 * 0.800000011920928955078125)) + (_2035 * 0.800000011920928955078125)) * vec2(0.3125);
        vec2 _2191 = floor(_2190);
        vec2 _2195 = _2191 - (floor(_2191 * vec2(0.00312500004656612873077392578125)) * 320.0);
        float _2197 = _2195.x;
        vec3 _2201 = fract(vec3(_2197, _2195.y, 2.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2206 = _2201 + vec3(dot(_2201, _2201.yxz + vec3(33.3300018310546875)));
        float _2214 = (capMoves.z * 0.3125) + fract((_2206.xxy + _2206.yxx) * _2206.zyx).x;
        float _2215 = fract(_2214);
        float _2216 = floor(_2214);
        vec3 _2221 = fract(vec3(_2197, _2195.y, 9.0 + (_2216 - 320.0 * trunc(_2216 / 320.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2226 = _2221 + vec3(dot(_2221, _2221.yxz + vec3(33.3300018310546875)));
        vec3 _2232 = fract((_2226.xxy + _2226.yxx) * _2226.zyx);
        vec3 _2236 = fract(((_2232 * 91.0) + vec3(2.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2241 = _2236 + vec3(dot(_2236, _2236.yxz + vec3(33.3300018310546875)));
        vec3 _2247 = fract((_2241.xxy + _2241.yxx) * _2241.zyx);
        float _2256 = mix(0.449999988079071044921875, 1.0, _2247.x);
        float _2258 = _2247.y - 0.5;
        vec2 _2263 = normalize(vec2(_2049, _2052) + (vec2(-_2052, _2049) * _2258));
        vec2 _2270 = (((_2190 - _2191) - vec2(0.5)) - ((_2232.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 3.2000000476837158203125;
        float _2277 = dot(_2270, vec2(-_2263.y, _2263.x)) / (1.02400004863739013671875 * _2256);
        float _2282 = (1.15200006961822509765625 * _2256) * (1.0 - exp(_2215 * (-6.0)));
        float _2292 = dot(_2270, _2263) + ((3.2000000476837158203125 * _2256) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2277) * _2258)) + ((0.0500000007450580596923828125 * _2277) * _2277)));
        float _2323 = _1995 * _1995;
        vec2 _2324 = ((_1993 + vec2(1.7000000476837158203125)) + (_2035 * 1.60000002384185791015625)) * vec2(0.125);
        vec2 _2325 = floor(_2324);
        vec2 _2329 = _2325 - (floor(_2325 * vec2(0.0078125)) * 128.0);
        float _2331 = _2329.x;
        vec3 _2335 = fract(vec3(_2331, _2329.y, 3.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2340 = _2335 + vec3(dot(_2335, _2335.yxz + vec3(33.3300018310546875)));
        float _2348 = (capMoves.z * 0.15625) + fract((_2340.xxy + _2340.yxx) * _2340.zyx).x;
        float _2349 = fract(_2348);
        float _2350 = floor(_2348);
        vec3 _2355 = fract(vec3(_2331, _2329.y, 10.0 + (_2350 - 160.0 * trunc(_2350 / 160.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2360 = _2355 + vec3(dot(_2355, _2355.yxz + vec3(33.3300018310546875)));
        vec3 _2366 = fract((_2360.xxy + _2360.yxx) * _2360.zyx);
        vec3 _2370 = fract(((_2366 * 91.0) + vec3(3.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2375 = _2370 + vec3(dot(_2370, _2370.yxz + vec3(33.3300018310546875)));
        vec3 _2381 = fract((_2375.xxy + _2375.yxx) * _2375.zyx);
        float _2392 = mix(0.449999988079071044921875, 1.0, _2381.x);
        float _2394 = _2381.y - 0.5;
        vec2 _2397 = normalize(_1989 + (_2129 * _2394));
        vec2 _2404 = (((_2324 - _2325) - vec2(0.5)) - ((_2366.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 8.0;
        float _2411 = dot(_2404, vec2(-_2397.y, _2397.x)) / (2.559999942779541015625 * _2392);
        float _2416 = (2.88000011444091796875 * _2392) * (1.0 - exp(_2349 * (-6.0)));
        float _2426 = dot(_2404, _2397) + ((8.0 * _2392) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2411) * _2394)) + ((0.0500000007450580596923828125 * _2411) * _2411)));
        float _2453 = max(max((((((clamp((_1995 - _2099.z) / _2118, 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2114.z)) * ((clamp((_2151 - _2161) / (_2125 * 0.16000001132488250732421875), 0.0, 1.0) * clamp((_2161 / (0.4000000059604644775390625 * _2125)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2161 / max(_2151, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2146)), 0.0, 1.0)) * clamp(_2082 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2082), (((((clamp((_1995 - _2232.z) / _2118, 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2247.z)) * ((clamp((_2282 - _2292) / (_2256 * 0.12800000607967376708984375), 0.0, 1.0) * clamp((_2292 / (0.3200000226497650146484375 * _2256)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2292 / max(_2282, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2277)), 0.0, 1.0)) * clamp(_2215 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2215)), (((((clamp((_2323 - _2366.z) / ((0.300000011920928955078125 * _2323) + 0.0199999995529651641845703125), 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2381.z)) * ((clamp((_2416 - _2426) / (_2392 * 0.3200000226497650146484375), 0.0, 1.0) * clamp((_2426 / (0.800000011920928955078125 * _2392)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2426 / max(_2416, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2411)), 0.0, 1.0)) * clamp(_2349 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2349));
        vec2 _2463 = vec2(-capLines.y, capLines.x);
        _2498 = max(_2453, (clamp((((capCover * capMoves.w) * clamp(_1987 * 100.0, 0.0, 1.0)) - 0.0199999995529651641845703125) * 12.0, 0.0, 1.0) * clamp((textureGrad(texture3, vec2(dot(_1993, capLines) * 0.039999999105930328369140625, (dot(_1993, _2463) * 0.3300000131130218505859375) + ((_2027 - 0.4199999868869781494140625) * 0.25)), vec2(dot(_1976, capLines) * 0.039999999105930328369140625, dot(_1976, _2463) * 0.3300000131130218505859375), vec2(dot(_1977, capLines) * 0.039999999105930328369140625, dot(_1977, _2463) * 0.3300000131130218505859375)).x * 2.2000000476837158203125) - 0.75, 0.0, 1.0)) * 0.800000011920928955078125);
    }
    else
    {
        _2498 = 0.0;
    }
    float _2500 = _2498 * (1.0 - _2002);
    float _2506;
    if (_2006)
    {
        _2506 = (_1987 * _2002) * 1.5;
    }
    else
    {
        _2506 = 0.0;
    }
    float _2509 = 1.0 - pass_TEXCOORD2.x;
    float _2515;
    if (_2509 > 0.01200000010430812835693359375)
    {
        _2515 = _2509 * 1.14999997615814208984375;
    }
    else
    {
        _2515 = 0.0;
    }
    float _2516 = max(_2515, _2500);
    float _2519 = max(_2515, (_2500 * _2500) * 0.60000002384185791015625);
    bool _2524;
    if (_2516 <= 0.0)
    {
        _2524 = _2506 > 0.0;
    }
    else
    {
        _2524 = true;
    }
    float _2745;
    vec3 _2746;
    if (_2524)
    {
        vec2 _2531 = (_518 + (vec2(0.37000000476837158203125, 0.709999978542327880859375) * _519)) * vec2(0.58823525905609130859375);
        vec2 _2535 = ((_523 + (vec2(0.589999973773956298828125, 0.23000000417232513427734375) * _525)) + vec2(0.800000011920928955078125)) * vec2(0.58823525905609130859375);
        vec4 _2537 = texture(texture3, _2531);
        vec4 _2539 = texture(texture3, _2535);
        float _2549 = 0.4199999868869781494140625 + ((mix(_2537.x, _2539.x, _516) - 0.4199999868869781494140625) * inversesqrt((_516 * _516) + (_598 * _598)));
        bool _2550 = _516 > 0.5;
        float _2637;
        if (_2550)
        {
            vec2 _2557 = dFdx(pass_TEXCOORD0.xz);
            vec2 _2558 = dFdy(pass_TEXCOORD0.xz);
            float _2559 = _2557.x;
            float _2560 = _2558.y;
            float _2562 = _2557.y;
            float _2563 = _2558.x;
            float _2565 = (_2559 * _2560) - (_2562 * _2563);
            vec2 _2574 = vec2((abs(_2565) > 9.9999999600419720025001879548654e-13) ? _2565 : 9.9999999600419720025001879548654e-13);
            vec2 _2575 = ((dFdx(_2535) * _2560) - (dFdy(_2535) * _2562)) / _2574;
            vec2 _2581 = ((dFdy(_2535) * _2559) - (dFdx(_2535) * _2563)) / _2574;
            _2637 = smoothstep(0.25, 0.75, (2.0 * abs((_2575.x * _2581.y) - (_2575.y * _2581.x))) / max(dot(_2575, _2575) + dot(_2581, _2581), 9.9999999747524270787835121154785e-07));
        }
        else
        {
            vec2 _2597 = dFdx(pass_TEXCOORD0.xz);
            vec2 _2598 = dFdy(pass_TEXCOORD0.xz);
            float _2599 = _2597.x;
            float _2600 = _2598.y;
            float _2602 = _2597.y;
            float _2603 = _2598.x;
            float _2605 = (_2599 * _2600) - (_2602 * _2603);
            vec2 _2614 = vec2((abs(_2605) > 9.9999999600419720025001879548654e-13) ? _2605 : 9.9999999600419720025001879548654e-13);
            vec2 _2615 = ((dFdx(_2531) * _2600) - (dFdy(_2531) * _2602)) / _2614;
            vec2 _2621 = ((dFdy(_2531) * _2599) - (dFdx(_2531) * _2603)) / _2614;
            _2637 = smoothstep(0.25, 0.75, (2.0 * abs((_2615.x * _2621.y) - (_2615.y * _2621.x))) / max(dot(_2615, _2615) + dot(_2621, _2621), 9.9999999747524270787835121154785e-07));
        }
        vec4 _2639 = mix(vec4(0.0, 0.60000002384185791015625, 0.5, 0.5), mix(_2537, _2539, vec4(float(_2550))), vec4(_2637));
        float _2660 = (_2516 * mix(1.0, 0.449999988079071044921875 + (1.2999999523162841796875 * texture(texture3, vec2((pass_TEXCOORD0.x * 0.800000011920928955078125) - (pass_TEXCOORD0.z * 0.60000002384185791015625), (pass_TEXCOORD0.x * 0.60000002384185791015625) + (pass_TEXCOORD0.z * 0.800000011920928955078125)) * 0.1369999945163726806640625).x), clamp(1.60000002384185791015625 - _2516, 0.0, 1.0))) + (0.0599999986588954925537109375 * clamp(_2516 * 2.0, 0.0, 1.0));
        float _2665 = max(length(dFdx(pass_TEXCOORD0.xz)), length(dFdy(pass_TEXCOORD0.xz)));
        float _2682 = _2639.y;
        float _2684 = clamp((_2660 - _2549) + 0.20000000298023223876953125, 0.0, 1.0) * mix(0.699999988079071044921875, 1.0, _2682);
        vec2 _2690 = ((_2639.zw * 2.0) - vec2(1.0)) * (1.0 - (_2684 * 0.4000000059604644775390625));
        vec3 _2708 = normalize(normalize(_398 + (vec3(_2690.x, 0.0, _2690.y) * 0.60000002384185791015625)) * (_407 ? (-1.0) : 1.0));
        vec3 _2713 = _2708 * _2708;
        _2745 = mix((smoothstep(_2549, _2549 + ((mix(0.2199999988079071044921875, 0.119999997317790985107421875, clamp(_2516, 0.0, 1.0)) + (0.4000000059604644775390625 * clamp(_2665 * 12.0, 0.0, 1.0))) * 2.0), _2660) * clamp((_2516 * 6.0) - 0.20000000298023223876953125, 0.0, 1.0)) * mix((_2682 > 0.1500000059604644775390625) ? 1.0 : 0.3499999940395355224609375, 1.0, clamp((_2684 * 2.0) + (_2665 * 300.0), 0.0, 1.0)), 1.0, _2506);
        _2746 = (((((ambientCube[int(_2708.x < 0.0)] * _2713.x) + (ambientCube[(_2708.y < 0.0) ? 3 : 2] * _2713.y)) + (ambientCube[(_2708.z < 0.0) ? 5 : 4] * _2713.z)).xyz * mix(0.550000011920928955078125, 1.0, _2684)) + (sunColor * (_1973 * clamp((dot(_2708, _1213) + 0.1500000059604644775390625) * 0.8695652484893798828125, 0.0, 1.0)))) * mix(0.4199999868869781494140625, 0.7200000286102294921875, _2684);
    }
    else
    {
        _2745 = 0.0;
        _2746 = vec3(0.0);
    }
    vec3 _2764;
    if (_832)
    {
        _2764 = vec3(0.0);
    }
    else
    {
        _2764 = exp((-(lookTakes + vec3(_2519 * 2.5))) * _1098);
    }
    vec3 _2776 = mix(waterColor, vec3(0.36000001430511474609375, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(clamp(_2519, 0.0, 1.0) * 0.449999988079071044921875)) * (((ambientCube[2] * 1.0).xyz * 0.89999997615814208984375) + (sunColor * ((_1973 * clamp(_1213.y, 0.0, 1.0)) * 0.5)));
    float _2779 = 1.0 - _1210;
    vec3 _3364;
    if (_407)
    {
        _3364 = _2776 * _1210;
    }
    else
    {
        vec3 _2785 = reflect(_825, _788);
        _2785.y = (abs(_2785.y) + 0.004999999888241291046142578125) + ((2.5 * _808) * _808);
        vec3 _2793 = normalize(_2785);
        float _2797 = clamp((_808 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
        float _2799 = min(floor(_2797), 4.0);
        vec4 _2801;
        _2801 = vec4(0.0);
        vec4 _2802;
        int _2804 = 0;
        for (;;)
        {
            bool _2814;
            if (_2804 < 4)
            {
                _2814 = _2804 < roomCount;
            }
            else
            {
                _2814 = false;
            }
            if (_2814)
            {
                vec3 _2823 = roomHigh[_2804].xyz - pass_TEXCOORD0.xyz;
                vec3 _2824 = min(pass_TEXCOORD0.xyz - roomLow[_2804].xyz, _2823);
                float _2830 = min(_2824.x, min(_2824.y, _2824.z)) + 0.0500000007450580596923828125;
                float _2835 = clamp(_2830 * 2.857142925262451171875, 0.0, 1.0) + ((_2830 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
                if (_2835 <= 0.0)
                {
                    _2802 = _2801;
                    int _2805 = _2804 + 1;
                    _2801 = _2802;
                    _2804 = _2805;
                    continue;
                }
                float _2839 = _2793.x;
                float _2846;
                if (_2839 < 0.0)
                {
                    _2846 = min(_2839, -9.9999997473787516355514526367188e-06);
                }
                else
                {
                    _2846 = max(_2839, 9.9999997473787516355514526367188e-06);
                }
                float _2847 = _2793.y;
                float _2854;
                if (_2847 < 0.0)
                {
                    _2854 = min(_2847, -9.9999997473787516355514526367188e-06);
                }
                else
                {
                    _2854 = max(_2847, 9.9999997473787516355514526367188e-06);
                }
                float _2855 = _2793.z;
                float _2862;
                if (_2855 < 0.0)
                {
                    _2862 = min(_2855, -9.9999997473787516355514526367188e-06);
                }
                else
                {
                    _2862 = max(_2855, 9.9999997473787516355514526367188e-06);
                }
                vec3 _2863 = vec3(_2846, _2854, _2862);
                vec3 _2867 = max((roomLow[_2804].xyz - pass_TEXCOORD0.xyz) / _2863, _2823 / _2863);
                vec3 _2880 = normalize((pass_TEXCOORD0.xyz + (_2863 * max(min(_2867.x, min(_2867.y, _2867.z)), 0.0))) - roomPlace[_2804].xyz);
                float _2882 = exp2(-_2799);
                vec2 _2885 = vec2(2.0, reflectionRows);
                float _2888 = reflectionSize * _2882;
                vec3 _2898 = _2880 / vec3((abs(_2880.x) + abs(_2880.y)) + abs(_2880.z));
                vec2 _2905 = vec2((_2898.x < 0.0) ? (-1.0) : 1.0, (_2898.z < 0.0) ? (-1.0) : 1.0);
                bool _2907 = _2898.y >= 0.0;
                vec2 _2916;
                if (_2907)
                {
                    _2916 = _2898.xz;
                }
                else
                {
                    _2916 = (vec2(1.0) - abs(_2898.zx)) * _2905;
                }
                float _2926 = float(_2804);
                float _2937 = exp2((-1.0) - _2799);
                float _2938 = reflectionSize * _2937;
                vec2 _2947;
                if (_2907)
                {
                    _2947 = _2898.xz;
                }
                else
                {
                    _2947 = (vec2(1.0) - abs(_2898.zx)) * _2905;
                }
                _2802 = _2801 + (vec4(mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _2882), _2926) + ((((((_2916 * 0.5) + vec2(0.5)) * (_2888 - 2.0)) + vec2(1.0)) / vec2(_2888)) * _2882)) / _2885, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _2937), _2926) + ((((((_2947 * 0.5) + vec2(0.5)) * (_2938 - 2.0)) + vec2(1.0)) / vec2(_2938)) * _2937)) / _2885, 0.0).xyz, vec3(_2797 - _2799)), 1.0) * _2835);
                int _2805 = _2804 + 1;
                _2801 = _2802;
                _2804 = _2805;
                continue;
            }
            else
            {
                break;
            }
        }
        vec4 _2989;
        if (_2801.w > 0.0)
        {
            _2989 = vec4(_2801.xyz / vec3(_2801.w), clamp(_2801.w * 4.0, 0.0, 1.0));
        }
        else
        {
            _2989 = vec4(0.0);
        }
        float _2990 = _808 * _808;
        vec3 _2993 = normalize(_2793 + vec3(0.0, _2990, 0.0));
        bool _3003;
        if (skyRow >= 0)
        {
            _3003 = bakedRange <= 0.0;
        }
        else
        {
            _3003 = false;
        }
        vec3 _3151;
        if (_3003)
        {
            float _3010 = clamp(((_808 * 0.5) - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
            float _3012 = min(floor(_3010), 4.0);
            float _3014 = exp2(-_3012);
            vec2 _3017 = vec2(2.0, reflectionRows);
            float _3020 = reflectionSize * _3014;
            vec3 _3030 = _2993 / vec3((abs(_2993.x) + abs(_2993.y)) + abs(_2993.z));
            vec2 _3037 = vec2((_3030.x < 0.0) ? (-1.0) : 1.0, (_3030.z < 0.0) ? (-1.0) : 1.0);
            bool _3039 = _3030.y >= 0.0;
            vec2 _3048;
            if (_3039)
            {
                _3048 = _3030.xz;
            }
            else
            {
                _3048 = (vec2(1.0) - abs(_3030.zx)) * _3037;
            }
            float _3058 = float(skyRow);
            float _3069 = exp2((-1.0) - _3012);
            float _3070 = reflectionSize * _3069;
            vec2 _3079;
            if (_3039)
            {
                _3079 = _3030.xz;
            }
            else
            {
                _3079 = (vec2(1.0) - abs(_3030.zx)) * _3037;
            }
            _3151 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _3014), _3058) + ((((((_3048 * 0.5) + vec2(0.5)) * (_3020 - 2.0)) + vec2(1.0)) / vec2(_3020)) * _3014)) / _3017, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _3069), _3058) + ((((((_3079 * 0.5) + vec2(0.5)) * (_3070 - 2.0)) + vec2(1.0)) / vec2(_3070)) * _3069)) / _3017, 0.0).xyz, vec3(_3010 - _3012));
        }
        else
        {
            vec3 _3150;
            do
            {
                if (bakedRange > 0.0)
                {
                    vec3 _3108 = _2993 * _2993;
                    _3150 = (((ambientCube[int(_2993.x < 0.0)] * _3108.x) + (ambientCube[(_2993.y < 0.0) ? 3 : 2] * _3108.y)) + (ambientCube[(_2993.z < 0.0) ? 5 : 4] * _3108.z)).xyz;
                    break;
                }
                float _3137 = _2993.y;
                float _3142 = 0.25 * _2990;
                _3150 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_3137, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _3142, 0.0199999995529651641845703125 + _3142, _3137)));
                break;
            } while(false);
            _3151 = _3150;
        }
        vec3 _3155 = mix(_3151, _2989.xyz, vec3(_2989.w));
        vec3 _3362;
        if (_835)
        {
            vec3 _3158 = vec3(0.0, -0.00999999977648258209228515625, 0.0);
            vec3 _3159 = vec3(0.0, 0.00999999977648258209228515625, 0.0);
            vec3 _3161 = pass_TEXCOORD0.xyz + vec3(_823.x ? vec3(0.0, -0.00999999977648258209228515625, 0.0).x : vec3(0.0, 0.00999999977648258209228515625, 0.0).x, _823.y ? vec3(0.0, -0.00999999977648258209228515625, 0.0).y : vec3(0.0, 0.00999999977648258209228515625, 0.0).y, _823.z ? vec3(0.0, -0.00999999977648258209228515625, 0.0).z : vec3(0.0, 0.00999999977648258209228515625, 0.0).z);
            float _3163 = (0.60000002384185791015625 * _820) + 4.0;
            float _3165 = 0.1500000059604644775390625 + (0.0199999995529651641845703125 * _820);
            vec2 _3318;
            bool _3319;
            do
            {
                float _3170;
                float _3175;
                vec2 _3313;
                bool _3314;
                vec2 _3315;
                bool _3316;
                float _3169 = _820;
                int _3172 = 1;
                float _3174 = 0.0;
                for (;;)
                {
                    if (_3172 <= 14)
                    {
                        float _3180 = float(_3172) * 0.071428574621677398681640625;
                        _3175 = (_3163 * _3180) * sqrt(_3180);
                        vec4 _3189 = toClip * vec4(_3161 + (_2793 * _3175), 1.0);
                        _3170 = max(_3189.w, 0.00999999977648258209228515625);
                        vec2 _3203 = vec3(gl_FragCoord.xy + (((_3189.xy / vec2(_3170)) - _822) * sceneSpan.zw), _3170).xy;
                        bool _3214;
                        if (all(greaterThan(_3203, sceneEnds.xy)))
                        {
                            _3214 = all(lessThan(_3203, sceneEnds.zw));
                        }
                        else
                        {
                            _3214 = false;
                        }
                        if (!_3214)
                        {
                            _3313 = _315;
                            _3314 = _313;
                            _3315 = gl_FragCoord.xy;
                            _3316 = false;
                            break;
                        }
                        float _3233 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_3203 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                        bool _3238;
                        if (_3233 < _3170)
                        {
                            _3238 = _3233 > 0.0;
                        }
                        else
                        {
                            _3238 = false;
                        }
                        bool _3244;
                        if (_3238)
                        {
                            _3244 = _3233 > (min(_3170, _3169) - _3165);
                        }
                        else
                        {
                            _3244 = false;
                        }
                        if (_3244)
                        {
                            float _3251;
                            _3251 = _3175;
                            float _3249;
                            float _3252;
                            float _3248 = _3174;
                            int _3253 = 0;
                            for (; _3253 < 4; _3248 = _3249, _3251 = _3252, _3253++)
                            {
                                float _3259 = 0.5 * (_3248 + _3251);
                                vec4 _3266 = toClip * vec4(_3161 + (_2793 * _3259), 1.0);
                                float _3268 = max(_3266.w, 0.00999999977648258209228515625);
                                float _3288 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_3266.xy / vec2(_3268)) - _822) * sceneSpan.zw), _3268).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                                bool _3293;
                                if (_3288 < _3268)
                                {
                                    _3293 = _3288 > 0.0;
                                }
                                else
                                {
                                    _3293 = false;
                                }
                                _3252 = _3293 ? _3259 : _3251;
                                _3249 = _3293 ? _3248 : _3259;
                            }
                            vec4 _3300 = toClip * vec4(_3161 + (_2793 * _3251), 1.0);
                            float _3302 = max(_3300.w, 0.00999999977648258209228515625);
                            vec2 _3312 = vec3(gl_FragCoord.xy + (((_3300.xy / vec2(_3302)) - _822) * sceneSpan.zw), _3302).xy;
                            _3313 = _3312;
                            _3314 = true;
                            _3315 = _3312;
                            _3316 = true;
                            break;
                        }
                        _3169 = _3170;
                        _3172++;
                        _3174 = _3175;
                        continue;
                    }
                    else
                    {
                        _3313 = _315;
                        _3314 = _313;
                        _3315 = gl_FragCoord.xy;
                        _3316 = false;
                        break;
                    }
                }
                if (_3316)
                {
                    _3318 = _3313;
                    _3319 = _3314;
                    break;
                }
                _3318 = _3315;
                _3319 = _3316;
                break;
            } while(false);
            vec3 _3361;
            if (_3319)
            {
                vec2 _3333 = min(_3318 - sceneEnds.xy, sceneEnds.zw - _3318) / abs(sceneSpan.zw);
                vec3 _3341 = textureLod(texture0, clamp(_3318, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
                _3361 = mix(_3155, mix(_3341 * vec3(0.077399380505084991455078125), pow(max((_3341 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _3341)) / vec3(max(exposure, 9.9999997473787516355514526367188e-05)), vec3(clamp(min(_3333.x, _3333.y) * 8.0, 0.0, 1.0)));
            }
            else
            {
                _3361 = _3155;
            }
            _3362 = _3361;
        }
        else
        {
            _3362 = _3155;
        }
        _3364 = _3362 * _1210;
    }
    float _3367 = clamp(dot(_788, _1213), 0.0, 1.0);
    vec3 _3369 = normalize(_1213 + _397);
    float _3371 = clamp(dot(_788, _3369), 0.0, 1.0);
    float _3374 = _808 * _808;
    float _3375 = _3374 * _3374;
    float _3379 = (((_3371 * _3375) - _3371) * _3371) + 1.0;
    float _3381 = _3374 / clamp(_3374, 0.0, 1.0);
    float _3387 = 1.0 - _3375;
    float _3390 = sqrt(((_810 * _810) * _3387) + _3375);
    vec3 _3411;
    _3411 = vec3(0.0);
    vec3 _3412;
    int _3414 = 0;
    for (;;)
    {
        bool _3424;
        if (_3414 < 32)
        {
            _3424 = _3414 < lightCount;
        }
        else
        {
            _3424 = false;
        }
        if (_3424)
        {
            int _3436 = int(lightColor[_3414].w);
            int _3437 = _3436 & 3;
            int _3440 = ((_3436 >> 2) & 15) - 1;
            vec3 _3755;
            do
            {
                if (_3437 == 2)
                {
                    vec3 _3563;
                    do
                    {
                        vec3 _3455 = lightPlace[_3414].xyz - pass_TEXCOORD0.xyz;
                        float _3456 = dot(_3455, lightAim[_3414].xyz);
                        float _3458 = dot(_3455, _3455);
                        bool _3464;
                        if ((-_3456) > 0.0)
                        {
                            _3464 = _3458 > (lightPlace[_3414].w * lightPlace[_3414].w);
                        }
                        else
                        {
                            _3464 = true;
                        }
                        if (_3464)
                        {
                            _3563 = vec3(0.0);
                            break;
                        }
                        vec3 _3471 = normalize(cross(lightAim[_3414].xyz, lightSide[_3414].xyz)) * lightSide[_3414].w;
                        float _3473 = _3458 / (lightPlace[_3414].w * lightPlace[_3414].w);
                        float _3476 = clamp(1.0 - (_3473 * _3473), 0.0, 1.0);
                        vec3 _3480 = reflect(_825, _788);
                        float _3481 = dot(_3480, lightAim[_3414].xyz);
                        float _3488;
                        if (_3481 < (-0.001000000047497451305389404296875))
                        {
                            _3488 = _3456 / _3481;
                        }
                        else
                        {
                            _3488 = sqrt(_3458);
                        }
                        vec3 _3491 = (pass_TEXCOORD0.xyz + (_3480 * _3488)) - lightPlace[_3414].xyz;
                        vec3 _3506 = ((lightPlace[_3414].xyz + (lightSide[_3414].xyz * clamp(dot(_3491, lightSide[_3414].xyz) / max(dot(lightSide[_3414].xyz, lightSide[_3414].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_3471 * clamp(dot(_3491, _3471) / max(dot(_3471, _3471), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0.xyz;
                        float _3508 = max(length(_3506), 0.001000000047497451305389404296875);
                        vec3 _3510 = vec3(_3508);
                        vec3 _3518 = _3506 / _3510;
                        float _3525 = clamp(dot(_788, _3518), 0.0, 1.0);
                        vec3 _3527 = normalize(_3518 + _397);
                        float _3529 = clamp(dot(_788, _3527), 0.0, 1.0);
                        float _3535 = (((_3529 * _3375) - _3529) * _3529) + 1.0;
                        float _3538 = _3374 / clamp(_3374 + clamp((sqrt((4.0 * length(lightSide[_3414].xyz)) * lightSide[_3414].w) * 0.25) / _3508, 0.0, 1.0), 0.0, 1.0);
                        _3563 = (((((lightColor[_3414].xyz * clamp(dot((-_3506) / _3510, lightAim[_3414].xyz), 0.0, 1.0)) / vec3(max(_3508 * _3508, 0.00999999977648258209228515625))) * _3525) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_397, _3527), 0.0, 1.0), 5.0))) * min((((_3375 / (_3535 * _3535)) * _3538) * _3538) * (0.5 / max((_3525 * _3390) + (_810 * sqrt(((_3525 * _3525) * _3387) + _3375)), 9.9999997473787516355514526367188e-05)), 64.0))) * _3476) * _3476;
                        break;
                    } while(false);
                    _3755 = _3563;
                    break;
                }
                vec3 _3564 = lightPlace[_3414].xyz - pass_TEXCOORD0.xyz;
                float _3565 = dot(_3564, _3564);
                bool _3566 = _3437 == 3;
                float _3573;
                if (_3566)
                {
                    _3573 = max(length(lightSide[_3414].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _3573 = 0.0;
                }
                float _3574 = lightPlace[_3414].w + _3573;
                if (_3565 > (_3574 * _3574))
                {
                    _3755 = vec3(0.0);
                    break;
                }
                vec3 _3579 = reflect(_825, _788);
                vec3 _3626;
                float _3627;
                vec3 _3628;
                if (_3566)
                {
                    vec3 _3584 = lightSide[_3414].xyz / vec3(_3573);
                    float _3585 = dot(_3564, _3584);
                    float _3592 = max(sqrt(max(_3565 - (_3585 * _3585), 0.0)), max(lightAim[_3414].w, 0.0500000007450580596923828125));
                    vec3 _3596 = lightPlace[_3414].xyz + (_3584 * clamp(-_3585, -_3573, _3573));
                    vec3 _3597 = _3596 - pass_TEXCOORD0.xyz;
                    float _3613 = dot(lightSide[_3414].xyz, _3579);
                    _3626 = lightPlace[_3414].xyz + (lightSide[_3414].xyz * clamp(((dot(_3579, _3564) * _3613) - dot(_3564, lightSide[_3414].xyz)) / max(dot(lightSide[_3414].xyz, lightSide[_3414].xyz) - (_3613 * _3613), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _3627 = ((atan((_3573 + _3585) / _3592) + atan((_3573 - _3585) / _3592)) / ((2.0 * _3573) * _3592)) * max(dot(_3597, _3597), max(lightAim[_3414].w * lightAim[_3414].w, 0.00999999977648258209228515625));
                    _3628 = _3596;
                }
                else
                {
                    _3626 = lightPlace[_3414].xyz;
                    _3627 = 1.0;
                    _3628 = lightPlace[_3414].xyz;
                }
                vec3 _3629 = _3628 - pass_TEXCOORD0.xyz;
                float _3630 = dot(_3629, _3629);
                float _3632 = _3630 / (lightPlace[_3414].w * lightPlace[_3414].w);
                float _3635 = clamp(1.0 - (_3632 * _3632), 0.0, 1.0);
                vec3 _3642 = (lightColor[_3414].xyz * ((_3635 * _3635) / max(_3630, max(lightAim[_3414].w * lightAim[_3414].w, 0.00999999977648258209228515625)))) * _3627;
                vec3 _3645 = _3629 * inversesqrt(max(_3630, 9.9999999747524270787835121154785e-07));
                vec3 _3658;
                if (_3437 == 1)
                {
                    float _3655 = clamp((dot(-_3645, lightAim[_3414].xyz) - lightSide[_3414].x) * lightSide[_3414].y, 0.0, 1.0);
                    _3658 = _3642 * (_3655 * _3655);
                }
                else
                {
                    _3658 = _3642;
                }
                bool _3663;
                if (lightAim[_3414].w <= 0.0)
                {
                    _3663 = _3437 != 3;
                }
                else
                {
                    _3663 = false;
                }
                if (_3663)
                {
                    float _3667 = clamp(dot(_788, _3645), 0.0, 1.0);
                    vec3 _3669 = normalize(_3645 + _397);
                    float _3671 = clamp(dot(_788, _3669), 0.0, 1.0);
                    float _3677 = (((_3671 * _3375) - _3671) * _3671) + 1.0;
                    _3755 = (_3658 * _3667) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_397, _3669), 0.0, 1.0), 5.0))) * min((((_3375 / (_3677 * _3677)) * _3381) * _3381) * (0.5 / max((_3667 * _3390) + (_810 * sqrt(((_3667 * _3667) * _3387) + _3375)), 9.9999997473787516355514526367188e-05)), 64.0));
                    break;
                }
                vec3 _3700 = _3626 - pass_TEXCOORD0.xyz;
                vec3 _3703 = (_3579 * dot(_3700, _3579)) - _3700;
                vec3 _3710 = _3700 + (_3703 * clamp(lightAim[_3414].w * inversesqrt(max(dot(_3703, _3703), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _3712 = max(length(_3710), 0.001000000047497451305389404296875);
                vec3 _3714 = _3710 / vec3(_3712);
                float _3719 = clamp(dot(_788, _3714), 0.0, 1.0);
                vec3 _3721 = normalize(_3714 + _397);
                float _3723 = clamp(dot(_788, _3721), 0.0, 1.0);
                float _3729 = (((_3723 * _3375) - _3723) * _3723) + 1.0;
                float _3732 = _3374 / clamp(_3374 + clamp((lightAim[_3414].w * 0.5) / _3712, 0.0, 1.0), 0.0, 1.0);
                _3755 = (_3658 * _3719) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_397, _3721), 0.0, 1.0), 5.0))) * min((((_3375 / (_3729 * _3729)) * _3732) * _3732) * (0.5 / max((_3719 * _3390) + (_810 * sqrt(((_3719 * _3719) * _3387) + _3375)), 9.9999997473787516355514526367188e-05)), 64.0));
                break;
            } while(false);
            bool _3761;
            if (_3440 >= 0)
            {
                _3761 = any(greaterThan(_3755, vec3(0.00200000009499490261077880859375)));
            }
            else
            {
                _3761 = false;
            }
            vec3 _3943;
            if (_3761)
            {
                float _3941;
                do
                {
                    vec3 _3768 = pass_TEXCOORD0.xyz - lightPlace[_3414].xyz;
                    float _3777 = ((2.0 * lightShadowPlace[_3440].w) * length(_3768)) / (lightShadowPlace[_3440].z / lightShadowTexel);
                    vec3 _3787 = _3768 + ((_788 * _3777) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_788, -normalize(_3768)), 0.0, 1.0)))));
                    bool _3793;
                    if (_3437 != 0)
                    {
                        _3793 = _3437 == 3;
                    }
                    else
                    {
                        _3793 = true;
                    }
                    vec3 _3871;
                    vec2 _3872;
                    if (_3793)
                    {
                        int _3850;
                        vec3 _3851;
                        do
                        {
                            vec3 _3799 = abs(_3787);
                            float _3800 = _3799.x;
                            float _3801 = _3799.y;
                            bool _3807;
                            if (_3800 >= _3801)
                            {
                                _3807 = _3800 >= _3799.z;
                            }
                            else
                            {
                                _3807 = false;
                            }
                            if (_3807)
                            {
                                bool _3811 = _3787.x > 0.0;
                                float _3819;
                                if (_3811)
                                {
                                    _3819 = _3787.z;
                                }
                                else
                                {
                                    _3819 = -_3787.z;
                                }
                                _3850 = _3811 ? 0 : 1;
                                _3851 = vec3(_3819, _3787.y, _3800);
                                break;
                            }
                            float _3822 = _3799.z;
                            if (_3801 >= _3822)
                            {
                                bool _3827 = _3787.y > 0.0;
                                float _3835;
                                if (_3827)
                                {
                                    _3835 = _3787.x;
                                }
                                else
                                {
                                    _3835 = -_3787.x;
                                }
                                _3850 = _3827 ? 2 : 3;
                                _3851 = vec3(_3835, _3787.z, _3801);
                                break;
                            }
                            bool _3839 = _3787.z > 0.0;
                            float _3847;
                            if (_3839)
                            {
                                _3847 = -_3787.x;
                            }
                            else
                            {
                                _3847 = _3787.x;
                            }
                            _3850 = _3839 ? 4 : 5;
                            _3851 = vec3(_3847, _3787.y, _3822);
                            break;
                        } while(false);
                        _3871 = _3851;
                        _3872 = lightShadowPlace[_3440].xy + (vec2(float(_3850 - 3 * (_3850 / 3)), float(_3850 / 3)) * lightShadowPlace[_3440].z);
                    }
                    else
                    {
                        bvec3 _3862 = bvec3(abs(lightAim[_3414].y) > 0.9900000095367431640625);
                        vec3 _3865 = normalize(cross(lightAim[_3414].xyz, vec3(_3862.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _3862.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _3862.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _3871 = vec3(dot(_3787, _3865), dot(_3787, cross(_3865, lightAim[_3414].xyz)), dot(_3787, lightAim[_3414].xyz));
                        _3872 = lightShadowPlace[_3440].xy;
                    }
                    if (_3871.z <= 0.0500000007450580596923828125)
                    {
                        _3941 = 1.0;
                        break;
                    }
                    vec2 _3882 = ((_3871.xy / vec2(_3871.z * lightShadowPlace[_3440].w)) * 0.5) + vec2(0.5);
                    bool _3890;
                    if (!any(lessThan(_3882, vec2(0.0))))
                    {
                        _3890 = any(greaterThan(_3882, vec2(1.0)));
                    }
                    else
                    {
                        _3890 = true;
                    }
                    if (_3890)
                    {
                        _3941 = 1.0;
                        break;
                    }
                    float _3900 = (lightPlace[_3414].w / (lightPlace[_3414].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_3871.z - (_3777 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _3901 = vec2(lightShadowTexel);
                    vec2 _3902 = _3872 + _3901;
                    vec2 _3905 = (_3872 + vec2(lightShadowPlace[_3440].z)) - _3901;
                    vec2 _3907 = _3872 + (_3882 * lightShadowPlace[_3440].z);
                    float _3908 = lightShadowTexel * 1.7000000476837158203125;
                    float _3916;
                    _3916 = textureLod(lightShadowMap, vec3(clamp(_3907, _3902, _3905), _3900), 0.0) * 1.5;
                    for (int _3919 = 0; _3919 < 8; )
                    {
                        float _3925 = (float(_3919) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _3916 += textureLod(lightShadowMap, vec3(clamp(_3907 + ((vec2(cos(_3925), sin(_3925)) * (((_3919 - 2 * (_3919 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _3908), _3902, _3905), _3900), 0.0);
                        _3919++;
                        continue;
                    }
                    _3941 = _3916 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _3943 = _3755 * _3941;
            }
            else
            {
                _3943 = _3755;
            }
            _3412 = _3411 + _3943;
            _3411 = _3412;
            _3414++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _3950 = (_2764 * _2779) * (1.0 - _2745);
    vec3 _3952 = max(vec3(1.0) - _3950, vec3(0.001000000047497451305389404296875));
    vec3 _3956 = (mix((((_2776 * (vec3(1.0) - _2764)) * _2779) + _3364) + ((((sunColor * _3367) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_397, _3369), 0.0, 1.0), 5.0))) * min((((_3375 / (_3379 * _3379)) * _3381) * _3381) * (0.5 / max((_3367 * _3390) + (_810 * sqrt(((_3367 * _3367) * _3387) + _3375)), 9.9999997473787516355514526367188e-05)), 64.0))) * _1973) + _3411), _2746, vec3(_2745)) / _3952) * exposure;
    vec3 _4027;
    do
    {
        if (airHides.y <= 0.0)
        {
            _4027 = _3956;
            break;
        }
        vec3 _3964 = pass_TEXCOORD0.xyz - viewPos;
        float _3966 = max(length(_3964), 0.001000000047497451305389404296875);
        float _3968 = dot(_3964, sunDirection) / _3966;
        float _3971 = airAhead * airAhead;
        float _3977 = inversesqrt(max((1.0 + _3971) - ((2.0 * airAhead) * _3968), 9.9999997473787516355514526367188e-05));
        float _4004 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _4007 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _4008 = _4007 - _4004;
        float _4022;
        if (abs(_4008) > 0.001000000047497451305389404296875)
        {
            _4022 = (exp(-_4004) - exp(-_4007)) / _4008;
        }
        else
        {
            _4022 = exp(-_4004);
        }
        _4027 = mix(((airEven * (1.0 + (_3968 * _3968))) + (airForward * ((((1.0 - _3971) * _3977) * _3977) * _3977))) + airAround, _3956, exp((-airHides) * (_3966 * _4022)));
        break;
    } while(false);
    vec3 _4065;
    if (isUnbounded != 0)
    {
        _4065 = _4027;
    }
    else
    {
        vec3 _4064;
        do
        {
            float _4040 = max(_4027.x, max(_4027.y, _4027.z));
            if (_4040 < 0.7599999904632568359375)
            {
                _4064 = _4027;
                break;
            }
            float _4046 = 1.0 - (0.0576000027358531951904296875 / (_4040 + (-0.519999980926513671875)));
            _4064 = mix(mix(vec3(_4046), (_4027 * _4046) / vec3(_4040), vec3(1.0 / ((0.1500000059604644775390625 * (_4040 - _4046)) + 1.0))), mix(_4027, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_4027, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _4027)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _4065 = _4064;
    }
    bool _4070;
    vec3 _4088;
    do
    {
        _4070 = mistAhead.w <= 0.0;
        if (_4070)
        {
            _4088 = viewPos;
            break;
        }
        vec3 _4075 = pass_TEXCOORD0.xyz - mistEye;
        _4088 = mistEye + (_4075 * min(1.0 / max(dot(_4075, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _4158;
    do
    {
        if (fogThickness <= 0.0)
        {
            _4158 = _4065;
            break;
        }
        vec3 _4096 = pass_TEXCOORD0.xyz - _4088;
        float _4101 = sqrt(dot(_4096, _4096) * dot(sunDirection.xz, sunDirection.xz));
        float _4110;
        if (_4101 > 9.9999997473787516355514526367188e-05)
        {
            _4110 = clamp(dot(_4096.xz, sunDirection.xz) / _4101, 0.0, 1.0);
        }
        else
        {
            _4110 = 0.0;
        }
        float _4135 = max((_4088.y - fogFloor) * fogThinning, -4.0);
        float _4138 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _4139 = _4138 - _4135;
        float _4153;
        if (abs(_4139) > 0.001000000047497451305389404296875)
        {
            _4153 = (exp(-_4135) - exp(-_4138)) / _4139;
        }
        else
        {
            _4153 = exp(-_4135);
        }
        _4158 = mix(mix(fogColor, fogSunColor, vec3(_4110)) + (fogGlow * pow(clamp(dot(normalize(_4096), sunDirection), 0.0, 1.0), 12.0)), _4065, vec3(exp(((-fogThickness) * length(_4096)) * _4153)));
        break;
    } while(false);
    vec3 _4292;
    do
    {
        if (_4070)
        {
            _4292 = _4158;
            break;
        }
        vec3 _4165 = pass_TEXCOORD0.xyz - mistEye;
        float _4169 = dot(_4165, mistAhead.xyz);
        vec2 _4183 = vec2(0.5) + ((vec2(dot(_4165, mistAcross.xyz), dot(_4165, mistUpward.xyz)) * 0.5) / vec2(max(_4169, 9.9999997473787516355514526367188e-05)));
        float _4191 = sqrt(clamp(_4169 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _4194 = floor(_4191 + (-0.5));
        float _4195 = (_4191 - 1.0) - _4194;
        float _4196 = _4194 - 1.0;
        vec4 _4221;
        do
        {
            if (_4196 < 0.0)
            {
                _4221 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4211 = mistTile.xy * 0.5;
            _4221 = textureLod(mistMap, (vec2(_4196 - mistTile.z * trunc(_4196 / mistTile.z), floor(_4196 / mistTile.z)) + clamp(_4183, _4211, vec2(1.0) - _4211)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _4222 = 0.5 - _4195;
        float _4228 = min(_4194 + 1.0, mistUpward.w - 1.0);
        vec4 _4253;
        do
        {
            if (_4228 < 0.0)
            {
                _4253 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4243 = mistTile.xy * 0.5;
            _4253 = textureLod(mistMap, (vec2(_4228 - mistTile.z * trunc(_4228 / mistTile.z), floor(_4228 / mistTile.z)) + clamp(_4183, _4243, vec2(1.0) - _4243)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _4254 = 0.5 + _4195;
        vec4 _4282;
        do
        {
            if (_4194 < 0.0)
            {
                _4282 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4272 = mistTile.xy * 0.5;
            _4282 = textureLod(mistMap, (vec2(_4194 - mistTile.z * trunc(_4194 / mistTile.z), floor(_4194 / mistTile.z)) + clamp(_4183, _4272, vec2(1.0) - _4272)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _4287 = ((_4221 * ((0.5 * _4222) * _4222)) + (_4282 * (0.75 - (_4195 * _4195)))) + (_4253 * ((0.5 * _4254) * _4254));
        _4292 = (_4158 * _4287.w) + _4287.xyz;
        break;
    } while(false);
    vec3 _4307 = textureLod(texture0, clamp(vec2(_1194.x ? gl_FragCoord.xy.x : _1136.x, _1194.y ? gl_FragCoord.xy.y : _1136.y), sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
    finalColor = vec4(max((pow(max((_4292 * _3952) + (mix(_4307 * vec3(0.077399380505084991455078125), pow(max((_4307 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _4307)) * _3950), vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), clamp(pass_TEXCOORD0.w * 249.9999847412109375, 0.0, 1.0));
}
