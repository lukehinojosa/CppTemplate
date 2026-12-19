// Made from lit_plain.frag.hlsl by tools/build_shaders.py; edit that file instead. 9288b4ab2058b9a4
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
    vec4 _197 = texture(texture0, pass_TEXCOORD1);
    vec4 _201 = (_197 * colDiffuse) * pass_TEXCOORD2;
    vec3 _202 = _201.xyz;
    vec3 _207 = _202 * ((_202 * ((_202 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _212 = normalize(pass_TEXCOORD3);
    vec3 _216 = normalize(viewPos - pass_TEXCOORD0);
    float _229;
    if ((surfaceMaps & 1) != 0)
    {
        _229 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _229 = surfaceNumbers.x;
    }
    float _240;
    if ((surfaceMaps & 4) != 0)
    {
        _240 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _240 = surfaceNumbers.y;
    }
    float _250;
    if ((surfaceMaps & 8) != 0)
    {
        _250 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _250 = 1.0;
    }
    vec3 _302;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _265 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _266 = dFdx(pass_TEXCOORD0);
        vec2 _268 = dFdx(pass_TEXCOORD1);
        vec2 _269 = dFdy(pass_TEXCOORD1);
        vec3 _270 = cross(dFdy(pass_TEXCOORD0), _212);
        vec3 _271 = cross(_212, _266);
        vec3 _276 = (_270 * _268.x) + (_271 * _269.x);
        vec3 _281 = (_270 * _268.y) + (_271 * _269.y);
        float _290 = inversesqrt(max(max(dot(_276, _276), dot(_281, _281)), 9.9999996826552253889678874634872e-21)) * ((dot(_266, _270) < 0.0) ? (-1.0) : 1.0);
        _302 = normalize((((_276 * _290) * _265.x) - ((_281 * _290) * _265.y)) + (_212 * _265.z));
    }
    else
    {
        _302 = _212;
    }
    float _303 = clamp(_240, 0.07999999821186065673828125, 1.0);
    vec3 _304 = dFdx(_302);
    vec3 _305 = dFdy(_302);
    float _310 = _303 * _303;
    float _316 = sqrt(sqrt(clamp((_310 * _310) + min(0.25 * (dot(_304, _304) + dot(_305, _305)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _318 = _207 * (1.0 - _229);
    vec3 _320 = mix(vec3(0.039999999105930328369140625), _207, vec3(_229));
    vec3 _325 = normalize(sunDirection);
    float _326 = _316 * _316;
    float _327 = max(_326, 0.02999999932944774627685546875);
    vec3 _328 = _302 * _302;
    vec3 _352 = (((ambientCube[int(_302.x < 0.0)] * _328.x) + (ambientCube[(_302.y < 0.0) ? 3 : 2] * _328.y)) + (ambientCube[(_302.z < 0.0) ? 5 : 4] * _328.z)).xyz;
    float _400;
    vec3 _401;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _361 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _366 = _212 * _212;
        vec3 _394 = ((_361 * _361) * bakedRange) * clamp(_352 / max((((ambientCube[int(_212.x < 0.0)] * _366.x) + (ambientCube[(_212.y < 0.0) ? 3 : 2] * _366.y)) + (ambientCube[(_212.z < 0.0) ? 5 : 4] * _366.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _400 = clamp(dot(_394, vec3(0.333000004291534423828125)) / max(dot(_352, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _401 = _394;
    }
    else
    {
        _400 = 1.0;
        _401 = _352;
    }
    vec3 _403 = reflect(-_216, _302);
    vec4 _405 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _316) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _406 = _405.x;
    vec2 _416 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_406 * _406, exp2((-9.27999973297119140625) * max(dot(_302, _216), 0.001000000047497451305389404296875))) * _406) + _405.y)) + _405.zw;
    vec3 _475;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _434 = _403 * _403;
            _475 = (((ambientCube[int(_403.x < 0.0)] * _434.x) + (ambientCube[(_403.y < 0.0) ? 3 : 2] * _434.y)) + (ambientCube[(_403.z < 0.0) ? 5 : 4] * _434.z)).xyz;
            break;
        }
        float _463 = _403.y;
        _475 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_463, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _326, 0.0199999995529651641845703125 + _326, _463)));
        break;
    } while(false);
    vec3 _479 = ((_401 * _318) + ((_475 * _400) * ((_320 * _416.x) + vec3(_416.y * clamp(50.0 * _320.y, 0.0, 1.0))))) * _250;
    vec3 _755;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _489 = normalize(_325 + _216);
        vec3 _490 = cross(_302, _489);
        float _492 = clamp(dot(_325, _489), 0.0, 1.0);
        float _495 = clamp(dot(_302, _489), 0.0, 1.0) * _327;
        float _499 = _327 / (dot(_490, _490) + (_495 * _495));
        float _751;
        do
        {
            vec3 _520 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _521 = dFdx(_520);
            vec3 _522 = dFdy(_520);
            if (shadowsEnabled == 0)
            {
                _751 = 0.0;
                break;
            }
            float _528 = dot(_212, _325);
            if (_528 <= 0.0)
            {
                _751 = 1.0;
                break;
            }
            float _532 = _520.z;
            if (_532 > 1.0)
            {
                _751 = 0.0;
                break;
            }
            float _539 = 1.0 - (20.0 * shadowTexel);
            vec2 _543 = _520.xy - vec2(0.5);
            vec2 _548 = abs((_543 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _552 = max(_548.x, _548.y) * 2.0;
            bool _559;
            if (_552 >= _539)
            {
                _559 = shadowCount > 1;
            }
            else
            {
                _559 = false;
            }
            int _560 = int(_559);
            bool _561 = false;
            bool _562 = true;
            float _578;
            if (!_559)
            {
                _578 = _552;
            }
            else
            {
                vec2 _573 = abs((_543 * shadowAreas[1].x) + shadowAreas[1].yz);
                _578 = max(_573.x, _573.y) * 2.0;
            }
            if (_578 >= _539)
            {
                _751 = 0.0;
                break;
            }
            float _587 = _521.x;
            float _588 = _522.y;
            float _590 = _521.y;
            float _591 = _522.x;
            float _594 = _521.z;
            float _596 = _522.z;
            vec3 _626 = vec3(_521.xy * shadowAreas[_560].x, _594);
            vec3 _631 = vec3(_522.xy * shadowAreas[_560].x, _596);
            int _634 = 0;
            int _635 = 0;
            float _641 = shadowTexel * 0.75;
            float _642 = _532 - ((shadowTexelDepth / shadowAreas[_560].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_528 * _528, 1.0)) / _528, ((length(vec2((_594 * _588) - (_590 * _596), (_587 * _596) - (_594 * _591))) / max(abs((_587 * _588) - (_590 * _591)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _648 = abs(_626.xy) + abs(_631.xy);
            float _652 = max(max(_648.x, _648.y), 1.0000000116860974230803549289703e-07);
            float _655 = min(1.0, (10.0 * shadowTexel) / _652);
            float _656 = 0.560000002384185791015625 * _655;
            vec3 _657 = _626 * _656;
            float _658 = 0.189999997615814208984375 * _655;
            vec3 _659 = _626 * _658;
            vec3 _660 = _631 * _656;
            vec3 _661 = _631 * _658;
            float _663 = shadowTexel * (-0.75);
            vec3 _665 = (_659 + _660) + vec3(_663, _663, 0.0);
            vec2 _669 = vec2(float(_560 - 2 * (_560 / 2)), 0.0) + vec3(((_543 * shadowAreas[_560].x) + vec2(0.5)) + shadowAreas[_560].yz, _642).xy;
            vec3 _682 = (_657 - _661) + vec3(_641, _663, 0.0);
            vec3 _696 = (_661 - _657) + vec3(_663, _641, 0.0);
            vec3 _710 = (vec3(_641, _641, 0.0) - _659) - _660;
            float _723 = 2.5 * shadowTexel;
            float _734 = clamp(((((((textureLod(shadowMap, vec3((_669 + _665.xy) * shadowSpace, _642 + min(_665.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_669 + _682.xy) * shadowSpace, _642 + min(_682.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_669 + _696.xy) * shadowSpace, _642 + min(_696.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_669 + _710.xy) * shadowSpace, _642 + min(_710.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _723 / clamp(1.5 * _652, shadowTexel * 0.3125, _723), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _735 = 2;
            int _736 = 1;
            float _750;
            if ((_559 ? 2 : 1) < shadowCount)
            {
                _750 = 1.0 - _734;
            }
            else
            {
                _750 = (1.0 - _734) * clamp((_539 - _578) * 8.3333339691162109375, 0.0, 1.0);
            }
            _751 = _750;
            break;
        } while(false);
        _755 = _479 + (((sunColor * clamp(dot(_302, _325), 0.0, 1.0)) * (_318 + (_320 * min((_499 * _499) / (max(_492 * _492, 0.100000001490116119384765625) * ((_327 * 4.0) + 2.0)), 64.0)))) * (1.0 - _751));
    }
    else
    {
        _755 = _479;
    }
    vec3 _757;
    _757 = _755;
    vec3 _758;
    int _760 = 0;
    for (;;)
    {
        bool _770;
        if (_760 < 32)
        {
            _770 = _760 < lightCount;
        }
        else
        {
            _770 = false;
        }
        if (_770)
        {
            vec3 _775 = lightPlace[_760].xyz - pass_TEXCOORD0;
            float _776 = dot(_775, _775);
            float _779 = lightPlace[_760].w * lightPlace[_760].w;
            if (_776 < _779)
            {
                int _790 = int(lightColor[_760].w);
                int _791 = _790 & 3;
                vec3 _804;
                if (_791 >= 2)
                {
                    _804 = _775 + (lightSide[_760].xyz * clamp((-dot(_775, lightSide[_760].xyz)) / max(dot(lightSide[_760].xyz, lightSide[_760].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _804 = _775;
                }
                float _805 = dot(_804, _804);
                vec3 _808 = _804 * inversesqrt(max(_805, 9.9999999747524270787835121154785e-07));
                float _809 = _776 / _779;
                float _812 = clamp(1.0 - (_809 * _809), 0.0, 1.0);
                float _818 = (_812 * _812) / max(_805, max(lightAim[_760].w * lightAim[_760].w, 0.00999999977648258209228515625));
                float _842;
                if (_791 == 1)
                {
                    float _830 = clamp((dot(-_808, lightAim[_760].xyz) - lightSide[_760].x) * lightSide[_760].y, 0.0, 1.0);
                    _842 = _818 * (_830 * _830);
                }
                else
                {
                    float _841;
                    if (_791 == 2)
                    {
                        _841 = _818 * clamp(-dot(_808, lightAim[_760].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _841 = _818;
                    }
                    _842 = _841;
                }
                bvec3 _845 = bvec3((_790 & 64) != 0);
                vec3 _853 = normalize(_808 + _216);
                vec3 _854 = cross(_302, _853);
                float _856 = clamp(dot(_808, _853), 0.0, 1.0);
                float _859 = clamp(dot(_302, _853), 0.0, 1.0) * _327;
                float _863 = _327 / (dot(_854, _854) + (_859 * _859));
                _758 = _757 + ((min(lightColor[_760].xyz * _842, vec3(1000.0)) * clamp(dot(_302, _808), 0.0, 1.0)) * (vec3(_845.x ? vec3(0.0).x : _318.x, _845.y ? vec3(0.0).y : _318.y, _845.z ? vec3(0.0).z : _318.z) + (_320 * min((_863 * _863) / (max(_856 * _856, 0.100000001490116119384765625) * ((_327 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _758 = _757;
            }
            _757 = _758;
            _760++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _895;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _888 = texture(texture5, pass_TEXCOORD1).xyz;
        _895 = surfaceGlow.xyz * (_888 * ((_888 * ((_888 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _895 = surfaceGlow.xyz;
    }
    vec3 _899 = (_757 + _895) * exposure;
    vec3 _972;
    do
    {
        if (airHides.y <= 0.0)
        {
            _972 = _899;
            break;
        }
        vec3 _907 = pass_TEXCOORD0 - viewPos;
        float _909 = max(length(_907), 0.001000000047497451305389404296875);
        float _911 = dot(_907, sunDirection) / _909;
        float _914 = airAhead * airAhead;
        float _920 = inversesqrt(max((1.0 + _914) - ((2.0 * airAhead) * _911), 9.9999997473787516355514526367188e-05));
        float _949 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _952 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _953 = _952 - _949;
        float _967;
        if (abs(_953) > 0.001000000047497451305389404296875)
        {
            _967 = (exp(-_949) - exp(-_952)) / _953;
        }
        else
        {
            _967 = exp(-_949);
        }
        _972 = mix(((airEven * (1.0 + (_911 * _911))) + (airForward * ((((1.0 - _914) * _920) * _920) * _920))) + airAround, _899, exp((-airHides) * (_909 * _967)));
        break;
    } while(false);
    vec3 _1010;
    if (isUnbounded != 0)
    {
        _1010 = _972;
    }
    else
    {
        vec3 _1009;
        do
        {
            float _985 = max(_972.x, max(_972.y, _972.z));
            if (_985 < 0.7599999904632568359375)
            {
                _1009 = _972;
                break;
            }
            float _991 = 1.0 - (0.0576000027358531951904296875 / (_985 + (-0.519999980926513671875)));
            _1009 = mix(mix(vec3(_991), (_972 * _991) / vec3(_985), vec3(1.0 / ((0.1500000059604644775390625 * (_985 - _991)) + 1.0))), mix(_972, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_972, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _972)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1010 = _1009;
    }
    vec3 _1082;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1082 = _1010;
            break;
        }
        vec3 _1018 = pass_TEXCOORD0 - viewPos;
        vec2 _1019 = _1018.xz;
        float _1024 = sqrt(dot(_1019, _1019) * dot(sunDirection.xz, sunDirection.xz));
        float _1032;
        if (_1024 > 9.9999997473787516355514526367188e-05)
        {
            _1032 = clamp(dot(_1019, sunDirection.xz) / _1024, 0.0, 1.0);
        }
        else
        {
            _1032 = 0.0;
        }
        float _1059 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1062 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1063 = _1062 - _1059;
        float _1077;
        if (abs(_1063) > 0.001000000047497451305389404296875)
        {
            _1077 = (exp(-_1059) - exp(-_1062)) / _1063;
        }
        else
        {
            _1077 = exp(-_1059);
        }
        _1082 = mix(mix(fogColor, fogSunColor, vec3(_1032)) + (fogGlow * pow(clamp(dot(normalize(_1018), sunDirection), 0.0, 1.0), 12.0)), _1010, vec3(exp(((-fogThickness) * length(_1018)) * _1077)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1082, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _201.w);
}
