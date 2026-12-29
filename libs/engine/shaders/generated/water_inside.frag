// Made from water_inside.frag.hlsl by tools/build_shaders.py; edit that file instead. 375c98b4c74c3fa9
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

uniform sampler2D waterLightMap;
uniform sampler2D texture1;
uniform sampler2D waterPatternMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2D texture0;

in vec3 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _191;
    float _194;
    float _175 = length(pass_TEXCOORD0);
    vec3 _177 = pass_TEXCOORD0 / vec3(_175);
    vec3 _183 = viewPos + (pass_TEXCOORD0 * insideNearest);
    vec2 _184 = _183.xz;
    float _320;
    do
    {
        _191 = waterLightPlace.xy;
        _194 = waterLightPlace.z;
        vec2 _195 = (_184 - _191) * _194;
        vec2 _197 = (_195 * insideAcross) - vec2(0.5);
        vec2 _198 = floor(_197);
        vec2 _199 = _197 - _198;
        bool _204;
        if (_194 > 0.0)
        {
            _204 = insideAcross < 2.0;
        }
        else
        {
            _204 = true;
        }
        bool _210;
        if (!_204)
        {
            _210 = any(lessThan(_198, vec2(0.0)));
        }
        else
        {
            _210 = true;
        }
        bool _218;
        if (!_210)
        {
            _218 = any(greaterThanEqual(_198 + vec2(1.0), vec2(insideAcross)));
        }
        else
        {
            _218 = true;
        }
        if (_218)
        {
            vec4 _225 = textureLod(waterLightMap, clamp(_195, vec2(0.0), vec2(1.0)), 0.0);
            bool _233;
            if (_194 > 0.0)
            {
                _233 = all(lessThan(abs(_195 - vec2(0.5)), vec2(0.499000012874603271484375)));
            }
            else
            {
                _233 = false;
            }
            bool _238;
            if (_233)
            {
                _238 = _225.w > 0.5;
            }
            else
            {
                _238 = false;
            }
            float _258;
            if (_238)
            {
                _258 = (_225.y / _225.w) + waterLightPlace.w;
            }
            else
            {
                _258 = insideLevel.x + clamp(dot(_184 - viewPos.xz, insideLevel.yz), -0.300000011920928955078125, 0.300000011920928955078125);
            }
            _320 = _258;
            break;
        }
        vec2 _262 = vec2(insideAcross);
        vec4 _265 = textureLod(waterLightMap, (_198 + vec2(0.5)) / _262, 0.0);
        vec4 _271 = textureLod(waterLightMap, (_198 + vec2(1.5, 0.5)) / _262, 0.0);
        vec4 _277 = textureLod(waterLightMap, (_198 + vec2(0.5, 1.5)) / _262, 0.0);
        vec4 _283 = textureLod(waterLightMap, (_198 + vec2(1.5)) / _262, 0.0);
        if (min(min(_265.w, _271.w), min(_277.w, _283.w)) < 0.5)
        {
            _320 = -1000000.0;
            break;
        }
        float _294 = _265.y;
        float _295 = _271.y;
        float _297 = _199.x;
        float _300 = _277.y;
        float _302 = _199.y;
        float _305 = _283.y;
        _320 = (((_297 + _302) < 1.0) ? ((_294 + ((_295 - _294) * _297)) + ((_300 - _294) * _302)) : ((_305 + ((_300 - _305) * (1.0 - _297))) + ((_295 - _305) * (1.0 - _302)))) + waterLightPlace.w;
        break;
    } while(false);
    float _322 = _320 - _183.y;
    float _323 = insideNearest * 0.0199999995529651641845703125;
    if ((_322 + _323) < 0.0)
    {
        discard;
    }
    float _331 = 1.0 - clamp(abs(_322) / _323, 0.0, 1.0);
    float _361;
    if (distanceScale.x != 0.0)
    {
        _361 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (gl_FragCoord.xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
    }
    else
    {
        _361 = 10000.0;
    }
    vec3 _736;
    vec3 _737;
    if (_322 > 0.0)
    {
        float _367 = max(_361 - insideNearest, 0.0) * _175;
        float _378 = max(min(lookTakes.x, min(lookTakes.y, lookTakes.z)), 0.001000000047497451305389404296875);
        float _382 = 1.0 - exp((-_378) * min(_367, 60.0));
        vec3 _385 = normalize(sunDirection);
        float _387 = _385.y;
        vec3 _390 = vec3(_385.x, max(_387, 0.0500000007450580596923828125), _385.z);
        vec3 _393 = refract(-normalize(_390), vec3(0.0, 1.0, 0.0), 0.750187575817108154296875);
        float _398 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
        vec2 _403 = _393.xz / vec2(_393.y);
        float _404 = _177.y;
        float _408 = length(_177.xz - (_403 * _404)) * 204.8000030517578125;
        bool _418;
        if (any(greaterThan(sunColor, vec3(0.0))))
        {
            _418 = sunDirection.y > 0.0;
        }
        else
        {
            _418 = false;
        }
        vec3 _420;
        vec3 _423;
        vec3 _425;
        _420 = vec3(0.0);
        _423 = vec3(0.0);
        _425 = vec3(0.0);
        vec3 _421;
        vec3 _424;
        vec3 _426;
        for (int _427 = 0; _427 < 14; _420 = _421, _423 = _424, _425 = _426, _427++)
        {
            float _436 = 1.0 - (((float(_427) + _398) * 0.071428574621677398681640625) * _382);
            float _439 = (-log(_436)) / _378;
            vec3 _453 = exp((-(lookTakes - vec3(_378))) * _439);
            vec3 _455 = _183 + (_177 * _439);
            vec2 _456 = _455.xz;
            vec2 _458 = (_456 - _191) * _194;
            vec4 _463 = textureLod(waterLightMap, clamp(_458, vec2(0.0), vec2(1.0)), 0.0);
            bool _471;
            if (_194 > 0.0)
            {
                _471 = all(lessThan(abs(_458 - vec2(0.5)), vec2(0.499000012874603271484375)));
            }
            else
            {
                _471 = false;
            }
            bool _476;
            if (_471)
            {
                _476 = _463.w > 0.5;
            }
            else
            {
                _476 = false;
            }
            float _496;
            if (_476)
            {
                _496 = (_463.y / _463.w) + waterLightPlace.w;
            }
            else
            {
                _496 = insideLevel.x + clamp(dot(_456 - viewPos.xz, insideLevel.yz), -0.300000011920928955078125, 0.300000011920928955078125);
            }
            float _497 = _455.y;
            float _499 = max(_496 - _497, 0.0);
            float _501 = max(_499, 0.0);
            _426 = _425 + (_453 * exp((lookTakes * (-1.2000000476837158203125)) * _501));
            vec3 _697;
            if (_418)
            {
                vec2 _523 = _456 + (_403 * _499);
                vec4 _536 = textureLod(waterPatternMap, _523 * vec2(0.4000000059604644775390625), max(2.5, log2(max(_408 * (_382 / ((14.0 * _378) * _436)), 1.0)) - 1.0));
                float _539 = log2(max(_499, 0.001000000047497451305389404296875) * 8.3333339691162109375);
                float _540 = _539 * 0.666666686534881591796875;
                vec4 _565 = lightViewProj * vec4(_455.x, _497, _455.z, 1.0);
                vec3 _571 = ((_565.xyz / vec3(_565.w)) * 0.5) + vec3(0.5);
                bool _579;
                if (shadowsEnabled != 0)
                {
                    _579 = _571.z <= 1.0;
                }
                else
                {
                    _579 = false;
                }
                vec3 _581;
                _581 = vec3(-1.0);
                vec3 _582;
                for (int _584 = 3; _584 >= 0; _581 = _582, _584--)
                {
                    vec2 _598 = (((_571.xy - vec2(0.5)) * shadowAreas[_584].x) + vec2(0.5)) + shadowAreas[_584].yz;
                    vec2 _600 = abs(_598 - vec2(0.5));
                    bool _606;
                    if (_579)
                    {
                        _606 = _584 < shadowCount;
                    }
                    else
                    {
                        _606 = false;
                    }
                    bool _617;
                    if (_606)
                    {
                        _617 = max(_600.x, _600.y) < (0.5 - (2.0 * shadowTexel));
                    }
                    else
                    {
                        _617 = false;
                    }
                    if (_617)
                    {
                        _582 = vec3((vec2(float(_584 - 2 * (_584 / 2)), float(_584 / 2)) + _598) * shadowSpace, _571.z);
                    }
                    else
                    {
                        _582 = _581;
                    }
                }
                float _685;
                do
                {
                    if (cloudShadePlace.z <= 0.0)
                    {
                        _685 = 1.0;
                        break;
                    }
                    vec2 _662 = ((_456 - (cloudShadeLook.xy * (_497 - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
                    vec2 _664 = abs(_662 - vec2(0.5));
                    _685 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _662, 0.0).x, clamp((0.5 - max(_664.x, _664.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((_497 - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
                    break;
                } while(false);
                _697 = (_453 * exp(((-lookTakes) * _501) / vec3(max(sqrt(1.0 - ((1.0 - (sunDirection.y * sunDirection.y)) * 0.562781393527984619140625)), 0.5)))) * (((((_581.x < 0.0) ? 1.0 : textureLod(shadowMap, vec3(max(_581.xy, vec2(0.0)), _581.z), 0.0)) * _685) * mix(1.0, textureLod(waterLightMap, clamp((_523 - _191) * _194, vec2(0.0), vec2(1.0)), 0.0).x, clamp(_499 * 10.0, 0.0, 1.0))) * max(mix(1.0, (dot(_536, clamp(vec4(1.0) - abs(vec4(_540) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_540 - 3.0, 0.0, 1.0) * _536.w)) + (clamp(_539 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _536.x, clamp(_499 * 8.3333339691162109375, 0.0, 1.0))), waterPattern), 0.0));
            }
            else
            {
                _697 = vec3(0.0);
            }
            _421 = _420 + _697;
            _424 = _423 + _453;
        }
        vec3 _701 = exp((-lookTakes) * _367);
        float _726 = inversesqrt(max(1.15999996662139892578125 - (0.800000011920928955078125 * dot(_177, -refract(-_390, vec3(0.0, 1.0, 0.0), 0.750187575817108154296875))), 9.9999997473787516355514526367188e-05));
        _736 = _701;
        _737 = (waterColor * ((((ambientCube[2] * 1.0).xyz * (0.89999997615814208984375 * exp(0.89999997615814208984375 * (1.0 + _404)))) * (_425 / _423)) + ((sunColor * (_420 / _423)) * ((clamp(_387, 0.0, 1.0) * 0.5) * (((2.743999958038330078125 * _726) * _726) * _726))))) * (vec3(1.0) - _701);
    }
    else
    {
        _736 = vec3(1.0);
        _737 = vec3(0.0);
    }
    vec3 _740 = _737 * exposure;
    vec3 _754 = textureLod(texture0, clamp(gl_FragCoord.xy + vec2(0.0, ((_331 * _331) * sceneSpan.w) * 0.119999997317790985107421875), sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
    vec3 _800;
    if (isUnbounded != 0)
    {
        _800 = _740;
    }
    else
    {
        vec3 _799;
        do
        {
            float _775 = max(_740.x, max(_740.y, _740.z));
            if (_775 < 0.7599999904632568359375)
            {
                _799 = _740;
                break;
            }
            float _781 = 1.0 - (0.0576000027358531951904296875 / (_775 + (-0.519999980926513671875)));
            _799 = mix(mix(vec3(_781), (_740 * _781) / vec3(_775), vec3(1.0 / ((0.1500000059604644775390625 * (_775 - _781)) + 1.0))), mix(_740, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_740, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _740)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _800 = _799;
    }
    finalColor = vec4(max((pow(max(((mix(_754 * vec3(0.077399380505084991455078125), pow(max((_754 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _754)) * _736) + _800) * (1.0 - (0.449999988079071044921875 * _331)), vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
