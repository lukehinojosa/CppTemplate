// Made from lit_plain_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 3458f75c7c0c6513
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
INSIDE in vec4 pass_TEXCOORD2;
INSIDE in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _208 = texture(texture0, pass_TEXCOORD1);
    vec4 _213 = (_208 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _214 = _213.w;
    if (_214 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _220 = _213.xyz;
    vec3 _225 = _220 * ((_220 * ((_220 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _230 = normalize(pass_TEXCOORD3);
    vec3 _234 = normalize(viewPos - pass_TEXCOORD0);
    float _247;
    if ((surfaceMaps & 1) != 0)
    {
        _247 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _247 = surfaceNumbers.x;
    }
    float _258;
    if ((surfaceMaps & 4) != 0)
    {
        _258 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _258 = surfaceNumbers.y;
    }
    float _268;
    if ((surfaceMaps & 8) != 0)
    {
        _268 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _268 = 1.0;
    }
    vec3 _320;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _283 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _284 = dFdx(pass_TEXCOORD0);
        vec2 _286 = dFdx(pass_TEXCOORD1);
        vec2 _287 = dFdy(pass_TEXCOORD1);
        vec3 _288 = cross(dFdy(pass_TEXCOORD0), _230);
        vec3 _289 = cross(_230, _284);
        vec3 _294 = (_288 * _286.x) + (_289 * _287.x);
        vec3 _299 = (_288 * _286.y) + (_289 * _287.y);
        float _308 = inversesqrt(max(max(dot(_294, _294), dot(_299, _299)), 9.9999996826552253889678874634872e-21)) * ((dot(_284, _288) < 0.0) ? (-1.0) : 1.0);
        _320 = normalize((((_294 * _308) * _283.x) - ((_299 * _308) * _283.y)) + (_230 * _283.z));
    }
    else
    {
        _320 = _230;
    }
    float _321 = clamp(_258, 0.07999999821186065673828125, 1.0);
    vec3 _322 = dFdx(_320);
    vec3 _323 = dFdy(_320);
    float _328 = _321 * _321;
    float _334 = sqrt(sqrt(clamp((_328 * _328) + min(0.25 * (dot(_322, _322) + dot(_323, _323)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _336 = _225 * (1.0 - _247);
    vec3 _338 = mix(vec3(0.039999999105930328369140625), _225, vec3(_247));
    vec3 _343 = normalize(sunDirection);
    float _344 = _334 * _334;
    float _345 = max(_344, 0.02999999932944774627685546875);
    vec3 _346 = _320 * _320;
    vec3 _370 = (((ambientCube[int(_320.x < 0.0)] * _346.x) + (ambientCube[(_320.y < 0.0) ? 3 : 2] * _346.y)) + (ambientCube[(_320.z < 0.0) ? 5 : 4] * _346.z)).xyz;
    float _418;
    vec3 _419;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _379 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _384 = _230 * _230;
        vec3 _412 = ((_379 * _379) * bakedRange) * clamp(_370 / max((((ambientCube[int(_230.x < 0.0)] * _384.x) + (ambientCube[(_230.y < 0.0) ? 3 : 2] * _384.y)) + (ambientCube[(_230.z < 0.0) ? 5 : 4] * _384.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _418 = clamp(dot(_412, vec3(0.333000004291534423828125)) / max(dot(_370, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _419 = _412;
    }
    else
    {
        _418 = 1.0;
        _419 = _370;
    }
    vec3 _421 = reflect(-_234, _320);
    vec4 _423 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _334) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _424 = _423.x;
    vec2 _434 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_424 * _424, exp2((-9.27999973297119140625) * max(dot(_320, _234), 0.001000000047497451305389404296875))) * _424) + _423.y)) + _423.zw;
    vec3 _493;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _452 = _421 * _421;
            _493 = (((ambientCube[int(_421.x < 0.0)] * _452.x) + (ambientCube[(_421.y < 0.0) ? 3 : 2] * _452.y)) + (ambientCube[(_421.z < 0.0) ? 5 : 4] * _452.z)).xyz;
            break;
        }
        float _481 = _421.y;
        _493 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_481, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _344, 0.0199999995529651641845703125 + _344, _481)));
        break;
    } while(false);
    vec3 _497 = ((_419 * _336) + ((_493 * _418) * ((_338 * _434.x) + vec3(_434.y * clamp(50.0 * _338.y, 0.0, 1.0))))) * _268;
    vec3 _820;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _743;
        do
        {
            vec3 _512 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _513 = dFdx(_512);
            vec3 _514 = dFdy(_512);
            if (shadowsEnabled == 0)
            {
                _743 = 0.0;
                break;
            }
            float _520 = dot(_230, _343);
            if (_520 <= 0.0)
            {
                _743 = 1.0;
                break;
            }
            float _524 = _512.z;
            if (_524 > 1.0)
            {
                _743 = 0.0;
                break;
            }
            float _531 = 1.0 - (32.0 * shadowTexel);
            vec2 _535 = _512.xy - vec2(0.5);
            vec2 _540 = abs((_535 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _544 = max(_540.x, _540.y) * 2.0;
            bool _551;
            if (_544 >= _531)
            {
                _551 = shadowCount > 1;
            }
            else
            {
                _551 = false;
            }
            int _552 = int(_551);
            bool _553 = false;
            bool _554 = true;
            float _570;
            if (!_551)
            {
                _570 = _544;
            }
            else
            {
                vec2 _565 = abs((_535 * shadowAreas[1].x) + shadowAreas[1].yz);
                _570 = max(_565.x, _565.y) * 2.0;
            }
            if (_570 >= _531)
            {
                _743 = 0.0;
                break;
            }
            float _579 = _513.x;
            float _580 = _514.y;
            float _582 = _513.y;
            float _583 = _514.x;
            float _586 = _513.z;
            float _588 = _514.z;
            vec3 _618 = vec3(_513.xy * shadowAreas[_552].x, _586);
            vec3 _623 = vec3(_514.xy * shadowAreas[_552].x, _588);
            int _626 = 0;
            int _627 = 0;
            float _633 = shadowTexel * 0.75;
            float _634 = _524 - ((shadowTexelDepth / shadowAreas[_552].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_520 * _520, 1.0)) / _520, ((length(vec2((_586 * _580) - (_582 * _588), (_579 * _588) - (_586 * _583))) / max(abs((_579 * _580) - (_582 * _583)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _640 = abs(_618.xy) + abs(_623.xy);
            float _644 = max(max(_640.x, _640.y), 1.0000000116860974230803549289703e-07);
            float _647 = min(1.0, (10.0 * shadowTexel) / _644);
            float _648 = 0.560000002384185791015625 * _647;
            vec3 _649 = _618 * _648;
            float _650 = 0.189999997615814208984375 * _647;
            vec3 _651 = _618 * _650;
            vec3 _652 = _623 * _648;
            vec3 _653 = _623 * _650;
            float _655 = shadowTexel * (-0.75);
            vec3 _657 = (_651 + _652) + vec3(_655, _655, 0.0);
            vec2 _661 = vec2(float(_552 - 2 * (_552 / 2)), 0.0) + vec3(((_535 * shadowAreas[_552].x) + vec2(0.5)) + shadowAreas[_552].yz, _634).xy;
            vec3 _674 = (_649 - _653) + vec3(_633, _655, 0.0);
            vec3 _688 = (_653 - _649) + vec3(_655, _633, 0.0);
            vec3 _702 = (vec3(_633, _633, 0.0) - _651) - _652;
            float _715 = 2.5 * shadowTexel;
            float _726 = clamp(((((((textureLod(shadowMap, vec3((_661 + _657.xy) * shadowSpace, _634 + min(_657.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_661 + _674.xy) * shadowSpace, _634 + min(_674.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_661 + _688.xy) * shadowSpace, _634 + min(_688.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_661 + _702.xy) * shadowSpace, _634 + min(_702.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _715 / clamp(1.5 * _644, shadowTexel * 0.3125, _715), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _727 = 2;
            int _728 = 1;
            float _742;
            if ((_551 ? 2 : 1) < shadowCount)
            {
                _742 = 1.0 - _726;
            }
            else
            {
                _742 = (1.0 - _726) * clamp((_531 - _570) * 8.3333339691162109375, 0.0, 1.0);
            }
            _743 = _742;
            break;
        } while(false);
        vec3 _748 = normalize(_343 + _234);
        vec3 _749 = cross(_320, _748);
        float _751 = clamp(dot(_343, _748), 0.0, 1.0);
        float _754 = clamp(dot(_320, _748), 0.0, 1.0) * _345;
        float _758 = _345 / (dot(_749, _749) + (_754 * _754));
        float _816;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _816 = 1.0;
                break;
            }
            vec2 _793 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _795 = abs(_793 - vec2(0.5));
            _816 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _793, 0.0).x, clamp((0.5 - max(_795.x, _795.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _820 = _497 + (((sunColor * clamp(dot(_320, _343), 0.0, 1.0)) * (_336 + (_338 * min((_758 * _758) / (max(_751 * _751, 0.100000001490116119384765625) * ((_345 * 4.0) + 2.0)), 64.0)))) * ((1.0 - _743) * _816));
    }
    else
    {
        _820 = _497;
    }
    vec3 _822;
    _822 = _820;
    vec3 _823;
    int _825 = 0;
    for (;;)
    {
        bool _835;
        if (_825 < 32)
        {
            _835 = _825 < lightCount;
        }
        else
        {
            _835 = false;
        }
        if (_835)
        {
            vec3 _840 = lightPlace[_825].xyz - pass_TEXCOORD0;
            float _841 = dot(_840, _840);
            float _844 = lightPlace[_825].w * lightPlace[_825].w;
            if (_841 < _844)
            {
                int _855 = int(lightColor[_825].w);
                int _856 = _855 & 3;
                vec3 _869;
                if (_856 >= 2)
                {
                    _869 = _840 + (lightSide[_825].xyz * clamp((-dot(_840, lightSide[_825].xyz)) / max(dot(lightSide[_825].xyz, lightSide[_825].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _869 = _840;
                }
                float _870 = dot(_869, _869);
                vec3 _873 = _869 * inversesqrt(max(_870, 9.9999999747524270787835121154785e-07));
                float _874 = _841 / _844;
                float _877 = clamp(1.0 - (_874 * _874), 0.0, 1.0);
                float _883 = (_877 * _877) / max(_870, max(lightAim[_825].w * lightAim[_825].w, 0.00999999977648258209228515625));
                float _907;
                if (_856 == 1)
                {
                    float _895 = clamp((dot(-_873, lightAim[_825].xyz) - lightSide[_825].x) * lightSide[_825].y, 0.0, 1.0);
                    _907 = _883 * (_895 * _895);
                }
                else
                {
                    float _906;
                    if (_856 == 2)
                    {
                        _906 = _883 * clamp(-dot(_873, lightAim[_825].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _906 = _883;
                    }
                    _907 = _906;
                }
                bvec3 _910 = bvec3((_855 & 64) != 0);
                vec3 _918 = normalize(_873 + _234);
                vec3 _919 = cross(_320, _918);
                float _921 = clamp(dot(_873, _918), 0.0, 1.0);
                float _924 = clamp(dot(_320, _918), 0.0, 1.0) * _345;
                float _928 = _345 / (dot(_919, _919) + (_924 * _924));
                _823 = _822 + ((min(lightColor[_825].xyz * _907, vec3(1000.0)) * clamp(dot(_320, _873), 0.0, 1.0)) * (vec3(_910.x ? vec3(0.0).x : _336.x, _910.y ? vec3(0.0).y : _336.y, _910.z ? vec3(0.0).z : _336.z) + (_338 * min((_928 * _928) / (max(_921 * _921, 0.100000001490116119384765625) * ((_345 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _823 = _822;
            }
            _822 = _823;
            _825++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _960;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _953 = texture(texture5, pass_TEXCOORD1).xyz;
        _960 = surfaceGlow.xyz * (_953 * ((_953 * ((_953 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _960 = surfaceGlow.xyz;
    }
    vec3 _964 = (_822 + _960) * exposure;
    vec3 _1037;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1037 = _964;
            break;
        }
        vec3 _972 = pass_TEXCOORD0 - viewPos;
        float _974 = max(length(_972), 0.001000000047497451305389404296875);
        float _976 = dot(_972, sunDirection) / _974;
        float _979 = airAhead * airAhead;
        float _985 = inversesqrt(max((1.0 + _979) - ((2.0 * airAhead) * _976), 9.9999997473787516355514526367188e-05));
        float _1014 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1017 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1018 = _1017 - _1014;
        float _1032;
        if (abs(_1018) > 0.001000000047497451305389404296875)
        {
            _1032 = (exp(-_1014) - exp(-_1017)) / _1018;
        }
        else
        {
            _1032 = exp(-_1014);
        }
        _1037 = mix(((airEven * (1.0 + (_976 * _976))) + (airForward * ((((1.0 - _979) * _985) * _985) * _985))) + airAround, _964, exp((-airHides) * (_974 * _1032)));
        break;
    } while(false);
    vec3 _1075;
    if (isUnbounded != 0)
    {
        _1075 = _1037;
    }
    else
    {
        vec3 _1074;
        do
        {
            float _1050 = max(_1037.x, max(_1037.y, _1037.z));
            if (_1050 < 0.7599999904632568359375)
            {
                _1074 = _1037;
                break;
            }
            float _1056 = 1.0 - (0.0576000027358531951904296875 / (_1050 + (-0.519999980926513671875)));
            _1074 = mix(mix(vec3(_1056), (_1037 * _1056) / vec3(_1050), vec3(1.0 / ((0.1500000059604644775390625 * (_1050 - _1056)) + 1.0))), mix(_1037, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1037, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1037)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1075 = _1074;
    }
    vec3 _1147;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1147 = _1075;
            break;
        }
        vec3 _1083 = pass_TEXCOORD0 - viewPos;
        float _1088 = sqrt(dot(_1083, _1083) * dot(sunDirection.xz, sunDirection.xz));
        float _1097;
        if (_1088 > 9.9999997473787516355514526367188e-05)
        {
            _1097 = clamp(dot(_1083.xz, sunDirection.xz) / _1088, 0.0, 1.0);
        }
        else
        {
            _1097 = 0.0;
        }
        float _1124 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1127 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1128 = _1127 - _1124;
        float _1142;
        if (abs(_1128) > 0.001000000047497451305389404296875)
        {
            _1142 = (exp(-_1124) - exp(-_1127)) / _1128;
        }
        else
        {
            _1142 = exp(-_1124);
        }
        _1147 = mix(mix(fogColor, fogSunColor, vec3(_1097)) + (fogGlow * pow(clamp(dot(normalize(_1083), sunDirection), 0.0, 1.0), 12.0)), _1075, vec3(exp(((-fogThickness) * length(_1083)) * _1142)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1147, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _214);
}
