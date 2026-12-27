// Made from mist_light.frag.hlsl by tools/build_shaders.py; edit that file instead. 4414d7f1492aa68c
uniform mat4 lightViewProj;
uniform vec3 viewPos;
uniform float exposure;
uniform int shadowsEnabled;
uniform float shadowTexel;
uniform vec2 shadowSpace;
uniform vec4 shadowAreas[4];
uniform int shadowCount;
uniform float lightShadowTexel;
uniform vec2 mistShift;
uniform vec4 lightShadowPlace[8];
uniform vec4 cloudShadePlace;
uniform vec4 cloudShadeLook;
uniform vec4 mistAcross;
uniform vec4 mistUpward;
uniform vec4 mistAhead;
uniform vec4 mistTile;
uniform vec3 mistEye;
uniform float mistSpare;
uniform vec3 mistCorner;
uniform float mistSeed;
uniform vec3 mistRight;
uniform float mistPatches;
uniform vec3 mistUp;
uniform float mistForwards;
uniform vec4 lastAcross;
uniform vec4 lastUpward;
uniform vec4 lastAhead;
uniform vec3 lastEye;
uniform float mistFiner;
uniform vec3 mistDrift;
uniform int mistBankCount;
uniform vec3 mistSmallDrift;
uniform float mistLamps;
uniform vec4 mistBankPlace[16];
uniform vec4 mistBankSize[16];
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

uniform sampler2D lastMap;
uniform sampler2D cloudNoise;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2DShadow lightShadowMap;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _171 = floor((pass_TEXCOORD0 * mistTile.zw) / mistTile.xy);
    vec2 _174 = floor((_171 * mistTile.xy) + vec2(9.9999997473787516355514526367188e-05));
    vec2 _176 = _171 - (_174 / mistTile.xy);
    float _183 = ((_174.y * mistTile.z) + _174.x) + 0.5;
    float _186 = _183 / mistUpward.w;
    vec2 _187 = _176 + vec2(0.5);
    vec2 _188 = _187 * mistTile.xy;
    vec4 _291;
    do
    {
        vec3 _213 = (mistEye + (((mistCorner + (mistRight * _188.x)) + (mistUp * _188.y)) * ((_186 * _186) / mistAcross.w))) - lastEye;
        float _217 = dot(_213, lastAhead.xyz);
        vec2 _231 = vec2(0.5) + ((vec2(dot(_213, lastAcross.xyz), dot(_213, lastUpward.xyz)) * 0.5) / vec2(max(_217, 9.9999997473787516355514526367188e-05)));
        bool _239;
        if (_217 > 0.0)
        {
            _239 = (_217 * lastAcross.w) > 1.0;
        }
        else
        {
            _239 = true;
        }
        bool _245;
        if (!_239)
        {
            _245 = any(lessThan(_231, vec2(0.0)));
        }
        else
        {
            _245 = true;
        }
        bool _251;
        if (!_245)
        {
            _251 = any(greaterThan(_231, vec2(1.0)));
        }
        else
        {
            _251 = true;
        }
        if (_251)
        {
            _291 = vec4(-1.0);
            break;
        }
        float _260 = mistUpward.w - 1.0;
        float _261 = clamp((sqrt(_217 * lastAcross.w) * mistUpward.w) - 0.5, 0.0, _260);
        float _262 = floor(_261);
        vec2 _269 = mistTile.xy * 0.5;
        vec2 _271 = clamp(_231, _269, vec2(1.0) - _269);
        float _277 = min(_262 + 1.0, _260);
        _291 = mix(textureLod(lastMap, (vec2(_262 - mistTile.z * trunc(_262 / mistTile.z), floor(_262 / mistTile.z)) + _271) / mistTile.zw, 0.0), textureLod(lastMap, (vec2(_277 - mistTile.z * trunc(_277 / mistTile.z), floor(_277 / mistTile.z)) + _271) / mistTile.zw, 0.0), vec4(_261 - _262));
        break;
    } while(false);
    float _299;
    if (_291.w < 0.0)
    {
        _299 = 0.0;
    }
    else
    {
        _299 = lastAhead.w;
    }
    float _308 = fract((52.98291778564453125 * fract(dot(_176, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) + mistSeed);
    vec3 _311 = vec3(mistShift, _308);
    float _314 = (mistShift.x * 2.0) - 1.0;
    float _324 = (mistShift.y * 2.0) - 1.0;
    vec2 _335 = (_187 + vec2((1.0 - sqrt(1.0 - abs(_314))) * float(int(sign(_314))), (1.0 - sqrt(1.0 - abs(_324))) * float(int(sign(_324))))) * mistTile.xy;
    float _337 = (_308 * 2.0) - 1.0;
    float _348 = max(_183 + ((1.0 - sqrt(1.0 - abs(_337))) * float(int(sign(_337)))), 0.0) / mistUpward.w;
    float _351 = max((_348 * _348) / mistAcross.w, 0.00999999977648258209228515625);
    vec3 _359 = mistEye + (((mistCorner + (mistRight * _335.x)) + (mistUp * _335.y)) * _351);
    vec3 _360 = _359 - mistEye;
    float _369 = (length(mistUp) * mistTile.y) * _351;
    float _370 = _359.x;
    float _372 = _359.z;
    float _378 = _359.y;
    vec3 _382 = vec3((_370 * 0.959999978542327880859375) + (_372 * 0.2800000011920928955078125), (_372 * 0.959999978542327880859375) - (_370 * 0.2800000011920928955078125), (_378 * 1.89999997615814208984375) + (_370 * 0.17000000178813934326171875));
    vec3 _389 = fract((_382 * mistFiner) + mistDrift);
    float _391 = _389.z * 64.0;
    float _393 = min(floor(_391), 63.0);
    vec4 _407 = textureLod(cloudNoise, (((vec2(_393 - 8.0 * trunc(_393 / 8.0), floor(_393 * 0.125)) * 66.0) + vec2(1.0)) + (_389.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
    vec3 _420 = fract((_382.yxz * (mistFiner * 3.099999904632568359375)) + mistSmallDrift);
    float _422 = _420.z * 64.0;
    float _424 = min(floor(_422), 63.0);
    vec4 _438 = textureLod(cloudNoise, (((vec2(_424 - 8.0 * trunc(_424 / 8.0), floor(_424 * 0.125)) * 66.0) + vec2(1.0)) + (_420.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
    float _452 = (mix(_407.xy, _407.zw, vec2(_391 - _393)).x * 0.680000007152557373046875) + (mix(0.5, mix(_438.xy, _438.zw, vec2(_422 - _424)).x, clamp(2.0 - ((_369 * mistFiner) * 37.1999969482421875), 0.0, 1.0)) * 0.319999992847442626953125);
    float _474;
    _474 = (fogThickness * exp(-max((_378 - fogFloor) * fogThinning, -4.0))) * mix(1.0, clamp((_452 - 0.3300000131130218505859375) * 3.0, 0.0, 1.0) * 2.0, mistPatches);
    float _475;
    int _477 = 0;
    for (;;)
    {
        bool _487;
        if (_477 < 16)
        {
            _487 = _477 < mistBankCount;
        }
        else
        {
            _487 = false;
        }
        if (_487)
        {
            vec3 _496 = (_359 - mistBankPlace[_477].xyz) * mistBankSize[_477].xyz;
            float _497 = dot(_496, _496);
            if (_497 < 2.0)
            {
                _475 = _474 + (mistBankPlace[_477].w * clamp(((1.0 - sqrt(_497)) + (((_452 - 0.5) * 1.60000002384185791015625) * mistPatches)) * 2.2000000476837158203125, 0.0, 1.0));
            }
            else
            {
                _475 = _474;
            }
            _474 = _475;
            _477++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _516 = lightViewProj * vec4(_370, _378, _372, 1.0);
    vec3 _522 = ((_516.xyz / vec3(_516.w)) * 0.5) + vec3(0.5);
    bool _525 = shadowsEnabled != 0;
    bool _530;
    if (_525)
    {
        _530 = _522.z <= 1.0;
    }
    else
    {
        _530 = false;
    }
    vec3 _532;
    _532 = vec3(-1.0);
    vec3 _533;
    for (int _535 = 3; _535 >= 0; _532 = _533, _535--)
    {
        vec2 _549 = (((_522.xy - vec2(0.5)) * shadowAreas[_535].x) + vec2(0.5)) + shadowAreas[_535].yz;
        vec2 _551 = abs(_549 - vec2(0.5));
        bool _557;
        if (_530)
        {
            _557 = _535 < shadowCount;
        }
        else
        {
            _557 = false;
        }
        bool _568;
        if (_557)
        {
            _568 = max(_551.x, _551.y) < (0.5 - (2.0 * shadowTexel));
        }
        else
        {
            _568 = false;
        }
        if (_568)
        {
            _533 = vec3((vec2(float(_535 - 2 * (_535 / 2)), float(_535 / 2)) + _549) * shadowSpace, _522.z);
        }
        else
        {
            _533 = _532;
        }
    }
    float _593 = (_532.x < 0.0) ? 1.0 : textureLod(shadowMap, vec3(max(_532.xy, vec2(0.0)), _532.z), 0.0);
    float _739;
    if (_299 <= 0.0)
    {
        float _597;
        _597 = _593;
        float _598;
        for (int _600 = 1; _600 < 8; _597 = _598, _600++)
        {
            vec3 _608 = fract(_311 + (vec3(0.75487768650054931640625, 0.56984031200408935546875, 0.61803400516510009765625) * float(_600)));
            float _611 = (_608.x * 2.0) - 1.0;
            float _622 = (_608.y * 2.0) - 1.0;
            vec2 _633 = (_187 + vec2((1.0 - sqrt(1.0 - abs(_611))) * float(int(sign(_611))), (1.0 - sqrt(1.0 - abs(_622))) * float(int(sign(_622))))) * mistTile.xy;
            float _636 = (_608.z * 2.0) - 1.0;
            float _647 = max(_183 + ((1.0 - sqrt(1.0 - abs(_636))) * float(int(sign(_636)))), 0.0) / mistUpward.w;
            vec4 _663 = lightViewProj * vec4(mistEye + (((mistCorner + (mistRight * _633.x)) + (mistUp * _633.y)) * max((_647 * _647) / mistAcross.w, 0.00999999977648258209228515625)), 1.0);
            vec3 _669 = ((_663.xyz / vec3(_663.w)) * 0.5) + vec3(0.5);
            bool _674;
            if (_525)
            {
                _674 = _669.z <= 1.0;
            }
            else
            {
                _674 = false;
            }
            vec3 _676;
            _676 = vec3(-1.0);
            vec3 _677;
            for (int _679 = 3; _679 >= 0; _676 = _677, _679--)
            {
                vec2 _693 = (((_669.xy - vec2(0.5)) * shadowAreas[_679].x) + vec2(0.5)) + shadowAreas[_679].yz;
                vec2 _695 = abs(_693 - vec2(0.5));
                bool _701;
                if (_674)
                {
                    _701 = _679 < shadowCount;
                }
                else
                {
                    _701 = false;
                }
                bool _712;
                if (_701)
                {
                    _712 = max(_695.x, _695.y) < (0.5 - (2.0 * shadowTexel));
                }
                else
                {
                    _712 = false;
                }
                if (_712)
                {
                    _677 = vec3((vec2(float(_679 - 2 * (_679 / 2)), float(_679 / 2)) + _693) * shadowSpace, _669.z);
                }
                else
                {
                    _677 = _676;
                }
            }
            _598 = _597 + ((_676.x < 0.0) ? 1.0 : textureLod(shadowMap, vec3(max(_676.xy, vec2(0.0)), _676.z), 0.0));
        }
        _739 = _597 * 0.125;
    }
    else
    {
        _739 = _593;
    }
    float _792;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _790;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _790 = 1.0;
                break;
            }
            vec2 _767 = ((_359.xz - (cloudShadeLook.xy * (_378 - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _769 = abs(_767 - vec2(0.5));
            _790 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _767, 0.0).x, clamp((0.5 - max(_769.x, _769.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((_378 - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _792 = _739 * _790;
    }
    else
    {
        _792 = 1.0;
    }
    vec3 _795 = normalize(sunDirection);
    vec2 _797 = _795.xz;
    float _800 = sqrt(dot(_360, _360) * dot(_797, _797));
    float _809;
    if (_800 > 9.9999997473787516355514526367188e-05)
    {
        _809 = clamp(dot(_360.xz, _797) / _800, 0.0, 1.0);
    }
    else
    {
        _809 = 0.0;
    }
    vec3 _810 = normalize(_360);
    vec3 _832 = max((((((ambientCube[0] + ambientCube[1]) + ambientCube[2]) + ambientCube[3]) + ambientCube[4]) + ambientCube[5]).xyz * vec3(0.16666667163372039794921875), vec3(9.9999997473787516355514526367188e-05));
    vec3 _852 = -_810;
    float _853 = max(_369, (2.0 * sqrt(_351 / mistAcross.w)) / mistUpward.w);
    vec3 _855;
    _855 = vec3(0.0);
    vec3 _856;
    int _858 = 0;
    for (;;)
    {
        bool _868;
        if (_858 < 32)
        {
            _868 = _858 < lightCount;
        }
        else
        {
            _868 = false;
        }
        if (_868)
        {
            int _880 = int(lightColor[_858].w);
            int _881 = _880 & 3;
            int _884 = ((_880 >> 2) & 15) - 1;
            vec3 _892 = lightPlace[_858].xyz - _359;
            bool _893 = _881 == 3;
            bool _898;
            if (!_893)
            {
                _898 = _881 == 2;
            }
            else
            {
                _898 = true;
            }
            vec3 _910;
            if (_898)
            {
                _910 = _892 + (lightSide[_858].xyz * clamp((-dot(_892, lightSide[_858].xyz)) / max(dot(lightSide[_858].xyz, lightSide[_858].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
            }
            else
            {
                _910 = _892;
            }
            float _911 = dot(_910, _910);
            float _913 = _911 / (lightPlace[_858].w * lightPlace[_858].w);
            float _916 = clamp(1.0 - (_913 * _913), 0.0, 1.0);
            float _924 = (_916 * _916) / (_911 + max((_853 * _853) * 0.300000011920928955078125, max(lightAim[_858].w * lightAim[_858].w, 0.00999999977648258209228515625)));
            vec3 _927 = _910 * inversesqrt(max(_911, 9.9999999747524270787835121154785e-07));
            float _949;
            if (_881 == 1)
            {
                float _938 = clamp((dot(-_927, lightAim[_858].xyz) - lightSide[_858].x) * lightSide[_858].y, 0.0, 1.0);
                _949 = _924 * (_938 * _938);
            }
            else
            {
                float _948;
                if (_881 == 2)
                {
                    _948 = _924 * clamp(-dot(_927, lightAim[_858].xyz), 0.0, 1.0);
                }
                else
                {
                    _948 = _924;
                }
                _949 = _948;
            }
            bool _954;
            if (_949 > 0.0)
            {
                _954 = _884 >= 0;
            }
            else
            {
                _954 = false;
            }
            float _1086;
            if (_954)
            {
                vec3 _959 = _359 - lightPlace[_858].xyz;
                vec2 _1041;
                vec3 _1042;
                if ((_881 != 0) ? _893 : true)
                {
                    int _1019;
                    vec3 _1020;
                    do
                    {
                        vec3 _968 = abs(_959);
                        float _969 = _968.x;
                        float _970 = _968.y;
                        bool _976;
                        if (_969 >= _970)
                        {
                            _976 = _969 >= _968.z;
                        }
                        else
                        {
                            _976 = false;
                        }
                        if (_976)
                        {
                            bool _980 = _959.x > 0.0;
                            float _988;
                            if (_980)
                            {
                                _988 = _959.z;
                            }
                            else
                            {
                                _988 = -_959.z;
                            }
                            _1019 = _980 ? 0 : 1;
                            _1020 = vec3(_988, _959.y, _969);
                            break;
                        }
                        float _991 = _968.z;
                        if (_970 >= _991)
                        {
                            bool _996 = _959.y > 0.0;
                            float _1004;
                            if (_996)
                            {
                                _1004 = _959.x;
                            }
                            else
                            {
                                _1004 = -_959.x;
                            }
                            _1019 = _996 ? 2 : 3;
                            _1020 = vec3(_1004, _959.z, _970);
                            break;
                        }
                        bool _1008 = _959.z > 0.0;
                        float _1016;
                        if (_1008)
                        {
                            _1016 = -_959.x;
                        }
                        else
                        {
                            _1016 = _959.x;
                        }
                        _1019 = _1008 ? 4 : 5;
                        _1020 = vec3(_1016, _959.y, _991);
                        break;
                    } while(false);
                    _1041 = lightShadowPlace[_884].xy + (vec2(float(_1019 - 3 * (_1019 / 3)), float(_1019 / 3)) * lightShadowPlace[_884].z);
                    _1042 = _1020;
                }
                else
                {
                    bvec3 _1032 = bvec3(abs(lightAim[_858].y) > 0.9900000095367431640625);
                    vec3 _1035 = normalize(cross(lightAim[_858].xyz, vec3(_1032.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1032.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1032.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                    _1041 = lightShadowPlace[_884].xy;
                    _1042 = vec3(dot(_959, _1035), dot(_959, cross(_1035, lightAim[_858].xyz)), dot(_959, lightAim[_858].xyz));
                }
                float _1045 = max(_1042.z, 0.0500000007450580596923828125);
                vec2 _1051 = ((_1042.xy / vec2(_1045 * lightShadowPlace[_884].w)) * 0.5) + vec2(0.5);
                bool _1057;
                if (_1042.z > 0.0500000007450580596923828125)
                {
                    _1057 = any(lessThan(_1051, vec2(0.0)));
                }
                else
                {
                    _1057 = true;
                }
                bool _1063;
                if (!_1057)
                {
                    _1063 = any(greaterThan(_1051, vec2(1.0)));
                }
                else
                {
                    _1063 = true;
                }
                vec2 _1076 = vec2(lightShadowTexel);
                _1086 = _949 * (_1063 ? 1.0 : textureLod(lightShadowMap, vec3(clamp(_1041 + (_1051 * lightShadowPlace[_884].z), _1041 + _1076, (_1041 + vec2(lightShadowPlace[_884].z)) - _1076), (lightPlace[_858].w / (lightPlace[_858].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / _1045))), 0.0));
            }
            else
            {
                _1086 = _949;
            }
            float _1091 = mistForwards * mistForwards;
            float _1097 = inversesqrt(max((1.0 + _1091) - ((2.0 * mistForwards) * dot(-_927, _852)), 9.9999997473787516355514526367188e-05));
            _856 = _855 + (lightColor[_858].xyz * ((_1086 * ((((1.0 - _1091) * _1097) * _1097) * _1097)) * 0.25));
            _855 = _856;
            _858++;
            continue;
        }
        else
        {
            break;
        }
    }
    finalColor = mix(vec4((((mix(fogColor, fogSunColor, vec3(_809)) * mix(_832 / (_832 + (sunColor * mix(0.1599999964237213134765625, 0.319999992847442626953125, _809))), vec3(1.0), vec3(_792))) + (fogGlow * (pow(clamp(dot(_810, _795), 0.0, 1.0), 12.0) * _792))) + (_855 * (exposure * mistLamps))) * _474, _474), _291, vec4(_299));
}
