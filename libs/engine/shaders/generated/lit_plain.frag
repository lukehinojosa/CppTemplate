// Made from lit_plain.frag.hlsl by tools/build_shaders.py; edit that file instead. be7d3329c3ba0133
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
    vec4 _190 = texture(texture0, pass_TEXCOORD1);
    vec4 _194 = (_190 * colDiffuse) * pass_TEXCOORD2;
    vec3 _195 = _194.xyz;
    vec3 _200 = _195 * ((_195 * ((_195 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _205 = normalize(pass_TEXCOORD3);
    vec3 _209 = normalize(viewPos - pass_TEXCOORD0);
    float _222;
    if ((surfaceMaps & 1) != 0)
    {
        _222 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _222 = surfaceNumbers.x;
    }
    float _233;
    if ((surfaceMaps & 4) != 0)
    {
        _233 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _233 = surfaceNumbers.y;
    }
    float _243;
    if ((surfaceMaps & 8) != 0)
    {
        _243 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _243 = 1.0;
    }
    vec3 _295;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _258 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _259 = dFdx(pass_TEXCOORD0);
        vec2 _261 = dFdx(pass_TEXCOORD1);
        vec2 _262 = dFdy(pass_TEXCOORD1);
        vec3 _263 = cross(dFdy(pass_TEXCOORD0), _205);
        vec3 _264 = cross(_205, _259);
        vec3 _269 = (_263 * _261.x) + (_264 * _262.x);
        vec3 _274 = (_263 * _261.y) + (_264 * _262.y);
        float _283 = inversesqrt(max(max(dot(_269, _269), dot(_274, _274)), 9.9999996826552253889678874634872e-21)) * ((dot(_259, _263) < 0.0) ? (-1.0) : 1.0);
        _295 = normalize((((_269 * _283) * _258.x) - ((_274 * _283) * _258.y)) + (_205 * _258.z));
    }
    else
    {
        _295 = _205;
    }
    float _296 = clamp(_233, 0.07999999821186065673828125, 1.0);
    vec3 _297 = dFdx(_295);
    vec3 _298 = dFdy(_295);
    float _303 = _296 * _296;
    float _309 = sqrt(sqrt(clamp((_303 * _303) + min(0.25 * (dot(_297, _297) + dot(_298, _298)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _311 = _200 * (1.0 - _222);
    vec3 _313 = mix(vec3(0.039999999105930328369140625), _200, vec3(_222));
    vec3 _318 = normalize(sunDirection);
    float _319 = _309 * _309;
    float _320 = max(_319, 0.02999999932944774627685546875);
    vec3 _321 = _295 * _295;
    vec3 _345 = (((ambientCube[int(_295.x < 0.0)] * _321.x) + (ambientCube[(_295.y < 0.0) ? 3 : 2] * _321.y)) + (ambientCube[(_295.z < 0.0) ? 5 : 4] * _321.z)).xyz;
    float _393;
    vec3 _394;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _354 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _359 = _205 * _205;
        vec3 _387 = ((_354 * _354) * bakedRange) * clamp(_345 / max((((ambientCube[int(_205.x < 0.0)] * _359.x) + (ambientCube[(_205.y < 0.0) ? 3 : 2] * _359.y)) + (ambientCube[(_205.z < 0.0) ? 5 : 4] * _359.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _393 = clamp(dot(_387, vec3(0.333000004291534423828125)) / max(dot(_345, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _394 = _387;
    }
    else
    {
        _393 = 1.0;
        _394 = _345;
    }
    vec3 _396 = reflect(-_209, _295);
    vec4 _398 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _309) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _399 = _398.x;
    vec2 _409 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_399 * _399, exp2((-9.27999973297119140625) * max(dot(_295, _209), 0.001000000047497451305389404296875))) * _399) + _398.y)) + _398.zw;
    vec3 _468;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _427 = _396 * _396;
            _468 = (((ambientCube[int(_396.x < 0.0)] * _427.x) + (ambientCube[(_396.y < 0.0) ? 3 : 2] * _427.y)) + (ambientCube[(_396.z < 0.0) ? 5 : 4] * _427.z)).xyz;
            break;
        }
        float _456 = _396.y;
        _468 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_456, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _319, 0.0199999995529651641845703125 + _319, _456)));
        break;
    } while(false);
    vec3 _472 = ((_394 * _311) + ((_468 * _393) * ((_313 * _409.x) + vec3(_409.y * clamp(50.0 * _313.y, 0.0, 1.0))))) * _243;
    vec3 _748;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _482 = normalize(_318 + _209);
        vec3 _483 = cross(_295, _482);
        float _485 = clamp(dot(_318, _482), 0.0, 1.0);
        float _488 = clamp(dot(_295, _482), 0.0, 1.0) * _320;
        float _492 = _320 / (dot(_483, _483) + (_488 * _488));
        float _744;
        do
        {
            vec3 _513 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _514 = dFdx(_513);
            vec3 _515 = dFdy(_513);
            if (shadowsEnabled == 0)
            {
                _744 = 0.0;
                break;
            }
            float _521 = dot(_205, _318);
            if (_521 <= 0.0)
            {
                _744 = 1.0;
                break;
            }
            float _525 = _513.z;
            if (_525 > 1.0)
            {
                _744 = 0.0;
                break;
            }
            float _532 = 1.0 - (20.0 * shadowTexel);
            vec2 _536 = _513.xy - vec2(0.5);
            vec2 _541 = abs((_536 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _545 = max(_541.x, _541.y) * 2.0;
            bool _552;
            if (_545 >= _532)
            {
                _552 = shadowCount > 1;
            }
            else
            {
                _552 = false;
            }
            int _553 = int(_552);
            bool _554 = false;
            bool _555 = true;
            float _571;
            if (!_552)
            {
                _571 = _545;
            }
            else
            {
                vec2 _566 = abs((_536 * shadowAreas[1].x) + shadowAreas[1].yz);
                _571 = max(_566.x, _566.y) * 2.0;
            }
            if (_571 >= _532)
            {
                _744 = 0.0;
                break;
            }
            float _580 = _514.x;
            float _581 = _515.y;
            float _583 = _514.y;
            float _584 = _515.x;
            float _587 = _514.z;
            float _589 = _515.z;
            vec3 _619 = vec3(_514.xy * shadowAreas[_553].x, _587);
            vec3 _624 = vec3(_515.xy * shadowAreas[_553].x, _589);
            int _627 = 0;
            int _628 = 0;
            float _634 = shadowTexel * 0.75;
            float _635 = _525 - ((shadowTexelDepth / shadowAreas[_553].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_521 * _521, 1.0)) / _521, ((length(vec2((_587 * _581) - (_583 * _589), (_580 * _589) - (_587 * _584))) / max(abs((_580 * _581) - (_583 * _584)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _641 = abs(_619.xy) + abs(_624.xy);
            float _645 = max(max(_641.x, _641.y), 1.0000000116860974230803549289703e-07);
            float _648 = min(1.0, (10.0 * shadowTexel) / _645);
            float _649 = 0.560000002384185791015625 * _648;
            vec3 _650 = _619 * _649;
            float _651 = 0.189999997615814208984375 * _648;
            vec3 _652 = _619 * _651;
            vec3 _653 = _624 * _649;
            vec3 _654 = _624 * _651;
            float _656 = shadowTexel * (-0.75);
            vec3 _658 = (_652 + _653) + vec3(_656, _656, 0.0);
            vec2 _662 = vec2(float(_553 - 2 * (_553 / 2)), 0.0) + vec3(((_536 * shadowAreas[_553].x) + vec2(0.5)) + shadowAreas[_553].yz, _635).xy;
            vec3 _675 = (_650 - _654) + vec3(_634, _656, 0.0);
            vec3 _689 = (_654 - _650) + vec3(_656, _634, 0.0);
            vec3 _703 = (vec3(_634, _634, 0.0) - _652) - _653;
            float _716 = 2.5 * shadowTexel;
            float _727 = clamp(((((((textureLod(shadowMap, vec3((_662 + _658.xy) * shadowSpace, _635 + min(_658.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_662 + _675.xy) * shadowSpace, _635 + min(_675.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_662 + _689.xy) * shadowSpace, _635 + min(_689.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_662 + _703.xy) * shadowSpace, _635 + min(_703.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _716 / clamp(1.5 * _645, shadowTexel * 0.3125, _716), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _728 = 2;
            int _729 = 1;
            float _743;
            if ((_552 ? 2 : 1) < shadowCount)
            {
                _743 = 1.0 - _727;
            }
            else
            {
                _743 = (1.0 - _727) * clamp((_532 - _571) * 8.3333339691162109375, 0.0, 1.0);
            }
            _744 = _743;
            break;
        } while(false);
        _748 = _472 + (((sunColor * clamp(dot(_295, _318), 0.0, 1.0)) * (_311 + (_313 * min((_492 * _492) / (max(_485 * _485, 0.100000001490116119384765625) * ((_320 * 4.0) + 2.0)), 64.0)))) * (1.0 - _744));
    }
    else
    {
        _748 = _472;
    }
    vec3 _750;
    _750 = _748;
    vec3 _751;
    int _753 = 0;
    for (;;)
    {
        bool _763;
        if (_753 < 32)
        {
            _763 = _753 < lightCount;
        }
        else
        {
            _763 = false;
        }
        if (_763)
        {
            vec3 _768 = lightPlace[_753].xyz - pass_TEXCOORD0;
            float _769 = dot(_768, _768);
            float _772 = lightPlace[_753].w * lightPlace[_753].w;
            if (_769 < _772)
            {
                int _783 = int(lightColor[_753].w);
                int _784 = _783 & 3;
                vec3 _797;
                if (_784 >= 2)
                {
                    _797 = _768 + (lightSide[_753].xyz * clamp((-dot(_768, lightSide[_753].xyz)) / max(dot(lightSide[_753].xyz, lightSide[_753].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _797 = _768;
                }
                float _798 = dot(_797, _797);
                vec3 _801 = _797 * inversesqrt(max(_798, 9.9999999747524270787835121154785e-07));
                float _802 = _769 / _772;
                float _805 = clamp(1.0 - (_802 * _802), 0.0, 1.0);
                float _811 = (_805 * _805) / max(_798, max(lightAim[_753].w * lightAim[_753].w, 0.00999999977648258209228515625));
                float _835;
                if (_784 == 1)
                {
                    float _823 = clamp((dot(-_801, lightAim[_753].xyz) - lightSide[_753].x) * lightSide[_753].y, 0.0, 1.0);
                    _835 = _811 * (_823 * _823);
                }
                else
                {
                    float _834;
                    if (_784 == 2)
                    {
                        _834 = _811 * clamp(-dot(_801, lightAim[_753].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _834 = _811;
                    }
                    _835 = _834;
                }
                bvec3 _838 = bvec3((_783 & 64) != 0);
                vec3 _846 = normalize(_801 + _209);
                vec3 _847 = cross(_295, _846);
                float _849 = clamp(dot(_801, _846), 0.0, 1.0);
                float _852 = clamp(dot(_295, _846), 0.0, 1.0) * _320;
                float _856 = _320 / (dot(_847, _847) + (_852 * _852));
                _751 = _750 + ((min(lightColor[_753].xyz * _835, vec3(1000.0)) * clamp(dot(_295, _801), 0.0, 1.0)) * (vec3(_838.x ? vec3(0.0).x : _311.x, _838.y ? vec3(0.0).y : _311.y, _838.z ? vec3(0.0).z : _311.z) + (_313 * min((_856 * _856) / (max(_849 * _849, 0.100000001490116119384765625) * ((_320 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _751 = _750;
            }
            _750 = _751;
            _753++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _888;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _881 = texture(texture5, pass_TEXCOORD1).xyz;
        _888 = surfaceGlow.xyz * (_881 * ((_881 * ((_881 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _888 = surfaceGlow.xyz;
    }
    vec3 _892 = (_750 + _888) * exposure;
    vec3 _930;
    if (isUnbounded != 0)
    {
        _930 = _892;
    }
    else
    {
        vec3 _929;
        do
        {
            float _905 = max(_892.x, max(_892.y, _892.z));
            if (_905 < 0.7599999904632568359375)
            {
                _929 = _892;
                break;
            }
            float _911 = 1.0 - (0.0576000027358531951904296875 / (_905 + (-0.519999980926513671875)));
            _929 = mix(mix(vec3(_911), (_892 * _911) / vec3(_905), vec3(1.0 / ((0.1500000059604644775390625 * (_905 - _911)) + 1.0))), mix(_892, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_892, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _892)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _930 = _929;
    }
    vec3 _1002;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1002 = _930;
            break;
        }
        vec3 _938 = pass_TEXCOORD0 - viewPos;
        vec2 _939 = _938.xz;
        float _944 = sqrt(dot(_939, _939) * dot(sunDirection.xz, sunDirection.xz));
        float _952;
        if (_944 > 9.9999997473787516355514526367188e-05)
        {
            _952 = clamp(dot(_939, sunDirection.xz) / _944, 0.0, 1.0);
        }
        else
        {
            _952 = 0.0;
        }
        float _974 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _979 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _980 = _979 - _974;
        float _994;
        if (abs(_980) > 0.001000000047497451305389404296875)
        {
            _994 = (exp(-_974) - exp(-_979)) / _980;
        }
        else
        {
            _994 = exp(-_974);
        }
        _1002 = mix(mix(fogColor, fogSunColor, vec3(_952)) + (fogGlow * pow(clamp(dot(normalize(_938), sunDirection), 0.0, 1.0), 12.0)), _930, vec3(exp(((-fogThickness) * length(_938)) * _994)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1002, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _194.w);
}
