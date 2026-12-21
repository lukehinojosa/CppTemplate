// Made from lit_plain_mist_capsules_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 9b682b46ecf2aac9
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
    vec4 _229 = texture(texture0, pass_TEXCOORD1);
    vec4 _234 = (_229 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _235 = _234.w;
    if (_235 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _241 = _234.xyz;
    vec3 _246 = _241 * ((_241 * ((_241 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _251 = normalize(pass_TEXCOORD3);
    vec3 _255 = normalize(viewPos - pass_TEXCOORD0);
    float _268;
    if ((surfaceMaps & 1) != 0)
    {
        _268 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _268 = surfaceNumbers.x;
    }
    float _279;
    if ((surfaceMaps & 4) != 0)
    {
        _279 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _279 = surfaceNumbers.y;
    }
    float _289;
    if ((surfaceMaps & 8) != 0)
    {
        _289 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _289 = 1.0;
    }
    vec3 _341;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _304 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _305 = dFdx(pass_TEXCOORD0);
        vec2 _307 = dFdx(pass_TEXCOORD1);
        vec2 _308 = dFdy(pass_TEXCOORD1);
        vec3 _309 = cross(dFdy(pass_TEXCOORD0), _251);
        vec3 _310 = cross(_251, _305);
        vec3 _315 = (_309 * _307.x) + (_310 * _308.x);
        vec3 _320 = (_309 * _307.y) + (_310 * _308.y);
        float _329 = inversesqrt(max(max(dot(_315, _315), dot(_320, _320)), 9.9999996826552253889678874634872e-21)) * ((dot(_305, _309) < 0.0) ? (-1.0) : 1.0);
        _341 = normalize((((_315 * _329) * _304.x) - ((_320 * _329) * _304.y)) + (_251 * _304.z));
    }
    else
    {
        _341 = _251;
    }
    float _342 = clamp(_279, 0.07999999821186065673828125, 1.0);
    vec3 _343 = dFdx(_341);
    vec3 _344 = dFdy(_341);
    float _349 = _342 * _342;
    float _355 = sqrt(sqrt(clamp((_349 * _349) + min(0.25 * (dot(_343, _343) + dot(_344, _344)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _357 = _246 * (1.0 - _268);
    vec3 _359 = mix(vec3(0.039999999105930328369140625), _246, vec3(_268));
    vec3 _364 = normalize(sunDirection);
    float _365 = _355 * _355;
    float _366 = max(_365, 0.02999999932944774627685546875);
    vec3 _367 = _341 * _341;
    vec3 _391 = (((ambientCube[int(_341.x < 0.0)] * _367.x) + (ambientCube[(_341.y < 0.0) ? 3 : 2] * _367.y)) + (ambientCube[(_341.z < 0.0) ? 5 : 4] * _367.z)).xyz;
    float _439;
    vec3 _440;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _400 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _405 = _251 * _251;
        vec3 _433 = ((_400 * _400) * bakedRange) * clamp(_391 / max((((ambientCube[int(_251.x < 0.0)] * _405.x) + (ambientCube[(_251.y < 0.0) ? 3 : 2] * _405.y)) + (ambientCube[(_251.z < 0.0) ? 5 : 4] * _405.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _439 = clamp(dot(_433, vec3(0.333000004291534423828125)) / max(dot(_391, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _440 = _433;
    }
    else
    {
        _439 = 1.0;
        _440 = _391;
    }
    vec3 _442 = reflect(-_255, _341);
    vec4 _444 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _355) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _445 = _444.x;
    vec2 _455 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_445 * _445, exp2((-9.27999973297119140625) * max(dot(_341, _255), 0.001000000047497451305389404296875))) * _445) + _444.y)) + _444.zw;
    float _466;
    _466 = 0.0;
    float _467;
    int _469 = 0;
    for (;;)
    {
        bool _479;
        if (_469 < 16)
        {
            _479 = _469 < capsuleCount;
        }
        else
        {
            _479 = false;
        }
        if (_479)
        {
            vec3 _484 = capsuleBodies[_469].xyz - pass_TEXCOORD0;
            if (dot(_484, _484) > (capsuleBodies[_469].w * capsuleBodies[_469].w))
            {
                _467 = _466;
                int _470 = _469 + 1;
                _466 = _467;
                _469 = _470;
                continue;
            }
            int _494 = int(capsuleParts[_469].x);
            int _497 = int(capsuleParts[_469].y);
            float _499;
            _499 = _466;
            float _500;
            int _502 = _494;
            for (;;)
            {
                bool _511;
                if (_502 < (_494 + _497))
                {
                    _511 = _502 < 96;
                }
                else
                {
                    _511 = false;
                }
                if (_511)
                {
                    vec3 _521 = ((capsuleFrom[_502].xyz + capsuleTo[_502].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_521, _521) < (capsuleTo[_502].w * capsuleTo[_502].w))
                    {
                        vec3 _530 = capsuleFrom[_502].xyz - pass_TEXCOORD0;
                        vec3 _531 = capsuleTo[_502].xyz - pass_TEXCOORD0;
                        vec3 _532 = _531 - _530;
                        float _534 = max(dot(_532, _532), 9.9999999392252902907785028219223e-09);
                        float _537 = (-dot(_530, _532)) / _534;
                        vec3 _540 = _530 + (_532 * clamp(_537, 0.0, 1.0));
                        float _542 = max(length(_540), capsuleFrom[_502].w);
                        float _547 = inversesqrt(_534);
                        vec3 _548 = _532 * _547;
                        float _550 = max(length(_530), capsuleFrom[_502].w);
                        float _552 = max(length(_531), capsuleFrom[_502].w);
                        float _578 = capsuleTo[_502].w - ((0.5 * _534) * _547);
                        _500 = _499 + ((clamp((((dot(_341, _530) / _550) + (dot(_341, _531) / _552)) + ((2.0 * dot(_341, _540)) / _542)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _542) * _542) / max(_578 * _578, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_502].w * capsuleFrom[_502].w) / (_542 * _542)) + (((0.6366198062896728515625 * capsuleFrom[_502].w) / max(length(_530 + (_532 * _537)), capsuleFrom[_502].w)) * abs((dot(_531, _548) / _552) - (dot(_530, _548) / _550)))));
                    }
                    else
                    {
                        _500 = _499;
                    }
                    _499 = _500;
                    _502++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _467 = _499;
            int _470 = _469 + 1;
            _466 = _467;
            _469 = _470;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _642;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _601 = _442 * _442;
            _642 = (((ambientCube[int(_442.x < 0.0)] * _601.x) + (ambientCube[(_442.y < 0.0) ? 3 : 2] * _601.y)) + (ambientCube[(_442.z < 0.0) ? 5 : 4] * _601.z)).xyz;
            break;
        }
        float _630 = _442.y;
        _642 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_630, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _365, 0.0199999995529651641845703125 + _365, _630)));
        break;
    } while(false);
    vec3 _646 = ((_440 * _357) + ((_642 * _439) * ((_359 * _455.x) + vec3(_455.y * clamp(50.0 * _359.y, 0.0, 1.0))))) * (_289 * exp(-_466));
    vec3 _1131;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _661;
        int _665;
        float _892;
        do
        {
            _661 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _662 = dFdx(_661);
            vec3 _663 = dFdy(_661);
            _665 = shadowsEnabled;
            if (_665 == 0)
            {
                _892 = 0.0;
                break;
            }
            float _669 = dot(_251, _364);
            if (_669 <= 0.0)
            {
                _892 = 1.0;
                break;
            }
            if (_661.z > 1.0)
            {
                _892 = 0.0;
                break;
            }
            float _680 = 1.0 - (32.0 * shadowTexel);
            vec2 _684 = _661.xy - vec2(0.5);
            vec2 _689 = abs((_684 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _693 = max(_689.x, _689.y) * 2.0;
            bool _700;
            if (_693 >= _680)
            {
                _700 = shadowCount > 1;
            }
            else
            {
                _700 = false;
            }
            int _701 = int(_700);
            bool _702 = false;
            bool _703 = true;
            float _719;
            if (!_700)
            {
                _719 = _693;
            }
            else
            {
                vec2 _714 = abs((_684 * shadowAreas[1].x) + shadowAreas[1].yz);
                _719 = max(_714.x, _714.y) * 2.0;
            }
            if (_719 >= _680)
            {
                _892 = 0.0;
                break;
            }
            float _728 = _662.x;
            float _729 = _663.y;
            float _731 = _662.y;
            float _732 = _663.x;
            float _735 = _662.z;
            float _737 = _663.z;
            vec3 _767 = vec3(_662.xy * shadowAreas[_701].x, _735);
            vec3 _772 = vec3(_663.xy * shadowAreas[_701].x, _737);
            int _775 = 0;
            int _776 = 0;
            float _782 = shadowTexel * 0.75;
            float _783 = _661.z - ((shadowTexelDepth / shadowAreas[_701].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_669 * _669, 1.0)) / _669, ((length(vec2((_735 * _729) - (_731 * _737), (_728 * _737) - (_735 * _732))) / max(abs((_728 * _729) - (_731 * _732)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _789 = abs(_767.xy) + abs(_772.xy);
            float _793 = max(max(_789.x, _789.y), 1.0000000116860974230803549289703e-07);
            float _796 = min(1.0, (10.0 * shadowTexel) / _793);
            float _797 = 0.560000002384185791015625 * _796;
            vec3 _798 = _767 * _797;
            float _799 = 0.189999997615814208984375 * _796;
            vec3 _800 = _767 * _799;
            vec3 _801 = _772 * _797;
            vec3 _802 = _772 * _799;
            float _804 = shadowTexel * (-0.75);
            vec3 _806 = (_800 + _801) + vec3(_804, _804, 0.0);
            vec2 _810 = vec2(float(_701 - 2 * (_701 / 2)), 0.0) + vec3(((_684 * shadowAreas[_701].x) + vec2(0.5)) + shadowAreas[_701].yz, _783).xy;
            vec3 _823 = (_798 - _802) + vec3(_782, _804, 0.0);
            vec3 _837 = (_802 - _798) + vec3(_804, _782, 0.0);
            vec3 _851 = (vec3(_782, _782, 0.0) - _800) - _801;
            float _864 = 2.5 * shadowTexel;
            float _875 = clamp(((((((textureLod(shadowMap, vec3((_810 + _806.xy) * shadowSpace, _783 + min(_806.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_810 + _823.xy) * shadowSpace, _783 + min(_823.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_810 + _837.xy) * shadowSpace, _783 + min(_837.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_810 + _851.xy) * shadowSpace, _783 + min(_851.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _864 / clamp(1.5 * _793, shadowTexel * 0.3125, _864), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _876 = 2;
            int _877 = 1;
            float _891;
            if ((_700 ? 2 : 1) < shadowCount)
            {
                _891 = 1.0 - _875;
            }
            else
            {
                _891 = (1.0 - _875) * clamp((_680 - _719) * 8.3333339691162109375, 0.0, 1.0);
            }
            _892 = _891;
            break;
        } while(false);
        float _893 = 1.0 - _892;
        bool _900;
        if (_665 != 0)
        {
            _900 = shadowCount == 0;
        }
        else
        {
            _900 = true;
        }
        bool _906;
        if (!_900)
        {
            _906 = _661.z > 1.0;
        }
        else
        {
            _906 = true;
        }
        bool _931;
        if (!_906)
        {
            int _912 = shadowCount - 1;
            vec2 _921 = abs(((_661.xy - vec2(0.5)) * shadowAreas[_912].x) + shadowAreas[_912].yz);
            _931 = (max(_921.x, _921.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _931 = true;
        }
        float _1055;
        if (_931)
        {
            float _937 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _939;
            _939 = 1.0;
            float _940;
            int _942 = 0;
            for (;;)
            {
                bool _952;
                if (_942 < 16)
                {
                    _952 = _942 < capsuleCount;
                }
                else
                {
                    _952 = false;
                }
                if (_952)
                {
                    vec3 _957 = capsuleBodies[_942].xyz - pass_TEXCOORD0;
                    vec3 _961 = _957 - (_364 * clamp(dot(_957, _364), 0.0, 10000.0));
                    if (dot(_961, _961) > (capsuleParts[_942].z * capsuleParts[_942].z))
                    {
                        _940 = _939;
                        int _943 = _942 + 1;
                        _939 = _940;
                        _942 = _943;
                        continue;
                    }
                    int _971 = int(capsuleParts[_942].x);
                    int _974 = int(capsuleParts[_942].y);
                    float _976;
                    _976 = _939;
                    float _977;
                    int _979 = _971;
                    for (;;)
                    {
                        bool _988;
                        if (_979 < (_971 + _974))
                        {
                            _988 = _979 < 96;
                        }
                        else
                        {
                            _988 = false;
                        }
                        if (_988)
                        {
                            float _1053;
                            do
                            {
                                vec3 _996 = capsuleFrom[_979].xyz - pass_TEXCOORD0;
                                vec3 _1000 = capsuleTo[_979].xyz - capsuleFrom[_979].xyz;
                                float _1002 = max(dot(_1000, _1000), 9.9999999392252902907785028219223e-09);
                                float _1003 = dot(_364, _1000);
                                float _1005 = dot(_1000, _996);
                                float _1007 = _1002 - (_1003 * _1003);
                                vec3 _1012 = _996 + (_1000 * clamp((-_1005) / _1002, 0.0, 1.0));
                                if (dot(_1012, _1012) < ((2.25 * capsuleFrom[_979].w) * capsuleFrom[_979].w))
                                {
                                    _1053 = 1.0;
                                    break;
                                }
                                float _1028;
                                if (_1007 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1028 = clamp(((dot(_364, _996) * _1002) - (_1003 * _1005)) / _1007, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1028 = 0.0;
                                }
                                vec3 _1034 = _996 + (_1000 * clamp(((_1003 * _1028) - _1005) / _1002, 0.0, 1.0));
                                float _1036 = clamp(dot(_364, _1034), 0.0, 10000.0);
                                float _1037 = max(_1036, capsuleFrom[_979].w);
                                float _1041 = length(_1034 - (_364 * _1036)) / _1037;
                                float _1042 = capsuleFrom[_979].w / _1037;
                                _1053 = 1.0 - clamp((min(_1041 + _1042, _937) - max(_1041 - _1042, -_937)) / (2.0 * _937), 0.0, 1.0);
                                break;
                            } while(false);
                            _977 = _976 * _1053;
                            _976 = _977;
                            _979++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _940 = _976;
                    int _943 = _942 + 1;
                    _939 = _940;
                    _942 = _943;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1055 = _893 * _939;
        }
        else
        {
            _1055 = _893;
        }
        vec3 _1059 = normalize(_364 + _255);
        vec3 _1060 = cross(_341, _1059);
        float _1062 = clamp(dot(_364, _1059), 0.0, 1.0);
        float _1065 = clamp(dot(_341, _1059), 0.0, 1.0) * _366;
        float _1069 = _366 / (dot(_1060, _1060) + (_1065 * _1065));
        float _1127;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1127 = 1.0;
                break;
            }
            vec2 _1104 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1106 = abs(_1104 - vec2(0.5));
            _1127 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1104, 0.0).x, clamp((0.5 - max(_1106.x, _1106.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1131 = _646 + (((sunColor * clamp(dot(_341, _364), 0.0, 1.0)) * (_357 + (_359 * min((_1069 * _1069) / (max(_1062 * _1062, 0.100000001490116119384765625) * ((_366 * 4.0) + 2.0)), 64.0)))) * (_1055 * _1127));
    }
    else
    {
        _1131 = _646;
    }
    vec3 _1133;
    _1133 = _1131;
    vec3 _1134;
    int _1136 = 0;
    for (;;)
    {
        bool _1146;
        if (_1136 < 32)
        {
            _1146 = _1136 < lightCount;
        }
        else
        {
            _1146 = false;
        }
        if (_1146)
        {
            vec3 _1151 = lightPlace[_1136].xyz - pass_TEXCOORD0;
            float _1152 = dot(_1151, _1151);
            float _1155 = lightPlace[_1136].w * lightPlace[_1136].w;
            if (_1152 < _1155)
            {
                int _1166 = int(lightColor[_1136].w);
                int _1167 = _1166 & 3;
                vec3 _1180;
                if (_1167 >= 2)
                {
                    _1180 = _1151 + (lightSide[_1136].xyz * clamp((-dot(_1151, lightSide[_1136].xyz)) / max(dot(lightSide[_1136].xyz, lightSide[_1136].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1180 = _1151;
                }
                float _1181 = dot(_1180, _1180);
                vec3 _1184 = _1180 * inversesqrt(max(_1181, 9.9999999747524270787835121154785e-07));
                float _1185 = _1152 / _1155;
                float _1188 = clamp(1.0 - (_1185 * _1185), 0.0, 1.0);
                float _1194 = (_1188 * _1188) / max(_1181, max(lightAim[_1136].w * lightAim[_1136].w, 0.00999999977648258209228515625));
                float _1218;
                if (_1167 == 1)
                {
                    float _1206 = clamp((dot(-_1184, lightAim[_1136].xyz) - lightSide[_1136].x) * lightSide[_1136].y, 0.0, 1.0);
                    _1218 = _1194 * (_1206 * _1206);
                }
                else
                {
                    float _1217;
                    if (_1167 == 2)
                    {
                        _1217 = _1194 * clamp(-dot(_1184, lightAim[_1136].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1217 = _1194;
                    }
                    _1218 = _1217;
                }
                bvec3 _1221 = bvec3((_1166 & 64) != 0);
                vec3 _1229 = normalize(_1184 + _255);
                vec3 _1230 = cross(_341, _1229);
                float _1232 = clamp(dot(_1184, _1229), 0.0, 1.0);
                float _1235 = clamp(dot(_341, _1229), 0.0, 1.0) * _366;
                float _1239 = _366 / (dot(_1230, _1230) + (_1235 * _1235));
                vec3 _1251 = (min(lightColor[_1136].xyz * _1218, vec3(1000.0)) * clamp(dot(_341, _1184), 0.0, 1.0)) * (vec3(_1221.x ? vec3(0.0).x : _357.x, _1221.y ? vec3(0.0).y : _357.y, _1221.z ? vec3(0.0).z : _357.z) + (_359 * min((_1239 * _1239) / (max(_1232 * _1232, 0.100000001490116119384765625) * ((_366 * 4.0) + 2.0)), 64.0)));
                bool _1259;
                if (lightColor[_1136].w >= 128.0)
                {
                    _1259 = any(greaterThan(_1251, vec3(0.0)));
                }
                else
                {
                    _1259 = false;
                }
                vec3 _1388;
                if (_1259)
                {
                    float _1263 = max(length(_1151), 0.001000000047497451305389404296875);
                    vec3 _1265 = _1151 / vec3(_1263);
                    float _1270 = max(max(lightAim[_1136].w, 0.0199999995529651641845703125) / _1263, 0.00200000009499490261077880859375);
                    float _1272;
                    _1272 = 1.0;
                    float _1273;
                    int _1275 = 0;
                    for (;;)
                    {
                        bool _1285;
                        if (_1275 < 16)
                        {
                            _1285 = _1275 < capsuleCount;
                        }
                        else
                        {
                            _1285 = false;
                        }
                        if (_1285)
                        {
                            vec3 _1290 = capsuleBodies[_1275].xyz - pass_TEXCOORD0;
                            vec3 _1294 = _1290 - (_1265 * clamp(dot(_1290, _1265), 0.0, _1263));
                            if (dot(_1294, _1294) > (capsuleParts[_1275].z * capsuleParts[_1275].z))
                            {
                                _1273 = _1272;
                                int _1276 = _1275 + 1;
                                _1272 = _1273;
                                _1275 = _1276;
                                continue;
                            }
                            int _1304 = int(capsuleParts[_1275].x);
                            int _1307 = int(capsuleParts[_1275].y);
                            float _1309;
                            _1309 = _1272;
                            float _1310;
                            int _1312 = _1304;
                            for (;;)
                            {
                                bool _1321;
                                if (_1312 < (_1304 + _1307))
                                {
                                    _1321 = _1312 < 96;
                                }
                                else
                                {
                                    _1321 = false;
                                }
                                if (_1321)
                                {
                                    float _1386;
                                    do
                                    {
                                        vec3 _1329 = capsuleFrom[_1312].xyz - pass_TEXCOORD0;
                                        vec3 _1333 = capsuleTo[_1312].xyz - capsuleFrom[_1312].xyz;
                                        float _1335 = max(dot(_1333, _1333), 9.9999999392252902907785028219223e-09);
                                        float _1336 = dot(_1265, _1333);
                                        float _1338 = dot(_1333, _1329);
                                        float _1340 = _1335 - (_1336 * _1336);
                                        vec3 _1345 = _1329 + (_1333 * clamp((-_1338) / _1335, 0.0, 1.0));
                                        if (dot(_1345, _1345) < ((2.25 * capsuleFrom[_1312].w) * capsuleFrom[_1312].w))
                                        {
                                            _1386 = 1.0;
                                            break;
                                        }
                                        float _1361;
                                        if (_1340 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1361 = clamp(((dot(_1265, _1329) * _1335) - (_1336 * _1338)) / _1340, 0.0, _1263);
                                        }
                                        else
                                        {
                                            _1361 = 0.0;
                                        }
                                        vec3 _1367 = _1329 + (_1333 * clamp(((_1336 * _1361) - _1338) / _1335, 0.0, 1.0));
                                        float _1369 = clamp(dot(_1265, _1367), 0.0, _1263);
                                        float _1370 = max(_1369, capsuleFrom[_1312].w);
                                        float _1374 = length(_1367 - (_1265 * _1369)) / _1370;
                                        float _1375 = capsuleFrom[_1312].w / _1370;
                                        _1386 = 1.0 - clamp((min(_1374 + _1375, _1270) - max(_1374 - _1375, -_1270)) / (2.0 * _1270), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1310 = _1309 * _1386;
                                    _1309 = _1310;
                                    _1312++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1273 = _1309;
                            int _1276 = _1275 + 1;
                            _1272 = _1273;
                            _1275 = _1276;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1388 = _1251 * _1272;
                }
                else
                {
                    _1388 = _1251;
                }
                _1134 = _1133 + _1388;
            }
            else
            {
                _1134 = _1133;
            }
            _1133 = _1134;
            _1136++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1408;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1401 = texture(texture5, pass_TEXCOORD1).xyz;
        _1408 = surfaceGlow.xyz * (_1401 * ((_1401 * ((_1401 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1408 = surfaceGlow.xyz;
    }
    vec3 _1412 = (_1133 + _1408) * exposure;
    vec3 _1485;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1485 = _1412;
            break;
        }
        vec3 _1420 = pass_TEXCOORD0 - viewPos;
        float _1422 = max(length(_1420), 0.001000000047497451305389404296875);
        float _1424 = dot(_1420, sunDirection) / _1422;
        float _1427 = airAhead * airAhead;
        float _1433 = inversesqrt(max((1.0 + _1427) - ((2.0 * airAhead) * _1424), 9.9999997473787516355514526367188e-05));
        float _1462 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1465 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1466 = _1465 - _1462;
        float _1480;
        if (abs(_1466) > 0.001000000047497451305389404296875)
        {
            _1480 = (exp(-_1462) - exp(-_1465)) / _1466;
        }
        else
        {
            _1480 = exp(-_1462);
        }
        _1485 = mix(((airEven * (1.0 + (_1424 * _1424))) + (airForward * ((((1.0 - _1427) * _1433) * _1433) * _1433))) + airAround, _1412, exp((-airHides) * (_1422 * _1480)));
        break;
    } while(false);
    vec3 _1523;
    if (isUnbounded != 0)
    {
        _1523 = _1485;
    }
    else
    {
        vec3 _1522;
        do
        {
            float _1498 = max(_1485.x, max(_1485.y, _1485.z));
            if (_1498 < 0.7599999904632568359375)
            {
                _1522 = _1485;
                break;
            }
            float _1504 = 1.0 - (0.0576000027358531951904296875 / (_1498 + (-0.519999980926513671875)));
            _1522 = mix(mix(vec3(_1504), (_1485 * _1504) / vec3(_1498), vec3(1.0 / ((0.1500000059604644775390625 * (_1498 - _1504)) + 1.0))), mix(_1485, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1485, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1485)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1523 = _1522;
    }
    bool _1528;
    vec3 _1546;
    do
    {
        _1528 = mistAhead.w <= 0.0;
        if (_1528)
        {
            _1546 = viewPos;
            break;
        }
        vec3 _1533 = pass_TEXCOORD0 - mistEye;
        _1546 = mistEye + (_1533 * min(1.0 / max(dot(_1533, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1618;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1618 = _1523;
            break;
        }
        vec3 _1554 = pass_TEXCOORD0 - _1546;
        float _1559 = sqrt(dot(_1554, _1554) * dot(sunDirection.xz, sunDirection.xz));
        float _1568;
        if (_1559 > 9.9999997473787516355514526367188e-05)
        {
            _1568 = clamp(dot(_1554.xz, sunDirection.xz) / _1559, 0.0, 1.0);
        }
        else
        {
            _1568 = 0.0;
        }
        float _1595 = max((_1546.y - fogFloor) * fogThinning, -4.0);
        float _1598 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1599 = _1598 - _1595;
        float _1613;
        if (abs(_1599) > 0.001000000047497451305389404296875)
        {
            _1613 = (exp(-_1595) - exp(-_1598)) / _1599;
        }
        else
        {
            _1613 = exp(-_1595);
        }
        _1618 = mix(mix(fogColor, fogSunColor, vec3(_1568)) + (fogGlow * pow(clamp(dot(normalize(_1554), sunDirection), 0.0, 1.0), 12.0)), _1523, vec3(exp(((-fogThickness) * length(_1554)) * _1613)));
        break;
    } while(false);
    vec3 _1752;
    do
    {
        if (_1528)
        {
            _1752 = _1618;
            break;
        }
        vec3 _1625 = pass_TEXCOORD0 - mistEye;
        float _1629 = dot(_1625, mistAhead.xyz);
        vec2 _1643 = vec2(0.5) + ((vec2(dot(_1625, mistAcross.xyz), dot(_1625, mistUpward.xyz)) * 0.5) / vec2(max(_1629, 9.9999997473787516355514526367188e-05)));
        float _1651 = sqrt(clamp(_1629 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1654 = floor(_1651 + (-0.5));
        float _1655 = (_1651 - 1.0) - _1654;
        float _1656 = _1654 - 1.0;
        vec4 _1681;
        do
        {
            if (_1656 < 0.0)
            {
                _1681 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1671 = mistTile.xy * 0.5;
            _1681 = textureLod(mistMap, (vec2(_1656 - mistTile.z * trunc(_1656 / mistTile.z), floor(_1656 / mistTile.z)) + clamp(_1643, _1671, vec2(1.0) - _1671)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1682 = 0.5 - _1655;
        float _1688 = min(_1654 + 1.0, mistUpward.w - 1.0);
        vec4 _1713;
        do
        {
            if (_1688 < 0.0)
            {
                _1713 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1703 = mistTile.xy * 0.5;
            _1713 = textureLod(mistMap, (vec2(_1688 - mistTile.z * trunc(_1688 / mistTile.z), floor(_1688 / mistTile.z)) + clamp(_1643, _1703, vec2(1.0) - _1703)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1714 = 0.5 + _1655;
        vec4 _1742;
        do
        {
            if (_1654 < 0.0)
            {
                _1742 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1732 = mistTile.xy * 0.5;
            _1742 = textureLod(mistMap, (vec2(_1654 - mistTile.z * trunc(_1654 / mistTile.z), floor(_1654 / mistTile.z)) + clamp(_1643, _1732, vec2(1.0) - _1732)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1747 = ((_1681 * ((0.5 * _1682) * _1682)) + (_1742 * (0.75 - (_1655 * _1655)))) + (_1713 * ((0.5 * _1714) * _1714));
        _1752 = (_1618 * _1747.w) + _1747.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1752, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _235);
}
