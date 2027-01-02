// Made from water_drops_lit.frag.hlsl by tools/build_shaders.py; edit that file instead. 4a941208c51d0d31
uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
uniform mat4 toClip;
uniform mat4 lightViewProj;
uniform vec4 sceneSpan;
uniform vec4 sceneEnds;
uniform vec4 distancePlace;
uniform vec2 distanceScale;
uniform float ripplesSteep;
uniform float waterTurn;
uniform vec3 waterColor;
uniform float insideNearest;
uniform vec3 lookTakes;
uniform float insideAcross;
uniform vec3 insideLevel;
uniform float insidePlain;
uniform vec4 deepens;
uniform vec2 foamLeans;
uniform vec4 windWaves[8];
uniform vec4 windBlow;
uniform vec4 windHigher[4];
uniform vec4 windSpans[4];
uniform vec4 capMoves;
uniform vec2 capLines;
uniform float capWind;
uniform float capCover;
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
uniform vec4 waterLightPlaces[4];
uniform vec4 waterTiles[4];
uniform vec4 waterTakes[4];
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
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2D reflectionMap;
uniform sampler2D mistMap;

in vec4 pass_TEXCOORD0;
in vec4 pass_TEXCOORD1;
in vec3 pass_TEXCOORD2;
in vec3 pass_TEXCOORD3;
layout(location = 0) out vec4 finalColor;

void main()
{
    float _210 = dot(pass_TEXCOORD1.xy, pass_TEXCOORD1.xy);
    bool _213 = pass_TEXCOORD1.z > 0.5;
    float _220 = 1.0 - _210;
    vec3 _225 = normalize(((pass_TEXCOORD2 * pass_TEXCOORD1.x) + (pass_TEXCOORD3 * pass_TEXCOORD1.y)) + (cross(pass_TEXCOORD2, pass_TEXCOORD3) * sqrt(max(_220, 0.0))));
    float _270;
    if (_213)
    {
        float _242 = pass_TEXCOORD1.w * 6.0;
        float _243 = cos(_242);
        float _245 = sin(_242);
        vec4 _255 = texture(texture0, vec2(fract(pass_TEXCOORD1.w * 17.0), fract(pass_TEXCOORD1.w * 91.0)) + (vec2((pass_TEXCOORD1.x * _243) - (pass_TEXCOORD1.y * _245), (pass_TEXCOORD1.x * _245) + (pass_TEXCOORD1.y * _243)) * 0.0500000007450580596923828125));
        float _256 = _255.x;
        _270 = ((smoothstep(_256 - 0.1500000059604644775390625, _256 + 0.550000011920928955078125, _220 * (0.3499999940395355224609375 + (0.64999997615814208984375 * pass_TEXCOORD0.w))) * clamp(_220 * 1.5, 0.0, 1.0)) * clamp(pass_TEXCOORD0.w * 1.39999997615814208984375, 0.0, 1.0)) * 0.699999988079071044921875;
    }
    else
    {
        _270 = (pass_TEXCOORD0.w * (1.0 - smoothstep(0.699999988079071044921875, 1.0, _210))) * mix(0.5, 0.949999988079071044921875, _210);
    }
    if ((_270 - 0.0040000001899898052215576171875) < 0.0)
    {
        discard;
    }
    vec3 _279 = normalize(viewPos - pass_TEXCOORD0.xyz);
    vec3 _282 = normalize(sunDirection);
    float _1003;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec4 _297 = lightViewProj * vec4(pass_TEXCOORD0.xyz, 1.0);
        float _956;
        do
        {
            vec3 _305 = ((_297.xyz / vec3(_297.w)) * 0.5) + vec3(0.5);
            vec3 _306 = dFdx(_305);
            vec3 _307 = dFdy(_305);
            if (shadowsEnabled == 0)
            {
                _956 = 0.0;
                break;
            }
            float _313 = dot(_282, _282);
            if (_313 <= 0.0)
            {
                _956 = 1.0;
                break;
            }
            float _317 = _305.z;
            if (_317 > 1.0)
            {
                _956 = 0.0;
                break;
            }
            float _324 = 1.0 - (32.0 * shadowTexel);
            vec2 _328 = _305.xy - vec2(0.5);
            vec2 _333 = abs((_328 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _337 = max(_333.x, _333.y) * 2.0;
            bool _344;
            if (_337 >= _324)
            {
                _344 = shadowCount > 1;
            }
            else
            {
                _344 = false;
            }
            float _358;
            if (_344)
            {
                vec2 _353 = abs((_328 * shadowAreas[1].x) + shadowAreas[1].yz);
                _358 = max(_353.x, _353.y) * 2.0;
            }
            else
            {
                _358 = _337;
            }
            bool _366;
            if (_358 >= _324)
            {
                _366 = shadowCount > 2;
            }
            else
            {
                _366 = false;
            }
            float _380;
            if (_366)
            {
                vec2 _375 = abs((_328 * shadowAreas[2].x) + shadowAreas[2].yz);
                _380 = max(_375.x, _375.y) * 2.0;
            }
            else
            {
                _380 = _358;
            }
            bool _388;
            if (_380 >= _324)
            {
                _388 = shadowCount > 3;
            }
            else
            {
                _388 = false;
            }
            float _402;
            if (_388)
            {
                vec2 _397 = abs((_328 * shadowAreas[3].x) + shadowAreas[3].yz);
                _402 = max(_397.x, _397.y) * 2.0;
            }
            else
            {
                _402 = _380;
            }
            int _403 = _388 ? 3 : (_366 ? 2 : int(_344));
            if (_402 >= _324)
            {
                _956 = 0.0;
                break;
            }
            float _412 = _306.x;
            float _413 = _307.y;
            float _415 = _306.y;
            float _416 = _307.x;
            float _419 = _306.z;
            float _421 = _307.z;
            float _437 = min(max(sqrt(1.0 - min(_313 * _313, 1.0)) / _313, ((length(vec2((_419 * _413) - (_415 * _421), (_412 * _421) - (_419 * _416))) / max(abs((_412 * _413) - (_415 * _416)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _441 = bvec3(abs(_282.y) > 0.9900000095367431640625);
            vec3 _444 = normalize(cross(vec3(_441.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _441.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _441.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _282));
            vec2 _452 = (vec2(dot(_282, _444), dot(_282, cross(_282, _444))) * 1.5) * clamp(_437 * 0.25, 0.0, 1.0);
            float _809;
            if (softShadows != 0)
            {
                float _808;
                do
                {
                    vec2 _603 = vec2(float(_403 - 2 * (_403 / 2)), float(_403 / 2));
                    float _611 = _317 - ((shadowTexelDepth / shadowAreas[_403].x) * (1.0 + (2.5 * _437)));
                    vec3 _614 = vec3(vec3(((_328 * shadowAreas[_403].x) + vec2(0.5)) + shadowAreas[_403].yz, _317).xy + (_452 * shadowTexel), _611);
                    float _617 = tan(sunSize);
                    float _624 = max(min(9.5 / max(_617 * shadowAreas[_403].x, 9.9999999747524270787835121154785e-07), _611 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _627 = ((_624 * _617) * shadowAreas[_403].x) * shadowTexel;
                    float _631 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _635 = (((_437 * _627) / shadowTexel) * shadowTexelDepth) / shadowAreas[_403].x;
                    vec2 _639 = _603 + _614.xy;
                    float _647;
                    _647 = 1.0 - textureLod(shadowMap, vec3(_639 * shadowSpace, _611), 0.0);
                    for (int _650 = 0; _650 < 8; )
                    {
                        float _654 = float(_650);
                        float _657 = (_654 * 2.3999631404876708984375) + (_631 * 6.283185482025146484375);
                        vec2 _664 = vec2(cos(_657), sin(_657)) * sqrt((_654 + 0.5) * 0.125);
                        float _668 = (-_635) * length(_664);
                        _647 += (1.0 - textureLod(shadowMap, vec3((_639 + vec3(_664 * _627, _668).xy) * shadowSpace, _611 + min(_668, 0.0)), 0.0));
                        _650++;
                        continue;
                    }
                    bool _686;
                    if (_647 >= 0.00999999977648258209228515625)
                    {
                        _686 = _647 > 8.9899997711181640625;
                    }
                    else
                    {
                        _686 = true;
                    }
                    if (_686)
                    {
                        _808 = float(_647 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _691 = _306.xy;
                    vec2 _694 = _307.xy;
                    vec2 _697 = abs(_691 * shadowAreas[_403].x) + abs(_694 * shadowAreas[_403].x);
                    float _704 = min(1.0, (10.0 * shadowTexel) / max(max(_697.x, _697.y), 1.0000000116860974230803549289703e-07));
                    float _706;
                    _706 = 0.0;
                    float _707;
                    for (int _709 = 0; _709 < 8; _706 = _707, _709++)
                    {
                        float _715 = float(_709);
                        float _716 = _715 * 2.3999631404876708984375;
                        float _718 = _716 + ((1.0 - _631) * 6.283185482025146484375);
                        float _724 = sqrt((_715 + 0.5) * 0.125);
                        vec2 _727 = ((vec2(cos(_718), sin(_718)) * _724) * 0.5) * _704;
                        float _728 = _727.x;
                        float _731 = _727.y;
                        vec2 _734 = ((_691 * _728) * shadowAreas[_403].x) + ((_694 * _731) * shadowAreas[_403].x);
                        vec3 _742 = _614 + vec3(_734, min((_728 * _419) + (_731 * _421), 0.0));
                        float _744 = _716 + (_631 * 6.283185482025146484375);
                        vec2 _751 = (((vec2(cos(_744), sin(_744)) * _724) * _617) * shadowAreas[_403].x) * shadowTexel;
                        float _756;
                        float _758;
                        _756 = 1.0;
                        _758 = 1.0;
                        float _753 = 0.0;
                        int _760 = 0;
                        for (; _760 < (4 + min(softShadows, 0)); )
                        {
                            float _770 = ((float(_760) + 0.5) + (0.5 * _631)) * 0.25;
                            float _773 = ((_624 - 1.0) * _770) * _770;
                            float _754 = 1.0 + _773;
                            vec2 _774 = _751 * _754;
                            float _776 = ((-1.0) - _773) * shadowTexelDepth;
                            float _777 = _774.x;
                            vec2 _783 = _603 + _742.xy;
                            float _787 = _742.z;
                            float _757 = textureLod(shadowMap, vec3((_783 + vec3(_777, _774.y, _776).xy) * shadowSpace, _787 + min(_776, 0.0)), 0.0);
                            float _791 = -_753;
                            float _792 = _791 * shadowTexelDepth;
                            _753 = _754;
                            _756 = _757;
                            _758 *= (1.0 - clamp(_757 - textureLod(shadowMap, vec3((_783 + vec3(_777, _774.y, _792).xy) * shadowSpace, _787 + min(_792, 0.0)), 0.0), 0.0, 1.0));
                            _760++;
                            continue;
                        }
                        _707 = _706 + (_758 * _756);
                    }
                    _808 = _706 * 0.125;
                    break;
                } while(false);
                _809 = _808;
            }
            else
            {
                vec3 _473 = vec3(_306.xy * shadowAreas[_403].x, _419);
                vec3 _478 = vec3(_307.xy * shadowAreas[_403].x, _421);
                float _488 = shadowTexel * 0.75;
                float _492 = _317 - ((shadowTexelDepth / shadowAreas[_403].x) * (1.0 + (2.5 * _437)));
                vec2 _500 = abs(_473.xy) + abs(_478.xy);
                float _504 = max(max(_500.x, _500.y), 1.0000000116860974230803549289703e-07);
                float _507 = min(1.0, (10.0 * shadowTexel) / _504);
                float _508 = 0.560000002384185791015625 * _507;
                vec3 _509 = _473 * _508;
                float _510 = 0.189999997615814208984375 * _507;
                vec3 _511 = _473 * _510;
                vec3 _512 = _478 * _508;
                vec3 _513 = _478 * _510;
                float _515 = shadowTexel * (-0.75);
                vec3 _517 = (_511 + _512) + vec3(_515, _515, 0.0);
                vec2 _521 = vec2(float(_403 - 2 * (_403 / 2)), float(_403 / 2)) + vec3(vec3(((_328 * shadowAreas[_403].x) + vec2(0.5)) + shadowAreas[_403].yz, _317).xy + (_452 * shadowTexel), _492).xy;
                vec3 _534 = (_509 - _513) + vec3(_488, _515, 0.0);
                vec3 _548 = (_513 - _509) + vec3(_515, _488, 0.0);
                vec3 _562 = (vec3(_488, _488, 0.0) - _511) - _512;
                float _575 = 2.5 * shadowTexel;
                _809 = clamp(((((((textureLod(shadowMap, vec3((_521 + _517.xy) * shadowSpace, _492 + min(_517.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_521 + _534.xy) * shadowSpace, _492 + min(_534.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_521 + _548.xy) * shadowSpace, _492 + min(_548.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_521 + _562.xy) * shadowSpace, _492 + min(_562.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _575 / clamp(1.5 * _504, shadowTexel * 0.3125, _575), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _813 = clamp(((_402 - _324) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _954;
            if (_813 > 0.0)
            {
                int _817 = _403 + 1;
                float _952;
                if (_817 < shadowCount)
                {
                    vec3 _838 = vec3(_306.xy * shadowAreas[_817].x, _419);
                    vec3 _843 = vec3(_307.xy * shadowAreas[_817].x, _421);
                    float _853 = shadowTexel * 0.75;
                    float _857 = _317 - ((shadowTexelDepth / shadowAreas[_817].x) * (1.0 + (2.5 * _437)));
                    vec2 _865 = abs(_838.xy) + abs(_843.xy);
                    float _869 = max(max(_865.x, _865.y), 1.0000000116860974230803549289703e-07);
                    float _872 = min(1.0, (10.0 * shadowTexel) / _869);
                    float _873 = 0.560000002384185791015625 * _872;
                    vec3 _874 = _838 * _873;
                    float _875 = 0.189999997615814208984375 * _872;
                    vec3 _876 = _838 * _875;
                    vec3 _877 = _843 * _873;
                    vec3 _878 = _843 * _875;
                    float _880 = shadowTexel * (-0.75);
                    vec3 _882 = (_876 + _877) + vec3(_880, _880, 0.0);
                    vec2 _886 = vec2(float(_817 - 2 * (_817 / 2)), float(_817 / 2)) + vec3(vec3(((_328 * shadowAreas[_817].x) + vec2(0.5)) + shadowAreas[_817].yz, _317).xy + (_452 * shadowTexel), _857).xy;
                    vec3 _899 = (_874 - _878) + vec3(_853, _880, 0.0);
                    vec3 _913 = (_878 - _874) + vec3(_880, _853, 0.0);
                    vec3 _927 = (vec3(_853, _853, 0.0) - _876) - _877;
                    float _940 = 2.5 * shadowTexel;
                    _952 = clamp(((((((textureLod(shadowMap, vec3((_886 + _882.xy) * shadowSpace, _857 + min(_882.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_886 + _899.xy) * shadowSpace, _857 + min(_899.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_886 + _913.xy) * shadowSpace, _857 + min(_913.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_886 + _927.xy) * shadowSpace, _857 + min(_927.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _940 / clamp(1.5 * _869, shadowTexel * 0.3125, _940), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _952 = 1.0;
                }
                _954 = mix(_809, _952, _813);
            }
            else
            {
                _954 = _809;
            }
            _956 = 1.0 - _954;
            break;
        } while(false);
        float _1001;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1001 = 1.0;
                break;
            }
            vec2 _978 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _980 = abs(_978 - vec2(0.5));
            _1001 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _978, 0.0).x, clamp((0.5 - max(_980.x, _980.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1003 = (1.0 - _956) * _1001;
    }
    else
    {
        _1003 = 0.0;
    }
    float _1006 = clamp(-dot(_279, _282), 0.0, 1.0);
    vec3 _1018 = ((ambientCube[2] * 1.0).xyz * 0.699999988079071044921875) + (sunColor * (_1003 * (0.1599999964237213134765625 + (((0.4000000059604644775390625 * _1006) * _1006) * _1006))));
    vec3 _1349;
    if (!_213)
    {
        float _1023 = max(dot(_225, _279), 0.001000000047497451305389404296875);
        vec3 _1024 = -_279;
        vec3 _1025 = refract(_1024, _225, 0.750187575817108154296875);
        vec3 _1030 = normalize((_1025 * (2.0 * dot(_1024, _1025))) + _279);
        float _1035 = _1030.x;
        float _1036 = _1030.y;
        float _1037 = abs(_1036);
        float _1038 = _1030.z;
        vec3 _1039 = vec3(_1035, _1037, _1038);
        bool _1042 = skyRow >= 0;
        bool _1048;
        if (_1042)
        {
            _1048 = bakedRange <= 0.0;
        }
        else
        {
            _1048 = false;
        }
        vec3 _1169;
        if (_1048)
        {
            vec2 _1097 = vec2(2.0, reflectionRows);
            vec3 _1106 = _1039 / vec3((abs(_1035) + abs(_1037)) + abs(_1038));
            vec2 _1113 = vec2((_1106.x < 0.0) ? (-1.0) : 1.0, (_1106.z < 0.0) ? (-1.0) : 1.0);
            bool _1115 = _1106.y >= 0.0;
            vec2 _1124;
            if (_1115)
            {
                _1124 = _1106.xz;
            }
            else
            {
                _1124 = (vec2(1.0) - abs(_1106.zx)) * _1113;
            }
            float _1132 = float(skyRow);
            float _1142 = reflectionSize * 0.5;
            vec2 _1151;
            if (_1115)
            {
                _1151 = _1106.xz;
            }
            else
            {
                _1151 = (vec2(1.0) - abs(_1106.zx)) * _1113;
            }
            _1169 = mix(textureLod(reflectionMap, (vec2(0.0, _1132) + ((((((_1124 * 0.5) + vec2(0.5)) * (reflectionSize - 2.0)) + vec2(1.0)) / vec2(reflectionSize)) * 1.0)) / _1097, 0.0).xyz, textureLod(reflectionMap, (vec2(1.0, _1132) + ((((((_1151 * 0.5) + vec2(0.5)) * (_1142 - 2.0)) + vec2(1.0)) / vec2(_1142)) * 0.5)) / _1097, 0.0).xyz, vec3(0.380434811115264892578125));
        }
        else
        {
            vec3 _1094;
            do
            {
                if (bakedRange > 0.0)
                {
                    vec3 _1059 = _1039 * _1039;
                    _1094 = (((ambientCube[int(_1035 < 0.0)] * _1059.x) + (ambientCube[(_1037 < 0.0) ? 3 : 2] * _1059.y)) + (ambientCube[(_1038 < 0.0) ? 5 : 4] * _1059.z)).xyz;
                    break;
                }
                _1094 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1037, 0.0, 1.0)))), vec3(smoothstep(-0.0425000004470348358154296875, 0.0425000004470348358154296875, _1037)));
                break;
            } while(false);
            _1169 = _1094;
        }
        vec3 _1173 = reflect(_1024, _225);
        float _1174 = _1173.x;
        float _1175 = _1173.y;
        float _1176 = abs(_1175);
        float _1177 = _1173.z;
        vec3 _1178 = vec3(_1174, _1176, _1177);
        bool _1184;
        if (_1042)
        {
            _1184 = bakedRange <= 0.0;
        }
        else
        {
            _1184 = false;
        }
        vec3 _1305;
        if (_1184)
        {
            vec2 _1233 = vec2(2.0, reflectionRows);
            vec3 _1242 = _1178 / vec3((abs(_1174) + abs(_1176)) + abs(_1177));
            vec2 _1249 = vec2((_1242.x < 0.0) ? (-1.0) : 1.0, (_1242.z < 0.0) ? (-1.0) : 1.0);
            bool _1251 = _1242.y >= 0.0;
            vec2 _1260;
            if (_1251)
            {
                _1260 = _1242.xz;
            }
            else
            {
                _1260 = (vec2(1.0) - abs(_1242.zx)) * _1249;
            }
            float _1268 = float(skyRow);
            float _1278 = reflectionSize * 0.5;
            vec2 _1287;
            if (_1251)
            {
                _1287 = _1242.xz;
            }
            else
            {
                _1287 = (vec2(1.0) - abs(_1242.zx)) * _1249;
            }
            _1305 = mix(textureLod(reflectionMap, (vec2(0.0, _1268) + ((((((_1260 * 0.5) + vec2(0.5)) * (reflectionSize - 2.0)) + vec2(1.0)) / vec2(reflectionSize)) * 1.0)) / _1233, 0.0).xyz, textureLod(reflectionMap, (vec2(1.0, _1268) + ((((((_1287 * 0.5) + vec2(0.5)) * (_1278 - 2.0)) + vec2(1.0)) / vec2(_1278)) * 0.5)) / _1233, 0.0).xyz, vec3(0.380434811115264892578125));
        }
        else
        {
            vec3 _1230;
            do
            {
                if (bakedRange > 0.0)
                {
                    vec3 _1195 = _1178 * _1178;
                    _1230 = (((ambientCube[int(_1174 < 0.0)] * _1195.x) + (ambientCube[(_1176 < 0.0) ? 3 : 2] * _1195.y)) + (ambientCube[(_1177 < 0.0) ? 5 : 4] * _1195.z)).xyz;
                    break;
                }
                _1230 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1176, 0.0, 1.0)))), vec3(smoothstep(-0.0425000004470348358154296875, 0.0425000004470348358154296875, _1176)));
                break;
            } while(false);
            _1305 = _1230;
        }
        float _1313 = clamp(dot(_225, _282), 0.0, 1.0);
        vec3 _1315 = normalize(_282 + _279);
        float _1317 = clamp(dot(_225, _1315), 0.0, 1.0);
        float _1323 = (((_1317 * 0.00020735998987220227718353271484375) - _1317) * _1317) + 1.0;
        _1349 = mix(_1018, mix(_1169 * ((_1036 < 0.0) ? 0.449999988079071044921875 : 1.0), _1305 * ((_1175 < 0.0) ? 0.449999988079071044921875 : 1.0), vec3(0.0199999995529651641845703125 + (0.980000019073486328125 * pow(1.0 - _1023, 5.0)))), vec3(0.699999988079071044921875)) + (((sunColor * _1313) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_279, _1315), 0.0, 1.0), 5.0))) * min(0.00010367999493610113859176635742188 / ((_1323 * _1323) * max((_1313 * sqrt(((_1023 * _1023) * 0.999792635440826416015625) + 0.00020735998987220227718353271484375)) + (_1023 * sqrt(((_1313 * _1313) * 0.999792635440826416015625) + 0.00020735998987220227718353271484375)), 9.9999997473787516355514526367188e-05)), 64.0))) * _1003);
    }
    else
    {
        _1349 = _1018;
    }
    vec3 _1352 = _1349 * exposure;
    vec3 _1424;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1424 = _1352;
            break;
        }
        vec3 _1360 = pass_TEXCOORD0.xyz - viewPos;
        float _1362 = max(length(_1360), 0.001000000047497451305389404296875);
        float _1364 = dot(_1360, sunDirection) / _1362;
        float _1367 = airAhead * airAhead;
        float _1373 = inversesqrt(max((1.0 + _1367) - ((2.0 * airAhead) * _1364), 9.9999997473787516355514526367188e-05));
        float _1401 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1404 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1405 = _1404 - _1401;
        float _1419;
        if (abs(_1405) > 0.001000000047497451305389404296875)
        {
            _1419 = (exp(-_1401) - exp(-_1404)) / _1405;
        }
        else
        {
            _1419 = exp(-_1401);
        }
        _1424 = mix(((airEven * (1.0 + (_1364 * _1364))) + (airForward * ((((1.0 - _1367) * _1373) * _1373) * _1373))) + airAround, _1352, exp((-airHides) * (_1362 * _1419)));
        break;
    } while(false);
    vec3 _1462;
    if (isUnbounded != 0)
    {
        _1462 = _1424;
    }
    else
    {
        vec3 _1461;
        do
        {
            float _1437 = max(_1424.x, max(_1424.y, _1424.z));
            if (_1437 < 0.7599999904632568359375)
            {
                _1461 = _1424;
                break;
            }
            float _1443 = 1.0 - (0.0576000027358531951904296875 / (_1437 + (-0.519999980926513671875)));
            _1461 = mix(mix(vec3(_1443), (_1424 * _1443) / vec3(_1437), vec3(1.0 / ((0.1500000059604644775390625 * (_1437 - _1443)) + 1.0))), mix(_1424, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1424, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1424)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1462 = _1461;
    }
    bool _1467;
    vec3 _1485;
    do
    {
        _1467 = mistAhead.w <= 0.0;
        if (_1467)
        {
            _1485 = viewPos;
            break;
        }
        vec3 _1472 = pass_TEXCOORD0.xyz - mistEye;
        _1485 = mistEye + (_1472 * min(1.0 / max(dot(_1472, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1556;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1556 = _1462;
            break;
        }
        vec3 _1493 = pass_TEXCOORD0.xyz - _1485;
        float _1498 = sqrt(dot(_1493, _1493) * dot(sunDirection.xz, sunDirection.xz));
        float _1507;
        if (_1498 > 9.9999997473787516355514526367188e-05)
        {
            _1507 = clamp(dot(_1493.xz, sunDirection.xz) / _1498, 0.0, 1.0);
        }
        else
        {
            _1507 = 0.0;
        }
        float _1533 = max((_1485.y - fogFloor) * fogThinning, -4.0);
        float _1536 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1537 = _1536 - _1533;
        float _1551;
        if (abs(_1537) > 0.001000000047497451305389404296875)
        {
            _1551 = (exp(-_1533) - exp(-_1536)) / _1537;
        }
        else
        {
            _1551 = exp(-_1533);
        }
        _1556 = mix(mix(fogColor, fogSunColor, vec3(_1507)) + (fogGlow * pow(clamp(dot(normalize(_1493), sunDirection), 0.0, 1.0), 12.0)), _1462, vec3(exp(((-fogThickness) * length(_1493)) * _1551)));
        break;
    } while(false);
    vec3 _1690;
    do
    {
        if (_1467)
        {
            _1690 = _1556;
            break;
        }
        vec3 _1563 = pass_TEXCOORD0.xyz - mistEye;
        float _1567 = dot(_1563, mistAhead.xyz);
        vec2 _1581 = vec2(0.5) + ((vec2(dot(_1563, mistAcross.xyz), dot(_1563, mistUpward.xyz)) * 0.5) / vec2(max(_1567, 9.9999997473787516355514526367188e-05)));
        float _1589 = sqrt(clamp(_1567 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1592 = floor(_1589 + (-0.5));
        float _1593 = (_1589 - 1.0) - _1592;
        float _1594 = _1592 - 1.0;
        vec4 _1619;
        do
        {
            if (_1594 < 0.0)
            {
                _1619 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1609 = mistTile.xy * 0.5;
            _1619 = textureLod(mistMap, (vec2(_1594 - mistTile.z * trunc(_1594 / mistTile.z), floor(_1594 / mistTile.z)) + clamp(_1581, _1609, vec2(1.0) - _1609)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1620 = 0.5 - _1593;
        float _1626 = min(_1592 + 1.0, mistUpward.w - 1.0);
        vec4 _1651;
        do
        {
            if (_1626 < 0.0)
            {
                _1651 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1641 = mistTile.xy * 0.5;
            _1651 = textureLod(mistMap, (vec2(_1626 - mistTile.z * trunc(_1626 / mistTile.z), floor(_1626 / mistTile.z)) + clamp(_1581, _1641, vec2(1.0) - _1641)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1652 = 0.5 + _1593;
        vec4 _1680;
        do
        {
            if (_1592 < 0.0)
            {
                _1680 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1670 = mistTile.xy * 0.5;
            _1680 = textureLod(mistMap, (vec2(_1592 - mistTile.z * trunc(_1592 / mistTile.z), floor(_1592 / mistTile.z)) + clamp(_1581, _1670, vec2(1.0) - _1670)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1685 = ((_1619 * ((0.5 * _1620) * _1620)) + (_1680 * (0.75 - (_1593 * _1593)))) + (_1651 * ((0.5 * _1652) * _1652));
        _1690 = (_1556 * _1685.w) + _1685.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1690, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _270);
}
