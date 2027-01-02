// Made from grass.frag.hlsl by tools/build_shaders.py; edit that file instead. 327bb195d9803d04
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

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _154;
    if (surfaceGlow.w <= 0.0)
    {
        _154 = mix(vec3(1.0), colDiffuse.xyz * texture(texture0, pass_TEXCOORD1).xyz, vec3(pass_TEXCOORD2.w));
    }
    else
    {
        _154 = colDiffuse.xyz;
    }
    vec3 _157 = _154 * clamp(pass_TEXCOORD2.xyz, vec3(0.0), vec3(1.0));
    vec3 _162 = _157 * ((_157 * ((_157 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _163 = normalize(pass_TEXCOORD3);
    vec3 _164 = _163 * _163;
    float _170 = _164.x;
    float _177 = _164.y;
    float _185 = _164.z;
    vec3 _193 = -_163;
    vec3 _217 = _162 * (((((ambientCube[int(_163.x < 0.0)] * _170) + (ambientCube[(_163.y < 0.0) ? 3 : 2] * _177)) + (ambientCube[(_163.z < 0.0) ? 5 : 4] * _185)).xyz * (1.0 + surfaceMoreSky)) + ((((ambientCube[int(_193.x < 0.0)] * _170) + (ambientCube[(_193.y < 0.0) ? 3 : 2] * _177)) + (ambientCube[(_193.z < 0.0) ? 5 : 4] * _185)).xyz * surfaceGlow.w));
    vec3 _411;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _226 = normalize(sunDirection);
        float _353;
        do
        {
            vec3 _234 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            bool _243;
            if (shadowsEnabled != 0)
            {
                _243 = shadowCount == 0;
            }
            else
            {
                _243 = true;
            }
            bool _249;
            if (!_243)
            {
                _249 = _234.z > 1.0;
            }
            else
            {
                _249 = true;
            }
            if (_249)
            {
                _353 = 0.0;
                break;
            }
            float _255 = 1.0 - (32.0 * shadowTexel);
            vec2 _259 = _234.xy - vec2(0.5);
            vec2 _264 = abs((_259 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _268 = max(_264.x, _264.y) * 2.0;
            bool _275;
            if (_268 >= _255)
            {
                _275 = shadowCount > 1;
            }
            else
            {
                _275 = false;
            }
            int _276 = int(_275);
            bool _277 = false;
            bool _278 = true;
            float _294;
            if (!_275)
            {
                _294 = _268;
            }
            else
            {
                vec2 _289 = abs((_259 * shadowAreas[1].x) + shadowAreas[1].yz);
                _294 = max(_289.x, _289.y) * 2.0;
            }
            if (_294 >= _255)
            {
                _353 = 0.0;
                break;
            }
            float _300 = _226.y;
            float _320 = _234.z - ((shadowTexelDepth / shadowAreas[_276].x) * (2.0 + (2.5 * min(sqrt(max(1.0 - (_300 * _300), 0.0)) / max(_300, 0.001000000047497451305389404296875), 40.0))));
            int _326 = 0;
            int _327 = 0;
            float _338 = 1.0 - textureLod(shadowMap, vec3((vec2(float(_276 - 2 * (_276 / 2)), 0.0) + vec3(((_259 * shadowAreas[_276].x) + vec2(0.5)) + shadowAreas[_276].yz, _320).xy) * shadowSpace, _320), 0.0);
            int _339 = 2;
            int _340 = 1;
            float _352;
            if ((_275 ? 2 : 1) < shadowCount)
            {
                _352 = _338;
            }
            else
            {
                _352 = _338 * clamp((_255 - _294) * 8.3333339691162109375, 0.0, 1.0);
            }
            _353 = _352;
            break;
        } while(false);
        float _399;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _399 = 1.0;
                break;
            }
            vec2 _376 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _378 = abs(_376 - vec2(0.5));
            _399 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _376, 0.0).x, clamp((0.5 - max(_378.x, _378.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _401 = dot(_163, _226);
        _411 = _217 + ((_162 * sunColor) * (((1.0 - _353) * _399) * (clamp(_401, 0.0, 1.0) + (surfaceGlow.w * clamp(-_401, 0.0, 1.0)))));
    }
    else
    {
        _411 = _217;
    }
    vec3 _413;
    _413 = _411;
    vec3 _414;
    int _416 = 0;
    for (;;)
    {
        bool _426;
        if (_416 < 32)
        {
            _426 = _416 < lightCount;
        }
        else
        {
            _426 = false;
        }
        if (_426)
        {
            vec3 _431 = lightPlace[_416].xyz - pass_TEXCOORD0;
            float _432 = dot(_431, _431);
            float _435 = lightPlace[_416].w * lightPlace[_416].w;
            if (_432 < _435)
            {
                int _447 = int(lightColor[_416].w) & 3;
                vec3 _460;
                if (_447 >= 2)
                {
                    _460 = _431 + (lightSide[_416].xyz * clamp((-dot(_431, lightSide[_416].xyz)) / max(dot(lightSide[_416].xyz, lightSide[_416].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _460 = _431;
                }
                float _461 = dot(_460, _460);
                vec3 _464 = _460 * inversesqrt(max(_461, 9.9999999747524270787835121154785e-07));
                float _465 = _432 / _435;
                float _468 = clamp(1.0 - (_465 * _465), 0.0, 1.0);
                float _474 = (_468 * _468) / max(_461, max(lightAim[_416].w * lightAim[_416].w, 0.00999999977648258209228515625));
                float _498;
                if (_447 == 1)
                {
                    float _486 = clamp((dot(-_464, lightAim[_416].xyz) - lightSide[_416].x) * lightSide[_416].y, 0.0, 1.0);
                    _498 = _474 * (_486 * _486);
                }
                else
                {
                    float _497;
                    if (_447 == 2)
                    {
                        _497 = _474 * clamp(-dot(_464, lightAim[_416].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _497 = _474;
                    }
                    _498 = _497;
                }
                float _502 = dot(_163, _464);
                _414 = _413 + ((_162 * min(lightColor[_416].xyz * _498, vec3(1000.0))) * (clamp(_502, 0.0, 1.0) + (surfaceGlow.w * clamp(-_502, 0.0, 1.0))));
            }
            else
            {
                _414 = _413;
            }
            _413 = _414;
            _416++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _513 = _413 * exposure;
    vec3 _551;
    if (isUnbounded != 0)
    {
        _551 = _513;
    }
    else
    {
        vec3 _550;
        do
        {
            float _526 = max(_513.x, max(_513.y, _513.z));
            if (_526 < 0.7599999904632568359375)
            {
                _550 = _513;
                break;
            }
            float _532 = 1.0 - (0.0576000027358531951904296875 / (_526 + (-0.519999980926513671875)));
            _550 = mix(mix(vec3(_532), (_513 * _532) / vec3(_526), vec3(1.0 / ((0.1500000059604644775390625 * (_526 - _532)) + 1.0))), mix(_513, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_513, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _513)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _551 = _550;
    }
    vec3 _626;
    do
    {
        if (fogThickness <= 0.0)
        {
            _626 = _551;
            break;
        }
        vec3 _561 = pass_TEXCOORD0 - viewPos;
        float _568 = sqrt(dot(_561, _561) * dot(sunDirection.xz, sunDirection.xz));
        float _577;
        if (_568 > 9.9999997473787516355514526367188e-05)
        {
            _577 = clamp(dot(_561.xz, sunDirection.xz) / _568, 0.0, 1.0);
        }
        else
        {
            _577 = 0.0;
        }
        float _603 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _606 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _607 = _606 - _603;
        float _621;
        if (abs(_607) > 0.001000000047497451305389404296875)
        {
            _621 = (exp(-_603) - exp(-_606)) / _607;
        }
        else
        {
            _621 = exp(-_603);
        }
        _626 = mix(mix(fogColor, fogSunColor, vec3(_577)) + (fogGlow * pow(clamp(dot(normalize(_561), sunDirection), 0.0, 1.0), 12.0)), _551, vec3(exp(((-fogThickness) * length(_561)) * _621)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_626, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
