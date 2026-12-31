// Made from grass_mist.frag.hlsl by tools/build_shaders.py; edit that file instead. e49dc2168bd90a3a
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
    vec3 _165;
    if (surfaceGlow.w <= 0.0)
    {
        _165 = mix(vec3(1.0), colDiffuse.xyz * texture(texture0, pass_TEXCOORD1).xyz, vec3(pass_TEXCOORD2.w));
    }
    else
    {
        _165 = colDiffuse.xyz;
    }
    vec3 _168 = _165 * clamp(pass_TEXCOORD2.xyz, vec3(0.0), vec3(1.0));
    vec3 _173 = _168 * ((_168 * ((_168 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _174 = normalize(pass_TEXCOORD3);
    vec3 _175 = _174 * _174;
    float _181 = _175.x;
    float _188 = _175.y;
    float _196 = _175.z;
    vec3 _204 = -_174;
    vec3 _228 = _173 * (((((ambientCube[int(_174.x < 0.0)] * _181) + (ambientCube[(_174.y < 0.0) ? 3 : 2] * _188)) + (ambientCube[(_174.z < 0.0) ? 5 : 4] * _196)).xyz * (1.0 + surfaceMoreSky)) + ((((ambientCube[int(_204.x < 0.0)] * _181) + (ambientCube[(_204.y < 0.0) ? 3 : 2] * _188)) + (ambientCube[(_204.z < 0.0) ? 5 : 4] * _196)).xyz * surfaceGlow.w));
    vec3 _422;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _237 = normalize(sunDirection);
        float _364;
        do
        {
            vec3 _245 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            bool _254;
            if (shadowsEnabled != 0)
            {
                _254 = shadowCount == 0;
            }
            else
            {
                _254 = true;
            }
            bool _260;
            if (!_254)
            {
                _260 = _245.z > 1.0;
            }
            else
            {
                _260 = true;
            }
            if (_260)
            {
                _364 = 0.0;
                break;
            }
            float _266 = 1.0 - (32.0 * shadowTexel);
            vec2 _270 = _245.xy - vec2(0.5);
            vec2 _275 = abs((_270 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _279 = max(_275.x, _275.y) * 2.0;
            bool _286;
            if (_279 >= _266)
            {
                _286 = shadowCount > 1;
            }
            else
            {
                _286 = false;
            }
            int _287 = int(_286);
            bool _288 = false;
            bool _289 = true;
            float _305;
            if (!_286)
            {
                _305 = _279;
            }
            else
            {
                vec2 _300 = abs((_270 * shadowAreas[1].x) + shadowAreas[1].yz);
                _305 = max(_300.x, _300.y) * 2.0;
            }
            if (_305 >= _266)
            {
                _364 = 0.0;
                break;
            }
            float _311 = _237.y;
            float _331 = _245.z - ((shadowTexelDepth / shadowAreas[_287].x) * (2.0 + (2.5 * min(sqrt(max(1.0 - (_311 * _311), 0.0)) / max(_311, 0.001000000047497451305389404296875), 40.0))));
            int _337 = 0;
            int _338 = 0;
            float _349 = 1.0 - textureLod(shadowMap, vec3((vec2(float(_287 - 2 * (_287 / 2)), 0.0) + vec3(((_270 * shadowAreas[_287].x) + vec2(0.5)) + shadowAreas[_287].yz, _331).xy) * shadowSpace, _331), 0.0);
            int _350 = 2;
            int _351 = 1;
            float _363;
            if ((_286 ? 2 : 1) < shadowCount)
            {
                _363 = _349;
            }
            else
            {
                _363 = _349 * clamp((_266 - _305) * 8.3333339691162109375, 0.0, 1.0);
            }
            _364 = _363;
            break;
        } while(false);
        float _410;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _410 = 1.0;
                break;
            }
            vec2 _387 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _389 = abs(_387 - vec2(0.5));
            _410 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _387, 0.0).x, clamp((0.5 - max(_389.x, _389.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _412 = dot(_174, _237);
        _422 = _228 + ((_173 * sunColor) * (((1.0 - _364) * _410) * (clamp(_412, 0.0, 1.0) + (surfaceGlow.w * clamp(-_412, 0.0, 1.0)))));
    }
    else
    {
        _422 = _228;
    }
    vec3 _424;
    _424 = _422;
    vec3 _425;
    int _427 = 0;
    for (;;)
    {
        bool _437;
        if (_427 < 32)
        {
            _437 = _427 < lightCount;
        }
        else
        {
            _437 = false;
        }
        if (_437)
        {
            vec3 _442 = lightPlace[_427].xyz - pass_TEXCOORD0;
            float _443 = dot(_442, _442);
            float _446 = lightPlace[_427].w * lightPlace[_427].w;
            if (_443 < _446)
            {
                int _458 = int(lightColor[_427].w) & 3;
                vec3 _471;
                if (_458 >= 2)
                {
                    _471 = _442 + (lightSide[_427].xyz * clamp((-dot(_442, lightSide[_427].xyz)) / max(dot(lightSide[_427].xyz, lightSide[_427].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _471 = _442;
                }
                float _472 = dot(_471, _471);
                vec3 _475 = _471 * inversesqrt(max(_472, 9.9999999747524270787835121154785e-07));
                float _476 = _443 / _446;
                float _479 = clamp(1.0 - (_476 * _476), 0.0, 1.0);
                float _485 = (_479 * _479) / max(_472, max(lightAim[_427].w * lightAim[_427].w, 0.00999999977648258209228515625));
                float _509;
                if (_458 == 1)
                {
                    float _497 = clamp((dot(-_475, lightAim[_427].xyz) - lightSide[_427].x) * lightSide[_427].y, 0.0, 1.0);
                    _509 = _485 * (_497 * _497);
                }
                else
                {
                    float _508;
                    if (_458 == 2)
                    {
                        _508 = _485 * clamp(-dot(_475, lightAim[_427].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _508 = _485;
                    }
                    _509 = _508;
                }
                float _513 = dot(_174, _475);
                _425 = _424 + ((_173 * min(lightColor[_427].xyz * _509, vec3(1000.0))) * (clamp(_513, 0.0, 1.0) + (surfaceGlow.w * clamp(-_513, 0.0, 1.0))));
            }
            else
            {
                _425 = _424;
            }
            _424 = _425;
            _427++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _524 = _424 * exposure;
    vec3 _562;
    if (isUnbounded != 0)
    {
        _562 = _524;
    }
    else
    {
        vec3 _561;
        do
        {
            float _537 = max(_524.x, max(_524.y, _524.z));
            if (_537 < 0.7599999904632568359375)
            {
                _561 = _524;
                break;
            }
            float _543 = 1.0 - (0.0576000027358531951904296875 / (_537 + (-0.519999980926513671875)));
            _561 = mix(mix(vec3(_543), (_524 * _543) / vec3(_537), vec3(1.0 / ((0.1500000059604644775390625 * (_537 - _543)) + 1.0))), mix(_524, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_524, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _524)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _562 = _561;
    }
    bool _570;
    vec3 _587;
    do
    {
        _570 = mistAhead.w <= 0.0;
        if (_570)
        {
            _587 = viewPos;
            break;
        }
        vec3 _575 = pass_TEXCOORD0 - mistEye;
        _587 = mistEye + (_575 * min(1.0 / max(dot(_575, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _660;
    do
    {
        if (fogThickness <= 0.0)
        {
            _660 = _562;
            break;
        }
        vec3 _595 = pass_TEXCOORD0 - _587;
        float _602 = sqrt(dot(_595, _595) * dot(sunDirection.xz, sunDirection.xz));
        float _611;
        if (_602 > 9.9999997473787516355514526367188e-05)
        {
            _611 = clamp(dot(_595.xz, sunDirection.xz) / _602, 0.0, 1.0);
        }
        else
        {
            _611 = 0.0;
        }
        float _637 = max((_587.y - fogFloor) * fogThinning, -4.0);
        float _640 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _641 = _640 - _637;
        float _655;
        if (abs(_641) > 0.001000000047497451305389404296875)
        {
            _655 = (exp(-_637) - exp(-_640)) / _641;
        }
        else
        {
            _655 = exp(-_637);
        }
        _660 = mix(mix(fogColor, fogSunColor, vec3(_611)) + (fogGlow * pow(clamp(dot(normalize(_595), sunDirection), 0.0, 1.0), 12.0)), _562, vec3(exp(((-fogThickness) * length(_595)) * _655)));
        break;
    } while(false);
    vec3 _793;
    do
    {
        if (_570)
        {
            _793 = _660;
            break;
        }
        vec3 _667 = pass_TEXCOORD0 - mistEye;
        float _670 = dot(_667, mistAhead.xyz);
        vec2 _684 = vec2(0.5) + ((vec2(dot(_667, mistAcross.xyz), dot(_667, mistUpward.xyz)) * 0.5) / vec2(max(_670, 9.9999997473787516355514526367188e-05)));
        float _692 = sqrt(clamp(_670 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _695 = floor(_692 + (-0.5));
        float _696 = (_692 - 1.0) - _695;
        float _697 = _695 - 1.0;
        vec4 _722;
        do
        {
            if (_697 < 0.0)
            {
                _722 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _712 = mistTile.xy * 0.5;
            _722 = textureLod(mistMap, (vec2(_697 - mistTile.z * trunc(_697 / mistTile.z), floor(_697 / mistTile.z)) + clamp(_684, _712, vec2(1.0) - _712)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _723 = 0.5 - _696;
        float _729 = min(_695 + 1.0, mistUpward.w - 1.0);
        vec4 _754;
        do
        {
            if (_729 < 0.0)
            {
                _754 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _744 = mistTile.xy * 0.5;
            _754 = textureLod(mistMap, (vec2(_729 - mistTile.z * trunc(_729 / mistTile.z), floor(_729 / mistTile.z)) + clamp(_684, _744, vec2(1.0) - _744)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _755 = 0.5 + _696;
        vec4 _783;
        do
        {
            if (_695 < 0.0)
            {
                _783 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _773 = mistTile.xy * 0.5;
            _783 = textureLod(mistMap, (vec2(_695 - mistTile.z * trunc(_695 / mistTile.z), floor(_695 / mistTile.z)) + clamp(_684, _773, vec2(1.0) - _773)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _788 = ((_722 * ((0.5 * _723) * _723)) + (_783 * (0.75 - (_696 * _696)))) + (_754 * ((0.5 * _755) * _755));
        _793 = (_660 * _788.w) + _788.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_793, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
