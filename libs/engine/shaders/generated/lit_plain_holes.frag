// Made from lit_plain_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. fc2a1023b10668aa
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
uniform vec3 patchCentre;
uniform float patchCell;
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
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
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
        vec2 _284 = dFdx(pass_TEXCOORD1);
        vec2 _285 = dFdy(pass_TEXCOORD1);
        vec3 _286 = dFdx(pass_TEXCOORD0);
        vec3 _288 = cross(dFdy(pass_TEXCOORD0), _230);
        vec3 _289 = cross(_230, _286);
        vec3 _294 = (_288 * _284.x) + (_289 * _285.x);
        vec3 _299 = (_288 * _284.y) + (_289 * _285.y);
        float _308 = inversesqrt(max(max(dot(_294, _294), dot(_299, _299)), 9.9999996826552253889678874634872e-21)) * ((dot(_286, _288) < 0.0) ? (-1.0) : 1.0);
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
    vec3 _343 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _225, vec3(_247));
    vec3 _348 = normalize(sunDirection);
    float _349 = _334 * _334;
    float _350 = max(_349, 0.02999999932944774627685546875);
    vec3 _351 = _320 * _320;
    float _357 = _351.x;
    float _364 = _351.y;
    float _372 = _351.z;
    vec3 _375 = (((ambientCube[int(_320.x < 0.0)] * _357) + (ambientCube[(_320.y < 0.0) ? 3 : 2] * _364)) + (ambientCube[(_320.z < 0.0) ? 5 : 4] * _372)).xyz;
    float _423;
    vec3 _424;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _384 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _389 = _230 * _230;
        vec3 _417 = ((_384 * _384) * bakedRange) * clamp(_375 / max((((ambientCube[int(_230.x < 0.0)] * _389.x) + (ambientCube[(_230.y < 0.0) ? 3 : 2] * _389.y)) + (ambientCube[(_230.z < 0.0) ? 5 : 4] * _389.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _423 = clamp(dot(_417, vec3(0.333000004291534423828125)) / max(dot(_375, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _424 = _417;
    }
    else
    {
        _423 = 1.0;
        _424 = _375;
    }
    vec3 _430 = reflect(-_234, _320);
    vec4 _432 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _334) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _433 = _432.x;
    vec2 _443 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_433 * _433, exp2((-9.27999973297119140625) * max(dot(_320, _234), 0.001000000047497451305389404296875))) * _433) + _432.y)) + _432.zw;
    vec3 _502;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _461 = _430 * _430;
            _502 = (((ambientCube[int(_430.x < 0.0)] * _461.x) + (ambientCube[(_430.y < 0.0) ? 3 : 2] * _461.y)) + (ambientCube[(_430.z < 0.0) ? 5 : 4] * _461.z)).xyz;
            break;
        }
        float _490 = _430.y;
        _502 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_490, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _349, 0.0199999995529651641845703125 + _349, _490)));
        break;
    } while(false);
    vec3 _506 = (((_424 * (1.0 + surfaceMoreSky)) * _336) + ((_502 * _423) * ((_343 * _443.x) + vec3(_443.y * clamp(50.0 * _343.y, 0.0, 1.0))))) * _268;
    vec3 _538;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _512 = -_320;
        _538 = _506 + ((((((ambientCube[int(_512.x < 0.0)] * _357) + (ambientCube[(_512.y < 0.0) ? 3 : 2] * _364)) + (ambientCube[(_512.z < 0.0) ? 5 : 4] * _372)).xyz * surfaceGlow.w) * _336) * _268);
    }
    else
    {
        _538 = _506;
    }
    vec3 _867;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _784;
        do
        {
            vec3 _553 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _554 = dFdx(_553);
            vec3 _555 = dFdy(_553);
            if (shadowsEnabled == 0)
            {
                _784 = 0.0;
                break;
            }
            float _561 = dot(_230, _348);
            if (_561 <= 0.0)
            {
                _784 = 1.0;
                break;
            }
            float _565 = _553.z;
            if (_565 > 1.0)
            {
                _784 = 0.0;
                break;
            }
            float _572 = 1.0 - (32.0 * shadowTexel);
            vec2 _576 = _553.xy - vec2(0.5);
            vec2 _581 = abs((_576 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _585 = max(_581.x, _581.y) * 2.0;
            bool _592;
            if (_585 >= _572)
            {
                _592 = shadowCount > 1;
            }
            else
            {
                _592 = false;
            }
            int _593 = int(_592);
            bool _594 = false;
            bool _595 = true;
            float _611;
            if (!_592)
            {
                _611 = _585;
            }
            else
            {
                vec2 _606 = abs((_576 * shadowAreas[1].x) + shadowAreas[1].yz);
                _611 = max(_606.x, _606.y) * 2.0;
            }
            if (_611 >= _572)
            {
                _784 = 0.0;
                break;
            }
            float _620 = _554.x;
            float _621 = _555.y;
            float _623 = _554.y;
            float _624 = _555.x;
            float _627 = _554.z;
            float _629 = _555.z;
            vec3 _659 = vec3(_554.xy * shadowAreas[_593].x, _627);
            vec3 _664 = vec3(_555.xy * shadowAreas[_593].x, _629);
            int _667 = 0;
            int _668 = 0;
            float _674 = shadowTexel * 0.75;
            float _675 = _565 - ((shadowTexelDepth / shadowAreas[_593].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_561 * _561, 1.0)) / _561, ((length(vec2((_627 * _621) - (_623 * _629), (_620 * _629) - (_627 * _624))) / max(abs((_620 * _621) - (_623 * _624)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _681 = abs(_659.xy) + abs(_664.xy);
            float _685 = max(max(_681.x, _681.y), 1.0000000116860974230803549289703e-07);
            float _688 = min(1.0, (10.0 * shadowTexel) / _685);
            float _689 = 0.560000002384185791015625 * _688;
            vec3 _690 = _659 * _689;
            float _691 = 0.189999997615814208984375 * _688;
            vec3 _692 = _659 * _691;
            vec3 _693 = _664 * _689;
            vec3 _694 = _664 * _691;
            float _696 = shadowTexel * (-0.75);
            vec3 _698 = (_692 + _693) + vec3(_696, _696, 0.0);
            vec2 _702 = vec2(float(_593 - 2 * (_593 / 2)), 0.0) + vec3(((_576 * shadowAreas[_593].x) + vec2(0.5)) + shadowAreas[_593].yz, _675).xy;
            vec3 _715 = (_690 - _694) + vec3(_674, _696, 0.0);
            vec3 _729 = (_694 - _690) + vec3(_696, _674, 0.0);
            vec3 _743 = (vec3(_674, _674, 0.0) - _692) - _693;
            float _756 = 2.5 * shadowTexel;
            float _767 = clamp(((((((textureLod(shadowMap, vec3((_702 + _698.xy) * shadowSpace, _675 + min(_698.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_702 + _715.xy) * shadowSpace, _675 + min(_715.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_702 + _729.xy) * shadowSpace, _675 + min(_729.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_702 + _743.xy) * shadowSpace, _675 + min(_743.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _756 / clamp(1.5 * _685, shadowTexel * 0.3125, _756), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _768 = 2;
            int _769 = 1;
            float _783;
            if ((_592 ? 2 : 1) < shadowCount)
            {
                _783 = 1.0 - _767;
            }
            else
            {
                _783 = (1.0 - _767) * clamp((_572 - _611) * 8.3333339691162109375, 0.0, 1.0);
            }
            _784 = _783;
            break;
        } while(false);
        float _786 = dot(_320, _348);
        vec3 _789 = normalize(_348 + _234);
        vec3 _790 = cross(_320, _789);
        float _792 = clamp(dot(_348, _789), 0.0, 1.0);
        float _795 = clamp(dot(_320, _789), 0.0, 1.0) * _350;
        float _799 = _350 / (dot(_790, _790) + (_795 * _795));
        float _863;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _863 = 1.0;
                break;
            }
            vec2 _840 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _842 = abs(_840 - vec2(0.5));
            _863 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _840, 0.0).x, clamp((0.5 - max(_842.x, _842.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _867 = _538 + ((((sunColor * clamp(_786, 0.0, 1.0)) * (_336 + (_343 * min((_799 * _799) / (max(_792 * _792, 0.100000001490116119384765625) * ((_350 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _336) * (surfaceGlow.w * clamp(-_786, 0.0, 1.0)))) * ((1.0 - _784) * _863));
    }
    else
    {
        _867 = _538;
    }
    vec3 _869;
    _869 = _867;
    vec3 _870;
    int _872 = 0;
    for (;;)
    {
        bool _882;
        if (_872 < 32)
        {
            _882 = _872 < lightCount;
        }
        else
        {
            _882 = false;
        }
        if (_882)
        {
            vec3 _887 = lightPlace[_872].xyz - pass_TEXCOORD0;
            float _888 = dot(_887, _887);
            float _891 = lightPlace[_872].w * lightPlace[_872].w;
            if (_888 < _891)
            {
                int _903 = int(lightColor[_872].w) & 3;
                vec3 _916;
                if (_903 >= 2)
                {
                    _916 = _887 + (lightSide[_872].xyz * clamp((-dot(_887, lightSide[_872].xyz)) / max(dot(lightSide[_872].xyz, lightSide[_872].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _916 = _887;
                }
                float _917 = dot(_916, _916);
                vec3 _920 = _916 * inversesqrt(max(_917, 9.9999999747524270787835121154785e-07));
                float _921 = _888 / _891;
                float _924 = clamp(1.0 - (_921 * _921), 0.0, 1.0);
                float _930 = (_924 * _924) / max(_917, max(lightAim[_872].w * lightAim[_872].w, 0.00999999977648258209228515625));
                float _954;
                if (_903 == 1)
                {
                    float _942 = clamp((dot(-_920, lightAim[_872].xyz) - lightSide[_872].x) * lightSide[_872].y, 0.0, 1.0);
                    _954 = _930 * (_942 * _942);
                }
                else
                {
                    float _953;
                    if (_903 == 2)
                    {
                        _953 = _930 * clamp(-dot(_920, lightAim[_872].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _953 = _930;
                    }
                    _954 = _953;
                }
                bvec3 _963 = bvec3((int(lightColor[_872].w) & 64) != 0);
                vec3 _968 = normalize(_920 + _234);
                vec3 _969 = cross(_320, _968);
                float _971 = clamp(dot(_920, _968), 0.0, 1.0);
                float _974 = clamp(dot(_320, _968), 0.0, 1.0) * _350;
                float _978 = _350 / (dot(_969, _969) + (_974 * _974));
                _870 = _869 + ((min(lightColor[_872].xyz * _954, vec3(1000.0)) * clamp(dot(_320, _920), 0.0, 1.0)) * (vec3(_963.x ? vec3(0.0).x : _336.x, _963.y ? vec3(0.0).y : _336.y, _963.z ? vec3(0.0).z : _336.z) + (_343 * min((_978 * _978) / (max(_971 * _971, 0.100000001490116119384765625) * ((_350 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _870 = _869;
            }
            _869 = _870;
            _872++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1010;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1003 = texture(texture5, pass_TEXCOORD1).xyz;
        _1010 = surfaceGlow.xyz * (_1003 * ((_1003 * ((_1003 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1010 = surfaceGlow.xyz;
    }
    vec3 _1014 = (_869 + _1010) * exposure;
    vec3 _1087;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1087 = _1014;
            break;
        }
        vec3 _1022 = pass_TEXCOORD0 - viewPos;
        float _1024 = max(length(_1022), 0.001000000047497451305389404296875);
        float _1026 = dot(_1022, sunDirection) / _1024;
        float _1029 = airAhead * airAhead;
        float _1035 = inversesqrt(max((1.0 + _1029) - ((2.0 * airAhead) * _1026), 9.9999997473787516355514526367188e-05));
        float _1064 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1067 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1068 = _1067 - _1064;
        float _1082;
        if (abs(_1068) > 0.001000000047497451305389404296875)
        {
            _1082 = (exp(-_1064) - exp(-_1067)) / _1068;
        }
        else
        {
            _1082 = exp(-_1064);
        }
        _1087 = mix(((airEven * (1.0 + (_1026 * _1026))) + (airForward * ((((1.0 - _1029) * _1035) * _1035) * _1035))) + airAround, _1014, exp((-airHides) * (_1024 * _1082)));
        break;
    } while(false);
    vec3 _1125;
    if (isUnbounded != 0)
    {
        _1125 = _1087;
    }
    else
    {
        vec3 _1124;
        do
        {
            float _1100 = max(_1087.x, max(_1087.y, _1087.z));
            if (_1100 < 0.7599999904632568359375)
            {
                _1124 = _1087;
                break;
            }
            float _1106 = 1.0 - (0.0576000027358531951904296875 / (_1100 + (-0.519999980926513671875)));
            _1124 = mix(mix(vec3(_1106), (_1087 * _1106) / vec3(_1100), vec3(1.0 / ((0.1500000059604644775390625 * (_1100 - _1106)) + 1.0))), mix(_1087, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1087, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1087)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1125 = _1124;
    }
    vec3 _1197;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1197 = _1125;
            break;
        }
        vec3 _1133 = pass_TEXCOORD0 - viewPos;
        float _1138 = sqrt(dot(_1133, _1133) * dot(sunDirection.xz, sunDirection.xz));
        float _1147;
        if (_1138 > 9.9999997473787516355514526367188e-05)
        {
            _1147 = clamp(dot(_1133.xz, sunDirection.xz) / _1138, 0.0, 1.0);
        }
        else
        {
            _1147 = 0.0;
        }
        float _1174 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1177 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1178 = _1177 - _1174;
        float _1192;
        if (abs(_1178) > 0.001000000047497451305389404296875)
        {
            _1192 = (exp(-_1174) - exp(-_1177)) / _1178;
        }
        else
        {
            _1192 = exp(-_1174);
        }
        _1197 = mix(mix(fogColor, fogSunColor, vec3(_1147)) + (fogGlow * pow(clamp(dot(normalize(_1133), sunDirection), 0.0, 1.0), 12.0)), _1125, vec3(exp(((-fogThickness) * length(_1133)) * _1192)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1197, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _214);
}
