// Made from grass_mist.frag.hlsl by tools/build_shaders.py; edit that file instead. d3687d0fe2ef95ad
uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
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

uniform sampler2D texture0;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2D mistMap;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _164;
    if (surfaceGlow.w <= 0.0)
    {
        _164 = mix(vec3(1.0), colDiffuse.xyz * texture(texture0, pass_TEXCOORD1).xyz, vec3(pass_TEXCOORD2.w));
    }
    else
    {
        _164 = colDiffuse.xyz;
    }
    vec3 _167 = _164 * clamp(pass_TEXCOORD2.xyz, vec3(0.0), vec3(1.0));
    vec3 _172 = _167 * ((_167 * ((_167 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _173 = normalize(pass_TEXCOORD3);
    vec3 _174 = _173 * _173;
    float _180 = _174.x;
    float _187 = _174.y;
    float _195 = _174.z;
    vec3 _203 = -_173;
    vec3 _227 = _172 * (((((ambientCube[int(_173.x < 0.0)] * _180) + (ambientCube[(_173.y < 0.0) ? 3 : 2] * _187)) + (ambientCube[(_173.z < 0.0) ? 5 : 4] * _195)).xyz * (1.0 + surfaceMoreSky)) + ((((ambientCube[int(_203.x < 0.0)] * _180) + (ambientCube[(_203.y < 0.0) ? 3 : 2] * _187)) + (ambientCube[(_203.z < 0.0) ? 5 : 4] * _195)).xyz * surfaceGlow.w));
    vec3 _421;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _236 = normalize(sunDirection);
        float _363;
        do
        {
            vec3 _244 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            bool _253;
            if (shadowsEnabled != 0)
            {
                _253 = shadowCount == 0;
            }
            else
            {
                _253 = true;
            }
            bool _259;
            if (!_253)
            {
                _259 = _244.z > 1.0;
            }
            else
            {
                _259 = true;
            }
            if (_259)
            {
                _363 = 0.0;
                break;
            }
            float _265 = 1.0 - (32.0 * shadowTexel);
            vec2 _269 = _244.xy - vec2(0.5);
            vec2 _274 = abs((_269 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _278 = max(_274.x, _274.y) * 2.0;
            bool _285;
            if (_278 >= _265)
            {
                _285 = shadowCount > 1;
            }
            else
            {
                _285 = false;
            }
            int _286 = int(_285);
            bool _287 = false;
            bool _288 = true;
            float _304;
            if (!_285)
            {
                _304 = _278;
            }
            else
            {
                vec2 _299 = abs((_269 * shadowAreas[1].x) + shadowAreas[1].yz);
                _304 = max(_299.x, _299.y) * 2.0;
            }
            if (_304 >= _265)
            {
                _363 = 0.0;
                break;
            }
            float _310 = _236.y;
            float _330 = _244.z - ((shadowTexelDepth / shadowAreas[_286].x) * (2.0 + (2.5 * min(sqrt(max(1.0 - (_310 * _310), 0.0)) / max(_310, 0.001000000047497451305389404296875), 40.0))));
            int _336 = 0;
            int _337 = 0;
            float _348 = 1.0 - textureLod(shadowMap, vec3((vec2(float(_286 - 2 * (_286 / 2)), 0.0) + vec3(((_269 * shadowAreas[_286].x) + vec2(0.5)) + shadowAreas[_286].yz, _330).xy) * shadowSpace, _330), 0.0);
            int _349 = 2;
            int _350 = 1;
            float _362;
            if ((_285 ? 2 : 1) < shadowCount)
            {
                _362 = _348;
            }
            else
            {
                _362 = _348 * clamp((_265 - _304) * 8.3333339691162109375, 0.0, 1.0);
            }
            _363 = _362;
            break;
        } while(false);
        float _409;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _409 = 1.0;
                break;
            }
            vec2 _386 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _388 = abs(_386 - vec2(0.5));
            _409 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _386, 0.0).x, clamp((0.5 - max(_388.x, _388.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _411 = dot(_173, _236);
        _421 = _227 + ((_172 * sunColor) * (((1.0 - _363) * _409) * (clamp(_411, 0.0, 1.0) + (surfaceGlow.w * clamp(-_411, 0.0, 1.0)))));
    }
    else
    {
        _421 = _227;
    }
    vec3 _423;
    _423 = _421;
    vec3 _424;
    int _426 = 0;
    for (;;)
    {
        bool _436;
        if (_426 < 32)
        {
            _436 = _426 < lightCount;
        }
        else
        {
            _436 = false;
        }
        if (_436)
        {
            vec3 _441 = lightPlace[_426].xyz - pass_TEXCOORD0;
            float _442 = dot(_441, _441);
            float _445 = lightPlace[_426].w * lightPlace[_426].w;
            if (_442 < _445)
            {
                int _457 = int(lightColor[_426].w) & 3;
                vec3 _470;
                if (_457 >= 2)
                {
                    _470 = _441 + (lightSide[_426].xyz * clamp((-dot(_441, lightSide[_426].xyz)) / max(dot(lightSide[_426].xyz, lightSide[_426].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _470 = _441;
                }
                float _471 = dot(_470, _470);
                vec3 _474 = _470 * inversesqrt(max(_471, 9.9999999747524270787835121154785e-07));
                float _475 = _442 / _445;
                float _478 = clamp(1.0 - (_475 * _475), 0.0, 1.0);
                float _484 = (_478 * _478) / max(_471, max(lightAim[_426].w * lightAim[_426].w, 0.00999999977648258209228515625));
                float _508;
                if (_457 == 1)
                {
                    float _496 = clamp((dot(-_474, lightAim[_426].xyz) - lightSide[_426].x) * lightSide[_426].y, 0.0, 1.0);
                    _508 = _484 * (_496 * _496);
                }
                else
                {
                    float _507;
                    if (_457 == 2)
                    {
                        _507 = _484 * clamp(-dot(_474, lightAim[_426].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _507 = _484;
                    }
                    _508 = _507;
                }
                float _512 = dot(_173, _474);
                _424 = _423 + ((_172 * min(lightColor[_426].xyz * _508, vec3(1000.0))) * (clamp(_512, 0.0, 1.0) + (surfaceGlow.w * clamp(-_512, 0.0, 1.0))));
            }
            else
            {
                _424 = _423;
            }
            _423 = _424;
            _426++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _523 = _423 * exposure;
    vec3 _561;
    if (isUnbounded != 0)
    {
        _561 = _523;
    }
    else
    {
        vec3 _560;
        do
        {
            float _536 = max(_523.x, max(_523.y, _523.z));
            if (_536 < 0.7599999904632568359375)
            {
                _560 = _523;
                break;
            }
            float _542 = 1.0 - (0.0576000027358531951904296875 / (_536 + (-0.519999980926513671875)));
            _560 = mix(mix(vec3(_542), (_523 * _542) / vec3(_536), vec3(1.0 / ((0.1500000059604644775390625 * (_536 - _542)) + 1.0))), mix(_523, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_523, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _523)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _561 = _560;
    }
    bool _569;
    vec3 _586;
    do
    {
        _569 = mistAhead.w <= 0.0;
        if (_569)
        {
            _586 = viewPos;
            break;
        }
        vec3 _574 = pass_TEXCOORD0 - mistEye;
        _586 = mistEye + (_574 * min(1.0 / max(dot(_574, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _659;
    do
    {
        if (fogThickness <= 0.0)
        {
            _659 = _561;
            break;
        }
        vec3 _594 = pass_TEXCOORD0 - _586;
        float _601 = sqrt(dot(_594, _594) * dot(sunDirection.xz, sunDirection.xz));
        float _610;
        if (_601 > 9.9999997473787516355514526367188e-05)
        {
            _610 = clamp(dot(_594.xz, sunDirection.xz) / _601, 0.0, 1.0);
        }
        else
        {
            _610 = 0.0;
        }
        float _636 = max((_586.y - fogFloor) * fogThinning, -4.0);
        float _639 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _640 = _639 - _636;
        float _654;
        if (abs(_640) > 0.001000000047497451305389404296875)
        {
            _654 = (exp(-_636) - exp(-_639)) / _640;
        }
        else
        {
            _654 = exp(-_636);
        }
        _659 = mix(mix(fogColor, fogSunColor, vec3(_610)) + (fogGlow * pow(clamp(dot(normalize(_594), sunDirection), 0.0, 1.0), 12.0)), _561, vec3(exp(((-fogThickness) * length(_594)) * _654)));
        break;
    } while(false);
    vec3 _792;
    do
    {
        if (_569)
        {
            _792 = _659;
            break;
        }
        vec3 _666 = pass_TEXCOORD0 - mistEye;
        float _669 = dot(_666, mistAhead.xyz);
        vec2 _683 = vec2(0.5) + ((vec2(dot(_666, mistAcross.xyz), dot(_666, mistUpward.xyz)) * 0.5) / vec2(max(_669, 9.9999997473787516355514526367188e-05)));
        float _691 = sqrt(clamp(_669 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _694 = floor(_691 + (-0.5));
        float _695 = (_691 - 1.0) - _694;
        float _696 = _694 - 1.0;
        vec4 _721;
        do
        {
            if (_696 < 0.0)
            {
                _721 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _711 = mistTile.xy * 0.5;
            _721 = textureLod(mistMap, (vec2(_696 - mistTile.z * trunc(_696 / mistTile.z), floor(_696 / mistTile.z)) + clamp(_683, _711, vec2(1.0) - _711)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _722 = 0.5 - _695;
        float _728 = min(_694 + 1.0, mistUpward.w - 1.0);
        vec4 _753;
        do
        {
            if (_728 < 0.0)
            {
                _753 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _743 = mistTile.xy * 0.5;
            _753 = textureLod(mistMap, (vec2(_728 - mistTile.z * trunc(_728 / mistTile.z), floor(_728 / mistTile.z)) + clamp(_683, _743, vec2(1.0) - _743)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _754 = 0.5 + _695;
        vec4 _782;
        do
        {
            if (_694 < 0.0)
            {
                _782 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _772 = mistTile.xy * 0.5;
            _782 = textureLod(mistMap, (vec2(_694 - mistTile.z * trunc(_694 / mistTile.z), floor(_694 / mistTile.z)) + clamp(_683, _772, vec2(1.0) - _772)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _787 = ((_721 * ((0.5 * _722) * _722)) + (_782 * (0.75 - (_695 * _695)))) + (_753 * ((0.5 * _754) * _754));
        _792 = (_659 * _787.w) + _787.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_792, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
