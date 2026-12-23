// Made from grass.frag.hlsl by tools/build_shaders.py; edit that file instead. 1b65a05be8b78144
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

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _153;
    if (surfaceGlow.w <= 0.0)
    {
        _153 = mix(vec3(1.0), colDiffuse.xyz * texture(texture0, pass_TEXCOORD1).xyz, vec3(pass_TEXCOORD2.w));
    }
    else
    {
        _153 = colDiffuse.xyz;
    }
    vec3 _156 = _153 * clamp(pass_TEXCOORD2.xyz, vec3(0.0), vec3(1.0));
    vec3 _162 = normalize(pass_TEXCOORD3);
    vec3 _163 = _162 * _162;
    float _169 = _163.x;
    float _176 = _163.y;
    float _184 = _163.z;
    vec3 _192 = -_162;
    vec3 _215 = ((((ambientCube[int(_162.x < 0.0)] * _169) + (ambientCube[(_162.y < 0.0) ? 3 : 2] * _176)) + (ambientCube[(_162.z < 0.0) ? 5 : 4] * _184)).xyz * (1.0 + surfaceMoreSky)) + ((((ambientCube[int(_192.x < 0.0)] * _169) + (ambientCube[(_192.y < 0.0) ? 3 : 2] * _176)) + (ambientCube[(_192.z < 0.0) ? 5 : 4] * _184)).xyz * surfaceGlow.w);
    vec3 _408;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _224 = normalize(sunDirection);
        float _351;
        do
        {
            vec3 _232 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            bool _241;
            if (shadowsEnabled != 0)
            {
                _241 = shadowCount == 0;
            }
            else
            {
                _241 = true;
            }
            bool _247;
            if (!_241)
            {
                _247 = _232.z > 1.0;
            }
            else
            {
                _247 = true;
            }
            if (_247)
            {
                _351 = 0.0;
                break;
            }
            float _253 = 1.0 - (32.0 * shadowTexel);
            vec2 _257 = _232.xy - vec2(0.5);
            vec2 _262 = abs((_257 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _266 = max(_262.x, _262.y) * 2.0;
            bool _273;
            if (_266 >= _253)
            {
                _273 = shadowCount > 1;
            }
            else
            {
                _273 = false;
            }
            int _274 = int(_273);
            bool _275 = false;
            bool _276 = true;
            float _292;
            if (!_273)
            {
                _292 = _266;
            }
            else
            {
                vec2 _287 = abs((_257 * shadowAreas[1].x) + shadowAreas[1].yz);
                _292 = max(_287.x, _287.y) * 2.0;
            }
            if (_292 >= _253)
            {
                _351 = 0.0;
                break;
            }
            float _298 = _224.y;
            float _318 = _232.z - ((shadowTexelDepth / shadowAreas[_274].x) * (2.0 + (2.5 * min(sqrt(max(1.0 - (_298 * _298), 0.0)) / max(_298, 0.001000000047497451305389404296875), 40.0))));
            int _324 = 0;
            int _325 = 0;
            float _336 = 1.0 - textureLod(shadowMap, vec3((vec2(float(_274 - 2 * (_274 / 2)), 0.0) + vec3(((_257 * shadowAreas[_274].x) + vec2(0.5)) + shadowAreas[_274].yz, _318).xy) * shadowSpace, _318), 0.0);
            int _337 = 2;
            int _338 = 1;
            float _350;
            if ((_273 ? 2 : 1) < shadowCount)
            {
                _350 = _336;
            }
            else
            {
                _350 = _336 * clamp((_253 - _292) * 8.3333339691162109375, 0.0, 1.0);
            }
            _351 = _350;
            break;
        } while(false);
        float _353 = dot(_162, _224);
        float _398;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _398 = 1.0;
                break;
            }
            vec2 _375 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _377 = abs(_375 - vec2(0.5));
            _398 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _375, 0.0).x, clamp((0.5 - max(_377.x, _377.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _408 = _215 + (sunColor * (((1.0 - _351) * _398) * (clamp(_353, 0.0, 1.0) + (surfaceGlow.w * clamp(-_353, 0.0, 1.0)))));
    }
    else
    {
        _408 = _215;
    }
    vec3 _410;
    _410 = _408;
    vec3 _411;
    int _413 = 0;
    for (;;)
    {
        bool _423;
        if (_413 < 32)
        {
            _423 = _413 < lightCount;
        }
        else
        {
            _423 = false;
        }
        if (_423)
        {
            vec3 _428 = lightPlace[_413].xyz - pass_TEXCOORD0;
            float _429 = dot(_428, _428);
            float _432 = lightPlace[_413].w * lightPlace[_413].w;
            if (_429 < _432)
            {
                int _444 = int(lightColor[_413].w) & 3;
                vec3 _457;
                if (_444 >= 2)
                {
                    _457 = _428 + (lightSide[_413].xyz * clamp((-dot(_428, lightSide[_413].xyz)) / max(dot(lightSide[_413].xyz, lightSide[_413].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _457 = _428;
                }
                float _458 = dot(_457, _457);
                vec3 _461 = _457 * inversesqrt(max(_458, 9.9999999747524270787835121154785e-07));
                float _462 = _429 / _432;
                float _465 = clamp(1.0 - (_462 * _462), 0.0, 1.0);
                float _471 = (_465 * _465) / max(_458, max(lightAim[_413].w * lightAim[_413].w, 0.00999999977648258209228515625));
                float _495;
                if (_444 == 1)
                {
                    float _483 = clamp((dot(-_461, lightAim[_413].xyz) - lightSide[_413].x) * lightSide[_413].y, 0.0, 1.0);
                    _495 = _471 * (_483 * _483);
                }
                else
                {
                    float _494;
                    if (_444 == 2)
                    {
                        _494 = _471 * clamp(-dot(_461, lightAim[_413].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _494 = _471;
                    }
                    _495 = _494;
                }
                float _499 = dot(_162, _461);
                _411 = _410 + (min(lightColor[_413].xyz * _495, vec3(1000.0)) * (clamp(_499, 0.0, 1.0) + (surfaceGlow.w * clamp(-_499, 0.0, 1.0))));
            }
            else
            {
                _411 = _410;
            }
            _410 = _411;
            _413++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _510 = _410 * ((_156 * ((_156 * ((_156 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * exposure);
    vec3 _548;
    if (isUnbounded != 0)
    {
        _548 = _510;
    }
    else
    {
        vec3 _547;
        do
        {
            float _523 = max(_510.x, max(_510.y, _510.z));
            if (_523 < 0.7599999904632568359375)
            {
                _547 = _510;
                break;
            }
            float _529 = 1.0 - (0.0576000027358531951904296875 / (_523 + (-0.519999980926513671875)));
            _547 = mix(mix(vec3(_529), (_510 * _529) / vec3(_523), vec3(1.0 / ((0.1500000059604644775390625 * (_523 - _529)) + 1.0))), mix(_510, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_510, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _510)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _548 = _547;
    }
    vec3 _623;
    do
    {
        if (fogThickness <= 0.0)
        {
            _623 = _548;
            break;
        }
        vec3 _558 = pass_TEXCOORD0 - viewPos;
        float _565 = sqrt(dot(_558, _558) * dot(sunDirection.xz, sunDirection.xz));
        float _574;
        if (_565 > 9.9999997473787516355514526367188e-05)
        {
            _574 = clamp(dot(_558.xz, sunDirection.xz) / _565, 0.0, 1.0);
        }
        else
        {
            _574 = 0.0;
        }
        float _600 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _603 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _604 = _603 - _600;
        float _618;
        if (abs(_604) > 0.001000000047497451305389404296875)
        {
            _618 = (exp(-_600) - exp(-_603)) / _604;
        }
        else
        {
            _618 = exp(-_600);
        }
        _623 = mix(mix(fogColor, fogSunColor, vec3(_574)) + (fogGlow * pow(clamp(dot(normalize(_558), sunDirection), 0.0, 1.0), 12.0)), _548, vec3(exp(((-fogThickness) * length(_558)) * _618)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_623, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
