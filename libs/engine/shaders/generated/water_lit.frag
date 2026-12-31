// Made from water_lit.frag.hlsl by tools/build_shaders.py; edit that file instead. 2fd5b6b28ab2a9f8
float _313;
bool _314;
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
    vec3 _391 = viewPos - pass_TEXCOORD0.xyz;
    float _392 = length(_391);
    vec3 _394 = _391 / vec3(_392);
    vec3 _395 = normalize(pass_TEXCOORD1);
    vec3 _396 = pass_TEXCOORD0.xyz - viewPos;
    vec4 _402 = vec4(pass_TEXCOORD0.xyz, 1.0);
    vec4 _405 = toClip * _402;
    float _406 = _405.w;
    vec3 _409 = _396 * (insideNearest / max(_406, insideNearest));
    bool _427;
    if ((viewPos.y + _409.y) < (insideLevel.x + clamp(dot(_409.xz, insideLevel.yz), -0.300000011920928955078125, 0.300000011920928955078125)))
    {
        _427 = _392 > 0.5;
    }
    else
    {
        _427 = false;
    }
    bool _441;
    if (insideNearest > 0.0)
    {
        bool _440;
        if (!_427)
        {
            bool _439;
            if (dot(_395, _394) < 0.0)
            {
                _439 = viewPos.y < pass_TEXCOORD0.y;
            }
            else
            {
                _439 = false;
            }
            _440 = _439;
        }
        else
        {
            _440 = true;
        }
        _441 = _440;
    }
    else
    {
        _441 = false;
    }
    bool _443 = true;
    bool _444 = false;
    if (_441)
    {
        discard;
    }
    bool _453 = capWind > 0.0;
    vec2 _525;
    if (_453)
    {
        vec2 _459;
        _459 = vec2(0.0);
        vec2 _460;
        for (int _462 = 0; _462 < 8; _459 = _460, _462++)
        {
            float _473 = dot(windWaves[_462].xy, pass_TEXCOORD0.xz) + windWaves[_462].z;
            float _475 = cos(_473);
            float _483;
            if (windWaves[_462].x > 0.0)
            {
                _483 = _475;
            }
            else
            {
                _483 = -_475;
            }
            _460 = _459 + (vec2(sin(_473), _483) * windWaves[_462].w);
        }
        vec3 _492;
        _492 = windBlow.xyz;
        for (int _495 = 0; _495 < 4; )
        {
            _492 = mix(_492, windHigher[_495].xyz, vec3(clamp((pass_TEXCOORD0.y - windSpans[_495].x) * windSpans[_495].y, 0.0, 1.0)));
            _495++;
            continue;
        }
        vec2 _512 = clamp(_459, vec2(-1.0), vec2(1.0)) * _492.z;
        _525 = (_492.xy * (1.0 + _512.x)) + (vec2(-_492.y, _492.x) * (_512.y * 0.3499999940395355224609375));
    }
    else
    {
        _525 = vec2(0.0);
    }
    float _537;
    if (_453)
    {
        _537 = sqrt((0.000600000028498470783233642578125 + (0.00511999987065792083740234375 * length(_525))) * 47.438327789306640625) * capWind;
    }
    else
    {
        _537 = 1.0;
    }
    float _547 = ((ripplesSteep * _537) * clamp((pass_TEXCOORD0.w - 0.004999999888241291046142578125) * 16.666667938232421875, 0.0, 1.0)) * (1.0 + clamp(length(((pass_TEXCOORD2.yz * 2.0) - vec2(1.0)) * 4.0) * 0.5, 0.0, 1.0));
    float _554 = abs((fract(waterTurn) * 2.0) - 1.0);
    vec2 _556 = pass_TEXCOORD0.xz - pass_TEXCOORD3.xy;
    float _557 = floor(waterTurn);
    vec2 _559 = _556 + (vec2(0.730000019073486328125, 1.309999942779541015625) * _557);
    vec2 _561 = pass_TEXCOORD0.xz - pass_TEXCOORD3.zw;
    float _563 = floor(waterTurn + 0.5);
    vec2 _566 = (_561 + (vec2(0.730000019073486328125, 1.309999942779541015625) * _563)) + vec2(1.10000002384185791015625, 0.4000000059604644775390625);
    float _567 = _559.x;
    float _569 = _559.y;
    vec4 _580 = texture(texture2, _559 * vec2(0.4000000059604644775390625));
    vec4 _586 = texture(texture2, (vec2((_567 * 0.790000021457672119140625) - (_569 * 0.612999975681304931640625), (_567 * 0.612999975681304931640625) + (_569 * 0.790000021457672119140625)) * vec2(0.108108110725879669189453125)) + vec2(0.37000000476837158203125));
    float _587 = _586.x;
    float _589 = _586.y;
    vec4 _609 = texture(texture2, ((vec2((_567 * 0.36000001430511474609375) + (_569 * 0.933000028133392333984375), (_569 * 0.36000001430511474609375) - (_567 * 0.933000028133392333984375)) * 3.099999904632568359375) * vec2(0.4000000059604644775390625)) + vec2(0.61000001430511474609375));
    float _610 = _609.x;
    float _612 = _609.y;
    float _636 = 1.0 - _554;
    vec2 _637 = dFdx(pass_TEXCOORD0.xz);
    vec2 _638 = dFdy(pass_TEXCOORD0.xz);
    float _639 = _637.x;
    float _640 = _638.y;
    float _642 = _637.y;
    float _643 = _638.x;
    float _645 = (_639 * _640) - (_642 * _643);
    vec2 _654 = vec2((abs(_645) > 9.9999999600419720025001879548654e-13) ? _645 : 9.9999999600419720025001879548654e-13);
    vec2 _655 = ((dFdx(_559) * _640) - (dFdy(_559) * _642)) / _654;
    vec2 _661 = ((dFdy(_559) * _639) - (dFdx(_559) * _643)) / _654;
    float _681 = _566.x;
    float _683 = _566.y;
    vec4 _694 = texture(texture2, _566 * vec2(0.4000000059604644775390625));
    vec4 _700 = texture(texture2, (vec2((_681 * 0.790000021457672119140625) - (_683 * 0.612999975681304931640625), (_681 * 0.612999975681304931640625) + (_683 * 0.790000021457672119140625)) * vec2(0.108108110725879669189453125)) + vec2(0.37000000476837158203125));
    float _701 = _700.x;
    float _703 = _700.y;
    vec4 _723 = texture(texture2, ((vec2((_681 * 0.36000001430511474609375) + (_683 * 0.933000028133392333984375), (_683 * 0.36000001430511474609375) - (_681 * 0.933000028133392333984375)) * 3.099999904632568359375) * vec2(0.4000000059604644775390625)) + vec2(0.61000001430511474609375));
    float _724 = _723.x;
    float _726 = _723.y;
    vec2 _750 = dFdx(pass_TEXCOORD0.xz);
    vec2 _751 = dFdy(pass_TEXCOORD0.xz);
    float _752 = _750.x;
    float _753 = _751.y;
    float _755 = _750.y;
    float _756 = _751.x;
    float _758 = (_752 * _753) - (_755 * _756);
    vec2 _767 = vec2((abs(_758) > 9.9999999600419720025001879548654e-13) ? _758 : 9.9999999600419720025001879548654e-13);
    vec2 _768 = ((dFdx(_566) * _753) - (dFdy(_566) * _755)) / _767;
    vec2 _774 = ((dFdy(_566) * _752) - (dFdx(_566) * _756)) / _767;
    vec4 _794 = (vec4((_580.xy + (vec2((_587 * 0.790000021457672119140625) + (_589 * 0.612999975681304931640625), (_589 * 0.790000021457672119140625) - (_587 * 0.612999975681304931640625)) * 0.800000011920928955078125)) + (vec2((_610 * 0.36000001430511474609375) - (_612 * 0.933000028133392333984375), (_612 * 0.36000001430511474609375) + (_610 * 0.933000028133392333984375)) * 0.60000002384185791015625), (_580.zw + (_586.zw * 0.63999998569488525390625)) + (_609.zw * 0.36000001430511474609375)) * (_636 * (0.20000000298023223876953125 + (0.800000011920928955078125 * smoothstep(0.25, 0.75, (2.0 * abs((_655.x * _661.y) - (_655.y * _661.x))) / max(dot(_655, _655) + dot(_661, _661), 9.9999999747524270787835121154785e-07)))))) + (vec4((_694.xy + (vec2((_701 * 0.790000021457672119140625) + (_703 * 0.612999975681304931640625), (_703 * 0.790000021457672119140625) - (_701 * 0.612999975681304931640625)) * 0.800000011920928955078125)) + (vec2((_724 * 0.36000001430511474609375) - (_726 * 0.933000028133392333984375), (_726 * 0.36000001430511474609375) + (_724 * 0.933000028133392333984375)) * 0.60000002384185791015625), (_694.zw + (_700.zw * 0.63999998569488525390625)) + (_723.zw * 0.36000001430511474609375)) * (_554 * (0.20000000298023223876953125 + (0.800000011920928955078125 * smoothstep(0.25, 0.75, (2.0 * abs((_768.x * _774.y) - (_768.y * _774.x))) / max(dot(_768, _768) + dot(_774, _774), 9.9999999747524270787835121154785e-07))))));
    vec2 _801 = _794.xy;
    vec2 _803 = ((-_395.xz) / vec2(max(_395.y, 0.100000001490116119384765625))) + (_801 * _547);
    vec2 _809 = max(_794.zw - (_801 * _801), vec2(0.0)) * (_547 * _547);
    vec3 _815 = normalize(vec3(-_803.x, 1.0, -_803.y));
    vec3 _821 = normalize(_815 + (_394 * max(0.02999999932944774627685546875 - dot(_815, _394), 0.0)));
    float _826 = sqrt((6.2499998421117197722196578979492e-06 + _809.x) + _809.y);
    float _827 = sqrt(_826);
    vec3 _828 = dFdx(_821);
    vec3 _829 = dFdy(_821);
    float _834 = _827 * _827;
    float _841 = clamp(sqrt(sqrt(clamp((_834 * _834) + min(0.25 * (dot(_828, _828) + dot(_829, _829)), 0.180000007152557373046875), 0.0, 1.0))), 0.0500000007450580596923828125, 0.3499999940395355224609375);
    float _843 = max(dot(_821, _394), 0.001000000047497451305389404296875);
    vec2 _847 = _405.xy / vec2(_406);
    vec3 _848 = -_394;
    vec3 _849 = refract(_848, _821, 0.750187575817108154296875);
    bool _852 = distanceScale.x != 0.0;
    float _885;
    if (_852)
    {
        float _872 = ((distanceScale.x / max(distanceScale.y - textureLod(texture1, (gl_FragCoord.xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07)) / _406) - 1.0;
        float _884;
        if (_872 > (-0.0500000007450580596923828125))
        {
            _884 = min(pass_TEXCOORD0.w, ((max(_872, 0.0) * _392) * max(_394.y, 0.0)) + 0.0199999995529651641845703125);
        }
        else
        {
            _884 = pass_TEXCOORD0.w;
        }
        _885 = _884;
    }
    else
    {
        _885 = pass_TEXCOORD0.w;
    }
    float _889 = _885 / max(-_849.y, 0.20000000298023223876953125);
    vec4 _897 = toClip * vec4(pass_TEXCOORD0.xyz + (_849 * min(_889, 30.0)), 1.0);
    float _899 = max(_897.w, 0.00999999977648258209228515625);
    vec2 _912 = vec3(gl_FragCoord.xy + (((_897.xy / vec2(_899)) - _847) * sceneSpan.zw), _899).xy;
    float _1075;
    vec2 _1076;
    if (_852)
    {
        float _917 = min((_889 * 1.60000002384185791015625) + 0.100000001490116119384765625, 30.0);
        vec2 _1069;
        float _1070;
        bool _1071;
        do
        {
            float _922;
            float _927;
            vec2 _1062;
            float _1063;
            bool _1064;
            vec2 _1065;
            float _1066;
            bool _1067;
            float _921 = _406;
            int _924 = 1;
            float _926 = 0.0;
            for (;;)
            {
                if (_924 <= 8)
                {
                    float _932 = float(_924) * 0.125;
                    _927 = (_917 * _932) * sqrt(_932);
                    vec4 _941 = toClip * vec4(pass_TEXCOORD0.xyz + (_849 * _927), 1.0);
                    _922 = max(_941.w, 0.00999999977648258209228515625);
                    vec2 _952 = vec3(gl_FragCoord.xy + (((_941.xy / vec2(_922)) - _847) * sceneSpan.zw), _922).xy;
                    bool _963;
                    if (all(greaterThan(_952, sceneEnds.xy)))
                    {
                        _963 = all(lessThan(_952, sceneEnds.zw));
                    }
                    else
                    {
                        _963 = false;
                    }
                    if (!_963)
                    {
                        _1062 = _315;
                        _1063 = _313;
                        _1064 = _314;
                        _1065 = gl_FragCoord.xy;
                        _1066 = _917;
                        _1067 = false;
                        break;
                    }
                    float _982 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_952 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                    bool _987;
                    if (_982 < _922)
                    {
                        _987 = _982 > _406;
                    }
                    else
                    {
                        _987 = false;
                    }
                    bool _993;
                    if (_987)
                    {
                        _993 = _982 > (min(_922, _921) - 1000000.0);
                    }
                    else
                    {
                        _993 = false;
                    }
                    if (_993)
                    {
                        float _1000;
                        _1000 = _927;
                        float _998;
                        float _1001;
                        float _997 = _926;
                        int _1002 = 0;
                        for (; _1002 < 4; _997 = _998, _1000 = _1001, _1002++)
                        {
                            float _1008 = 0.5 * (_997 + _1000);
                            vec4 _1015 = toClip * vec4(pass_TEXCOORD0.xyz + (_849 * _1008), 1.0);
                            float _1017 = max(_1015.w, 0.00999999977648258209228515625);
                            float _1037 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_1015.xy / vec2(_1017)) - _847) * sceneSpan.zw), _1017).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                            bool _1042;
                            if (_1037 < _1017)
                            {
                                _1042 = _1037 > _406;
                            }
                            else
                            {
                                _1042 = false;
                            }
                            _1001 = _1042 ? _1008 : _1000;
                            _998 = _1042 ? _997 : _1008;
                        }
                        vec4 _1049 = toClip * vec4(pass_TEXCOORD0.xyz + (_849 * _1000), 1.0);
                        float _1051 = max(_1049.w, 0.00999999977648258209228515625);
                        vec2 _1061 = vec3(gl_FragCoord.xy + (((_1049.xy / vec2(_1051)) - _847) * sceneSpan.zw), _1051).xy;
                        _1062 = _1061;
                        _1063 = _1000;
                        _1064 = true;
                        _1065 = _1061;
                        _1066 = _1000;
                        _1067 = true;
                        break;
                    }
                    _921 = _922;
                    _924++;
                    _926 = _927;
                    continue;
                }
                else
                {
                    _1062 = _315;
                    _1063 = _313;
                    _1064 = _314;
                    _1065 = gl_FragCoord.xy;
                    _1066 = _917;
                    _1067 = false;
                    break;
                }
            }
            if (_1067)
            {
                _1069 = _1062;
                _1070 = _1063;
                _1071 = _1064;
                break;
            }
            _1069 = _1065;
            _1070 = _1066;
            _1071 = _1067;
            break;
        } while(false);
        bvec2 _1073 = bvec2(_1071);
        _1075 = _1071 ? _1070 : _889;
        _1076 = vec2(_1073.x ? _1069.x : _912.x, _1073.y ? _1069.y : _912.y);
    }
    else
    {
        _1075 = _889;
        _1076 = _912;
    }
    vec2 _1077 = _1076 - gl_FragCoord.xy;
    float _1091;
    if (_1077.x < 0.0)
    {
        _1091 = gl_FragCoord.x - sceneEnds.x;
    }
    else
    {
        _1091 = sceneEnds.z - gl_FragCoord.x;
    }
    float _1105;
    if (_1077.y < 0.0)
    {
        _1105 = gl_FragCoord.y - sceneEnds.y;
    }
    else
    {
        _1105 = sceneEnds.w - gl_FragCoord.y;
    }
    vec2 _1113 = gl_FragCoord.xy + (_1077 * clamp(vec2(_1091, _1105) / max(abs(_1077) * 3.0, vec2(0.001000000047497451305389404296875)), vec2(0.0), vec2(1.0)));
    bool _1170;
    if (_852)
    {
        _1170 = min(min(distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1113 + vec2(-1.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07), distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1113 + vec2(1.0, -1.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07)), min(distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1113 + vec2(-1.0, 1.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07), distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1113 + vec2(1.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07))) < _406;
    }
    else
    {
        _1170 = false;
    }
    bvec2 _1171 = bvec2(_1170);
    float _1182 = 0.980000019073486328125 * (pow(1.0 - _843, 5.0 * exp((-1.89999997615814208984375) * _826)) / (1.0 + ((13.5 * _826) * _827)));
    vec3 _1186 = normalize(sunDirection);
    float _1945;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec4 _1196 = lightViewProj * _402;
        float _1854;
        do
        {
            vec3 _1204 = ((_1196.xyz / vec3(_1196.w)) * 0.5) + vec3(0.5);
            vec3 _1205 = dFdx(_1204);
            vec3 _1206 = dFdy(_1204);
            if (shadowsEnabled == 0)
            {
                _1854 = 0.0;
                break;
            }
            float _1212 = _1186.y;
            if (_1212 <= 0.0)
            {
                _1854 = 1.0;
                break;
            }
            float _1216 = _1204.z;
            if (_1216 > 1.0)
            {
                _1854 = 0.0;
                break;
            }
            float _1223 = 1.0 - (32.0 * shadowTexel);
            vec2 _1227 = _1204.xy - vec2(0.5);
            vec2 _1232 = abs((_1227 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1236 = max(_1232.x, _1232.y) * 2.0;
            bool _1243;
            if (_1236 >= _1223)
            {
                _1243 = shadowCount > 1;
            }
            else
            {
                _1243 = false;
            }
            float _1257;
            if (_1243)
            {
                vec2 _1252 = abs((_1227 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1257 = max(_1252.x, _1252.y) * 2.0;
            }
            else
            {
                _1257 = _1236;
            }
            bool _1265;
            if (_1257 >= _1223)
            {
                _1265 = shadowCount > 2;
            }
            else
            {
                _1265 = false;
            }
            float _1279;
            if (_1265)
            {
                vec2 _1274 = abs((_1227 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1279 = max(_1274.x, _1274.y) * 2.0;
            }
            else
            {
                _1279 = _1257;
            }
            bool _1287;
            if (_1279 >= _1223)
            {
                _1287 = shadowCount > 3;
            }
            else
            {
                _1287 = false;
            }
            float _1301;
            if (_1287)
            {
                vec2 _1296 = abs((_1227 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1301 = max(_1296.x, _1296.y) * 2.0;
            }
            else
            {
                _1301 = _1279;
            }
            int _1302 = _1287 ? 3 : (_1265 ? 2 : int(_1243));
            if (_1301 >= _1223)
            {
                _1854 = 0.0;
                break;
            }
            float _1311 = _1205.x;
            float _1312 = _1206.y;
            float _1314 = _1205.y;
            float _1315 = _1206.x;
            float _1318 = _1205.z;
            float _1320 = _1206.z;
            float _1336 = min(max(sqrt(1.0 - min(_1212 * _1212, 1.0)) / _1212, ((length(vec2((_1318 * _1312) - (_1314 * _1320), (_1311 * _1320) - (_1318 * _1315))) / max(abs((_1311 * _1312) - (_1314 * _1315)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1339 = bvec3(abs(_1212) > 0.9900000095367431640625);
            vec3 _1342 = normalize(cross(vec3(_1339.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1339.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1339.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _1186));
            vec2 _1350 = (vec2(_1342.y, cross(_1186, _1342).y) * 1.5) * clamp(_1336 * 0.25, 0.0, 1.0);
            float _1707;
            if (softShadows != 0)
            {
                float _1578;
                do
                {
                    vec2 _1373 = vec2(float(_1302 - 2 * (_1302 / 2)), float(_1302 / 2));
                    float _1381 = _1216 - ((shadowTexelDepth / shadowAreas[_1302].x) * (1.0 + (2.5 * _1336)));
                    vec3 _1384 = vec3(vec3(((_1227 * shadowAreas[_1302].x) + vec2(0.5)) + shadowAreas[_1302].yz, _1216).xy + (_1350 * shadowTexel), _1381);
                    float _1387 = tan(sunSize);
                    float _1394 = max(min(9.5 / max(_1387 * shadowAreas[_1302].x, 9.9999999747524270787835121154785e-07), _1381 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _1397 = ((_1394 * _1387) * shadowAreas[_1302].x) * shadowTexel;
                    float _1401 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _1405 = (((_1336 * _1397) / shadowTexel) * shadowTexelDepth) / shadowAreas[_1302].x;
                    vec2 _1409 = _1373 + _1384.xy;
                    float _1417;
                    _1417 = 1.0 - textureLod(shadowMap, vec3(_1409 * shadowSpace, _1381), 0.0);
                    for (int _1420 = 0; _1420 < 8; )
                    {
                        float _1424 = float(_1420);
                        float _1427 = (_1424 * 2.3999631404876708984375) + (_1401 * 6.283185482025146484375);
                        vec2 _1434 = vec2(cos(_1427), sin(_1427)) * sqrt((_1424 + 0.5) * 0.125);
                        float _1438 = (-_1405) * length(_1434);
                        _1417 += (1.0 - textureLod(shadowMap, vec3((_1409 + vec3(_1434 * _1397, _1438).xy) * shadowSpace, _1381 + min(_1438, 0.0)), 0.0));
                        _1420++;
                        continue;
                    }
                    bool _1456;
                    if (_1417 >= 0.00999999977648258209228515625)
                    {
                        _1456 = _1417 > 8.9899997711181640625;
                    }
                    else
                    {
                        _1456 = true;
                    }
                    if (_1456)
                    {
                        _1578 = float(_1417 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _1461 = _1205.xy;
                    vec2 _1464 = _1206.xy;
                    vec2 _1467 = abs(_1461 * shadowAreas[_1302].x) + abs(_1464 * shadowAreas[_1302].x);
                    float _1474 = min(1.0, (10.0 * shadowTexel) / max(max(_1467.x, _1467.y), 1.0000000116860974230803549289703e-07));
                    float _1476;
                    _1476 = 0.0;
                    float _1477;
                    for (int _1479 = 0; _1479 < 8; _1476 = _1477, _1479++)
                    {
                        float _1485 = float(_1479);
                        float _1486 = _1485 * 2.3999631404876708984375;
                        float _1488 = _1486 + ((1.0 - _1401) * 6.283185482025146484375);
                        float _1494 = sqrt((_1485 + 0.5) * 0.125);
                        vec2 _1497 = ((vec2(cos(_1488), sin(_1488)) * _1494) * 0.5) * _1474;
                        float _1498 = _1497.x;
                        float _1501 = _1497.y;
                        vec2 _1504 = ((_1461 * _1498) * shadowAreas[_1302].x) + ((_1464 * _1501) * shadowAreas[_1302].x);
                        vec3 _1512 = _1384 + vec3(_1504, min((_1498 * _1318) + (_1501 * _1320), 0.0));
                        float _1514 = _1486 + (_1401 * 6.283185482025146484375);
                        vec2 _1521 = (((vec2(cos(_1514), sin(_1514)) * _1494) * _1387) * shadowAreas[_1302].x) * shadowTexel;
                        float _1526;
                        float _1528;
                        _1526 = 1.0;
                        _1528 = 1.0;
                        float _1523 = 0.0;
                        int _1530 = 0;
                        for (; _1530 < (4 + min(softShadows, 0)); )
                        {
                            float _1540 = ((float(_1530) + 0.5) + (0.5 * _1401)) * 0.25;
                            float _1543 = ((_1394 - 1.0) * _1540) * _1540;
                            float _1524 = 1.0 + _1543;
                            vec2 _1544 = _1521 * _1524;
                            float _1546 = ((-1.0) - _1543) * shadowTexelDepth;
                            float _1547 = _1544.x;
                            vec2 _1553 = _1373 + _1512.xy;
                            float _1557 = _1512.z;
                            float _1527 = textureLod(shadowMap, vec3((_1553 + vec3(_1547, _1544.y, _1546).xy) * shadowSpace, _1557 + min(_1546, 0.0)), 0.0);
                            float _1561 = -_1523;
                            float _1562 = _1561 * shadowTexelDepth;
                            _1523 = _1524;
                            _1526 = _1527;
                            _1528 *= (1.0 - clamp(_1527 - textureLod(shadowMap, vec3((_1553 + vec3(_1547, _1544.y, _1562).xy) * shadowSpace, _1557 + min(_1562, 0.0)), 0.0), 0.0, 1.0));
                            _1530++;
                            continue;
                        }
                        _1477 = _1476 + (_1528 * _1526);
                    }
                    _1578 = _1476 * 0.125;
                    break;
                } while(false);
                _1707 = _1578;
            }
            else
            {
                vec3 _1593 = vec3(_1205.xy * shadowAreas[_1302].x, _1318);
                vec3 _1598 = vec3(_1206.xy * shadowAreas[_1302].x, _1320);
                float _1608 = shadowTexel * 0.75;
                float _1612 = _1216 - ((shadowTexelDepth / shadowAreas[_1302].x) * (1.0 + (2.5 * _1336)));
                vec2 _1620 = abs(_1593.xy) + abs(_1598.xy);
                float _1624 = max(max(_1620.x, _1620.y), 1.0000000116860974230803549289703e-07);
                float _1627 = min(1.0, (10.0 * shadowTexel) / _1624);
                float _1628 = 0.560000002384185791015625 * _1627;
                vec3 _1629 = _1593 * _1628;
                float _1630 = 0.189999997615814208984375 * _1627;
                vec3 _1631 = _1593 * _1630;
                vec3 _1632 = _1598 * _1628;
                vec3 _1633 = _1598 * _1630;
                float _1635 = shadowTexel * (-0.75);
                vec3 _1637 = (_1631 + _1632) + vec3(_1635, _1635, 0.0);
                vec2 _1641 = vec2(float(_1302 - 2 * (_1302 / 2)), float(_1302 / 2)) + vec3(vec3(((_1227 * shadowAreas[_1302].x) + vec2(0.5)) + shadowAreas[_1302].yz, _1216).xy + (_1350 * shadowTexel), _1612).xy;
                vec3 _1654 = (_1629 - _1633) + vec3(_1608, _1635, 0.0);
                vec3 _1668 = (_1633 - _1629) + vec3(_1635, _1608, 0.0);
                vec3 _1682 = (vec3(_1608, _1608, 0.0) - _1631) - _1632;
                float _1695 = 2.5 * shadowTexel;
                _1707 = clamp(((((((textureLod(shadowMap, vec3((_1641 + _1637.xy) * shadowSpace, _1612 + min(_1637.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1641 + _1654.xy) * shadowSpace, _1612 + min(_1654.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1641 + _1668.xy) * shadowSpace, _1612 + min(_1668.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1641 + _1682.xy) * shadowSpace, _1612 + min(_1682.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1695 / clamp(1.5 * _1624, shadowTexel * 0.3125, _1695), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _1711 = clamp(((_1301 - _1223) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _1852;
            if (_1711 > 0.0)
            {
                int _1715 = _1302 + 1;
                float _1850;
                if (_1715 < shadowCount)
                {
                    vec3 _1736 = vec3(_1205.xy * shadowAreas[_1715].x, _1318);
                    vec3 _1741 = vec3(_1206.xy * shadowAreas[_1715].x, _1320);
                    float _1751 = shadowTexel * 0.75;
                    float _1755 = _1216 - ((shadowTexelDepth / shadowAreas[_1715].x) * (1.0 + (2.5 * _1336)));
                    vec2 _1763 = abs(_1736.xy) + abs(_1741.xy);
                    float _1767 = max(max(_1763.x, _1763.y), 1.0000000116860974230803549289703e-07);
                    float _1770 = min(1.0, (10.0 * shadowTexel) / _1767);
                    float _1771 = 0.560000002384185791015625 * _1770;
                    vec3 _1772 = _1736 * _1771;
                    float _1773 = 0.189999997615814208984375 * _1770;
                    vec3 _1774 = _1736 * _1773;
                    vec3 _1775 = _1741 * _1771;
                    vec3 _1776 = _1741 * _1773;
                    float _1778 = shadowTexel * (-0.75);
                    vec3 _1780 = (_1774 + _1775) + vec3(_1778, _1778, 0.0);
                    vec2 _1784 = vec2(float(_1715 - 2 * (_1715 / 2)), float(_1715 / 2)) + vec3(vec3(((_1227 * shadowAreas[_1715].x) + vec2(0.5)) + shadowAreas[_1715].yz, _1216).xy + (_1350 * shadowTexel), _1755).xy;
                    vec3 _1797 = (_1772 - _1776) + vec3(_1751, _1778, 0.0);
                    vec3 _1811 = (_1776 - _1772) + vec3(_1778, _1751, 0.0);
                    vec3 _1825 = (vec3(_1751, _1751, 0.0) - _1774) - _1775;
                    float _1838 = 2.5 * shadowTexel;
                    _1850 = clamp(((((((textureLod(shadowMap, vec3((_1784 + _1780.xy) * shadowSpace, _1755 + min(_1780.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1784 + _1797.xy) * shadowSpace, _1755 + min(_1797.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1784 + _1811.xy) * shadowSpace, _1755 + min(_1811.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1784 + _1825.xy) * shadowSpace, _1755 + min(_1825.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1838 / clamp(1.5 * _1767, shadowTexel * 0.3125, _1838), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _1850 = 1.0;
                }
                _1852 = mix(_1707, _1850, _1711);
            }
            else
            {
                _1852 = _1707;
            }
            _1854 = 1.0 - _1852;
            break;
        } while(false);
        float _1855 = 1.0 - _1854;
        bool _1862;
        if (softShadows != 0)
        {
            _1862 = _406 > 0.0;
        }
        else
        {
            _1862 = false;
        }
        float _1900;
        if (_1862)
        {
            float _1876 = (0.02999999932944774627685546875 * _406) + 0.0199999995529651641845703125;
            bool _1879 = abs(dFdx(_406)) < _1876;
            float _1884 = float(abs(dFdy(_406)) < _1876);
            float _1895 = 2.0;
            float _1896 = 1.0;
            _1900 = ((_1855 + (float(_1879) * (_1855 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_1855))))) + (_1884 * (_1855 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_1855))))) / ((_1879 ? 2.0 : 1.0) + _1884);
        }
        else
        {
            _1900 = _1855;
        }
        float _1943;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1943 = 1.0;
                break;
            }
            vec2 _1920 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1922 = abs(_1920 - vec2(0.5));
            _1943 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1920, 0.0).x, clamp((0.5 - max(_1922.x, _1922.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1945 = _1900 * _1943;
    }
    else
    {
        _1945 = 0.0;
    }
    vec2 _1948 = dFdx(pass_TEXCOORD0.xz);
    vec2 _1949 = dFdy(pass_TEXCOORD0.xz);
    float _1951 = max(length(_525), 0.00999999977648258209228515625);
    float _1959 = (min(3.8399998629756737500429153442383e-06 * pow(_1951, 3.4100000858306884765625), 0.2199999988079071044921875) * capMoves.w) * smoothstep(0.300000011920928955078125, 1.5, pass_TEXCOORD0.w);
    vec2 _1961 = _525 / vec2(_1951);
    vec2 _1965 = pass_TEXCOORD0.xz - capMoves.xy;
    float _1967 = clamp(_1959 * 14.28571414947509765625, 0.0, 1.0);
    float _1974 = clamp((sqrt(length(_1948) * length(_1949)) * 1.60000002384185791015625) - 0.4000000059604644775390625, 0.0, 1.0);
    bool _1978;
    if (_453)
    {
        _1978 = _1959 >= 0.0003000000142492353916168212890625;
    }
    else
    {
        _1978 = false;
    }
    bool _1982;
    if (_1978)
    {
        _1982 = _1974 < 1.0;
    }
    else
    {
        _1982 = false;
    }
    float _2470;
    if (_1982)
    {
        vec4 _1989 = textureGrad(texture3, _1965 * 0.12999999523162841796875, _1948 * 0.12999999523162841796875, _1949 * 0.12999999523162841796875);
        vec4 _1998 = textureGrad(texture3, (_1965.yx * 0.4099999964237213134765625) + vec2(0.300000011920928955078125), _1948.yx * 0.4099999964237213134765625, _1949.yx * 0.4099999964237213134765625);
        float _1999 = _1989.x;
        float _2000 = _1998.x;
        vec2 _2007 = ((vec2(_1999, _2000) - vec2(0.4199999868869781494140625)) * 0.60000002384185791015625) + ((vec2(_2000, _1999) - vec2(0.4199999868869781494140625)) * vec2(0.300000011920928955078125, -0.300000011920928955078125));
        float _2008 = _1965.x;
        float _2010 = _1965.y;
        float _2017 = _1961.x;
        float _2019 = _1961.y;
        float _2021 = (_2017 * 0.800000011920928955078125) - (_2019 * 0.60000002384185791015625);
        float _2024 = (_2017 * 0.60000002384185791015625) + (_2019 * 0.800000011920928955078125);
        vec2 _2027 = (_1965 + _2007) * vec2(0.25);
        vec2 _2028 = floor(_2027);
        vec2 _2032 = _2028 - (floor(_2028 * vec2(0.00390625)) * 256.0);
        float _2036 = _2032.x;
        vec3 _2040 = fract(vec3(_2036, _2032.y, 1.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2045 = _2040 + vec3(dot(_2040, _2040.yxz + vec3(33.3300018310546875)));
        float _2053 = (capMoves.z * 0.25) + fract((_2045.xxy + _2045.yxx) * _2045.zyx).x;
        float _2054 = fract(_2053);
        float _2055 = floor(_2053);
        vec3 _2060 = fract(vec3(_2036, _2032.y, 8.0 + (_2055 - 256.0 * trunc(_2055 / 256.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2065 = _2060 + vec3(dot(_2060, _2060.yxz + vec3(33.3300018310546875)));
        vec3 _2071 = fract((_2065.xxy + _2065.yxx) * _2065.zyx);
        vec3 _2075 = fract(((_2071 * 91.0) + vec3(1.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2080 = _2075 + vec3(dot(_2075, _2075.yxz + vec3(33.3300018310546875)));
        vec3 _2086 = fract((_2080.xxy + _2080.yxx) * _2080.zyx);
        float _2090 = (0.300000011920928955078125 * _1967) + 0.0199999995529651641845703125;
        float _2097 = mix(0.449999988079071044921875, 1.0, _2086.x);
        float _2099 = _2086.y - 0.5;
        vec2 _2101 = vec2(-_2019, _2017);
        vec2 _2104 = normalize(_1961 + (_2101 * _2099));
        vec2 _2111 = (((_2027 - _2028) - vec2(0.5)) - ((_2071.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 4.0;
        float _2118 = dot(_2111, vec2(-_2104.y, _2104.x)) / (1.2799999713897705078125 * _2097);
        float _2123 = (1.440000057220458984375 * _2097) * (1.0 - exp(_2054 * (-6.0)));
        float _2133 = dot(_2111, _2104) + ((4.0 * _2097) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2118) * _2099)) + ((0.0500000007450580596923828125 * _2118) * _2118)));
        vec2 _2162 = (vec2((_2008 * 0.800000011920928955078125) - (_2010 * 0.60000002384185791015625), (_2008 * 0.60000002384185791015625) + (_2010 * 0.800000011920928955078125)) + (_2007 * 0.800000011920928955078125)) * vec2(0.3125);
        vec2 _2163 = floor(_2162);
        vec2 _2167 = _2163 - (floor(_2163 * vec2(0.00312500004656612873077392578125)) * 320.0);
        float _2169 = _2167.x;
        vec3 _2173 = fract(vec3(_2169, _2167.y, 2.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2178 = _2173 + vec3(dot(_2173, _2173.yxz + vec3(33.3300018310546875)));
        float _2186 = (capMoves.z * 0.3125) + fract((_2178.xxy + _2178.yxx) * _2178.zyx).x;
        float _2187 = fract(_2186);
        float _2188 = floor(_2186);
        vec3 _2193 = fract(vec3(_2169, _2167.y, 9.0 + (_2188 - 320.0 * trunc(_2188 / 320.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2198 = _2193 + vec3(dot(_2193, _2193.yxz + vec3(33.3300018310546875)));
        vec3 _2204 = fract((_2198.xxy + _2198.yxx) * _2198.zyx);
        vec3 _2208 = fract(((_2204 * 91.0) + vec3(2.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2213 = _2208 + vec3(dot(_2208, _2208.yxz + vec3(33.3300018310546875)));
        vec3 _2219 = fract((_2213.xxy + _2213.yxx) * _2213.zyx);
        float _2228 = mix(0.449999988079071044921875, 1.0, _2219.x);
        float _2230 = _2219.y - 0.5;
        vec2 _2235 = normalize(vec2(_2021, _2024) + (vec2(-_2024, _2021) * _2230));
        vec2 _2242 = (((_2162 - _2163) - vec2(0.5)) - ((_2204.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 3.2000000476837158203125;
        float _2249 = dot(_2242, vec2(-_2235.y, _2235.x)) / (1.02400004863739013671875 * _2228);
        float _2254 = (1.15200006961822509765625 * _2228) * (1.0 - exp(_2187 * (-6.0)));
        float _2264 = dot(_2242, _2235) + ((3.2000000476837158203125 * _2228) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2249) * _2230)) + ((0.0500000007450580596923828125 * _2249) * _2249)));
        float _2295 = _1967 * _1967;
        vec2 _2296 = ((_1965 + vec2(1.7000000476837158203125)) + (_2007 * 1.60000002384185791015625)) * vec2(0.125);
        vec2 _2297 = floor(_2296);
        vec2 _2301 = _2297 - (floor(_2297 * vec2(0.0078125)) * 128.0);
        float _2303 = _2301.x;
        vec3 _2307 = fract(vec3(_2303, _2301.y, 3.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2312 = _2307 + vec3(dot(_2307, _2307.yxz + vec3(33.3300018310546875)));
        float _2320 = (capMoves.z * 0.15625) + fract((_2312.xxy + _2312.yxx) * _2312.zyx).x;
        float _2321 = fract(_2320);
        float _2322 = floor(_2320);
        vec3 _2327 = fract(vec3(_2303, _2301.y, 10.0 + (_2322 - 160.0 * trunc(_2322 / 160.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2332 = _2327 + vec3(dot(_2327, _2327.yxz + vec3(33.3300018310546875)));
        vec3 _2338 = fract((_2332.xxy + _2332.yxx) * _2332.zyx);
        vec3 _2342 = fract(((_2338 * 91.0) + vec3(3.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2347 = _2342 + vec3(dot(_2342, _2342.yxz + vec3(33.3300018310546875)));
        vec3 _2353 = fract((_2347.xxy + _2347.yxx) * _2347.zyx);
        float _2364 = mix(0.449999988079071044921875, 1.0, _2353.x);
        float _2366 = _2353.y - 0.5;
        vec2 _2369 = normalize(_1961 + (_2101 * _2366));
        vec2 _2376 = (((_2296 - _2297) - vec2(0.5)) - ((_2338.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 8.0;
        float _2383 = dot(_2376, vec2(-_2369.y, _2369.x)) / (2.559999942779541015625 * _2364);
        float _2388 = (2.88000011444091796875 * _2364) * (1.0 - exp(_2321 * (-6.0)));
        float _2398 = dot(_2376, _2369) + ((8.0 * _2364) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2383) * _2366)) + ((0.0500000007450580596923828125 * _2383) * _2383)));
        float _2425 = max(max((((((clamp((_1967 - _2071.z) / _2090, 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2086.z)) * ((clamp((_2123 - _2133) / (_2097 * 0.16000001132488250732421875), 0.0, 1.0) * clamp((_2133 / (0.4000000059604644775390625 * _2097)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2133 / max(_2123, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2118)), 0.0, 1.0)) * clamp(_2054 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2054), (((((clamp((_1967 - _2204.z) / _2090, 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2219.z)) * ((clamp((_2254 - _2264) / (_2228 * 0.12800000607967376708984375), 0.0, 1.0) * clamp((_2264 / (0.3200000226497650146484375 * _2228)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2264 / max(_2254, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2249)), 0.0, 1.0)) * clamp(_2187 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2187)), (((((clamp((_2295 - _2338.z) / ((0.300000011920928955078125 * _2295) + 0.0199999995529651641845703125), 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2353.z)) * ((clamp((_2388 - _2398) / (_2364 * 0.3200000226497650146484375), 0.0, 1.0) * clamp((_2398 / (0.800000011920928955078125 * _2364)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2398 / max(_2388, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2383)), 0.0, 1.0)) * clamp(_2321 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2321));
        vec2 _2435 = vec2(-capLines.y, capLines.x);
        _2470 = max(_2425, (clamp((((capCover * capMoves.w) * clamp(_1959 * 100.0, 0.0, 1.0)) - 0.0199999995529651641845703125) * 12.0, 0.0, 1.0) * clamp((textureGrad(texture3, vec2(dot(_1965, capLines) * 0.039999999105930328369140625, (dot(_1965, _2435) * 0.3300000131130218505859375) + ((_1999 - 0.4199999868869781494140625) * 0.25)), vec2(dot(_1948, capLines) * 0.039999999105930328369140625, dot(_1948, _2435) * 0.3300000131130218505859375), vec2(dot(_1949, capLines) * 0.039999999105930328369140625, dot(_1949, _2435) * 0.3300000131130218505859375)).x * 2.2000000476837158203125) - 0.75, 0.0, 1.0)) * 0.800000011920928955078125);
    }
    else
    {
        _2470 = 0.0;
    }
    float _2472 = _2470 * (1.0 - _1974);
    float _2478;
    if (_1978)
    {
        _2478 = (_1959 * _1974) * 1.5;
    }
    else
    {
        _2478 = 0.0;
    }
    float _2481 = 1.0 - pass_TEXCOORD2.x;
    float _2487;
    if (_2481 > 0.01200000010430812835693359375)
    {
        _2487 = _2481 * 1.14999997615814208984375;
    }
    else
    {
        _2487 = 0.0;
    }
    float _2488 = max(_2487, _2472);
    float _2491 = max(_2487, (_2472 * _2472) * 0.60000002384185791015625);
    bool _2496;
    if (_2488 <= 0.0)
    {
        _2496 = _2478 > 0.0;
    }
    else
    {
        _2496 = true;
    }
    float _2714;
    vec3 _2715;
    if (_2496)
    {
        vec2 _2503 = (_556 + (vec2(0.37000000476837158203125, 0.709999978542327880859375) * _557)) * vec2(0.58823525905609130859375);
        vec2 _2507 = ((_561 + (vec2(0.589999973773956298828125, 0.23000000417232513427734375) * _563)) + vec2(0.800000011920928955078125)) * vec2(0.58823525905609130859375);
        vec4 _2509 = texture(texture3, _2503);
        vec4 _2511 = texture(texture3, _2507);
        float _2521 = 0.4199999868869781494140625 + ((mix(_2509.x, _2511.x, _554) - 0.4199999868869781494140625) * inversesqrt((_554 * _554) + (_636 * _636)));
        bool _2522 = _554 > 0.5;
        float _2609;
        if (_2522)
        {
            vec2 _2529 = dFdx(pass_TEXCOORD0.xz);
            vec2 _2530 = dFdy(pass_TEXCOORD0.xz);
            float _2531 = _2529.x;
            float _2532 = _2530.y;
            float _2534 = _2529.y;
            float _2535 = _2530.x;
            float _2537 = (_2531 * _2532) - (_2534 * _2535);
            vec2 _2546 = vec2((abs(_2537) > 9.9999999600419720025001879548654e-13) ? _2537 : 9.9999999600419720025001879548654e-13);
            vec2 _2547 = ((dFdx(_2507) * _2532) - (dFdy(_2507) * _2534)) / _2546;
            vec2 _2553 = ((dFdy(_2507) * _2531) - (dFdx(_2507) * _2535)) / _2546;
            _2609 = smoothstep(0.25, 0.75, (2.0 * abs((_2547.x * _2553.y) - (_2547.y * _2553.x))) / max(dot(_2547, _2547) + dot(_2553, _2553), 9.9999999747524270787835121154785e-07));
        }
        else
        {
            vec2 _2569 = dFdx(pass_TEXCOORD0.xz);
            vec2 _2570 = dFdy(pass_TEXCOORD0.xz);
            float _2571 = _2569.x;
            float _2572 = _2570.y;
            float _2574 = _2569.y;
            float _2575 = _2570.x;
            float _2577 = (_2571 * _2572) - (_2574 * _2575);
            vec2 _2586 = vec2((abs(_2577) > 9.9999999600419720025001879548654e-13) ? _2577 : 9.9999999600419720025001879548654e-13);
            vec2 _2587 = ((dFdx(_2503) * _2572) - (dFdy(_2503) * _2574)) / _2586;
            vec2 _2593 = ((dFdy(_2503) * _2571) - (dFdx(_2503) * _2575)) / _2586;
            _2609 = smoothstep(0.25, 0.75, (2.0 * abs((_2587.x * _2593.y) - (_2587.y * _2593.x))) / max(dot(_2587, _2587) + dot(_2593, _2593), 9.9999999747524270787835121154785e-07));
        }
        vec4 _2611 = mix(vec4(0.0, 0.60000002384185791015625, 0.5, 0.5), mix(_2509, _2511, vec4(float(_2522))), vec4(_2609));
        float _2632 = (_2488 * mix(1.0, 0.449999988079071044921875 + (1.2999999523162841796875 * texture(texture3, vec2((pass_TEXCOORD0.x * 0.800000011920928955078125) - (pass_TEXCOORD0.z * 0.60000002384185791015625), (pass_TEXCOORD0.x * 0.60000002384185791015625) + (pass_TEXCOORD0.z * 0.800000011920928955078125)) * 0.1369999945163726806640625).x), clamp(1.60000002384185791015625 - _2488, 0.0, 1.0))) + (0.0599999986588954925537109375 * clamp(_2488 * 2.0, 0.0, 1.0));
        float _2637 = max(length(dFdx(pass_TEXCOORD0.xz)), length(dFdy(pass_TEXCOORD0.xz)));
        float _2654 = _2611.y;
        float _2656 = clamp((_2632 - _2521) + 0.20000000298023223876953125, 0.0, 1.0) * mix(0.699999988079071044921875, 1.0, _2654);
        vec2 _2662 = ((_2611.zw * 2.0) - vec2(1.0)) * (1.0 - (_2656 * 0.4000000059604644775390625));
        vec3 _2677 = normalize(_395 + (vec3(_2662.x, 0.0, _2662.y) * 0.60000002384185791015625));
        vec3 _2682 = _2677 * _2677;
        _2714 = mix((smoothstep(_2521, _2521 + ((mix(0.2199999988079071044921875, 0.119999997317790985107421875, clamp(_2488, 0.0, 1.0)) + (0.4000000059604644775390625 * clamp(_2637 * 12.0, 0.0, 1.0))) * 2.0), _2632) * clamp((_2488 * 6.0) - 0.20000000298023223876953125, 0.0, 1.0)) * mix((_2654 > 0.1500000059604644775390625) ? 1.0 : 0.3499999940395355224609375, 1.0, clamp((_2656 * 2.0) + (_2637 * 300.0), 0.0, 1.0)), 1.0, _2478);
        _2715 = (((((ambientCube[int(_2677.x < 0.0)] * _2682.x) + (ambientCube[(_2677.y < 0.0) ? 3 : 2] * _2682.y)) + (ambientCube[(_2677.z < 0.0) ? 5 : 4] * _2682.z)).xyz * mix(0.550000011920928955078125, 1.0, _2656)) + (sunColor * (_1945 * clamp((dot(_2677, _1186) + 0.1500000059604644775390625) * 0.8695652484893798828125, 0.0, 1.0)))) * mix(0.4199999868869781494140625, 0.7200000286102294921875, _2656);
    }
    else
    {
        _2714 = 0.0;
        _2715 = vec3(0.0);
    }
    vec3 _2729 = exp((-(lookTakes + vec3(_2491 * 2.5))) * _1075);
    float _2744 = 0.980000019073486328125 - _1182;
    vec3 _2746 = reflect(_848, _821);
    vec3 _2753 = _2746;
    _2753.y = (abs(_2746.y) + 0.004999999888241291046142578125) + ((2.5 * _841) * _841);
    vec3 _2754 = normalize(_2753);
    float _2758 = clamp((_841 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _2760 = min(floor(_2758), 4.0);
    vec4 _2762;
    _2762 = vec4(0.0);
    vec4 _2763;
    int _2765 = 0;
    for (;;)
    {
        bool _2775;
        if (_2765 < 4)
        {
            _2775 = _2765 < roomCount;
        }
        else
        {
            _2775 = false;
        }
        if (_2775)
        {
            vec3 _2784 = roomHigh[_2765].xyz - pass_TEXCOORD0.xyz;
            vec3 _2785 = min(pass_TEXCOORD0.xyz - roomLow[_2765].xyz, _2784);
            float _2791 = min(_2785.x, min(_2785.y, _2785.z)) + 0.0500000007450580596923828125;
            float _2796 = clamp(_2791 * 2.857142925262451171875, 0.0, 1.0) + ((_2791 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_2796 <= 0.0)
            {
                _2763 = _2762;
                int _2766 = _2765 + 1;
                _2762 = _2763;
                _2765 = _2766;
                continue;
            }
            float _2800 = _2754.x;
            float _2807;
            if (_2800 < 0.0)
            {
                _2807 = min(_2800, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _2807 = max(_2800, 9.9999997473787516355514526367188e-06);
            }
            float _2808 = _2754.y;
            float _2815;
            if (_2808 < 0.0)
            {
                _2815 = min(_2808, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _2815 = max(_2808, 9.9999997473787516355514526367188e-06);
            }
            float _2816 = _2754.z;
            float _2823;
            if (_2816 < 0.0)
            {
                _2823 = min(_2816, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _2823 = max(_2816, 9.9999997473787516355514526367188e-06);
            }
            vec3 _2824 = vec3(_2807, _2815, _2823);
            vec3 _2828 = max((roomLow[_2765].xyz - pass_TEXCOORD0.xyz) / _2824, _2784 / _2824);
            vec3 _2841 = normalize((pass_TEXCOORD0.xyz + (_2824 * max(min(_2828.x, min(_2828.y, _2828.z)), 0.0))) - roomPlace[_2765].xyz);
            float _2843 = exp2(-_2760);
            vec2 _2846 = vec2(2.0, reflectionRows);
            float _2849 = reflectionSize * _2843;
            vec3 _2859 = _2841 / vec3((abs(_2841.x) + abs(_2841.y)) + abs(_2841.z));
            vec2 _2866 = vec2((_2859.x < 0.0) ? (-1.0) : 1.0, (_2859.z < 0.0) ? (-1.0) : 1.0);
            bool _2868 = _2859.y >= 0.0;
            vec2 _2877;
            if (_2868)
            {
                _2877 = _2859.xz;
            }
            else
            {
                _2877 = (vec2(1.0) - abs(_2859.zx)) * _2866;
            }
            float _2887 = float(_2765);
            float _2898 = exp2((-1.0) - _2760);
            float _2899 = reflectionSize * _2898;
            vec2 _2908;
            if (_2868)
            {
                _2908 = _2859.xz;
            }
            else
            {
                _2908 = (vec2(1.0) - abs(_2859.zx)) * _2866;
            }
            _2763 = _2762 + (vec4(mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _2843), _2887) + ((((((_2877 * 0.5) + vec2(0.5)) * (_2849 - 2.0)) + vec2(1.0)) / vec2(_2849)) * _2843)) / _2846, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _2898), _2887) + ((((((_2908 * 0.5) + vec2(0.5)) * (_2899 - 2.0)) + vec2(1.0)) / vec2(_2899)) * _2898)) / _2846, 0.0).xyz, vec3(_2758 - _2760)), 1.0) * _2796);
            int _2766 = _2765 + 1;
            _2762 = _2763;
            _2765 = _2766;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _2950;
    if (_2762.w > 0.0)
    {
        _2950 = vec4(_2762.xyz / vec3(_2762.w), clamp(_2762.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _2950 = vec4(0.0);
    }
    float _2951 = _841 * _841;
    vec3 _2954 = normalize(_2754 + vec3(0.0, _2951, 0.0));
    bool _2964;
    if (skyRow >= 0)
    {
        _2964 = bakedRange <= 0.0;
    }
    else
    {
        _2964 = false;
    }
    vec3 _3112;
    if (_2964)
    {
        float _2971 = clamp(((_841 * 0.5) - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
        float _2973 = min(floor(_2971), 4.0);
        float _2975 = exp2(-_2973);
        vec2 _2978 = vec2(2.0, reflectionRows);
        float _2981 = reflectionSize * _2975;
        vec3 _2991 = _2954 / vec3((abs(_2954.x) + abs(_2954.y)) + abs(_2954.z));
        vec2 _2998 = vec2((_2991.x < 0.0) ? (-1.0) : 1.0, (_2991.z < 0.0) ? (-1.0) : 1.0);
        bool _3000 = _2991.y >= 0.0;
        vec2 _3009;
        if (_3000)
        {
            _3009 = _2991.xz;
        }
        else
        {
            _3009 = (vec2(1.0) - abs(_2991.zx)) * _2998;
        }
        float _3019 = float(skyRow);
        float _3030 = exp2((-1.0) - _2973);
        float _3031 = reflectionSize * _3030;
        vec2 _3040;
        if (_3000)
        {
            _3040 = _2991.xz;
        }
        else
        {
            _3040 = (vec2(1.0) - abs(_2991.zx)) * _2998;
        }
        _3112 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _2975), _3019) + ((((((_3009 * 0.5) + vec2(0.5)) * (_2981 - 2.0)) + vec2(1.0)) / vec2(_2981)) * _2975)) / _2978, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _3030), _3019) + ((((((_3040 * 0.5) + vec2(0.5)) * (_3031 - 2.0)) + vec2(1.0)) / vec2(_3031)) * _3030)) / _2978, 0.0).xyz, vec3(_2971 - _2973));
    }
    else
    {
        vec3 _3111;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _3069 = _2954 * _2954;
                _3111 = (((ambientCube[int(_2954.x < 0.0)] * _3069.x) + (ambientCube[(_2954.y < 0.0) ? 3 : 2] * _3069.y)) + (ambientCube[(_2954.z < 0.0) ? 5 : 4] * _3069.z)).xyz;
                break;
            }
            float _3098 = _2954.y;
            float _3103 = 0.25 * _2951;
            _3111 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_3098, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _3103, 0.0199999995529651641845703125 + _3103, _3098)));
            break;
        } while(false);
        _3112 = _3111;
    }
    vec3 _3116 = mix(_3112, _2950.xyz, vec3(_2950.w));
    vec3 _3314;
    if (_852)
    {
        vec3 _3119 = pass_TEXCOORD0.xyz + vec3(0.0, 0.00999999977648258209228515625, 0.0);
        float _3121 = (0.60000002384185791015625 * _406) + 4.0;
        float _3123 = 0.1500000059604644775390625 + (0.0199999995529651641845703125 * _406);
        vec2 _3273;
        bool _3274;
        do
        {
            float _3128;
            float _3133;
            vec2 _3268;
            bool _3269;
            vec2 _3270;
            bool _3271;
            float _3127 = _406;
            int _3130 = 1;
            float _3132 = 0.0;
            for (;;)
            {
                if (_3130 <= 14)
                {
                    float _3138 = float(_3130) * 0.071428574621677398681640625;
                    _3133 = (_3121 * _3138) * sqrt(_3138);
                    vec4 _3147 = toClip * vec4(_3119 + (_2754 * _3133), 1.0);
                    _3128 = max(_3147.w, 0.00999999977648258209228515625);
                    vec2 _3158 = vec3(gl_FragCoord.xy + (((_3147.xy / vec2(_3128)) - _847) * sceneSpan.zw), _3128).xy;
                    bool _3169;
                    if (all(greaterThan(_3158, sceneEnds.xy)))
                    {
                        _3169 = all(lessThan(_3158, sceneEnds.zw));
                    }
                    else
                    {
                        _3169 = false;
                    }
                    if (!_3169)
                    {
                        _3268 = _315;
                        _3269 = _314;
                        _3270 = gl_FragCoord.xy;
                        _3271 = false;
                        break;
                    }
                    float _3188 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_3158 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                    bool _3193;
                    if (_3188 < _3128)
                    {
                        _3193 = _3188 > 0.0;
                    }
                    else
                    {
                        _3193 = false;
                    }
                    bool _3199;
                    if (_3193)
                    {
                        _3199 = _3188 > (min(_3128, _3127) - _3123);
                    }
                    else
                    {
                        _3199 = false;
                    }
                    if (_3199)
                    {
                        float _3206;
                        _3206 = _3133;
                        float _3204;
                        float _3207;
                        float _3203 = _3132;
                        int _3208 = 0;
                        for (; _3208 < 4; _3203 = _3204, _3206 = _3207, _3208++)
                        {
                            float _3214 = 0.5 * (_3203 + _3206);
                            vec4 _3221 = toClip * vec4(_3119 + (_2754 * _3214), 1.0);
                            float _3223 = max(_3221.w, 0.00999999977648258209228515625);
                            float _3243 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_3221.xy / vec2(_3223)) - _847) * sceneSpan.zw), _3223).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                            bool _3248;
                            if (_3243 < _3223)
                            {
                                _3248 = _3243 > 0.0;
                            }
                            else
                            {
                                _3248 = false;
                            }
                            _3207 = _3248 ? _3214 : _3206;
                            _3204 = _3248 ? _3203 : _3214;
                        }
                        vec4 _3255 = toClip * vec4(_3119 + (_2754 * _3206), 1.0);
                        float _3257 = max(_3255.w, 0.00999999977648258209228515625);
                        vec2 _3267 = vec3(gl_FragCoord.xy + (((_3255.xy / vec2(_3257)) - _847) * sceneSpan.zw), _3257).xy;
                        _3268 = _3267;
                        _3269 = true;
                        _3270 = _3267;
                        _3271 = true;
                        break;
                    }
                    _3127 = _3128;
                    _3130++;
                    _3132 = _3133;
                    continue;
                }
                else
                {
                    _3268 = _315;
                    _3269 = _314;
                    _3270 = gl_FragCoord.xy;
                    _3271 = false;
                    break;
                }
            }
            if (_3271)
            {
                _3273 = _3268;
                _3274 = _3269;
                break;
            }
            _3273 = _3270;
            _3274 = _3271;
            break;
        } while(false);
        vec3 _3313;
        if (_3274)
        {
            vec2 _3285 = min(_3273 - sceneEnds.xy, sceneEnds.zw - _3273) / abs(sceneSpan.zw);
            vec3 _3293 = textureLod(texture0, clamp(_3273, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
            _3313 = mix(_3116, mix(_3293 * vec3(0.077399380505084991455078125), pow(max((_3293 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _3293)) / vec3(max(exposure, 9.9999997473787516355514526367188e-05)), vec3(clamp(min(_3285.x, _3285.y) * 8.0, 0.0, 1.0)));
        }
        else
        {
            _3313 = _3116;
        }
        _3314 = _3313;
    }
    else
    {
        _3314 = _3116;
    }
    float _3318 = clamp(dot(_821, _1186), 0.0, 1.0);
    vec3 _3320 = normalize(_1186 + _394);
    float _3322 = clamp(dot(_821, _3320), 0.0, 1.0);
    float _3325 = _2951 * _2951;
    float _3329 = (((_3322 * _3325) - _3322) * _3322) + 1.0;
    float _3331 = _2951 / clamp(_2951, 0.0, 1.0);
    float _3337 = 1.0 - _3325;
    float _3340 = sqrt(((_843 * _843) * _3337) + _3325);
    vec3 _3361;
    _3361 = vec3(0.0);
    vec3 _3362;
    int _3364 = 0;
    for (;;)
    {
        bool _3374;
        if (_3364 < 32)
        {
            _3374 = _3364 < lightCount;
        }
        else
        {
            _3374 = false;
        }
        if (_3374)
        {
            int _3386 = int(lightColor[_3364].w);
            int _3387 = _3386 & 3;
            int _3390 = ((_3386 >> 2) & 15) - 1;
            vec3 _3703;
            do
            {
                if (_3387 == 2)
                {
                    vec3 _3512;
                    do
                    {
                        vec3 _3405 = lightPlace[_3364].xyz - pass_TEXCOORD0.xyz;
                        float _3406 = dot(_3405, lightAim[_3364].xyz);
                        float _3408 = dot(_3405, _3405);
                        bool _3414;
                        if ((-_3406) > 0.0)
                        {
                            _3414 = _3408 > (lightPlace[_3364].w * lightPlace[_3364].w);
                        }
                        else
                        {
                            _3414 = true;
                        }
                        if (_3414)
                        {
                            _3512 = vec3(0.0);
                            break;
                        }
                        vec3 _3421 = normalize(cross(lightAim[_3364].xyz, lightSide[_3364].xyz)) * lightSide[_3364].w;
                        float _3423 = _3408 / (lightPlace[_3364].w * lightPlace[_3364].w);
                        float _3426 = clamp(1.0 - (_3423 * _3423), 0.0, 1.0);
                        float _3430 = dot(_2746, lightAim[_3364].xyz);
                        float _3437;
                        if (_3430 < (-0.001000000047497451305389404296875))
                        {
                            _3437 = _3406 / _3430;
                        }
                        else
                        {
                            _3437 = sqrt(_3408);
                        }
                        vec3 _3440 = (pass_TEXCOORD0.xyz + (_2746 * _3437)) - lightPlace[_3364].xyz;
                        vec3 _3455 = ((lightPlace[_3364].xyz + (lightSide[_3364].xyz * clamp(dot(_3440, lightSide[_3364].xyz) / max(dot(lightSide[_3364].xyz, lightSide[_3364].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_3421 * clamp(dot(_3440, _3421) / max(dot(_3421, _3421), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0.xyz;
                        float _3457 = max(length(_3455), 0.001000000047497451305389404296875);
                        vec3 _3459 = vec3(_3457);
                        vec3 _3467 = _3455 / _3459;
                        float _3474 = clamp(dot(_821, _3467), 0.0, 1.0);
                        vec3 _3476 = normalize(_3467 + _394);
                        float _3478 = clamp(dot(_821, _3476), 0.0, 1.0);
                        float _3484 = (((_3478 * _3325) - _3478) * _3478) + 1.0;
                        float _3487 = _2951 / clamp(_2951 + clamp((sqrt((4.0 * length(lightSide[_3364].xyz)) * lightSide[_3364].w) * 0.25) / _3457, 0.0, 1.0), 0.0, 1.0);
                        _3512 = (((((lightColor[_3364].xyz * clamp(dot((-_3455) / _3459, lightAim[_3364].xyz), 0.0, 1.0)) / vec3(max(_3457 * _3457, 0.00999999977648258209228515625))) * _3474) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_394, _3476), 0.0, 1.0), 5.0))) * min((((_3325 / (_3484 * _3484)) * _3487) * _3487) * (0.5 / max((_3474 * _3340) + (_843 * sqrt(((_3474 * _3474) * _3337) + _3325)), 9.9999997473787516355514526367188e-05)), 64.0))) * _3426) * _3426;
                        break;
                    } while(false);
                    _3703 = _3512;
                    break;
                }
                vec3 _3513 = lightPlace[_3364].xyz - pass_TEXCOORD0.xyz;
                float _3514 = dot(_3513, _3513);
                bool _3515 = _3387 == 3;
                float _3522;
                if (_3515)
                {
                    _3522 = max(length(lightSide[_3364].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _3522 = 0.0;
                }
                float _3523 = lightPlace[_3364].w + _3522;
                if (_3514 > (_3523 * _3523))
                {
                    _3703 = vec3(0.0);
                    break;
                }
                vec3 _3574;
                float _3575;
                vec3 _3576;
                if (_3515)
                {
                    vec3 _3532 = lightSide[_3364].xyz / vec3(_3522);
                    float _3533 = dot(_3513, _3532);
                    float _3540 = max(sqrt(max(_3514 - (_3533 * _3533), 0.0)), max(lightAim[_3364].w, 0.0500000007450580596923828125));
                    vec3 _3544 = lightPlace[_3364].xyz + (_3532 * clamp(-_3533, -_3522, _3522));
                    vec3 _3545 = _3544 - pass_TEXCOORD0.xyz;
                    float _3561 = dot(lightSide[_3364].xyz, _2746);
                    _3574 = lightPlace[_3364].xyz + (lightSide[_3364].xyz * clamp(((dot(_2746, _3513) * _3561) - dot(_3513, lightSide[_3364].xyz)) / max(dot(lightSide[_3364].xyz, lightSide[_3364].xyz) - (_3561 * _3561), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _3575 = ((atan((_3522 + _3533) / _3540) + atan((_3522 - _3533) / _3540)) / ((2.0 * _3522) * _3540)) * max(dot(_3545, _3545), max(lightAim[_3364].w * lightAim[_3364].w, 0.00999999977648258209228515625));
                    _3576 = _3544;
                }
                else
                {
                    _3574 = lightPlace[_3364].xyz;
                    _3575 = 1.0;
                    _3576 = lightPlace[_3364].xyz;
                }
                vec3 _3577 = _3576 - pass_TEXCOORD0.xyz;
                float _3578 = dot(_3577, _3577);
                float _3580 = _3578 / (lightPlace[_3364].w * lightPlace[_3364].w);
                float _3583 = clamp(1.0 - (_3580 * _3580), 0.0, 1.0);
                vec3 _3590 = (lightColor[_3364].xyz * ((_3583 * _3583) / max(_3578, max(lightAim[_3364].w * lightAim[_3364].w, 0.00999999977648258209228515625)))) * _3575;
                vec3 _3593 = _3577 * inversesqrt(max(_3578, 9.9999999747524270787835121154785e-07));
                vec3 _3606;
                if (_3387 == 1)
                {
                    float _3603 = clamp((dot(-_3593, lightAim[_3364].xyz) - lightSide[_3364].x) * lightSide[_3364].y, 0.0, 1.0);
                    _3606 = _3590 * (_3603 * _3603);
                }
                else
                {
                    _3606 = _3590;
                }
                bool _3611;
                if (lightAim[_3364].w <= 0.0)
                {
                    _3611 = _3387 != 3;
                }
                else
                {
                    _3611 = false;
                }
                if (_3611)
                {
                    float _3615 = clamp(dot(_821, _3593), 0.0, 1.0);
                    vec3 _3617 = normalize(_3593 + _394);
                    float _3619 = clamp(dot(_821, _3617), 0.0, 1.0);
                    float _3625 = (((_3619 * _3325) - _3619) * _3619) + 1.0;
                    _3703 = (_3606 * _3615) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_394, _3617), 0.0, 1.0), 5.0))) * min((((_3325 / (_3625 * _3625)) * _3331) * _3331) * (0.5 / max((_3615 * _3340) + (_843 * sqrt(((_3615 * _3615) * _3337) + _3325)), 9.9999997473787516355514526367188e-05)), 64.0));
                    break;
                }
                vec3 _3648 = _3574 - pass_TEXCOORD0.xyz;
                vec3 _3651 = (_2746 * dot(_3648, _2746)) - _3648;
                vec3 _3658 = _3648 + (_3651 * clamp(lightAim[_3364].w * inversesqrt(max(dot(_3651, _3651), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _3660 = max(length(_3658), 0.001000000047497451305389404296875);
                vec3 _3662 = _3658 / vec3(_3660);
                float _3667 = clamp(dot(_821, _3662), 0.0, 1.0);
                vec3 _3669 = normalize(_3662 + _394);
                float _3671 = clamp(dot(_821, _3669), 0.0, 1.0);
                float _3677 = (((_3671 * _3325) - _3671) * _3671) + 1.0;
                float _3680 = _2951 / clamp(_2951 + clamp((lightAim[_3364].w * 0.5) / _3660, 0.0, 1.0), 0.0, 1.0);
                _3703 = (_3606 * _3667) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_394, _3669), 0.0, 1.0), 5.0))) * min((((_3325 / (_3677 * _3677)) * _3680) * _3680) * (0.5 / max((_3667 * _3340) + (_843 * sqrt(((_3667 * _3667) * _3337) + _3325)), 9.9999997473787516355514526367188e-05)), 64.0));
                break;
            } while(false);
            bool _3709;
            if (_3390 >= 0)
            {
                _3709 = any(greaterThan(_3703, vec3(0.00200000009499490261077880859375)));
            }
            else
            {
                _3709 = false;
            }
            vec3 _3891;
            if (_3709)
            {
                float _3889;
                do
                {
                    vec3 _3716 = pass_TEXCOORD0.xyz - lightPlace[_3364].xyz;
                    float _3725 = ((2.0 * lightShadowPlace[_3390].w) * length(_3716)) / (lightShadowPlace[_3390].z / lightShadowTexel);
                    vec3 _3735 = _3716 + ((_821 * _3725) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_821, -normalize(_3716)), 0.0, 1.0)))));
                    bool _3741;
                    if (_3387 != 0)
                    {
                        _3741 = _3387 == 3;
                    }
                    else
                    {
                        _3741 = true;
                    }
                    vec3 _3819;
                    vec2 _3820;
                    if (_3741)
                    {
                        int _3798;
                        vec3 _3799;
                        do
                        {
                            vec3 _3747 = abs(_3735);
                            float _3748 = _3747.x;
                            float _3749 = _3747.y;
                            bool _3755;
                            if (_3748 >= _3749)
                            {
                                _3755 = _3748 >= _3747.z;
                            }
                            else
                            {
                                _3755 = false;
                            }
                            if (_3755)
                            {
                                bool _3759 = _3735.x > 0.0;
                                float _3767;
                                if (_3759)
                                {
                                    _3767 = _3735.z;
                                }
                                else
                                {
                                    _3767 = -_3735.z;
                                }
                                _3798 = _3759 ? 0 : 1;
                                _3799 = vec3(_3767, _3735.y, _3748);
                                break;
                            }
                            float _3770 = _3747.z;
                            if (_3749 >= _3770)
                            {
                                bool _3775 = _3735.y > 0.0;
                                float _3783;
                                if (_3775)
                                {
                                    _3783 = _3735.x;
                                }
                                else
                                {
                                    _3783 = -_3735.x;
                                }
                                _3798 = _3775 ? 2 : 3;
                                _3799 = vec3(_3783, _3735.z, _3749);
                                break;
                            }
                            bool _3787 = _3735.z > 0.0;
                            float _3795;
                            if (_3787)
                            {
                                _3795 = -_3735.x;
                            }
                            else
                            {
                                _3795 = _3735.x;
                            }
                            _3798 = _3787 ? 4 : 5;
                            _3799 = vec3(_3795, _3735.y, _3770);
                            break;
                        } while(false);
                        _3819 = _3799;
                        _3820 = lightShadowPlace[_3390].xy + (vec2(float(_3798 - 3 * (_3798 / 3)), float(_3798 / 3)) * lightShadowPlace[_3390].z);
                    }
                    else
                    {
                        bvec3 _3810 = bvec3(abs(lightAim[_3364].y) > 0.9900000095367431640625);
                        vec3 _3813 = normalize(cross(lightAim[_3364].xyz, vec3(_3810.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _3810.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _3810.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _3819 = vec3(dot(_3735, _3813), dot(_3735, cross(_3813, lightAim[_3364].xyz)), dot(_3735, lightAim[_3364].xyz));
                        _3820 = lightShadowPlace[_3390].xy;
                    }
                    if (_3819.z <= 0.0500000007450580596923828125)
                    {
                        _3889 = 1.0;
                        break;
                    }
                    vec2 _3830 = ((_3819.xy / vec2(_3819.z * lightShadowPlace[_3390].w)) * 0.5) + vec2(0.5);
                    bool _3838;
                    if (!any(lessThan(_3830, vec2(0.0))))
                    {
                        _3838 = any(greaterThan(_3830, vec2(1.0)));
                    }
                    else
                    {
                        _3838 = true;
                    }
                    if (_3838)
                    {
                        _3889 = 1.0;
                        break;
                    }
                    float _3848 = (lightPlace[_3364].w / (lightPlace[_3364].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_3819.z - (_3725 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _3849 = vec2(lightShadowTexel);
                    vec2 _3850 = _3820 + _3849;
                    vec2 _3853 = (_3820 + vec2(lightShadowPlace[_3390].z)) - _3849;
                    vec2 _3855 = _3820 + (_3830 * lightShadowPlace[_3390].z);
                    float _3856 = lightShadowTexel * 1.7000000476837158203125;
                    float _3864;
                    _3864 = textureLod(lightShadowMap, vec3(clamp(_3855, _3850, _3853), _3848), 0.0) * 1.5;
                    for (int _3867 = 0; _3867 < 8; )
                    {
                        float _3873 = (float(_3867) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _3864 += textureLod(lightShadowMap, vec3(clamp(_3855 + ((vec2(cos(_3873), sin(_3873)) * (((_3867 - 2 * (_3867 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _3856), _3850, _3853), _3848), 0.0);
                        _3867++;
                        continue;
                    }
                    _3889 = _3864 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _3891 = _3703 * _3889;
            }
            else
            {
                _3891 = _3703;
            }
            _3362 = _3361 + _3891;
            _3361 = _3362;
            _3364++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _3895 = mix(((((mix(waterColor, vec3(0.36000001430511474609375, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(clamp(_2491, 0.0, 1.0) * 0.449999988079071044921875)) * (((ambientCube[2] * 1.0).xyz * 0.89999997615814208984375) + (sunColor * ((_1945 * clamp(_1186.y, 0.0, 1.0)) * 0.5)))) * (vec3(1.0) - _2729)) * _2744) + (_3314 * (0.0199999995529651641845703125 + _1182))) + ((((sunColor * _3318) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_394, _3320), 0.0, 1.0), 5.0))) * min((((_3325 / (_3329 * _3329)) * _3331) * _3331) * (0.5 / max((_3318 * _3340) + (_843 * sqrt(((_3318 * _3318) * _3337) + _3325)), 9.9999997473787516355514526367188e-05)), 64.0))) * _1945) + _3361), _2715, vec3(_2714));
    vec3 _3898 = (_2729 * _2744) * (1.0 - _2714);
    vec3 _3900 = max(vec3(1.0) - _3898, vec3(0.001000000047497451305389404296875));
    vec3 _3904 = (_3895 / _3900) * exposure;
    vec3 _3974;
    do
    {
        if (airHides.y <= 0.0)
        {
            _3974 = _3904;
            break;
        }
        float _3913 = max(length(_396), 0.001000000047497451305389404296875);
        float _3915 = dot(_396, sunDirection) / _3913;
        float _3918 = airAhead * airAhead;
        float _3924 = inversesqrt(max((1.0 + _3918) - ((2.0 * airAhead) * _3915), 9.9999997473787516355514526367188e-05));
        float _3951 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _3954 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _3955 = _3954 - _3951;
        float _3969;
        if (abs(_3955) > 0.001000000047497451305389404296875)
        {
            _3969 = (exp(-_3951) - exp(-_3954)) / _3955;
        }
        else
        {
            _3969 = exp(-_3951);
        }
        _3974 = mix(((airEven * (1.0 + (_3915 * _3915))) + (airForward * ((((1.0 - _3918) * _3924) * _3924) * _3924))) + airAround, _3904, exp((-airHides) * (_3913 * _3969)));
        break;
    } while(false);
    vec3 _4012;
    if (isUnbounded != 0)
    {
        _4012 = _3974;
    }
    else
    {
        vec3 _4011;
        do
        {
            float _3987 = max(_3974.x, max(_3974.y, _3974.z));
            if (_3987 < 0.7599999904632568359375)
            {
                _4011 = _3974;
                break;
            }
            float _3993 = 1.0 - (0.0576000027358531951904296875 / (_3987 + (-0.519999980926513671875)));
            _4011 = mix(mix(vec3(_3993), (_3974 * _3993) / vec3(_3987), vec3(1.0 / ((0.1500000059604644775390625 * (_3987 - _3993)) + 1.0))), mix(_3974, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3974, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3974)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _4012 = _4011;
    }
    bool _4017;
    vec3 _4035;
    do
    {
        _4017 = mistAhead.w <= 0.0;
        if (_4017)
        {
            _4035 = viewPos;
            break;
        }
        vec3 _4022 = pass_TEXCOORD0.xyz - mistEye;
        _4035 = mistEye + (_4022 * min(1.0 / max(dot(_4022, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _4105;
    do
    {
        if (fogThickness <= 0.0)
        {
            _4105 = _4012;
            break;
        }
        vec3 _4043 = pass_TEXCOORD0.xyz - _4035;
        float _4048 = sqrt(dot(_4043, _4043) * dot(sunDirection.xz, sunDirection.xz));
        float _4057;
        if (_4048 > 9.9999997473787516355514526367188e-05)
        {
            _4057 = clamp(dot(_4043.xz, sunDirection.xz) / _4048, 0.0, 1.0);
        }
        else
        {
            _4057 = 0.0;
        }
        float _4082 = max((_4035.y - fogFloor) * fogThinning, -4.0);
        float _4085 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _4086 = _4085 - _4082;
        float _4100;
        if (abs(_4086) > 0.001000000047497451305389404296875)
        {
            _4100 = (exp(-_4082) - exp(-_4085)) / _4086;
        }
        else
        {
            _4100 = exp(-_4082);
        }
        _4105 = mix(mix(fogColor, fogSunColor, vec3(_4057)) + (fogGlow * pow(clamp(dot(normalize(_4043), sunDirection), 0.0, 1.0), 12.0)), _4012, vec3(exp(((-fogThickness) * length(_4043)) * _4100)));
        break;
    } while(false);
    vec3 _4239;
    do
    {
        if (_4017)
        {
            _4239 = _4105;
            break;
        }
        vec3 _4112 = pass_TEXCOORD0.xyz - mistEye;
        float _4116 = dot(_4112, mistAhead.xyz);
        vec2 _4130 = vec2(0.5) + ((vec2(dot(_4112, mistAcross.xyz), dot(_4112, mistUpward.xyz)) * 0.5) / vec2(max(_4116, 9.9999997473787516355514526367188e-05)));
        float _4138 = sqrt(clamp(_4116 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _4141 = floor(_4138 + (-0.5));
        float _4142 = (_4138 - 1.0) - _4141;
        float _4143 = _4141 - 1.0;
        vec4 _4168;
        do
        {
            if (_4143 < 0.0)
            {
                _4168 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4158 = mistTile.xy * 0.5;
            _4168 = textureLod(mistMap, (vec2(_4143 - mistTile.z * trunc(_4143 / mistTile.z), floor(_4143 / mistTile.z)) + clamp(_4130, _4158, vec2(1.0) - _4158)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _4169 = 0.5 - _4142;
        float _4175 = min(_4141 + 1.0, mistUpward.w - 1.0);
        vec4 _4200;
        do
        {
            if (_4175 < 0.0)
            {
                _4200 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4190 = mistTile.xy * 0.5;
            _4200 = textureLod(mistMap, (vec2(_4175 - mistTile.z * trunc(_4175 / mistTile.z), floor(_4175 / mistTile.z)) + clamp(_4130, _4190, vec2(1.0) - _4190)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _4201 = 0.5 + _4142;
        vec4 _4229;
        do
        {
            if (_4141 < 0.0)
            {
                _4229 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4219 = mistTile.xy * 0.5;
            _4229 = textureLod(mistMap, (vec2(_4141 - mistTile.z * trunc(_4141 / mistTile.z), floor(_4141 / mistTile.z)) + clamp(_4130, _4219, vec2(1.0) - _4219)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _4234 = ((_4168 * ((0.5 * _4169) * _4169)) + (_4229 * (0.75 - (_4142 * _4142)))) + (_4200 * ((0.5 * _4201) * _4201));
        _4239 = (_4105 * _4234.w) + _4234.xyz;
        break;
    } while(false);
    vec3 _4252 = textureLod(texture0, clamp(vec2(_1171.x ? gl_FragCoord.xy.x : _1113.x, _1171.y ? gl_FragCoord.xy.y : _1113.y), sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
    finalColor = vec4(max((pow(max((_4239 * _3900) + (mix(_4252 * vec3(0.077399380505084991455078125), pow(max((_4252 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _4252)) * _3898), vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), clamp(pass_TEXCOORD0.w * 249.9999847412109375, 0.0, 1.0) * pass_TEXCOORD2.w);
}
