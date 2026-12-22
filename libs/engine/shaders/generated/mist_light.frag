// Made from mist_light.frag.hlsl by tools/build_shaders.py; edit that file instead. 09320e766d9cc244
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
    bool _517;
    float _595;
    do
    {
        _517 = shadowsEnabled == 0;
        if (_517)
        {
            _595 = 1.0;
            break;
        }
        vec4 _523 = lightViewProj * vec4(_370, _378, _372, 1.0);
        vec3 _529 = ((_523.xyz / vec3(_523.w)) * 0.5) + vec3(0.5);
        float _530 = _529.z;
        if (_530 > 1.0)
        {
            _595 = 1.0;
            break;
        }
        vec3 _535;
        _535 = vec3(-1.0);
        vec3 _536;
        for (int _538 = 3; _538 >= 0; _535 = _536, _538--)
        {
            vec2 _552 = (((_529.xy - vec2(0.5)) * shadowAreas[_538].x) + vec2(0.5)) + shadowAreas[_538].yz;
            vec2 _554 = abs(_552 - vec2(0.5));
            bool _568;
            if (_538 < shadowCount)
            {
                _568 = max(_554.x, _554.y) < (0.5 - (2.0 * shadowTexel));
            }
            else
            {
                _568 = false;
            }
            if (_568)
            {
                _536 = vec3((vec2(float(_538 - 2 * (_538 / 2)), float(_538 / 2)) + _552) * shadowSpace, _530);
            }
            else
            {
                _536 = _535;
            }
        }
        float _594;
        if (_535.x < 0.0)
        {
            _594 = 1.0;
        }
        else
        {
            _594 = textureLod(shadowMap, vec3(_535.xy, _535.z), 0.0);
        }
        _595 = _594;
        break;
    } while(false);
    float _745;
    if (_299 <= 0.0)
    {
        float _599;
        _599 = _595;
        float _600;
        for (int _602 = 1; _602 < 8; _599 = _600, _602++)
        {
            vec3 _610 = fract(_311 + (vec3(0.75487768650054931640625, 0.56984031200408935546875, 0.61803400516510009765625) * float(_602)));
            float _613 = (_610.x * 2.0) - 1.0;
            float _624 = (_610.y * 2.0) - 1.0;
            vec2 _635 = (_187 + vec2((1.0 - sqrt(1.0 - abs(_613))) * float(int(sign(_613))), (1.0 - sqrt(1.0 - abs(_624))) * float(int(sign(_624))))) * mistTile.xy;
            float _638 = (_610.z * 2.0) - 1.0;
            float _649 = max(_183 + ((1.0 - sqrt(1.0 - abs(_638))) * float(int(sign(_638)))), 0.0) / mistUpward.w;
            float _743;
            do
            {
                if (_517)
                {
                    _743 = 1.0;
                    break;
                }
                vec4 _671 = lightViewProj * vec4(mistEye + (((mistCorner + (mistRight * _635.x)) + (mistUp * _635.y)) * max((_649 * _649) / mistAcross.w, 0.00999999977648258209228515625)), 1.0);
                vec3 _677 = ((_671.xyz / vec3(_671.w)) * 0.5) + vec3(0.5);
                float _678 = _677.z;
                if (_678 > 1.0)
                {
                    _743 = 1.0;
                    break;
                }
                vec3 _683;
                _683 = vec3(-1.0);
                vec3 _684;
                for (int _686 = 3; _686 >= 0; _683 = _684, _686--)
                {
                    vec2 _700 = (((_677.xy - vec2(0.5)) * shadowAreas[_686].x) + vec2(0.5)) + shadowAreas[_686].yz;
                    vec2 _702 = abs(_700 - vec2(0.5));
                    bool _716;
                    if (_686 < shadowCount)
                    {
                        _716 = max(_702.x, _702.y) < (0.5 - (2.0 * shadowTexel));
                    }
                    else
                    {
                        _716 = false;
                    }
                    if (_716)
                    {
                        _684 = vec3((vec2(float(_686 - 2 * (_686 / 2)), float(_686 / 2)) + _700) * shadowSpace, _678);
                    }
                    else
                    {
                        _684 = _683;
                    }
                }
                float _742;
                if (_683.x < 0.0)
                {
                    _742 = 1.0;
                }
                else
                {
                    _742 = textureLod(shadowMap, vec3(_683.xy, _683.z), 0.0);
                }
                _743 = _742;
                break;
            } while(false);
            _600 = _599 + _743;
        }
        _745 = _599 * 0.125;
    }
    else
    {
        _745 = _595;
    }
    float _798;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _796;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _796 = 1.0;
                break;
            }
            vec2 _773 = ((_359.xz - (cloudShadeLook.xy * (_378 - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _775 = abs(_773 - vec2(0.5));
            _796 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _773, 0.0).x, clamp((0.5 - max(_775.x, _775.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((_378 - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _798 = _745 * _796;
    }
    else
    {
        _798 = 1.0;
    }
    vec3 _801 = normalize(sunDirection);
    vec2 _803 = _801.xz;
    float _806 = sqrt(dot(_360, _360) * dot(_803, _803));
    float _815;
    if (_806 > 9.9999997473787516355514526367188e-05)
    {
        _815 = clamp(dot(_360.xz, _803) / _806, 0.0, 1.0);
    }
    else
    {
        _815 = 0.0;
    }
    vec3 _816 = normalize(_360);
    vec3 _838 = max((((((ambientCube[0] + ambientCube[1]) + ambientCube[2]) + ambientCube[3]) + ambientCube[4]) + ambientCube[5]).xyz * vec3(0.16666667163372039794921875), vec3(9.9999997473787516355514526367188e-05));
    vec3 _858 = -_816;
    float _859 = max(_369, (2.0 * sqrt(_351 / mistAcross.w)) / mistUpward.w);
    vec3 _861;
    _861 = vec3(0.0);
    vec3 _862;
    int _864 = 0;
    for (;;)
    {
        bool _874;
        if (_864 < 32)
        {
            _874 = _864 < lightCount;
        }
        else
        {
            _874 = false;
        }
        if (_874)
        {
            int _886 = int(lightColor[_864].w);
            int _887 = _886 & 3;
            int _890 = ((_886 >> 2) & 15) - 1;
            vec3 _898 = lightPlace[_864].xyz - _359;
            bool _899 = _887 == 3;
            bool _904;
            if (!_899)
            {
                _904 = _887 == 2;
            }
            else
            {
                _904 = true;
            }
            vec3 _916;
            if (_904)
            {
                _916 = _898 + (lightSide[_864].xyz * clamp((-dot(_898, lightSide[_864].xyz)) / max(dot(lightSide[_864].xyz, lightSide[_864].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
            }
            else
            {
                _916 = _898;
            }
            float _917 = dot(_916, _916);
            float _919 = _917 / (lightPlace[_864].w * lightPlace[_864].w);
            float _922 = clamp(1.0 - (_919 * _919), 0.0, 1.0);
            float _930 = (_922 * _922) / (_917 + max((_859 * _859) * 0.300000011920928955078125, max(lightAim[_864].w * lightAim[_864].w, 0.00999999977648258209228515625)));
            vec3 _933 = _916 * inversesqrt(max(_917, 9.9999999747524270787835121154785e-07));
            float _955;
            if (_887 == 1)
            {
                float _944 = clamp((dot(-_933, lightAim[_864].xyz) - lightSide[_864].x) * lightSide[_864].y, 0.0, 1.0);
                _955 = _930 * (_944 * _944);
            }
            else
            {
                float _954;
                if (_887 == 2)
                {
                    _954 = _930 * clamp(-dot(_933, lightAim[_864].xyz), 0.0, 1.0);
                }
                else
                {
                    _954 = _930;
                }
                _955 = _954;
            }
            bool _960;
            if (_955 > 0.0)
            {
                _960 = _890 >= 0;
            }
            else
            {
                _960 = false;
            }
            float _1092;
            if (_960)
            {
                vec3 _965 = _359 - lightPlace[_864].xyz;
                vec2 _1047;
                vec3 _1048;
                if ((_887 != 0) ? _899 : true)
                {
                    int _1025;
                    vec3 _1026;
                    do
                    {
                        vec3 _974 = abs(_965);
                        float _975 = _974.x;
                        float _976 = _974.y;
                        bool _982;
                        if (_975 >= _976)
                        {
                            _982 = _975 >= _974.z;
                        }
                        else
                        {
                            _982 = false;
                        }
                        if (_982)
                        {
                            bool _986 = _965.x > 0.0;
                            float _994;
                            if (_986)
                            {
                                _994 = _965.z;
                            }
                            else
                            {
                                _994 = -_965.z;
                            }
                            _1025 = _986 ? 0 : 1;
                            _1026 = vec3(_994, _965.y, _975);
                            break;
                        }
                        float _997 = _974.z;
                        if (_976 >= _997)
                        {
                            bool _1002 = _965.y > 0.0;
                            float _1010;
                            if (_1002)
                            {
                                _1010 = _965.x;
                            }
                            else
                            {
                                _1010 = -_965.x;
                            }
                            _1025 = _1002 ? 2 : 3;
                            _1026 = vec3(_1010, _965.z, _976);
                            break;
                        }
                        bool _1014 = _965.z > 0.0;
                        float _1022;
                        if (_1014)
                        {
                            _1022 = -_965.x;
                        }
                        else
                        {
                            _1022 = _965.x;
                        }
                        _1025 = _1014 ? 4 : 5;
                        _1026 = vec3(_1022, _965.y, _997);
                        break;
                    } while(false);
                    _1047 = lightShadowPlace[_890].xy + (vec2(float(_1025 - 3 * (_1025 / 3)), float(_1025 / 3)) * lightShadowPlace[_890].z);
                    _1048 = _1026;
                }
                else
                {
                    bvec3 _1038 = bvec3(abs(lightAim[_864].y) > 0.9900000095367431640625);
                    vec3 _1041 = normalize(cross(lightAim[_864].xyz, vec3(_1038.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1038.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1038.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                    _1047 = lightShadowPlace[_890].xy;
                    _1048 = vec3(dot(_965, _1041), dot(_965, cross(_1041, lightAim[_864].xyz)), dot(_965, lightAim[_864].xyz));
                }
                float _1051 = max(_1048.z, 0.0500000007450580596923828125);
                vec2 _1057 = ((_1048.xy / vec2(_1051 * lightShadowPlace[_890].w)) * 0.5) + vec2(0.5);
                bool _1063;
                if (_1048.z > 0.0500000007450580596923828125)
                {
                    _1063 = any(lessThan(_1057, vec2(0.0)));
                }
                else
                {
                    _1063 = true;
                }
                bool _1069;
                if (!_1063)
                {
                    _1069 = any(greaterThan(_1057, vec2(1.0)));
                }
                else
                {
                    _1069 = true;
                }
                vec2 _1082 = vec2(lightShadowTexel);
                _1092 = _955 * (_1069 ? 1.0 : textureLod(lightShadowMap, vec3(clamp(_1047 + (_1057 * lightShadowPlace[_890].z), _1047 + _1082, (_1047 + vec2(lightShadowPlace[_890].z)) - _1082), (lightPlace[_864].w / (lightPlace[_864].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / _1051))), 0.0));
            }
            else
            {
                _1092 = _955;
            }
            float _1097 = mistForwards * mistForwards;
            float _1103 = inversesqrt(max((1.0 + _1097) - ((2.0 * mistForwards) * dot(-_933, _858)), 9.9999997473787516355514526367188e-05));
            _862 = _861 + (lightColor[_864].xyz * ((_1092 * ((((1.0 - _1097) * _1103) * _1103) * _1103)) * 0.25));
            _861 = _862;
            _864++;
            continue;
        }
        else
        {
            break;
        }
    }
    finalColor = mix(vec4((((mix(fogColor, fogSunColor, vec3(_815)) * mix(_838 / (_838 + (sunColor * mix(0.1599999964237213134765625, 0.319999992847442626953125, _815))), vec3(1.0), vec3(_798))) + (fogGlow * (pow(clamp(dot(_816, _801), 0.0, 1.0), 12.0) * _798))) + (_861 * (exposure * mistLamps))) * _474, _474), _291, vec4(_299));
}
