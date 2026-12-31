// Made from water_below.frag.hlsl by tools/build_shaders.py; edit that file instead. 12c2165e11ceba8b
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
    vec3 _2003;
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
        vec3 _1982;
        if (distanceScale.x != 0.0)
        {
            vec3 _1773 = pass_TEXCOORD0.xyz + (_1603 * 0.0500000007450580596923828125);
            float _1775 = 0.3499999940395355224609375 + (0.02999999932944774627685546875 * _401);
            vec2 _1936;
            bool _1937;
            float _1938;
            do
            {
                float _1780;
                float _1785;
                vec2 _1929;
                bool _1930;
                float _1931;
                vec2 _1932;
                bool _1933;
                float _1934;
                float _1779 = _401;
                int _1782 = 1;
                float _1784 = 0.0;
                for (;;)
                {
                    if (_1782 <= 14)
                    {
                        float _1789 = float(_1782);
                        _1785 = (_1789 * 4.285714626312255859375) * sqrt(_1789 * 0.071428574621677398681640625);
                        vec4 _1799 = toClip * vec4(_1773 + (_1603 * _1785), 1.0);
                        _1780 = max(_1799.w, 0.00999999977648258209228515625);
                        vec2 _1813 = vec3(gl_FragCoord.xy + (((_1799.xy / vec2(_1780)) - _825) * sceneSpan.zw), _1780).xy;
                        bool _1824;
                        if (all(greaterThan(_1813, sceneEnds.xy)))
                        {
                            _1824 = all(lessThan(_1813, sceneEnds.zw));
                        }
                        else
                        {
                            _1824 = false;
                        }
                        if (!_1824)
                        {
                            _1929 = _297;
                            _1930 = _296;
                            _1931 = _295;
                            _1932 = gl_FragCoord.xy;
                            _1933 = false;
                            _1934 = 0.0;
                            break;
                        }
                        float _1843 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_1813 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                        bool _1848;
                        if (_1843 < _1780)
                        {
                            _1848 = _1843 > _401;
                        }
                        else
                        {
                            _1848 = false;
                        }
                        bool _1854;
                        if (_1848)
                        {
                            _1854 = _1843 > (min(_1780, _1779) - _1775);
                        }
                        else
                        {
                            _1854 = false;
                        }
                        if (_1854)
                        {
                            float _1861;
                            _1861 = _1785;
                            float _1859;
                            float _1862;
                            float _1858 = _1784;
                            int _1863 = 0;
                            for (; _1863 < 4; _1858 = _1859, _1861 = _1862, _1863++)
                            {
                                float _1869 = 0.5 * (_1858 + _1861);
                                vec4 _1876 = toClip * vec4(_1773 + (_1603 * _1869), 1.0);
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
                                _1862 = _1903 ? _1869 : _1861;
                                _1859 = _1903 ? _1858 : _1869;
                            }
                            vec4 _1910 = toClip * vec4(_1773 + (_1603 * _1861), 1.0);
                            float _1912 = max(_1910.w, 0.00999999977648258209228515625);
                            vec2 _1922 = vec3(gl_FragCoord.xy + (((_1910.xy / vec2(_1912)) - _825) * sceneSpan.zw), _1912).xy;
                            float _1928 = clamp(2.0 - ((2.0 * (min(_1780, _1779) - _1843)) / _1775), 0.0, 1.0);
                            _1929 = _1922;
                            _1930 = true;
                            _1931 = _1928;
                            _1932 = _1922;
                            _1933 = true;
                            _1934 = _1928;
                            break;
                        }
                        _1779 = _1780;
                        _1782++;
                        _1784 = _1785;
                        continue;
                    }
                    else
                    {
                        _1929 = _297;
                        _1930 = _296;
                        _1931 = _295;
                        _1932 = gl_FragCoord.xy;
                        _1933 = false;
                        _1934 = 0.0;
                        break;
                    }
                }
                if (_1933)
                {
                    _1936 = _1929;
                    _1937 = _1930;
                    _1938 = _1931;
                    break;
                }
                _1936 = _1932;
                _1937 = _1933;
                _1938 = _1934;
                break;
            } while(false);
            vec3 _1981;
            if (_1937)
            {
                vec2 _1952 = min(_1936 - sceneEnds.xy, sceneEnds.zw - _1936) / abs(sceneSpan.zw);
                vec3 _1960 = textureLod(texture0, clamp(_1936, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
                _1981 = mix(_1766, mix(_1960 * vec3(0.077399380505084991455078125), pow(max((_1960 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _1960)) / vec3(max(exposure, 9.9999997473787516355514526367188e-05)), vec3(clamp(min(_1952.x, _1952.y) * 8.0, 0.0, 1.0) * _1938));
            }
            else
            {
                _1981 = _1766;
            }
            _1982 = _1981;
        }
        else
        {
            _1982 = _1766;
        }
        float _1984 = 0.04500000178813934326171875 + (_806 * 0.449999988079071044921875);
        float _1988 = _1984 * _1984;
        _2003 = (_1982 + ((sunColor * min(exp(((-2.0) * (1.0 - dot(_1603, _828))) / _1988) / _1988, 40.0 / (1.0 + ((0.0199999995529651641845703125 * _371) * _371)))) * _1542)) * ((1.0 - _1580) * 1.769999980926513671875);
    }
    else
    {
        _2003 = vec3(0.0);
    }
    vec3 _2412;
    if (_1580 > 0.004999999888241291046142578125)
    {
        vec3 _2008 = reflect(-_373, _819);
        vec3 _2015 = normalize(vec3(_2008.x, (-0.00999999977648258209228515625) - abs(_2008.y), _2008.z));
        float _2016 = _2015.y;
        float _2020 = min(pass_TEXCOORD0.w / max(-_2016, 0.0500000007450580596923828125), 25.0);
        bool _2023 = distanceScale.x != 0.0;
        vec3 _2243;
        float _2244;
        float _2245;
        if (_2023)
        {
            vec3 _2027 = pass_TEXCOORD0.xyz + (_2015 * 0.0199999995529651641845703125);
            float _2030 = min((_2020 * 1.5) + 0.5, 25.0);
            float _2032 = 0.60000002384185791015625 + (0.0500000007450580596923828125 * _401);
            vec2 _2195;
            float _2196;
            bool _2197;
            float _2198;
            do
            {
                float _2037;
                float _2042;
                vec2 _2186;
                float _2187;
                bool _2188;
                float _2189;
                vec2 _2190;
                float _2191;
                bool _2192;
                float _2193;
                float _2036 = _401;
                int _2039 = 1;
                float _2041 = 0.0;
                for (;;)
                {
                    if (_2039 <= 14)
                    {
                        float _2047 = float(_2039) * 0.071428574621677398681640625;
                        _2042 = (_2030 * _2047) * sqrt(_2047);
                        vec4 _2056 = toClip * vec4(_2027 + (_2015 * _2042), 1.0);
                        _2037 = max(_2056.w, 0.00999999977648258209228515625);
                        vec2 _2070 = vec3(gl_FragCoord.xy + (((_2056.xy / vec2(_2037)) - _825) * sceneSpan.zw), _2037).xy;
                        bool _2081;
                        if (all(greaterThan(_2070, sceneEnds.xy)))
                        {
                            _2081 = all(lessThan(_2070, sceneEnds.zw));
                        }
                        else
                        {
                            _2081 = false;
                        }
                        if (!_2081)
                        {
                            _2186 = _297;
                            _2187 = _295;
                            _2188 = _296;
                            _2189 = _295;
                            _2190 = gl_FragCoord.xy;
                            _2191 = _2030;
                            _2192 = false;
                            _2193 = 0.0;
                            break;
                        }
                        float _2100 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_2070 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                        bool _2105;
                        if (_2100 < _2037)
                        {
                            _2105 = _2100 > 0.0;
                        }
                        else
                        {
                            _2105 = false;
                        }
                        bool _2111;
                        if (_2105)
                        {
                            _2111 = _2100 > (min(_2037, _2036) - _2032);
                        }
                        else
                        {
                            _2111 = false;
                        }
                        if (_2111)
                        {
                            float _2118;
                            _2118 = _2042;
                            float _2116;
                            float _2119;
                            float _2115 = _2041;
                            int _2120 = 0;
                            for (; _2120 < 4; _2115 = _2116, _2118 = _2119, _2120++)
                            {
                                float _2126 = 0.5 * (_2115 + _2118);
                                vec4 _2133 = toClip * vec4(_2027 + (_2015 * _2126), 1.0);
                                float _2135 = max(_2133.w, 0.00999999977648258209228515625);
                                float _2155 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_2133.xy / vec2(_2135)) - _825) * sceneSpan.zw), _2135).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                                bool _2160;
                                if (_2155 < _2135)
                                {
                                    _2160 = _2155 > 0.0;
                                }
                                else
                                {
                                    _2160 = false;
                                }
                                _2119 = _2160 ? _2126 : _2118;
                                _2116 = _2160 ? _2115 : _2126;
                            }
                            vec4 _2167 = toClip * vec4(_2027 + (_2015 * _2118), 1.0);
                            float _2169 = max(_2167.w, 0.00999999977648258209228515625);
                            vec2 _2179 = vec3(gl_FragCoord.xy + (((_2167.xy / vec2(_2169)) - _825) * sceneSpan.zw), _2169).xy;
                            float _2185 = clamp(2.0 - ((2.0 * (min(_2037, _2036) - _2100)) / _2032), 0.0, 1.0);
                            _2186 = _2179;
                            _2187 = _2118;
                            _2188 = true;
                            _2189 = _2185;
                            _2190 = _2179;
                            _2191 = _2118;
                            _2192 = true;
                            _2193 = _2185;
                            break;
                        }
                        _2036 = _2037;
                        _2039++;
                        _2041 = _2042;
                        continue;
                    }
                    else
                    {
                        _2186 = _297;
                        _2187 = _295;
                        _2188 = _296;
                        _2189 = _295;
                        _2190 = gl_FragCoord.xy;
                        _2191 = _2030;
                        _2192 = false;
                        _2193 = 0.0;
                        break;
                    }
                }
                if (_2192)
                {
                    _2195 = _2186;
                    _2196 = _2187;
                    _2197 = _2188;
                    _2198 = _2189;
                    break;
                }
                _2195 = _2190;
                _2196 = _2191;
                _2197 = _2192;
                _2198 = _2193;
                break;
            } while(false);
            vec3 _2240;
            float _2241;
            float _2242;
            if (_2197)
            {
                vec2 _2212 = min(_2195 - sceneEnds.xy, sceneEnds.zw - _2195) / abs(sceneSpan.zw);
                float _2218 = clamp(min(_2212.x, _2212.y) * 8.0, 0.0, 1.0) * _2198;
                vec3 _2226 = textureLod(texture0, clamp(_2195, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
                _2240 = mix(_2226 * vec3(0.077399380505084991455078125), pow(max((_2226 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _2226)) / vec3(max(exposure, 9.9999997473787516355514526367188e-05));
                _2241 = _2218;
                _2242 = mix(_2020, _2196, _2218);
            }
            else
            {
                _2240 = vec3(0.0);
                _2241 = 0.0;
                _2242 = _2020;
            }
            _2243 = _2240;
            _2244 = _2241;
            _2245 = _2242;
        }
        else
        {
            _2243 = vec3(0.0);
            _2244 = 0.0;
            _2245 = _2020;
        }
        vec3 _2256 = -lookTakes;
        vec3 _2258 = exp(_2256 * _2245);
        float _2260 = max(max((_2016 * min(_2245, 1.0 / max(lookTakes.y, 0.00999999977648258209228515625))) * (-0.5), 0.0), 0.0);
        float _2276 = _828.y;
        float _2302 = inversesqrt(max(1.15999996662139892578125 - (0.800000011920928955078125 * dot(_2015, -refract(-vec3(_828.x, max(_2276, 0.0500000007450580596923828125), _828.z), vec3(0.0, 1.0, 0.0), 0.750187575817108154296875))), 9.9999997473787516355514526367188e-05));
        vec3 _2310 = vec3(1.0) - _2258;
        vec3 _2311 = (waterColor * ((((ambientCube[2] * 1.0).xyz * (0.89999997615814208984375 * exp(0.89999997615814208984375 * (1.0 + _2016)))) * exp((lookTakes * (-1.2000000476837158203125)) * _2260)) + ((sunColor * exp((_2256 * _2260) / vec3(max(sqrt(1.0 - ((1.0 - (sunDirection.y * sunDirection.y)) * 0.562781393527984619140625)), 0.5)))) * ((clamp(_2276, 0.0, 1.0) * 0.5) * (((2.743999958038330078125 * _2302) * _2302) * _2302))))) * _2310;
        vec3 _2313 = _2311 / max(_2310, vec3(0.0500000007450580596923828125));
        vec3 _2405;
        if ((_2244 < 1.0) ? _2023 : false)
        {
            vec4 _2324 = toClip * vec4(pass_TEXCOORD0.xyz + (_2015 * _2245), 1.0);
            float _2326 = max(_2324.w, 0.00999999977648258209228515625);
            vec2 _2356 = sceneEnds.xy + (abs((fract(((vec3(gl_FragCoord.xy + (((_2324.xy / vec2(_2326)) - _825) * sceneSpan.zw), _2326).xy - sceneEnds.xy) / ((abs(sceneSpan.zw) * 2.0) * 2.0)) + vec2(0.5)) * 2.0) - vec2(1.0)) * (sceneEnds.zw - sceneEnds.xy));
            vec3 _2390 = textureLod(texture0, clamp(_2356, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
            _2405 = mix(_2313, mix(_2390 * vec3(0.077399380505084991455078125), pow(max((_2390 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _2390)) / vec3(max(exposure, 9.9999997473787516355514526367188e-05)), vec3(clamp(1.0 - (abs((distanceScale.x / max(distanceScale.y - textureLod(texture1, (_2356 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07)) - _2326) / (1.2000000476837158203125 * _2326)), 0.0, 1.0) * clamp((_2326 * 2.0) - 0.20000000298023223876953125, 0.0, 1.0)));
        }
        else
        {
            _2405 = _2313;
        }
        _2412 = _2003 + ((_2311 + (_2258 * mix(_2405, _2243, vec3(_2244)))) * _1580);
    }
    else
    {
        _2412 = _2003;
    }
    vec2 _2415 = dFdx(pass_TEXCOORD0.xz);
    vec2 _2416 = dFdy(pass_TEXCOORD0.xz);
    float _2418 = max(length(_521), 0.00999999977648258209228515625);
    float _2426 = (min(3.8399998629756737500429153442383e-06 * pow(_2418, 3.4100000858306884765625), 0.2199999988079071044921875) * capMoves.w) * smoothstep(0.300000011920928955078125, 1.5, pass_TEXCOORD0.w);
    vec2 _2428 = _521 / vec2(_2418);
    vec2 _2432 = pass_TEXCOORD0.xz - capMoves.xy;
    float _2434 = clamp(_2426 * 14.28571414947509765625, 0.0, 1.0);
    float _2441 = clamp((sqrt(length(_2415) * length(_2416)) * 1.60000002384185791015625) - 0.4000000059604644775390625, 0.0, 1.0);
    bool _2445;
    if (_449)
    {
        _2445 = _2426 >= 0.0003000000142492353916168212890625;
    }
    else
    {
        _2445 = false;
    }
    bool _2449;
    if (_2445)
    {
        _2449 = _2441 < 1.0;
    }
    else
    {
        _2449 = false;
    }
    float _2937;
    if (_2449)
    {
        vec4 _2456 = textureGrad(texture3, _2432 * 0.12999999523162841796875, _2415 * 0.12999999523162841796875, _2416 * 0.12999999523162841796875);
        vec4 _2465 = textureGrad(texture3, (_2432.yx * 0.4099999964237213134765625) + vec2(0.300000011920928955078125), _2415.yx * 0.4099999964237213134765625, _2416.yx * 0.4099999964237213134765625);
        float _2466 = _2456.x;
        float _2467 = _2465.x;
        vec2 _2474 = ((vec2(_2466, _2467) - vec2(0.4199999868869781494140625)) * 0.60000002384185791015625) + ((vec2(_2467, _2466) - vec2(0.4199999868869781494140625)) * vec2(0.300000011920928955078125, -0.300000011920928955078125));
        float _2475 = _2432.x;
        float _2477 = _2432.y;
        float _2484 = _2428.x;
        float _2486 = _2428.y;
        float _2488 = (_2484 * 0.800000011920928955078125) - (_2486 * 0.60000002384185791015625);
        float _2491 = (_2484 * 0.60000002384185791015625) + (_2486 * 0.800000011920928955078125);
        vec2 _2494 = (_2432 + _2474) * vec2(0.25);
        vec2 _2495 = floor(_2494);
        vec2 _2499 = _2495 - (floor(_2495 * vec2(0.00390625)) * 256.0);
        float _2503 = _2499.x;
        vec3 _2507 = fract(vec3(_2503, _2499.y, 1.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2512 = _2507 + vec3(dot(_2507, _2507.yxz + vec3(33.3300018310546875)));
        float _2520 = (capMoves.z * 0.25) + fract((_2512.xxy + _2512.yxx) * _2512.zyx).x;
        float _2521 = fract(_2520);
        float _2522 = floor(_2520);
        vec3 _2527 = fract(vec3(_2503, _2499.y, 8.0 + (_2522 - 256.0 * trunc(_2522 / 256.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2532 = _2527 + vec3(dot(_2527, _2527.yxz + vec3(33.3300018310546875)));
        vec3 _2538 = fract((_2532.xxy + _2532.yxx) * _2532.zyx);
        vec3 _2542 = fract(((_2538 * 91.0) + vec3(1.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2547 = _2542 + vec3(dot(_2542, _2542.yxz + vec3(33.3300018310546875)));
        vec3 _2553 = fract((_2547.xxy + _2547.yxx) * _2547.zyx);
        float _2557 = (0.300000011920928955078125 * _2434) + 0.0199999995529651641845703125;
        float _2564 = mix(0.449999988079071044921875, 1.0, _2553.x);
        float _2566 = _2553.y - 0.5;
        vec2 _2568 = vec2(-_2486, _2484);
        vec2 _2571 = normalize(_2428 + (_2568 * _2566));
        vec2 _2578 = (((_2494 - _2495) - vec2(0.5)) - ((_2538.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 4.0;
        float _2585 = dot(_2578, vec2(-_2571.y, _2571.x)) / (1.2799999713897705078125 * _2564);
        float _2590 = (1.440000057220458984375 * _2564) * (1.0 - exp(_2521 * (-6.0)));
        float _2600 = dot(_2578, _2571) + ((4.0 * _2564) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2585) * _2566)) + ((0.0500000007450580596923828125 * _2585) * _2585)));
        vec2 _2629 = (vec2((_2475 * 0.800000011920928955078125) - (_2477 * 0.60000002384185791015625), (_2475 * 0.60000002384185791015625) + (_2477 * 0.800000011920928955078125)) + (_2474 * 0.800000011920928955078125)) * vec2(0.3125);
        vec2 _2630 = floor(_2629);
        vec2 _2634 = _2630 - (floor(_2630 * vec2(0.00312500004656612873077392578125)) * 320.0);
        float _2636 = _2634.x;
        vec3 _2640 = fract(vec3(_2636, _2634.y, 2.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2645 = _2640 + vec3(dot(_2640, _2640.yxz + vec3(33.3300018310546875)));
        float _2653 = (capMoves.z * 0.3125) + fract((_2645.xxy + _2645.yxx) * _2645.zyx).x;
        float _2654 = fract(_2653);
        float _2655 = floor(_2653);
        vec3 _2660 = fract(vec3(_2636, _2634.y, 9.0 + (_2655 - 320.0 * trunc(_2655 / 320.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2665 = _2660 + vec3(dot(_2660, _2660.yxz + vec3(33.3300018310546875)));
        vec3 _2671 = fract((_2665.xxy + _2665.yxx) * _2665.zyx);
        vec3 _2675 = fract(((_2671 * 91.0) + vec3(2.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2680 = _2675 + vec3(dot(_2675, _2675.yxz + vec3(33.3300018310546875)));
        vec3 _2686 = fract((_2680.xxy + _2680.yxx) * _2680.zyx);
        float _2695 = mix(0.449999988079071044921875, 1.0, _2686.x);
        float _2697 = _2686.y - 0.5;
        vec2 _2702 = normalize(vec2(_2488, _2491) + (vec2(-_2491, _2488) * _2697));
        vec2 _2709 = (((_2629 - _2630) - vec2(0.5)) - ((_2671.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 3.2000000476837158203125;
        float _2716 = dot(_2709, vec2(-_2702.y, _2702.x)) / (1.02400004863739013671875 * _2695);
        float _2721 = (1.15200006961822509765625 * _2695) * (1.0 - exp(_2654 * (-6.0)));
        float _2731 = dot(_2709, _2702) + ((3.2000000476837158203125 * _2695) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2716) * _2697)) + ((0.0500000007450580596923828125 * _2716) * _2716)));
        float _2762 = _2434 * _2434;
        vec2 _2763 = ((_2432 + vec2(1.7000000476837158203125)) + (_2474 * 1.60000002384185791015625)) * vec2(0.125);
        vec2 _2764 = floor(_2763);
        vec2 _2768 = _2764 - (floor(_2764 * vec2(0.0078125)) * 128.0);
        float _2770 = _2768.x;
        vec3 _2774 = fract(vec3(_2770, _2768.y, 3.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2779 = _2774 + vec3(dot(_2774, _2774.yxz + vec3(33.3300018310546875)));
        float _2787 = (capMoves.z * 0.15625) + fract((_2779.xxy + _2779.yxx) * _2779.zyx).x;
        float _2788 = fract(_2787);
        float _2789 = floor(_2787);
        vec3 _2794 = fract(vec3(_2770, _2768.y, 10.0 + (_2789 - 160.0 * trunc(_2789 / 160.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2799 = _2794 + vec3(dot(_2794, _2794.yxz + vec3(33.3300018310546875)));
        vec3 _2805 = fract((_2799.xxy + _2799.yxx) * _2799.zyx);
        vec3 _2809 = fract(((_2805 * 91.0) + vec3(3.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2814 = _2809 + vec3(dot(_2809, _2809.yxz + vec3(33.3300018310546875)));
        vec3 _2820 = fract((_2814.xxy + _2814.yxx) * _2814.zyx);
        float _2831 = mix(0.449999988079071044921875, 1.0, _2820.x);
        float _2833 = _2820.y - 0.5;
        vec2 _2836 = normalize(_2428 + (_2568 * _2833));
        vec2 _2843 = (((_2763 - _2764) - vec2(0.5)) - ((_2805.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 8.0;
        float _2850 = dot(_2843, vec2(-_2836.y, _2836.x)) / (2.559999942779541015625 * _2831);
        float _2855 = (2.88000011444091796875 * _2831) * (1.0 - exp(_2788 * (-6.0)));
        float _2865 = dot(_2843, _2836) + ((8.0 * _2831) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2850) * _2833)) + ((0.0500000007450580596923828125 * _2850) * _2850)));
        float _2892 = max(max((((((clamp((_2434 - _2538.z) / _2557, 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2553.z)) * ((clamp((_2590 - _2600) / (_2564 * 0.16000001132488250732421875), 0.0, 1.0) * clamp((_2600 / (0.4000000059604644775390625 * _2564)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2600 / max(_2590, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2585)), 0.0, 1.0)) * clamp(_2521 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2521), (((((clamp((_2434 - _2671.z) / _2557, 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2686.z)) * ((clamp((_2721 - _2731) / (_2695 * 0.12800000607967376708984375), 0.0, 1.0) * clamp((_2731 / (0.3200000226497650146484375 * _2695)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2731 / max(_2721, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2716)), 0.0, 1.0)) * clamp(_2654 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2654)), (((((clamp((_2762 - _2805.z) / ((0.300000011920928955078125 * _2762) + 0.0199999995529651641845703125), 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2820.z)) * ((clamp((_2855 - _2865) / (_2831 * 0.3200000226497650146484375), 0.0, 1.0) * clamp((_2865 / (0.800000011920928955078125 * _2831)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2865 / max(_2855, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2850)), 0.0, 1.0)) * clamp(_2788 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2788));
        vec2 _2902 = vec2(-capLines.y, capLines.x);
        _2937 = max(_2892, (clamp((((capCover * capMoves.w) * clamp(_2426 * 100.0, 0.0, 1.0)) - 0.0199999995529651641845703125) * 12.0, 0.0, 1.0) * clamp((textureGrad(texture3, vec2(dot(_2432, capLines) * 0.039999999105930328369140625, (dot(_2432, _2902) * 0.3300000131130218505859375) + ((_2466 - 0.4199999868869781494140625) * 0.25)), vec2(dot(_2415, capLines) * 0.039999999105930328369140625, dot(_2415, _2902) * 0.3300000131130218505859375), vec2(dot(_2416, capLines) * 0.039999999105930328369140625, dot(_2416, _2902) * 0.3300000131130218505859375)).x * 2.2000000476837158203125) - 0.75, 0.0, 1.0)) * 0.800000011920928955078125);
    }
    else
    {
        _2937 = 0.0;
    }
    float _2945;
    if (_2445)
    {
        _2945 = (_2426 * _2441) * 1.5;
    }
    else
    {
        _2945 = 0.0;
    }
    float _2948 = 1.0 - pass_TEXCOORD2.x;
    float _2954;
    if (_2948 > 0.01200000010430812835693359375)
    {
        _2954 = _2948 * 1.14999997615814208984375;
    }
    else
    {
        _2954 = 0.0;
    }
    float _2955 = max(_2954, _2937 * (1.0 - _2441));
    bool _2960;
    if (_2955 <= 0.0)
    {
        _2960 = _2945 > 0.0;
    }
    else
    {
        _2960 = true;
    }
    vec3 _3144;
    if (_2960)
    {
        vec2 _2967 = (_547 + (vec2(0.37000000476837158203125, 0.709999978542327880859375) * _548)) * vec2(0.58823525905609130859375);
        vec2 _2971 = ((_552 + (vec2(0.589999973773956298828125, 0.23000000417232513427734375) * _554)) + vec2(0.800000011920928955078125)) * vec2(0.58823525905609130859375);
        vec4 _2973 = texture(texture3, _2967);
        vec4 _2975 = texture(texture3, _2971);
        float _2985 = 0.4199999868869781494140625 + ((mix(_2973.x, _2975.x, _545) - 0.4199999868869781494140625) * inversesqrt((_545 * _545) + (_627 * _627)));
        bool _2986 = _545 > 0.5;
        float _3073;
        if (_2986)
        {
            vec2 _3033 = dFdx(pass_TEXCOORD0.xz);
            vec2 _3034 = dFdy(pass_TEXCOORD0.xz);
            float _3035 = _3033.x;
            float _3036 = _3034.y;
            float _3038 = _3033.y;
            float _3039 = _3034.x;
            float _3041 = (_3035 * _3036) - (_3038 * _3039);
            vec2 _3050 = vec2((abs(_3041) > 9.9999999600419720025001879548654e-13) ? _3041 : 9.9999999600419720025001879548654e-13);
            vec2 _3051 = ((dFdx(_2971) * _3036) - (dFdy(_2971) * _3038)) / _3050;
            vec2 _3057 = ((dFdy(_2971) * _3035) - (dFdx(_2971) * _3039)) / _3050;
            _3073 = smoothstep(0.25, 0.75, (2.0 * abs((_3051.x * _3057.y) - (_3051.y * _3057.x))) / max(dot(_3051, _3051) + dot(_3057, _3057), 9.9999999747524270787835121154785e-07));
        }
        else
        {
            vec2 _2993 = dFdx(pass_TEXCOORD0.xz);
            vec2 _2994 = dFdy(pass_TEXCOORD0.xz);
            float _2995 = _2993.x;
            float _2996 = _2994.y;
            float _2998 = _2993.y;
            float _2999 = _2994.x;
            float _3001 = (_2995 * _2996) - (_2998 * _2999);
            vec2 _3010 = vec2((abs(_3001) > 9.9999999600419720025001879548654e-13) ? _3001 : 9.9999999600419720025001879548654e-13);
            vec2 _3011 = ((dFdx(_2967) * _2996) - (dFdy(_2967) * _2998)) / _3010;
            vec2 _3017 = ((dFdy(_2967) * _2995) - (dFdx(_2967) * _2999)) / _3010;
            _3073 = smoothstep(0.25, 0.75, (2.0 * abs((_3011.x * _3017.y) - (_3011.y * _3017.x))) / max(dot(_3011, _3011) + dot(_3017, _3017), 9.9999999747524270787835121154785e-07));
        }
        vec4 _3075 = mix(vec4(0.0, 0.60000002384185791015625, 0.5, 0.5), mix(_2973, _2975, vec4(float(_2986))), vec4(_3073));
        float _3096 = (_2955 * mix(1.0, 0.449999988079071044921875 + (1.2999999523162841796875 * texture(texture3, vec2((pass_TEXCOORD0.x * 0.800000011920928955078125) - (pass_TEXCOORD0.z * 0.60000002384185791015625), (pass_TEXCOORD0.x * 0.60000002384185791015625) + (pass_TEXCOORD0.z * 0.800000011920928955078125)) * 0.1369999945163726806640625).x), clamp(1.60000002384185791015625 - _2955, 0.0, 1.0))) + (0.0599999986588954925537109375 * clamp(_2955 * 2.0, 0.0, 1.0));
        float _3101 = max(length(dFdx(pass_TEXCOORD0.xz)), length(dFdy(pass_TEXCOORD0.xz)));
        float _3118 = _3075.y;
        float _3120 = clamp((_3096 - _2985) + 0.20000000298023223876953125, 0.0, 1.0) * mix(0.699999988079071044921875, 1.0, _3118);
        _3144 = mix(_2412, ((ambientCube[2] * 1.0).xyz + (sunColor * (_1542 * clamp(_828.y, 0.0, 1.0)))) * mix(0.60000002384185791015625, 0.25, _3120), vec3(mix((smoothstep(_2985, _2985 + ((mix(0.2199999988079071044921875, 0.119999997317790985107421875, clamp(_2955, 0.0, 1.0)) + (0.4000000059604644775390625 * clamp(_3101 * 12.0, 0.0, 1.0))) * 2.0), _3096) * clamp((_2955 * 6.0) - 0.20000000298023223876953125, 0.0, 1.0)) * mix((_3118 > 0.1500000059604644775390625) ? 1.0 : 0.3499999940395355224609375, 1.0, clamp((_3120 * 2.0) + (_3101 * 300.0), 0.0, 1.0)), 1.0, _2945) * 0.85000002384185791015625));
    }
    else
    {
        _3144 = _2412;
    }
    vec3 _3673;
    if (insidePlain > 0.5)
    {
        vec3 _3533 = _3144 * exposure;
        vec3 _3603;
        do
        {
            if (airHides.y <= 0.0)
            {
                _3603 = _3533;
                break;
            }
            float _3542 = max(length(_391), 0.001000000047497451305389404296875);
            float _3544 = dot(_391, sunDirection) / _3542;
            float _3547 = airAhead * airAhead;
            float _3553 = inversesqrt(max((1.0 + _3547) - ((2.0 * airAhead) * _3544), 9.9999997473787516355514526367188e-05));
            float _3580 = max((viewPos.y - airFloor) * airThinning, -4.0);
            float _3583 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
            float _3584 = _3583 - _3580;
            float _3598;
            if (abs(_3584) > 0.001000000047497451305389404296875)
            {
                _3598 = (exp(-_3580) - exp(-_3583)) / _3584;
            }
            else
            {
                _3598 = exp(-_3580);
            }
            _3603 = mix(((airEven * (1.0 + (_3544 * _3544))) + (airForward * ((((1.0 - _3547) * _3553) * _3553) * _3553))) + airAround, _3533, exp((-airHides) * (_3542 * _3598)));
            break;
        } while(false);
        vec3 _3672;
        do
        {
            if (fogThickness <= 0.0)
            {
                _3672 = _3603;
                break;
            }
            float _3615 = sqrt(dot(_391, _391) * dot(sunDirection.xz, sunDirection.xz));
            float _3624;
            if (_3615 > 9.9999997473787516355514526367188e-05)
            {
                _3624 = clamp(dot(_391.xz, sunDirection.xz) / _3615, 0.0, 1.0);
            }
            else
            {
                _3624 = 0.0;
            }
            float _3649 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
            float _3652 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
            float _3653 = _3652 - _3649;
            float _3667;
            if (abs(_3653) > 0.001000000047497451305389404296875)
            {
                _3667 = (exp(-_3649) - exp(-_3652)) / _3653;
            }
            else
            {
                _3667 = exp(-_3649);
            }
            _3672 = mix(mix(fogColor, fogSunColor, vec3(_3624)) + (fogGlow * pow(clamp(dot(normalize(_391), sunDirection), 0.0, 1.0), 12.0)), _3603, vec3(exp(((-fogThickness) * length(_391)) * _3667)));
            break;
        } while(false);
        _3673 = _3672;
    }
    else
    {
        vec3 _3149 = -_373;
        float _3159 = max(min(lookTakes.x, min(lookTakes.y, lookTakes.z)), 0.001000000047497451305389404296875);
        float _3163 = 1.0 - exp((-_3159) * min(_371, 60.0));
        float _3165 = _828.y;
        vec3 _3168 = vec3(_828.x, max(_3165, 0.0500000007450580596923828125), _828.z);
        vec3 _3171 = refract(-normalize(_3168), vec3(0.0, 1.0, 0.0), 0.750187575817108154296875);
        float _3176 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
        vec2 _3181 = _3171.xz / vec2(_3171.y);
        float _3182 = _3149.y;
        float _3186 = length(_3149.xz - (_3181 * _3182)) * 204.8000030517578125;
        bool _3192;
        if (_832)
        {
            _3192 = sunDirection.y > 0.0;
        }
        else
        {
            _3192 = false;
        }
        vec3 _3194;
        vec3 _3197;
        vec3 _3199;
        _3194 = vec3(0.0);
        _3197 = vec3(0.0);
        _3199 = vec3(0.0);
        vec3 _3195;
        vec3 _3198;
        vec3 _3200;
        for (int _3201 = 0; _3201 < 14; _3194 = _3195, _3197 = _3198, _3199 = _3200, _3201++)
        {
            float _3210 = 1.0 - (((float(_3201) + _3176) * 0.071428574621677398681640625) * _3163);
            float _3213 = (-log(_3210)) / _3159;
            vec3 _3228 = exp((-(lookTakes - vec3(_3159))) * _3213);
            vec3 _3230 = viewPos + (_3149 * _3213);
            vec2 _3231 = _3230.xz;
            vec2 _3237 = (_3231 - waterLightPlaces[0].xy) * waterLightPlaces[0].z;
            vec2 _3247 = vec2(waterTiles[0].w);
            vec2 _3249 = vec2(waterTiles[0].z - waterTiles[0].w);
            vec4 _3253 = textureLod(waterLightMap, waterTiles[0].xy + clamp(clamp(_3237, vec2(0.0), vec2(1.0)) * waterTiles[0].z, _3247, _3249), 0.0);
            bool _3261;
            if (waterLightPlaces[0].z > 0.0)
            {
                _3261 = all(lessThan(abs(_3237 - vec2(0.5)), vec2(0.499000012874603271484375)));
            }
            else
            {
                _3261 = false;
            }
            bool _3266;
            if (_3261)
            {
                _3266 = _3253.w > 0.5;
            }
            else
            {
                _3266 = false;
            }
            float _3280;
            if (_3266)
            {
                _3280 = (_3253.y / _3253.w) + waterLightPlaces[0].w;
            }
            else
            {
                _3280 = insideLevel.x + clamp(dot(_3231 - viewPos.xz, insideLevel.yz), -0.300000011920928955078125, 0.300000011920928955078125);
            }
            float _3281 = _3230.y;
            float _3283 = max(_3280 - _3281, 0.0);
            float _3285 = max(_3283, 0.0);
            _3200 = _3199 + (_3228 * exp((lookTakes * (-1.2000000476837158203125)) * _3285));
            vec3 _3486;
            if (_3192)
            {
                vec2 _3307 = _3231 + (_3181 * _3283);
                vec4 _3325 = textureLod(waterPatternMap, _3307 * vec2(0.4000000059604644775390625), max(2.5, log2(max(_3186 * (_3163 / ((14.0 * _3159) * _3210)), 1.0)) - 1.0));
                float _3328 = log2(max(_3283, 0.001000000047497451305389404296875) * 8.3333339691162109375);
                float _3329 = _3328 * 0.666666686534881591796875;
                vec4 _3354 = lightViewProj * vec4(_3230.x, _3281, _3230.z, 1.0);
                vec3 _3360 = ((_3354.xyz / vec3(_3354.w)) * 0.5) + vec3(0.5);
                bool _3368;
                if (shadowsEnabled != 0)
                {
                    _3368 = _3360.z <= 1.0;
                }
                else
                {
                    _3368 = false;
                }
                vec3 _3370;
                _3370 = vec3(-1.0);
                vec3 _3371;
                for (int _3373 = 3; _3373 >= 0; _3370 = _3371, _3373--)
                {
                    vec2 _3387 = (((_3360.xy - vec2(0.5)) * shadowAreas[_3373].x) + vec2(0.5)) + shadowAreas[_3373].yz;
                    vec2 _3389 = abs(_3387 - vec2(0.5));
                    bool _3395;
                    if (_3368)
                    {
                        _3395 = _3373 < shadowCount;
                    }
                    else
                    {
                        _3395 = false;
                    }
                    bool _3406;
                    if (_3395)
                    {
                        _3406 = max(_3389.x, _3389.y) < (0.5 - (2.0 * shadowTexel));
                    }
                    else
                    {
                        _3406 = false;
                    }
                    if (_3406)
                    {
                        _3371 = vec3((vec2(float(_3373 - 2 * (_3373 / 2)), float(_3373 / 2)) + _3387) * shadowSpace, _3360.z);
                    }
                    else
                    {
                        _3371 = _3370;
                    }
                }
                float _3474;
                do
                {
                    if (cloudShadePlace.z <= 0.0)
                    {
                        _3474 = 1.0;
                        break;
                    }
                    vec2 _3451 = ((_3231 - (cloudShadeLook.xy * (_3281 - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
                    vec2 _3453 = abs(_3451 - vec2(0.5));
                    _3474 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _3451, 0.0).x, clamp((0.5 - max(_3453.x, _3453.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((_3281 - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
                    break;
                } while(false);
                _3486 = (_3228 * exp(((-lookTakes) * _3285) / vec3(max(sqrt(1.0 - ((1.0 - (sunDirection.y * sunDirection.y)) * 0.562781393527984619140625)), 0.5)))) * (((((_3370.x < 0.0) ? 1.0 : textureLod(shadowMap, vec3(max(_3370.xy, vec2(0.0)), _3370.z), 0.0)) * _3474) * mix(1.0, textureLod(waterLightMap, waterTiles[0].xy + clamp(clamp((_3307 - waterLightPlaces[0].xy) * waterLightPlaces[0].z, vec2(0.0), vec2(1.0)) * waterTiles[0].z, _3247, _3249), 0.0).x, clamp(_3283 * 10.0, 0.0, 1.0))) * max(mix(1.0, (dot(_3325, clamp(vec4(1.0) - abs(vec4(_3329) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_3329 - 3.0, 0.0, 1.0) * _3325.w)) + (clamp(_3328 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _3325.x, clamp(_3283 * 8.3333339691162109375, 0.0, 1.0))), waterTakes[0].w), 0.0));
            }
            else
            {
                _3486 = vec3(0.0);
            }
            _3195 = _3194 + _3486;
            _3198 = _3197 + _3228;
        }
        vec3 _3491 = exp((-lookTakes) * _371);
        float _3516 = inversesqrt(max(1.15999996662139892578125 - (0.800000011920928955078125 * dot(_3149, -refract(-_3168, vec3(0.0, 1.0, 0.0), 0.750187575817108154296875))), 9.9999997473787516355514526367188e-05));
        _3673 = ((_3144 * _3491) + ((waterColor * ((((ambientCube[2] * 1.0).xyz * (0.89999997615814208984375 * exp(0.89999997615814208984375 * (1.0 + _3182)))) * (_3199 / _3197)) + ((sunColor * (_3194 / _3197)) * ((clamp(_3165, 0.0, 1.0) * 0.5) * (((2.743999958038330078125 * _3516) * _3516) * _3516))))) * (vec3(1.0) - _3491))) * exposure;
    }
    vec3 _3711;
    if (isUnbounded != 0)
    {
        _3711 = _3673;
    }
    else
    {
        vec3 _3710;
        do
        {
            float _3686 = max(_3673.x, max(_3673.y, _3673.z));
            if (_3686 < 0.7599999904632568359375)
            {
                _3710 = _3673;
                break;
            }
            float _3692 = 1.0 - (0.0576000027358531951904296875 / (_3686 + (-0.519999980926513671875)));
            _3710 = mix(mix(vec3(_3692), (_3673 * _3692) / vec3(_3686), vec3(1.0 / ((0.1500000059604644775390625 * (_3686 - _3692)) + 1.0))), mix(_3673, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3673, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3673)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _3711 = _3710;
    }
    finalColor = vec4(max((pow(max(_3711, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), clamp(pass_TEXCOORD0.w * 249.9999847412109375, 0.0, 1.0));
}
