// Made from lit_plain_mist_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 76cfda4c1d07b494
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
uniform sampler2D mistMap;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
INSIDE in vec4 pass_TEXCOORD2;
INSIDE in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _213 = texture(texture0, pass_TEXCOORD1);
    vec4 _218 = (_213 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _219 = _218.w;
    if (_219 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _225 = _218.xyz;
    vec3 _230 = _225 * ((_225 * ((_225 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _235 = normalize(pass_TEXCOORD3);
    vec3 _239 = normalize(viewPos - pass_TEXCOORD0);
    float _252;
    if ((surfaceMaps & 1) != 0)
    {
        _252 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _252 = surfaceNumbers.x;
    }
    float _263;
    if ((surfaceMaps & 4) != 0)
    {
        _263 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _263 = surfaceNumbers.y;
    }
    float _273;
    if ((surfaceMaps & 8) != 0)
    {
        _273 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _273 = 1.0;
    }
    vec3 _325;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _288 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _289 = dFdx(pass_TEXCOORD0);
        vec2 _291 = dFdx(pass_TEXCOORD1);
        vec2 _292 = dFdy(pass_TEXCOORD1);
        vec3 _293 = cross(dFdy(pass_TEXCOORD0), _235);
        vec3 _294 = cross(_235, _289);
        vec3 _299 = (_293 * _291.x) + (_294 * _292.x);
        vec3 _304 = (_293 * _291.y) + (_294 * _292.y);
        float _313 = inversesqrt(max(max(dot(_299, _299), dot(_304, _304)), 9.9999996826552253889678874634872e-21)) * ((dot(_289, _293) < 0.0) ? (-1.0) : 1.0);
        _325 = normalize((((_299 * _313) * _288.x) - ((_304 * _313) * _288.y)) + (_235 * _288.z));
    }
    else
    {
        _325 = _235;
    }
    float _326 = clamp(_263, 0.07999999821186065673828125, 1.0);
    vec3 _327 = dFdx(_325);
    vec3 _328 = dFdy(_325);
    float _333 = _326 * _326;
    float _339 = sqrt(sqrt(clamp((_333 * _333) + min(0.25 * (dot(_327, _327) + dot(_328, _328)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _341 = _230 * (1.0 - _252);
    vec3 _343 = mix(vec3(0.039999999105930328369140625), _230, vec3(_252));
    vec3 _348 = normalize(sunDirection);
    float _349 = _339 * _339;
    float _350 = max(_349, 0.02999999932944774627685546875);
    vec3 _351 = _325 * _325;
    vec3 _375 = (((ambientCube[int(_325.x < 0.0)] * _351.x) + (ambientCube[(_325.y < 0.0) ? 3 : 2] * _351.y)) + (ambientCube[(_325.z < 0.0) ? 5 : 4] * _351.z)).xyz;
    float _423;
    vec3 _424;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _384 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _389 = _235 * _235;
        vec3 _417 = ((_384 * _384) * bakedRange) * clamp(_375 / max((((ambientCube[int(_235.x < 0.0)] * _389.x) + (ambientCube[(_235.y < 0.0) ? 3 : 2] * _389.y)) + (ambientCube[(_235.z < 0.0) ? 5 : 4] * _389.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _423 = clamp(dot(_417, vec3(0.333000004291534423828125)) / max(dot(_375, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _424 = _417;
    }
    else
    {
        _423 = 1.0;
        _424 = _375;
    }
    vec3 _426 = reflect(-_239, _325);
    vec4 _428 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _339) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _429 = _428.x;
    vec2 _439 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_429 * _429, exp2((-9.27999973297119140625) * max(dot(_325, _239), 0.001000000047497451305389404296875))) * _429) + _428.y)) + _428.zw;
    vec3 _498;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _457 = _426 * _426;
            _498 = (((ambientCube[int(_426.x < 0.0)] * _457.x) + (ambientCube[(_426.y < 0.0) ? 3 : 2] * _457.y)) + (ambientCube[(_426.z < 0.0) ? 5 : 4] * _457.z)).xyz;
            break;
        }
        float _486 = _426.y;
        _498 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_486, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _349, 0.0199999995529651641845703125 + _349, _486)));
        break;
    } while(false);
    vec3 _502 = ((_424 * _341) + ((_498 * _423) * ((_343 * _439.x) + vec3(_439.y * clamp(50.0 * _343.y, 0.0, 1.0))))) * _273;
    vec3 _825;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _512 = normalize(_348 + _239);
        vec3 _513 = cross(_325, _512);
        float _515 = clamp(dot(_348, _512), 0.0, 1.0);
        float _518 = clamp(dot(_325, _512), 0.0, 1.0) * _350;
        float _522 = _350 / (dot(_513, _513) + (_518 * _518));
        float _774;
        do
        {
            vec3 _543 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _544 = dFdx(_543);
            vec3 _545 = dFdy(_543);
            if (shadowsEnabled == 0)
            {
                _774 = 0.0;
                break;
            }
            float _551 = dot(_235, _348);
            if (_551 <= 0.0)
            {
                _774 = 1.0;
                break;
            }
            float _555 = _543.z;
            if (_555 > 1.0)
            {
                _774 = 0.0;
                break;
            }
            float _562 = 1.0 - (20.0 * shadowTexel);
            vec2 _566 = _543.xy - vec2(0.5);
            vec2 _571 = abs((_566 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _575 = max(_571.x, _571.y) * 2.0;
            bool _582;
            if (_575 >= _562)
            {
                _582 = shadowCount > 1;
            }
            else
            {
                _582 = false;
            }
            int _583 = int(_582);
            bool _584 = false;
            bool _585 = true;
            float _601;
            if (!_582)
            {
                _601 = _575;
            }
            else
            {
                vec2 _596 = abs((_566 * shadowAreas[1].x) + shadowAreas[1].yz);
                _601 = max(_596.x, _596.y) * 2.0;
            }
            if (_601 >= _562)
            {
                _774 = 0.0;
                break;
            }
            float _610 = _544.x;
            float _611 = _545.y;
            float _613 = _544.y;
            float _614 = _545.x;
            float _617 = _544.z;
            float _619 = _545.z;
            vec3 _649 = vec3(_544.xy * shadowAreas[_583].x, _617);
            vec3 _654 = vec3(_545.xy * shadowAreas[_583].x, _619);
            int _657 = 0;
            int _658 = 0;
            float _664 = shadowTexel * 0.75;
            float _665 = _555 - ((shadowTexelDepth / shadowAreas[_583].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_551 * _551, 1.0)) / _551, ((length(vec2((_617 * _611) - (_613 * _619), (_610 * _619) - (_617 * _614))) / max(abs((_610 * _611) - (_613 * _614)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _671 = abs(_649.xy) + abs(_654.xy);
            float _675 = max(max(_671.x, _671.y), 1.0000000116860974230803549289703e-07);
            float _678 = min(1.0, (10.0 * shadowTexel) / _675);
            float _679 = 0.560000002384185791015625 * _678;
            vec3 _680 = _649 * _679;
            float _681 = 0.189999997615814208984375 * _678;
            vec3 _682 = _649 * _681;
            vec3 _683 = _654 * _679;
            vec3 _684 = _654 * _681;
            float _686 = shadowTexel * (-0.75);
            vec3 _688 = (_682 + _683) + vec3(_686, _686, 0.0);
            vec2 _692 = vec2(float(_583 - 2 * (_583 / 2)), 0.0) + vec3(((_566 * shadowAreas[_583].x) + vec2(0.5)) + shadowAreas[_583].yz, _665).xy;
            vec3 _705 = (_680 - _684) + vec3(_664, _686, 0.0);
            vec3 _719 = (_684 - _680) + vec3(_686, _664, 0.0);
            vec3 _733 = (vec3(_664, _664, 0.0) - _682) - _683;
            float _746 = 2.5 * shadowTexel;
            float _757 = clamp(((((((textureLod(shadowMap, vec3((_692 + _688.xy) * shadowSpace, _665 + min(_688.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_692 + _705.xy) * shadowSpace, _665 + min(_705.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_692 + _719.xy) * shadowSpace, _665 + min(_719.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_692 + _733.xy) * shadowSpace, _665 + min(_733.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _746 / clamp(1.5 * _675, shadowTexel * 0.3125, _746), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _758 = 2;
            int _759 = 1;
            float _773;
            if ((_582 ? 2 : 1) < shadowCount)
            {
                _773 = 1.0 - _757;
            }
            else
            {
                _773 = (1.0 - _757) * clamp((_562 - _601) * 8.3333339691162109375, 0.0, 1.0);
            }
            _774 = _773;
            break;
        } while(false);
        float _821;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _821 = 1.0;
                break;
            }
            vec2 _798 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _800 = abs(_798 - vec2(0.5));
            _821 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _798, 0.0).x, clamp((0.5 - max(_800.x, _800.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _825 = _502 + (((sunColor * clamp(dot(_325, _348), 0.0, 1.0)) * (_341 + (_343 * min((_522 * _522) / (max(_515 * _515, 0.100000001490116119384765625) * ((_350 * 4.0) + 2.0)), 64.0)))) * ((1.0 - _774) * _821));
    }
    else
    {
        _825 = _502;
    }
    vec3 _827;
    _827 = _825;
    vec3 _828;
    int _830 = 0;
    for (;;)
    {
        bool _840;
        if (_830 < 32)
        {
            _840 = _830 < lightCount;
        }
        else
        {
            _840 = false;
        }
        if (_840)
        {
            vec3 _845 = lightPlace[_830].xyz - pass_TEXCOORD0;
            float _846 = dot(_845, _845);
            float _849 = lightPlace[_830].w * lightPlace[_830].w;
            if (_846 < _849)
            {
                int _860 = int(lightColor[_830].w);
                int _861 = _860 & 3;
                vec3 _874;
                if (_861 >= 2)
                {
                    _874 = _845 + (lightSide[_830].xyz * clamp((-dot(_845, lightSide[_830].xyz)) / max(dot(lightSide[_830].xyz, lightSide[_830].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _874 = _845;
                }
                float _875 = dot(_874, _874);
                vec3 _878 = _874 * inversesqrt(max(_875, 9.9999999747524270787835121154785e-07));
                float _879 = _846 / _849;
                float _882 = clamp(1.0 - (_879 * _879), 0.0, 1.0);
                float _888 = (_882 * _882) / max(_875, max(lightAim[_830].w * lightAim[_830].w, 0.00999999977648258209228515625));
                float _912;
                if (_861 == 1)
                {
                    float _900 = clamp((dot(-_878, lightAim[_830].xyz) - lightSide[_830].x) * lightSide[_830].y, 0.0, 1.0);
                    _912 = _888 * (_900 * _900);
                }
                else
                {
                    float _911;
                    if (_861 == 2)
                    {
                        _911 = _888 * clamp(-dot(_878, lightAim[_830].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _911 = _888;
                    }
                    _912 = _911;
                }
                bvec3 _915 = bvec3((_860 & 64) != 0);
                vec3 _923 = normalize(_878 + _239);
                vec3 _924 = cross(_325, _923);
                float _926 = clamp(dot(_878, _923), 0.0, 1.0);
                float _929 = clamp(dot(_325, _923), 0.0, 1.0) * _350;
                float _933 = _350 / (dot(_924, _924) + (_929 * _929));
                _828 = _827 + ((min(lightColor[_830].xyz * _912, vec3(1000.0)) * clamp(dot(_325, _878), 0.0, 1.0)) * (vec3(_915.x ? vec3(0.0).x : _341.x, _915.y ? vec3(0.0).y : _341.y, _915.z ? vec3(0.0).z : _341.z) + (_343 * min((_933 * _933) / (max(_926 * _926, 0.100000001490116119384765625) * ((_350 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _828 = _827;
            }
            _827 = _828;
            _830++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _965;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _958 = texture(texture5, pass_TEXCOORD1).xyz;
        _965 = surfaceGlow.xyz * (_958 * ((_958 * ((_958 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _965 = surfaceGlow.xyz;
    }
    vec3 _969 = (_827 + _965) * exposure;
    vec3 _1042;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1042 = _969;
            break;
        }
        vec3 _977 = pass_TEXCOORD0 - viewPos;
        float _979 = max(length(_977), 0.001000000047497451305389404296875);
        float _981 = dot(_977, sunDirection) / _979;
        float _984 = airAhead * airAhead;
        float _990 = inversesqrt(max((1.0 + _984) - ((2.0 * airAhead) * _981), 9.9999997473787516355514526367188e-05));
        float _1019 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1022 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1023 = _1022 - _1019;
        float _1037;
        if (abs(_1023) > 0.001000000047497451305389404296875)
        {
            _1037 = (exp(-_1019) - exp(-_1022)) / _1023;
        }
        else
        {
            _1037 = exp(-_1019);
        }
        _1042 = mix(((airEven * (1.0 + (_981 * _981))) + (airForward * ((((1.0 - _984) * _990) * _990) * _990))) + airAround, _969, exp((-airHides) * (_979 * _1037)));
        break;
    } while(false);
    vec3 _1080;
    if (isUnbounded != 0)
    {
        _1080 = _1042;
    }
    else
    {
        vec3 _1079;
        do
        {
            float _1055 = max(_1042.x, max(_1042.y, _1042.z));
            if (_1055 < 0.7599999904632568359375)
            {
                _1079 = _1042;
                break;
            }
            float _1061 = 1.0 - (0.0576000027358531951904296875 / (_1055 + (-0.519999980926513671875)));
            _1079 = mix(mix(vec3(_1061), (_1042 * _1061) / vec3(_1055), vec3(1.0 / ((0.1500000059604644775390625 * (_1055 - _1061)) + 1.0))), mix(_1042, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1042, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1042)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1080 = _1079;
    }
    bool _1085;
    vec3 _1103;
    do
    {
        _1085 = mistAhead.w <= 0.0;
        if (_1085)
        {
            _1103 = viewPos;
            break;
        }
        vec3 _1090 = pass_TEXCOORD0 - mistEye;
        _1103 = mistEye + (_1090 * min(1.0 / max(dot(_1090, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1175;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1175 = _1080;
            break;
        }
        vec3 _1111 = pass_TEXCOORD0 - _1103;
        float _1116 = sqrt(dot(_1111, _1111) * dot(sunDirection.xz, sunDirection.xz));
        float _1125;
        if (_1116 > 9.9999997473787516355514526367188e-05)
        {
            _1125 = clamp(dot(_1111.xz, sunDirection.xz) / _1116, 0.0, 1.0);
        }
        else
        {
            _1125 = 0.0;
        }
        float _1152 = max((_1103.y - fogFloor) * fogThinning, -4.0);
        float _1155 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1156 = _1155 - _1152;
        float _1170;
        if (abs(_1156) > 0.001000000047497451305389404296875)
        {
            _1170 = (exp(-_1152) - exp(-_1155)) / _1156;
        }
        else
        {
            _1170 = exp(-_1152);
        }
        _1175 = mix(mix(fogColor, fogSunColor, vec3(_1125)) + (fogGlow * pow(clamp(dot(normalize(_1111), sunDirection), 0.0, 1.0), 12.0)), _1080, vec3(exp(((-fogThickness) * length(_1111)) * _1170)));
        break;
    } while(false);
    vec3 _1309;
    do
    {
        if (_1085)
        {
            _1309 = _1175;
            break;
        }
        vec3 _1182 = pass_TEXCOORD0 - mistEye;
        float _1186 = dot(_1182, mistAhead.xyz);
        vec2 _1200 = vec2(0.5) + ((vec2(dot(_1182, mistAcross.xyz), dot(_1182, mistUpward.xyz)) * 0.5) / vec2(max(_1186, 9.9999997473787516355514526367188e-05)));
        float _1208 = sqrt(clamp(_1186 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1211 = floor(_1208 + (-0.5));
        float _1212 = (_1208 - 1.0) - _1211;
        float _1213 = _1211 - 1.0;
        vec4 _1238;
        do
        {
            if (_1213 < 0.0)
            {
                _1238 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1228 = mistTile.xy * 0.5;
            _1238 = textureLod(mistMap, (vec2(_1213 - mistTile.z * trunc(_1213 / mistTile.z), floor(_1213 / mistTile.z)) + clamp(_1200, _1228, vec2(1.0) - _1228)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1239 = 0.5 - _1212;
        float _1245 = min(_1211 + 1.0, mistUpward.w - 1.0);
        vec4 _1270;
        do
        {
            if (_1245 < 0.0)
            {
                _1270 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1260 = mistTile.xy * 0.5;
            _1270 = textureLod(mistMap, (vec2(_1245 - mistTile.z * trunc(_1245 / mistTile.z), floor(_1245 / mistTile.z)) + clamp(_1200, _1260, vec2(1.0) - _1260)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1271 = 0.5 + _1212;
        vec4 _1299;
        do
        {
            if (_1211 < 0.0)
            {
                _1299 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1289 = mistTile.xy * 0.5;
            _1299 = textureLod(mistMap, (vec2(_1211 - mistTile.z * trunc(_1211 / mistTile.z), floor(_1211 / mistTile.z)) + clamp(_1200, _1289, vec2(1.0) - _1289)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1304 = ((_1238 * ((0.5 * _1239) * _1239)) + (_1299 * (0.75 - (_1212 * _1212)))) + (_1270 * ((0.5 * _1271) * _1271));
        _1309 = (_1175 * _1304.w) + _1304.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1309, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _219);
}
