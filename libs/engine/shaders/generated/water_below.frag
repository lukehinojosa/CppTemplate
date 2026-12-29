// Made from water_below.frag.hlsl by tools/build_shaders.py; edit that file instead. f8ff08698698aa44
float _294;
bool _295;
vec2 _296;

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
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2D reflectionMap;
uniform sampler2D texture1;
uniform sampler2D texture0;
uniform sampler2D texture3;
uniform sampler2D waterLightMap;
uniform sampler2D waterPatternMap;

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
    vec3 _369 = viewPos - pass_TEXCOORD0.xyz;
    float _370 = length(_369);
    vec3 _372 = _369 / vec3(_370);
    vec3 _373 = normalize(pass_TEXCOORD1);
    bool _389;
    if (insidePlain < 0.5)
    {
        _389 = (_370 * min(lookTakes.x, min(lookTakes.y, lookTakes.z))) > 9.0;
    }
    else
    {
        _389 = false;
    }
    vec3 _390 = pass_TEXCOORD0.xyz - viewPos;
    vec4 _396 = vec4(pass_TEXCOORD0.xyz, 1.0);
    vec4 _399 = toClip * _396;
    float _400 = _399.w;
    vec3 _403 = _390 * (insideNearest / max(_400, insideNearest));
    bool _421;
    if ((viewPos.y + _403.y) < (insideLevel.x + clamp(dot(_403.xz, insideLevel.yz), -0.300000011920928955078125, 0.300000011920928955078125)))
    {
        _421 = _370 > 0.5;
    }
    else
    {
        _421 = false;
    }
    bool _435;
    if (insideNearest > 0.0)
    {
        bool _434;
        if (!_421)
        {
            bool _433;
            if (dot(_373, _372) < 0.0)
            {
                _433 = viewPos.y < pass_TEXCOORD0.y;
            }
            else
            {
                _433 = false;
            }
            _434 = _433;
        }
        else
        {
            _434 = true;
        }
        _435 = _434;
    }
    else
    {
        _435 = false;
    }
    bool _439;
    if (_435)
    {
        _439 = !_389;
    }
    else
    {
        _439 = false;
    }
    bool _441 = false;
    bool _442 = true;
    if (!_439)
    {
        discard;
    }
    bool _448 = capWind > 0.0;
    vec2 _520;
    if (_448)
    {
        vec2 _454;
        _454 = vec2(0.0);
        vec2 _455;
        for (int _457 = 0; _457 < 8; _454 = _455, _457++)
        {
            float _468 = dot(windWaves[_457].xy, pass_TEXCOORD0.xz) + windWaves[_457].z;
            float _470 = cos(_468);
            float _478;
            if (windWaves[_457].x > 0.0)
            {
                _478 = _470;
            }
            else
            {
                _478 = -_470;
            }
            _455 = _454 + (vec2(sin(_468), _478) * windWaves[_457].w);
        }
        vec3 _487;
        _487 = windBlow.xyz;
        for (int _490 = 0; _490 < 4; )
        {
            _487 = mix(_487, windHigher[_490].xyz, vec3(clamp((pass_TEXCOORD0.y - windSpans[_490].x) * windSpans[_490].y, 0.0, 1.0)));
            _490++;
            continue;
        }
        vec2 _507 = clamp(_454, vec2(-1.0), vec2(1.0)) * _487.z;
        _520 = (_487.xy * (1.0 + _507.x)) + (vec2(-_487.y, _487.x) * (_507.y * 0.3499999940395355224609375));
    }
    else
    {
        _520 = vec2(0.0);
    }
    float _532;
    if (_448)
    {
        _532 = sqrt((0.000600000028498470783233642578125 + (0.00511999987065792083740234375 * length(_520))) * 47.438327789306640625) * capWind;
    }
    else
    {
        _532 = 1.0;
    }
    float _537 = (ripplesSteep * _532) * clamp((pass_TEXCOORD0.w - 0.004999999888241291046142578125) * 16.666667938232421875, 0.0, 1.0);
    float _544 = abs((fract(waterTurn) * 2.0) - 1.0);
    vec2 _546 = pass_TEXCOORD0.xz - pass_TEXCOORD3.xy;
    float _547 = floor(waterTurn);
    vec2 _549 = _546 + (vec2(0.730000019073486328125, 1.309999942779541015625) * _547);
    vec2 _551 = pass_TEXCOORD0.xz - pass_TEXCOORD3.zw;
    float _553 = floor(waterTurn + 0.5);
    vec2 _556 = (_551 + (vec2(0.730000019073486328125, 1.309999942779541015625) * _553)) + vec2(1.10000002384185791015625, 0.4000000059604644775390625);
    float _557 = _549.x;
    float _559 = _549.y;
    vec4 _570 = texture(texture2, _549 * vec2(0.4000000059604644775390625));
    vec4 _576 = texture(texture2, (vec2((_557 * 0.790000021457672119140625) - (_559 * 0.612999975681304931640625), (_557 * 0.612999975681304931640625) + (_559 * 0.790000021457672119140625)) * vec2(0.108108110725879669189453125)) + vec2(0.37000000476837158203125));
    float _577 = _576.x;
    float _579 = _576.y;
    vec4 _599 = texture(texture2, ((vec2((_557 * 0.36000001430511474609375) + (_559 * 0.933000028133392333984375), (_559 * 0.36000001430511474609375) - (_557 * 0.933000028133392333984375)) * 3.099999904632568359375) * vec2(0.4000000059604644775390625)) + vec2(0.61000001430511474609375));
    float _600 = _599.x;
    float _602 = _599.y;
    float _626 = 1.0 - _544;
    vec2 _627 = dFdx(pass_TEXCOORD0.xz);
    vec2 _628 = dFdy(pass_TEXCOORD0.xz);
    float _629 = _627.x;
    float _630 = _628.y;
    float _632 = _627.y;
    float _633 = _628.x;
    float _635 = (_629 * _630) - (_632 * _633);
    vec2 _644 = vec2((abs(_635) > 9.9999999600419720025001879548654e-13) ? _635 : 9.9999999600419720025001879548654e-13);
    vec2 _645 = ((dFdx(_549) * _630) - (dFdy(_549) * _632)) / _644;
    vec2 _651 = ((dFdy(_549) * _629) - (dFdx(_549) * _633)) / _644;
    float _671 = _556.x;
    float _673 = _556.y;
    vec4 _684 = texture(texture2, _556 * vec2(0.4000000059604644775390625));
    vec4 _690 = texture(texture2, (vec2((_671 * 0.790000021457672119140625) - (_673 * 0.612999975681304931640625), (_671 * 0.612999975681304931640625) + (_673 * 0.790000021457672119140625)) * vec2(0.108108110725879669189453125)) + vec2(0.37000000476837158203125));
    float _691 = _690.x;
    float _693 = _690.y;
    vec4 _713 = texture(texture2, ((vec2((_671 * 0.36000001430511474609375) + (_673 * 0.933000028133392333984375), (_673 * 0.36000001430511474609375) - (_671 * 0.933000028133392333984375)) * 3.099999904632568359375) * vec2(0.4000000059604644775390625)) + vec2(0.61000001430511474609375));
    float _714 = _713.x;
    float _716 = _713.y;
    vec2 _740 = dFdx(pass_TEXCOORD0.xz);
    vec2 _741 = dFdy(pass_TEXCOORD0.xz);
    float _742 = _740.x;
    float _743 = _741.y;
    float _745 = _740.y;
    float _746 = _741.x;
    float _748 = (_742 * _743) - (_745 * _746);
    vec2 _757 = vec2((abs(_748) > 9.9999999600419720025001879548654e-13) ? _748 : 9.9999999600419720025001879548654e-13);
    vec2 _758 = ((dFdx(_556) * _743) - (dFdy(_556) * _745)) / _757;
    vec2 _764 = ((dFdy(_556) * _742) - (dFdx(_556) * _746)) / _757;
    vec4 _784 = (vec4((_570.xy + (vec2((_577 * 0.790000021457672119140625) + (_579 * 0.612999975681304931640625), (_579 * 0.790000021457672119140625) - (_577 * 0.612999975681304931640625)) * 0.800000011920928955078125)) + (vec2((_600 * 0.36000001430511474609375) - (_602 * 0.933000028133392333984375), (_602 * 0.36000001430511474609375) + (_600 * 0.933000028133392333984375)) * 0.60000002384185791015625), (_570.zw + (_576.zw * 0.63999998569488525390625)) + (_599.zw * 0.36000001430511474609375)) * (_626 * (0.20000000298023223876953125 + (0.800000011920928955078125 * smoothstep(0.25, 0.75, (2.0 * abs((_645.x * _651.y) - (_645.y * _651.x))) / max(dot(_645, _645) + dot(_651, _651), 9.9999999747524270787835121154785e-07)))))) + (vec4((_684.xy + (vec2((_691 * 0.790000021457672119140625) + (_693 * 0.612999975681304931640625), (_693 * 0.790000021457672119140625) - (_691 * 0.612999975681304931640625)) * 0.800000011920928955078125)) + (vec2((_714 * 0.36000001430511474609375) - (_716 * 0.933000028133392333984375), (_716 * 0.36000001430511474609375) + (_714 * 0.933000028133392333984375)) * 0.60000002384185791015625), (_684.zw + (_690.zw * 0.63999998569488525390625)) + (_713.zw * 0.36000001430511474609375)) * (_544 * (0.20000000298023223876953125 + (0.800000011920928955078125 * smoothstep(0.25, 0.75, (2.0 * abs((_758.x * _764.y) - (_758.y * _764.x))) / max(dot(_758, _758) + dot(_764, _764), 9.9999999747524270787835121154785e-07))))));
    vec2 _791 = _784.xy;
    vec2 _793 = ((-_373.xz) / vec2(max(_373.y, 0.100000001490116119384765625))) + (_791 * _537);
    vec2 _799 = max(_784.zw - (_791 * _791), vec2(0.0)) * (_537 * _537);
    float _805 = min(sqrt((6.2499998421117197722196578979492e-06 + _799.x) + _799.y), 0.5);
    vec3 _811 = normalize(vec3(-_793.x, 1.0, -_793.y));
    vec3 _818 = normalize((_372 * max(0.02999999932944774627685546875 - dot(-_811, _372), 0.0)) - _811);
    float _820 = max(dot(_818, _372), 0.001000000047497451305389404296875);
    vec2 _824 = _399.xy / vec2(_400);
    vec3 _827 = normalize(sunDirection);
    bool _831 = any(greaterThan(sunColor, vec3(0.0)));
    float _1541;
    if (_831)
    {
        vec4 _837 = lightViewProj * _396;
        float _1495;
        do
        {
            vec3 _845 = ((_837.xyz / vec3(_837.w)) * 0.5) + vec3(0.5);
            vec3 _846 = dFdx(_845);
            vec3 _847 = dFdy(_845);
            if (shadowsEnabled == 0)
            {
                _1495 = 0.0;
                break;
            }
            float _853 = _827.y;
            if (_853 <= 0.0)
            {
                _1495 = 1.0;
                break;
            }
            float _857 = _845.z;
            if (_857 > 1.0)
            {
                _1495 = 0.0;
                break;
            }
            float _864 = 1.0 - (32.0 * shadowTexel);
            vec2 _868 = _845.xy - vec2(0.5);
            vec2 _873 = abs((_868 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _877 = max(_873.x, _873.y) * 2.0;
            bool _884;
            if (_877 >= _864)
            {
                _884 = shadowCount > 1;
            }
            else
            {
                _884 = false;
            }
            float _898;
            if (_884)
            {
                vec2 _893 = abs((_868 * shadowAreas[1].x) + shadowAreas[1].yz);
                _898 = max(_893.x, _893.y) * 2.0;
            }
            else
            {
                _898 = _877;
            }
            bool _906;
            if (_898 >= _864)
            {
                _906 = shadowCount > 2;
            }
            else
            {
                _906 = false;
            }
            float _920;
            if (_906)
            {
                vec2 _915 = abs((_868 * shadowAreas[2].x) + shadowAreas[2].yz);
                _920 = max(_915.x, _915.y) * 2.0;
            }
            else
            {
                _920 = _898;
            }
            bool _928;
            if (_920 >= _864)
            {
                _928 = shadowCount > 3;
            }
            else
            {
                _928 = false;
            }
            float _942;
            if (_928)
            {
                vec2 _937 = abs((_868 * shadowAreas[3].x) + shadowAreas[3].yz);
                _942 = max(_937.x, _937.y) * 2.0;
            }
            else
            {
                _942 = _920;
            }
            int _943 = _928 ? 3 : (_906 ? 2 : int(_884));
            if (_942 >= _864)
            {
                _1495 = 0.0;
                break;
            }
            float _952 = _846.x;
            float _953 = _847.y;
            float _955 = _846.y;
            float _956 = _847.x;
            float _959 = _846.z;
            float _961 = _847.z;
            float _977 = min(max(sqrt(1.0 - min(_853 * _853, 1.0)) / _853, ((length(vec2((_959 * _953) - (_955 * _961), (_952 * _961) - (_959 * _956))) / max(abs((_952 * _953) - (_955 * _956)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _980 = bvec3(abs(_853) > 0.9900000095367431640625);
            vec3 _983 = normalize(cross(vec3(_980.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _980.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _980.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _827));
            vec2 _991 = (vec2(_983.y, cross(_827, _983).y) * 1.5) * clamp(_977 * 0.25, 0.0, 1.0);
            float _1348;
            if (softShadows != 0)
            {
                float _1347;
                do
                {
                    vec2 _1142 = vec2(float(_943 - 2 * (_943 / 2)), float(_943 / 2));
                    float _1150 = _857 - ((shadowTexelDepth / shadowAreas[_943].x) * (1.0 + (2.5 * _977)));
                    vec3 _1153 = vec3(vec3(((_868 * shadowAreas[_943].x) + vec2(0.5)) + shadowAreas[_943].yz, _857).xy + (_991 * shadowTexel), _1150);
                    float _1156 = tan(sunSize);
                    float _1163 = max(min(9.5 / max(_1156 * shadowAreas[_943].x, 9.9999999747524270787835121154785e-07), _1150 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _1166 = ((_1163 * _1156) * shadowAreas[_943].x) * shadowTexel;
                    float _1170 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _1174 = (((_977 * _1166) / shadowTexel) * shadowTexelDepth) / shadowAreas[_943].x;
                    vec2 _1178 = _1142 + _1153.xy;
                    float _1186;
                    _1186 = 1.0 - textureLod(shadowMap, vec3(_1178 * shadowSpace, _1150), 0.0);
                    for (int _1189 = 0; _1189 < 8; )
                    {
                        float _1193 = float(_1189);
                        float _1196 = (_1193 * 2.3999631404876708984375) + (_1170 * 6.283185482025146484375);
                        vec2 _1203 = vec2(cos(_1196), sin(_1196)) * sqrt((_1193 + 0.5) * 0.125);
                        float _1207 = (-_1174) * length(_1203);
                        _1186 += (1.0 - textureLod(shadowMap, vec3((_1178 + vec3(_1203 * _1166, _1207).xy) * shadowSpace, _1150 + min(_1207, 0.0)), 0.0));
                        _1189++;
                        continue;
                    }
                    bool _1225;
                    if (_1186 >= 0.00999999977648258209228515625)
                    {
                        _1225 = _1186 > 8.9899997711181640625;
                    }
                    else
                    {
                        _1225 = true;
                    }
                    if (_1225)
                    {
                        _1347 = float(_1186 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _1230 = _846.xy;
                    vec2 _1233 = _847.xy;
                    vec2 _1236 = abs(_1230 * shadowAreas[_943].x) + abs(_1233 * shadowAreas[_943].x);
                    float _1243 = min(1.0, (10.0 * shadowTexel) / max(max(_1236.x, _1236.y), 1.0000000116860974230803549289703e-07));
                    float _1245;
                    _1245 = 0.0;
                    float _1246;
                    for (int _1248 = 0; _1248 < 8; _1245 = _1246, _1248++)
                    {
                        float _1254 = float(_1248);
                        float _1255 = _1254 * 2.3999631404876708984375;
                        float _1257 = _1255 + ((1.0 - _1170) * 6.283185482025146484375);
                        float _1263 = sqrt((_1254 + 0.5) * 0.125);
                        vec2 _1266 = ((vec2(cos(_1257), sin(_1257)) * _1263) * 0.5) * _1243;
                        float _1267 = _1266.x;
                        float _1270 = _1266.y;
                        vec2 _1273 = ((_1230 * _1267) * shadowAreas[_943].x) + ((_1233 * _1270) * shadowAreas[_943].x);
                        vec3 _1281 = _1153 + vec3(_1273, min((_1267 * _959) + (_1270 * _961), 0.0));
                        float _1283 = _1255 + (_1170 * 6.283185482025146484375);
                        vec2 _1290 = (((vec2(cos(_1283), sin(_1283)) * _1263) * _1156) * shadowAreas[_943].x) * shadowTexel;
                        float _1295;
                        float _1297;
                        _1295 = 1.0;
                        _1297 = 1.0;
                        float _1292 = 0.0;
                        int _1299 = 0;
                        for (; _1299 < (4 + min(softShadows, 0)); )
                        {
                            float _1309 = ((float(_1299) + 0.5) + (0.5 * _1170)) * 0.25;
                            float _1312 = ((_1163 - 1.0) * _1309) * _1309;
                            float _1293 = 1.0 + _1312;
                            vec2 _1313 = _1290 * _1293;
                            float _1315 = ((-1.0) - _1312) * shadowTexelDepth;
                            float _1316 = _1313.x;
                            vec2 _1322 = _1142 + _1281.xy;
                            float _1326 = _1281.z;
                            float _1296 = textureLod(shadowMap, vec3((_1322 + vec3(_1316, _1313.y, _1315).xy) * shadowSpace, _1326 + min(_1315, 0.0)), 0.0);
                            float _1330 = -_1292;
                            float _1331 = _1330 * shadowTexelDepth;
                            _1292 = _1293;
                            _1295 = _1296;
                            _1297 *= (1.0 - clamp(_1296 - textureLod(shadowMap, vec3((_1322 + vec3(_1316, _1313.y, _1331).xy) * shadowSpace, _1326 + min(_1331, 0.0)), 0.0), 0.0, 1.0));
                            _1299++;
                            continue;
                        }
                        _1246 = _1245 + (_1297 * _1295);
                    }
                    _1347 = _1245 * 0.125;
                    break;
                } while(false);
                _1348 = _1347;
            }
            else
            {
                vec3 _1012 = vec3(_846.xy * shadowAreas[_943].x, _959);
                vec3 _1017 = vec3(_847.xy * shadowAreas[_943].x, _961);
                float _1027 = shadowTexel * 0.75;
                float _1031 = _857 - ((shadowTexelDepth / shadowAreas[_943].x) * (1.0 + (2.5 * _977)));
                vec2 _1039 = abs(_1012.xy) + abs(_1017.xy);
                float _1043 = max(max(_1039.x, _1039.y), 1.0000000116860974230803549289703e-07);
                float _1046 = min(1.0, (10.0 * shadowTexel) / _1043);
                float _1047 = 0.560000002384185791015625 * _1046;
                vec3 _1048 = _1012 * _1047;
                float _1049 = 0.189999997615814208984375 * _1046;
                vec3 _1050 = _1012 * _1049;
                vec3 _1051 = _1017 * _1047;
                vec3 _1052 = _1017 * _1049;
                float _1054 = shadowTexel * (-0.75);
                vec3 _1056 = (_1050 + _1051) + vec3(_1054, _1054, 0.0);
                vec2 _1060 = vec2(float(_943 - 2 * (_943 / 2)), float(_943 / 2)) + vec3(vec3(((_868 * shadowAreas[_943].x) + vec2(0.5)) + shadowAreas[_943].yz, _857).xy + (_991 * shadowTexel), _1031).xy;
                vec3 _1073 = (_1048 - _1052) + vec3(_1027, _1054, 0.0);
                vec3 _1087 = (_1052 - _1048) + vec3(_1054, _1027, 0.0);
                vec3 _1101 = (vec3(_1027, _1027, 0.0) - _1050) - _1051;
                float _1114 = 2.5 * shadowTexel;
                _1348 = clamp(((((((textureLod(shadowMap, vec3((_1060 + _1056.xy) * shadowSpace, _1031 + min(_1056.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1060 + _1073.xy) * shadowSpace, _1031 + min(_1073.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1060 + _1087.xy) * shadowSpace, _1031 + min(_1087.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1060 + _1101.xy) * shadowSpace, _1031 + min(_1101.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1114 / clamp(1.5 * _1043, shadowTexel * 0.3125, _1114), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _1352 = clamp(((_942 - _864) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _1493;
            if (_1352 > 0.0)
            {
                int _1356 = _943 + 1;
                float _1491;
                if (_1356 < shadowCount)
                {
                    vec3 _1377 = vec3(_846.xy * shadowAreas[_1356].x, _959);
                    vec3 _1382 = vec3(_847.xy * shadowAreas[_1356].x, _961);
                    float _1392 = shadowTexel * 0.75;
                    float _1396 = _857 - ((shadowTexelDepth / shadowAreas[_1356].x) * (1.0 + (2.5 * _977)));
                    vec2 _1404 = abs(_1377.xy) + abs(_1382.xy);
                    float _1408 = max(max(_1404.x, _1404.y), 1.0000000116860974230803549289703e-07);
                    float _1411 = min(1.0, (10.0 * shadowTexel) / _1408);
                    float _1412 = 0.560000002384185791015625 * _1411;
                    vec3 _1413 = _1377 * _1412;
                    float _1414 = 0.189999997615814208984375 * _1411;
                    vec3 _1415 = _1377 * _1414;
                    vec3 _1416 = _1382 * _1412;
                    vec3 _1417 = _1382 * _1414;
                    float _1419 = shadowTexel * (-0.75);
                    vec3 _1421 = (_1415 + _1416) + vec3(_1419, _1419, 0.0);
                    vec2 _1425 = vec2(float(_1356 - 2 * (_1356 / 2)), float(_1356 / 2)) + vec3(vec3(((_868 * shadowAreas[_1356].x) + vec2(0.5)) + shadowAreas[_1356].yz, _857).xy + (_991 * shadowTexel), _1396).xy;
                    vec3 _1438 = (_1413 - _1417) + vec3(_1392, _1419, 0.0);
                    vec3 _1452 = (_1417 - _1413) + vec3(_1419, _1392, 0.0);
                    vec3 _1466 = (vec3(_1392, _1392, 0.0) - _1415) - _1416;
                    float _1479 = 2.5 * shadowTexel;
                    _1491 = clamp(((((((textureLod(shadowMap, vec3((_1425 + _1421.xy) * shadowSpace, _1396 + min(_1421.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1425 + _1438.xy) * shadowSpace, _1396 + min(_1438.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1425 + _1452.xy) * shadowSpace, _1396 + min(_1452.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1425 + _1466.xy) * shadowSpace, _1396 + min(_1466.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1479 / clamp(1.5 * _1408, shadowTexel * 0.3125, _1479), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _1491 = 1.0;
                }
                _1493 = mix(_1348, _1491, _1352);
            }
            else
            {
                _1493 = _1348;
            }
            _1495 = 1.0 - _1493;
            break;
        } while(false);
        float _1539;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1539 = 1.0;
                break;
            }
            vec2 _1516 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1518 = abs(_1516 - vec2(0.5));
            _1539 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1516, 0.0).x, clamp((0.5 - max(_1518.x, _1518.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1541 = (1.0 - _1495) * _1539;
    }
    else
    {
        _1541 = 0.0;
    }
    float _1543;
    _1543 = 0.0;
    float _1544;
    for (int _1546 = -2; _1546 <= 2; _1543 = _1544, _1546++)
    {
        float _1555 = clamp(_820 + ((float(_1546) * 0.60000002384185791015625) * _805), 0.0199999995529651641845703125, 1.0);
        float _1578;
        do
        {
            float _1560 = 1.77688896656036376953125 * (1.0 - (_1555 * _1555));
            if (_1560 >= 1.0)
            {
                _1578 = 1.0;
                break;
            }
            float _1565 = sqrt(1.0 - _1560);
            float _1566 = 1.3329999446868896484375 * _1555;
            float _1569 = (_1566 - _1565) / (_1566 + _1565);
            float _1570 = 1.3329999446868896484375 * _1565;
            float _1573 = (_1555 - _1570) / (_1555 + _1570);
            _1578 = 0.5 * ((_1569 * _1569) + (_1573 * _1573));
            break;
        } while(false);
        _1544 = _1543 + _1578;
    }
    float _1579 = _1543 * 0.20000000298023223876953125;
    vec3 _2002;
    if (_1579 < 0.99500000476837158203125)
    {
        vec3 _1584 = refract(-_372, _818, 1.3329999446868896484375);
        vec3 _1602;
        if (dot(_1584, _1584) > 0.5)
        {
            _1602 = normalize(vec3(_1584.x, max(_1584.y, 0.0199999995529651641845703125), _1584.z));
        }
        else
        {
            _1602 = normalize(vec3(-_372.x, 0.0500000007450580596923828125, -_372.z));
        }
        float _1605 = clamp(sqrt(_805) * 0.800000011920928955078125, 0.0500000007450580596923828125, 0.3499999940395355224609375);
        float _1606 = _1605 * _1605;
        float _1607 = 0.0199999995529651641845703125 + _1606;
        vec3 _1610 = normalize(_1602 + vec3(0.0, _1607, 0.0));
        bool _1619;
        if (skyRow >= 0)
        {
            _1619 = bakedRange <= 0.0;
        }
        else
        {
            _1619 = false;
        }
        vec3 _1765;
        if (_1619)
        {
            float _1674 = clamp((_1605 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
            float _1676 = min(floor(_1674), 4.0);
            float _1678 = exp2(-_1676);
            vec2 _1681 = vec2(2.0, reflectionRows);
            float _1684 = reflectionSize * _1678;
            vec3 _1694 = _1610 / vec3((abs(_1610.x) + abs(_1610.y)) + abs(_1610.z));
            vec2 _1701 = vec2((_1694.x < 0.0) ? (-1.0) : 1.0, (_1694.z < 0.0) ? (-1.0) : 1.0);
            bool _1703 = _1694.y >= 0.0;
            vec2 _1712;
            if (_1703)
            {
                _1712 = _1694.xz;
            }
            else
            {
                _1712 = (vec2(1.0) - abs(_1694.zx)) * _1701;
            }
            float _1722 = float(skyRow);
            float _1733 = exp2((-1.0) - _1676);
            float _1734 = reflectionSize * _1733;
            vec2 _1743;
            if (_1703)
            {
                _1743 = _1694.xz;
            }
            else
            {
                _1743 = (vec2(1.0) - abs(_1694.zx)) * _1701;
            }
            _1765 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1678), _1722) + ((((((_1712 * 0.5) + vec2(0.5)) * (_1684 - 2.0)) + vec2(1.0)) / vec2(_1684)) * _1678)) / _1681, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1733), _1722) + ((((((_1743 * 0.5) + vec2(0.5)) * (_1734 - 2.0)) + vec2(1.0)) / vec2(_1734)) * _1733)) / _1681, 0.0).xyz, vec3(_1674 - _1676));
        }
        else
        {
            vec3 _1670;
            do
            {
                if (bakedRange > 0.0)
                {
                    vec3 _1630 = _1610 * _1610;
                    _1670 = (((ambientCube[int(_1610.x < 0.0)] * _1630.x) + (ambientCube[(_1610.y < 0.0) ? 3 : 2] * _1630.y)) + (ambientCube[(_1610.z < 0.0) ? 5 : 4] * _1630.z)).xyz;
                    break;
                }
                float _1659 = _1610.y;
                _1670 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1659, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1606, _1607, _1659)));
                break;
            } while(false);
            _1765 = _1670;
        }
        vec3 _1981;
        if (distanceScale.x != 0.0)
        {
            vec3 _1772 = pass_TEXCOORD0.xyz + (_1602 * 0.0500000007450580596923828125);
            float _1774 = 0.3499999940395355224609375 + (0.02999999932944774627685546875 * _400);
            vec2 _1935;
            bool _1936;
            float _1937;
            do
            {
                float _1779;
                float _1784;
                vec2 _1928;
                bool _1929;
                float _1930;
                vec2 _1931;
                bool _1932;
                float _1933;
                float _1778 = _400;
                int _1781 = 1;
                float _1783 = 0.0;
                for (;;)
                {
                    if (_1781 <= 14)
                    {
                        float _1788 = float(_1781);
                        _1784 = (_1788 * 4.285714626312255859375) * sqrt(_1788 * 0.071428574621677398681640625);
                        vec4 _1798 = toClip * vec4(_1772 + (_1602 * _1784), 1.0);
                        _1779 = max(_1798.w, 0.00999999977648258209228515625);
                        vec2 _1812 = vec3(gl_FragCoord.xy + (((_1798.xy / vec2(_1779)) - _824) * sceneSpan.zw), _1779).xy;
                        bool _1823;
                        if (all(greaterThan(_1812, sceneEnds.xy)))
                        {
                            _1823 = all(lessThan(_1812, sceneEnds.zw));
                        }
                        else
                        {
                            _1823 = false;
                        }
                        if (!_1823)
                        {
                            _1928 = _296;
                            _1929 = _295;
                            _1930 = _294;
                            _1931 = gl_FragCoord.xy;
                            _1932 = false;
                            _1933 = 0.0;
                            break;
                        }
                        float _1842 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_1812 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                        bool _1847;
                        if (_1842 < _1779)
                        {
                            _1847 = _1842 > _400;
                        }
                        else
                        {
                            _1847 = false;
                        }
                        bool _1853;
                        if (_1847)
                        {
                            _1853 = _1842 > (min(_1779, _1778) - _1774);
                        }
                        else
                        {
                            _1853 = false;
                        }
                        if (_1853)
                        {
                            float _1860;
                            _1860 = _1784;
                            float _1858;
                            float _1861;
                            float _1857 = _1783;
                            int _1862 = 0;
                            for (; _1862 < 4; _1857 = _1858, _1860 = _1861, _1862++)
                            {
                                float _1868 = 0.5 * (_1857 + _1860);
                                vec4 _1875 = toClip * vec4(_1772 + (_1602 * _1868), 1.0);
                                float _1877 = max(_1875.w, 0.00999999977648258209228515625);
                                float _1897 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_1875.xy / vec2(_1877)) - _824) * sceneSpan.zw), _1877).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                                bool _1902;
                                if (_1897 < _1877)
                                {
                                    _1902 = _1897 > _400;
                                }
                                else
                                {
                                    _1902 = false;
                                }
                                _1861 = _1902 ? _1868 : _1860;
                                _1858 = _1902 ? _1857 : _1868;
                            }
                            vec4 _1909 = toClip * vec4(_1772 + (_1602 * _1860), 1.0);
                            float _1911 = max(_1909.w, 0.00999999977648258209228515625);
                            vec2 _1921 = vec3(gl_FragCoord.xy + (((_1909.xy / vec2(_1911)) - _824) * sceneSpan.zw), _1911).xy;
                            float _1927 = clamp(2.0 - ((2.0 * (min(_1779, _1778) - _1842)) / _1774), 0.0, 1.0);
                            _1928 = _1921;
                            _1929 = true;
                            _1930 = _1927;
                            _1931 = _1921;
                            _1932 = true;
                            _1933 = _1927;
                            break;
                        }
                        _1778 = _1779;
                        _1781++;
                        _1783 = _1784;
                        continue;
                    }
                    else
                    {
                        _1928 = _296;
                        _1929 = _295;
                        _1930 = _294;
                        _1931 = gl_FragCoord.xy;
                        _1932 = false;
                        _1933 = 0.0;
                        break;
                    }
                }
                if (_1932)
                {
                    _1935 = _1928;
                    _1936 = _1929;
                    _1937 = _1930;
                    break;
                }
                _1935 = _1931;
                _1936 = _1932;
                _1937 = _1933;
                break;
            } while(false);
            vec3 _1980;
            if (_1936)
            {
                vec2 _1951 = min(_1935 - sceneEnds.xy, sceneEnds.zw - _1935) / abs(sceneSpan.zw);
                vec3 _1959 = textureLod(texture0, clamp(_1935, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
                _1980 = mix(_1765, mix(_1959 * vec3(0.077399380505084991455078125), pow(max((_1959 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _1959)) / vec3(max(exposure, 9.9999997473787516355514526367188e-05)), vec3(clamp(min(_1951.x, _1951.y) * 8.0, 0.0, 1.0) * _1937));
            }
            else
            {
                _1980 = _1765;
            }
            _1981 = _1980;
        }
        else
        {
            _1981 = _1765;
        }
        float _1983 = 0.04500000178813934326171875 + (_805 * 0.449999988079071044921875);
        float _1987 = _1983 * _1983;
        _2002 = (_1981 + ((sunColor * min(exp(((-2.0) * (1.0 - dot(_1602, _827))) / _1987) / _1987, 40.0 / (1.0 + ((0.0199999995529651641845703125 * _370) * _370)))) * _1541)) * ((1.0 - _1579) * 1.769999980926513671875);
    }
    else
    {
        _2002 = vec3(0.0);
    }
    vec3 _2411;
    if (_1579 > 0.004999999888241291046142578125)
    {
        vec3 _2007 = reflect(-_372, _818);
        vec3 _2014 = normalize(vec3(_2007.x, (-0.00999999977648258209228515625) - abs(_2007.y), _2007.z));
        float _2015 = _2014.y;
        float _2019 = min(pass_TEXCOORD0.w / max(-_2015, 0.0500000007450580596923828125), 25.0);
        bool _2022 = distanceScale.x != 0.0;
        vec3 _2242;
        float _2243;
        float _2244;
        if (_2022)
        {
            vec3 _2026 = pass_TEXCOORD0.xyz + (_2014 * 0.0199999995529651641845703125);
            float _2029 = min((_2019 * 1.5) + 0.5, 25.0);
            float _2031 = 0.60000002384185791015625 + (0.0500000007450580596923828125 * _400);
            vec2 _2194;
            float _2195;
            bool _2196;
            float _2197;
            do
            {
                float _2036;
                float _2041;
                vec2 _2185;
                float _2186;
                bool _2187;
                float _2188;
                vec2 _2189;
                float _2190;
                bool _2191;
                float _2192;
                float _2035 = _400;
                int _2038 = 1;
                float _2040 = 0.0;
                for (;;)
                {
                    if (_2038 <= 14)
                    {
                        float _2046 = float(_2038) * 0.071428574621677398681640625;
                        _2041 = (_2029 * _2046) * sqrt(_2046);
                        vec4 _2055 = toClip * vec4(_2026 + (_2014 * _2041), 1.0);
                        _2036 = max(_2055.w, 0.00999999977648258209228515625);
                        vec2 _2069 = vec3(gl_FragCoord.xy + (((_2055.xy / vec2(_2036)) - _824) * sceneSpan.zw), _2036).xy;
                        bool _2080;
                        if (all(greaterThan(_2069, sceneEnds.xy)))
                        {
                            _2080 = all(lessThan(_2069, sceneEnds.zw));
                        }
                        else
                        {
                            _2080 = false;
                        }
                        if (!_2080)
                        {
                            _2185 = _296;
                            _2186 = _294;
                            _2187 = _295;
                            _2188 = _294;
                            _2189 = gl_FragCoord.xy;
                            _2190 = _2029;
                            _2191 = false;
                            _2192 = 0.0;
                            break;
                        }
                        float _2099 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_2069 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                        bool _2104;
                        if (_2099 < _2036)
                        {
                            _2104 = _2099 > 0.0;
                        }
                        else
                        {
                            _2104 = false;
                        }
                        bool _2110;
                        if (_2104)
                        {
                            _2110 = _2099 > (min(_2036, _2035) - _2031);
                        }
                        else
                        {
                            _2110 = false;
                        }
                        if (_2110)
                        {
                            float _2117;
                            _2117 = _2041;
                            float _2115;
                            float _2118;
                            float _2114 = _2040;
                            int _2119 = 0;
                            for (; _2119 < 4; _2114 = _2115, _2117 = _2118, _2119++)
                            {
                                float _2125 = 0.5 * (_2114 + _2117);
                                vec4 _2132 = toClip * vec4(_2026 + (_2014 * _2125), 1.0);
                                float _2134 = max(_2132.w, 0.00999999977648258209228515625);
                                float _2154 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_2132.xy / vec2(_2134)) - _824) * sceneSpan.zw), _2134).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                                bool _2159;
                                if (_2154 < _2134)
                                {
                                    _2159 = _2154 > 0.0;
                                }
                                else
                                {
                                    _2159 = false;
                                }
                                _2118 = _2159 ? _2125 : _2117;
                                _2115 = _2159 ? _2114 : _2125;
                            }
                            vec4 _2166 = toClip * vec4(_2026 + (_2014 * _2117), 1.0);
                            float _2168 = max(_2166.w, 0.00999999977648258209228515625);
                            vec2 _2178 = vec3(gl_FragCoord.xy + (((_2166.xy / vec2(_2168)) - _824) * sceneSpan.zw), _2168).xy;
                            float _2184 = clamp(2.0 - ((2.0 * (min(_2036, _2035) - _2099)) / _2031), 0.0, 1.0);
                            _2185 = _2178;
                            _2186 = _2117;
                            _2187 = true;
                            _2188 = _2184;
                            _2189 = _2178;
                            _2190 = _2117;
                            _2191 = true;
                            _2192 = _2184;
                            break;
                        }
                        _2035 = _2036;
                        _2038++;
                        _2040 = _2041;
                        continue;
                    }
                    else
                    {
                        _2185 = _296;
                        _2186 = _294;
                        _2187 = _295;
                        _2188 = _294;
                        _2189 = gl_FragCoord.xy;
                        _2190 = _2029;
                        _2191 = false;
                        _2192 = 0.0;
                        break;
                    }
                }
                if (_2191)
                {
                    _2194 = _2185;
                    _2195 = _2186;
                    _2196 = _2187;
                    _2197 = _2188;
                    break;
                }
                _2194 = _2189;
                _2195 = _2190;
                _2196 = _2191;
                _2197 = _2192;
                break;
            } while(false);
            vec3 _2239;
            float _2240;
            float _2241;
            if (_2196)
            {
                vec2 _2211 = min(_2194 - sceneEnds.xy, sceneEnds.zw - _2194) / abs(sceneSpan.zw);
                float _2217 = clamp(min(_2211.x, _2211.y) * 8.0, 0.0, 1.0) * _2197;
                vec3 _2225 = textureLod(texture0, clamp(_2194, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
                _2239 = mix(_2225 * vec3(0.077399380505084991455078125), pow(max((_2225 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _2225)) / vec3(max(exposure, 9.9999997473787516355514526367188e-05));
                _2240 = _2217;
                _2241 = mix(_2019, _2195, _2217);
            }
            else
            {
                _2239 = vec3(0.0);
                _2240 = 0.0;
                _2241 = _2019;
            }
            _2242 = _2239;
            _2243 = _2240;
            _2244 = _2241;
        }
        else
        {
            _2242 = vec3(0.0);
            _2243 = 0.0;
            _2244 = _2019;
        }
        vec3 _2255 = -lookTakes;
        vec3 _2257 = exp(_2255 * _2244);
        float _2259 = max(max((_2015 * min(_2244, 1.0 / max(lookTakes.y, 0.00999999977648258209228515625))) * (-0.5), 0.0), 0.0);
        float _2275 = _827.y;
        float _2301 = inversesqrt(max(1.15999996662139892578125 - (0.800000011920928955078125 * dot(_2014, -refract(-vec3(_827.x, max(_2275, 0.0500000007450580596923828125), _827.z), vec3(0.0, 1.0, 0.0), 0.750187575817108154296875))), 9.9999997473787516355514526367188e-05));
        vec3 _2309 = vec3(1.0) - _2257;
        vec3 _2310 = (waterColor * ((((ambientCube[2] * 1.0).xyz * (0.89999997615814208984375 * exp(0.89999997615814208984375 * (1.0 + _2015)))) * exp((lookTakes * (-1.2000000476837158203125)) * _2259)) + ((sunColor * exp((_2255 * _2259) / vec3(max(sqrt(1.0 - ((1.0 - (sunDirection.y * sunDirection.y)) * 0.562781393527984619140625)), 0.5)))) * ((clamp(_2275, 0.0, 1.0) * 0.5) * (((2.743999958038330078125 * _2301) * _2301) * _2301))))) * _2309;
        vec3 _2312 = _2310 / max(_2309, vec3(0.0500000007450580596923828125));
        vec3 _2404;
        if ((_2243 < 1.0) ? _2022 : false)
        {
            vec4 _2323 = toClip * vec4(pass_TEXCOORD0.xyz + (_2014 * _2244), 1.0);
            float _2325 = max(_2323.w, 0.00999999977648258209228515625);
            vec2 _2355 = sceneEnds.xy + (abs((fract(((vec3(gl_FragCoord.xy + (((_2323.xy / vec2(_2325)) - _824) * sceneSpan.zw), _2325).xy - sceneEnds.xy) / ((abs(sceneSpan.zw) * 2.0) * 2.0)) + vec2(0.5)) * 2.0) - vec2(1.0)) * (sceneEnds.zw - sceneEnds.xy));
            vec3 _2389 = textureLod(texture0, clamp(_2355, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
            _2404 = mix(_2312, mix(_2389 * vec3(0.077399380505084991455078125), pow(max((_2389 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _2389)) / vec3(max(exposure, 9.9999997473787516355514526367188e-05)), vec3(clamp(1.0 - (abs((distanceScale.x / max(distanceScale.y - textureLod(texture1, (_2355 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07)) - _2325) / (1.2000000476837158203125 * _2325)), 0.0, 1.0) * clamp((_2325 * 2.0) - 0.20000000298023223876953125, 0.0, 1.0)));
        }
        else
        {
            _2404 = _2312;
        }
        _2411 = _2002 + ((_2310 + (_2257 * mix(_2404, _2242, vec3(_2243)))) * _1579);
    }
    else
    {
        _2411 = _2002;
    }
    vec2 _2414 = dFdx(pass_TEXCOORD0.xz);
    vec2 _2415 = dFdy(pass_TEXCOORD0.xz);
    float _2417 = max(length(_520), 0.00999999977648258209228515625);
    float _2425 = (min(3.8399998629756737500429153442383e-06 * pow(_2417, 3.4100000858306884765625), 0.2199999988079071044921875) * capMoves.w) * smoothstep(0.300000011920928955078125, 1.5, pass_TEXCOORD0.w);
    vec2 _2427 = _520 / vec2(_2417);
    vec2 _2431 = pass_TEXCOORD0.xz - capMoves.xy;
    float _2433 = clamp(_2425 * 14.28571414947509765625, 0.0, 1.0);
    float _2440 = clamp((sqrt(length(_2414) * length(_2415)) * 1.60000002384185791015625) - 0.4000000059604644775390625, 0.0, 1.0);
    bool _2444;
    if (_448)
    {
        _2444 = _2425 >= 0.0003000000142492353916168212890625;
    }
    else
    {
        _2444 = false;
    }
    bool _2448;
    if (_2444)
    {
        _2448 = _2440 < 1.0;
    }
    else
    {
        _2448 = false;
    }
    float _2936;
    if (_2448)
    {
        vec4 _2455 = textureGrad(texture3, _2431 * 0.12999999523162841796875, _2414 * 0.12999999523162841796875, _2415 * 0.12999999523162841796875);
        vec4 _2464 = textureGrad(texture3, (_2431.yx * 0.4099999964237213134765625) + vec2(0.300000011920928955078125), _2414.yx * 0.4099999964237213134765625, _2415.yx * 0.4099999964237213134765625);
        float _2465 = _2455.x;
        float _2466 = _2464.x;
        vec2 _2473 = ((vec2(_2465, _2466) - vec2(0.4199999868869781494140625)) * 0.60000002384185791015625) + ((vec2(_2466, _2465) - vec2(0.4199999868869781494140625)) * vec2(0.300000011920928955078125, -0.300000011920928955078125));
        float _2474 = _2431.x;
        float _2476 = _2431.y;
        float _2483 = _2427.x;
        float _2485 = _2427.y;
        float _2487 = (_2483 * 0.800000011920928955078125) - (_2485 * 0.60000002384185791015625);
        float _2490 = (_2483 * 0.60000002384185791015625) + (_2485 * 0.800000011920928955078125);
        vec2 _2493 = (_2431 + _2473) * vec2(0.25);
        vec2 _2494 = floor(_2493);
        vec2 _2498 = _2494 - (floor(_2494 * vec2(0.00390625)) * 256.0);
        float _2502 = _2498.x;
        vec3 _2506 = fract(vec3(_2502, _2498.y, 1.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2511 = _2506 + vec3(dot(_2506, _2506.yxz + vec3(33.3300018310546875)));
        float _2519 = (capMoves.z * 0.25) + fract((_2511.xxy + _2511.yxx) * _2511.zyx).x;
        float _2520 = fract(_2519);
        float _2521 = floor(_2519);
        vec3 _2526 = fract(vec3(_2502, _2498.y, 8.0 + (_2521 - 256.0 * trunc(_2521 / 256.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2531 = _2526 + vec3(dot(_2526, _2526.yxz + vec3(33.3300018310546875)));
        vec3 _2537 = fract((_2531.xxy + _2531.yxx) * _2531.zyx);
        vec3 _2541 = fract(((_2537 * 91.0) + vec3(1.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2546 = _2541 + vec3(dot(_2541, _2541.yxz + vec3(33.3300018310546875)));
        vec3 _2552 = fract((_2546.xxy + _2546.yxx) * _2546.zyx);
        float _2556 = (0.300000011920928955078125 * _2433) + 0.0199999995529651641845703125;
        float _2563 = mix(0.449999988079071044921875, 1.0, _2552.x);
        float _2565 = _2552.y - 0.5;
        vec2 _2567 = vec2(-_2485, _2483);
        vec2 _2570 = normalize(_2427 + (_2567 * _2565));
        vec2 _2577 = (((_2493 - _2494) - vec2(0.5)) - ((_2537.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 4.0;
        float _2584 = dot(_2577, vec2(-_2570.y, _2570.x)) / (1.2799999713897705078125 * _2563);
        float _2589 = (1.440000057220458984375 * _2563) * (1.0 - exp(_2520 * (-6.0)));
        float _2599 = dot(_2577, _2570) + ((4.0 * _2563) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2584) * _2565)) + ((0.0500000007450580596923828125 * _2584) * _2584)));
        vec2 _2628 = (vec2((_2474 * 0.800000011920928955078125) - (_2476 * 0.60000002384185791015625), (_2474 * 0.60000002384185791015625) + (_2476 * 0.800000011920928955078125)) + (_2473 * 0.800000011920928955078125)) * vec2(0.3125);
        vec2 _2629 = floor(_2628);
        vec2 _2633 = _2629 - (floor(_2629 * vec2(0.00312500004656612873077392578125)) * 320.0);
        float _2635 = _2633.x;
        vec3 _2639 = fract(vec3(_2635, _2633.y, 2.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2644 = _2639 + vec3(dot(_2639, _2639.yxz + vec3(33.3300018310546875)));
        float _2652 = (capMoves.z * 0.3125) + fract((_2644.xxy + _2644.yxx) * _2644.zyx).x;
        float _2653 = fract(_2652);
        float _2654 = floor(_2652);
        vec3 _2659 = fract(vec3(_2635, _2633.y, 9.0 + (_2654 - 320.0 * trunc(_2654 / 320.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2664 = _2659 + vec3(dot(_2659, _2659.yxz + vec3(33.3300018310546875)));
        vec3 _2670 = fract((_2664.xxy + _2664.yxx) * _2664.zyx);
        vec3 _2674 = fract(((_2670 * 91.0) + vec3(2.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2679 = _2674 + vec3(dot(_2674, _2674.yxz + vec3(33.3300018310546875)));
        vec3 _2685 = fract((_2679.xxy + _2679.yxx) * _2679.zyx);
        float _2694 = mix(0.449999988079071044921875, 1.0, _2685.x);
        float _2696 = _2685.y - 0.5;
        vec2 _2701 = normalize(vec2(_2487, _2490) + (vec2(-_2490, _2487) * _2696));
        vec2 _2708 = (((_2628 - _2629) - vec2(0.5)) - ((_2670.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 3.2000000476837158203125;
        float _2715 = dot(_2708, vec2(-_2701.y, _2701.x)) / (1.02400004863739013671875 * _2694);
        float _2720 = (1.15200006961822509765625 * _2694) * (1.0 - exp(_2653 * (-6.0)));
        float _2730 = dot(_2708, _2701) + ((3.2000000476837158203125 * _2694) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2715) * _2696)) + ((0.0500000007450580596923828125 * _2715) * _2715)));
        float _2761 = _2433 * _2433;
        vec2 _2762 = ((_2431 + vec2(1.7000000476837158203125)) + (_2473 * 1.60000002384185791015625)) * vec2(0.125);
        vec2 _2763 = floor(_2762);
        vec2 _2767 = _2763 - (floor(_2763 * vec2(0.0078125)) * 128.0);
        float _2769 = _2767.x;
        vec3 _2773 = fract(vec3(_2769, _2767.y, 3.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2778 = _2773 + vec3(dot(_2773, _2773.yxz + vec3(33.3300018310546875)));
        float _2786 = (capMoves.z * 0.15625) + fract((_2778.xxy + _2778.yxx) * _2778.zyx).x;
        float _2787 = fract(_2786);
        float _2788 = floor(_2786);
        vec3 _2793 = fract(vec3(_2769, _2767.y, 10.0 + (_2788 - 160.0 * trunc(_2788 / 160.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2798 = _2793 + vec3(dot(_2793, _2793.yxz + vec3(33.3300018310546875)));
        vec3 _2804 = fract((_2798.xxy + _2798.yxx) * _2798.zyx);
        vec3 _2808 = fract(((_2804 * 91.0) + vec3(3.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2813 = _2808 + vec3(dot(_2808, _2808.yxz + vec3(33.3300018310546875)));
        vec3 _2819 = fract((_2813.xxy + _2813.yxx) * _2813.zyx);
        float _2830 = mix(0.449999988079071044921875, 1.0, _2819.x);
        float _2832 = _2819.y - 0.5;
        vec2 _2835 = normalize(_2427 + (_2567 * _2832));
        vec2 _2842 = (((_2762 - _2763) - vec2(0.5)) - ((_2804.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 8.0;
        float _2849 = dot(_2842, vec2(-_2835.y, _2835.x)) / (2.559999942779541015625 * _2830);
        float _2854 = (2.88000011444091796875 * _2830) * (1.0 - exp(_2787 * (-6.0)));
        float _2864 = dot(_2842, _2835) + ((8.0 * _2830) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2849) * _2832)) + ((0.0500000007450580596923828125 * _2849) * _2849)));
        float _2891 = max(max((((((clamp((_2433 - _2537.z) / _2556, 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2552.z)) * ((clamp((_2589 - _2599) / (_2563 * 0.16000001132488250732421875), 0.0, 1.0) * clamp((_2599 / (0.4000000059604644775390625 * _2563)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2599 / max(_2589, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2584)), 0.0, 1.0)) * clamp(_2520 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2520), (((((clamp((_2433 - _2670.z) / _2556, 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2685.z)) * ((clamp((_2720 - _2730) / (_2694 * 0.12800000607967376708984375), 0.0, 1.0) * clamp((_2730 / (0.3200000226497650146484375 * _2694)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2730 / max(_2720, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2715)), 0.0, 1.0)) * clamp(_2653 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2653)), (((((clamp((_2761 - _2804.z) / ((0.300000011920928955078125 * _2761) + 0.0199999995529651641845703125), 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2819.z)) * ((clamp((_2854 - _2864) / (_2830 * 0.3200000226497650146484375), 0.0, 1.0) * clamp((_2864 / (0.800000011920928955078125 * _2830)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2864 / max(_2854, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2849)), 0.0, 1.0)) * clamp(_2787 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2787));
        vec2 _2901 = vec2(-capLines.y, capLines.x);
        _2936 = max(_2891, (clamp((((capCover * capMoves.w) * clamp(_2425 * 100.0, 0.0, 1.0)) - 0.0199999995529651641845703125) * 12.0, 0.0, 1.0) * clamp((textureGrad(texture3, vec2(dot(_2431, capLines) * 0.039999999105930328369140625, (dot(_2431, _2901) * 0.3300000131130218505859375) + ((_2465 - 0.4199999868869781494140625) * 0.25)), vec2(dot(_2414, capLines) * 0.039999999105930328369140625, dot(_2414, _2901) * 0.3300000131130218505859375), vec2(dot(_2415, capLines) * 0.039999999105930328369140625, dot(_2415, _2901) * 0.3300000131130218505859375)).x * 2.2000000476837158203125) - 0.75, 0.0, 1.0)) * 0.800000011920928955078125);
    }
    else
    {
        _2936 = 0.0;
    }
    float _2944;
    if (_2444)
    {
        _2944 = (_2425 * _2440) * 1.5;
    }
    else
    {
        _2944 = 0.0;
    }
    float _2947 = 1.0 - pass_TEXCOORD2.x;
    float _2953;
    if (_2947 > 0.01200000010430812835693359375)
    {
        _2953 = _2947 * 1.14999997615814208984375;
    }
    else
    {
        _2953 = 0.0;
    }
    float _2954 = max(_2953, _2936 * (1.0 - _2440));
    bool _2959;
    if (_2954 <= 0.0)
    {
        _2959 = _2944 > 0.0;
    }
    else
    {
        _2959 = true;
    }
    vec3 _3143;
    if (_2959)
    {
        vec2 _2966 = (_546 + (vec2(0.37000000476837158203125, 0.709999978542327880859375) * _547)) * vec2(0.58823525905609130859375);
        vec2 _2970 = ((_551 + (vec2(0.589999973773956298828125, 0.23000000417232513427734375) * _553)) + vec2(0.800000011920928955078125)) * vec2(0.58823525905609130859375);
        vec4 _2972 = texture(texture3, _2966);
        vec4 _2974 = texture(texture3, _2970);
        float _2984 = 0.4199999868869781494140625 + ((mix(_2972.x, _2974.x, _544) - 0.4199999868869781494140625) * inversesqrt((_544 * _544) + (_626 * _626)));
        bool _2985 = _544 > 0.5;
        float _3072;
        if (_2985)
        {
            vec2 _3032 = dFdx(pass_TEXCOORD0.xz);
            vec2 _3033 = dFdy(pass_TEXCOORD0.xz);
            float _3034 = _3032.x;
            float _3035 = _3033.y;
            float _3037 = _3032.y;
            float _3038 = _3033.x;
            float _3040 = (_3034 * _3035) - (_3037 * _3038);
            vec2 _3049 = vec2((abs(_3040) > 9.9999999600419720025001879548654e-13) ? _3040 : 9.9999999600419720025001879548654e-13);
            vec2 _3050 = ((dFdx(_2970) * _3035) - (dFdy(_2970) * _3037)) / _3049;
            vec2 _3056 = ((dFdy(_2970) * _3034) - (dFdx(_2970) * _3038)) / _3049;
            _3072 = smoothstep(0.25, 0.75, (2.0 * abs((_3050.x * _3056.y) - (_3050.y * _3056.x))) / max(dot(_3050, _3050) + dot(_3056, _3056), 9.9999999747524270787835121154785e-07));
        }
        else
        {
            vec2 _2992 = dFdx(pass_TEXCOORD0.xz);
            vec2 _2993 = dFdy(pass_TEXCOORD0.xz);
            float _2994 = _2992.x;
            float _2995 = _2993.y;
            float _2997 = _2992.y;
            float _2998 = _2993.x;
            float _3000 = (_2994 * _2995) - (_2997 * _2998);
            vec2 _3009 = vec2((abs(_3000) > 9.9999999600419720025001879548654e-13) ? _3000 : 9.9999999600419720025001879548654e-13);
            vec2 _3010 = ((dFdx(_2966) * _2995) - (dFdy(_2966) * _2997)) / _3009;
            vec2 _3016 = ((dFdy(_2966) * _2994) - (dFdx(_2966) * _2998)) / _3009;
            _3072 = smoothstep(0.25, 0.75, (2.0 * abs((_3010.x * _3016.y) - (_3010.y * _3016.x))) / max(dot(_3010, _3010) + dot(_3016, _3016), 9.9999999747524270787835121154785e-07));
        }
        vec4 _3074 = mix(vec4(0.0, 0.60000002384185791015625, 0.5, 0.5), mix(_2972, _2974, vec4(float(_2985))), vec4(_3072));
        float _3095 = (_2954 * mix(1.0, 0.449999988079071044921875 + (1.2999999523162841796875 * texture(texture3, vec2((pass_TEXCOORD0.x * 0.800000011920928955078125) - (pass_TEXCOORD0.z * 0.60000002384185791015625), (pass_TEXCOORD0.x * 0.60000002384185791015625) + (pass_TEXCOORD0.z * 0.800000011920928955078125)) * 0.1369999945163726806640625).x), clamp(1.60000002384185791015625 - _2954, 0.0, 1.0))) + (0.0599999986588954925537109375 * clamp(_2954 * 2.0, 0.0, 1.0));
        float _3100 = max(length(dFdx(pass_TEXCOORD0.xz)), length(dFdy(pass_TEXCOORD0.xz)));
        float _3117 = _3074.y;
        float _3119 = clamp((_3095 - _2984) + 0.20000000298023223876953125, 0.0, 1.0) * mix(0.699999988079071044921875, 1.0, _3117);
        _3143 = mix(_2411, ((ambientCube[2] * 1.0).xyz + (sunColor * (_1541 * clamp(_827.y, 0.0, 1.0)))) * mix(0.60000002384185791015625, 0.25, _3119), vec3(mix((smoothstep(_2984, _2984 + ((mix(0.2199999988079071044921875, 0.119999997317790985107421875, clamp(_2954, 0.0, 1.0)) + (0.4000000059604644775390625 * clamp(_3100 * 12.0, 0.0, 1.0))) * 2.0), _3095) * clamp((_2954 * 6.0) - 0.20000000298023223876953125, 0.0, 1.0)) * mix((_3117 > 0.1500000059604644775390625) ? 1.0 : 0.3499999940395355224609375, 1.0, clamp((_3119 * 2.0) + (_3100 * 300.0), 0.0, 1.0)), 1.0, _2944) * 0.85000002384185791015625));
    }
    else
    {
        _3143 = _2411;
    }
    vec3 _3658;
    if (insidePlain > 0.5)
    {
        vec3 _3518 = _3143 * exposure;
        vec3 _3588;
        do
        {
            if (airHides.y <= 0.0)
            {
                _3588 = _3518;
                break;
            }
            float _3527 = max(length(_390), 0.001000000047497451305389404296875);
            float _3529 = dot(_390, sunDirection) / _3527;
            float _3532 = airAhead * airAhead;
            float _3538 = inversesqrt(max((1.0 + _3532) - ((2.0 * airAhead) * _3529), 9.9999997473787516355514526367188e-05));
            float _3565 = max((viewPos.y - airFloor) * airThinning, -4.0);
            float _3568 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
            float _3569 = _3568 - _3565;
            float _3583;
            if (abs(_3569) > 0.001000000047497451305389404296875)
            {
                _3583 = (exp(-_3565) - exp(-_3568)) / _3569;
            }
            else
            {
                _3583 = exp(-_3565);
            }
            _3588 = mix(((airEven * (1.0 + (_3529 * _3529))) + (airForward * ((((1.0 - _3532) * _3538) * _3538) * _3538))) + airAround, _3518, exp((-airHides) * (_3527 * _3583)));
            break;
        } while(false);
        vec3 _3657;
        do
        {
            if (fogThickness <= 0.0)
            {
                _3657 = _3588;
                break;
            }
            float _3600 = sqrt(dot(_390, _390) * dot(sunDirection.xz, sunDirection.xz));
            float _3609;
            if (_3600 > 9.9999997473787516355514526367188e-05)
            {
                _3609 = clamp(dot(_390.xz, sunDirection.xz) / _3600, 0.0, 1.0);
            }
            else
            {
                _3609 = 0.0;
            }
            float _3634 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
            float _3637 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
            float _3638 = _3637 - _3634;
            float _3652;
            if (abs(_3638) > 0.001000000047497451305389404296875)
            {
                _3652 = (exp(-_3634) - exp(-_3637)) / _3638;
            }
            else
            {
                _3652 = exp(-_3634);
            }
            _3657 = mix(mix(fogColor, fogSunColor, vec3(_3609)) + (fogGlow * pow(clamp(dot(normalize(_390), sunDirection), 0.0, 1.0), 12.0)), _3588, vec3(exp(((-fogThickness) * length(_390)) * _3652)));
            break;
        } while(false);
        _3658 = _3657;
    }
    else
    {
        vec3 _3148 = -_372;
        float _3158 = max(min(lookTakes.x, min(lookTakes.y, lookTakes.z)), 0.001000000047497451305389404296875);
        float _3162 = 1.0 - exp((-_3158) * min(_370, 60.0));
        float _3164 = _827.y;
        vec3 _3167 = vec3(_827.x, max(_3164, 0.0500000007450580596923828125), _827.z);
        vec3 _3170 = refract(-normalize(_3167), vec3(0.0, 1.0, 0.0), 0.750187575817108154296875);
        float _3175 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
        vec2 _3180 = _3170.xz / vec2(_3170.y);
        float _3181 = _3148.y;
        float _3185 = length(_3148.xz - (_3180 * _3181)) * 204.8000030517578125;
        bool _3191;
        if (_831)
        {
            _3191 = sunDirection.y > 0.0;
        }
        else
        {
            _3191 = false;
        }
        vec3 _3193;
        vec3 _3196;
        vec3 _3198;
        _3193 = vec3(0.0);
        _3196 = vec3(0.0);
        _3198 = vec3(0.0);
        vec3 _3194;
        vec3 _3197;
        vec3 _3199;
        for (int _3200 = 0; _3200 < 14; _3193 = _3194, _3196 = _3197, _3198 = _3199, _3200++)
        {
            float _3209 = 1.0 - (((float(_3200) + _3175) * 0.071428574621677398681640625) * _3162);
            float _3212 = (-log(_3209)) / _3158;
            vec3 _3227 = exp((-(lookTakes - vec3(_3158))) * _3212);
            vec3 _3229 = viewPos + (_3148 * _3212);
            vec2 _3230 = _3229.xz;
            vec2 _3237 = (_3230 - waterLightPlace.xy) * waterLightPlace.z;
            vec4 _3242 = textureLod(waterLightMap, clamp(_3237, vec2(0.0), vec2(1.0)), 0.0);
            bool _3250;
            if (waterLightPlace.z > 0.0)
            {
                _3250 = all(lessThan(abs(_3237 - vec2(0.5)), vec2(0.499000012874603271484375)));
            }
            else
            {
                _3250 = false;
            }
            bool _3255;
            if (_3250)
            {
                _3255 = _3242.w > 0.5;
            }
            else
            {
                _3255 = false;
            }
            float _3270;
            if (_3255)
            {
                _3270 = (_3242.y / _3242.w) + waterLightPlace.w;
            }
            else
            {
                _3270 = insideLevel.x + clamp(dot(_3230 - viewPos.xz, insideLevel.yz), -0.300000011920928955078125, 0.300000011920928955078125);
            }
            float _3271 = _3229.y;
            float _3273 = max(_3270 - _3271, 0.0);
            float _3275 = max(_3273, 0.0);
            _3199 = _3198 + (_3227 * exp((lookTakes * (-1.2000000476837158203125)) * _3275));
            vec3 _3471;
            if (_3191)
            {
                vec2 _3297 = _3230 + (_3180 * _3273);
                vec4 _3310 = textureLod(waterPatternMap, _3297 * vec2(0.4000000059604644775390625), max(2.5, log2(max(_3185 * (_3162 / ((14.0 * _3158) * _3209)), 1.0)) - 1.0));
                float _3313 = log2(max(_3273, 0.001000000047497451305389404296875) * 8.3333339691162109375);
                float _3314 = _3313 * 0.666666686534881591796875;
                vec4 _3339 = lightViewProj * vec4(_3229.x, _3271, _3229.z, 1.0);
                vec3 _3345 = ((_3339.xyz / vec3(_3339.w)) * 0.5) + vec3(0.5);
                bool _3353;
                if (shadowsEnabled != 0)
                {
                    _3353 = _3345.z <= 1.0;
                }
                else
                {
                    _3353 = false;
                }
                vec3 _3355;
                _3355 = vec3(-1.0);
                vec3 _3356;
                for (int _3358 = 3; _3358 >= 0; _3355 = _3356, _3358--)
                {
                    vec2 _3372 = (((_3345.xy - vec2(0.5)) * shadowAreas[_3358].x) + vec2(0.5)) + shadowAreas[_3358].yz;
                    vec2 _3374 = abs(_3372 - vec2(0.5));
                    bool _3380;
                    if (_3353)
                    {
                        _3380 = _3358 < shadowCount;
                    }
                    else
                    {
                        _3380 = false;
                    }
                    bool _3391;
                    if (_3380)
                    {
                        _3391 = max(_3374.x, _3374.y) < (0.5 - (2.0 * shadowTexel));
                    }
                    else
                    {
                        _3391 = false;
                    }
                    if (_3391)
                    {
                        _3356 = vec3((vec2(float(_3358 - 2 * (_3358 / 2)), float(_3358 / 2)) + _3372) * shadowSpace, _3345.z);
                    }
                    else
                    {
                        _3356 = _3355;
                    }
                }
                float _3459;
                do
                {
                    if (cloudShadePlace.z <= 0.0)
                    {
                        _3459 = 1.0;
                        break;
                    }
                    vec2 _3436 = ((_3230 - (cloudShadeLook.xy * (_3271 - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
                    vec2 _3438 = abs(_3436 - vec2(0.5));
                    _3459 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _3436, 0.0).x, clamp((0.5 - max(_3438.x, _3438.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((_3271 - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
                    break;
                } while(false);
                _3471 = (_3227 * exp(((-lookTakes) * _3275) / vec3(max(sqrt(1.0 - ((1.0 - (sunDirection.y * sunDirection.y)) * 0.562781393527984619140625)), 0.5)))) * (((((_3355.x < 0.0) ? 1.0 : textureLod(shadowMap, vec3(max(_3355.xy, vec2(0.0)), _3355.z), 0.0)) * _3459) * mix(1.0, textureLod(waterLightMap, clamp((_3297 - waterLightPlace.xy) * waterLightPlace.z, vec2(0.0), vec2(1.0)), 0.0).x, clamp(_3273 * 10.0, 0.0, 1.0))) * max(mix(1.0, (dot(_3310, clamp(vec4(1.0) - abs(vec4(_3314) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_3314 - 3.0, 0.0, 1.0) * _3310.w)) + (clamp(_3313 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _3310.x, clamp(_3273 * 8.3333339691162109375, 0.0, 1.0))), waterPattern), 0.0));
            }
            else
            {
                _3471 = vec3(0.0);
            }
            _3194 = _3193 + _3471;
            _3197 = _3196 + _3227;
        }
        vec3 _3476 = exp((-lookTakes) * _370);
        float _3501 = inversesqrt(max(1.15999996662139892578125 - (0.800000011920928955078125 * dot(_3148, -refract(-_3167, vec3(0.0, 1.0, 0.0), 0.750187575817108154296875))), 9.9999997473787516355514526367188e-05));
        _3658 = ((_3143 * _3476) + ((waterColor * ((((ambientCube[2] * 1.0).xyz * (0.89999997615814208984375 * exp(0.89999997615814208984375 * (1.0 + _3181)))) * (_3198 / _3196)) + ((sunColor * (_3193 / _3196)) * ((clamp(_3164, 0.0, 1.0) * 0.5) * (((2.743999958038330078125 * _3501) * _3501) * _3501))))) * (vec3(1.0) - _3476))) * exposure;
    }
    vec3 _3696;
    if (isUnbounded != 0)
    {
        _3696 = _3658;
    }
    else
    {
        vec3 _3695;
        do
        {
            float _3671 = max(_3658.x, max(_3658.y, _3658.z));
            if (_3671 < 0.7599999904632568359375)
            {
                _3695 = _3658;
                break;
            }
            float _3677 = 1.0 - (0.0576000027358531951904296875 / (_3671 + (-0.519999980926513671875)));
            _3695 = mix(mix(vec3(_3677), (_3658 * _3677) / vec3(_3671), vec3(1.0 / ((0.1500000059604644775390625 * (_3671 - _3677)) + 1.0))), mix(_3658, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3658, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3658)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _3696 = _3695;
    }
    finalColor = vec4(max((pow(max(_3696, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), clamp(pass_TEXCOORD0.w * 249.9999847412109375, 0.0, 1.0));
}
