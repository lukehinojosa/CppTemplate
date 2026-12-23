// Made from grass_mist.frag.hlsl by tools/build_shaders.py; edit that file instead. c60bbe7cb1164977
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
    vec3 _173 = normalize(pass_TEXCOORD3);
    vec3 _174 = _173 * _173;
    float _180 = _174.x;
    float _187 = _174.y;
    float _195 = _174.z;
    vec3 _203 = -_173;
    vec3 _226 = ((((ambientCube[int(_173.x < 0.0)] * _180) + (ambientCube[(_173.y < 0.0) ? 3 : 2] * _187)) + (ambientCube[(_173.z < 0.0) ? 5 : 4] * _195)).xyz * (1.0 + surfaceMoreSky)) + ((((ambientCube[int(_203.x < 0.0)] * _180) + (ambientCube[(_203.y < 0.0) ? 3 : 2] * _187)) + (ambientCube[(_203.z < 0.0) ? 5 : 4] * _195)).xyz * surfaceGlow.w);
    vec3 _419;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _235 = normalize(sunDirection);
        float _362;
        do
        {
            vec3 _243 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            bool _252;
            if (shadowsEnabled != 0)
            {
                _252 = shadowCount == 0;
            }
            else
            {
                _252 = true;
            }
            bool _258;
            if (!_252)
            {
                _258 = _243.z > 1.0;
            }
            else
            {
                _258 = true;
            }
            if (_258)
            {
                _362 = 0.0;
                break;
            }
            float _264 = 1.0 - (32.0 * shadowTexel);
            vec2 _268 = _243.xy - vec2(0.5);
            vec2 _273 = abs((_268 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _277 = max(_273.x, _273.y) * 2.0;
            bool _284;
            if (_277 >= _264)
            {
                _284 = shadowCount > 1;
            }
            else
            {
                _284 = false;
            }
            int _285 = int(_284);
            bool _286 = false;
            bool _287 = true;
            float _303;
            if (!_284)
            {
                _303 = _277;
            }
            else
            {
                vec2 _298 = abs((_268 * shadowAreas[1].x) + shadowAreas[1].yz);
                _303 = max(_298.x, _298.y) * 2.0;
            }
            if (_303 >= _264)
            {
                _362 = 0.0;
                break;
            }
            float _309 = _235.y;
            float _329 = _243.z - ((shadowTexelDepth / shadowAreas[_285].x) * (2.0 + (2.5 * min(sqrt(max(1.0 - (_309 * _309), 0.0)) / max(_309, 0.001000000047497451305389404296875), 40.0))));
            int _335 = 0;
            int _336 = 0;
            float _347 = 1.0 - textureLod(shadowMap, vec3((vec2(float(_285 - 2 * (_285 / 2)), 0.0) + vec3(((_268 * shadowAreas[_285].x) + vec2(0.5)) + shadowAreas[_285].yz, _329).xy) * shadowSpace, _329), 0.0);
            int _348 = 2;
            int _349 = 1;
            float _361;
            if ((_284 ? 2 : 1) < shadowCount)
            {
                _361 = _347;
            }
            else
            {
                _361 = _347 * clamp((_264 - _303) * 8.3333339691162109375, 0.0, 1.0);
            }
            _362 = _361;
            break;
        } while(false);
        float _364 = dot(_173, _235);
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
        _419 = _226 + (sunColor * (((1.0 - _362) * _409) * (clamp(_364, 0.0, 1.0) + (surfaceGlow.w * clamp(-_364, 0.0, 1.0)))));
    }
    else
    {
        _419 = _226;
    }
    vec3 _421;
    _421 = _419;
    vec3 _422;
    int _424 = 0;
    for (;;)
    {
        bool _434;
        if (_424 < 32)
        {
            _434 = _424 < lightCount;
        }
        else
        {
            _434 = false;
        }
        if (_434)
        {
            vec3 _439 = lightPlace[_424].xyz - pass_TEXCOORD0;
            float _440 = dot(_439, _439);
            float _443 = lightPlace[_424].w * lightPlace[_424].w;
            if (_440 < _443)
            {
                int _455 = int(lightColor[_424].w) & 3;
                vec3 _468;
                if (_455 >= 2)
                {
                    _468 = _439 + (lightSide[_424].xyz * clamp((-dot(_439, lightSide[_424].xyz)) / max(dot(lightSide[_424].xyz, lightSide[_424].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _468 = _439;
                }
                float _469 = dot(_468, _468);
                vec3 _472 = _468 * inversesqrt(max(_469, 9.9999999747524270787835121154785e-07));
                float _473 = _440 / _443;
                float _476 = clamp(1.0 - (_473 * _473), 0.0, 1.0);
                float _482 = (_476 * _476) / max(_469, max(lightAim[_424].w * lightAim[_424].w, 0.00999999977648258209228515625));
                float _506;
                if (_455 == 1)
                {
                    float _494 = clamp((dot(-_472, lightAim[_424].xyz) - lightSide[_424].x) * lightSide[_424].y, 0.0, 1.0);
                    _506 = _482 * (_494 * _494);
                }
                else
                {
                    float _505;
                    if (_455 == 2)
                    {
                        _505 = _482 * clamp(-dot(_472, lightAim[_424].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _505 = _482;
                    }
                    _506 = _505;
                }
                float _510 = dot(_173, _472);
                _422 = _421 + (min(lightColor[_424].xyz * _506, vec3(1000.0)) * (clamp(_510, 0.0, 1.0) + (surfaceGlow.w * clamp(-_510, 0.0, 1.0))));
            }
            else
            {
                _422 = _421;
            }
            _421 = _422;
            _424++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _521 = _421 * ((_167 * ((_167 * ((_167 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * exposure);
    vec3 _559;
    if (isUnbounded != 0)
    {
        _559 = _521;
    }
    else
    {
        vec3 _558;
        do
        {
            float _534 = max(_521.x, max(_521.y, _521.z));
            if (_534 < 0.7599999904632568359375)
            {
                _558 = _521;
                break;
            }
            float _540 = 1.0 - (0.0576000027358531951904296875 / (_534 + (-0.519999980926513671875)));
            _558 = mix(mix(vec3(_540), (_521 * _540) / vec3(_534), vec3(1.0 / ((0.1500000059604644775390625 * (_534 - _540)) + 1.0))), mix(_521, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_521, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _521)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _559 = _558;
    }
    bool _567;
    vec3 _584;
    do
    {
        _567 = mistAhead.w <= 0.0;
        if (_567)
        {
            _584 = viewPos;
            break;
        }
        vec3 _572 = pass_TEXCOORD0 - mistEye;
        _584 = mistEye + (_572 * min(1.0 / max(dot(_572, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _657;
    do
    {
        if (fogThickness <= 0.0)
        {
            _657 = _559;
            break;
        }
        vec3 _592 = pass_TEXCOORD0 - _584;
        float _599 = sqrt(dot(_592, _592) * dot(sunDirection.xz, sunDirection.xz));
        float _608;
        if (_599 > 9.9999997473787516355514526367188e-05)
        {
            _608 = clamp(dot(_592.xz, sunDirection.xz) / _599, 0.0, 1.0);
        }
        else
        {
            _608 = 0.0;
        }
        float _634 = max((_584.y - fogFloor) * fogThinning, -4.0);
        float _637 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _638 = _637 - _634;
        float _652;
        if (abs(_638) > 0.001000000047497451305389404296875)
        {
            _652 = (exp(-_634) - exp(-_637)) / _638;
        }
        else
        {
            _652 = exp(-_634);
        }
        _657 = mix(mix(fogColor, fogSunColor, vec3(_608)) + (fogGlow * pow(clamp(dot(normalize(_592), sunDirection), 0.0, 1.0), 12.0)), _559, vec3(exp(((-fogThickness) * length(_592)) * _652)));
        break;
    } while(false);
    vec3 _790;
    do
    {
        if (_567)
        {
            _790 = _657;
            break;
        }
        vec3 _664 = pass_TEXCOORD0 - mistEye;
        float _667 = dot(_664, mistAhead.xyz);
        vec2 _681 = vec2(0.5) + ((vec2(dot(_664, mistAcross.xyz), dot(_664, mistUpward.xyz)) * 0.5) / vec2(max(_667, 9.9999997473787516355514526367188e-05)));
        float _689 = sqrt(clamp(_667 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _692 = floor(_689 + (-0.5));
        float _693 = (_689 - 1.0) - _692;
        float _694 = _692 - 1.0;
        vec4 _719;
        do
        {
            if (_694 < 0.0)
            {
                _719 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _709 = mistTile.xy * 0.5;
            _719 = textureLod(mistMap, (vec2(_694 - mistTile.z * trunc(_694 / mistTile.z), floor(_694 / mistTile.z)) + clamp(_681, _709, vec2(1.0) - _709)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _720 = 0.5 - _693;
        float _726 = min(_692 + 1.0, mistUpward.w - 1.0);
        vec4 _751;
        do
        {
            if (_726 < 0.0)
            {
                _751 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _741 = mistTile.xy * 0.5;
            _751 = textureLod(mistMap, (vec2(_726 - mistTile.z * trunc(_726 / mistTile.z), floor(_726 / mistTile.z)) + clamp(_681, _741, vec2(1.0) - _741)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _752 = 0.5 + _693;
        vec4 _780;
        do
        {
            if (_692 < 0.0)
            {
                _780 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _770 = mistTile.xy * 0.5;
            _780 = textureLod(mistMap, (vec2(_692 - mistTile.z * trunc(_692 / mistTile.z), floor(_692 / mistTile.z)) + clamp(_681, _770, vec2(1.0) - _770)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _785 = ((_719 * ((0.5 * _720) * _720)) + (_780 * (0.75 - (_693 * _693)))) + (_751 * ((0.5 * _752) * _752));
        _790 = (_657 * _785.w) + _785.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_790, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
