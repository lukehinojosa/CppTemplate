// Made from lit_plain_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. c6a9e2e109972282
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
uniform vec4 cloudShadePlace;
uniform vec4 cloudShadeLook;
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
uniform sampler2D texture1;
uniform sampler2D texture3;
uniform sampler2D texture4;
uniform sampler2D texture2;
uniform sampler2D bakedMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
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
    vec4 _202 = texture(texture0, pass_TEXCOORD1);
    vec4 _206 = (_202 * colDiffuse) * pass_TEXCOORD2;
    float _207 = _206.w;
    if (_207 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _213 = _206.xyz;
    vec3 _218 = _213 * ((_213 * ((_213 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _223 = normalize(pass_TEXCOORD3);
    vec3 _227 = normalize(viewPos - pass_TEXCOORD0);
    float _240;
    if ((surfaceMaps & 1) != 0)
    {
        _240 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _240 = surfaceNumbers.x;
    }
    float _251;
    if ((surfaceMaps & 4) != 0)
    {
        _251 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _251 = surfaceNumbers.y;
    }
    float _261;
    if ((surfaceMaps & 8) != 0)
    {
        _261 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _261 = 1.0;
    }
    vec3 _313;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _276 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _277 = dFdx(pass_TEXCOORD0);
        vec2 _279 = dFdx(pass_TEXCOORD1);
        vec2 _280 = dFdy(pass_TEXCOORD1);
        vec3 _281 = cross(dFdy(pass_TEXCOORD0), _223);
        vec3 _282 = cross(_223, _277);
        vec3 _287 = (_281 * _279.x) + (_282 * _280.x);
        vec3 _292 = (_281 * _279.y) + (_282 * _280.y);
        float _301 = inversesqrt(max(max(dot(_287, _287), dot(_292, _292)), 9.9999996826552253889678874634872e-21)) * ((dot(_277, _281) < 0.0) ? (-1.0) : 1.0);
        _313 = normalize((((_287 * _301) * _276.x) - ((_292 * _301) * _276.y)) + (_223 * _276.z));
    }
    else
    {
        _313 = _223;
    }
    float _314 = clamp(_251, 0.07999999821186065673828125, 1.0);
    vec3 _315 = dFdx(_313);
    vec3 _316 = dFdy(_313);
    float _321 = _314 * _314;
    float _327 = sqrt(sqrt(clamp((_321 * _321) + min(0.25 * (dot(_315, _315) + dot(_316, _316)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _329 = _218 * (1.0 - _240);
    vec3 _331 = mix(vec3(0.039999999105930328369140625), _218, vec3(_240));
    vec3 _336 = normalize(sunDirection);
    float _337 = _327 * _327;
    float _338 = max(_337, 0.02999999932944774627685546875);
    vec3 _339 = _313 * _313;
    vec3 _363 = (((ambientCube[int(_313.x < 0.0)] * _339.x) + (ambientCube[(_313.y < 0.0) ? 3 : 2] * _339.y)) + (ambientCube[(_313.z < 0.0) ? 5 : 4] * _339.z)).xyz;
    float _411;
    vec3 _412;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _372 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _377 = _223 * _223;
        vec3 _405 = ((_372 * _372) * bakedRange) * clamp(_363 / max((((ambientCube[int(_223.x < 0.0)] * _377.x) + (ambientCube[(_223.y < 0.0) ? 3 : 2] * _377.y)) + (ambientCube[(_223.z < 0.0) ? 5 : 4] * _377.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _411 = clamp(dot(_405, vec3(0.333000004291534423828125)) / max(dot(_363, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _412 = _405;
    }
    else
    {
        _411 = 1.0;
        _412 = _363;
    }
    vec3 _414 = reflect(-_227, _313);
    vec4 _416 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _327) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _417 = _416.x;
    vec2 _427 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_417 * _417, exp2((-9.27999973297119140625) * max(dot(_313, _227), 0.001000000047497451305389404296875))) * _417) + _416.y)) + _416.zw;
    vec3 _486;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _445 = _414 * _414;
            _486 = (((ambientCube[int(_414.x < 0.0)] * _445.x) + (ambientCube[(_414.y < 0.0) ? 3 : 2] * _445.y)) + (ambientCube[(_414.z < 0.0) ? 5 : 4] * _445.z)).xyz;
            break;
        }
        float _474 = _414.y;
        _486 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_474, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _337, 0.0199999995529651641845703125 + _337, _474)));
        break;
    } while(false);
    vec3 _490 = ((_412 * _329) + ((_486 * _411) * ((_331 * _427.x) + vec3(_427.y * clamp(50.0 * _331.y, 0.0, 1.0))))) * _261;
    vec3 _813;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _500 = normalize(_336 + _227);
        vec3 _501 = cross(_313, _500);
        float _503 = clamp(dot(_336, _500), 0.0, 1.0);
        float _506 = clamp(dot(_313, _500), 0.0, 1.0) * _338;
        float _510 = _338 / (dot(_501, _501) + (_506 * _506));
        float _762;
        do
        {
            vec3 _531 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _532 = dFdx(_531);
            vec3 _533 = dFdy(_531);
            if (shadowsEnabled == 0)
            {
                _762 = 0.0;
                break;
            }
            float _539 = dot(_223, _336);
            if (_539 <= 0.0)
            {
                _762 = 1.0;
                break;
            }
            float _543 = _531.z;
            if (_543 > 1.0)
            {
                _762 = 0.0;
                break;
            }
            float _550 = 1.0 - (20.0 * shadowTexel);
            vec2 _554 = _531.xy - vec2(0.5);
            vec2 _559 = abs((_554 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _563 = max(_559.x, _559.y) * 2.0;
            bool _570;
            if (_563 >= _550)
            {
                _570 = shadowCount > 1;
            }
            else
            {
                _570 = false;
            }
            int _571 = int(_570);
            bool _572 = false;
            bool _573 = true;
            float _589;
            if (!_570)
            {
                _589 = _563;
            }
            else
            {
                vec2 _584 = abs((_554 * shadowAreas[1].x) + shadowAreas[1].yz);
                _589 = max(_584.x, _584.y) * 2.0;
            }
            if (_589 >= _550)
            {
                _762 = 0.0;
                break;
            }
            float _598 = _532.x;
            float _599 = _533.y;
            float _601 = _532.y;
            float _602 = _533.x;
            float _605 = _532.z;
            float _607 = _533.z;
            vec3 _637 = vec3(_532.xy * shadowAreas[_571].x, _605);
            vec3 _642 = vec3(_533.xy * shadowAreas[_571].x, _607);
            int _645 = 0;
            int _646 = 0;
            float _652 = shadowTexel * 0.75;
            float _653 = _543 - ((shadowTexelDepth / shadowAreas[_571].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_539 * _539, 1.0)) / _539, ((length(vec2((_605 * _599) - (_601 * _607), (_598 * _607) - (_605 * _602))) / max(abs((_598 * _599) - (_601 * _602)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _659 = abs(_637.xy) + abs(_642.xy);
            float _663 = max(max(_659.x, _659.y), 1.0000000116860974230803549289703e-07);
            float _666 = min(1.0, (10.0 * shadowTexel) / _663);
            float _667 = 0.560000002384185791015625 * _666;
            vec3 _668 = _637 * _667;
            float _669 = 0.189999997615814208984375 * _666;
            vec3 _670 = _637 * _669;
            vec3 _671 = _642 * _667;
            vec3 _672 = _642 * _669;
            float _674 = shadowTexel * (-0.75);
            vec3 _676 = (_670 + _671) + vec3(_674, _674, 0.0);
            vec2 _680 = vec2(float(_571 - 2 * (_571 / 2)), 0.0) + vec3(((_554 * shadowAreas[_571].x) + vec2(0.5)) + shadowAreas[_571].yz, _653).xy;
            vec3 _693 = (_668 - _672) + vec3(_652, _674, 0.0);
            vec3 _707 = (_672 - _668) + vec3(_674, _652, 0.0);
            vec3 _721 = (vec3(_652, _652, 0.0) - _670) - _671;
            float _734 = 2.5 * shadowTexel;
            float _745 = clamp(((((((textureLod(shadowMap, vec3((_680 + _676.xy) * shadowSpace, _653 + min(_676.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_680 + _693.xy) * shadowSpace, _653 + min(_693.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_680 + _707.xy) * shadowSpace, _653 + min(_707.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_680 + _721.xy) * shadowSpace, _653 + min(_721.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _734 / clamp(1.5 * _663, shadowTexel * 0.3125, _734), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _746 = 2;
            int _747 = 1;
            float _761;
            if ((_570 ? 2 : 1) < shadowCount)
            {
                _761 = 1.0 - _745;
            }
            else
            {
                _761 = (1.0 - _745) * clamp((_550 - _589) * 8.3333339691162109375, 0.0, 1.0);
            }
            _762 = _761;
            break;
        } while(false);
        float _809;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _809 = 1.0;
                break;
            }
            vec2 _786 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _788 = abs(_786 - vec2(0.5));
            _809 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _786, 0.0).x, clamp((0.5 - max(_788.x, _788.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _813 = _490 + (((sunColor * clamp(dot(_313, _336), 0.0, 1.0)) * (_329 + (_331 * min((_510 * _510) / (max(_503 * _503, 0.100000001490116119384765625) * ((_338 * 4.0) + 2.0)), 64.0)))) * ((1.0 - _762) * _809));
    }
    else
    {
        _813 = _490;
    }
    vec3 _815;
    _815 = _813;
    vec3 _816;
    int _818 = 0;
    for (;;)
    {
        bool _828;
        if (_818 < 32)
        {
            _828 = _818 < lightCount;
        }
        else
        {
            _828 = false;
        }
        if (_828)
        {
            vec3 _833 = lightPlace[_818].xyz - pass_TEXCOORD0;
            float _834 = dot(_833, _833);
            float _837 = lightPlace[_818].w * lightPlace[_818].w;
            if (_834 < _837)
            {
                int _848 = int(lightColor[_818].w);
                int _849 = _848 & 3;
                vec3 _862;
                if (_849 >= 2)
                {
                    _862 = _833 + (lightSide[_818].xyz * clamp((-dot(_833, lightSide[_818].xyz)) / max(dot(lightSide[_818].xyz, lightSide[_818].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _862 = _833;
                }
                float _863 = dot(_862, _862);
                vec3 _866 = _862 * inversesqrt(max(_863, 9.9999999747524270787835121154785e-07));
                float _867 = _834 / _837;
                float _870 = clamp(1.0 - (_867 * _867), 0.0, 1.0);
                float _876 = (_870 * _870) / max(_863, max(lightAim[_818].w * lightAim[_818].w, 0.00999999977648258209228515625));
                float _900;
                if (_849 == 1)
                {
                    float _888 = clamp((dot(-_866, lightAim[_818].xyz) - lightSide[_818].x) * lightSide[_818].y, 0.0, 1.0);
                    _900 = _876 * (_888 * _888);
                }
                else
                {
                    float _899;
                    if (_849 == 2)
                    {
                        _899 = _876 * clamp(-dot(_866, lightAim[_818].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _899 = _876;
                    }
                    _900 = _899;
                }
                bvec3 _903 = bvec3((_848 & 64) != 0);
                vec3 _911 = normalize(_866 + _227);
                vec3 _912 = cross(_313, _911);
                float _914 = clamp(dot(_866, _911), 0.0, 1.0);
                float _917 = clamp(dot(_313, _911), 0.0, 1.0) * _338;
                float _921 = _338 / (dot(_912, _912) + (_917 * _917));
                _816 = _815 + ((min(lightColor[_818].xyz * _900, vec3(1000.0)) * clamp(dot(_313, _866), 0.0, 1.0)) * (vec3(_903.x ? vec3(0.0).x : _329.x, _903.y ? vec3(0.0).y : _329.y, _903.z ? vec3(0.0).z : _329.z) + (_331 * min((_921 * _921) / (max(_914 * _914, 0.100000001490116119384765625) * ((_338 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _816 = _815;
            }
            _815 = _816;
            _818++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _953;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _946 = texture(texture5, pass_TEXCOORD1).xyz;
        _953 = surfaceGlow.xyz * (_946 * ((_946 * ((_946 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _953 = surfaceGlow.xyz;
    }
    vec3 _957 = (_815 + _953) * exposure;
    vec3 _1030;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1030 = _957;
            break;
        }
        vec3 _965 = pass_TEXCOORD0 - viewPos;
        float _967 = max(length(_965), 0.001000000047497451305389404296875);
        float _969 = dot(_965, sunDirection) / _967;
        float _972 = airAhead * airAhead;
        float _978 = inversesqrt(max((1.0 + _972) - ((2.0 * airAhead) * _969), 9.9999997473787516355514526367188e-05));
        float _1007 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1010 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1011 = _1010 - _1007;
        float _1025;
        if (abs(_1011) > 0.001000000047497451305389404296875)
        {
            _1025 = (exp(-_1007) - exp(-_1010)) / _1011;
        }
        else
        {
            _1025 = exp(-_1007);
        }
        _1030 = mix(((airEven * (1.0 + (_969 * _969))) + (airForward * ((((1.0 - _972) * _978) * _978) * _978))) + airAround, _957, exp((-airHides) * (_967 * _1025)));
        break;
    } while(false);
    vec3 _1068;
    if (isUnbounded != 0)
    {
        _1068 = _1030;
    }
    else
    {
        vec3 _1067;
        do
        {
            float _1043 = max(_1030.x, max(_1030.y, _1030.z));
            if (_1043 < 0.7599999904632568359375)
            {
                _1067 = _1030;
                break;
            }
            float _1049 = 1.0 - (0.0576000027358531951904296875 / (_1043 + (-0.519999980926513671875)));
            _1067 = mix(mix(vec3(_1049), (_1030 * _1049) / vec3(_1043), vec3(1.0 / ((0.1500000059604644775390625 * (_1043 - _1049)) + 1.0))), mix(_1030, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1030, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1030)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1068 = _1067;
    }
    vec3 _1140;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1140 = _1068;
            break;
        }
        vec3 _1076 = pass_TEXCOORD0 - viewPos;
        vec2 _1077 = _1076.xz;
        float _1082 = sqrt(dot(_1077, _1077) * dot(sunDirection.xz, sunDirection.xz));
        float _1090;
        if (_1082 > 9.9999997473787516355514526367188e-05)
        {
            _1090 = clamp(dot(_1077, sunDirection.xz) / _1082, 0.0, 1.0);
        }
        else
        {
            _1090 = 0.0;
        }
        float _1117 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1120 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1121 = _1120 - _1117;
        float _1135;
        if (abs(_1121) > 0.001000000047497451305389404296875)
        {
            _1135 = (exp(-_1117) - exp(-_1120)) / _1121;
        }
        else
        {
            _1135 = exp(-_1117);
        }
        _1140 = mix(mix(fogColor, fogSunColor, vec3(_1090)) + (fogGlow * pow(clamp(dot(normalize(_1076), sunDirection), 0.0, 1.0), 12.0)), _1068, vec3(exp(((-fogThickness) * length(_1076)) * _1135)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1140, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _207);
}
