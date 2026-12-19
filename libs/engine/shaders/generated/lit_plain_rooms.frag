// Made from lit_plain_rooms.frag.hlsl by tools/build_shaders.py; edit that file instead. 07f5abea2548742a
vec3 _183;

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
uniform vec2 rayPad;
uniform int roomCount;
uniform float reflectionSize;
uniform float reflectionRows;
uniform int skyRow;
uniform vec4 roomPlace[4];
uniform vec4 roomLow[4];
uniform vec4 roomHigh[4];
uniform vec4 lightShadowPlace[8];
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
uniform vec4 lightPlace[32];
uniform vec4 lightColor[32];
uniform vec4 lightAim[32];
uniform vec4 lightSide[32];

uniform sampler2D texture0;
uniform sampler2D texture1;
uniform sampler2D texture3;
uniform sampler2D texture4;
uniform sampler2D texture2;
uniform sampler2D bakedMap;
uniform sampler2D reflectionMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D texture5;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
in vec4 pass_TEXCOORD2;
in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _201 = texture(texture0, pass_TEXCOORD1);
    vec4 _205 = (_201 * colDiffuse) * pass_TEXCOORD2;
    vec3 _206 = _205.xyz;
    vec3 _211 = _206 * ((_206 * ((_206 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _216 = normalize(pass_TEXCOORD3);
    vec3 _220 = normalize(viewPos - pass_TEXCOORD0);
    float _233;
    if ((surfaceMaps & 1) != 0)
    {
        _233 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _233 = surfaceNumbers.x;
    }
    float _244;
    if ((surfaceMaps & 4) != 0)
    {
        _244 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _244 = surfaceNumbers.y;
    }
    float _254;
    if ((surfaceMaps & 8) != 0)
    {
        _254 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _254 = 1.0;
    }
    vec3 _306;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _269 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _270 = dFdx(pass_TEXCOORD0);
        vec2 _272 = dFdx(pass_TEXCOORD1);
        vec2 _273 = dFdy(pass_TEXCOORD1);
        vec3 _274 = cross(dFdy(pass_TEXCOORD0), _216);
        vec3 _275 = cross(_216, _270);
        vec3 _280 = (_274 * _272.x) + (_275 * _273.x);
        vec3 _285 = (_274 * _272.y) + (_275 * _273.y);
        float _294 = inversesqrt(max(max(dot(_280, _280), dot(_285, _285)), 9.9999996826552253889678874634872e-21)) * ((dot(_270, _274) < 0.0) ? (-1.0) : 1.0);
        _306 = normalize((((_280 * _294) * _269.x) - ((_285 * _294) * _269.y)) + (_216 * _269.z));
    }
    else
    {
        _306 = _216;
    }
    float _307 = clamp(_244, 0.07999999821186065673828125, 1.0);
    vec3 _308 = dFdx(_306);
    vec3 _309 = dFdy(_306);
    float _314 = _307 * _307;
    float _320 = sqrt(sqrt(clamp((_314 * _314) + min(0.25 * (dot(_308, _308) + dot(_309, _309)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _322 = _211 * (1.0 - _233);
    vec3 _324 = mix(vec3(0.039999999105930328369140625), _211, vec3(_233));
    vec3 _329 = normalize(sunDirection);
    float _330 = _320 * _320;
    float _331 = max(_330, 0.02999999932944774627685546875);
    vec3 _332 = _306 * _306;
    vec3 _356 = (((ambientCube[int(_306.x < 0.0)] * _332.x) + (ambientCube[(_306.y < 0.0) ? 3 : 2] * _332.y)) + (ambientCube[(_306.z < 0.0) ? 5 : 4] * _332.z)).xyz;
    float _404;
    vec3 _405;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _365 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _370 = _216 * _216;
        vec3 _398 = ((_365 * _365) * bakedRange) * clamp(_356 / max((((ambientCube[int(_216.x < 0.0)] * _370.x) + (ambientCube[(_216.y < 0.0) ? 3 : 2] * _370.y)) + (ambientCube[(_216.z < 0.0) ? 5 : 4] * _370.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _404 = clamp(dot(_398, vec3(0.333000004291534423828125)) / max(dot(_356, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _405 = _398;
    }
    else
    {
        _404 = 1.0;
        _405 = _356;
    }
    vec3 _407 = reflect(-_220, _306);
    vec4 _409 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _320) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _410 = _409.x;
    vec2 _420 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_410 * _410, exp2((-9.27999973297119140625) * max(dot(_306, _220), 0.001000000047497451305389404296875))) * _410) + _409.y)) + _409.zw;
    vec3 _628;
    do
    {
        vec3 _575;
        bool _576;
        int _434 = 0;
        for (;;)
        {
            bool _445;
            if (_434 < 4)
            {
                _445 = _434 < roomCount;
            }
            else
            {
                _445 = false;
            }
            if (_445)
            {
                bool _461;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_434].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _461 = all(lessThan(pass_TEXCOORD0, roomHigh[_434].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _461 = false;
                }
                if (_461)
                {
                    float _468 = _407.x;
                    float _475;
                    if (_468 < 0.0)
                    {
                        _475 = min(_468, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _475 = max(_468, 9.9999997473787516355514526367188e-06);
                    }
                    float _476 = _407.y;
                    float _483;
                    if (_476 < 0.0)
                    {
                        _483 = min(_476, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _483 = max(_476, 9.9999997473787516355514526367188e-06);
                    }
                    float _484 = _407.z;
                    float _491;
                    if (_484 < 0.0)
                    {
                        _491 = min(_484, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _491 = max(_484, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _492 = vec3(_475, _483, _491);
                    vec3 _500 = max((roomLow[_434].xyz - pass_TEXCOORD0) / _492, (roomHigh[_434].xyz - pass_TEXCOORD0) / _492);
                    vec3 _513 = normalize((pass_TEXCOORD0 + (_492 * max(min(_500.x, min(_500.y, _500.z)), 0.0))) - roomPlace[_434].xyz);
                    float _517 = exp2(-floor((clamp((_320 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _523 = reflectionSize * _517;
                    vec3 _533 = _513 / vec3((abs(_513.x) + abs(_513.y)) + abs(_513.z));
                    vec2 _551;
                    if (_533.y >= 0.0)
                    {
                        _551 = _533.xz;
                    }
                    else
                    {
                        _551 = (vec2(1.0) - abs(_533.zx)) * vec2((_533.x < 0.0) ? (-1.0) : 1.0, (_533.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _575 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _517), float(_434)) + ((((((_551 * 0.5) + vec2(0.5)) * (_523 - 2.0)) + vec2(1.0)) / vec2(_523)) * _517)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _404, clamp(_320 * 2.0, 0.0, 1.0));
                    _576 = true;
                    break;
                }
                _434++;
                continue;
            }
            else
            {
                _575 = _183;
                _576 = false;
                break;
            }
        }
        if (_576)
        {
            _628 = _575;
            break;
        }
        vec3 _626;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _585 = _407 * _407;
                _626 = (((ambientCube[int(_407.x < 0.0)] * _585.x) + (ambientCube[(_407.y < 0.0) ? 3 : 2] * _585.y)) + (ambientCube[(_407.z < 0.0) ? 5 : 4] * _585.z)).xyz;
                break;
            }
            float _614 = _407.y;
            _626 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_614, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _330, 0.0199999995529651641845703125 + _330, _614)));
            break;
        } while(false);
        _628 = _626 * _404;
        break;
    } while(false);
    vec3 _631 = ((_405 * _322) + (_628 * ((_324 * _420.x) + vec3(_420.y * clamp(50.0 * _324.y, 0.0, 1.0))))) * _254;
    vec3 _808;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _641 = normalize(_329 + _220);
        vec3 _642 = cross(_306, _641);
        float _644 = clamp(dot(_329, _641), 0.0, 1.0);
        float _647 = clamp(dot(_306, _641), 0.0, 1.0) * _331;
        float _651 = _331 / (dot(_642, _642) + (_647 * _647));
        float _804;
        do
        {
            vec3 _672 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _673 = dFdx(_672);
            vec3 _674 = dFdy(_672);
            if (shadowsEnabled == 0)
            {
                _804 = 0.0;
                break;
            }
            float _680 = dot(_216, _329);
            if (_680 <= 0.0)
            {
                _804 = 1.0;
                break;
            }
            float _684 = _672.z;
            bool _691;
            if (_684 <= 1.0)
            {
                _691 = any(lessThan(_672.xy, vec2(0.0)));
            }
            else
            {
                _691 = true;
            }
            bool _698;
            if (!_691)
            {
                _698 = any(greaterThan(_672.xy, vec2(1.0)));
            }
            else
            {
                _698 = true;
            }
            if (_698)
            {
                _804 = 0.0;
                break;
            }
            float _712 = _684 - (shadowTexelDepth * (1.0 + (2.5 * min(sqrt(1.0 - min(_680 * _680, 1.0)) / _680, 8.0))));
            float _715 = shadowTexel * 0.75;
            vec2 _723 = abs(_673.xy) + abs(_674.xy);
            float _727 = max(max(_723.x, _723.y), 1.0000000116860974230803549289703e-07);
            float _730 = min(1.0, (10.0 * shadowTexel) / _727);
            float _731 = 0.560000002384185791015625 * _730;
            vec3 _732 = _673 * _731;
            float _733 = 0.189999997615814208984375 * _730;
            vec3 _734 = _673 * _733;
            vec3 _735 = _674 * _731;
            vec3 _736 = _674 * _733;
            float _738 = shadowTexel * (-0.75);
            vec3 _740 = (_734 + _735) + vec3(_738, _738, 0.0);
            vec2 _743 = vec3(_672.xy, _712).xy;
            vec3 _753 = (_732 - _736) + vec3(_715, _738, 0.0);
            vec3 _766 = (_736 - _732) + vec3(_738, _715, 0.0);
            vec3 _779 = (vec3(_715, _715, 0.0) - _734) - _735;
            float _791 = 2.5 * shadowTexel;
            _804 = 1.0 - clamp(((((((texture(shadowMap, vec3(_743 + _740.xy, _712 + min(_740.z, 0.0))) + texture(shadowMap, vec3(_743 + _753.xy, _712 + min(_753.z, 0.0)))) + texture(shadowMap, vec3(_743 + _766.xy, _712 + min(_766.z, 0.0)))) + texture(shadowMap, vec3(_743 + _779.xy, _712 + min(_779.z, 0.0)))) * 0.25) - 0.5) * mix(1.0, _791 / clamp(1.5 * _727, shadowTexel * 0.3125, _791), shadowSharpness)) + 0.5, 0.0, 1.0);
            break;
        } while(false);
        _808 = _631 + (((sunColor * clamp(dot(_306, _329), 0.0, 1.0)) * (_322 + (_324 * min((_651 * _651) / (max(_644 * _644, 0.100000001490116119384765625) * ((_331 * 4.0) + 2.0)), 64.0)))) * (1.0 - _804));
    }
    else
    {
        _808 = _631;
    }
    vec3 _810;
    _810 = _808;
    vec3 _811;
    int _813 = 0;
    for (;;)
    {
        bool _823;
        if (_813 < 32)
        {
            _823 = _813 < lightCount;
        }
        else
        {
            _823 = false;
        }
        if (_823)
        {
            vec3 _828 = lightPlace[_813].xyz - pass_TEXCOORD0;
            float _829 = dot(_828, _828);
            float _832 = lightPlace[_813].w * lightPlace[_813].w;
            if (_829 < _832)
            {
                int _843 = int(lightColor[_813].w);
                int _844 = _843 & 3;
                vec3 _857;
                if (_844 >= 2)
                {
                    _857 = _828 + (lightSide[_813].xyz * clamp((-dot(_828, lightSide[_813].xyz)) / max(dot(lightSide[_813].xyz, lightSide[_813].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _857 = _828;
                }
                float _858 = dot(_857, _857);
                vec3 _861 = _857 * inversesqrt(max(_858, 9.9999999747524270787835121154785e-07));
                float _862 = _829 / _832;
                float _865 = clamp(1.0 - (_862 * _862), 0.0, 1.0);
                float _871 = (_865 * _865) / max(_858, max(lightAim[_813].w * lightAim[_813].w, 0.00999999977648258209228515625));
                float _895;
                if (_844 == 1)
                {
                    float _883 = clamp((dot(-_861, lightAim[_813].xyz) - lightSide[_813].x) * lightSide[_813].y, 0.0, 1.0);
                    _895 = _871 * (_883 * _883);
                }
                else
                {
                    float _894;
                    if (_844 == 2)
                    {
                        _894 = _871 * clamp(-dot(_861, lightAim[_813].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _894 = _871;
                    }
                    _895 = _894;
                }
                bvec3 _898 = bvec3((_843 & 64) != 0);
                vec3 _906 = normalize(_861 + _220);
                vec3 _907 = cross(_306, _906);
                float _909 = clamp(dot(_861, _906), 0.0, 1.0);
                float _912 = clamp(dot(_306, _906), 0.0, 1.0) * _331;
                float _916 = _331 / (dot(_907, _907) + (_912 * _912));
                _811 = _810 + ((min(lightColor[_813].xyz * _895, vec3(1000.0)) * clamp(dot(_306, _861), 0.0, 1.0)) * (vec3(_898.x ? vec3(0.0).x : _322.x, _898.y ? vec3(0.0).y : _322.y, _898.z ? vec3(0.0).z : _322.z) + (_324 * min((_916 * _916) / (max(_909 * _909, 0.100000001490116119384765625) * ((_331 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _811 = _810;
            }
            _810 = _811;
            _813++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _948;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _941 = texture(texture5, pass_TEXCOORD1).xyz;
        _948 = surfaceGlow.xyz * (_941 * ((_941 * ((_941 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _948 = surfaceGlow.xyz;
    }
    vec3 _952 = (_810 + _948) * exposure;
    vec3 _990;
    if (isUnbounded != 0)
    {
        _990 = _952;
    }
    else
    {
        vec3 _989;
        do
        {
            float _965 = max(_952.x, max(_952.y, _952.z));
            if (_965 < 0.7599999904632568359375)
            {
                _989 = _952;
                break;
            }
            float _971 = 1.0 - (0.0576000027358531951904296875 / (_965 + (-0.519999980926513671875)));
            _989 = mix(mix(vec3(_971), (_952 * _971) / vec3(_965), vec3(1.0 / ((0.1500000059604644775390625 * (_965 - _971)) + 1.0))), mix(_952, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_952, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _952)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _990 = _989;
    }
    vec3 _1062;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1062 = _990;
            break;
        }
        vec3 _998 = pass_TEXCOORD0 - viewPos;
        vec2 _999 = _998.xz;
        float _1004 = sqrt(dot(_999, _999) * dot(sunDirection.xz, sunDirection.xz));
        float _1012;
        if (_1004 > 9.9999997473787516355514526367188e-05)
        {
            _1012 = clamp(dot(_999, sunDirection.xz) / _1004, 0.0, 1.0);
        }
        else
        {
            _1012 = 0.0;
        }
        float _1034 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1039 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1040 = _1039 - _1034;
        float _1054;
        if (abs(_1040) > 0.001000000047497451305389404296875)
        {
            _1054 = (exp(-_1034) - exp(-_1039)) / _1040;
        }
        else
        {
            _1054 = exp(-_1034);
        }
        _1062 = mix(mix(fogColor, fogSunColor, vec3(_1012)) + (fogGlow * pow(clamp(dot(normalize(_998), sunDirection), 0.0, 1.0), 12.0)), _990, vec3(exp(((-fogThickness) * length(_998)) * _1054)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1062, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _205.w);
}
