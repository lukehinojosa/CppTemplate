// Made from lit_plain_mist_rooms_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 8fae38a42f9eeed7
vec3 _208;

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
uniform sampler2D reflectionMap;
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
    vec4 _228 = texture(texture0, pass_TEXCOORD1);
    vec4 _233 = (_228 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _234 = _233.w;
    if (_234 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _240 = _233.xyz;
    vec3 _245 = _240 * ((_240 * ((_240 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _250 = normalize(pass_TEXCOORD3);
    vec3 _254 = normalize(viewPos - pass_TEXCOORD0);
    float _267;
    if ((surfaceMaps & 1) != 0)
    {
        _267 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _267 = surfaceNumbers.x;
    }
    float _278;
    if ((surfaceMaps & 4) != 0)
    {
        _278 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _278 = surfaceNumbers.y;
    }
    float _288;
    if ((surfaceMaps & 8) != 0)
    {
        _288 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _288 = 1.0;
    }
    vec3 _340;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _303 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _304 = dFdx(pass_TEXCOORD0);
        vec2 _306 = dFdx(pass_TEXCOORD1);
        vec2 _307 = dFdy(pass_TEXCOORD1);
        vec3 _308 = cross(dFdy(pass_TEXCOORD0), _250);
        vec3 _309 = cross(_250, _304);
        vec3 _314 = (_308 * _306.x) + (_309 * _307.x);
        vec3 _319 = (_308 * _306.y) + (_309 * _307.y);
        float _328 = inversesqrt(max(max(dot(_314, _314), dot(_319, _319)), 9.9999996826552253889678874634872e-21)) * ((dot(_304, _308) < 0.0) ? (-1.0) : 1.0);
        _340 = normalize((((_314 * _328) * _303.x) - ((_319 * _328) * _303.y)) + (_250 * _303.z));
    }
    else
    {
        _340 = _250;
    }
    float _341 = clamp(_278, 0.07999999821186065673828125, 1.0);
    vec3 _342 = dFdx(_340);
    vec3 _343 = dFdy(_340);
    float _348 = _341 * _341;
    float _354 = sqrt(sqrt(clamp((_348 * _348) + min(0.25 * (dot(_342, _342) + dot(_343, _343)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _356 = _245 * (1.0 - _267);
    vec3 _358 = mix(vec3(0.039999999105930328369140625), _245, vec3(_267));
    vec3 _363 = normalize(sunDirection);
    float _364 = _354 * _354;
    float _365 = max(_364, 0.02999999932944774627685546875);
    vec3 _366 = _340 * _340;
    vec3 _390 = (((ambientCube[int(_340.x < 0.0)] * _366.x) + (ambientCube[(_340.y < 0.0) ? 3 : 2] * _366.y)) + (ambientCube[(_340.z < 0.0) ? 5 : 4] * _366.z)).xyz;
    float _438;
    vec3 _439;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _399 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _404 = _250 * _250;
        vec3 _432 = ((_399 * _399) * bakedRange) * clamp(_390 / max((((ambientCube[int(_250.x < 0.0)] * _404.x) + (ambientCube[(_250.y < 0.0) ? 3 : 2] * _404.y)) + (ambientCube[(_250.z < 0.0) ? 5 : 4] * _404.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _438 = clamp(dot(_432, vec3(0.333000004291534423828125)) / max(dot(_390, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _439 = _432;
    }
    else
    {
        _438 = 1.0;
        _439 = _390;
    }
    vec3 _441 = reflect(-_254, _340);
    vec4 _443 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _354) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _444 = _443.x;
    vec2 _454 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_444 * _444, exp2((-9.27999973297119140625) * max(dot(_340, _254), 0.001000000047497451305389404296875))) * _444) + _443.y)) + _443.zw;
    vec3 _662;
    do
    {
        vec3 _609;
        bool _610;
        int _468 = 0;
        for (;;)
        {
            bool _479;
            if (_468 < 4)
            {
                _479 = _468 < roomCount;
            }
            else
            {
                _479 = false;
            }
            if (_479)
            {
                bool _495;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_468].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _495 = all(lessThan(pass_TEXCOORD0, roomHigh[_468].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _495 = false;
                }
                if (_495)
                {
                    float _502 = _441.x;
                    float _509;
                    if (_502 < 0.0)
                    {
                        _509 = min(_502, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _509 = max(_502, 9.9999997473787516355514526367188e-06);
                    }
                    float _510 = _441.y;
                    float _517;
                    if (_510 < 0.0)
                    {
                        _517 = min(_510, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _517 = max(_510, 9.9999997473787516355514526367188e-06);
                    }
                    float _518 = _441.z;
                    float _525;
                    if (_518 < 0.0)
                    {
                        _525 = min(_518, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _525 = max(_518, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _526 = vec3(_509, _517, _525);
                    vec3 _534 = max((roomLow[_468].xyz - pass_TEXCOORD0) / _526, (roomHigh[_468].xyz - pass_TEXCOORD0) / _526);
                    vec3 _547 = normalize((pass_TEXCOORD0 + (_526 * max(min(_534.x, min(_534.y, _534.z)), 0.0))) - roomPlace[_468].xyz);
                    float _551 = exp2(-floor((clamp((_354 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _557 = reflectionSize * _551;
                    vec3 _567 = _547 / vec3((abs(_547.x) + abs(_547.y)) + abs(_547.z));
                    vec2 _585;
                    if (_567.y >= 0.0)
                    {
                        _585 = _567.xz;
                    }
                    else
                    {
                        _585 = (vec2(1.0) - abs(_567.zx)) * vec2((_567.x < 0.0) ? (-1.0) : 1.0, (_567.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _609 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _551), float(_468)) + ((((((_585 * 0.5) + vec2(0.5)) * (_557 - 2.0)) + vec2(1.0)) / vec2(_557)) * _551)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _438, clamp(_354 * 2.0, 0.0, 1.0));
                    _610 = true;
                    break;
                }
                _468++;
                continue;
            }
            else
            {
                _609 = _208;
                _610 = false;
                break;
            }
        }
        if (_610)
        {
            _662 = _609;
            break;
        }
        vec3 _660;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _619 = _441 * _441;
                _660 = (((ambientCube[int(_441.x < 0.0)] * _619.x) + (ambientCube[(_441.y < 0.0) ? 3 : 2] * _619.y)) + (ambientCube[(_441.z < 0.0) ? 5 : 4] * _619.z)).xyz;
                break;
            }
            float _648 = _441.y;
            _660 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_648, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _364, 0.0199999995529651641845703125 + _364, _648)));
            break;
        } while(false);
        _662 = _660 * _438;
        break;
    } while(false);
    vec3 _665 = ((_439 * _356) + (_662 * ((_358 * _454.x) + vec3(_454.y * clamp(50.0 * _358.y, 0.0, 1.0))))) * _288;
    vec3 _988;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _675 = normalize(_363 + _254);
        vec3 _676 = cross(_340, _675);
        float _678 = clamp(dot(_363, _675), 0.0, 1.0);
        float _681 = clamp(dot(_340, _675), 0.0, 1.0) * _365;
        float _685 = _365 / (dot(_676, _676) + (_681 * _681));
        float _937;
        do
        {
            vec3 _706 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _707 = dFdx(_706);
            vec3 _708 = dFdy(_706);
            if (shadowsEnabled == 0)
            {
                _937 = 0.0;
                break;
            }
            float _714 = dot(_250, _363);
            if (_714 <= 0.0)
            {
                _937 = 1.0;
                break;
            }
            float _718 = _706.z;
            if (_718 > 1.0)
            {
                _937 = 0.0;
                break;
            }
            float _725 = 1.0 - (20.0 * shadowTexel);
            vec2 _729 = _706.xy - vec2(0.5);
            vec2 _734 = abs((_729 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _738 = max(_734.x, _734.y) * 2.0;
            bool _745;
            if (_738 >= _725)
            {
                _745 = shadowCount > 1;
            }
            else
            {
                _745 = false;
            }
            int _746 = int(_745);
            bool _747 = false;
            bool _748 = true;
            float _764;
            if (!_745)
            {
                _764 = _738;
            }
            else
            {
                vec2 _759 = abs((_729 * shadowAreas[1].x) + shadowAreas[1].yz);
                _764 = max(_759.x, _759.y) * 2.0;
            }
            if (_764 >= _725)
            {
                _937 = 0.0;
                break;
            }
            float _773 = _707.x;
            float _774 = _708.y;
            float _776 = _707.y;
            float _777 = _708.x;
            float _780 = _707.z;
            float _782 = _708.z;
            vec3 _812 = vec3(_707.xy * shadowAreas[_746].x, _780);
            vec3 _817 = vec3(_708.xy * shadowAreas[_746].x, _782);
            int _820 = 0;
            int _821 = 0;
            float _827 = shadowTexel * 0.75;
            float _828 = _718 - ((shadowTexelDepth / shadowAreas[_746].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_714 * _714, 1.0)) / _714, ((length(vec2((_780 * _774) - (_776 * _782), (_773 * _782) - (_780 * _777))) / max(abs((_773 * _774) - (_776 * _777)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _834 = abs(_812.xy) + abs(_817.xy);
            float _838 = max(max(_834.x, _834.y), 1.0000000116860974230803549289703e-07);
            float _841 = min(1.0, (10.0 * shadowTexel) / _838);
            float _842 = 0.560000002384185791015625 * _841;
            vec3 _843 = _812 * _842;
            float _844 = 0.189999997615814208984375 * _841;
            vec3 _845 = _812 * _844;
            vec3 _846 = _817 * _842;
            vec3 _847 = _817 * _844;
            float _849 = shadowTexel * (-0.75);
            vec3 _851 = (_845 + _846) + vec3(_849, _849, 0.0);
            vec2 _855 = vec2(float(_746 - 2 * (_746 / 2)), 0.0) + vec3(((_729 * shadowAreas[_746].x) + vec2(0.5)) + shadowAreas[_746].yz, _828).xy;
            vec3 _868 = (_843 - _847) + vec3(_827, _849, 0.0);
            vec3 _882 = (_847 - _843) + vec3(_849, _827, 0.0);
            vec3 _896 = (vec3(_827, _827, 0.0) - _845) - _846;
            float _909 = 2.5 * shadowTexel;
            float _920 = clamp(((((((textureLod(shadowMap, vec3((_855 + _851.xy) * shadowSpace, _828 + min(_851.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_855 + _868.xy) * shadowSpace, _828 + min(_868.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_855 + _882.xy) * shadowSpace, _828 + min(_882.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_855 + _896.xy) * shadowSpace, _828 + min(_896.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _909 / clamp(1.5 * _838, shadowTexel * 0.3125, _909), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _921 = 2;
            int _922 = 1;
            float _936;
            if ((_745 ? 2 : 1) < shadowCount)
            {
                _936 = 1.0 - _920;
            }
            else
            {
                _936 = (1.0 - _920) * clamp((_725 - _764) * 8.3333339691162109375, 0.0, 1.0);
            }
            _937 = _936;
            break;
        } while(false);
        float _984;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _984 = 1.0;
                break;
            }
            vec2 _961 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _963 = abs(_961 - vec2(0.5));
            _984 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _961, 0.0).x, clamp((0.5 - max(_963.x, _963.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _988 = _665 + (((sunColor * clamp(dot(_340, _363), 0.0, 1.0)) * (_356 + (_358 * min((_685 * _685) / (max(_678 * _678, 0.100000001490116119384765625) * ((_365 * 4.0) + 2.0)), 64.0)))) * ((1.0 - _937) * _984));
    }
    else
    {
        _988 = _665;
    }
    vec3 _990;
    _990 = _988;
    vec3 _991;
    int _993 = 0;
    for (;;)
    {
        bool _1003;
        if (_993 < 32)
        {
            _1003 = _993 < lightCount;
        }
        else
        {
            _1003 = false;
        }
        if (_1003)
        {
            vec3 _1008 = lightPlace[_993].xyz - pass_TEXCOORD0;
            float _1009 = dot(_1008, _1008);
            float _1012 = lightPlace[_993].w * lightPlace[_993].w;
            if (_1009 < _1012)
            {
                int _1023 = int(lightColor[_993].w);
                int _1024 = _1023 & 3;
                vec3 _1037;
                if (_1024 >= 2)
                {
                    _1037 = _1008 + (lightSide[_993].xyz * clamp((-dot(_1008, lightSide[_993].xyz)) / max(dot(lightSide[_993].xyz, lightSide[_993].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1037 = _1008;
                }
                float _1038 = dot(_1037, _1037);
                vec3 _1041 = _1037 * inversesqrt(max(_1038, 9.9999999747524270787835121154785e-07));
                float _1042 = _1009 / _1012;
                float _1045 = clamp(1.0 - (_1042 * _1042), 0.0, 1.0);
                float _1051 = (_1045 * _1045) / max(_1038, max(lightAim[_993].w * lightAim[_993].w, 0.00999999977648258209228515625));
                float _1075;
                if (_1024 == 1)
                {
                    float _1063 = clamp((dot(-_1041, lightAim[_993].xyz) - lightSide[_993].x) * lightSide[_993].y, 0.0, 1.0);
                    _1075 = _1051 * (_1063 * _1063);
                }
                else
                {
                    float _1074;
                    if (_1024 == 2)
                    {
                        _1074 = _1051 * clamp(-dot(_1041, lightAim[_993].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1074 = _1051;
                    }
                    _1075 = _1074;
                }
                bvec3 _1078 = bvec3((_1023 & 64) != 0);
                vec3 _1086 = normalize(_1041 + _254);
                vec3 _1087 = cross(_340, _1086);
                float _1089 = clamp(dot(_1041, _1086), 0.0, 1.0);
                float _1092 = clamp(dot(_340, _1086), 0.0, 1.0) * _365;
                float _1096 = _365 / (dot(_1087, _1087) + (_1092 * _1092));
                _991 = _990 + ((min(lightColor[_993].xyz * _1075, vec3(1000.0)) * clamp(dot(_340, _1041), 0.0, 1.0)) * (vec3(_1078.x ? vec3(0.0).x : _356.x, _1078.y ? vec3(0.0).y : _356.y, _1078.z ? vec3(0.0).z : _356.z) + (_358 * min((_1096 * _1096) / (max(_1089 * _1089, 0.100000001490116119384765625) * ((_365 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _991 = _990;
            }
            _990 = _991;
            _993++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1128;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1121 = texture(texture5, pass_TEXCOORD1).xyz;
        _1128 = surfaceGlow.xyz * (_1121 * ((_1121 * ((_1121 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1128 = surfaceGlow.xyz;
    }
    vec3 _1132 = (_990 + _1128) * exposure;
    vec3 _1205;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1205 = _1132;
            break;
        }
        vec3 _1140 = pass_TEXCOORD0 - viewPos;
        float _1142 = max(length(_1140), 0.001000000047497451305389404296875);
        float _1144 = dot(_1140, sunDirection) / _1142;
        float _1147 = airAhead * airAhead;
        float _1153 = inversesqrt(max((1.0 + _1147) - ((2.0 * airAhead) * _1144), 9.9999997473787516355514526367188e-05));
        float _1182 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1185 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1186 = _1185 - _1182;
        float _1200;
        if (abs(_1186) > 0.001000000047497451305389404296875)
        {
            _1200 = (exp(-_1182) - exp(-_1185)) / _1186;
        }
        else
        {
            _1200 = exp(-_1182);
        }
        _1205 = mix(((airEven * (1.0 + (_1144 * _1144))) + (airForward * ((((1.0 - _1147) * _1153) * _1153) * _1153))) + airAround, _1132, exp((-airHides) * (_1142 * _1200)));
        break;
    } while(false);
    vec3 _1243;
    if (isUnbounded != 0)
    {
        _1243 = _1205;
    }
    else
    {
        vec3 _1242;
        do
        {
            float _1218 = max(_1205.x, max(_1205.y, _1205.z));
            if (_1218 < 0.7599999904632568359375)
            {
                _1242 = _1205;
                break;
            }
            float _1224 = 1.0 - (0.0576000027358531951904296875 / (_1218 + (-0.519999980926513671875)));
            _1242 = mix(mix(vec3(_1224), (_1205 * _1224) / vec3(_1218), vec3(1.0 / ((0.1500000059604644775390625 * (_1218 - _1224)) + 1.0))), mix(_1205, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1205, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1205)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1243 = _1242;
    }
    bool _1248;
    vec3 _1266;
    do
    {
        _1248 = mistAhead.w <= 0.0;
        if (_1248)
        {
            _1266 = viewPos;
            break;
        }
        vec3 _1253 = pass_TEXCOORD0 - mistEye;
        _1266 = mistEye + (_1253 * min(1.0 / max(dot(_1253, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1338;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1338 = _1243;
            break;
        }
        vec3 _1274 = pass_TEXCOORD0 - _1266;
        float _1279 = sqrt(dot(_1274, _1274) * dot(sunDirection.xz, sunDirection.xz));
        float _1288;
        if (_1279 > 9.9999997473787516355514526367188e-05)
        {
            _1288 = clamp(dot(_1274.xz, sunDirection.xz) / _1279, 0.0, 1.0);
        }
        else
        {
            _1288 = 0.0;
        }
        float _1315 = max((_1266.y - fogFloor) * fogThinning, -4.0);
        float _1318 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1319 = _1318 - _1315;
        float _1333;
        if (abs(_1319) > 0.001000000047497451305389404296875)
        {
            _1333 = (exp(-_1315) - exp(-_1318)) / _1319;
        }
        else
        {
            _1333 = exp(-_1315);
        }
        _1338 = mix(mix(fogColor, fogSunColor, vec3(_1288)) + (fogGlow * pow(clamp(dot(normalize(_1274), sunDirection), 0.0, 1.0), 12.0)), _1243, vec3(exp(((-fogThickness) * length(_1274)) * _1333)));
        break;
    } while(false);
    vec3 _1472;
    do
    {
        if (_1248)
        {
            _1472 = _1338;
            break;
        }
        vec3 _1345 = pass_TEXCOORD0 - mistEye;
        float _1349 = dot(_1345, mistAhead.xyz);
        vec2 _1363 = vec2(0.5) + ((vec2(dot(_1345, mistAcross.xyz), dot(_1345, mistUpward.xyz)) * 0.5) / vec2(max(_1349, 9.9999997473787516355514526367188e-05)));
        float _1371 = sqrt(clamp(_1349 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1374 = floor(_1371 + (-0.5));
        float _1375 = (_1371 - 1.0) - _1374;
        float _1376 = _1374 - 1.0;
        vec4 _1401;
        do
        {
            if (_1376 < 0.0)
            {
                _1401 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1391 = mistTile.xy * 0.5;
            _1401 = textureLod(mistMap, (vec2(_1376 - mistTile.z * trunc(_1376 / mistTile.z), floor(_1376 / mistTile.z)) + clamp(_1363, _1391, vec2(1.0) - _1391)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1402 = 0.5 - _1375;
        float _1408 = min(_1374 + 1.0, mistUpward.w - 1.0);
        vec4 _1433;
        do
        {
            if (_1408 < 0.0)
            {
                _1433 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1423 = mistTile.xy * 0.5;
            _1433 = textureLod(mistMap, (vec2(_1408 - mistTile.z * trunc(_1408 / mistTile.z), floor(_1408 / mistTile.z)) + clamp(_1363, _1423, vec2(1.0) - _1423)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1434 = 0.5 + _1375;
        vec4 _1462;
        do
        {
            if (_1374 < 0.0)
            {
                _1462 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1452 = mistTile.xy * 0.5;
            _1462 = textureLod(mistMap, (vec2(_1374 - mistTile.z * trunc(_1374 / mistTile.z), floor(_1374 / mistTile.z)) + clamp(_1363, _1452, vec2(1.0) - _1452)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1467 = ((_1401 * ((0.5 * _1402) * _1402)) + (_1462 * (0.75 - (_1375 * _1375)))) + (_1433 * ((0.5 * _1434) * _1434));
        _1472 = (_1338 * _1467.w) + _1467.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1472, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _234);
}
