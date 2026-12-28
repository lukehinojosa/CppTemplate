// Made from grass.frag.hlsl by tools/build_shaders.py; edit that file instead. a6caa6bb830abd85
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
    vec3 _161 = _156 * ((_156 * ((_156 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _162 = normalize(pass_TEXCOORD3);
    vec3 _163 = _162 * _162;
    float _169 = _163.x;
    float _176 = _163.y;
    float _184 = _163.z;
    vec3 _192 = -_162;
    vec3 _216 = _161 * (((((ambientCube[int(_162.x < 0.0)] * _169) + (ambientCube[(_162.y < 0.0) ? 3 : 2] * _176)) + (ambientCube[(_162.z < 0.0) ? 5 : 4] * _184)).xyz * (1.0 + surfaceMoreSky)) + ((((ambientCube[int(_192.x < 0.0)] * _169) + (ambientCube[(_192.y < 0.0) ? 3 : 2] * _176)) + (ambientCube[(_192.z < 0.0) ? 5 : 4] * _184)).xyz * surfaceGlow.w));
    vec3 _410;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _225 = normalize(sunDirection);
        float _352;
        do
        {
            vec3 _233 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            bool _242;
            if (shadowsEnabled != 0)
            {
                _242 = shadowCount == 0;
            }
            else
            {
                _242 = true;
            }
            bool _248;
            if (!_242)
            {
                _248 = _233.z > 1.0;
            }
            else
            {
                _248 = true;
            }
            if (_248)
            {
                _352 = 0.0;
                break;
            }
            float _254 = 1.0 - (32.0 * shadowTexel);
            vec2 _258 = _233.xy - vec2(0.5);
            vec2 _263 = abs((_258 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _267 = max(_263.x, _263.y) * 2.0;
            bool _274;
            if (_267 >= _254)
            {
                _274 = shadowCount > 1;
            }
            else
            {
                _274 = false;
            }
            int _275 = int(_274);
            bool _276 = false;
            bool _277 = true;
            float _293;
            if (!_274)
            {
                _293 = _267;
            }
            else
            {
                vec2 _288 = abs((_258 * shadowAreas[1].x) + shadowAreas[1].yz);
                _293 = max(_288.x, _288.y) * 2.0;
            }
            if (_293 >= _254)
            {
                _352 = 0.0;
                break;
            }
            float _299 = _225.y;
            float _319 = _233.z - ((shadowTexelDepth / shadowAreas[_275].x) * (2.0 + (2.5 * min(sqrt(max(1.0 - (_299 * _299), 0.0)) / max(_299, 0.001000000047497451305389404296875), 40.0))));
            int _325 = 0;
            int _326 = 0;
            float _337 = 1.0 - textureLod(shadowMap, vec3((vec2(float(_275 - 2 * (_275 / 2)), 0.0) + vec3(((_258 * shadowAreas[_275].x) + vec2(0.5)) + shadowAreas[_275].yz, _319).xy) * shadowSpace, _319), 0.0);
            int _338 = 2;
            int _339 = 1;
            float _351;
            if ((_274 ? 2 : 1) < shadowCount)
            {
                _351 = _337;
            }
            else
            {
                _351 = _337 * clamp((_254 - _293) * 8.3333339691162109375, 0.0, 1.0);
            }
            _352 = _351;
            break;
        } while(false);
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
        float _400 = dot(_162, _225);
        _410 = _216 + ((_161 * sunColor) * (((1.0 - _352) * _398) * (clamp(_400, 0.0, 1.0) + (surfaceGlow.w * clamp(-_400, 0.0, 1.0)))));
    }
    else
    {
        _410 = _216;
    }
    vec3 _412;
    _412 = _410;
    vec3 _413;
    int _415 = 0;
    for (;;)
    {
        bool _425;
        if (_415 < 32)
        {
            _425 = _415 < lightCount;
        }
        else
        {
            _425 = false;
        }
        if (_425)
        {
            vec3 _430 = lightPlace[_415].xyz - pass_TEXCOORD0;
            float _431 = dot(_430, _430);
            float _434 = lightPlace[_415].w * lightPlace[_415].w;
            if (_431 < _434)
            {
                int _446 = int(lightColor[_415].w) & 3;
                vec3 _459;
                if (_446 >= 2)
                {
                    _459 = _430 + (lightSide[_415].xyz * clamp((-dot(_430, lightSide[_415].xyz)) / max(dot(lightSide[_415].xyz, lightSide[_415].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _459 = _430;
                }
                float _460 = dot(_459, _459);
                vec3 _463 = _459 * inversesqrt(max(_460, 9.9999999747524270787835121154785e-07));
                float _464 = _431 / _434;
                float _467 = clamp(1.0 - (_464 * _464), 0.0, 1.0);
                float _473 = (_467 * _467) / max(_460, max(lightAim[_415].w * lightAim[_415].w, 0.00999999977648258209228515625));
                float _497;
                if (_446 == 1)
                {
                    float _485 = clamp((dot(-_463, lightAim[_415].xyz) - lightSide[_415].x) * lightSide[_415].y, 0.0, 1.0);
                    _497 = _473 * (_485 * _485);
                }
                else
                {
                    float _496;
                    if (_446 == 2)
                    {
                        _496 = _473 * clamp(-dot(_463, lightAim[_415].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _496 = _473;
                    }
                    _497 = _496;
                }
                float _501 = dot(_162, _463);
                _413 = _412 + ((_161 * min(lightColor[_415].xyz * _497, vec3(1000.0))) * (clamp(_501, 0.0, 1.0) + (surfaceGlow.w * clamp(-_501, 0.0, 1.0))));
            }
            else
            {
                _413 = _412;
            }
            _412 = _413;
            _415++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _512 = _412 * exposure;
    vec3 _550;
    if (isUnbounded != 0)
    {
        _550 = _512;
    }
    else
    {
        vec3 _549;
        do
        {
            float _525 = max(_512.x, max(_512.y, _512.z));
            if (_525 < 0.7599999904632568359375)
            {
                _549 = _512;
                break;
            }
            float _531 = 1.0 - (0.0576000027358531951904296875 / (_525 + (-0.519999980926513671875)));
            _549 = mix(mix(vec3(_531), (_512 * _531) / vec3(_525), vec3(1.0 / ((0.1500000059604644775390625 * (_525 - _531)) + 1.0))), mix(_512, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_512, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _512)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _550 = _549;
    }
    vec3 _625;
    do
    {
        if (fogThickness <= 0.0)
        {
            _625 = _550;
            break;
        }
        vec3 _560 = pass_TEXCOORD0 - viewPos;
        float _567 = sqrt(dot(_560, _560) * dot(sunDirection.xz, sunDirection.xz));
        float _576;
        if (_567 > 9.9999997473787516355514526367188e-05)
        {
            _576 = clamp(dot(_560.xz, sunDirection.xz) / _567, 0.0, 1.0);
        }
        else
        {
            _576 = 0.0;
        }
        float _602 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _605 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _606 = _605 - _602;
        float _620;
        if (abs(_606) > 0.001000000047497451305389404296875)
        {
            _620 = (exp(-_602) - exp(-_605)) / _606;
        }
        else
        {
            _620 = exp(-_602);
        }
        _625 = mix(mix(fogColor, fogSunColor, vec3(_576)) + (fogGlow * pow(clamp(dot(normalize(_560), sunDirection), 0.0, 1.0), 12.0)), _550, vec3(exp(((-fogThickness) * length(_560)) * _620)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_625, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
