// Made from lit_plain_rooms_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. a840ef1a40397d7e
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
    float _206 = _205.w;
    if (_206 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _212 = _205.xyz;
    vec3 _217 = _212 * ((_212 * ((_212 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _222 = normalize(pass_TEXCOORD3);
    vec3 _226 = normalize(viewPos - pass_TEXCOORD0);
    float _239;
    if ((surfaceMaps & 1) != 0)
    {
        _239 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _239 = surfaceNumbers.x;
    }
    float _250;
    if ((surfaceMaps & 4) != 0)
    {
        _250 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _250 = surfaceNumbers.y;
    }
    float _260;
    if ((surfaceMaps & 8) != 0)
    {
        _260 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _260 = 1.0;
    }
    vec3 _312;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _275 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _276 = dFdx(pass_TEXCOORD0);
        vec2 _278 = dFdx(pass_TEXCOORD1);
        vec2 _279 = dFdy(pass_TEXCOORD1);
        vec3 _280 = cross(dFdy(pass_TEXCOORD0), _222);
        vec3 _281 = cross(_222, _276);
        vec3 _286 = (_280 * _278.x) + (_281 * _279.x);
        vec3 _291 = (_280 * _278.y) + (_281 * _279.y);
        float _300 = inversesqrt(max(max(dot(_286, _286), dot(_291, _291)), 9.9999996826552253889678874634872e-21)) * ((dot(_276, _280) < 0.0) ? (-1.0) : 1.0);
        _312 = normalize((((_286 * _300) * _275.x) - ((_291 * _300) * _275.y)) + (_222 * _275.z));
    }
    else
    {
        _312 = _222;
    }
    float _313 = clamp(_250, 0.07999999821186065673828125, 1.0);
    vec3 _314 = dFdx(_312);
    vec3 _315 = dFdy(_312);
    float _320 = _313 * _313;
    float _326 = sqrt(sqrt(clamp((_320 * _320) + min(0.25 * (dot(_314, _314) + dot(_315, _315)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _328 = _217 * (1.0 - _239);
    vec3 _330 = mix(vec3(0.039999999105930328369140625), _217, vec3(_239));
    vec3 _335 = normalize(sunDirection);
    float _336 = _326 * _326;
    float _337 = max(_336, 0.02999999932944774627685546875);
    vec3 _338 = _312 * _312;
    vec3 _362 = (((ambientCube[int(_312.x < 0.0)] * _338.x) + (ambientCube[(_312.y < 0.0) ? 3 : 2] * _338.y)) + (ambientCube[(_312.z < 0.0) ? 5 : 4] * _338.z)).xyz;
    float _410;
    vec3 _411;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _371 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _376 = _222 * _222;
        vec3 _404 = ((_371 * _371) * bakedRange) * clamp(_362 / max((((ambientCube[int(_222.x < 0.0)] * _376.x) + (ambientCube[(_222.y < 0.0) ? 3 : 2] * _376.y)) + (ambientCube[(_222.z < 0.0) ? 5 : 4] * _376.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _410 = clamp(dot(_404, vec3(0.333000004291534423828125)) / max(dot(_362, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _411 = _404;
    }
    else
    {
        _410 = 1.0;
        _411 = _362;
    }
    vec3 _413 = reflect(-_226, _312);
    vec4 _415 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _326) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _416 = _415.x;
    vec2 _426 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_416 * _416, exp2((-9.27999973297119140625) * max(dot(_312, _226), 0.001000000047497451305389404296875))) * _416) + _415.y)) + _415.zw;
    vec3 _634;
    do
    {
        vec3 _581;
        bool _582;
        int _440 = 0;
        for (;;)
        {
            bool _451;
            if (_440 < 4)
            {
                _451 = _440 < roomCount;
            }
            else
            {
                _451 = false;
            }
            if (_451)
            {
                bool _467;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_440].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _467 = all(lessThan(pass_TEXCOORD0, roomHigh[_440].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _467 = false;
                }
                if (_467)
                {
                    float _474 = _413.x;
                    float _481;
                    if (_474 < 0.0)
                    {
                        _481 = min(_474, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _481 = max(_474, 9.9999997473787516355514526367188e-06);
                    }
                    float _482 = _413.y;
                    float _489;
                    if (_482 < 0.0)
                    {
                        _489 = min(_482, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _489 = max(_482, 9.9999997473787516355514526367188e-06);
                    }
                    float _490 = _413.z;
                    float _497;
                    if (_490 < 0.0)
                    {
                        _497 = min(_490, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _497 = max(_490, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _498 = vec3(_481, _489, _497);
                    vec3 _506 = max((roomLow[_440].xyz - pass_TEXCOORD0) / _498, (roomHigh[_440].xyz - pass_TEXCOORD0) / _498);
                    vec3 _519 = normalize((pass_TEXCOORD0 + (_498 * max(min(_506.x, min(_506.y, _506.z)), 0.0))) - roomPlace[_440].xyz);
                    float _523 = exp2(-floor((clamp((_326 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _529 = reflectionSize * _523;
                    vec3 _539 = _519 / vec3((abs(_519.x) + abs(_519.y)) + abs(_519.z));
                    vec2 _557;
                    if (_539.y >= 0.0)
                    {
                        _557 = _539.xz;
                    }
                    else
                    {
                        _557 = (vec2(1.0) - abs(_539.zx)) * vec2((_539.x < 0.0) ? (-1.0) : 1.0, (_539.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _581 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _523), float(_440)) + ((((((_557 * 0.5) + vec2(0.5)) * (_529 - 2.0)) + vec2(1.0)) / vec2(_529)) * _523)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _410, clamp(_326 * 2.0, 0.0, 1.0));
                    _582 = true;
                    break;
                }
                _440++;
                continue;
            }
            else
            {
                _581 = _183;
                _582 = false;
                break;
            }
        }
        if (_582)
        {
            _634 = _581;
            break;
        }
        vec3 _632;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _591 = _413 * _413;
                _632 = (((ambientCube[int(_413.x < 0.0)] * _591.x) + (ambientCube[(_413.y < 0.0) ? 3 : 2] * _591.y)) + (ambientCube[(_413.z < 0.0) ? 5 : 4] * _591.z)).xyz;
                break;
            }
            float _620 = _413.y;
            _632 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_620, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _336, 0.0199999995529651641845703125 + _336, _620)));
            break;
        } while(false);
        _634 = _632 * _410;
        break;
    } while(false);
    vec3 _637 = ((_411 * _328) + (_634 * ((_330 * _426.x) + vec3(_426.y * clamp(50.0 * _330.y, 0.0, 1.0))))) * _260;
    vec3 _814;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _647 = normalize(_335 + _226);
        vec3 _648 = cross(_312, _647);
        float _650 = clamp(dot(_335, _647), 0.0, 1.0);
        float _653 = clamp(dot(_312, _647), 0.0, 1.0) * _337;
        float _657 = _337 / (dot(_648, _648) + (_653 * _653));
        float _810;
        do
        {
            vec3 _678 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _679 = dFdx(_678);
            vec3 _680 = dFdy(_678);
            if (shadowsEnabled == 0)
            {
                _810 = 0.0;
                break;
            }
            float _686 = dot(_222, _335);
            if (_686 <= 0.0)
            {
                _810 = 1.0;
                break;
            }
            float _690 = _678.z;
            bool _697;
            if (_690 <= 1.0)
            {
                _697 = any(lessThan(_678.xy, vec2(0.0)));
            }
            else
            {
                _697 = true;
            }
            bool _704;
            if (!_697)
            {
                _704 = any(greaterThan(_678.xy, vec2(1.0)));
            }
            else
            {
                _704 = true;
            }
            if (_704)
            {
                _810 = 0.0;
                break;
            }
            float _718 = _690 - (shadowTexelDepth * (1.0 + (2.5 * min(sqrt(1.0 - min(_686 * _686, 1.0)) / _686, 8.0))));
            float _721 = shadowTexel * 0.75;
            vec2 _729 = abs(_679.xy) + abs(_680.xy);
            float _733 = max(max(_729.x, _729.y), 1.0000000116860974230803549289703e-07);
            float _736 = min(1.0, (10.0 * shadowTexel) / _733);
            float _737 = 0.560000002384185791015625 * _736;
            vec3 _738 = _679 * _737;
            float _739 = 0.189999997615814208984375 * _736;
            vec3 _740 = _679 * _739;
            vec3 _741 = _680 * _737;
            vec3 _742 = _680 * _739;
            float _744 = shadowTexel * (-0.75);
            vec3 _746 = (_740 + _741) + vec3(_744, _744, 0.0);
            vec2 _749 = vec3(_678.xy, _718).xy;
            vec3 _759 = (_738 - _742) + vec3(_721, _744, 0.0);
            vec3 _772 = (_742 - _738) + vec3(_744, _721, 0.0);
            vec3 _785 = (vec3(_721, _721, 0.0) - _740) - _741;
            float _797 = 2.5 * shadowTexel;
            _810 = 1.0 - clamp(((((((texture(shadowMap, vec3(_749 + _746.xy, _718 + min(_746.z, 0.0))) + texture(shadowMap, vec3(_749 + _759.xy, _718 + min(_759.z, 0.0)))) + texture(shadowMap, vec3(_749 + _772.xy, _718 + min(_772.z, 0.0)))) + texture(shadowMap, vec3(_749 + _785.xy, _718 + min(_785.z, 0.0)))) * 0.25) - 0.5) * mix(1.0, _797 / clamp(1.5 * _733, shadowTexel * 0.3125, _797), shadowSharpness)) + 0.5, 0.0, 1.0);
            break;
        } while(false);
        _814 = _637 + (((sunColor * clamp(dot(_312, _335), 0.0, 1.0)) * (_328 + (_330 * min((_657 * _657) / (max(_650 * _650, 0.100000001490116119384765625) * ((_337 * 4.0) + 2.0)), 64.0)))) * (1.0 - _810));
    }
    else
    {
        _814 = _637;
    }
    vec3 _816;
    _816 = _814;
    vec3 _817;
    int _819 = 0;
    for (;;)
    {
        bool _829;
        if (_819 < 32)
        {
            _829 = _819 < lightCount;
        }
        else
        {
            _829 = false;
        }
        if (_829)
        {
            vec3 _834 = lightPlace[_819].xyz - pass_TEXCOORD0;
            float _835 = dot(_834, _834);
            float _838 = lightPlace[_819].w * lightPlace[_819].w;
            if (_835 < _838)
            {
                int _849 = int(lightColor[_819].w);
                int _850 = _849 & 3;
                vec3 _863;
                if (_850 >= 2)
                {
                    _863 = _834 + (lightSide[_819].xyz * clamp((-dot(_834, lightSide[_819].xyz)) / max(dot(lightSide[_819].xyz, lightSide[_819].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _863 = _834;
                }
                float _864 = dot(_863, _863);
                vec3 _867 = _863 * inversesqrt(max(_864, 9.9999999747524270787835121154785e-07));
                float _868 = _835 / _838;
                float _871 = clamp(1.0 - (_868 * _868), 0.0, 1.0);
                float _877 = (_871 * _871) / max(_864, max(lightAim[_819].w * lightAim[_819].w, 0.00999999977648258209228515625));
                float _901;
                if (_850 == 1)
                {
                    float _889 = clamp((dot(-_867, lightAim[_819].xyz) - lightSide[_819].x) * lightSide[_819].y, 0.0, 1.0);
                    _901 = _877 * (_889 * _889);
                }
                else
                {
                    float _900;
                    if (_850 == 2)
                    {
                        _900 = _877 * clamp(-dot(_867, lightAim[_819].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _900 = _877;
                    }
                    _901 = _900;
                }
                bvec3 _904 = bvec3((_849 & 64) != 0);
                vec3 _912 = normalize(_867 + _226);
                vec3 _913 = cross(_312, _912);
                float _915 = clamp(dot(_867, _912), 0.0, 1.0);
                float _918 = clamp(dot(_312, _912), 0.0, 1.0) * _337;
                float _922 = _337 / (dot(_913, _913) + (_918 * _918));
                _817 = _816 + ((min(lightColor[_819].xyz * _901, vec3(1000.0)) * clamp(dot(_312, _867), 0.0, 1.0)) * (vec3(_904.x ? vec3(0.0).x : _328.x, _904.y ? vec3(0.0).y : _328.y, _904.z ? vec3(0.0).z : _328.z) + (_330 * min((_922 * _922) / (max(_915 * _915, 0.100000001490116119384765625) * ((_337 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _817 = _816;
            }
            _816 = _817;
            _819++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _954;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _947 = texture(texture5, pass_TEXCOORD1).xyz;
        _954 = surfaceGlow.xyz * (_947 * ((_947 * ((_947 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _954 = surfaceGlow.xyz;
    }
    vec3 _958 = (_816 + _954) * exposure;
    vec3 _996;
    if (isUnbounded != 0)
    {
        _996 = _958;
    }
    else
    {
        vec3 _995;
        do
        {
            float _971 = max(_958.x, max(_958.y, _958.z));
            if (_971 < 0.7599999904632568359375)
            {
                _995 = _958;
                break;
            }
            float _977 = 1.0 - (0.0576000027358531951904296875 / (_971 + (-0.519999980926513671875)));
            _995 = mix(mix(vec3(_977), (_958 * _977) / vec3(_971), vec3(1.0 / ((0.1500000059604644775390625 * (_971 - _977)) + 1.0))), mix(_958, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_958, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _958)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _996 = _995;
    }
    vec3 _1068;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1068 = _996;
            break;
        }
        vec3 _1004 = pass_TEXCOORD0 - viewPos;
        vec2 _1005 = _1004.xz;
        float _1010 = sqrt(dot(_1005, _1005) * dot(sunDirection.xz, sunDirection.xz));
        float _1018;
        if (_1010 > 9.9999997473787516355514526367188e-05)
        {
            _1018 = clamp(dot(_1005, sunDirection.xz) / _1010, 0.0, 1.0);
        }
        else
        {
            _1018 = 0.0;
        }
        float _1040 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1045 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1046 = _1045 - _1040;
        float _1060;
        if (abs(_1046) > 0.001000000047497451305389404296875)
        {
            _1060 = (exp(-_1040) - exp(-_1045)) / _1046;
        }
        else
        {
            _1060 = exp(-_1040);
        }
        _1068 = mix(mix(fogColor, fogSunColor, vec3(_1018)) + (fogGlow * pow(clamp(dot(normalize(_1004), sunDirection), 0.0, 1.0), 12.0)), _996, vec3(exp(((-fogThickness) * length(_1004)) * _1060)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1068, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _206);
}
