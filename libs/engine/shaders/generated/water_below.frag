// Made from water_below.frag.hlsl by tools/build_shaders.py; edit that file instead. 26391728c145ce44
float _295;
bool _296;
vec2 _297;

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
    vec3 _370 = viewPos - pass_TEXCOORD0.xyz;
    float _371 = length(_370);
    vec3 _373 = _370 / vec3(_371);
    vec3 _374 = normalize(pass_TEXCOORD1);
    bool _390;
    if (insidePlain < 0.5)
    {
        _390 = (_371 * min(lookTakes.x, min(lookTakes.y, lookTakes.z))) > 9.0;
    }
    else
    {
        _390 = false;
    }
    vec3 _391 = pass_TEXCOORD0.xyz - viewPos;
    vec4 _397 = vec4(pass_TEXCOORD0.xyz, 1.0);
    vec4 _400 = toClip * _397;
    float _401 = _400.w;
    vec3 _404 = _391 * (insideNearest / max(_401, insideNearest));
    bool _422;
    if ((viewPos.y + _404.y) < (insideLevel.x + clamp(dot(_404.xz, insideLevel.yz), -0.300000011920928955078125, 0.300000011920928955078125)))
    {
        _422 = _371 > 0.5;
    }
    else
    {
        _422 = false;
    }
    bool _436;
    if (insideNearest > 0.0)
    {
        bool _435;
        if (!_422)
        {
            bool _434;
            if (dot(_374, _373) < 0.0)
            {
                _434 = viewPos.y < pass_TEXCOORD0.y;
            }
            else
            {
                _434 = false;
            }
            _435 = _434;
        }
        else
        {
            _435 = true;
        }
        _436 = _435;
    }
    else
    {
        _436 = false;
    }
    bool _440;
    if (_436)
    {
        _440 = !_390;
    }
    else
    {
        _440 = false;
    }
    bool _442 = false;
    bool _443 = true;
    if (!_440)
    {
        discard;
    }
    bool _449 = capWind > 0.0;
    vec2 _521;
    if (_449)
    {
        vec2 _455;
        _455 = vec2(0.0);
        vec2 _456;
        for (int _458 = 0; _458 < 8; _455 = _456, _458++)
        {
            float _469 = dot(windWaves[_458].xy, pass_TEXCOORD0.xz) + windWaves[_458].z;
            float _471 = cos(_469);
            float _479;
            if (windWaves[_458].x > 0.0)
            {
                _479 = _471;
            }
            else
            {
                _479 = -_471;
            }
            _456 = _455 + (vec2(sin(_469), _479) * windWaves[_458].w);
        }
        vec3 _488;
        _488 = windBlow.xyz;
        for (int _491 = 0; _491 < 4; )
        {
            _488 = mix(_488, windHigher[_491].xyz, vec3(clamp((pass_TEXCOORD0.y - windSpans[_491].x) * windSpans[_491].y, 0.0, 1.0)));
            _491++;
            continue;
        }
        vec2 _508 = clamp(_455, vec2(-1.0), vec2(1.0)) * _488.z;
        _521 = (_488.xy * (1.0 + _508.x)) + (vec2(-_488.y, _488.x) * (_508.y * 0.3499999940395355224609375));
    }
    else
    {
        _521 = vec2(0.0);
    }
    float _533;
    if (_449)
    {
        _533 = sqrt((0.000600000028498470783233642578125 + (0.00511999987065792083740234375 * length(_521))) * 47.438327789306640625) * capWind;
    }
    else
    {
        _533 = 1.0;
    }
    float _538 = (ripplesSteep * _533) * clamp((pass_TEXCOORD0.w - 0.004999999888241291046142578125) * 16.666667938232421875, 0.0, 1.0);
    float _545 = abs((fract(waterTurn) * 2.0) - 1.0);
    vec2 _547 = pass_TEXCOORD0.xz - pass_TEXCOORD3.xy;
    float _548 = floor(waterTurn);
    vec2 _550 = _547 + (vec2(0.730000019073486328125, 1.309999942779541015625) * _548);
    vec2 _552 = pass_TEXCOORD0.xz - pass_TEXCOORD3.zw;
    float _554 = floor(waterTurn + 0.5);
    vec2 _557 = (_552 + (vec2(0.730000019073486328125, 1.309999942779541015625) * _554)) + vec2(1.10000002384185791015625, 0.4000000059604644775390625);
    float _558 = _550.x;
    float _560 = _550.y;
    vec4 _571 = texture(texture2, _550 * vec2(0.4000000059604644775390625));
    vec4 _577 = texture(texture2, (vec2((_558 * 0.790000021457672119140625) - (_560 * 0.612999975681304931640625), (_558 * 0.612999975681304931640625) + (_560 * 0.790000021457672119140625)) * vec2(0.108108110725879669189453125)) + vec2(0.37000000476837158203125));
    float _578 = _577.x;
    float _580 = _577.y;
    vec4 _600 = texture(texture2, ((vec2((_558 * 0.36000001430511474609375) + (_560 * 0.933000028133392333984375), (_560 * 0.36000001430511474609375) - (_558 * 0.933000028133392333984375)) * 3.099999904632568359375) * vec2(0.4000000059604644775390625)) + vec2(0.61000001430511474609375));
    float _601 = _600.x;
    float _603 = _600.y;
    float _627 = 1.0 - _545;
    vec2 _628 = dFdx(pass_TEXCOORD0.xz);
    vec2 _629 = dFdy(pass_TEXCOORD0.xz);
    float _630 = _628.x;
    float _631 = _629.y;
    float _633 = _628.y;
    float _634 = _629.x;
    float _636 = (_630 * _631) - (_633 * _634);
    vec2 _645 = vec2((abs(_636) > 9.9999999600419720025001879548654e-13) ? _636 : 9.9999999600419720025001879548654e-13);
    vec2 _646 = ((dFdx(_550) * _631) - (dFdy(_550) * _633)) / _645;
    vec2 _652 = ((dFdy(_550) * _630) - (dFdx(_550) * _634)) / _645;
    float _672 = _557.x;
    float _674 = _557.y;
    vec4 _685 = texture(texture2, _557 * vec2(0.4000000059604644775390625));
    vec4 _691 = texture(texture2, (vec2((_672 * 0.790000021457672119140625) - (_674 * 0.612999975681304931640625), (_672 * 0.612999975681304931640625) + (_674 * 0.790000021457672119140625)) * vec2(0.108108110725879669189453125)) + vec2(0.37000000476837158203125));
    float _692 = _691.x;
    float _694 = _691.y;
    vec4 _714 = texture(texture2, ((vec2((_672 * 0.36000001430511474609375) + (_674 * 0.933000028133392333984375), (_674 * 0.36000001430511474609375) - (_672 * 0.933000028133392333984375)) * 3.099999904632568359375) * vec2(0.4000000059604644775390625)) + vec2(0.61000001430511474609375));
    float _715 = _714.x;
    float _717 = _714.y;
    vec2 _741 = dFdx(pass_TEXCOORD0.xz);
    vec2 _742 = dFdy(pass_TEXCOORD0.xz);
    float _743 = _741.x;
    float _744 = _742.y;
    float _746 = _741.y;
    float _747 = _742.x;
    float _749 = (_743 * _744) - (_746 * _747);
    vec2 _758 = vec2((abs(_749) > 9.9999999600419720025001879548654e-13) ? _749 : 9.9999999600419720025001879548654e-13);
    vec2 _759 = ((dFdx(_557) * _744) - (dFdy(_557) * _746)) / _758;
    vec2 _765 = ((dFdy(_557) * _743) - (dFdx(_557) * _747)) / _758;
    vec4 _785 = (vec4((_571.xy + (vec2((_578 * 0.790000021457672119140625) + (_580 * 0.612999975681304931640625), (_580 * 0.790000021457672119140625) - (_578 * 0.612999975681304931640625)) * 0.800000011920928955078125)) + (vec2((_601 * 0.36000001430511474609375) - (_603 * 0.933000028133392333984375), (_603 * 0.36000001430511474609375) + (_601 * 0.933000028133392333984375)) * 0.60000002384185791015625), (_571.zw + (_577.zw * 0.63999998569488525390625)) + (_600.zw * 0.36000001430511474609375)) * (_627 * (0.20000000298023223876953125 + (0.800000011920928955078125 * smoothstep(0.25, 0.75, (2.0 * abs((_646.x * _652.y) - (_646.y * _652.x))) / max(dot(_646, _646) + dot(_652, _652), 9.9999999747524270787835121154785e-07)))))) + (vec4((_685.xy + (vec2((_692 * 0.790000021457672119140625) + (_694 * 0.612999975681304931640625), (_694 * 0.790000021457672119140625) - (_692 * 0.612999975681304931640625)) * 0.800000011920928955078125)) + (vec2((_715 * 0.36000001430511474609375) - (_717 * 0.933000028133392333984375), (_717 * 0.36000001430511474609375) + (_715 * 0.933000028133392333984375)) * 0.60000002384185791015625), (_685.zw + (_691.zw * 0.63999998569488525390625)) + (_714.zw * 0.36000001430511474609375)) * (_545 * (0.20000000298023223876953125 + (0.800000011920928955078125 * smoothstep(0.25, 0.75, (2.0 * abs((_759.x * _765.y) - (_759.y * _765.x))) / max(dot(_759, _759) + dot(_765, _765), 9.9999999747524270787835121154785e-07))))));
    vec2 _792 = _785.xy;
    vec2 _794 = ((-_374.xz) / vec2(max(_374.y, 0.100000001490116119384765625))) + (_792 * _538);
    vec2 _800 = max(_785.zw - (_792 * _792), vec2(0.0)) * (_538 * _538);
    float _806 = min(sqrt((6.2499998421117197722196578979492e-06 + _800.x) + _800.y), 0.5);
    vec3 _812 = normalize(vec3(-_794.x, 1.0, -_794.y));
    vec3 _819 = normalize((_373 * max(0.02999999932944774627685546875 - dot(-_812, _373), 0.0)) - _812);
    float _821 = max(dot(_819, _373), 0.001000000047497451305389404296875);
    vec2 _825 = _400.xy / vec2(_401);
    vec3 _828 = normalize(sunDirection);
    bool _832 = any(greaterThan(sunColor, vec3(0.0)));
    float _1542;
    if (_832)
    {
        vec4 _838 = lightViewProj * _397;
        float _1496;
        do
        {
            vec3 _846 = ((_838.xyz / vec3(_838.w)) * 0.5) + vec3(0.5);
            vec3 _847 = dFdx(_846);
            vec3 _848 = dFdy(_846);
            if (shadowsEnabled == 0)
            {
                _1496 = 0.0;
                break;
            }
            float _854 = _828.y;
            if (_854 <= 0.0)
            {
                _1496 = 1.0;
                break;
            }
            float _858 = _846.z;
            if (_858 > 1.0)
            {
                _1496 = 0.0;
                break;
            }
            float _865 = 1.0 - (32.0 * shadowTexel);
            vec2 _869 = _846.xy - vec2(0.5);
            vec2 _874 = abs((_869 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _878 = max(_874.x, _874.y) * 2.0;
            bool _885;
            if (_878 >= _865)
            {
                _885 = shadowCount > 1;
            }
            else
            {
                _885 = false;
            }
            float _899;
            if (_885)
            {
                vec2 _894 = abs((_869 * shadowAreas[1].x) + shadowAreas[1].yz);
                _899 = max(_894.x, _894.y) * 2.0;
            }
            else
            {
                _899 = _878;
            }
            bool _907;
            if (_899 >= _865)
            {
                _907 = shadowCount > 2;
            }
            else
            {
                _907 = false;
            }
            float _921;
            if (_907)
            {
                vec2 _916 = abs((_869 * shadowAreas[2].x) + shadowAreas[2].yz);
                _921 = max(_916.x, _916.y) * 2.0;
            }
            else
            {
                _921 = _899;
            }
            bool _929;
            if (_921 >= _865)
            {
                _929 = shadowCount > 3;
            }
            else
            {
                _929 = false;
            }
            float _943;
            if (_929)
            {
                vec2 _938 = abs((_869 * shadowAreas[3].x) + shadowAreas[3].yz);
                _943 = max(_938.x, _938.y) * 2.0;
            }
            else
            {
                _943 = _921;
            }
            int _944 = _929 ? 3 : (_907 ? 2 : int(_885));
            if (_943 >= _865)
            {
                _1496 = 0.0;
                break;
            }
            float _953 = _847.x;
            float _954 = _848.y;
            float _956 = _847.y;
            float _957 = _848.x;
            float _960 = _847.z;
            float _962 = _848.z;
            float _978 = min(max(sqrt(1.0 - min(_854 * _854, 1.0)) / _854, ((length(vec2((_960 * _954) - (_956 * _962), (_953 * _962) - (_960 * _957))) / max(abs((_953 * _954) - (_956 * _957)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _981 = bvec3(abs(_854) > 0.9900000095367431640625);
            vec3 _984 = normalize(cross(vec3(_981.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _981.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _981.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _828));
            vec2 _992 = (vec2(_984.y, cross(_828, _984).y) * 1.5) * clamp(_978 * 0.25, 0.0, 1.0);
            float _1349;
            if (softShadows != 0)
            {
                float _1348;
                do
                {
                    vec2 _1143 = vec2(float(_944 - 2 * (_944 / 2)), float(_944 / 2));
                    float _1151 = _858 - ((shadowTexelDepth / shadowAreas[_944].x) * (1.0 + (2.5 * _978)));
                    vec3 _1154 = vec3(vec3(((_869 * shadowAreas[_944].x) + vec2(0.5)) + shadowAreas[_944].yz, _858).xy + (_992 * shadowTexel), _1151);
                    float _1157 = tan(sunSize);
                    float _1164 = max(min(9.5 / max(_1157 * shadowAreas[_944].x, 9.9999999747524270787835121154785e-07), _1151 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _1167 = ((_1164 * _1157) * shadowAreas[_944].x) * shadowTexel;
                    float _1171 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _1175 = (((_978 * _1167) / shadowTexel) * shadowTexelDepth) / shadowAreas[_944].x;
                    vec2 _1179 = _1143 + _1154.xy;
                    float _1187;
                    _1187 = 1.0 - textureLod(shadowMap, vec3(_1179 * shadowSpace, _1151), 0.0);
                    for (int _1190 = 0; _1190 < 8; )
                    {
                        float _1194 = float(_1190);
                        float _1197 = (_1194 * 2.3999631404876708984375) + (_1171 * 6.283185482025146484375);
                        vec2 _1204 = vec2(cos(_1197), sin(_1197)) * sqrt((_1194 + 0.5) * 0.125);
                        float _1208 = (-_1175) * length(_1204);
                        _1187 += (1.0 - textureLod(shadowMap, vec3((_1179 + vec3(_1204 * _1167, _1208).xy) * shadowSpace, _1151 + min(_1208, 0.0)), 0.0));
                        _1190++;
                        continue;
                    }
                    bool _1226;
                    if (_1187 >= 0.00999999977648258209228515625)
                    {
                        _1226 = _1187 > 8.9899997711181640625;
                    }
                    else
                    {
                        _1226 = true;
                    }
                    if (_1226)
                    {
                        _1348 = float(_1187 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _1231 = _847.xy;
                    vec2 _1234 = _848.xy;
                    vec2 _1237 = abs(_1231 * shadowAreas[_944].x) + abs(_1234 * shadowAreas[_944].x);
                    float _1244 = min(1.0, (10.0 * shadowTexel) / max(max(_1237.x, _1237.y), 1.0000000116860974230803549289703e-07));
                    float _1246;
                    _1246 = 0.0;
                    float _1247;
                    for (int _1249 = 0; _1249 < 8; _1246 = _1247, _1249++)
                    {
                        float _1255 = float(_1249);
                        float _1256 = _1255 * 2.3999631404876708984375;
                        float _1258 = _1256 + ((1.0 - _1171) * 6.283185482025146484375);
                        float _1264 = sqrt((_1255 + 0.5) * 0.125);
                        vec2 _1267 = ((vec2(cos(_1258), sin(_1258)) * _1264) * 0.5) * _1244;
                        float _1268 = _1267.x;
                        float _1271 = _1267.y;
                        vec2 _1274 = ((_1231 * _1268) * shadowAreas[_944].x) + ((_1234 * _1271) * shadowAreas[_944].x);
                        vec3 _1282 = _1154 + vec3(_1274, min((_1268 * _960) + (_1271 * _962), 0.0));
                        float _1284 = _1256 + (_1171 * 6.283185482025146484375);
                        vec2 _1291 = (((vec2(cos(_1284), sin(_1284)) * _1264) * _1157) * shadowAreas[_944].x) * shadowTexel;
                        float _1296;
                        float _1298;
                        _1296 = 1.0;
                        _1298 = 1.0;
                        float _1293 = 0.0;
                        int _1300 = 0;
                        for (; _1300 < (4 + min(softShadows, 0)); )
                        {
                            float _1310 = ((float(_1300) + 0.5) + (0.5 * _1171)) * 0.25;
                            float _1313 = ((_1164 - 1.0) * _1310) * _1310;
                            float _1294 = 1.0 + _1313;
                            vec2 _1314 = _1291 * _1294;
                            float _1316 = ((-1.0) - _1313) * shadowTexelDepth;
                            float _1317 = _1314.x;
                            vec2 _1323 = _1143 + _1282.xy;
                            float _1327 = _1282.z;
                            float _1297 = textureLod(shadowMap, vec3((_1323 + vec3(_1317, _1314.y, _1316).xy) * shadowSpace, _1327 + min(_1316, 0.0)), 0.0);
                            float _1331 = -_1293;
                            float _1332 = _1331 * shadowTexelDepth;
                            _1293 = _1294;
                            _1296 = _1297;
                            _1298 *= (1.0 - clamp(_1297 - textureLod(shadowMap, vec3((_1323 + vec3(_1317, _1314.y, _1332).xy) * shadowSpace, _1327 + min(_1332, 0.0)), 0.0), 0.0, 1.0));
                            _1300++;
                            continue;
                        }
                        _1247 = _1246 + (_1298 * _1296);
                    }
                    _1348 = _1246 * 0.125;
                    break;
                } while(false);
                _1349 = _1348;
            }
            else
            {
                vec3 _1013 = vec3(_847.xy * shadowAreas[_944].x, _960);
                vec3 _1018 = vec3(_848.xy * shadowAreas[_944].x, _962);
                float _1028 = shadowTexel * 0.75;
                float _1032 = _858 - ((shadowTexelDepth / shadowAreas[_944].x) * (1.0 + (2.5 * _978)));
                vec2 _1040 = abs(_1013.xy) + abs(_1018.xy);
                float _1044 = max(max(_1040.x, _1040.y), 1.0000000116860974230803549289703e-07);
                float _1047 = min(1.0, (10.0 * shadowTexel) / _1044);
                float _1048 = 0.560000002384185791015625 * _1047;
                vec3 _1049 = _1013 * _1048;
                float _1050 = 0.189999997615814208984375 * _1047;
                vec3 _1051 = _1013 * _1050;
                vec3 _1052 = _1018 * _1048;
                vec3 _1053 = _1018 * _1050;
                float _1055 = shadowTexel * (-0.75);
                vec3 _1057 = (_1051 + _1052) + vec3(_1055, _1055, 0.0);
                vec2 _1061 = vec2(float(_944 - 2 * (_944 / 2)), float(_944 / 2)) + vec3(vec3(((_869 * shadowAreas[_944].x) + vec2(0.5)) + shadowAreas[_944].yz, _858).xy + (_992 * shadowTexel), _1032).xy;
                vec3 _1074 = (_1049 - _1053) + vec3(_1028, _1055, 0.0);
                vec3 _1088 = (_1053 - _1049) + vec3(_1055, _1028, 0.0);
                vec3 _1102 = (vec3(_1028, _1028, 0.0) - _1051) - _1052;
                float _1115 = 2.5 * shadowTexel;
                _1349 = clamp(((((((textureLod(shadowMap, vec3((_1061 + _1057.xy) * shadowSpace, _1032 + min(_1057.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1061 + _1074.xy) * shadowSpace, _1032 + min(_1074.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1061 + _1088.xy) * shadowSpace, _1032 + min(_1088.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1061 + _1102.xy) * shadowSpace, _1032 + min(_1102.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1115 / clamp(1.5 * _1044, shadowTexel * 0.3125, _1115), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _1353 = clamp(((_943 - _865) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _1494;
            if (_1353 > 0.0)
            {
                int _1357 = _944 + 1;
                float _1492;
                if (_1357 < shadowCount)
                {
                    vec3 _1378 = vec3(_847.xy * shadowAreas[_1357].x, _960);
                    vec3 _1383 = vec3(_848.xy * shadowAreas[_1357].x, _962);
                    float _1393 = shadowTexel * 0.75;
                    float _1397 = _858 - ((shadowTexelDepth / shadowAreas[_1357].x) * (1.0 + (2.5 * _978)));
                    vec2 _1405 = abs(_1378.xy) + abs(_1383.xy);
                    float _1409 = max(max(_1405.x, _1405.y), 1.0000000116860974230803549289703e-07);
                    float _1412 = min(1.0, (10.0 * shadowTexel) / _1409);
                    float _1413 = 0.560000002384185791015625 * _1412;
                    vec3 _1414 = _1378 * _1413;
                    float _1415 = 0.189999997615814208984375 * _1412;
                    vec3 _1416 = _1378 * _1415;
                    vec3 _1417 = _1383 * _1413;
                    vec3 _1418 = _1383 * _1415;
                    float _1420 = shadowTexel * (-0.75);
                    vec3 _1422 = (_1416 + _1417) + vec3(_1420, _1420, 0.0);
                    vec2 _1426 = vec2(float(_1357 - 2 * (_1357 / 2)), float(_1357 / 2)) + vec3(vec3(((_869 * shadowAreas[_1357].x) + vec2(0.5)) + shadowAreas[_1357].yz, _858).xy + (_992 * shadowTexel), _1397).xy;
                    vec3 _1439 = (_1414 - _1418) + vec3(_1393, _1420, 0.0);
                    vec3 _1453 = (_1418 - _1414) + vec3(_1420, _1393, 0.0);
                    vec3 _1467 = (vec3(_1393, _1393, 0.0) - _1416) - _1417;
                    float _1480 = 2.5 * shadowTexel;
                    _1492 = clamp(((((((textureLod(shadowMap, vec3((_1426 + _1422.xy) * shadowSpace, _1397 + min(_1422.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1426 + _1439.xy) * shadowSpace, _1397 + min(_1439.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1426 + _1453.xy) * shadowSpace, _1397 + min(_1453.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1426 + _1467.xy) * shadowSpace, _1397 + min(_1467.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1480 / clamp(1.5 * _1409, shadowTexel * 0.3125, _1480), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _1492 = 1.0;
                }
                _1494 = mix(_1349, _1492, _1353);
            }
            else
            {
                _1494 = _1349;
            }
            _1496 = 1.0 - _1494;
            break;
        } while(false);
        float _1540;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1540 = 1.0;
                break;
            }
            vec2 _1517 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1519 = abs(_1517 - vec2(0.5));
            _1540 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1517, 0.0).x, clamp((0.5 - max(_1519.x, _1519.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1542 = (1.0 - _1496) * _1540;
    }
    else
    {
        _1542 = 0.0;
    }
    float _1544;
    _1544 = 0.0;
    float _1545;
    for (int _1547 = -2; _1547 <= 2; _1544 = _1545, _1547++)
    {
        float _1556 = clamp(_821 + ((float(_1547) * 0.60000002384185791015625) * _806), 0.0199999995529651641845703125, 1.0);
        float _1579;
        do
        {
            float _1561 = 1.77688896656036376953125 * (1.0 - (_1556 * _1556));
            if (_1561 >= 1.0)
            {
                _1579 = 1.0;
                break;
            }
            float _1566 = sqrt(1.0 - _1561);
            float _1567 = 1.3329999446868896484375 * _1556;
            float _1570 = (_1567 - _1566) / (_1567 + _1566);
            float _1571 = 1.3329999446868896484375 * _1566;
            float _1574 = (_1556 - _1571) / (_1556 + _1571);
            _1579 = 0.5 * ((_1570 * _1570) + (_1574 * _1574));
            break;
        } while(false);
        _1545 = _1544 + _1579;
    }
    float _1580 = _1544 * 0.20000000298023223876953125;
    vec3 _1998;
    if (_1580 < 0.99500000476837158203125)
    {
        vec3 _1585 = refract(-_373, _819, 1.3329999446868896484375);
        vec3 _1603;
        if (dot(_1585, _1585) > 0.5)
        {
            _1603 = normalize(vec3(_1585.x, max(_1585.y, 0.0199999995529651641845703125), _1585.z));
        }
        else
        {
            _1603 = normalize(vec3(-_373.x, 0.0500000007450580596923828125, -_373.z));
        }
        float _1606 = clamp(sqrt(_806) * 0.800000011920928955078125, 0.0500000007450580596923828125, 0.3499999940395355224609375);
        float _1607 = _1606 * _1606;
        float _1608 = 0.0199999995529651641845703125 + _1607;
        vec3 _1611 = normalize(_1603 + vec3(0.0, _1608, 0.0));
        bool _1620;
        if (skyRow >= 0)
        {
            _1620 = bakedRange <= 0.0;
        }
        else
        {
            _1620 = false;
        }
        vec3 _1766;
        if (_1620)
        {
            float _1675 = clamp((_1606 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
            float _1677 = min(floor(_1675), 4.0);
            float _1679 = exp2(-_1677);
            vec2 _1682 = vec2(2.0, reflectionRows);
            float _1685 = reflectionSize * _1679;
            vec3 _1695 = _1611 / vec3((abs(_1611.x) + abs(_1611.y)) + abs(_1611.z));
            vec2 _1702 = vec2((_1695.x < 0.0) ? (-1.0) : 1.0, (_1695.z < 0.0) ? (-1.0) : 1.0);
            bool _1704 = _1695.y >= 0.0;
            vec2 _1713;
            if (_1704)
            {
                _1713 = _1695.xz;
            }
            else
            {
                _1713 = (vec2(1.0) - abs(_1695.zx)) * _1702;
            }
            float _1723 = float(skyRow);
            float _1734 = exp2((-1.0) - _1677);
            float _1735 = reflectionSize * _1734;
            vec2 _1744;
            if (_1704)
            {
                _1744 = _1695.xz;
            }
            else
            {
                _1744 = (vec2(1.0) - abs(_1695.zx)) * _1702;
            }
            _1766 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1679), _1723) + ((((((_1713 * 0.5) + vec2(0.5)) * (_1685 - 2.0)) + vec2(1.0)) / vec2(_1685)) * _1679)) / _1682, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1734), _1723) + ((((((_1744 * 0.5) + vec2(0.5)) * (_1735 - 2.0)) + vec2(1.0)) / vec2(_1735)) * _1734)) / _1682, 0.0).xyz, vec3(_1675 - _1677));
        }
        else
        {
            vec3 _1671;
            do
            {
                if (bakedRange > 0.0)
                {
                    vec3 _1631 = _1611 * _1611;
                    _1671 = (((ambientCube[int(_1611.x < 0.0)] * _1631.x) + (ambientCube[(_1611.y < 0.0) ? 3 : 2] * _1631.y)) + (ambientCube[(_1611.z < 0.0) ? 5 : 4] * _1631.z)).xyz;
                    break;
                }
                float _1660 = _1611.y;
                _1671 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1660, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1607, _1608, _1660)));
                break;
            } while(false);
            _1766 = _1671;
        }
        vec3 _1977;
        if (distanceScale.x != 0.0)
        {
            float _1775 = 0.3499999940395355224609375 + (0.02999999932944774627685546875 * _401);
            vec2 _1931;
            bool _1932;
            float _1933;
            do
            {
                vec4 _1782 = toClip * vec4(pass_TEXCOORD0.xyz + (_1603 * 0.0500000007450580596923828125), 1.0);
                vec4 _1787 = toClip * vec4(_1603, 0.0);
                float _1790;
                float _1795;
                vec2 _1924;
                bool _1925;
                float _1926;
                vec2 _1927;
                bool _1928;
                float _1929;
                float _1789 = _401;
                int _1792 = 1;
                float _1794 = 0.0;
                for (;;)
                {
                    if (_1792 <= 14)
                    {
                        float _1799 = float(_1792);
                        _1795 = (_1799 * 4.285714626312255859375) * sqrt(_1799 * 0.071428574621677398681640625);
                        vec4 _1804 = _1782 + (_1787 * _1795);
                        _1790 = max(_1804.w, 0.00999999977648258209228515625);
                        vec2 _1818 = vec3(gl_FragCoord.xy + (((_1804.xy / vec2(_1790)) - _825) * sceneSpan.zw), _1790).xy;
                        bool _1829;
                        if (all(greaterThan(_1818, sceneEnds.xy)))
                        {
                            _1829 = all(lessThan(_1818, sceneEnds.zw));
                        }
                        else
                        {
                            _1829 = false;
                        }
                        if (!_1829)
                        {
                            _1924 = _297;
                            _1925 = _296;
                            _1926 = _295;
                            _1927 = gl_FragCoord.xy;
                            _1928 = false;
                            _1929 = 0.0;
                            break;
                        }
                        float _1848 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_1818 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                        bool _1853;
                        if (_1848 < _1790)
                        {
                            _1853 = _1848 > _401;
                        }
                        else
                        {
                            _1853 = false;
                        }
                        bool _1859;
                        if (_1853)
                        {
                            _1859 = _1848 > (min(_1790, _1789) - _1775);
                        }
                        else
                        {
                            _1859 = false;
                        }
                        if (_1859)
                        {
                            float _1866;
                            _1866 = _1795;
                            float _1864;
                            float _1867;
                            float _1863 = _1794;
                            int _1868 = 0;
                            for (; _1868 < 4; _1863 = _1864, _1866 = _1867, _1868++)
                            {
                                float _1874 = 0.5 * (_1863 + _1866);
                                vec4 _1876 = _1782 + (_1787 * _1874);
                                float _1878 = max(_1876.w, 0.00999999977648258209228515625);
                                float _1898 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_1876.xy / vec2(_1878)) - _825) * sceneSpan.zw), _1878).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                                bool _1903;
                                if (_1898 < _1878)
                                {
                                    _1903 = _1898 > _401;
                                }
                                else
                                {
                                    _1903 = false;
                                }
                                _1867 = _1903 ? _1874 : _1866;
                                _1864 = _1903 ? _1863 : _1874;
                            }
                            vec4 _1905 = _1782 + (_1787 * _1866);
                            float _1907 = max(_1905.w, 0.00999999977648258209228515625);
                            vec2 _1917 = vec3(gl_FragCoord.xy + (((_1905.xy / vec2(_1907)) - _825) * sceneSpan.zw), _1907).xy;
                            float _1923 = clamp(2.0 - ((2.0 * (min(_1790, _1789) - _1848)) / _1775), 0.0, 1.0);
                            _1924 = _1917;
                            _1925 = true;
                            _1926 = _1923;
                            _1927 = _1917;
                            _1928 = true;
                            _1929 = _1923;
                            break;
                        }
                        _1789 = _1790;
                        _1792++;
                        _1794 = _1795;
                        continue;
                    }
                    else
                    {
                        _1924 = _297;
                        _1925 = _296;
                        _1926 = _295;
                        _1927 = gl_FragCoord.xy;
                        _1928 = false;
                        _1929 = 0.0;
                        break;
                    }
                }
                if (_1928)
                {
                    _1931 = _1924;
                    _1932 = _1925;
                    _1933 = _1926;
                    break;
                }
                _1931 = _1927;
                _1932 = _1928;
                _1933 = _1929;
                break;
            } while(false);
            vec3 _1976;
            if (_1932)
            {
                vec2 _1947 = min(_1931 - sceneEnds.xy, sceneEnds.zw - _1931) / abs(sceneSpan.zw);
                vec3 _1955 = textureLod(texture0, clamp(_1931, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
                _1976 = mix(_1766, mix(_1955 * vec3(0.077399380505084991455078125), pow(max((_1955 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _1955)) / vec3(max(exposure, 9.9999997473787516355514526367188e-05)), vec3(clamp(min(_1947.x, _1947.y) * 8.0, 0.0, 1.0) * _1933));
            }
            else
            {
                _1976 = _1766;
            }
            _1977 = _1976;
        }
        else
        {
            _1977 = _1766;
        }
        float _1979 = 0.04500000178813934326171875 + (_806 * 0.449999988079071044921875);
        float _1983 = _1979 * _1979;
        _1998 = (_1977 + ((sunColor * min(exp(((-2.0) * (1.0 - dot(_1603, _828))) / _1983) / _1983, 40.0 / (1.0 + ((0.0199999995529651641845703125 * _371) * _371)))) * _1542)) * ((1.0 - _1580) * 1.769999980926513671875);
    }
    else
    {
        _1998 = vec3(0.0);
    }
    vec3 _2401;
    if (_1580 > 0.004999999888241291046142578125)
    {
        vec3 _2003 = reflect(-_373, _819);
        vec3 _2010 = normalize(vec3(_2003.x, (-0.00999999977648258209228515625) - abs(_2003.y), _2003.z));
        float _2011 = _2010.y;
        float _2015 = min(pass_TEXCOORD0.w / max(-_2011, 0.0500000007450580596923828125), 25.0);
        bool _2018 = distanceScale.x != 0.0;
        vec3 _2232;
        float _2233;
        float _2234;
        if (_2018)
        {
            float _2025 = min((_2015 * 1.5) + 0.5, 25.0);
            float _2027 = 0.60000002384185791015625 + (0.0500000007450580596923828125 * _401);
            vec2 _2184;
            float _2185;
            bool _2186;
            float _2187;
            do
            {
                vec4 _2034 = toClip * vec4(pass_TEXCOORD0.xyz + (_2010 * 0.0199999995529651641845703125), 1.0);
                vec4 _2038 = toClip * vec4(_2010.x, _2011, _2010.z, 0.0);
                float _2041;
                float _2046;
                vec2 _2175;
                float _2176;
                bool _2177;
                float _2178;
                vec2 _2179;
                float _2180;
                bool _2181;
                float _2182;
                float _2040 = _401;
                int _2043 = 1;
                float _2045 = 0.0;
                for (;;)
                {
                    if (_2043 <= 14)
                    {
                        float _2051 = float(_2043) * 0.071428574621677398681640625;
                        _2046 = (_2025 * _2051) * sqrt(_2051);
                        vec4 _2055 = _2034 + (_2038 * _2046);
                        _2041 = max(_2055.w, 0.00999999977648258209228515625);
                        vec2 _2069 = vec3(gl_FragCoord.xy + (((_2055.xy / vec2(_2041)) - _825) * sceneSpan.zw), _2041).xy;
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
                            _2175 = _297;
                            _2176 = _295;
                            _2177 = _296;
                            _2178 = _295;
                            _2179 = gl_FragCoord.xy;
                            _2180 = _2025;
                            _2181 = false;
                            _2182 = 0.0;
                            break;
                        }
                        float _2099 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_2069 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                        bool _2104;
                        if (_2099 < _2041)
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
                            _2110 = _2099 > (min(_2041, _2040) - _2027);
                        }
                        else
                        {
                            _2110 = false;
                        }
                        if (_2110)
                        {
                            float _2117;
                            _2117 = _2046;
                            float _2115;
                            float _2118;
                            float _2114 = _2045;
                            int _2119 = 0;
                            for (; _2119 < 4; _2114 = _2115, _2117 = _2118, _2119++)
                            {
                                float _2125 = 0.5 * (_2114 + _2117);
                                vec4 _2127 = _2034 + (_2038 * _2125);
                                float _2129 = max(_2127.w, 0.00999999977648258209228515625);
                                float _2149 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_2127.xy / vec2(_2129)) - _825) * sceneSpan.zw), _2129).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                                bool _2154;
                                if (_2149 < _2129)
                                {
                                    _2154 = _2149 > 0.0;
                                }
                                else
                                {
                                    _2154 = false;
                                }
                                _2118 = _2154 ? _2125 : _2117;
                                _2115 = _2154 ? _2114 : _2125;
                            }
                            vec4 _2156 = _2034 + (_2038 * _2117);
                            float _2158 = max(_2156.w, 0.00999999977648258209228515625);
                            vec2 _2168 = vec3(gl_FragCoord.xy + (((_2156.xy / vec2(_2158)) - _825) * sceneSpan.zw), _2158).xy;
                            float _2174 = clamp(2.0 - ((2.0 * (min(_2041, _2040) - _2099)) / _2027), 0.0, 1.0);
                            _2175 = _2168;
                            _2176 = _2117;
                            _2177 = true;
                            _2178 = _2174;
                            _2179 = _2168;
                            _2180 = _2117;
                            _2181 = true;
                            _2182 = _2174;
                            break;
                        }
                        _2040 = _2041;
                        _2043++;
                        _2045 = _2046;
                        continue;
                    }
                    else
                    {
                        _2175 = _297;
                        _2176 = _295;
                        _2177 = _296;
                        _2178 = _295;
                        _2179 = gl_FragCoord.xy;
                        _2180 = _2025;
                        _2181 = false;
                        _2182 = 0.0;
                        break;
                    }
                }
                if (_2181)
                {
                    _2184 = _2175;
                    _2185 = _2176;
                    _2186 = _2177;
                    _2187 = _2178;
                    break;
                }
                _2184 = _2179;
                _2185 = _2180;
                _2186 = _2181;
                _2187 = _2182;
                break;
            } while(false);
            vec3 _2229;
            float _2230;
            float _2231;
            if (_2186)
            {
                vec2 _2201 = min(_2184 - sceneEnds.xy, sceneEnds.zw - _2184) / abs(sceneSpan.zw);
                float _2207 = clamp(min(_2201.x, _2201.y) * 8.0, 0.0, 1.0) * _2187;
                vec3 _2215 = textureLod(texture0, clamp(_2184, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
                _2229 = mix(_2215 * vec3(0.077399380505084991455078125), pow(max((_2215 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _2215)) / vec3(max(exposure, 9.9999997473787516355514526367188e-05));
                _2230 = _2207;
                _2231 = mix(_2015, _2185, _2207);
            }
            else
            {
                _2229 = vec3(0.0);
                _2230 = 0.0;
                _2231 = _2015;
            }
            _2232 = _2229;
            _2233 = _2230;
            _2234 = _2231;
        }
        else
        {
            _2232 = vec3(0.0);
            _2233 = 0.0;
            _2234 = _2015;
        }
        vec3 _2245 = -lookTakes;
        vec3 _2247 = exp(_2245 * _2234);
        float _2249 = max(max((_2011 * min(_2234, 1.0 / max(lookTakes.y, 0.00999999977648258209228515625))) * (-0.5), 0.0), 0.0);
        float _2265 = _828.y;
        float _2291 = inversesqrt(max(1.15999996662139892578125 - (0.800000011920928955078125 * dot(_2010, -refract(-vec3(_828.x, max(_2265, 0.0500000007450580596923828125), _828.z), vec3(0.0, 1.0, 0.0), 0.750187575817108154296875))), 9.9999997473787516355514526367188e-05));
        vec3 _2299 = vec3(1.0) - _2247;
        vec3 _2300 = (waterColor * ((((ambientCube[2] * 1.0).xyz * (0.89999997615814208984375 * exp(0.89999997615814208984375 * (1.0 + _2011)))) * exp((lookTakes * (-1.2000000476837158203125)) * _2249)) + ((sunColor * exp((_2245 * _2249) / vec3(max(sqrt(1.0 - ((1.0 - (sunDirection.y * sunDirection.y)) * 0.562781393527984619140625)), 0.5)))) * ((clamp(_2265, 0.0, 1.0) * 0.5) * (((2.743999958038330078125 * _2291) * _2291) * _2291))))) * _2299;
        vec3 _2302 = _2300 / max(_2299, vec3(0.0500000007450580596923828125));
        vec3 _2394;
        if ((_2233 < 1.0) ? _2018 : false)
        {
            vec4 _2313 = toClip * vec4(pass_TEXCOORD0.xyz + (_2010 * _2234), 1.0);
            float _2315 = max(_2313.w, 0.00999999977648258209228515625);
            vec2 _2345 = sceneEnds.xy + (abs((fract(((vec3(gl_FragCoord.xy + (((_2313.xy / vec2(_2315)) - _825) * sceneSpan.zw), _2315).xy - sceneEnds.xy) / ((abs(sceneSpan.zw) * 2.0) * 2.0)) + vec2(0.5)) * 2.0) - vec2(1.0)) * (sceneEnds.zw - sceneEnds.xy));
            vec3 _2379 = textureLod(texture0, clamp(_2345, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
            _2394 = mix(_2302, mix(_2379 * vec3(0.077399380505084991455078125), pow(max((_2379 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _2379)) / vec3(max(exposure, 9.9999997473787516355514526367188e-05)), vec3(clamp(1.0 - (abs((distanceScale.x / max(distanceScale.y - textureLod(texture1, (_2345 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07)) - _2315) / (1.2000000476837158203125 * _2315)), 0.0, 1.0) * clamp((_2315 * 2.0) - 0.20000000298023223876953125, 0.0, 1.0)));
        }
        else
        {
            _2394 = _2302;
        }
        _2401 = _1998 + ((_2300 + (_2247 * mix(_2394, _2232, vec3(_2233)))) * _1580);
    }
    else
    {
        _2401 = _1998;
    }
    vec2 _2404 = dFdx(pass_TEXCOORD0.xz);
    vec2 _2405 = dFdy(pass_TEXCOORD0.xz);
    float _2407 = max(length(_521), 0.00999999977648258209228515625);
    float _2415 = (min(3.8399998629756737500429153442383e-06 * pow(_2407, 3.4100000858306884765625), 0.2199999988079071044921875) * capMoves.w) * smoothstep(0.300000011920928955078125, 1.5, pass_TEXCOORD0.w);
    vec2 _2417 = _521 / vec2(_2407);
    vec2 _2421 = pass_TEXCOORD0.xz - capMoves.xy;
    float _2423 = clamp(_2415 * 14.28571414947509765625, 0.0, 1.0);
    float _2430 = clamp((sqrt(length(_2404) * length(_2405)) * 1.60000002384185791015625) - 0.4000000059604644775390625, 0.0, 1.0);
    bool _2434;
    if (_449)
    {
        _2434 = _2415 >= 0.0003000000142492353916168212890625;
    }
    else
    {
        _2434 = false;
    }
    bool _2438;
    if (_2434)
    {
        _2438 = _2430 < 1.0;
    }
    else
    {
        _2438 = false;
    }
    float _2926;
    if (_2438)
    {
        vec4 _2445 = textureGrad(texture3, _2421 * 0.12999999523162841796875, _2404 * 0.12999999523162841796875, _2405 * 0.12999999523162841796875);
        vec4 _2454 = textureGrad(texture3, (_2421.yx * 0.4099999964237213134765625) + vec2(0.300000011920928955078125), _2404.yx * 0.4099999964237213134765625, _2405.yx * 0.4099999964237213134765625);
        float _2455 = _2445.x;
        float _2456 = _2454.x;
        vec2 _2463 = ((vec2(_2455, _2456) - vec2(0.4199999868869781494140625)) * 0.60000002384185791015625) + ((vec2(_2456, _2455) - vec2(0.4199999868869781494140625)) * vec2(0.300000011920928955078125, -0.300000011920928955078125));
        float _2464 = _2421.x;
        float _2466 = _2421.y;
        float _2473 = _2417.x;
        float _2475 = _2417.y;
        float _2477 = (_2473 * 0.800000011920928955078125) - (_2475 * 0.60000002384185791015625);
        float _2480 = (_2473 * 0.60000002384185791015625) + (_2475 * 0.800000011920928955078125);
        vec2 _2483 = (_2421 + _2463) * vec2(0.25);
        vec2 _2484 = floor(_2483);
        vec2 _2488 = _2484 - (floor(_2484 * vec2(0.00390625)) * 256.0);
        float _2492 = _2488.x;
        vec3 _2496 = fract(vec3(_2492, _2488.y, 1.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2501 = _2496 + vec3(dot(_2496, _2496.yxz + vec3(33.3300018310546875)));
        float _2509 = (capMoves.z * 0.25) + fract((_2501.xxy + _2501.yxx) * _2501.zyx).x;
        float _2510 = fract(_2509);
        float _2511 = floor(_2509);
        vec3 _2516 = fract(vec3(_2492, _2488.y, 8.0 + (_2511 - 256.0 * trunc(_2511 / 256.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2521 = _2516 + vec3(dot(_2516, _2516.yxz + vec3(33.3300018310546875)));
        vec3 _2527 = fract((_2521.xxy + _2521.yxx) * _2521.zyx);
        vec3 _2531 = fract(((_2527 * 91.0) + vec3(1.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2536 = _2531 + vec3(dot(_2531, _2531.yxz + vec3(33.3300018310546875)));
        vec3 _2542 = fract((_2536.xxy + _2536.yxx) * _2536.zyx);
        float _2546 = (0.300000011920928955078125 * _2423) + 0.0199999995529651641845703125;
        float _2553 = mix(0.449999988079071044921875, 1.0, _2542.x);
        float _2555 = _2542.y - 0.5;
        vec2 _2557 = vec2(-_2475, _2473);
        vec2 _2560 = normalize(_2417 + (_2557 * _2555));
        vec2 _2567 = (((_2483 - _2484) - vec2(0.5)) - ((_2527.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 4.0;
        float _2574 = dot(_2567, vec2(-_2560.y, _2560.x)) / (1.2799999713897705078125 * _2553);
        float _2579 = (1.440000057220458984375 * _2553) * (1.0 - exp(_2510 * (-6.0)));
        float _2589 = dot(_2567, _2560) + ((4.0 * _2553) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2574) * _2555)) + ((0.0500000007450580596923828125 * _2574) * _2574)));
        vec2 _2618 = (vec2((_2464 * 0.800000011920928955078125) - (_2466 * 0.60000002384185791015625), (_2464 * 0.60000002384185791015625) + (_2466 * 0.800000011920928955078125)) + (_2463 * 0.800000011920928955078125)) * vec2(0.3125);
        vec2 _2619 = floor(_2618);
        vec2 _2623 = _2619 - (floor(_2619 * vec2(0.00312500004656612873077392578125)) * 320.0);
        float _2625 = _2623.x;
        vec3 _2629 = fract(vec3(_2625, _2623.y, 2.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2634 = _2629 + vec3(dot(_2629, _2629.yxz + vec3(33.3300018310546875)));
        float _2642 = (capMoves.z * 0.3125) + fract((_2634.xxy + _2634.yxx) * _2634.zyx).x;
        float _2643 = fract(_2642);
        float _2644 = floor(_2642);
        vec3 _2649 = fract(vec3(_2625, _2623.y, 9.0 + (_2644 - 320.0 * trunc(_2644 / 320.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2654 = _2649 + vec3(dot(_2649, _2649.yxz + vec3(33.3300018310546875)));
        vec3 _2660 = fract((_2654.xxy + _2654.yxx) * _2654.zyx);
        vec3 _2664 = fract(((_2660 * 91.0) + vec3(2.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2669 = _2664 + vec3(dot(_2664, _2664.yxz + vec3(33.3300018310546875)));
        vec3 _2675 = fract((_2669.xxy + _2669.yxx) * _2669.zyx);
        float _2684 = mix(0.449999988079071044921875, 1.0, _2675.x);
        float _2686 = _2675.y - 0.5;
        vec2 _2691 = normalize(vec2(_2477, _2480) + (vec2(-_2480, _2477) * _2686));
        vec2 _2698 = (((_2618 - _2619) - vec2(0.5)) - ((_2660.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 3.2000000476837158203125;
        float _2705 = dot(_2698, vec2(-_2691.y, _2691.x)) / (1.02400004863739013671875 * _2684);
        float _2710 = (1.15200006961822509765625 * _2684) * (1.0 - exp(_2643 * (-6.0)));
        float _2720 = dot(_2698, _2691) + ((3.2000000476837158203125 * _2684) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2705) * _2686)) + ((0.0500000007450580596923828125 * _2705) * _2705)));
        float _2751 = _2423 * _2423;
        vec2 _2752 = ((_2421 + vec2(1.7000000476837158203125)) + (_2463 * 1.60000002384185791015625)) * vec2(0.125);
        vec2 _2753 = floor(_2752);
        vec2 _2757 = _2753 - (floor(_2753 * vec2(0.0078125)) * 128.0);
        float _2759 = _2757.x;
        vec3 _2763 = fract(vec3(_2759, _2757.y, 3.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2768 = _2763 + vec3(dot(_2763, _2763.yxz + vec3(33.3300018310546875)));
        float _2776 = (capMoves.z * 0.15625) + fract((_2768.xxy + _2768.yxx) * _2768.zyx).x;
        float _2777 = fract(_2776);
        float _2778 = floor(_2776);
        vec3 _2783 = fract(vec3(_2759, _2757.y, 10.0 + (_2778 - 160.0 * trunc(_2778 / 160.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2788 = _2783 + vec3(dot(_2783, _2783.yxz + vec3(33.3300018310546875)));
        vec3 _2794 = fract((_2788.xxy + _2788.yxx) * _2788.zyx);
        vec3 _2798 = fract(((_2794 * 91.0) + vec3(3.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2803 = _2798 + vec3(dot(_2798, _2798.yxz + vec3(33.3300018310546875)));
        vec3 _2809 = fract((_2803.xxy + _2803.yxx) * _2803.zyx);
        float _2820 = mix(0.449999988079071044921875, 1.0, _2809.x);
        float _2822 = _2809.y - 0.5;
        vec2 _2825 = normalize(_2417 + (_2557 * _2822));
        vec2 _2832 = (((_2752 - _2753) - vec2(0.5)) - ((_2794.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 8.0;
        float _2839 = dot(_2832, vec2(-_2825.y, _2825.x)) / (2.559999942779541015625 * _2820);
        float _2844 = (2.88000011444091796875 * _2820) * (1.0 - exp(_2777 * (-6.0)));
        float _2854 = dot(_2832, _2825) + ((8.0 * _2820) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2839) * _2822)) + ((0.0500000007450580596923828125 * _2839) * _2839)));
        float _2881 = max(max((((((clamp((_2423 - _2527.z) / _2546, 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2542.z)) * ((clamp((_2579 - _2589) / (_2553 * 0.16000001132488250732421875), 0.0, 1.0) * clamp((_2589 / (0.4000000059604644775390625 * _2553)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2589 / max(_2579, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2574)), 0.0, 1.0)) * clamp(_2510 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2510), (((((clamp((_2423 - _2660.z) / _2546, 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2675.z)) * ((clamp((_2710 - _2720) / (_2684 * 0.12800000607967376708984375), 0.0, 1.0) * clamp((_2720 / (0.3200000226497650146484375 * _2684)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2720 / max(_2710, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2705)), 0.0, 1.0)) * clamp(_2643 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2643)), (((((clamp((_2751 - _2794.z) / ((0.300000011920928955078125 * _2751) + 0.0199999995529651641845703125), 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2809.z)) * ((clamp((_2844 - _2854) / (_2820 * 0.3200000226497650146484375), 0.0, 1.0) * clamp((_2854 / (0.800000011920928955078125 * _2820)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2854 / max(_2844, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2839)), 0.0, 1.0)) * clamp(_2777 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2777));
        vec2 _2891 = vec2(-capLines.y, capLines.x);
        _2926 = max(_2881, (clamp((((capCover * capMoves.w) * clamp(_2415 * 100.0, 0.0, 1.0)) - 0.0199999995529651641845703125) * 12.0, 0.0, 1.0) * clamp((textureGrad(texture3, vec2(dot(_2421, capLines) * 0.039999999105930328369140625, (dot(_2421, _2891) * 0.3300000131130218505859375) + ((_2455 - 0.4199999868869781494140625) * 0.25)), vec2(dot(_2404, capLines) * 0.039999999105930328369140625, dot(_2404, _2891) * 0.3300000131130218505859375), vec2(dot(_2405, capLines) * 0.039999999105930328369140625, dot(_2405, _2891) * 0.3300000131130218505859375)).x * 2.2000000476837158203125) - 0.75, 0.0, 1.0)) * 0.800000011920928955078125);
    }
    else
    {
        _2926 = 0.0;
    }
    float _2934;
    if (_2434)
    {
        _2934 = (_2415 * _2430) * 1.5;
    }
    else
    {
        _2934 = 0.0;
    }
    float _2937 = 1.0 - pass_TEXCOORD2.x;
    float _2943;
    if (_2937 > 0.01200000010430812835693359375)
    {
        _2943 = _2937 * 1.14999997615814208984375;
    }
    else
    {
        _2943 = 0.0;
    }
    float _2944 = max(_2943, _2926 * (1.0 - _2430));
    bool _2949;
    if (_2944 <= 0.0)
    {
        _2949 = _2934 > 0.0;
    }
    else
    {
        _2949 = true;
    }
    vec3 _3133;
    if (_2949)
    {
        vec2 _2956 = (_547 + (vec2(0.37000000476837158203125, 0.709999978542327880859375) * _548)) * vec2(0.58823525905609130859375);
        vec2 _2960 = ((_552 + (vec2(0.589999973773956298828125, 0.23000000417232513427734375) * _554)) + vec2(0.800000011920928955078125)) * vec2(0.58823525905609130859375);
        vec4 _2962 = texture(texture3, _2956);
        vec4 _2964 = texture(texture3, _2960);
        float _2974 = 0.4199999868869781494140625 + ((mix(_2962.x, _2964.x, _545) - 0.4199999868869781494140625) * inversesqrt((_545 * _545) + (_627 * _627)));
        bool _2975 = _545 > 0.5;
        float _3062;
        if (_2975)
        {
            vec2 _3022 = dFdx(pass_TEXCOORD0.xz);
            vec2 _3023 = dFdy(pass_TEXCOORD0.xz);
            float _3024 = _3022.x;
            float _3025 = _3023.y;
            float _3027 = _3022.y;
            float _3028 = _3023.x;
            float _3030 = (_3024 * _3025) - (_3027 * _3028);
            vec2 _3039 = vec2((abs(_3030) > 9.9999999600419720025001879548654e-13) ? _3030 : 9.9999999600419720025001879548654e-13);
            vec2 _3040 = ((dFdx(_2960) * _3025) - (dFdy(_2960) * _3027)) / _3039;
            vec2 _3046 = ((dFdy(_2960) * _3024) - (dFdx(_2960) * _3028)) / _3039;
            _3062 = smoothstep(0.25, 0.75, (2.0 * abs((_3040.x * _3046.y) - (_3040.y * _3046.x))) / max(dot(_3040, _3040) + dot(_3046, _3046), 9.9999999747524270787835121154785e-07));
        }
        else
        {
            vec2 _2982 = dFdx(pass_TEXCOORD0.xz);
            vec2 _2983 = dFdy(pass_TEXCOORD0.xz);
            float _2984 = _2982.x;
            float _2985 = _2983.y;
            float _2987 = _2982.y;
            float _2988 = _2983.x;
            float _2990 = (_2984 * _2985) - (_2987 * _2988);
            vec2 _2999 = vec2((abs(_2990) > 9.9999999600419720025001879548654e-13) ? _2990 : 9.9999999600419720025001879548654e-13);
            vec2 _3000 = ((dFdx(_2956) * _2985) - (dFdy(_2956) * _2987)) / _2999;
            vec2 _3006 = ((dFdy(_2956) * _2984) - (dFdx(_2956) * _2988)) / _2999;
            _3062 = smoothstep(0.25, 0.75, (2.0 * abs((_3000.x * _3006.y) - (_3000.y * _3006.x))) / max(dot(_3000, _3000) + dot(_3006, _3006), 9.9999999747524270787835121154785e-07));
        }
        vec4 _3064 = mix(vec4(0.0, 0.60000002384185791015625, 0.5, 0.5), mix(_2962, _2964, vec4(float(_2975))), vec4(_3062));
        float _3085 = (_2944 * mix(1.0, 0.449999988079071044921875 + (1.2999999523162841796875 * texture(texture3, vec2((pass_TEXCOORD0.x * 0.800000011920928955078125) - (pass_TEXCOORD0.z * 0.60000002384185791015625), (pass_TEXCOORD0.x * 0.60000002384185791015625) + (pass_TEXCOORD0.z * 0.800000011920928955078125)) * 0.1369999945163726806640625).x), clamp(1.60000002384185791015625 - _2944, 0.0, 1.0))) + (0.0599999986588954925537109375 * clamp(_2944 * 2.0, 0.0, 1.0));
        float _3090 = max(length(dFdx(pass_TEXCOORD0.xz)), length(dFdy(pass_TEXCOORD0.xz)));
        float _3107 = _3064.y;
        float _3109 = clamp((_3085 - _2974) + 0.20000000298023223876953125, 0.0, 1.0) * mix(0.699999988079071044921875, 1.0, _3107);
        _3133 = mix(_2401, ((ambientCube[2] * 1.0).xyz + (sunColor * (_1542 * clamp(_828.y, 0.0, 1.0)))) * mix(0.60000002384185791015625, 0.25, _3109), vec3(mix((smoothstep(_2974, _2974 + ((mix(0.2199999988079071044921875, 0.119999997317790985107421875, clamp(_2944, 0.0, 1.0)) + (0.4000000059604644775390625 * clamp(_3090 * 12.0, 0.0, 1.0))) * 2.0), _3085) * clamp((_2944 * 6.0) - 0.20000000298023223876953125, 0.0, 1.0)) * mix((_3107 > 0.1500000059604644775390625) ? 1.0 : 0.3499999940395355224609375, 1.0, clamp((_3109 * 2.0) + (_3090 * 300.0), 0.0, 1.0)), 1.0, _2934) * 0.85000002384185791015625));
    }
    else
    {
        _3133 = _2401;
    }
    vec3 _3662;
    if (insidePlain > 0.5)
    {
        vec3 _3522 = _3133 * exposure;
        vec3 _3592;
        do
        {
            if (airHides.y <= 0.0)
            {
                _3592 = _3522;
                break;
            }
            float _3531 = max(length(_391), 0.001000000047497451305389404296875);
            float _3533 = dot(_391, sunDirection) / _3531;
            float _3536 = airAhead * airAhead;
            float _3542 = inversesqrt(max((1.0 + _3536) - ((2.0 * airAhead) * _3533), 9.9999997473787516355514526367188e-05));
            float _3569 = max((viewPos.y - airFloor) * airThinning, -4.0);
            float _3572 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
            float _3573 = _3572 - _3569;
            float _3587;
            if (abs(_3573) > 0.001000000047497451305389404296875)
            {
                _3587 = (exp(-_3569) - exp(-_3572)) / _3573;
            }
            else
            {
                _3587 = exp(-_3569);
            }
            _3592 = mix(((airEven * (1.0 + (_3533 * _3533))) + (airForward * ((((1.0 - _3536) * _3542) * _3542) * _3542))) + airAround, _3522, exp((-airHides) * (_3531 * _3587)));
            break;
        } while(false);
        vec3 _3661;
        do
        {
            if (fogThickness <= 0.0)
            {
                _3661 = _3592;
                break;
            }
            float _3604 = sqrt(dot(_391, _391) * dot(sunDirection.xz, sunDirection.xz));
            float _3613;
            if (_3604 > 9.9999997473787516355514526367188e-05)
            {
                _3613 = clamp(dot(_391.xz, sunDirection.xz) / _3604, 0.0, 1.0);
            }
            else
            {
                _3613 = 0.0;
            }
            float _3638 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
            float _3641 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
            float _3642 = _3641 - _3638;
            float _3656;
            if (abs(_3642) > 0.001000000047497451305389404296875)
            {
                _3656 = (exp(-_3638) - exp(-_3641)) / _3642;
            }
            else
            {
                _3656 = exp(-_3638);
            }
            _3661 = mix(mix(fogColor, fogSunColor, vec3(_3613)) + (fogGlow * pow(clamp(dot(normalize(_391), sunDirection), 0.0, 1.0), 12.0)), _3592, vec3(exp(((-fogThickness) * length(_391)) * _3656)));
            break;
        } while(false);
        _3662 = _3661;
    }
    else
    {
        vec3 _3138 = -_373;
        float _3148 = max(min(lookTakes.x, min(lookTakes.y, lookTakes.z)), 0.001000000047497451305389404296875);
        float _3152 = 1.0 - exp((-_3148) * min(_371, 60.0));
        float _3154 = _828.y;
        vec3 _3157 = vec3(_828.x, max(_3154, 0.0500000007450580596923828125), _828.z);
        vec3 _3160 = refract(-normalize(_3157), vec3(0.0, 1.0, 0.0), 0.750187575817108154296875);
        float _3165 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
        vec2 _3170 = _3160.xz / vec2(_3160.y);
        float _3171 = _3138.y;
        float _3175 = length(_3138.xz - (_3170 * _3171)) * 204.8000030517578125;
        bool _3181;
        if (_832)
        {
            _3181 = sunDirection.y > 0.0;
        }
        else
        {
            _3181 = false;
        }
        vec3 _3183;
        vec3 _3186;
        vec3 _3188;
        _3183 = vec3(0.0);
        _3186 = vec3(0.0);
        _3188 = vec3(0.0);
        vec3 _3184;
        vec3 _3187;
        vec3 _3189;
        for (int _3190 = 0; _3190 < 14; _3183 = _3184, _3186 = _3187, _3188 = _3189, _3190++)
        {
            float _3199 = 1.0 - (((float(_3190) + _3165) * 0.071428574621677398681640625) * _3152);
            float _3202 = (-log(_3199)) / _3148;
            vec3 _3217 = exp((-(lookTakes - vec3(_3148))) * _3202);
            vec3 _3219 = viewPos + (_3138 * _3202);
            vec2 _3220 = _3219.xz;
            vec2 _3226 = (_3220 - waterLightPlaces[0].xy) * waterLightPlaces[0].z;
            vec2 _3236 = vec2(waterTiles[0].w);
            vec2 _3238 = vec2(waterTiles[0].z - waterTiles[0].w);
            vec4 _3242 = textureLod(waterLightMap, waterTiles[0].xy + clamp(clamp(_3226, vec2(0.0), vec2(1.0)) * waterTiles[0].z, _3236, _3238), 0.0);
            bool _3250;
            if (waterLightPlaces[0].z > 0.0)
            {
                _3250 = all(lessThan(abs(_3226 - vec2(0.5)), vec2(0.499000012874603271484375)));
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
            float _3269;
            if (_3255)
            {
                _3269 = (_3242.y / _3242.w) + waterLightPlaces[0].w;
            }
            else
            {
                _3269 = insideLevel.x + clamp(dot(_3220 - viewPos.xz, insideLevel.yz), -0.300000011920928955078125, 0.300000011920928955078125);
            }
            float _3270 = _3219.y;
            float _3272 = max(_3269 - _3270, 0.0);
            float _3274 = max(_3272, 0.0);
            _3189 = _3188 + (_3217 * exp((lookTakes * (-1.2000000476837158203125)) * _3274));
            vec3 _3475;
            if (_3181)
            {
                vec2 _3296 = _3220 + (_3170 * _3272);
                vec4 _3314 = textureLod(waterPatternMap, _3296 * vec2(0.4000000059604644775390625), max(2.5, log2(max(_3175 * (_3152 / ((14.0 * _3148) * _3199)), 1.0)) - 1.0));
                float _3317 = log2(max(_3272, 0.001000000047497451305389404296875) * 8.3333339691162109375);
                float _3318 = _3317 * 0.666666686534881591796875;
                vec4 _3343 = lightViewProj * vec4(_3219.x, _3270, _3219.z, 1.0);
                vec3 _3349 = ((_3343.xyz / vec3(_3343.w)) * 0.5) + vec3(0.5);
                bool _3357;
                if (shadowsEnabled != 0)
                {
                    _3357 = _3349.z <= 1.0;
                }
                else
                {
                    _3357 = false;
                }
                vec3 _3359;
                _3359 = vec3(-1.0);
                vec3 _3360;
                for (int _3362 = 3; _3362 >= 0; _3359 = _3360, _3362--)
                {
                    vec2 _3376 = (((_3349.xy - vec2(0.5)) * shadowAreas[_3362].x) + vec2(0.5)) + shadowAreas[_3362].yz;
                    vec2 _3378 = abs(_3376 - vec2(0.5));
                    bool _3384;
                    if (_3357)
                    {
                        _3384 = _3362 < shadowCount;
                    }
                    else
                    {
                        _3384 = false;
                    }
                    bool _3395;
                    if (_3384)
                    {
                        _3395 = max(_3378.x, _3378.y) < (0.5 - (2.0 * shadowTexel));
                    }
                    else
                    {
                        _3395 = false;
                    }
                    if (_3395)
                    {
                        _3360 = vec3((vec2(float(_3362 - 2 * (_3362 / 2)), float(_3362 / 2)) + _3376) * shadowSpace, _3349.z);
                    }
                    else
                    {
                        _3360 = _3359;
                    }
                }
                float _3463;
                do
                {
                    if (cloudShadePlace.z <= 0.0)
                    {
                        _3463 = 1.0;
                        break;
                    }
                    vec2 _3440 = ((_3220 - (cloudShadeLook.xy * (_3270 - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
                    vec2 _3442 = abs(_3440 - vec2(0.5));
                    _3463 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _3440, 0.0).x, clamp((0.5 - max(_3442.x, _3442.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((_3270 - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
                    break;
                } while(false);
                _3475 = (_3217 * exp(((-lookTakes) * _3274) / vec3(max(sqrt(1.0 - ((1.0 - (sunDirection.y * sunDirection.y)) * 0.562781393527984619140625)), 0.5)))) * (((((_3359.x < 0.0) ? 1.0 : textureLod(shadowMap, vec3(max(_3359.xy, vec2(0.0)), _3359.z), 0.0)) * _3463) * mix(1.0, textureLod(waterLightMap, waterTiles[0].xy + clamp(clamp((_3296 - waterLightPlaces[0].xy) * waterLightPlaces[0].z, vec2(0.0), vec2(1.0)) * waterTiles[0].z, _3236, _3238), 0.0).x, clamp(_3272 * 10.0, 0.0, 1.0))) * max(mix(1.0, (dot(_3314, clamp(vec4(1.0) - abs(vec4(_3318) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_3318 - 3.0, 0.0, 1.0) * _3314.w)) + (clamp(_3317 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _3314.x, clamp(_3272 * 8.3333339691162109375, 0.0, 1.0))), waterTakes[0].w), 0.0));
            }
            else
            {
                _3475 = vec3(0.0);
            }
            _3184 = _3183 + _3475;
            _3187 = _3186 + _3217;
        }
        vec3 _3480 = exp((-lookTakes) * _371);
        float _3505 = inversesqrt(max(1.15999996662139892578125 - (0.800000011920928955078125 * dot(_3138, -refract(-_3157, vec3(0.0, 1.0, 0.0), 0.750187575817108154296875))), 9.9999997473787516355514526367188e-05));
        _3662 = ((_3133 * _3480) + ((waterColor * ((((ambientCube[2] * 1.0).xyz * (0.89999997615814208984375 * exp(0.89999997615814208984375 * (1.0 + _3171)))) * (_3188 / _3186)) + ((sunColor * (_3183 / _3186)) * ((clamp(_3154, 0.0, 1.0) * 0.5) * (((2.743999958038330078125 * _3505) * _3505) * _3505))))) * (vec3(1.0) - _3480))) * exposure;
    }
    vec3 _3700;
    if (isUnbounded != 0)
    {
        _3700 = _3662;
    }
    else
    {
        vec3 _3699;
        do
        {
            float _3675 = max(_3662.x, max(_3662.y, _3662.z));
            if (_3675 < 0.7599999904632568359375)
            {
                _3699 = _3662;
                break;
            }
            float _3681 = 1.0 - (0.0576000027358531951904296875 / (_3675 + (-0.519999980926513671875)));
            _3699 = mix(mix(vec3(_3681), (_3662 * _3681) / vec3(_3675), vec3(1.0 / ((0.1500000059604644775390625 * (_3675 - _3681)) + 1.0))), mix(_3662, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3662, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3662)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _3700 = _3699;
    }
    finalColor = vec4(max((pow(max(_3700, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), clamp(pass_TEXCOORD0.w * 249.9999847412109375, 0.0, 1.0));
}
