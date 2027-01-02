// Made from water_below.frag.hlsl by tools/build_shaders.py; edit that file instead. e4e137a2b5012393
float _298;
bool _299;
vec2 _300;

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
uniform vec4 deepens;
uniform vec2 foamLeans;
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
    vec3 _374 = viewPos - pass_TEXCOORD0.xyz;
    float _375 = length(_374);
    vec3 _377 = _374 / vec3(_375);
    vec3 _378 = normalize(pass_TEXCOORD1);
    bool _394;
    if (insidePlain < 0.5)
    {
        _394 = (_375 * min(lookTakes.x, min(lookTakes.y, lookTakes.z))) > 9.0;
    }
    else
    {
        _394 = false;
    }
    bool _401;
    if (insideNearest > 0.0)
    {
        _401 = !gl_FrontFacing;
    }
    else
    {
        _401 = false;
    }
    bool _405;
    if (_401)
    {
        _405 = !_394;
    }
    else
    {
        _405 = false;
    }
    bool _407 = false;
    bool _408 = true;
    if (!_405)
    {
        discard;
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
    float _504 = (ripplesSteep * _499) * clamp((pass_TEXCOORD0.w - 0.004999999888241291046142578125) * 16.666667938232421875, 0.0, 1.0);
    float _511 = abs((fract(waterTurn) * 2.0) - 1.0);
    float _514 = floor(waterTurn);
    vec2 _516 = (pass_TEXCOORD0.xz - pass_TEXCOORD3.xy) + (vec2(0.730000019073486328125, 1.309999942779541015625) * _514);
    float _520 = floor(waterTurn + 0.5);
    vec2 _523 = ((pass_TEXCOORD0.xz - pass_TEXCOORD3.zw) + (vec2(0.730000019073486328125, 1.309999942779541015625) * _520)) + vec2(1.10000002384185791015625, 0.4000000059604644775390625);
    float _524 = _516.x;
    float _526 = _516.y;
    vec4 _537 = texture(texture2, _516 * vec2(0.4000000059604644775390625));
    vec4 _543 = texture(texture2, (vec2((_524 * 0.790000021457672119140625) - (_526 * 0.612999975681304931640625), (_524 * 0.612999975681304931640625) + (_526 * 0.790000021457672119140625)) * vec2(0.108108110725879669189453125)) + vec2(0.37000000476837158203125));
    float _544 = _543.x;
    float _546 = _543.y;
    vec4 _566 = texture(texture2, ((vec2((_524 * 0.36000001430511474609375) + (_526 * 0.933000028133392333984375), (_526 * 0.36000001430511474609375) - (_524 * 0.933000028133392333984375)) * 3.099999904632568359375) * vec2(0.4000000059604644775390625)) + vec2(0.61000001430511474609375));
    float _567 = _566.x;
    float _569 = _566.y;
    float _593 = 1.0 - _511;
    vec2 _594 = dFdx(pass_TEXCOORD0.xz);
    vec2 _595 = dFdy(pass_TEXCOORD0.xz);
    float _596 = _594.x;
    float _597 = _595.y;
    float _599 = _594.y;
    float _600 = _595.x;
    float _602 = (_596 * _597) - (_599 * _600);
    vec2 _611 = vec2((abs(_602) > 9.9999999600419720025001879548654e-13) ? _602 : 9.9999999600419720025001879548654e-13);
    vec2 _612 = ((dFdx(_516) * _597) - (dFdy(_516) * _599)) / _611;
    vec2 _618 = ((dFdy(_516) * _596) - (dFdx(_516) * _600)) / _611;
    float _638 = _523.x;
    float _640 = _523.y;
    vec4 _651 = texture(texture2, _523 * vec2(0.4000000059604644775390625));
    vec4 _657 = texture(texture2, (vec2((_638 * 0.790000021457672119140625) - (_640 * 0.612999975681304931640625), (_638 * 0.612999975681304931640625) + (_640 * 0.790000021457672119140625)) * vec2(0.108108110725879669189453125)) + vec2(0.37000000476837158203125));
    float _658 = _657.x;
    float _660 = _657.y;
    vec4 _680 = texture(texture2, ((vec2((_638 * 0.36000001430511474609375) + (_640 * 0.933000028133392333984375), (_640 * 0.36000001430511474609375) - (_638 * 0.933000028133392333984375)) * 3.099999904632568359375) * vec2(0.4000000059604644775390625)) + vec2(0.61000001430511474609375));
    float _681 = _680.x;
    float _683 = _680.y;
    vec2 _707 = dFdx(pass_TEXCOORD0.xz);
    vec2 _708 = dFdy(pass_TEXCOORD0.xz);
    float _709 = _707.x;
    float _710 = _708.y;
    float _712 = _707.y;
    float _713 = _708.x;
    float _715 = (_709 * _710) - (_712 * _713);
    vec2 _724 = vec2((abs(_715) > 9.9999999600419720025001879548654e-13) ? _715 : 9.9999999600419720025001879548654e-13);
    vec2 _725 = ((dFdx(_523) * _710) - (dFdy(_523) * _712)) / _724;
    vec2 _731 = ((dFdy(_523) * _709) - (dFdx(_523) * _713)) / _724;
    vec4 _751 = (vec4((_537.xy + (vec2((_544 * 0.790000021457672119140625) + (_546 * 0.612999975681304931640625), (_546 * 0.790000021457672119140625) - (_544 * 0.612999975681304931640625)) * 0.800000011920928955078125)) + (vec2((_567 * 0.36000001430511474609375) - (_569 * 0.933000028133392333984375), (_569 * 0.36000001430511474609375) + (_567 * 0.933000028133392333984375)) * 0.60000002384185791015625), (_537.zw + (_543.zw * 0.63999998569488525390625)) + (_566.zw * 0.36000001430511474609375)) * (_593 * (0.20000000298023223876953125 + (0.800000011920928955078125 * smoothstep(0.25, 0.75, (2.0 * abs((_612.x * _618.y) - (_612.y * _618.x))) / max(dot(_612, _612) + dot(_618, _618), 9.9999999747524270787835121154785e-07)))))) + (vec4((_651.xy + (vec2((_658 * 0.790000021457672119140625) + (_660 * 0.612999975681304931640625), (_660 * 0.790000021457672119140625) - (_658 * 0.612999975681304931640625)) * 0.800000011920928955078125)) + (vec2((_681 * 0.36000001430511474609375) - (_683 * 0.933000028133392333984375), (_683 * 0.36000001430511474609375) + (_681 * 0.933000028133392333984375)) * 0.60000002384185791015625), (_651.zw + (_657.zw * 0.63999998569488525390625)) + (_680.zw * 0.36000001430511474609375)) * (_511 * (0.20000000298023223876953125 + (0.800000011920928955078125 * smoothstep(0.25, 0.75, (2.0 * abs((_725.x * _731.y) - (_725.y * _731.x))) / max(dot(_725, _725) + dot(_731, _731), 9.9999999747524270787835121154785e-07))))));
    vec2 _758 = _751.xy;
    vec2 _760 = ((-_378.xz) / vec2(max(_378.y, 0.100000001490116119384765625))) + (_758 * _504);
    vec2 _766 = max(_751.zw - (_758 * _758), vec2(0.0)) * (_504 * _504);
    float _772 = min(sqrt((6.2499998421117197722196578979492e-06 + _766.x) + _766.y), 0.5);
    vec3 _778 = normalize(vec3(-_760.x, 1.0, -_760.y));
    vec3 _785 = normalize((_377 * max(0.02999999932944774627685546875 - dot(-_778, _377), 0.0)) - _778);
    float _787 = max(dot(_785, _377), 0.001000000047497451305389404296875);
    vec4 _791 = vec4(pass_TEXCOORD0.xyz, 1.0);
    vec4 _794 = toClip * _791;
    float _797 = _794.w;
    vec2 _799 = _794.xy / vec2(_797);
    vec3 _802 = normalize(sunDirection);
    bool _806 = any(greaterThan(sunColor, vec3(0.0)));
    float _1516;
    if (_806)
    {
        vec4 _812 = lightViewProj * _791;
        float _1470;
        do
        {
            vec3 _820 = ((_812.xyz / vec3(_812.w)) * 0.5) + vec3(0.5);
            vec3 _821 = dFdx(_820);
            vec3 _822 = dFdy(_820);
            if (shadowsEnabled == 0)
            {
                _1470 = 0.0;
                break;
            }
            float _828 = _802.y;
            if (_828 <= 0.0)
            {
                _1470 = 1.0;
                break;
            }
            float _832 = _820.z;
            if (_832 > 1.0)
            {
                _1470 = 0.0;
                break;
            }
            float _839 = 1.0 - (32.0 * shadowTexel);
            vec2 _843 = _820.xy - vec2(0.5);
            vec2 _848 = abs((_843 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _852 = max(_848.x, _848.y) * 2.0;
            bool _859;
            if (_852 >= _839)
            {
                _859 = shadowCount > 1;
            }
            else
            {
                _859 = false;
            }
            float _873;
            if (_859)
            {
                vec2 _868 = abs((_843 * shadowAreas[1].x) + shadowAreas[1].yz);
                _873 = max(_868.x, _868.y) * 2.0;
            }
            else
            {
                _873 = _852;
            }
            bool _881;
            if (_873 >= _839)
            {
                _881 = shadowCount > 2;
            }
            else
            {
                _881 = false;
            }
            float _895;
            if (_881)
            {
                vec2 _890 = abs((_843 * shadowAreas[2].x) + shadowAreas[2].yz);
                _895 = max(_890.x, _890.y) * 2.0;
            }
            else
            {
                _895 = _873;
            }
            bool _903;
            if (_895 >= _839)
            {
                _903 = shadowCount > 3;
            }
            else
            {
                _903 = false;
            }
            float _917;
            if (_903)
            {
                vec2 _912 = abs((_843 * shadowAreas[3].x) + shadowAreas[3].yz);
                _917 = max(_912.x, _912.y) * 2.0;
            }
            else
            {
                _917 = _895;
            }
            int _918 = _903 ? 3 : (_881 ? 2 : int(_859));
            if (_917 >= _839)
            {
                _1470 = 0.0;
                break;
            }
            float _927 = _821.x;
            float _928 = _822.y;
            float _930 = _821.y;
            float _931 = _822.x;
            float _934 = _821.z;
            float _936 = _822.z;
            float _952 = min(max(sqrt(1.0 - min(_828 * _828, 1.0)) / _828, ((length(vec2((_934 * _928) - (_930 * _936), (_927 * _936) - (_934 * _931))) / max(abs((_927 * _928) - (_930 * _931)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _955 = bvec3(abs(_828) > 0.9900000095367431640625);
            vec3 _958 = normalize(cross(vec3(_955.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _955.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _955.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _802));
            vec2 _966 = (vec2(_958.y, cross(_802, _958).y) * 1.5) * clamp(_952 * 0.25, 0.0, 1.0);
            float _1323;
            if (softShadows != 0)
            {
                float _1322;
                do
                {
                    vec2 _1117 = vec2(float(_918 - 2 * (_918 / 2)), float(_918 / 2));
                    float _1125 = _832 - ((shadowTexelDepth / shadowAreas[_918].x) * (1.0 + (2.5 * _952)));
                    vec3 _1128 = vec3(vec3(((_843 * shadowAreas[_918].x) + vec2(0.5)) + shadowAreas[_918].yz, _832).xy + (_966 * shadowTexel), _1125);
                    float _1131 = tan(sunSize);
                    float _1138 = max(min(9.5 / max(_1131 * shadowAreas[_918].x, 9.9999999747524270787835121154785e-07), _1125 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _1141 = ((_1138 * _1131) * shadowAreas[_918].x) * shadowTexel;
                    float _1145 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _1149 = (((_952 * _1141) / shadowTexel) * shadowTexelDepth) / shadowAreas[_918].x;
                    vec2 _1153 = _1117 + _1128.xy;
                    float _1161;
                    _1161 = 1.0 - textureLod(shadowMap, vec3(_1153 * shadowSpace, _1125), 0.0);
                    for (int _1164 = 0; _1164 < 8; )
                    {
                        float _1168 = float(_1164);
                        float _1171 = (_1168 * 2.3999631404876708984375) + (_1145 * 6.283185482025146484375);
                        vec2 _1178 = vec2(cos(_1171), sin(_1171)) * sqrt((_1168 + 0.5) * 0.125);
                        float _1182 = (-_1149) * length(_1178);
                        _1161 += (1.0 - textureLod(shadowMap, vec3((_1153 + vec3(_1178 * _1141, _1182).xy) * shadowSpace, _1125 + min(_1182, 0.0)), 0.0));
                        _1164++;
                        continue;
                    }
                    bool _1200;
                    if (_1161 >= 0.00999999977648258209228515625)
                    {
                        _1200 = _1161 > 8.9899997711181640625;
                    }
                    else
                    {
                        _1200 = true;
                    }
                    if (_1200)
                    {
                        _1322 = float(_1161 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _1205 = _821.xy;
                    vec2 _1208 = _822.xy;
                    vec2 _1211 = abs(_1205 * shadowAreas[_918].x) + abs(_1208 * shadowAreas[_918].x);
                    float _1218 = min(1.0, (10.0 * shadowTexel) / max(max(_1211.x, _1211.y), 1.0000000116860974230803549289703e-07));
                    float _1220;
                    _1220 = 0.0;
                    float _1221;
                    for (int _1223 = 0; _1223 < 8; _1220 = _1221, _1223++)
                    {
                        float _1229 = float(_1223);
                        float _1230 = _1229 * 2.3999631404876708984375;
                        float _1232 = _1230 + ((1.0 - _1145) * 6.283185482025146484375);
                        float _1238 = sqrt((_1229 + 0.5) * 0.125);
                        vec2 _1241 = ((vec2(cos(_1232), sin(_1232)) * _1238) * 0.5) * _1218;
                        float _1242 = _1241.x;
                        float _1245 = _1241.y;
                        vec2 _1248 = ((_1205 * _1242) * shadowAreas[_918].x) + ((_1208 * _1245) * shadowAreas[_918].x);
                        vec3 _1256 = _1128 + vec3(_1248, min((_1242 * _934) + (_1245 * _936), 0.0));
                        float _1258 = _1230 + (_1145 * 6.283185482025146484375);
                        vec2 _1265 = (((vec2(cos(_1258), sin(_1258)) * _1238) * _1131) * shadowAreas[_918].x) * shadowTexel;
                        float _1270;
                        float _1272;
                        _1270 = 1.0;
                        _1272 = 1.0;
                        float _1267 = 0.0;
                        int _1274 = 0;
                        for (; _1274 < (4 + min(softShadows, 0)); )
                        {
                            float _1284 = ((float(_1274) + 0.5) + (0.5 * _1145)) * 0.25;
                            float _1287 = ((_1138 - 1.0) * _1284) * _1284;
                            float _1268 = 1.0 + _1287;
                            vec2 _1288 = _1265 * _1268;
                            float _1290 = ((-1.0) - _1287) * shadowTexelDepth;
                            float _1291 = _1288.x;
                            vec2 _1297 = _1117 + _1256.xy;
                            float _1301 = _1256.z;
                            float _1271 = textureLod(shadowMap, vec3((_1297 + vec3(_1291, _1288.y, _1290).xy) * shadowSpace, _1301 + min(_1290, 0.0)), 0.0);
                            float _1305 = -_1267;
                            float _1306 = _1305 * shadowTexelDepth;
                            _1267 = _1268;
                            _1270 = _1271;
                            _1272 *= (1.0 - clamp(_1271 - textureLod(shadowMap, vec3((_1297 + vec3(_1291, _1288.y, _1306).xy) * shadowSpace, _1301 + min(_1306, 0.0)), 0.0), 0.0, 1.0));
                            _1274++;
                            continue;
                        }
                        _1221 = _1220 + (_1272 * _1270);
                    }
                    _1322 = _1220 * 0.125;
                    break;
                } while(false);
                _1323 = _1322;
            }
            else
            {
                vec3 _987 = vec3(_821.xy * shadowAreas[_918].x, _934);
                vec3 _992 = vec3(_822.xy * shadowAreas[_918].x, _936);
                float _1002 = shadowTexel * 0.75;
                float _1006 = _832 - ((shadowTexelDepth / shadowAreas[_918].x) * (1.0 + (2.5 * _952)));
                vec2 _1014 = abs(_987.xy) + abs(_992.xy);
                float _1018 = max(max(_1014.x, _1014.y), 1.0000000116860974230803549289703e-07);
                float _1021 = min(1.0, (10.0 * shadowTexel) / _1018);
                float _1022 = 0.560000002384185791015625 * _1021;
                vec3 _1023 = _987 * _1022;
                float _1024 = 0.189999997615814208984375 * _1021;
                vec3 _1025 = _987 * _1024;
                vec3 _1026 = _992 * _1022;
                vec3 _1027 = _992 * _1024;
                float _1029 = shadowTexel * (-0.75);
                vec3 _1031 = (_1025 + _1026) + vec3(_1029, _1029, 0.0);
                vec2 _1035 = vec2(float(_918 - 2 * (_918 / 2)), float(_918 / 2)) + vec3(vec3(((_843 * shadowAreas[_918].x) + vec2(0.5)) + shadowAreas[_918].yz, _832).xy + (_966 * shadowTexel), _1006).xy;
                vec3 _1048 = (_1023 - _1027) + vec3(_1002, _1029, 0.0);
                vec3 _1062 = (_1027 - _1023) + vec3(_1029, _1002, 0.0);
                vec3 _1076 = (vec3(_1002, _1002, 0.0) - _1025) - _1026;
                float _1089 = 2.5 * shadowTexel;
                _1323 = clamp(((((((textureLod(shadowMap, vec3((_1035 + _1031.xy) * shadowSpace, _1006 + min(_1031.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1035 + _1048.xy) * shadowSpace, _1006 + min(_1048.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1035 + _1062.xy) * shadowSpace, _1006 + min(_1062.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1035 + _1076.xy) * shadowSpace, _1006 + min(_1076.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1089 / clamp(1.5 * _1018, shadowTexel * 0.3125, _1089), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _1327 = clamp(((_917 - _839) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _1468;
            if (_1327 > 0.0)
            {
                int _1331 = _918 + 1;
                float _1466;
                if (_1331 < shadowCount)
                {
                    vec3 _1352 = vec3(_821.xy * shadowAreas[_1331].x, _934);
                    vec3 _1357 = vec3(_822.xy * shadowAreas[_1331].x, _936);
                    float _1367 = shadowTexel * 0.75;
                    float _1371 = _832 - ((shadowTexelDepth / shadowAreas[_1331].x) * (1.0 + (2.5 * _952)));
                    vec2 _1379 = abs(_1352.xy) + abs(_1357.xy);
                    float _1383 = max(max(_1379.x, _1379.y), 1.0000000116860974230803549289703e-07);
                    float _1386 = min(1.0, (10.0 * shadowTexel) / _1383);
                    float _1387 = 0.560000002384185791015625 * _1386;
                    vec3 _1388 = _1352 * _1387;
                    float _1389 = 0.189999997615814208984375 * _1386;
                    vec3 _1390 = _1352 * _1389;
                    vec3 _1391 = _1357 * _1387;
                    vec3 _1392 = _1357 * _1389;
                    float _1394 = shadowTexel * (-0.75);
                    vec3 _1396 = (_1390 + _1391) + vec3(_1394, _1394, 0.0);
                    vec2 _1400 = vec2(float(_1331 - 2 * (_1331 / 2)), float(_1331 / 2)) + vec3(vec3(((_843 * shadowAreas[_1331].x) + vec2(0.5)) + shadowAreas[_1331].yz, _832).xy + (_966 * shadowTexel), _1371).xy;
                    vec3 _1413 = (_1388 - _1392) + vec3(_1367, _1394, 0.0);
                    vec3 _1427 = (_1392 - _1388) + vec3(_1394, _1367, 0.0);
                    vec3 _1441 = (vec3(_1367, _1367, 0.0) - _1390) - _1391;
                    float _1454 = 2.5 * shadowTexel;
                    _1466 = clamp(((((((textureLod(shadowMap, vec3((_1400 + _1396.xy) * shadowSpace, _1371 + min(_1396.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1400 + _1413.xy) * shadowSpace, _1371 + min(_1413.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1400 + _1427.xy) * shadowSpace, _1371 + min(_1427.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1400 + _1441.xy) * shadowSpace, _1371 + min(_1441.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1454 / clamp(1.5 * _1383, shadowTexel * 0.3125, _1454), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _1466 = 1.0;
                }
                _1468 = mix(_1323, _1466, _1327);
            }
            else
            {
                _1468 = _1323;
            }
            _1470 = 1.0 - _1468;
            break;
        } while(false);
        float _1514;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1514 = 1.0;
                break;
            }
            vec2 _1491 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1493 = abs(_1491 - vec2(0.5));
            _1514 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1491, 0.0).x, clamp((0.5 - max(_1493.x, _1493.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1516 = (1.0 - _1470) * _1514;
    }
    else
    {
        _1516 = 0.0;
    }
    float _1518;
    _1518 = 0.0;
    float _1519;
    for (int _1521 = -2; _1521 <= 2; _1518 = _1519, _1521++)
    {
        float _1530 = clamp(_787 + ((float(_1521) * 0.60000002384185791015625) * _772), 0.0199999995529651641845703125, 1.0);
        float _1553;
        do
        {
            float _1535 = 1.77688896656036376953125 * (1.0 - (_1530 * _1530));
            if (_1535 >= 1.0)
            {
                _1553 = 1.0;
                break;
            }
            float _1540 = sqrt(1.0 - _1535);
            float _1541 = 1.3329999446868896484375 * _1530;
            float _1544 = (_1541 - _1540) / (_1541 + _1540);
            float _1545 = 1.3329999446868896484375 * _1540;
            float _1548 = (_1530 - _1545) / (_1530 + _1545);
            _1553 = 0.5 * ((_1544 * _1544) + (_1548 * _1548));
            break;
        } while(false);
        _1519 = _1518 + _1553;
    }
    float _1554 = _1518 * 0.20000000298023223876953125;
    vec3 _1972;
    if (_1554 < 0.99500000476837158203125)
    {
        vec3 _1559 = refract(-_377, _785, 1.3329999446868896484375);
        vec3 _1577;
        if (dot(_1559, _1559) > 0.5)
        {
            _1577 = normalize(vec3(_1559.x, max(_1559.y, 0.0199999995529651641845703125), _1559.z));
        }
        else
        {
            _1577 = normalize(vec3(-_377.x, 0.0500000007450580596923828125, -_377.z));
        }
        float _1580 = clamp(sqrt(_772) * 0.800000011920928955078125, 0.0500000007450580596923828125, 0.3499999940395355224609375);
        float _1581 = _1580 * _1580;
        float _1582 = 0.0199999995529651641845703125 + _1581;
        vec3 _1585 = normalize(_1577 + vec3(0.0, _1582, 0.0));
        bool _1594;
        if (skyRow >= 0)
        {
            _1594 = bakedRange <= 0.0;
        }
        else
        {
            _1594 = false;
        }
        vec3 _1740;
        if (_1594)
        {
            float _1649 = clamp((_1580 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
            float _1651 = min(floor(_1649), 4.0);
            float _1653 = exp2(-_1651);
            vec2 _1656 = vec2(2.0, reflectionRows);
            float _1659 = reflectionSize * _1653;
            vec3 _1669 = _1585 / vec3((abs(_1585.x) + abs(_1585.y)) + abs(_1585.z));
            vec2 _1676 = vec2((_1669.x < 0.0) ? (-1.0) : 1.0, (_1669.z < 0.0) ? (-1.0) : 1.0);
            bool _1678 = _1669.y >= 0.0;
            vec2 _1687;
            if (_1678)
            {
                _1687 = _1669.xz;
            }
            else
            {
                _1687 = (vec2(1.0) - abs(_1669.zx)) * _1676;
            }
            float _1697 = float(skyRow);
            float _1708 = exp2((-1.0) - _1651);
            float _1709 = reflectionSize * _1708;
            vec2 _1718;
            if (_1678)
            {
                _1718 = _1669.xz;
            }
            else
            {
                _1718 = (vec2(1.0) - abs(_1669.zx)) * _1676;
            }
            _1740 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1653), _1697) + ((((((_1687 * 0.5) + vec2(0.5)) * (_1659 - 2.0)) + vec2(1.0)) / vec2(_1659)) * _1653)) / _1656, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1708), _1697) + ((((((_1718 * 0.5) + vec2(0.5)) * (_1709 - 2.0)) + vec2(1.0)) / vec2(_1709)) * _1708)) / _1656, 0.0).xyz, vec3(_1649 - _1651));
        }
        else
        {
            vec3 _1645;
            do
            {
                if (bakedRange > 0.0)
                {
                    vec3 _1605 = _1585 * _1585;
                    _1645 = (((ambientCube[int(_1585.x < 0.0)] * _1605.x) + (ambientCube[(_1585.y < 0.0) ? 3 : 2] * _1605.y)) + (ambientCube[(_1585.z < 0.0) ? 5 : 4] * _1605.z)).xyz;
                    break;
                }
                float _1634 = _1585.y;
                _1645 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1634, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1581, _1582, _1634)));
                break;
            } while(false);
            _1740 = _1645;
        }
        vec3 _1951;
        if (distanceScale.x != 0.0)
        {
            float _1749 = 0.3499999940395355224609375 + (0.02999999932944774627685546875 * _797);
            vec2 _1905;
            bool _1906;
            float _1907;
            do
            {
                vec4 _1756 = toClip * vec4(pass_TEXCOORD0.xyz + (_1577 * 0.0500000007450580596923828125), 1.0);
                vec4 _1761 = toClip * vec4(_1577, 0.0);
                float _1764;
                float _1769;
                vec2 _1898;
                bool _1899;
                float _1900;
                vec2 _1901;
                bool _1902;
                float _1903;
                float _1763 = _797;
                int _1766 = 1;
                float _1768 = 0.0;
                for (;;)
                {
                    if (_1766 <= 14)
                    {
                        float _1773 = float(_1766);
                        _1769 = (_1773 * 4.285714626312255859375) * sqrt(_1773 * 0.071428574621677398681640625);
                        vec4 _1778 = _1756 + (_1761 * _1769);
                        _1764 = max(_1778.w, 0.00999999977648258209228515625);
                        vec2 _1792 = vec3(gl_FragCoord.xy + (((_1778.xy / vec2(_1764)) - _799) * sceneSpan.zw), _1764).xy;
                        bool _1803;
                        if (all(greaterThan(_1792, sceneEnds.xy)))
                        {
                            _1803 = all(lessThan(_1792, sceneEnds.zw));
                        }
                        else
                        {
                            _1803 = false;
                        }
                        if (!_1803)
                        {
                            _1898 = _300;
                            _1899 = _299;
                            _1900 = _298;
                            _1901 = gl_FragCoord.xy;
                            _1902 = false;
                            _1903 = 0.0;
                            break;
                        }
                        float _1822 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_1792 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                        bool _1827;
                        if (_1822 < _1764)
                        {
                            _1827 = _1822 > _797;
                        }
                        else
                        {
                            _1827 = false;
                        }
                        bool _1833;
                        if (_1827)
                        {
                            _1833 = _1822 > (min(_1764, _1763) - _1749);
                        }
                        else
                        {
                            _1833 = false;
                        }
                        if (_1833)
                        {
                            float _1840;
                            _1840 = _1769;
                            float _1838;
                            float _1841;
                            float _1837 = _1768;
                            int _1842 = 0;
                            for (; _1842 < 4; _1837 = _1838, _1840 = _1841, _1842++)
                            {
                                float _1848 = 0.5 * (_1837 + _1840);
                                vec4 _1850 = _1756 + (_1761 * _1848);
                                float _1852 = max(_1850.w, 0.00999999977648258209228515625);
                                float _1872 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_1850.xy / vec2(_1852)) - _799) * sceneSpan.zw), _1852).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                                bool _1877;
                                if (_1872 < _1852)
                                {
                                    _1877 = _1872 > _797;
                                }
                                else
                                {
                                    _1877 = false;
                                }
                                _1841 = _1877 ? _1848 : _1840;
                                _1838 = _1877 ? _1837 : _1848;
                            }
                            vec4 _1879 = _1756 + (_1761 * _1840);
                            float _1881 = max(_1879.w, 0.00999999977648258209228515625);
                            vec2 _1891 = vec3(gl_FragCoord.xy + (((_1879.xy / vec2(_1881)) - _799) * sceneSpan.zw), _1881).xy;
                            float _1897 = clamp(2.0 - ((2.0 * (min(_1764, _1763) - _1822)) / _1749), 0.0, 1.0);
                            _1898 = _1891;
                            _1899 = true;
                            _1900 = _1897;
                            _1901 = _1891;
                            _1902 = true;
                            _1903 = _1897;
                            break;
                        }
                        _1763 = _1764;
                        _1766++;
                        _1768 = _1769;
                        continue;
                    }
                    else
                    {
                        _1898 = _300;
                        _1899 = _299;
                        _1900 = _298;
                        _1901 = gl_FragCoord.xy;
                        _1902 = false;
                        _1903 = 0.0;
                        break;
                    }
                }
                if (_1902)
                {
                    _1905 = _1898;
                    _1906 = _1899;
                    _1907 = _1900;
                    break;
                }
                _1905 = _1901;
                _1906 = _1902;
                _1907 = _1903;
                break;
            } while(false);
            vec3 _1950;
            if (_1906)
            {
                vec2 _1921 = min(_1905 - sceneEnds.xy, sceneEnds.zw - _1905) / abs(sceneSpan.zw);
                vec3 _1929 = textureLod(texture0, clamp(_1905, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
                _1950 = mix(_1740, mix(_1929 * vec3(0.077399380505084991455078125), pow(max((_1929 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _1929)) / vec3(max(exposure, 9.9999997473787516355514526367188e-05)), vec3(clamp(min(_1921.x, _1921.y) * 8.0, 0.0, 1.0) * _1907));
            }
            else
            {
                _1950 = _1740;
            }
            _1951 = _1950;
        }
        else
        {
            _1951 = _1740;
        }
        float _1953 = 0.04500000178813934326171875 + (_772 * 0.449999988079071044921875);
        float _1957 = _1953 * _1953;
        _1972 = (_1951 + ((sunColor * min(exp(((-2.0) * (1.0 - dot(_1577, _802))) / _1957) / _1957, 40.0 / (1.0 + ((0.0199999995529651641845703125 * _375) * _375)))) * _1516)) * ((1.0 - _1554) * 1.769999980926513671875);
    }
    else
    {
        _1972 = vec3(0.0);
    }
    vec3 _2375;
    if (_1554 > 0.004999999888241291046142578125)
    {
        vec3 _1977 = reflect(-_377, _785);
        vec3 _1984 = normalize(vec3(_1977.x, (-0.00999999977648258209228515625) - abs(_1977.y), _1977.z));
        float _1985 = _1984.y;
        float _1989 = min(pass_TEXCOORD0.w / max(-_1985, 0.0500000007450580596923828125), 25.0);
        bool _1992 = distanceScale.x != 0.0;
        vec3 _2206;
        float _2207;
        float _2208;
        if (_1992)
        {
            float _1999 = min((_1989 * 1.5) + 0.5, 25.0);
            float _2001 = 0.60000002384185791015625 + (0.0500000007450580596923828125 * _797);
            vec2 _2158;
            float _2159;
            bool _2160;
            float _2161;
            do
            {
                vec4 _2008 = toClip * vec4(pass_TEXCOORD0.xyz + (_1984 * 0.0199999995529651641845703125), 1.0);
                vec4 _2012 = toClip * vec4(_1984.x, _1985, _1984.z, 0.0);
                float _2015;
                float _2020;
                vec2 _2149;
                float _2150;
                bool _2151;
                float _2152;
                vec2 _2153;
                float _2154;
                bool _2155;
                float _2156;
                float _2014 = _797;
                int _2017 = 1;
                float _2019 = 0.0;
                for (;;)
                {
                    if (_2017 <= 14)
                    {
                        float _2025 = float(_2017) * 0.071428574621677398681640625;
                        _2020 = (_1999 * _2025) * sqrt(_2025);
                        vec4 _2029 = _2008 + (_2012 * _2020);
                        _2015 = max(_2029.w, 0.00999999977648258209228515625);
                        vec2 _2043 = vec3(gl_FragCoord.xy + (((_2029.xy / vec2(_2015)) - _799) * sceneSpan.zw), _2015).xy;
                        bool _2054;
                        if (all(greaterThan(_2043, sceneEnds.xy)))
                        {
                            _2054 = all(lessThan(_2043, sceneEnds.zw));
                        }
                        else
                        {
                            _2054 = false;
                        }
                        if (!_2054)
                        {
                            _2149 = _300;
                            _2150 = _298;
                            _2151 = _299;
                            _2152 = _298;
                            _2153 = gl_FragCoord.xy;
                            _2154 = _1999;
                            _2155 = false;
                            _2156 = 0.0;
                            break;
                        }
                        float _2073 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_2043 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                        bool _2078;
                        if (_2073 < _2015)
                        {
                            _2078 = _2073 > 0.0;
                        }
                        else
                        {
                            _2078 = false;
                        }
                        bool _2084;
                        if (_2078)
                        {
                            _2084 = _2073 > (min(_2015, _2014) - _2001);
                        }
                        else
                        {
                            _2084 = false;
                        }
                        if (_2084)
                        {
                            float _2091;
                            _2091 = _2020;
                            float _2089;
                            float _2092;
                            float _2088 = _2019;
                            int _2093 = 0;
                            for (; _2093 < 4; _2088 = _2089, _2091 = _2092, _2093++)
                            {
                                float _2099 = 0.5 * (_2088 + _2091);
                                vec4 _2101 = _2008 + (_2012 * _2099);
                                float _2103 = max(_2101.w, 0.00999999977648258209228515625);
                                float _2123 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_2101.xy / vec2(_2103)) - _799) * sceneSpan.zw), _2103).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                                bool _2128;
                                if (_2123 < _2103)
                                {
                                    _2128 = _2123 > 0.0;
                                }
                                else
                                {
                                    _2128 = false;
                                }
                                _2092 = _2128 ? _2099 : _2091;
                                _2089 = _2128 ? _2088 : _2099;
                            }
                            vec4 _2130 = _2008 + (_2012 * _2091);
                            float _2132 = max(_2130.w, 0.00999999977648258209228515625);
                            vec2 _2142 = vec3(gl_FragCoord.xy + (((_2130.xy / vec2(_2132)) - _799) * sceneSpan.zw), _2132).xy;
                            float _2148 = clamp(2.0 - ((2.0 * (min(_2015, _2014) - _2073)) / _2001), 0.0, 1.0);
                            _2149 = _2142;
                            _2150 = _2091;
                            _2151 = true;
                            _2152 = _2148;
                            _2153 = _2142;
                            _2154 = _2091;
                            _2155 = true;
                            _2156 = _2148;
                            break;
                        }
                        _2014 = _2015;
                        _2017++;
                        _2019 = _2020;
                        continue;
                    }
                    else
                    {
                        _2149 = _300;
                        _2150 = _298;
                        _2151 = _299;
                        _2152 = _298;
                        _2153 = gl_FragCoord.xy;
                        _2154 = _1999;
                        _2155 = false;
                        _2156 = 0.0;
                        break;
                    }
                }
                if (_2155)
                {
                    _2158 = _2149;
                    _2159 = _2150;
                    _2160 = _2151;
                    _2161 = _2152;
                    break;
                }
                _2158 = _2153;
                _2159 = _2154;
                _2160 = _2155;
                _2161 = _2156;
                break;
            } while(false);
            vec3 _2203;
            float _2204;
            float _2205;
            if (_2160)
            {
                vec2 _2175 = min(_2158 - sceneEnds.xy, sceneEnds.zw - _2158) / abs(sceneSpan.zw);
                float _2181 = clamp(min(_2175.x, _2175.y) * 8.0, 0.0, 1.0) * _2161;
                vec3 _2189 = textureLod(texture0, clamp(_2158, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
                _2203 = mix(_2189 * vec3(0.077399380505084991455078125), pow(max((_2189 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _2189)) / vec3(max(exposure, 9.9999997473787516355514526367188e-05));
                _2204 = _2181;
                _2205 = mix(_1989, _2159, _2181);
            }
            else
            {
                _2203 = vec3(0.0);
                _2204 = 0.0;
                _2205 = _1989;
            }
            _2206 = _2203;
            _2207 = _2204;
            _2208 = _2205;
        }
        else
        {
            _2206 = vec3(0.0);
            _2207 = 0.0;
            _2208 = _1989;
        }
        vec3 _2219 = -lookTakes;
        vec3 _2221 = exp(_2219 * _2208);
        float _2223 = max(max((_1985 * min(_2208, 1.0 / max(lookTakes.y, 0.00999999977648258209228515625))) * (-0.5), 0.0), 0.0);
        float _2239 = _802.y;
        float _2265 = inversesqrt(max(1.15999996662139892578125 - (0.800000011920928955078125 * dot(_1984, -refract(-vec3(_802.x, max(_2239, 0.0500000007450580596923828125), _802.z), vec3(0.0, 1.0, 0.0), 0.750187575817108154296875))), 9.9999997473787516355514526367188e-05));
        vec3 _2273 = vec3(1.0) - _2221;
        vec3 _2274 = (waterColor * ((((ambientCube[2] * 1.0).xyz * (0.89999997615814208984375 * exp(0.89999997615814208984375 * (1.0 + _1985)))) * exp((lookTakes * (-1.2000000476837158203125)) * _2223)) + ((sunColor * exp((_2219 * _2223) / vec3(max(sqrt(1.0 - ((1.0 - (sunDirection.y * sunDirection.y)) * 0.562781393527984619140625)), 0.5)))) * ((clamp(_2239, 0.0, 1.0) * 0.5) * (((2.743999958038330078125 * _2265) * _2265) * _2265))))) * _2273;
        vec3 _2276 = _2274 / max(_2273, vec3(0.0500000007450580596923828125));
        vec3 _2368;
        if ((_2207 < 1.0) ? _1992 : false)
        {
            vec4 _2287 = toClip * vec4(pass_TEXCOORD0.xyz + (_1984 * _2208), 1.0);
            float _2289 = max(_2287.w, 0.00999999977648258209228515625);
            vec2 _2319 = sceneEnds.xy + (abs((fract(((vec3(gl_FragCoord.xy + (((_2287.xy / vec2(_2289)) - _799) * sceneSpan.zw), _2289).xy - sceneEnds.xy) / ((abs(sceneSpan.zw) * 2.0) * 2.0)) + vec2(0.5)) * 2.0) - vec2(1.0)) * (sceneEnds.zw - sceneEnds.xy));
            vec3 _2353 = textureLod(texture0, clamp(_2319, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
            _2368 = mix(_2276, mix(_2353 * vec3(0.077399380505084991455078125), pow(max((_2353 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _2353)) / vec3(max(exposure, 9.9999997473787516355514526367188e-05)), vec3(clamp(1.0 - (abs((distanceScale.x / max(distanceScale.y - textureLod(texture1, (_2319 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07)) - _2289) / (1.2000000476837158203125 * _2289)), 0.0, 1.0) * clamp((_2289 * 2.0) - 0.20000000298023223876953125, 0.0, 1.0)));
        }
        else
        {
            _2368 = _2276;
        }
        _2375 = _1972 + ((_2274 + (_2221 * mix(_2368, _2206, vec3(_2207)))) * _1554);
    }
    else
    {
        _2375 = _1972;
    }
    vec2 _2378 = dFdx(pass_TEXCOORD0.xz);
    vec2 _2379 = dFdy(pass_TEXCOORD0.xz);
    float _2381 = max(length(_487), 0.00999999977648258209228515625);
    float _2389 = (min(3.8399998629756737500429153442383e-06 * pow(_2381, 3.4100000858306884765625), 0.2199999988079071044921875) * capMoves.w) * smoothstep(0.300000011920928955078125, 1.5, pass_TEXCOORD0.w);
    vec2 _2391 = _487 / vec2(_2381);
    vec2 _2395 = pass_TEXCOORD0.xz - capMoves.xy;
    float _2397 = clamp(_2389 * 14.28571414947509765625, 0.0, 1.0);
    float _2404 = clamp((sqrt(length(_2378) * length(_2379)) * 1.60000002384185791015625) - 0.4000000059604644775390625, 0.0, 1.0);
    bool _2408;
    if (_414)
    {
        _2408 = _2389 >= 0.0003000000142492353916168212890625;
    }
    else
    {
        _2408 = false;
    }
    bool _2412;
    if (_2408)
    {
        _2412 = _2404 < 1.0;
    }
    else
    {
        _2412 = false;
    }
    float _2900;
    if (_2412)
    {
        vec4 _2419 = textureGrad(texture3, _2395 * 0.12999999523162841796875, _2378 * 0.12999999523162841796875, _2379 * 0.12999999523162841796875);
        vec4 _2428 = textureGrad(texture3, (_2395.yx * 0.4099999964237213134765625) + vec2(0.300000011920928955078125), _2378.yx * 0.4099999964237213134765625, _2379.yx * 0.4099999964237213134765625);
        float _2429 = _2419.x;
        float _2430 = _2428.x;
        vec2 _2437 = ((vec2(_2429, _2430) - vec2(0.4199999868869781494140625)) * 0.60000002384185791015625) + ((vec2(_2430, _2429) - vec2(0.4199999868869781494140625)) * vec2(0.300000011920928955078125, -0.300000011920928955078125));
        float _2438 = _2395.x;
        float _2440 = _2395.y;
        float _2447 = _2391.x;
        float _2449 = _2391.y;
        float _2451 = (_2447 * 0.800000011920928955078125) - (_2449 * 0.60000002384185791015625);
        float _2454 = (_2447 * 0.60000002384185791015625) + (_2449 * 0.800000011920928955078125);
        vec2 _2457 = (_2395 + _2437) * vec2(0.25);
        vec2 _2458 = floor(_2457);
        vec2 _2462 = _2458 - (floor(_2458 * vec2(0.00390625)) * 256.0);
        float _2466 = _2462.x;
        vec3 _2470 = fract(vec3(_2466, _2462.y, 1.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2475 = _2470 + vec3(dot(_2470, _2470.yxz + vec3(33.3300018310546875)));
        float _2483 = (capMoves.z * 0.25) + fract((_2475.xxy + _2475.yxx) * _2475.zyx).x;
        float _2484 = fract(_2483);
        float _2485 = floor(_2483);
        vec3 _2490 = fract(vec3(_2466, _2462.y, 8.0 + (_2485 - 256.0 * trunc(_2485 / 256.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2495 = _2490 + vec3(dot(_2490, _2490.yxz + vec3(33.3300018310546875)));
        vec3 _2501 = fract((_2495.xxy + _2495.yxx) * _2495.zyx);
        vec3 _2505 = fract(((_2501 * 91.0) + vec3(1.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2510 = _2505 + vec3(dot(_2505, _2505.yxz + vec3(33.3300018310546875)));
        vec3 _2516 = fract((_2510.xxy + _2510.yxx) * _2510.zyx);
        float _2520 = (0.300000011920928955078125 * _2397) + 0.0199999995529651641845703125;
        float _2527 = mix(0.449999988079071044921875, 1.0, _2516.x);
        float _2529 = _2516.y - 0.5;
        vec2 _2531 = vec2(-_2449, _2447);
        vec2 _2534 = normalize(_2391 + (_2531 * _2529));
        vec2 _2541 = (((_2457 - _2458) - vec2(0.5)) - ((_2501.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 4.0;
        float _2548 = dot(_2541, vec2(-_2534.y, _2534.x)) / (1.2799999713897705078125 * _2527);
        float _2553 = (1.440000057220458984375 * _2527) * (1.0 - exp(_2484 * (-6.0)));
        float _2563 = dot(_2541, _2534) + ((4.0 * _2527) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2548) * _2529)) + ((0.0500000007450580596923828125 * _2548) * _2548)));
        vec2 _2592 = (vec2((_2438 * 0.800000011920928955078125) - (_2440 * 0.60000002384185791015625), (_2438 * 0.60000002384185791015625) + (_2440 * 0.800000011920928955078125)) + (_2437 * 0.800000011920928955078125)) * vec2(0.3125);
        vec2 _2593 = floor(_2592);
        vec2 _2597 = _2593 - (floor(_2593 * vec2(0.00312500004656612873077392578125)) * 320.0);
        float _2599 = _2597.x;
        vec3 _2603 = fract(vec3(_2599, _2597.y, 2.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2608 = _2603 + vec3(dot(_2603, _2603.yxz + vec3(33.3300018310546875)));
        float _2616 = (capMoves.z * 0.3125) + fract((_2608.xxy + _2608.yxx) * _2608.zyx).x;
        float _2617 = fract(_2616);
        float _2618 = floor(_2616);
        vec3 _2623 = fract(vec3(_2599, _2597.y, 9.0 + (_2618 - 320.0 * trunc(_2618 / 320.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2628 = _2623 + vec3(dot(_2623, _2623.yxz + vec3(33.3300018310546875)));
        vec3 _2634 = fract((_2628.xxy + _2628.yxx) * _2628.zyx);
        vec3 _2638 = fract(((_2634 * 91.0) + vec3(2.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2643 = _2638 + vec3(dot(_2638, _2638.yxz + vec3(33.3300018310546875)));
        vec3 _2649 = fract((_2643.xxy + _2643.yxx) * _2643.zyx);
        float _2658 = mix(0.449999988079071044921875, 1.0, _2649.x);
        float _2660 = _2649.y - 0.5;
        vec2 _2665 = normalize(vec2(_2451, _2454) + (vec2(-_2454, _2451) * _2660));
        vec2 _2672 = (((_2592 - _2593) - vec2(0.5)) - ((_2634.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 3.2000000476837158203125;
        float _2679 = dot(_2672, vec2(-_2665.y, _2665.x)) / (1.02400004863739013671875 * _2658);
        float _2684 = (1.15200006961822509765625 * _2658) * (1.0 - exp(_2617 * (-6.0)));
        float _2694 = dot(_2672, _2665) + ((3.2000000476837158203125 * _2658) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2679) * _2660)) + ((0.0500000007450580596923828125 * _2679) * _2679)));
        float _2725 = _2397 * _2397;
        vec2 _2726 = ((_2395 + vec2(1.7000000476837158203125)) + (_2437 * 1.60000002384185791015625)) * vec2(0.125);
        vec2 _2727 = floor(_2726);
        vec2 _2731 = _2727 - (floor(_2727 * vec2(0.0078125)) * 128.0);
        float _2733 = _2731.x;
        vec3 _2737 = fract(vec3(_2733, _2731.y, 3.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2742 = _2737 + vec3(dot(_2737, _2737.yxz + vec3(33.3300018310546875)));
        float _2750 = (capMoves.z * 0.15625) + fract((_2742.xxy + _2742.yxx) * _2742.zyx).x;
        float _2751 = fract(_2750);
        float _2752 = floor(_2750);
        vec3 _2757 = fract(vec3(_2733, _2731.y, 10.0 + (_2752 - 160.0 * trunc(_2752 / 160.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2762 = _2757 + vec3(dot(_2757, _2757.yxz + vec3(33.3300018310546875)));
        vec3 _2768 = fract((_2762.xxy + _2762.yxx) * _2762.zyx);
        vec3 _2772 = fract(((_2768 * 91.0) + vec3(3.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2777 = _2772 + vec3(dot(_2772, _2772.yxz + vec3(33.3300018310546875)));
        vec3 _2783 = fract((_2777.xxy + _2777.yxx) * _2777.zyx);
        float _2794 = mix(0.449999988079071044921875, 1.0, _2783.x);
        float _2796 = _2783.y - 0.5;
        vec2 _2799 = normalize(_2391 + (_2531 * _2796));
        vec2 _2806 = (((_2726 - _2727) - vec2(0.5)) - ((_2768.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 8.0;
        float _2813 = dot(_2806, vec2(-_2799.y, _2799.x)) / (2.559999942779541015625 * _2794);
        float _2818 = (2.88000011444091796875 * _2794) * (1.0 - exp(_2751 * (-6.0)));
        float _2828 = dot(_2806, _2799) + ((8.0 * _2794) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2813) * _2796)) + ((0.0500000007450580596923828125 * _2813) * _2813)));
        float _2855 = max(max((((((clamp((_2397 - _2501.z) / _2520, 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2516.z)) * ((clamp((_2553 - _2563) / (_2527 * 0.16000001132488250732421875), 0.0, 1.0) * clamp((_2563 / (0.4000000059604644775390625 * _2527)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2563 / max(_2553, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2548)), 0.0, 1.0)) * clamp(_2484 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2484), (((((clamp((_2397 - _2634.z) / _2520, 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2649.z)) * ((clamp((_2684 - _2694) / (_2658 * 0.12800000607967376708984375), 0.0, 1.0) * clamp((_2694 / (0.3200000226497650146484375 * _2658)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2694 / max(_2684, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2679)), 0.0, 1.0)) * clamp(_2617 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2617)), (((((clamp((_2725 - _2768.z) / ((0.300000011920928955078125 * _2725) + 0.0199999995529651641845703125), 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2783.z)) * ((clamp((_2818 - _2828) / (_2794 * 0.3200000226497650146484375), 0.0, 1.0) * clamp((_2828 / (0.800000011920928955078125 * _2794)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2828 / max(_2818, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2813)), 0.0, 1.0)) * clamp(_2751 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2751));
        vec2 _2865 = vec2(-capLines.y, capLines.x);
        _2900 = max(_2855, (clamp((((capCover * capMoves.w) * clamp(_2389 * 100.0, 0.0, 1.0)) - 0.0199999995529651641845703125) * 12.0, 0.0, 1.0) * clamp((textureGrad(texture3, vec2(dot(_2395, capLines) * 0.039999999105930328369140625, (dot(_2395, _2865) * 0.3300000131130218505859375) + ((_2429 - 0.4199999868869781494140625) * 0.25)), vec2(dot(_2378, capLines) * 0.039999999105930328369140625, dot(_2378, _2865) * 0.3300000131130218505859375), vec2(dot(_2379, capLines) * 0.039999999105930328369140625, dot(_2379, _2865) * 0.3300000131130218505859375)).x * 2.2000000476837158203125) - 0.75, 0.0, 1.0)) * 0.800000011920928955078125);
    }
    else
    {
        _2900 = 0.0;
    }
    float _2908;
    if (_2408)
    {
        _2908 = (_2389 * _2404) * 1.5;
    }
    else
    {
        _2908 = 0.0;
    }
    float _2911 = 1.0 - pass_TEXCOORD2.x;
    float _2917;
    if (_2911 > 0.01200000010430812835693359375)
    {
        _2917 = _2911 * 1.14999997615814208984375;
    }
    else
    {
        _2917 = 0.0;
    }
    float _2918 = max(_2917, _2900 * (1.0 - _2404));
    bool _2923;
    if (_2918 <= 0.0)
    {
        _2923 = _2908 > 0.0;
    }
    else
    {
        _2923 = true;
    }
    vec3 _3115;
    if (_2923)
    {
        vec2 _2931 = pass_TEXCOORD0.xz - (foamLeans * pass_TEXCOORD0.y);
        vec2 _2935 = ((_2931 - pass_TEXCOORD3.xy) + (vec2(0.37000000476837158203125, 0.709999978542327880859375) * _514)) * vec2(0.58823525905609130859375);
        vec2 _2940 = (((_2931 - pass_TEXCOORD3.zw) + (vec2(0.589999973773956298828125, 0.23000000417232513427734375) * _520)) + vec2(0.800000011920928955078125)) * vec2(0.58823525905609130859375);
        vec4 _2942 = texture(texture3, _2935);
        vec4 _2944 = texture(texture3, _2940);
        float _2954 = 0.4199999868869781494140625 + ((mix(_2942.x, _2944.x, _511) - 0.4199999868869781494140625) * inversesqrt((_511 * _511) + (_593 * _593)));
        bool _2955 = _511 > 0.5;
        float _3042;
        if (_2955)
        {
            vec2 _3002 = dFdx(_2931);
            vec2 _3003 = dFdy(_2931);
            float _3004 = _3002.x;
            float _3005 = _3003.y;
            float _3007 = _3002.y;
            float _3008 = _3003.x;
            float _3010 = (_3004 * _3005) - (_3007 * _3008);
            vec2 _3019 = vec2((abs(_3010) > 9.9999999600419720025001879548654e-13) ? _3010 : 9.9999999600419720025001879548654e-13);
            vec2 _3020 = ((dFdx(_2940) * _3005) - (dFdy(_2940) * _3007)) / _3019;
            vec2 _3026 = ((dFdy(_2940) * _3004) - (dFdx(_2940) * _3008)) / _3019;
            _3042 = smoothstep(0.25, 0.75, (2.0 * abs((_3020.x * _3026.y) - (_3020.y * _3026.x))) / max(dot(_3020, _3020) + dot(_3026, _3026), 9.9999999747524270787835121154785e-07));
        }
        else
        {
            vec2 _2962 = dFdx(_2931);
            vec2 _2963 = dFdy(_2931);
            float _2964 = _2962.x;
            float _2965 = _2963.y;
            float _2967 = _2962.y;
            float _2968 = _2963.x;
            float _2970 = (_2964 * _2965) - (_2967 * _2968);
            vec2 _2979 = vec2((abs(_2970) > 9.9999999600419720025001879548654e-13) ? _2970 : 9.9999999600419720025001879548654e-13);
            vec2 _2980 = ((dFdx(_2935) * _2965) - (dFdy(_2935) * _2967)) / _2979;
            vec2 _2986 = ((dFdy(_2935) * _2964) - (dFdx(_2935) * _2968)) / _2979;
            _3042 = smoothstep(0.25, 0.75, (2.0 * abs((_2980.x * _2986.y) - (_2980.y * _2986.x))) / max(dot(_2980, _2980) + dot(_2986, _2986), 9.9999999747524270787835121154785e-07));
        }
        vec4 _3044 = mix(vec4(0.0, 0.60000002384185791015625, 0.5, 0.5), mix(_2942, _2944, vec4(float(_2955))), vec4(_3042));
        float _3045 = _2931.x;
        float _3047 = _2931.y;
        float _3067 = (_2918 * mix(1.0, 0.449999988079071044921875 + (1.2999999523162841796875 * texture(texture3, vec2((_3045 * 0.800000011920928955078125) - (_3047 * 0.60000002384185791015625), (_3045 * 0.60000002384185791015625) + (_3047 * 0.800000011920928955078125)) * 0.1369999945163726806640625).x), clamp(1.60000002384185791015625 - _2918, 0.0, 1.0))) + (0.0599999986588954925537109375 * clamp(_2918 * 2.0, 0.0, 1.0));
        float _3072 = max(length(dFdx(_2931)), length(dFdy(_2931)));
        float _3089 = _3044.y;
        float _3091 = clamp((_3067 - _2954) + 0.20000000298023223876953125, 0.0, 1.0) * mix(0.699999988079071044921875, 1.0, _3089);
        _3115 = mix(_2375, ((ambientCube[2] * 1.0).xyz + (sunColor * (_1516 * clamp(_802.y, 0.0, 1.0)))) * mix(0.60000002384185791015625, 0.25, _3091), vec3(mix((smoothstep(_2954, _2954 + ((mix(0.2199999988079071044921875, 0.119999997317790985107421875, clamp(_2918, 0.0, 1.0)) + (0.4000000059604644775390625 * clamp(_3072 * 12.0, 0.0, 1.0))) * 2.0), _3067) * clamp((_2918 * 6.0) - 0.20000000298023223876953125, 0.0, 1.0)) * mix((_3089 > 0.1500000059604644775390625) ? 1.0 : 0.3499999940395355224609375, 1.0, clamp((_3091 * 2.0) + (_3072 * 300.0), 0.0, 1.0)), 1.0, _2908) * 0.85000002384185791015625));
    }
    else
    {
        _3115 = _2375;
    }
    vec3 _3651;
    if (insidePlain > 0.5)
    {
        vec3 _3509 = _3115 * exposure;
        vec3 _3580;
        do
        {
            if (airHides.y <= 0.0)
            {
                _3580 = _3509;
                break;
            }
            vec3 _3517 = pass_TEXCOORD0.xyz - viewPos;
            float _3519 = max(length(_3517), 0.001000000047497451305389404296875);
            float _3521 = dot(_3517, sunDirection) / _3519;
            float _3524 = airAhead * airAhead;
            float _3530 = inversesqrt(max((1.0 + _3524) - ((2.0 * airAhead) * _3521), 9.9999997473787516355514526367188e-05));
            float _3557 = max((viewPos.y - airFloor) * airThinning, -4.0);
            float _3560 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
            float _3561 = _3560 - _3557;
            float _3575;
            if (abs(_3561) > 0.001000000047497451305389404296875)
            {
                _3575 = (exp(-_3557) - exp(-_3560)) / _3561;
            }
            else
            {
                _3575 = exp(-_3557);
            }
            _3580 = mix(((airEven * (1.0 + (_3521 * _3521))) + (airForward * ((((1.0 - _3524) * _3530) * _3530) * _3530))) + airAround, _3509, exp((-airHides) * (_3519 * _3575)));
            break;
        } while(false);
        vec3 _3650;
        do
        {
            if (fogThickness <= 0.0)
            {
                _3650 = _3580;
                break;
            }
            vec3 _3588 = pass_TEXCOORD0.xyz - viewPos;
            float _3593 = sqrt(dot(_3588, _3588) * dot(sunDirection.xz, sunDirection.xz));
            float _3602;
            if (_3593 > 9.9999997473787516355514526367188e-05)
            {
                _3602 = clamp(dot(_3588.xz, sunDirection.xz) / _3593, 0.0, 1.0);
            }
            else
            {
                _3602 = 0.0;
            }
            float _3627 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
            float _3630 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
            float _3631 = _3630 - _3627;
            float _3645;
            if (abs(_3631) > 0.001000000047497451305389404296875)
            {
                _3645 = (exp(-_3627) - exp(-_3630)) / _3631;
            }
            else
            {
                _3645 = exp(-_3627);
            }
            _3650 = mix(mix(fogColor, fogSunColor, vec3(_3602)) + (fogGlow * pow(clamp(dot(normalize(_3588), sunDirection), 0.0, 1.0), 12.0)), _3580, vec3(exp(((-fogThickness) * length(_3588)) * _3645)));
            break;
        } while(false);
        _3651 = _3650;
    }
    else
    {
        vec3 _3120 = -_377;
        float _3130 = max(min(lookTakes.x, min(lookTakes.y, lookTakes.z)), 0.001000000047497451305389404296875);
        float _3134 = 1.0 - exp((-_3130) * min(_375, 60.0));
        float _3136 = _802.y;
        vec3 _3139 = vec3(_802.x, max(_3136, 0.0500000007450580596923828125), _802.z);
        vec3 _3142 = refract(-normalize(_3139), vec3(0.0, 1.0, 0.0), 0.750187575817108154296875);
        float _3147 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
        vec2 _3152 = _3142.xz / vec2(_3142.y);
        float _3153 = _3120.y;
        float _3157 = length(_3120.xz - (_3152 * _3153)) * 204.8000030517578125;
        bool _3163;
        if (_806)
        {
            _3163 = sunDirection.y > 0.0;
        }
        else
        {
            _3163 = false;
        }
        vec3 _3165;
        vec3 _3168;
        vec3 _3170;
        _3165 = vec3(0.0);
        _3168 = vec3(0.0);
        _3170 = vec3(0.0);
        vec3 _3166;
        vec3 _3169;
        vec3 _3171;
        for (int _3172 = 0; _3172 < 14; _3165 = _3166, _3168 = _3169, _3170 = _3171, _3172++)
        {
            float _3181 = 1.0 - (((float(_3172) + _3147) * 0.071428574621677398681640625) * _3134);
            float _3184 = (-log(_3181)) / _3130;
            vec3 _3199 = exp((-(lookTakes - vec3(_3130))) * _3184);
            vec3 _3201 = viewPos + (_3120 * _3184);
            vec2 _3202 = _3201.xz;
            vec2 _3208 = (_3202 - waterLightPlaces[0].xy) * waterLightPlaces[0].z;
            vec2 _3218 = vec2(waterTiles[0].w);
            vec2 _3220 = vec2(waterTiles[0].z - waterTiles[0].w);
            vec4 _3224 = textureLod(waterLightMap, waterTiles[0].xy + clamp(clamp(_3208, vec2(0.0), vec2(1.0)) * waterTiles[0].z, _3218, _3220), 0.0);
            bool _3232;
            if (waterLightPlaces[0].z > 0.0)
            {
                _3232 = all(lessThan(abs(_3208 - vec2(0.5)), vec2(0.499000012874603271484375)));
            }
            else
            {
                _3232 = false;
            }
            bool _3237;
            if (_3232)
            {
                _3237 = _3224.w > 0.5;
            }
            else
            {
                _3237 = false;
            }
            float _3256;
            if (_3237)
            {
                _3256 = (_3224.y / _3224.w) + waterLightPlaces[0].w;
            }
            else
            {
                _3256 = insideLevel.x + clamp(dot(_3202 - viewPos.xz, insideLevel.yz), -0.300000011920928955078125, 0.300000011920928955078125);
            }
            float _3257 = _3201.y;
            float _3259 = max(_3256 - _3257, 0.0);
            float _3261 = max(_3259, 0.0);
            _3171 = _3170 + (_3199 * exp((lookTakes * (-1.2000000476837158203125)) * _3261));
            vec3 _3462;
            if (_3163)
            {
                vec2 _3283 = _3202 + (_3152 * _3259);
                vec4 _3301 = textureLod(waterPatternMap, _3283 * vec2(0.4000000059604644775390625), max(2.5, log2(max(_3157 * (_3134 / ((14.0 * _3130) * _3181)), 1.0)) - 1.0));
                float _3304 = log2(max(_3259, 0.001000000047497451305389404296875) * 8.3333339691162109375);
                float _3305 = _3304 * 0.666666686534881591796875;
                vec4 _3330 = lightViewProj * vec4(_3201.x, _3257, _3201.z, 1.0);
                vec3 _3336 = ((_3330.xyz / vec3(_3330.w)) * 0.5) + vec3(0.5);
                bool _3344;
                if (shadowsEnabled != 0)
                {
                    _3344 = _3336.z <= 1.0;
                }
                else
                {
                    _3344 = false;
                }
                vec3 _3346;
                _3346 = vec3(-1.0);
                vec3 _3347;
                for (int _3349 = 3; _3349 >= 0; _3346 = _3347, _3349--)
                {
                    vec2 _3363 = (((_3336.xy - vec2(0.5)) * shadowAreas[_3349].x) + vec2(0.5)) + shadowAreas[_3349].yz;
                    vec2 _3365 = abs(_3363 - vec2(0.5));
                    bool _3371;
                    if (_3344)
                    {
                        _3371 = _3349 < shadowCount;
                    }
                    else
                    {
                        _3371 = false;
                    }
                    bool _3382;
                    if (_3371)
                    {
                        _3382 = max(_3365.x, _3365.y) < (0.5 - (2.0 * shadowTexel));
                    }
                    else
                    {
                        _3382 = false;
                    }
                    if (_3382)
                    {
                        _3347 = vec3((vec2(float(_3349 - 2 * (_3349 / 2)), float(_3349 / 2)) + _3363) * shadowSpace, _3336.z);
                    }
                    else
                    {
                        _3347 = _3346;
                    }
                }
                float _3450;
                do
                {
                    if (cloudShadePlace.z <= 0.0)
                    {
                        _3450 = 1.0;
                        break;
                    }
                    vec2 _3427 = ((_3202 - (cloudShadeLook.xy * (_3257 - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
                    vec2 _3429 = abs(_3427 - vec2(0.5));
                    _3450 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _3427, 0.0).x, clamp((0.5 - max(_3429.x, _3429.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((_3257 - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
                    break;
                } while(false);
                _3462 = (_3199 * exp(((-lookTakes) * _3261) / vec3(max(sqrt(1.0 - ((1.0 - (sunDirection.y * sunDirection.y)) * 0.562781393527984619140625)), 0.5)))) * (((((_3346.x < 0.0) ? 1.0 : textureLod(shadowMap, vec3(max(_3346.xy, vec2(0.0)), _3346.z), 0.0)) * _3450) * mix(1.0, textureLod(waterLightMap, waterTiles[0].xy + clamp(clamp((_3283 - waterLightPlaces[0].xy) * waterLightPlaces[0].z, vec2(0.0), vec2(1.0)) * waterTiles[0].z, _3218, _3220), 0.0).x, clamp(_3259 * 10.0, 0.0, 1.0))) * max(mix(1.0, (dot(_3301, clamp(vec4(1.0) - abs(vec4(_3305) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_3305 - 3.0, 0.0, 1.0) * _3301.w)) + (clamp(_3304 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _3301.x, clamp(_3259 * 8.3333339691162109375, 0.0, 1.0))), waterTakes[0].w), 0.0));
            }
            else
            {
                _3462 = vec3(0.0);
            }
            _3166 = _3165 + _3462;
            _3169 = _3168 + _3199;
        }
        vec3 _3467 = exp((-lookTakes) * _375);
        float _3492 = inversesqrt(max(1.15999996662139892578125 - (0.800000011920928955078125 * dot(_3120, -refract(-_3139, vec3(0.0, 1.0, 0.0), 0.750187575817108154296875))), 9.9999997473787516355514526367188e-05));
        _3651 = ((_3115 * _3467) + ((waterColor * ((((ambientCube[2] * 1.0).xyz * (0.89999997615814208984375 * exp(0.89999997615814208984375 * (1.0 + _3153)))) * (_3170 / _3168)) + ((sunColor * (_3165 / _3168)) * ((clamp(_3136, 0.0, 1.0) * 0.5) * (((2.743999958038330078125 * _3492) * _3492) * _3492))))) * (vec3(1.0) - _3467))) * exposure;
    }
    vec3 _3689;
    if (isUnbounded != 0)
    {
        _3689 = _3651;
    }
    else
    {
        vec3 _3688;
        do
        {
            float _3664 = max(_3651.x, max(_3651.y, _3651.z));
            if (_3664 < 0.7599999904632568359375)
            {
                _3688 = _3651;
                break;
            }
            float _3670 = 1.0 - (0.0576000027358531951904296875 / (_3664 + (-0.519999980926513671875)));
            _3688 = mix(mix(vec3(_3670), (_3651 * _3670) / vec3(_3664), vec3(1.0 / ((0.1500000059604644775390625 * (_3664 - _3670)) + 1.0))), mix(_3651, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3651, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3651)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _3689 = _3688;
    }
    finalColor = vec4(max((pow(max(_3689, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), clamp(pass_TEXCOORD0.w * 249.9999847412109375, 0.0, 1.0));
}
