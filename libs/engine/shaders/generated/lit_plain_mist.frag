// Made from lit_plain_mist.frag.hlsl by tools/build_shaders.py; edit that file instead. c820fef1a08e492f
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
uniform vec4 surfaceWet;
uniform float surfaceWetness;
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
uniform sampler2D mistMap;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _230 = texture(texture0, pass_TEXCOORD1);
    vec4 _235 = (_230 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _236 = _235.xyz;
    vec3 _241 = _236 * ((_236 * ((_236 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _246 = normalize(pass_TEXCOORD3);
    vec3 _250 = normalize(viewPos - pass_TEXCOORD0);
    float _263;
    if ((surfaceMaps & 1) != 0)
    {
        _263 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _263 = surfaceNumbers.x;
    }
    float _274;
    if ((surfaceMaps & 4) != 0)
    {
        _274 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _274 = surfaceNumbers.y;
    }
    float _284;
    if ((surfaceMaps & 8) != 0)
    {
        _284 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _284 = 1.0;
    }
    vec3 _336;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _299 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _300 = dFdx(pass_TEXCOORD1);
        vec2 _301 = dFdy(pass_TEXCOORD1);
        vec3 _302 = dFdx(pass_TEXCOORD0);
        vec3 _304 = cross(dFdy(pass_TEXCOORD0), _246);
        vec3 _305 = cross(_246, _302);
        vec3 _310 = (_304 * _300.x) + (_305 * _301.x);
        vec3 _315 = (_304 * _300.y) + (_305 * _301.y);
        float _324 = inversesqrt(max(max(dot(_310, _310), dot(_315, _315)), 9.9999996826552253889678874634872e-21)) * ((dot(_302, _304) < 0.0) ? (-1.0) : 1.0);
        _336 = normalize((((_310 * _324) * _299.x) - ((_315 * _324) * _299.y)) + (_246 * _299.z));
    }
    else
    {
        _336 = _246;
    }
    vec3 _384;
    float _385;
    if (surfaceWetness > 0.0)
    {
        vec3 _342 = pass_TEXCOORD0 * 9.0;
        float _343 = _342.x;
        float _344 = _342.z;
        float _352 = _342.y;
        float _377 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_343 + (2.099999904632568359375 * sin(_344 * 0.699999988079071044921875))) + sin((_344 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_343 * 0.800000011920928955078125) + _352)))) + (0.5 * sin(((_343 + _344) * 2.900000095367431640625) + (_352 * 2.0)))) * 0.01200000010430812835693359375)));
        _384 = _241 * mix(1.0, 0.5, _377 * (1.0 - _263));
        _385 = mix(_274, min(_274, 0.180000007152557373046875), _377);
    }
    else
    {
        _384 = _241;
        _385 = _274;
    }
    float _386 = clamp(_385, 0.07999999821186065673828125, 1.0);
    vec3 _387 = dFdx(_336);
    vec3 _388 = dFdy(_336);
    float _393 = _386 * _386;
    float _399 = sqrt(sqrt(clamp((_393 * _393) + min(0.25 * (dot(_387, _387) + dot(_388, _388)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _401 = _384 * (1.0 - _263);
    vec3 _408 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _384, vec3(_263));
    vec3 _413 = normalize(sunDirection);
    float _414 = _399 * _399;
    float _415 = max(_414, 0.02999999932944774627685546875);
    vec3 _416 = _336 * _336;
    float _422 = _416.x;
    float _429 = _416.y;
    float _437 = _416.z;
    vec3 _440 = (((ambientCube[int(_336.x < 0.0)] * _422) + (ambientCube[(_336.y < 0.0) ? 3 : 2] * _429)) + (ambientCube[(_336.z < 0.0) ? 5 : 4] * _437)).xyz;
    float _488;
    vec3 _489;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _449 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _454 = _246 * _246;
        vec3 _482 = ((_449 * _449) * bakedRange) * clamp(_440 / max((((ambientCube[int(_246.x < 0.0)] * _454.x) + (ambientCube[(_246.y < 0.0) ? 3 : 2] * _454.y)) + (ambientCube[(_246.z < 0.0) ? 5 : 4] * _454.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _488 = clamp(dot(_482, vec3(0.333000004291534423828125)) / max(dot(_440, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _489 = _482;
    }
    else
    {
        _488 = 1.0;
        _489 = _440;
    }
    vec3 _495 = reflect(-_250, _336);
    vec4 _497 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _399) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _498 = _497.x;
    vec2 _508 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_498 * _498, exp2((-9.27999973297119140625) * max(dot(_336, _250), 0.001000000047497451305389404296875))) * _498) + _497.y)) + _497.zw;
    vec3 _567;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _526 = _495 * _495;
            _567 = (((ambientCube[int(_495.x < 0.0)] * _526.x) + (ambientCube[(_495.y < 0.0) ? 3 : 2] * _526.y)) + (ambientCube[(_495.z < 0.0) ? 5 : 4] * _526.z)).xyz;
            break;
        }
        float _555 = _495.y;
        _567 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_555, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _414, 0.0199999995529651641845703125 + _414, _555)));
        break;
    } while(false);
    vec3 _571 = (((_489 * (1.0 + surfaceMoreSky)) * _401) + ((_567 * _488) * ((_408 * _508.x) + vec3(_508.y * clamp(50.0 * _408.y, 0.0, 1.0))))) * _284;
    vec3 _603;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _577 = -_336;
        _603 = _571 + ((((((ambientCube[int(_577.x < 0.0)] * _422) + (ambientCube[(_577.y < 0.0) ? 3 : 2] * _429)) + (ambientCube[(_577.z < 0.0) ? 5 : 4] * _437)).xyz * surfaceGlow.w) * _401) * _284);
    }
    else
    {
        _603 = _571;
    }
    vec3 _932;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _849;
        do
        {
            vec3 _618 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _619 = dFdx(_618);
            vec3 _620 = dFdy(_618);
            if (shadowsEnabled == 0)
            {
                _849 = 0.0;
                break;
            }
            float _626 = dot(_246, _413);
            if (_626 <= 0.0)
            {
                _849 = 1.0;
                break;
            }
            float _630 = _618.z;
            if (_630 > 1.0)
            {
                _849 = 0.0;
                break;
            }
            float _637 = 1.0 - (32.0 * shadowTexel);
            vec2 _641 = _618.xy - vec2(0.5);
            vec2 _646 = abs((_641 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _650 = max(_646.x, _646.y) * 2.0;
            bool _657;
            if (_650 >= _637)
            {
                _657 = shadowCount > 1;
            }
            else
            {
                _657 = false;
            }
            int _658 = int(_657);
            bool _659 = false;
            bool _660 = true;
            float _676;
            if (!_657)
            {
                _676 = _650;
            }
            else
            {
                vec2 _671 = abs((_641 * shadowAreas[1].x) + shadowAreas[1].yz);
                _676 = max(_671.x, _671.y) * 2.0;
            }
            if (_676 >= _637)
            {
                _849 = 0.0;
                break;
            }
            float _685 = _619.x;
            float _686 = _620.y;
            float _688 = _619.y;
            float _689 = _620.x;
            float _692 = _619.z;
            float _694 = _620.z;
            vec3 _724 = vec3(_619.xy * shadowAreas[_658].x, _692);
            vec3 _729 = vec3(_620.xy * shadowAreas[_658].x, _694);
            int _732 = 0;
            int _733 = 0;
            float _739 = shadowTexel * 0.75;
            float _740 = _630 - ((shadowTexelDepth / shadowAreas[_658].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_626 * _626, 1.0)) / _626, ((length(vec2((_692 * _686) - (_688 * _694), (_685 * _694) - (_692 * _689))) / max(abs((_685 * _686) - (_688 * _689)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _746 = abs(_724.xy) + abs(_729.xy);
            float _750 = max(max(_746.x, _746.y), 1.0000000116860974230803549289703e-07);
            float _753 = min(1.0, (10.0 * shadowTexel) / _750);
            float _754 = 0.560000002384185791015625 * _753;
            vec3 _755 = _724 * _754;
            float _756 = 0.189999997615814208984375 * _753;
            vec3 _757 = _724 * _756;
            vec3 _758 = _729 * _754;
            vec3 _759 = _729 * _756;
            float _761 = shadowTexel * (-0.75);
            vec3 _763 = (_757 + _758) + vec3(_761, _761, 0.0);
            vec2 _767 = vec2(float(_658 - 2 * (_658 / 2)), 0.0) + vec3(((_641 * shadowAreas[_658].x) + vec2(0.5)) + shadowAreas[_658].yz, _740).xy;
            vec3 _780 = (_755 - _759) + vec3(_739, _761, 0.0);
            vec3 _794 = (_759 - _755) + vec3(_761, _739, 0.0);
            vec3 _808 = (vec3(_739, _739, 0.0) - _757) - _758;
            float _821 = 2.5 * shadowTexel;
            float _832 = clamp(((((((textureLod(shadowMap, vec3((_767 + _763.xy) * shadowSpace, _740 + min(_763.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_767 + _780.xy) * shadowSpace, _740 + min(_780.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_767 + _794.xy) * shadowSpace, _740 + min(_794.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_767 + _808.xy) * shadowSpace, _740 + min(_808.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _821 / clamp(1.5 * _750, shadowTexel * 0.3125, _821), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _833 = 2;
            int _834 = 1;
            float _848;
            if ((_657 ? 2 : 1) < shadowCount)
            {
                _848 = 1.0 - _832;
            }
            else
            {
                _848 = (1.0 - _832) * clamp((_637 - _676) * 8.3333339691162109375, 0.0, 1.0);
            }
            _849 = _848;
            break;
        } while(false);
        float _851 = dot(_336, _413);
        vec3 _854 = normalize(_413 + _250);
        vec3 _855 = cross(_336, _854);
        float _857 = clamp(dot(_413, _854), 0.0, 1.0);
        float _860 = clamp(dot(_336, _854), 0.0, 1.0) * _415;
        float _864 = _415 / (dot(_855, _855) + (_860 * _860));
        float _928;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _928 = 1.0;
                break;
            }
            vec2 _905 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _907 = abs(_905 - vec2(0.5));
            _928 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _905, 0.0).x, clamp((0.5 - max(_907.x, _907.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _932 = _603 + ((((sunColor * clamp(_851, 0.0, 1.0)) * (_401 + (_408 * min((_864 * _864) / (max(_857 * _857, 0.100000001490116119384765625) * ((_415 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _401) * (surfaceGlow.w * clamp(-_851, 0.0, 1.0)))) * ((1.0 - _849) * _928));
    }
    else
    {
        _932 = _603;
    }
    vec3 _934;
    _934 = _932;
    vec3 _935;
    int _937 = 0;
    for (;;)
    {
        bool _947;
        if (_937 < 32)
        {
            _947 = _937 < lightCount;
        }
        else
        {
            _947 = false;
        }
        if (_947)
        {
            vec3 _952 = lightPlace[_937].xyz - pass_TEXCOORD0;
            float _953 = dot(_952, _952);
            float _956 = lightPlace[_937].w * lightPlace[_937].w;
            if (_953 < _956)
            {
                int _968 = int(lightColor[_937].w) & 3;
                vec3 _981;
                if (_968 >= 2)
                {
                    _981 = _952 + (lightSide[_937].xyz * clamp((-dot(_952, lightSide[_937].xyz)) / max(dot(lightSide[_937].xyz, lightSide[_937].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _981 = _952;
                }
                float _982 = dot(_981, _981);
                vec3 _985 = _981 * inversesqrt(max(_982, 9.9999999747524270787835121154785e-07));
                float _986 = _953 / _956;
                float _989 = clamp(1.0 - (_986 * _986), 0.0, 1.0);
                float _995 = (_989 * _989) / max(_982, max(lightAim[_937].w * lightAim[_937].w, 0.00999999977648258209228515625));
                float _1019;
                if (_968 == 1)
                {
                    float _1007 = clamp((dot(-_985, lightAim[_937].xyz) - lightSide[_937].x) * lightSide[_937].y, 0.0, 1.0);
                    _1019 = _995 * (_1007 * _1007);
                }
                else
                {
                    float _1018;
                    if (_968 == 2)
                    {
                        _1018 = _995 * clamp(-dot(_985, lightAim[_937].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1018 = _995;
                    }
                    _1019 = _1018;
                }
                bvec3 _1028 = bvec3((int(lightColor[_937].w) & 64) != 0);
                vec3 _1033 = normalize(_985 + _250);
                vec3 _1034 = cross(_336, _1033);
                float _1036 = clamp(dot(_985, _1033), 0.0, 1.0);
                float _1039 = clamp(dot(_336, _1033), 0.0, 1.0) * _415;
                float _1043 = _415 / (dot(_1034, _1034) + (_1039 * _1039));
                _935 = _934 + ((min(lightColor[_937].xyz * _1019, vec3(1000.0)) * clamp(dot(_336, _985), 0.0, 1.0)) * (vec3(_1028.x ? vec3(0.0).x : _401.x, _1028.y ? vec3(0.0).y : _401.y, _1028.z ? vec3(0.0).z : _401.z) + (_408 * min((_1043 * _1043) / (max(_1036 * _1036, 0.100000001490116119384765625) * ((_415 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _935 = _934;
            }
            _934 = _935;
            _937++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1075;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1068 = texture(texture5, pass_TEXCOORD1).xyz;
        _1075 = surfaceGlow.xyz * (_1068 * ((_1068 * ((_1068 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1075 = surfaceGlow.xyz;
    }
    vec3 _1079 = (_934 + _1075) * exposure;
    vec3 _1152;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1152 = _1079;
            break;
        }
        vec3 _1087 = pass_TEXCOORD0 - viewPos;
        float _1089 = max(length(_1087), 0.001000000047497451305389404296875);
        float _1091 = dot(_1087, sunDirection) / _1089;
        float _1094 = airAhead * airAhead;
        float _1100 = inversesqrt(max((1.0 + _1094) - ((2.0 * airAhead) * _1091), 9.9999997473787516355514526367188e-05));
        float _1129 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1132 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1133 = _1132 - _1129;
        float _1147;
        if (abs(_1133) > 0.001000000047497451305389404296875)
        {
            _1147 = (exp(-_1129) - exp(-_1132)) / _1133;
        }
        else
        {
            _1147 = exp(-_1129);
        }
        _1152 = mix(((airEven * (1.0 + (_1091 * _1091))) + (airForward * ((((1.0 - _1094) * _1100) * _1100) * _1100))) + airAround, _1079, exp((-airHides) * (_1089 * _1147)));
        break;
    } while(false);
    vec3 _1190;
    if (isUnbounded != 0)
    {
        _1190 = _1152;
    }
    else
    {
        vec3 _1189;
        do
        {
            float _1165 = max(_1152.x, max(_1152.y, _1152.z));
            if (_1165 < 0.7599999904632568359375)
            {
                _1189 = _1152;
                break;
            }
            float _1171 = 1.0 - (0.0576000027358531951904296875 / (_1165 + (-0.519999980926513671875)));
            _1189 = mix(mix(vec3(_1171), (_1152 * _1171) / vec3(_1165), vec3(1.0 / ((0.1500000059604644775390625 * (_1165 - _1171)) + 1.0))), mix(_1152, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1152, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1152)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1190 = _1189;
    }
    bool _1195;
    vec3 _1213;
    do
    {
        _1195 = mistAhead.w <= 0.0;
        if (_1195)
        {
            _1213 = viewPos;
            break;
        }
        vec3 _1200 = pass_TEXCOORD0 - mistEye;
        _1213 = mistEye + (_1200 * min(1.0 / max(dot(_1200, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1285;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1285 = _1190;
            break;
        }
        vec3 _1221 = pass_TEXCOORD0 - _1213;
        float _1226 = sqrt(dot(_1221, _1221) * dot(sunDirection.xz, sunDirection.xz));
        float _1235;
        if (_1226 > 9.9999997473787516355514526367188e-05)
        {
            _1235 = clamp(dot(_1221.xz, sunDirection.xz) / _1226, 0.0, 1.0);
        }
        else
        {
            _1235 = 0.0;
        }
        float _1262 = max((_1213.y - fogFloor) * fogThinning, -4.0);
        float _1265 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1266 = _1265 - _1262;
        float _1280;
        if (abs(_1266) > 0.001000000047497451305389404296875)
        {
            _1280 = (exp(-_1262) - exp(-_1265)) / _1266;
        }
        else
        {
            _1280 = exp(-_1262);
        }
        _1285 = mix(mix(fogColor, fogSunColor, vec3(_1235)) + (fogGlow * pow(clamp(dot(normalize(_1221), sunDirection), 0.0, 1.0), 12.0)), _1190, vec3(exp(((-fogThickness) * length(_1221)) * _1280)));
        break;
    } while(false);
    vec3 _1419;
    do
    {
        if (_1195)
        {
            _1419 = _1285;
            break;
        }
        vec3 _1292 = pass_TEXCOORD0 - mistEye;
        float _1296 = dot(_1292, mistAhead.xyz);
        vec2 _1310 = vec2(0.5) + ((vec2(dot(_1292, mistAcross.xyz), dot(_1292, mistUpward.xyz)) * 0.5) / vec2(max(_1296, 9.9999997473787516355514526367188e-05)));
        float _1318 = sqrt(clamp(_1296 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1321 = floor(_1318 + (-0.5));
        float _1322 = (_1318 - 1.0) - _1321;
        float _1323 = _1321 - 1.0;
        vec4 _1348;
        do
        {
            if (_1323 < 0.0)
            {
                _1348 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1338 = mistTile.xy * 0.5;
            _1348 = textureLod(mistMap, (vec2(_1323 - mistTile.z * trunc(_1323 / mistTile.z), floor(_1323 / mistTile.z)) + clamp(_1310, _1338, vec2(1.0) - _1338)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1349 = 0.5 - _1322;
        float _1355 = min(_1321 + 1.0, mistUpward.w - 1.0);
        vec4 _1380;
        do
        {
            if (_1355 < 0.0)
            {
                _1380 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1370 = mistTile.xy * 0.5;
            _1380 = textureLod(mistMap, (vec2(_1355 - mistTile.z * trunc(_1355 / mistTile.z), floor(_1355 / mistTile.z)) + clamp(_1310, _1370, vec2(1.0) - _1370)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1381 = 0.5 + _1322;
        vec4 _1409;
        do
        {
            if (_1321 < 0.0)
            {
                _1409 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1399 = mistTile.xy * 0.5;
            _1409 = textureLod(mistMap, (vec2(_1321 - mistTile.z * trunc(_1321 / mistTile.z), floor(_1321 / mistTile.z)) + clamp(_1310, _1399, vec2(1.0) - _1399)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1414 = ((_1348 * ((0.5 * _1349) * _1349)) + (_1409 * (0.75 - (_1322 * _1322)))) + (_1380 * ((0.5 * _1381) * _1381));
        _1419 = (_1285 * _1414.w) + _1414.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1419, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _235.w);
}
