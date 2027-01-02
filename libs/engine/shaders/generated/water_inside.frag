// Made from water_inside.frag.hlsl by tools/build_shaders.py; edit that file instead. 0c415c9859bda309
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
    vec4 _191;
    vec2 _192;
    float _194;
    float _176 = length(pass_TEXCOORD0);
    vec3 _178 = pass_TEXCOORD0 / vec3(_176);
    vec3 _184 = viewPos + (pass_TEXCOORD0 * insideNearest);
    vec2 _185 = _184.xz;
    float _349;
    do
    {
        _191 = waterLightPlaces[0];
        _192 = _191.xy;
        _194 = _191.z;
        vec2 _195 = (_185 - _192) * _194;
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
            vec4 _236 = textureLod(waterLightMap, waterTiles[0].xy + clamp(clamp(_195, vec2(0.0), vec2(1.0)) * waterTiles[0].z, vec2(waterTiles[0].w), vec2(waterTiles[0].z - waterTiles[0].w)), 0.0);
            bool _244;
            if (_194 > 0.0)
            {
                _244 = all(lessThan(abs(_195 - vec2(0.5)), vec2(0.499000012874603271484375)));
            }
            else
            {
                _244 = false;
            }
            bool _249;
            if (_244)
            {
                _249 = _236.w > 0.5;
            }
            else
            {
                _249 = false;
            }
            float _268;
            if (_249)
            {
                _268 = (_236.y / _236.w) + _191.w;
            }
            else
            {
                _268 = insideLevel.x + clamp(dot(_185 - viewPos.xz, insideLevel.yz), -0.300000011920928955078125, 0.300000011920928955078125);
            }
            _349 = _268;
            break;
        }
        vec2 _270 = vec2(insideAcross);
        vec2 _280 = vec2(waterTiles[0].w);
        vec2 _282 = vec2(waterTiles[0].z - waterTiles[0].w);
        vec4 _286 = textureLod(waterLightMap, waterTiles[0].xy + clamp(((_198 + vec2(0.5)) / _270) * waterTiles[0].z, _280, _282), 0.0);
        vec4 _295 = textureLod(waterLightMap, waterTiles[0].xy + clamp(((_198 + vec2(1.5, 0.5)) / _270) * waterTiles[0].z, _280, _282), 0.0);
        vec4 _304 = textureLod(waterLightMap, waterTiles[0].xy + clamp(((_198 + vec2(0.5, 1.5)) / _270) * waterTiles[0].z, _280, _282), 0.0);
        vec4 _313 = textureLod(waterLightMap, waterTiles[0].xy + clamp(((_198 + vec2(1.5)) / _270) * waterTiles[0].z, _280, _282), 0.0);
        if (min(min(_286.w, _295.w), min(_304.w, _313.w)) < 0.5)
        {
            _349 = -1000000.0;
            break;
        }
        float _324 = _286.y;
        float _325 = _295.y;
        float _327 = _199.x;
        float _330 = _304.y;
        float _332 = _199.y;
        float _335 = _313.y;
        _349 = (((_327 + _332) < 1.0) ? ((_324 + ((_325 - _324) * _327)) + ((_330 - _324) * _332)) : ((_335 + ((_330 - _335) * (1.0 - _327))) + ((_325 - _335) * (1.0 - _332)))) + _191.w;
        break;
    } while(false);
    float _351 = _349 - _184.y;
    float _352 = insideNearest * 0.0199999995529651641845703125;
    if ((_351 + _352) < 0.0)
    {
        discard;
    }
    float _360 = 1.0 - clamp(abs(_351) / _352, 0.0, 1.0);
    float _390;
    if (distanceScale.x != 0.0)
    {
        _390 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (gl_FragCoord.xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
    }
    else
    {
        _390 = 10000.0;
    }
    vec3 _780;
    vec3 _781;
    if (_351 > 0.0)
    {
        float _396 = max(_390 - insideNearest, 0.0) * _176;
        float _407 = max(min(lookTakes.x, min(lookTakes.y, lookTakes.z)), 0.001000000047497451305389404296875);
        float _411 = 1.0 - exp((-_407) * min(_396, 60.0));
        vec3 _414 = normalize(sunDirection);
        float _416 = _414.y;
        vec3 _419 = vec3(_414.x, max(_416, 0.0500000007450580596923828125), _414.z);
        vec3 _422 = refract(-normalize(_419), vec3(0.0, 1.0, 0.0), 0.750187575817108154296875);
        float _427 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
        vec2 _432 = _422.xz / vec2(_422.y);
        float _433 = _178.y;
        float _437 = length(_178.xz - (_432 * _433)) * 204.8000030517578125;
        bool _447;
        if (any(greaterThan(sunColor, vec3(0.0))))
        {
            _447 = sunDirection.y > 0.0;
        }
        else
        {
            _447 = false;
        }
        vec3 _449;
        vec3 _452;
        vec3 _454;
        _449 = vec3(0.0);
        _452 = vec3(0.0);
        _454 = vec3(0.0);
        vec3 _450;
        vec3 _453;
        vec3 _455;
        for (int _456 = 0; _456 < 14; _449 = _450, _452 = _453, _454 = _455, _456++)
        {
            float _465 = 1.0 - (((float(_456) + _427) * 0.071428574621677398681640625) * _411);
            float _468 = (-log(_465)) / _407;
            vec3 _482 = exp((-(lookTakes - vec3(_407))) * _468);
            vec3 _484 = _184 + (_178 * _468);
            vec2 _485 = _484.xz;
            vec2 _487 = (_485 - _192) * _194;
            vec2 _497 = vec2(waterTiles[0].w);
            vec2 _499 = vec2(waterTiles[0].z - waterTiles[0].w);
            vec4 _503 = textureLod(waterLightMap, waterTiles[0].xy + clamp(clamp(_487, vec2(0.0), vec2(1.0)) * waterTiles[0].z, _497, _499), 0.0);
            bool _511;
            if (_194 > 0.0)
            {
                _511 = all(lessThan(abs(_487 - vec2(0.5)), vec2(0.499000012874603271484375)));
            }
            else
            {
                _511 = false;
            }
            bool _516;
            if (_511)
            {
                _516 = _503.w > 0.5;
            }
            else
            {
                _516 = false;
            }
            float _535;
            if (_516)
            {
                _535 = (_503.y / _503.w) + _191.w;
            }
            else
            {
                _535 = insideLevel.x + clamp(dot(_485 - viewPos.xz, insideLevel.yz), -0.300000011920928955078125, 0.300000011920928955078125);
            }
            float _536 = _484.y;
            float _538 = max(_535 - _536, 0.0);
            float _540 = max(_538, 0.0);
            _455 = _454 + (_482 * exp((lookTakes * (-1.2000000476837158203125)) * _540));
            vec3 _741;
            if (_447)
            {
                vec2 _562 = _485 + (_432 * _538);
                vec4 _580 = textureLod(waterPatternMap, _562 * vec2(0.4000000059604644775390625), max(2.5, log2(max(_437 * (_411 / ((14.0 * _407) * _465)), 1.0)) - 1.0));
                float _583 = log2(max(_538, 0.001000000047497451305389404296875) * 8.3333339691162109375);
                float _584 = _583 * 0.666666686534881591796875;
                vec4 _609 = lightViewProj * vec4(_484.x, _536, _484.z, 1.0);
                vec3 _615 = ((_609.xyz / vec3(_609.w)) * 0.5) + vec3(0.5);
                bool _623;
                if (shadowsEnabled != 0)
                {
                    _623 = _615.z <= 1.0;
                }
                else
                {
                    _623 = false;
                }
                vec3 _625;
                _625 = vec3(-1.0);
                vec3 _626;
                for (int _628 = 3; _628 >= 0; _625 = _626, _628--)
                {
                    vec2 _642 = (((_615.xy - vec2(0.5)) * shadowAreas[_628].x) + vec2(0.5)) + shadowAreas[_628].yz;
                    vec2 _644 = abs(_642 - vec2(0.5));
                    bool _650;
                    if (_623)
                    {
                        _650 = _628 < shadowCount;
                    }
                    else
                    {
                        _650 = false;
                    }
                    bool _661;
                    if (_650)
                    {
                        _661 = max(_644.x, _644.y) < (0.5 - (2.0 * shadowTexel));
                    }
                    else
                    {
                        _661 = false;
                    }
                    if (_661)
                    {
                        _626 = vec3((vec2(float(_628 - 2 * (_628 / 2)), float(_628 / 2)) + _642) * shadowSpace, _615.z);
                    }
                    else
                    {
                        _626 = _625;
                    }
                }
                float _729;
                do
                {
                    if (cloudShadePlace.z <= 0.0)
                    {
                        _729 = 1.0;
                        break;
                    }
                    vec2 _706 = ((_485 - (cloudShadeLook.xy * (_536 - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
                    vec2 _708 = abs(_706 - vec2(0.5));
                    _729 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _706, 0.0).x, clamp((0.5 - max(_708.x, _708.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((_536 - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
                    break;
                } while(false);
                _741 = (_482 * exp(((-lookTakes) * _540) / vec3(max(sqrt(1.0 - ((1.0 - (sunDirection.y * sunDirection.y)) * 0.562781393527984619140625)), 0.5)))) * (((((_625.x < 0.0) ? 1.0 : textureLod(shadowMap, vec3(max(_625.xy, vec2(0.0)), _625.z), 0.0)) * _729) * mix(1.0, textureLod(waterLightMap, waterTiles[0].xy + clamp(clamp((_562 - _192) * waterLightPlaces[0].z, vec2(0.0), vec2(1.0)) * waterTiles[0].z, _497, _499), 0.0).x, clamp(_538 * 10.0, 0.0, 1.0))) * max(mix(1.0, (dot(_580, clamp(vec4(1.0) - abs(vec4(_584) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_584 - 3.0, 0.0, 1.0) * _580.w)) + (clamp(_583 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _580.x, clamp(_538 * 8.3333339691162109375, 0.0, 1.0))), waterTakes[0].w), 0.0));
            }
            else
            {
                _741 = vec3(0.0);
            }
            _450 = _449 + _741;
            _453 = _452 + _482;
        }
        vec3 _745 = exp((-lookTakes) * _396);
        float _770 = inversesqrt(max(1.15999996662139892578125 - (0.800000011920928955078125 * dot(_178, -refract(-_419, vec3(0.0, 1.0, 0.0), 0.750187575817108154296875))), 9.9999997473787516355514526367188e-05));
        _780 = _745;
        _781 = (waterColor * ((((ambientCube[2] * 1.0).xyz * (0.89999997615814208984375 * exp(0.89999997615814208984375 * (1.0 + _433)))) * (_454 / _452)) + ((sunColor * (_449 / _452)) * ((clamp(_416, 0.0, 1.0) * 0.5) * (((2.743999958038330078125 * _770) * _770) * _770))))) * (vec3(1.0) - _745);
    }
    else
    {
        _780 = vec3(1.0);
        _781 = vec3(0.0);
    }
    vec3 _784 = _781 * exposure;
    vec3 _798 = textureLod(texture0, clamp(gl_FragCoord.xy + vec2(0.0, ((_360 * _360) * sceneSpan.w) * 0.119999997317790985107421875), sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
    vec3 _844;
    if (isUnbounded != 0)
    {
        _844 = _784;
    }
    else
    {
        vec3 _843;
        do
        {
            float _819 = max(_784.x, max(_784.y, _784.z));
            if (_819 < 0.7599999904632568359375)
            {
                _843 = _784;
                break;
            }
            float _825 = 1.0 - (0.0576000027358531951904296875 / (_819 + (-0.519999980926513671875)));
            _843 = mix(mix(vec3(_825), (_784 * _825) / vec3(_819), vec3(1.0 / ((0.1500000059604644775390625 * (_819 - _825)) + 1.0))), mix(_784, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_784, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _784)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _844 = _843;
    }
    finalColor = vec4(max((pow(max(((mix(_798 * vec3(0.077399380505084991455078125), pow(max((_798 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _798)) * _780) + _844) * (1.0 - (0.449999988079071044921875 * _360)), vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
