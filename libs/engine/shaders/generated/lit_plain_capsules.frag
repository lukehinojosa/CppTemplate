// Made from lit_plain_capsules.frag.hlsl by tools/build_shaders.py; edit that file instead. 83b8767cd2e3f0da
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
    vec4 _219 = texture(texture0, pass_TEXCOORD1);
    vec4 _224 = (_219 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _225 = _224.xyz;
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
    float _450;
    _450 = 0.0;
    float _451;
    int _453 = 0;
    for (;;)
    {
        bool _463;
        if (_453 < 16)
        {
            _463 = _453 < capsuleCount;
        }
        else
        {
            _463 = false;
        }
        if (_463)
        {
            vec3 _468 = capsuleBodies[_453].xyz - pass_TEXCOORD0;
            if (dot(_468, _468) > (capsuleBodies[_453].w * capsuleBodies[_453].w))
            {
                _451 = _450;
                int _454 = _453 + 1;
                _450 = _451;
                _453 = _454;
                continue;
            }
            int _478 = int(capsuleParts[_453].x);
            int _481 = int(capsuleParts[_453].y);
            float _483;
            _483 = _450;
            float _484;
            int _486 = _478;
            for (;;)
            {
                bool _495;
                if (_486 < (_478 + _481))
                {
                    _495 = _486 < 96;
                }
                else
                {
                    _495 = false;
                }
                if (_495)
                {
                    vec3 _505 = ((capsuleFrom[_486].xyz + capsuleTo[_486].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_505, _505) < (capsuleTo[_486].w * capsuleTo[_486].w))
                    {
                        vec3 _514 = capsuleFrom[_486].xyz - pass_TEXCOORD0;
                        vec3 _515 = capsuleTo[_486].xyz - pass_TEXCOORD0;
                        vec3 _516 = _515 - _514;
                        float _518 = max(dot(_516, _516), 9.9999999392252902907785028219223e-09);
                        float _521 = (-dot(_514, _516)) / _518;
                        vec3 _524 = _514 + (_516 * clamp(_521, 0.0, 1.0));
                        float _526 = max(length(_524), capsuleFrom[_486].w);
                        float _531 = inversesqrt(_518);
                        vec3 _532 = _516 * _531;
                        float _534 = max(length(_514), capsuleFrom[_486].w);
                        float _536 = max(length(_515), capsuleFrom[_486].w);
                        float _562 = capsuleTo[_486].w - ((0.5 * _518) * _531);
                        _484 = _483 + ((clamp((((dot(_325, _514) / _534) + (dot(_325, _515) / _536)) + ((2.0 * dot(_325, _524)) / _526)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _526) * _526) / max(_562 * _562, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_486].w * capsuleFrom[_486].w) / (_526 * _526)) + (((0.6366198062896728515625 * capsuleFrom[_486].w) / max(length(_514 + (_516 * _521)), capsuleFrom[_486].w)) * abs((dot(_515, _532) / _536) - (dot(_514, _532) / _534)))));
                    }
                    else
                    {
                        _484 = _483;
                    }
                    _483 = _484;
                    _486++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _451 = _483;
            int _454 = _453 + 1;
            _450 = _451;
            _453 = _454;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _626;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _585 = _426 * _426;
            _626 = (((ambientCube[int(_426.x < 0.0)] * _585.x) + (ambientCube[(_426.y < 0.0) ? 3 : 2] * _585.y)) + (ambientCube[(_426.z < 0.0) ? 5 : 4] * _585.z)).xyz;
            break;
        }
        float _614 = _426.y;
        _626 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_614, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _349, 0.0199999995529651641845703125 + _349, _614)));
        break;
    } while(false);
    vec3 _630 = ((_424 * _341) + ((_626 * _423) * ((_343 * _439.x) + vec3(_439.y * clamp(50.0 * _343.y, 0.0, 1.0))))) * (_273 * exp(-_450));
    vec3 _1115;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _645;
        int _649;
        float _876;
        do
        {
            _645 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _646 = dFdx(_645);
            vec3 _647 = dFdy(_645);
            _649 = shadowsEnabled;
            if (_649 == 0)
            {
                _876 = 0.0;
                break;
            }
            float _653 = dot(_235, _348);
            if (_653 <= 0.0)
            {
                _876 = 1.0;
                break;
            }
            if (_645.z > 1.0)
            {
                _876 = 0.0;
                break;
            }
            float _664 = 1.0 - (32.0 * shadowTexel);
            vec2 _668 = _645.xy - vec2(0.5);
            vec2 _673 = abs((_668 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _677 = max(_673.x, _673.y) * 2.0;
            bool _684;
            if (_677 >= _664)
            {
                _684 = shadowCount > 1;
            }
            else
            {
                _684 = false;
            }
            int _685 = int(_684);
            bool _686 = false;
            bool _687 = true;
            float _703;
            if (!_684)
            {
                _703 = _677;
            }
            else
            {
                vec2 _698 = abs((_668 * shadowAreas[1].x) + shadowAreas[1].yz);
                _703 = max(_698.x, _698.y) * 2.0;
            }
            if (_703 >= _664)
            {
                _876 = 0.0;
                break;
            }
            float _712 = _646.x;
            float _713 = _647.y;
            float _715 = _646.y;
            float _716 = _647.x;
            float _719 = _646.z;
            float _721 = _647.z;
            vec3 _751 = vec3(_646.xy * shadowAreas[_685].x, _719);
            vec3 _756 = vec3(_647.xy * shadowAreas[_685].x, _721);
            int _759 = 0;
            int _760 = 0;
            float _766 = shadowTexel * 0.75;
            float _767 = _645.z - ((shadowTexelDepth / shadowAreas[_685].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_653 * _653, 1.0)) / _653, ((length(vec2((_719 * _713) - (_715 * _721), (_712 * _721) - (_719 * _716))) / max(abs((_712 * _713) - (_715 * _716)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _773 = abs(_751.xy) + abs(_756.xy);
            float _777 = max(max(_773.x, _773.y), 1.0000000116860974230803549289703e-07);
            float _780 = min(1.0, (10.0 * shadowTexel) / _777);
            float _781 = 0.560000002384185791015625 * _780;
            vec3 _782 = _751 * _781;
            float _783 = 0.189999997615814208984375 * _780;
            vec3 _784 = _751 * _783;
            vec3 _785 = _756 * _781;
            vec3 _786 = _756 * _783;
            float _788 = shadowTexel * (-0.75);
            vec3 _790 = (_784 + _785) + vec3(_788, _788, 0.0);
            vec2 _794 = vec2(float(_685 - 2 * (_685 / 2)), 0.0) + vec3(((_668 * shadowAreas[_685].x) + vec2(0.5)) + shadowAreas[_685].yz, _767).xy;
            vec3 _807 = (_782 - _786) + vec3(_766, _788, 0.0);
            vec3 _821 = (_786 - _782) + vec3(_788, _766, 0.0);
            vec3 _835 = (vec3(_766, _766, 0.0) - _784) - _785;
            float _848 = 2.5 * shadowTexel;
            float _859 = clamp(((((((textureLod(shadowMap, vec3((_794 + _790.xy) * shadowSpace, _767 + min(_790.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_794 + _807.xy) * shadowSpace, _767 + min(_807.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_794 + _821.xy) * shadowSpace, _767 + min(_821.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_794 + _835.xy) * shadowSpace, _767 + min(_835.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _848 / clamp(1.5 * _777, shadowTexel * 0.3125, _848), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _860 = 2;
            int _861 = 1;
            float _875;
            if ((_684 ? 2 : 1) < shadowCount)
            {
                _875 = 1.0 - _859;
            }
            else
            {
                _875 = (1.0 - _859) * clamp((_664 - _703) * 8.3333339691162109375, 0.0, 1.0);
            }
            _876 = _875;
            break;
        } while(false);
        float _877 = 1.0 - _876;
        bool _884;
        if (_649 != 0)
        {
            _884 = shadowCount == 0;
        }
        else
        {
            _884 = true;
        }
        bool _890;
        if (!_884)
        {
            _890 = _645.z > 1.0;
        }
        else
        {
            _890 = true;
        }
        bool _915;
        if (!_890)
        {
            int _896 = shadowCount - 1;
            vec2 _905 = abs(((_645.xy - vec2(0.5)) * shadowAreas[_896].x) + shadowAreas[_896].yz);
            _915 = (max(_905.x, _905.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _915 = true;
        }
        float _1039;
        if (_915)
        {
            float _921 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _923;
            _923 = 1.0;
            float _924;
            int _926 = 0;
            for (;;)
            {
                bool _936;
                if (_926 < 16)
                {
                    _936 = _926 < capsuleCount;
                }
                else
                {
                    _936 = false;
                }
                if (_936)
                {
                    vec3 _941 = capsuleBodies[_926].xyz - pass_TEXCOORD0;
                    vec3 _945 = _941 - (_348 * clamp(dot(_941, _348), 0.0, 10000.0));
                    if (dot(_945, _945) > (capsuleParts[_926].z * capsuleParts[_926].z))
                    {
                        _924 = _923;
                        int _927 = _926 + 1;
                        _923 = _924;
                        _926 = _927;
                        continue;
                    }
                    int _955 = int(capsuleParts[_926].x);
                    int _958 = int(capsuleParts[_926].y);
                    float _960;
                    _960 = _923;
                    float _961;
                    int _963 = _955;
                    for (;;)
                    {
                        bool _972;
                        if (_963 < (_955 + _958))
                        {
                            _972 = _963 < 96;
                        }
                        else
                        {
                            _972 = false;
                        }
                        if (_972)
                        {
                            float _1037;
                            do
                            {
                                vec3 _980 = capsuleFrom[_963].xyz - pass_TEXCOORD0;
                                vec3 _984 = capsuleTo[_963].xyz - capsuleFrom[_963].xyz;
                                float _986 = max(dot(_984, _984), 9.9999999392252902907785028219223e-09);
                                float _987 = dot(_348, _984);
                                float _989 = dot(_984, _980);
                                float _991 = _986 - (_987 * _987);
                                vec3 _996 = _980 + (_984 * clamp((-_989) / _986, 0.0, 1.0));
                                if (dot(_996, _996) < ((2.25 * capsuleFrom[_963].w) * capsuleFrom[_963].w))
                                {
                                    _1037 = 1.0;
                                    break;
                                }
                                float _1012;
                                if (_991 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1012 = clamp(((dot(_348, _980) * _986) - (_987 * _989)) / _991, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1012 = 0.0;
                                }
                                vec3 _1018 = _980 + (_984 * clamp(((_987 * _1012) - _989) / _986, 0.0, 1.0));
                                float _1020 = clamp(dot(_348, _1018), 0.0, 10000.0);
                                float _1021 = max(_1020, capsuleFrom[_963].w);
                                float _1025 = length(_1018 - (_348 * _1020)) / _1021;
                                float _1026 = capsuleFrom[_963].w / _1021;
                                _1037 = 1.0 - clamp((min(_1025 + _1026, _921) - max(_1025 - _1026, -_921)) / (2.0 * _921), 0.0, 1.0);
                                break;
                            } while(false);
                            _961 = _960 * _1037;
                            _960 = _961;
                            _963++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _924 = _960;
                    int _927 = _926 + 1;
                    _923 = _924;
                    _926 = _927;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1039 = _877 * _923;
        }
        else
        {
            _1039 = _877;
        }
        vec3 _1043 = normalize(_348 + _239);
        vec3 _1044 = cross(_325, _1043);
        float _1046 = clamp(dot(_348, _1043), 0.0, 1.0);
        float _1049 = clamp(dot(_325, _1043), 0.0, 1.0) * _350;
        float _1053 = _350 / (dot(_1044, _1044) + (_1049 * _1049));
        float _1111;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1111 = 1.0;
                break;
            }
            vec2 _1088 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1090 = abs(_1088 - vec2(0.5));
            _1111 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1088, 0.0).x, clamp((0.5 - max(_1090.x, _1090.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1115 = _630 + (((sunColor * clamp(dot(_325, _348), 0.0, 1.0)) * (_341 + (_343 * min((_1053 * _1053) / (max(_1046 * _1046, 0.100000001490116119384765625) * ((_350 * 4.0) + 2.0)), 64.0)))) * (_1039 * _1111));
    }
    else
    {
        _1115 = _630;
    }
    vec3 _1117;
    _1117 = _1115;
    vec3 _1118;
    int _1120 = 0;
    for (;;)
    {
        bool _1130;
        if (_1120 < 32)
        {
            _1130 = _1120 < lightCount;
        }
        else
        {
            _1130 = false;
        }
        if (_1130)
        {
            vec3 _1135 = lightPlace[_1120].xyz - pass_TEXCOORD0;
            float _1136 = dot(_1135, _1135);
            float _1139 = lightPlace[_1120].w * lightPlace[_1120].w;
            if (_1136 < _1139)
            {
                int _1150 = int(lightColor[_1120].w);
                int _1151 = _1150 & 3;
                vec3 _1164;
                if (_1151 >= 2)
                {
                    _1164 = _1135 + (lightSide[_1120].xyz * clamp((-dot(_1135, lightSide[_1120].xyz)) / max(dot(lightSide[_1120].xyz, lightSide[_1120].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1164 = _1135;
                }
                float _1165 = dot(_1164, _1164);
                vec3 _1168 = _1164 * inversesqrt(max(_1165, 9.9999999747524270787835121154785e-07));
                float _1169 = _1136 / _1139;
                float _1172 = clamp(1.0 - (_1169 * _1169), 0.0, 1.0);
                float _1178 = (_1172 * _1172) / max(_1165, max(lightAim[_1120].w * lightAim[_1120].w, 0.00999999977648258209228515625));
                float _1202;
                if (_1151 == 1)
                {
                    float _1190 = clamp((dot(-_1168, lightAim[_1120].xyz) - lightSide[_1120].x) * lightSide[_1120].y, 0.0, 1.0);
                    _1202 = _1178 * (_1190 * _1190);
                }
                else
                {
                    float _1201;
                    if (_1151 == 2)
                    {
                        _1201 = _1178 * clamp(-dot(_1168, lightAim[_1120].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1201 = _1178;
                    }
                    _1202 = _1201;
                }
                bvec3 _1205 = bvec3((_1150 & 64) != 0);
                vec3 _1213 = normalize(_1168 + _239);
                vec3 _1214 = cross(_325, _1213);
                float _1216 = clamp(dot(_1168, _1213), 0.0, 1.0);
                float _1219 = clamp(dot(_325, _1213), 0.0, 1.0) * _350;
                float _1223 = _350 / (dot(_1214, _1214) + (_1219 * _1219));
                vec3 _1235 = (min(lightColor[_1120].xyz * _1202, vec3(1000.0)) * clamp(dot(_325, _1168), 0.0, 1.0)) * (vec3(_1205.x ? vec3(0.0).x : _341.x, _1205.y ? vec3(0.0).y : _341.y, _1205.z ? vec3(0.0).z : _341.z) + (_343 * min((_1223 * _1223) / (max(_1216 * _1216, 0.100000001490116119384765625) * ((_350 * 4.0) + 2.0)), 64.0)));
                bool _1243;
                if (lightColor[_1120].w >= 128.0)
                {
                    _1243 = any(greaterThan(_1235, vec3(0.0)));
                }
                else
                {
                    _1243 = false;
                }
                vec3 _1372;
                if (_1243)
                {
                    float _1247 = max(length(_1135), 0.001000000047497451305389404296875);
                    vec3 _1249 = _1135 / vec3(_1247);
                    float _1254 = max(max(lightAim[_1120].w, 0.0199999995529651641845703125) / _1247, 0.00200000009499490261077880859375);
                    float _1256;
                    _1256 = 1.0;
                    float _1257;
                    int _1259 = 0;
                    for (;;)
                    {
                        bool _1269;
                        if (_1259 < 16)
                        {
                            _1269 = _1259 < capsuleCount;
                        }
                        else
                        {
                            _1269 = false;
                        }
                        if (_1269)
                        {
                            vec3 _1274 = capsuleBodies[_1259].xyz - pass_TEXCOORD0;
                            vec3 _1278 = _1274 - (_1249 * clamp(dot(_1274, _1249), 0.0, _1247));
                            if (dot(_1278, _1278) > (capsuleParts[_1259].z * capsuleParts[_1259].z))
                            {
                                _1257 = _1256;
                                int _1260 = _1259 + 1;
                                _1256 = _1257;
                                _1259 = _1260;
                                continue;
                            }
                            int _1288 = int(capsuleParts[_1259].x);
                            int _1291 = int(capsuleParts[_1259].y);
                            float _1293;
                            _1293 = _1256;
                            float _1294;
                            int _1296 = _1288;
                            for (;;)
                            {
                                bool _1305;
                                if (_1296 < (_1288 + _1291))
                                {
                                    _1305 = _1296 < 96;
                                }
                                else
                                {
                                    _1305 = false;
                                }
                                if (_1305)
                                {
                                    float _1370;
                                    do
                                    {
                                        vec3 _1313 = capsuleFrom[_1296].xyz - pass_TEXCOORD0;
                                        vec3 _1317 = capsuleTo[_1296].xyz - capsuleFrom[_1296].xyz;
                                        float _1319 = max(dot(_1317, _1317), 9.9999999392252902907785028219223e-09);
                                        float _1320 = dot(_1249, _1317);
                                        float _1322 = dot(_1317, _1313);
                                        float _1324 = _1319 - (_1320 * _1320);
                                        vec3 _1329 = _1313 + (_1317 * clamp((-_1322) / _1319, 0.0, 1.0));
                                        if (dot(_1329, _1329) < ((2.25 * capsuleFrom[_1296].w) * capsuleFrom[_1296].w))
                                        {
                                            _1370 = 1.0;
                                            break;
                                        }
                                        float _1345;
                                        if (_1324 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1345 = clamp(((dot(_1249, _1313) * _1319) - (_1320 * _1322)) / _1324, 0.0, _1247);
                                        }
                                        else
                                        {
                                            _1345 = 0.0;
                                        }
                                        vec3 _1351 = _1313 + (_1317 * clamp(((_1320 * _1345) - _1322) / _1319, 0.0, 1.0));
                                        float _1353 = clamp(dot(_1249, _1351), 0.0, _1247);
                                        float _1354 = max(_1353, capsuleFrom[_1296].w);
                                        float _1358 = length(_1351 - (_1249 * _1353)) / _1354;
                                        float _1359 = capsuleFrom[_1296].w / _1354;
                                        _1370 = 1.0 - clamp((min(_1358 + _1359, _1254) - max(_1358 - _1359, -_1254)) / (2.0 * _1254), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1294 = _1293 * _1370;
                                    _1293 = _1294;
                                    _1296++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1257 = _1293;
                            int _1260 = _1259 + 1;
                            _1256 = _1257;
                            _1259 = _1260;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1372 = _1235 * _1256;
                }
                else
                {
                    _1372 = _1235;
                }
                _1118 = _1117 + _1372;
            }
            else
            {
                _1118 = _1117;
            }
            _1117 = _1118;
            _1120++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1392;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1385 = texture(texture5, pass_TEXCOORD1).xyz;
        _1392 = surfaceGlow.xyz * (_1385 * ((_1385 * ((_1385 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1392 = surfaceGlow.xyz;
    }
    vec3 _1396 = (_1117 + _1392) * exposure;
    vec3 _1469;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1469 = _1396;
            break;
        }
        vec3 _1404 = pass_TEXCOORD0 - viewPos;
        float _1406 = max(length(_1404), 0.001000000047497451305389404296875);
        float _1408 = dot(_1404, sunDirection) / _1406;
        float _1411 = airAhead * airAhead;
        float _1417 = inversesqrt(max((1.0 + _1411) - ((2.0 * airAhead) * _1408), 9.9999997473787516355514526367188e-05));
        float _1446 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1449 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1450 = _1449 - _1446;
        float _1464;
        if (abs(_1450) > 0.001000000047497451305389404296875)
        {
            _1464 = (exp(-_1446) - exp(-_1449)) / _1450;
        }
        else
        {
            _1464 = exp(-_1446);
        }
        _1469 = mix(((airEven * (1.0 + (_1408 * _1408))) + (airForward * ((((1.0 - _1411) * _1417) * _1417) * _1417))) + airAround, _1396, exp((-airHides) * (_1406 * _1464)));
        break;
    } while(false);
    vec3 _1507;
    if (isUnbounded != 0)
    {
        _1507 = _1469;
    }
    else
    {
        vec3 _1506;
        do
        {
            float _1482 = max(_1469.x, max(_1469.y, _1469.z));
            if (_1482 < 0.7599999904632568359375)
            {
                _1506 = _1469;
                break;
            }
            float _1488 = 1.0 - (0.0576000027358531951904296875 / (_1482 + (-0.519999980926513671875)));
            _1506 = mix(mix(vec3(_1488), (_1469 * _1488) / vec3(_1482), vec3(1.0 / ((0.1500000059604644775390625 * (_1482 - _1488)) + 1.0))), mix(_1469, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1469, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1469)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1507 = _1506;
    }
    vec3 _1579;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1579 = _1507;
            break;
        }
        vec3 _1515 = pass_TEXCOORD0 - viewPos;
        float _1520 = sqrt(dot(_1515, _1515) * dot(sunDirection.xz, sunDirection.xz));
        float _1529;
        if (_1520 > 9.9999997473787516355514526367188e-05)
        {
            _1529 = clamp(dot(_1515.xz, sunDirection.xz) / _1520, 0.0, 1.0);
        }
        else
        {
            _1529 = 0.0;
        }
        float _1556 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1559 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1560 = _1559 - _1556;
        float _1574;
        if (abs(_1560) > 0.001000000047497451305389404296875)
        {
            _1574 = (exp(-_1556) - exp(-_1559)) / _1560;
        }
        else
        {
            _1574 = exp(-_1556);
        }
        _1579 = mix(mix(fogColor, fogSunColor, vec3(_1529)) + (fogGlow * pow(clamp(dot(normalize(_1515), sunDirection), 0.0, 1.0), 12.0)), _1507, vec3(exp(((-fogThickness) * length(_1515)) * _1574)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1579, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _224.w);
}
