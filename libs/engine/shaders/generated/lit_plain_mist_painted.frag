// Made from lit_plain_mist_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 67c8af4879c9c55d
uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
uniform vec4 paintLayers[5];
uniform vec4 paintLook;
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
uniform sampler2D texture2;
uniform sampler2D texture3;
uniform sampler2D texture4;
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
    vec3 _239 = normalize(pass_TEXCOORD3);
    vec3 _240 = dFdx(pass_TEXCOORD0);
    vec3 _241 = dFdy(pass_TEXCOORD0);
    vec2 _245 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _247 = _240.xz * paintLook.x;
    vec2 _249 = _241.xz * paintLook.x;
    float _250 = _239.x;
    float _252 = _239.z;
    bool _254 = abs(_250) > abs(_252);
    vec2 _260;
    if (_254)
    {
        _260 = pass_TEXCOORD0.zy;
    }
    else
    {
        _260 = pass_TEXCOORD0.xy;
    }
    vec2 _261 = _260 * paintLook.x;
    vec2 _267;
    if (_254)
    {
        _267 = _240.zy;
    }
    else
    {
        _267 = _240.xy;
    }
    vec2 _268 = _267 * paintLook.x;
    vec2 _274;
    if (_254)
    {
        _274 = _241.zy;
    }
    else
    {
        _274 = _241.xy;
    }
    vec2 _275 = _274 * paintLook.x;
    float _276 = _239.y;
    float _277 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _276);
    float _278 = 1.0 - _277;
    float _279 = _245.x;
    float _281 = _245.y;
    vec2 _288 = vec2((_279 * 0.800000011920928955078125) - (_281 * 0.60000002384185791015625), (_279 * 0.60000002384185791015625) + (_281 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _289 = _247.x;
    float _291 = _247.y;
    vec2 _298 = vec2((_289 * 0.800000011920928955078125) - (_291 * 0.60000002384185791015625), (_289 * 0.60000002384185791015625) + (_291 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _299 = _249.x;
    float _301 = _249.y;
    vec2 _308 = vec2((_299 * 0.800000011920928955078125) - (_301 * 0.60000002384185791015625), (_299 * 0.60000002384185791015625) + (_301 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _230[5];
    _230[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _230[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _230[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _230[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _230[0] = clamp((((1.0 - _230[1]) - _230[2]) - _230[3]) - _230[4], 0.0, 1.0);
    float _336;
    _336 = 0.0;
    vec4 _231[5];
    vec3 _232[5];
    float _337;
    for (int _339 = 0; _339 < 5; _336 = _337, _339++)
    {
        _231[_339] = vec4(0.0);
        _232[_339] = vec3(0.0);
        if (_230[_339] > 0.0040000001899898052215576171875)
        {
            vec4 _390;
            if (_278 < 1.0)
            {
                vec4 _389;
                do
                {
                    if (_339 == 0)
                    {
                        _389 = textureGrad(texture0, _245, _247, _249);
                        break;
                    }
                    if (_339 == 1)
                    {
                        _389 = textureGrad(texture1, _245, _247, _249);
                        break;
                    }
                    if (_339 == 2)
                    {
                        _389 = textureGrad(texture2, _245, _247, _249);
                        break;
                    }
                    if (_339 == 3)
                    {
                        _389 = textureGrad(texture3, _245, _247, _249);
                        break;
                    }
                    _389 = textureGrad(texture4, _245, _247, _249);
                    break;
                } while(false);
                _390 = _389;
            }
            else
            {
                _390 = vec4(0.0);
            }
            vec4 _430;
            if (_278 > 0.0)
            {
                vec4 _429;
                do
                {
                    if (_339 == 0)
                    {
                        _429 = textureGrad(texture0, _261, _268, _275);
                        break;
                    }
                    if (_339 == 1)
                    {
                        _429 = textureGrad(texture1, _261, _268, _275);
                        break;
                    }
                    if (_339 == 2)
                    {
                        _429 = textureGrad(texture2, _261, _268, _275);
                        break;
                    }
                    if (_339 == 3)
                    {
                        _429 = textureGrad(texture3, _261, _268, _275);
                        break;
                    }
                    _429 = textureGrad(texture4, _261, _268, _275);
                    break;
                } while(false);
                _430 = _429;
            }
            else
            {
                _430 = vec4(0.0);
            }
            _231[_339] = mix(_390, _430, vec4(_278));
            vec4 _467;
            do
            {
                if (_339 == 0)
                {
                    _467 = textureGrad(texture0, _288, _298, _308);
                    break;
                }
                if (_339 == 1)
                {
                    _467 = textureGrad(texture1, _288, _298, _308);
                    break;
                }
                if (_339 == 2)
                {
                    _467 = textureGrad(texture2, _288, _298, _308);
                    break;
                }
                if (_339 == 3)
                {
                    _467 = textureGrad(texture3, _288, _298, _308);
                    break;
                }
                _467 = textureGrad(texture4, _288, _298, _308);
                break;
            } while(false);
            _231[_339].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _467.z));
            vec2 _478 = ((_390.xy * 2.0) - vec2(1.0)) * (_277 * 2.0);
            vec2 _483 = ((_430.xy * 2.0) - vec2(1.0)) * (_278 * 2.0);
            vec3 _496;
            if (_254)
            {
                _496 = vec3(0.0, _483.yx);
            }
            else
            {
                _496 = vec3(_483, 0.0);
            }
            _232[_339] = vec3(_478.x, 0.0, _478.y) + _496;
            _337 = max(_336, _231[_339].w + (_230[_339] * 1.60000002384185791015625));
        }
        else
        {
            _337 = _336;
        }
    }
    vec2 _505;
    vec3 _508;
    vec3 _510;
    float _512;
    _505 = vec2(0.0);
    _508 = vec3(0.0);
    _510 = vec3(0.0);
    _512 = 0.0;
    vec2 _506;
    vec3 _509;
    vec3 _511;
    float _513;
    for (int _514 = 0; _514 < 5; _505 = _506, _508 = _509, _510 = _511, _512 = _513, _514++)
    {
        float _533;
        if (_230[_514] > 0.0040000001899898052215576171875)
        {
            _533 = max(((_231[_514].w + (_230[_514] * 1.60000002384185791015625)) - _336) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _533 = 0.0;
        }
        _509 = _508 + (paintLayers[_514].xyz * ((_231[_514].z * 2.0) * _533));
        _511 = _510 + (_232[_514] * _533);
        _506 = _505 + (vec2(paintLayers[_514].w, _231[_514].w) * _533);
        _513 = _512 + _533;
    }
    float _551 = max(_512, 9.9999997473787516355514526367188e-05);
    float _554 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _555 = vec3(_551);
    float _557 = 1.0 - _554;
    vec3 _560 = normalize(_239 - ((_510 / _555) * _557));
    float _569 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _505.y / _551)), 1.0, _554);
    float _578;
    if (_230[0] > 0.0040000001899898052215576171875)
    {
        _578 = 0.5 + _231[0].z;
    }
    else
    {
        _578 = 1.0;
    }
    vec3 _580;
    _580 = vec3(0.0);
    for (int _583 = 0; _583 < 5; )
    {
        _580 += (max((pow(max(paintLayers[_583].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _230[_583]);
        _583++;
        continue;
    }
    vec3 _608 = clamp((pass_TEXCOORD2.xyz - (_580 * _557)) / vec3(max(_554, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _616 = mix(_508 / _555, (_608 * ((_608 * ((_608 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _578, vec3(_554));
    vec3 _622 = normalize(viewPos - pass_TEXCOORD0);
    float _635;
    if ((surfaceMaps & 1) != 0)
    {
        _635 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _635 = surfaceNumbers.x;
    }
    float _636 = clamp(mix(_505.x / _551, 1.0, _554), 0.07999999821186065673828125, 1.0);
    vec3 _637 = dFdx(_560);
    vec3 _638 = dFdy(_560);
    float _643 = _636 * _636;
    float _649 = sqrt(sqrt(clamp((_643 * _643) + min(0.25 * (dot(_637, _637) + dot(_638, _638)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _651 = _616 * (1.0 - _635);
    vec3 _659 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _616, vec3(_635)) * _557;
    vec3 _664 = normalize(sunDirection);
    float _665 = _649 * _649;
    float _666 = max(_665, 0.02999999932944774627685546875);
    vec3 _667 = _560 * _560;
    float _673 = _667.x;
    float _680 = _667.y;
    float _688 = _667.z;
    vec3 _691 = (((ambientCube[int(_560.x < 0.0)] * _673) + (ambientCube[(_560.y < 0.0) ? 3 : 2] * _680)) + (ambientCube[(_560.z < 0.0) ? 5 : 4] * _688)).xyz;
    float _736;
    vec3 _737;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _700 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _705 = _239 * _239;
        vec3 _730 = ((_700 * _700) * bakedRange) * clamp(_691 / max((((ambientCube[int(_250 < 0.0)] * _705.x) + (ambientCube[(_276 < 0.0) ? 3 : 2] * _705.y)) + (ambientCube[(_252 < 0.0) ? 5 : 4] * _705.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _736 = clamp(dot(_730, vec3(0.333000004291534423828125)) / max(dot(_691, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _737 = _730;
    }
    else
    {
        _736 = 1.0;
        _737 = _691;
    }
    vec3 _746 = -_560;
    vec3 _767 = (((ambientCube[int(_746.x < 0.0)] * _673) + (ambientCube[(_746.y < 0.0) ? 3 : 2] * _680)) + (ambientCube[(_746.z < 0.0) ? 5 : 4] * _688)).xyz;
    vec3 _774 = reflect(-_622, _560);
    vec4 _776 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _649) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _777 = _776.x;
    vec2 _787 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_777 * _777, exp2((-9.27999973297119140625) * max(dot(_560, _622), 0.001000000047497451305389404296875))) * _777) + _776.y)) + _776.zw;
    vec3 _846;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _805 = _774 * _774;
            _846 = (((ambientCube[int(_774.x < 0.0)] * _805.x) + (ambientCube[(_774.y < 0.0) ? 3 : 2] * _805.y)) + (ambientCube[(_774.z < 0.0) ? 5 : 4] * _805.z)).xyz;
            break;
        }
        float _834 = _774.y;
        _846 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_834, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _665, 0.0199999995529651641845703125 + _665, _834)));
        break;
    } while(false);
    vec3 _850 = ((((_737 * (1.0 + (surfaceMoreSky + (_554 * paintLook.z)))) + (_767 * (_554 * paintLook.w))) * _651) + ((_846 * _736) * ((_659 * _787.x) + vec3(_787.y * clamp(50.0 * _659.y, 0.0, 1.0))))) * _569;
    vec3 _860;
    if (surfaceGlow.w > 0.0)
    {
        _860 = _850 + (((_767 * surfaceGlow.w) * _651) * _569);
    }
    else
    {
        _860 = _850;
    }
    vec3 _1188;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1106;
        do
        {
            vec3 _875 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _876 = dFdx(_875);
            vec3 _877 = dFdy(_875);
            if (shadowsEnabled == 0)
            {
                _1106 = 0.0;
                break;
            }
            float _883 = dot(_239, _664);
            if (_883 <= 0.0)
            {
                _1106 = 1.0;
                break;
            }
            float _887 = _875.z;
            if (_887 > 1.0)
            {
                _1106 = 0.0;
                break;
            }
            float _894 = 1.0 - (32.0 * shadowTexel);
            vec2 _898 = _875.xy - vec2(0.5);
            vec2 _903 = abs((_898 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _907 = max(_903.x, _903.y) * 2.0;
            bool _914;
            if (_907 >= _894)
            {
                _914 = shadowCount > 1;
            }
            else
            {
                _914 = false;
            }
            int _915 = int(_914);
            bool _916 = false;
            bool _917 = true;
            float _933;
            if (!_914)
            {
                _933 = _907;
            }
            else
            {
                vec2 _928 = abs((_898 * shadowAreas[1].x) + shadowAreas[1].yz);
                _933 = max(_928.x, _928.y) * 2.0;
            }
            if (_933 >= _894)
            {
                _1106 = 0.0;
                break;
            }
            float _942 = _876.x;
            float _943 = _877.y;
            float _945 = _876.y;
            float _946 = _877.x;
            float _949 = _876.z;
            float _951 = _877.z;
            vec3 _981 = vec3(_876.xy * shadowAreas[_915].x, _949);
            vec3 _986 = vec3(_877.xy * shadowAreas[_915].x, _951);
            int _989 = 0;
            int _990 = 0;
            float _996 = shadowTexel * 0.75;
            float _997 = _887 - ((shadowTexelDepth / shadowAreas[_915].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_883 * _883, 1.0)) / _883, ((length(vec2((_949 * _943) - (_945 * _951), (_942 * _951) - (_949 * _946))) / max(abs((_942 * _943) - (_945 * _946)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1003 = abs(_981.xy) + abs(_986.xy);
            float _1007 = max(max(_1003.x, _1003.y), 1.0000000116860974230803549289703e-07);
            float _1010 = min(1.0, (10.0 * shadowTexel) / _1007);
            float _1011 = 0.560000002384185791015625 * _1010;
            vec3 _1012 = _981 * _1011;
            float _1013 = 0.189999997615814208984375 * _1010;
            vec3 _1014 = _981 * _1013;
            vec3 _1015 = _986 * _1011;
            vec3 _1016 = _986 * _1013;
            float _1018 = shadowTexel * (-0.75);
            vec3 _1020 = (_1014 + _1015) + vec3(_1018, _1018, 0.0);
            vec2 _1024 = vec2(float(_915 - 2 * (_915 / 2)), 0.0) + vec3(((_898 * shadowAreas[_915].x) + vec2(0.5)) + shadowAreas[_915].yz, _997).xy;
            vec3 _1037 = (_1012 - _1016) + vec3(_996, _1018, 0.0);
            vec3 _1051 = (_1016 - _1012) + vec3(_1018, _996, 0.0);
            vec3 _1065 = (vec3(_996, _996, 0.0) - _1014) - _1015;
            float _1078 = 2.5 * shadowTexel;
            float _1089 = clamp(((((((textureLod(shadowMap, vec3((_1024 + _1020.xy) * shadowSpace, _997 + min(_1020.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1024 + _1037.xy) * shadowSpace, _997 + min(_1037.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1024 + _1051.xy) * shadowSpace, _997 + min(_1051.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1024 + _1065.xy) * shadowSpace, _997 + min(_1065.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1078 / clamp(1.5 * _1007, shadowTexel * 0.3125, _1078), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1090 = 2;
            int _1091 = 1;
            float _1105;
            if ((_914 ? 2 : 1) < shadowCount)
            {
                _1105 = 1.0 - _1089;
            }
            else
            {
                _1105 = (1.0 - _1089) * clamp((_894 - _933) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1106 = _1105;
            break;
        } while(false);
        float _1108 = dot(_560, _664);
        vec3 _1111 = normalize(_664 + _622);
        vec3 _1112 = cross(_560, _1111);
        float _1114 = clamp(dot(_664, _1111), 0.0, 1.0);
        float _1117 = clamp(dot(_560, _1111), 0.0, 1.0) * _666;
        float _1121 = _666 / (dot(_1112, _1112) + (_1117 * _1117));
        float _1184;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1184 = 1.0;
                break;
            }
            vec2 _1161 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1163 = abs(_1161 - vec2(0.5));
            _1184 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1161, 0.0).x, clamp((0.5 - max(_1163.x, _1163.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1188 = _860 + ((((sunColor * clamp(_1108, 0.0, 1.0)) * (_651 + (_659 * min((_1121 * _1121) / (max(_1114 * _1114, 0.100000001490116119384765625) * ((_666 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _651) * (surfaceGlow.w * clamp(-_1108, 0.0, 1.0)))) * ((1.0 - _1106) * _1184));
    }
    else
    {
        _1188 = _860;
    }
    vec3 _1190;
    _1190 = _1188;
    vec3 _1191;
    int _1193 = 0;
    for (;;)
    {
        bool _1203;
        if (_1193 < 32)
        {
            _1203 = _1193 < lightCount;
        }
        else
        {
            _1203 = false;
        }
        if (_1203)
        {
            vec3 _1208 = lightPlace[_1193].xyz - pass_TEXCOORD0;
            float _1209 = dot(_1208, _1208);
            float _1212 = lightPlace[_1193].w * lightPlace[_1193].w;
            if (_1209 < _1212)
            {
                int _1224 = int(lightColor[_1193].w) & 3;
                vec3 _1237;
                if (_1224 >= 2)
                {
                    _1237 = _1208 + (lightSide[_1193].xyz * clamp((-dot(_1208, lightSide[_1193].xyz)) / max(dot(lightSide[_1193].xyz, lightSide[_1193].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1237 = _1208;
                }
                float _1238 = dot(_1237, _1237);
                vec3 _1241 = _1237 * inversesqrt(max(_1238, 9.9999999747524270787835121154785e-07));
                float _1242 = _1209 / _1212;
                float _1245 = clamp(1.0 - (_1242 * _1242), 0.0, 1.0);
                float _1251 = (_1245 * _1245) / max(_1238, max(lightAim[_1193].w * lightAim[_1193].w, 0.00999999977648258209228515625));
                float _1275;
                if (_1224 == 1)
                {
                    float _1263 = clamp((dot(-_1241, lightAim[_1193].xyz) - lightSide[_1193].x) * lightSide[_1193].y, 0.0, 1.0);
                    _1275 = _1251 * (_1263 * _1263);
                }
                else
                {
                    float _1274;
                    if (_1224 == 2)
                    {
                        _1274 = _1251 * clamp(-dot(_1241, lightAim[_1193].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1274 = _1251;
                    }
                    _1275 = _1274;
                }
                bvec3 _1284 = bvec3((int(lightColor[_1193].w) & 64) != 0);
                vec3 _1289 = normalize(_1241 + _622);
                vec3 _1290 = cross(_560, _1289);
                float _1292 = clamp(dot(_1241, _1289), 0.0, 1.0);
                float _1295 = clamp(dot(_560, _1289), 0.0, 1.0) * _666;
                float _1299 = _666 / (dot(_1290, _1290) + (_1295 * _1295));
                _1191 = _1190 + ((min(lightColor[_1193].xyz * _1275, vec3(1000.0)) * clamp(dot(_560, _1241), 0.0, 1.0)) * (vec3(_1284.x ? vec3(0.0).x : _651.x, _1284.y ? vec3(0.0).y : _651.y, _1284.z ? vec3(0.0).z : _651.z) + (_659 * min((_1299 * _1299) / (max(_1292 * _1292, 0.100000001490116119384765625) * ((_666 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1191 = _1190;
            }
            _1190 = _1191;
            _1193++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1331;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1324 = texture(texture5, pass_TEXCOORD1).xyz;
        _1331 = surfaceGlow.xyz * (_1324 * ((_1324 * ((_1324 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1331 = surfaceGlow.xyz;
    }
    vec3 _1335 = (_1190 + _1331) * exposure;
    vec3 _1408;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1408 = _1335;
            break;
        }
        vec3 _1343 = pass_TEXCOORD0 - viewPos;
        float _1345 = max(length(_1343), 0.001000000047497451305389404296875);
        float _1347 = dot(_1343, sunDirection) / _1345;
        float _1350 = airAhead * airAhead;
        float _1356 = inversesqrt(max((1.0 + _1350) - ((2.0 * airAhead) * _1347), 9.9999997473787516355514526367188e-05));
        float _1385 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1388 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1389 = _1388 - _1385;
        float _1403;
        if (abs(_1389) > 0.001000000047497451305389404296875)
        {
            _1403 = (exp(-_1385) - exp(-_1388)) / _1389;
        }
        else
        {
            _1403 = exp(-_1385);
        }
        _1408 = mix(((airEven * (1.0 + (_1347 * _1347))) + (airForward * ((((1.0 - _1350) * _1356) * _1356) * _1356))) + airAround, _1335, exp((-airHides) * (_1345 * _1403)));
        break;
    } while(false);
    vec3 _1446;
    if (isUnbounded != 0)
    {
        _1446 = _1408;
    }
    else
    {
        vec3 _1445;
        do
        {
            float _1421 = max(_1408.x, max(_1408.y, _1408.z));
            if (_1421 < 0.7599999904632568359375)
            {
                _1445 = _1408;
                break;
            }
            float _1427 = 1.0 - (0.0576000027358531951904296875 / (_1421 + (-0.519999980926513671875)));
            _1445 = mix(mix(vec3(_1427), (_1408 * _1427) / vec3(_1421), vec3(1.0 / ((0.1500000059604644775390625 * (_1421 - _1427)) + 1.0))), mix(_1408, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1408, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1408)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1446 = _1445;
    }
    bool _1451;
    vec3 _1469;
    do
    {
        _1451 = mistAhead.w <= 0.0;
        if (_1451)
        {
            _1469 = viewPos;
            break;
        }
        vec3 _1456 = pass_TEXCOORD0 - mistEye;
        _1469 = mistEye + (_1456 * min(1.0 / max(dot(_1456, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1541;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1541 = _1446;
            break;
        }
        vec3 _1477 = pass_TEXCOORD0 - _1469;
        float _1482 = sqrt(dot(_1477, _1477) * dot(sunDirection.xz, sunDirection.xz));
        float _1491;
        if (_1482 > 9.9999997473787516355514526367188e-05)
        {
            _1491 = clamp(dot(_1477.xz, sunDirection.xz) / _1482, 0.0, 1.0);
        }
        else
        {
            _1491 = 0.0;
        }
        float _1518 = max((_1469.y - fogFloor) * fogThinning, -4.0);
        float _1521 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1522 = _1521 - _1518;
        float _1536;
        if (abs(_1522) > 0.001000000047497451305389404296875)
        {
            _1536 = (exp(-_1518) - exp(-_1521)) / _1522;
        }
        else
        {
            _1536 = exp(-_1518);
        }
        _1541 = mix(mix(fogColor, fogSunColor, vec3(_1491)) + (fogGlow * pow(clamp(dot(normalize(_1477), sunDirection), 0.0, 1.0), 12.0)), _1446, vec3(exp(((-fogThickness) * length(_1477)) * _1536)));
        break;
    } while(false);
    vec3 _1675;
    do
    {
        if (_1451)
        {
            _1675 = _1541;
            break;
        }
        vec3 _1548 = pass_TEXCOORD0 - mistEye;
        float _1552 = dot(_1548, mistAhead.xyz);
        vec2 _1566 = vec2(0.5) + ((vec2(dot(_1548, mistAcross.xyz), dot(_1548, mistUpward.xyz)) * 0.5) / vec2(max(_1552, 9.9999997473787516355514526367188e-05)));
        float _1574 = sqrt(clamp(_1552 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1577 = floor(_1574 + (-0.5));
        float _1578 = (_1574 - 1.0) - _1577;
        float _1579 = _1577 - 1.0;
        vec4 _1604;
        do
        {
            if (_1579 < 0.0)
            {
                _1604 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1594 = mistTile.xy * 0.5;
            _1604 = textureLod(mistMap, (vec2(_1579 - mistTile.z * trunc(_1579 / mistTile.z), floor(_1579 / mistTile.z)) + clamp(_1566, _1594, vec2(1.0) - _1594)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1605 = 0.5 - _1578;
        float _1611 = min(_1577 + 1.0, mistUpward.w - 1.0);
        vec4 _1636;
        do
        {
            if (_1611 < 0.0)
            {
                _1636 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1626 = mistTile.xy * 0.5;
            _1636 = textureLod(mistMap, (vec2(_1611 - mistTile.z * trunc(_1611 / mistTile.z), floor(_1611 / mistTile.z)) + clamp(_1566, _1626, vec2(1.0) - _1626)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1637 = 0.5 + _1578;
        vec4 _1665;
        do
        {
            if (_1577 < 0.0)
            {
                _1665 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1655 = mistTile.xy * 0.5;
            _1665 = textureLod(mistMap, (vec2(_1577 - mistTile.z * trunc(_1577 / mistTile.z), floor(_1577 / mistTile.z)) + clamp(_1566, _1655, vec2(1.0) - _1655)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1670 = ((_1604 * ((0.5 * _1605) * _1605)) + (_1665 * (0.75 - (_1578 * _1578)))) + (_1636 * ((0.5 * _1637) * _1637));
        _1675 = (_1541 * _1670.w) + _1670.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1675, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
