// Made from lit_plain_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 79d95fa62b299c94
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
    float _195 = _194.w;
    if (_195 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _201 = _194.xyz;
    vec3 _206 = _201 * ((_201 * ((_201 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _211 = normalize(pass_TEXCOORD3);
    vec3 _215 = normalize(viewPos - pass_TEXCOORD0);
    float _228;
    if ((surfaceMaps & 1) != 0)
    {
        _228 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _228 = surfaceNumbers.x;
    }
    float _239;
    if ((surfaceMaps & 4) != 0)
    {
        _239 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _239 = surfaceNumbers.y;
    }
    float _249;
    if ((surfaceMaps & 8) != 0)
    {
        _249 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _249 = 1.0;
    }
    vec3 _301;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _264 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _265 = dFdx(pass_TEXCOORD0);
        vec2 _267 = dFdx(pass_TEXCOORD1);
        vec2 _268 = dFdy(pass_TEXCOORD1);
        vec3 _269 = cross(dFdy(pass_TEXCOORD0), _211);
        vec3 _270 = cross(_211, _265);
        vec3 _275 = (_269 * _267.x) + (_270 * _268.x);
        vec3 _280 = (_269 * _267.y) + (_270 * _268.y);
        float _289 = inversesqrt(max(max(dot(_275, _275), dot(_280, _280)), 9.9999996826552253889678874634872e-21)) * ((dot(_265, _269) < 0.0) ? (-1.0) : 1.0);
        _301 = normalize((((_275 * _289) * _264.x) - ((_280 * _289) * _264.y)) + (_211 * _264.z));
    }
    else
    {
        _301 = _211;
    }
    float _302 = clamp(_239, 0.07999999821186065673828125, 1.0);
    vec3 _303 = dFdx(_301);
    vec3 _304 = dFdy(_301);
    float _309 = _302 * _302;
    float _315 = sqrt(sqrt(clamp((_309 * _309) + min(0.25 * (dot(_303, _303) + dot(_304, _304)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _317 = _206 * (1.0 - _228);
    vec3 _319 = mix(vec3(0.039999999105930328369140625), _206, vec3(_228));
    vec3 _324 = normalize(sunDirection);
    float _325 = _315 * _315;
    float _326 = max(_325, 0.02999999932944774627685546875);
    vec3 _327 = _301 * _301;
    vec3 _351 = (((ambientCube[int(_301.x < 0.0)] * _327.x) + (ambientCube[(_301.y < 0.0) ? 3 : 2] * _327.y)) + (ambientCube[(_301.z < 0.0) ? 5 : 4] * _327.z)).xyz;
    float _399;
    vec3 _400;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _360 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _365 = _211 * _211;
        vec3 _393 = ((_360 * _360) * bakedRange) * clamp(_351 / max((((ambientCube[int(_211.x < 0.0)] * _365.x) + (ambientCube[(_211.y < 0.0) ? 3 : 2] * _365.y)) + (ambientCube[(_211.z < 0.0) ? 5 : 4] * _365.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _399 = clamp(dot(_393, vec3(0.333000004291534423828125)) / max(dot(_351, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _400 = _393;
    }
    else
    {
        _399 = 1.0;
        _400 = _351;
    }
    vec3 _402 = reflect(-_215, _301);
    vec4 _404 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _315) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _405 = _404.x;
    vec2 _415 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_405 * _405, exp2((-9.27999973297119140625) * max(dot(_301, _215), 0.001000000047497451305389404296875))) * _405) + _404.y)) + _404.zw;
    vec3 _474;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _433 = _402 * _402;
            _474 = (((ambientCube[int(_402.x < 0.0)] * _433.x) + (ambientCube[(_402.y < 0.0) ? 3 : 2] * _433.y)) + (ambientCube[(_402.z < 0.0) ? 5 : 4] * _433.z)).xyz;
            break;
        }
        float _462 = _402.y;
        _474 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_462, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _325, 0.0199999995529651641845703125 + _325, _462)));
        break;
    } while(false);
    vec3 _478 = ((_400 * _317) + ((_474 * _399) * ((_319 * _415.x) + vec3(_415.y * clamp(50.0 * _319.y, 0.0, 1.0))))) * _249;
    vec3 _754;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _488 = normalize(_324 + _215);
        vec3 _489 = cross(_301, _488);
        float _491 = clamp(dot(_324, _488), 0.0, 1.0);
        float _494 = clamp(dot(_301, _488), 0.0, 1.0) * _326;
        float _498 = _326 / (dot(_489, _489) + (_494 * _494));
        float _750;
        do
        {
            vec3 _519 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _520 = dFdx(_519);
            vec3 _521 = dFdy(_519);
            if (shadowsEnabled == 0)
            {
                _750 = 0.0;
                break;
            }
            float _527 = dot(_211, _324);
            if (_527 <= 0.0)
            {
                _750 = 1.0;
                break;
            }
            float _531 = _519.z;
            if (_531 > 1.0)
            {
                _750 = 0.0;
                break;
            }
            float _538 = 1.0 - (20.0 * shadowTexel);
            vec2 _542 = _519.xy - vec2(0.5);
            vec2 _547 = abs((_542 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _551 = max(_547.x, _547.y) * 2.0;
            bool _558;
            if (_551 >= _538)
            {
                _558 = shadowCount > 1;
            }
            else
            {
                _558 = false;
            }
            int _559 = int(_558);
            bool _560 = false;
            bool _561 = true;
            float _577;
            if (!_558)
            {
                _577 = _551;
            }
            else
            {
                vec2 _572 = abs((_542 * shadowAreas[1].x) + shadowAreas[1].yz);
                _577 = max(_572.x, _572.y) * 2.0;
            }
            if (_577 >= _538)
            {
                _750 = 0.0;
                break;
            }
            float _586 = _520.x;
            float _587 = _521.y;
            float _589 = _520.y;
            float _590 = _521.x;
            float _593 = _520.z;
            float _595 = _521.z;
            vec3 _625 = vec3(_520.xy * shadowAreas[_559].x, _593);
            vec3 _630 = vec3(_521.xy * shadowAreas[_559].x, _595);
            int _633 = 0;
            int _634 = 0;
            float _640 = shadowTexel * 0.75;
            float _641 = _531 - ((shadowTexelDepth / shadowAreas[_559].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_527 * _527, 1.0)) / _527, ((length(vec2((_593 * _587) - (_589 * _595), (_586 * _595) - (_593 * _590))) / max(abs((_586 * _587) - (_589 * _590)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _647 = abs(_625.xy) + abs(_630.xy);
            float _651 = max(max(_647.x, _647.y), 1.0000000116860974230803549289703e-07);
            float _654 = min(1.0, (10.0 * shadowTexel) / _651);
            float _655 = 0.560000002384185791015625 * _654;
            vec3 _656 = _625 * _655;
            float _657 = 0.189999997615814208984375 * _654;
            vec3 _658 = _625 * _657;
            vec3 _659 = _630 * _655;
            vec3 _660 = _630 * _657;
            float _662 = shadowTexel * (-0.75);
            vec3 _664 = (_658 + _659) + vec3(_662, _662, 0.0);
            vec2 _668 = vec2(float(_559 - 2 * (_559 / 2)), 0.0) + vec3(((_542 * shadowAreas[_559].x) + vec2(0.5)) + shadowAreas[_559].yz, _641).xy;
            vec3 _681 = (_656 - _660) + vec3(_640, _662, 0.0);
            vec3 _695 = (_660 - _656) + vec3(_662, _640, 0.0);
            vec3 _709 = (vec3(_640, _640, 0.0) - _658) - _659;
            float _722 = 2.5 * shadowTexel;
            float _733 = clamp(((((((textureLod(shadowMap, vec3((_668 + _664.xy) * shadowSpace, _641 + min(_664.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_668 + _681.xy) * shadowSpace, _641 + min(_681.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_668 + _695.xy) * shadowSpace, _641 + min(_695.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_668 + _709.xy) * shadowSpace, _641 + min(_709.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _722 / clamp(1.5 * _651, shadowTexel * 0.3125, _722), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _734 = 2;
            int _735 = 1;
            float _749;
            if ((_558 ? 2 : 1) < shadowCount)
            {
                _749 = 1.0 - _733;
            }
            else
            {
                _749 = (1.0 - _733) * clamp((_538 - _577) * 8.3333339691162109375, 0.0, 1.0);
            }
            _750 = _749;
            break;
        } while(false);
        _754 = _478 + (((sunColor * clamp(dot(_301, _324), 0.0, 1.0)) * (_317 + (_319 * min((_498 * _498) / (max(_491 * _491, 0.100000001490116119384765625) * ((_326 * 4.0) + 2.0)), 64.0)))) * (1.0 - _750));
    }
    else
    {
        _754 = _478;
    }
    vec3 _756;
    _756 = _754;
    vec3 _757;
    int _759 = 0;
    for (;;)
    {
        bool _769;
        if (_759 < 32)
        {
            _769 = _759 < lightCount;
        }
        else
        {
            _769 = false;
        }
        if (_769)
        {
            vec3 _774 = lightPlace[_759].xyz - pass_TEXCOORD0;
            float _775 = dot(_774, _774);
            float _778 = lightPlace[_759].w * lightPlace[_759].w;
            if (_775 < _778)
            {
                int _789 = int(lightColor[_759].w);
                int _790 = _789 & 3;
                vec3 _803;
                if (_790 >= 2)
                {
                    _803 = _774 + (lightSide[_759].xyz * clamp((-dot(_774, lightSide[_759].xyz)) / max(dot(lightSide[_759].xyz, lightSide[_759].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _803 = _774;
                }
                float _804 = dot(_803, _803);
                vec3 _807 = _803 * inversesqrt(max(_804, 9.9999999747524270787835121154785e-07));
                float _808 = _775 / _778;
                float _811 = clamp(1.0 - (_808 * _808), 0.0, 1.0);
                float _817 = (_811 * _811) / max(_804, max(lightAim[_759].w * lightAim[_759].w, 0.00999999977648258209228515625));
                float _841;
                if (_790 == 1)
                {
                    float _829 = clamp((dot(-_807, lightAim[_759].xyz) - lightSide[_759].x) * lightSide[_759].y, 0.0, 1.0);
                    _841 = _817 * (_829 * _829);
                }
                else
                {
                    float _840;
                    if (_790 == 2)
                    {
                        _840 = _817 * clamp(-dot(_807, lightAim[_759].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _840 = _817;
                    }
                    _841 = _840;
                }
                bvec3 _844 = bvec3((_789 & 64) != 0);
                vec3 _852 = normalize(_807 + _215);
                vec3 _853 = cross(_301, _852);
                float _855 = clamp(dot(_807, _852), 0.0, 1.0);
                float _858 = clamp(dot(_301, _852), 0.0, 1.0) * _326;
                float _862 = _326 / (dot(_853, _853) + (_858 * _858));
                _757 = _756 + ((min(lightColor[_759].xyz * _841, vec3(1000.0)) * clamp(dot(_301, _807), 0.0, 1.0)) * (vec3(_844.x ? vec3(0.0).x : _317.x, _844.y ? vec3(0.0).y : _317.y, _844.z ? vec3(0.0).z : _317.z) + (_319 * min((_862 * _862) / (max(_855 * _855, 0.100000001490116119384765625) * ((_326 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _757 = _756;
            }
            _756 = _757;
            _759++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _894;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _887 = texture(texture5, pass_TEXCOORD1).xyz;
        _894 = surfaceGlow.xyz * (_887 * ((_887 * ((_887 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _894 = surfaceGlow.xyz;
    }
    vec3 _898 = (_756 + _894) * exposure;
    vec3 _936;
    if (isUnbounded != 0)
    {
        _936 = _898;
    }
    else
    {
        vec3 _935;
        do
        {
            float _911 = max(_898.x, max(_898.y, _898.z));
            if (_911 < 0.7599999904632568359375)
            {
                _935 = _898;
                break;
            }
            float _917 = 1.0 - (0.0576000027358531951904296875 / (_911 + (-0.519999980926513671875)));
            _935 = mix(mix(vec3(_917), (_898 * _917) / vec3(_911), vec3(1.0 / ((0.1500000059604644775390625 * (_911 - _917)) + 1.0))), mix(_898, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_898, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _898)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _936 = _935;
    }
    vec3 _1008;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1008 = _936;
            break;
        }
        vec3 _944 = pass_TEXCOORD0 - viewPos;
        vec2 _945 = _944.xz;
        float _950 = sqrt(dot(_945, _945) * dot(sunDirection.xz, sunDirection.xz));
        float _958;
        if (_950 > 9.9999997473787516355514526367188e-05)
        {
            _958 = clamp(dot(_945, sunDirection.xz) / _950, 0.0, 1.0);
        }
        else
        {
            _958 = 0.0;
        }
        float _980 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _985 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _986 = _985 - _980;
        float _1000;
        if (abs(_986) > 0.001000000047497451305389404296875)
        {
            _1000 = (exp(-_980) - exp(-_985)) / _986;
        }
        else
        {
            _1000 = exp(-_980);
        }
        _1008 = mix(mix(fogColor, fogSunColor, vec3(_958)) + (fogGlow * pow(clamp(dot(normalize(_944), sunDirection), 0.0, 1.0), 12.0)), _936, vec3(exp(((-fogThickness) * length(_944)) * _1000)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1008, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _195);
}
