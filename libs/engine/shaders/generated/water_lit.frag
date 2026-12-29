// Made from water_lit.frag.hlsl by tools/build_shaders.py; edit that file instead. e7de9115a160f932
bool _274;
float _275;
vec2 _276;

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
uniform float lookPad1;
uniform vec3 lookTakes;
uniform float lookPad2;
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
uniform vec4 waterLightPlace;
uniform vec3 waterTakes;
uniform float waterPattern;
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

uniform sampler2D texture2;
uniform sampler2D texture1;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2D texture3;
uniform sampler2D reflectionMap;
uniform sampler2D texture0;
uniform sampler2DShadow lightShadowMap;
uniform sampler2D mistMap;

in vec4 pass_TEXCOORD0;
in vec3 pass_TEXCOORD1;
in vec4 pass_TEXCOORD2;
in vec4 pass_TEXCOORD3;
layout(location = 0) out vec4 finalColor;

void main()
{
    if ((pass_TEXCOORD0.w - 9.9999997473787516355514526367188e-05) < 0.0)
    {
        discard;
    }
    vec3 _326 = viewPos - pass_TEXCOORD0.xyz;
    float _327 = length(_326);
    vec3 _329 = _326 / vec3(_327);
    vec3 _330 = normalize(pass_TEXCOORD1);
    bool _339;
    if (dot(_330, _329) < 0.0)
    {
        _339 = viewPos.y < pass_TEXCOORD0.y;
    }
    else
    {
        _339 = false;
    }
    float _354 = (ripplesSteep * clamp((pass_TEXCOORD0.w - 0.004999999888241291046142578125) * 16.666667938232421875, 0.0, 1.0)) * (1.0 + clamp(length(((pass_TEXCOORD2.yz * 2.0) - vec2(1.0)) * 4.0) * 0.5, 0.0, 1.0));
    float _361 = abs((fract(waterTurn) * 2.0) - 1.0);
    vec2 _363 = pass_TEXCOORD0.xz - pass_TEXCOORD3.xy;
    float _364 = floor(waterTurn);
    vec2 _366 = _363 + (vec2(0.730000019073486328125, 1.309999942779541015625) * _364);
    vec2 _368 = pass_TEXCOORD0.xz - pass_TEXCOORD3.zw;
    float _370 = floor(waterTurn + 0.5);
    vec2 _373 = (_368 + (vec2(0.730000019073486328125, 1.309999942779541015625) * _370)) + vec2(1.10000002384185791015625, 0.4000000059604644775390625);
    float _374 = _366.x;
    float _376 = _366.y;
    vec4 _387 = texture(texture2, _366 * vec2(0.4000000059604644775390625));
    vec4 _393 = texture(texture2, (vec2((_374 * 0.790000021457672119140625) - (_376 * 0.612999975681304931640625), (_374 * 0.612999975681304931640625) + (_376 * 0.790000021457672119140625)) * vec2(0.108108110725879669189453125)) + vec2(0.37000000476837158203125));
    float _394 = _393.x;
    float _396 = _393.y;
    vec4 _416 = texture(texture2, ((vec2((_374 * 0.36000001430511474609375) + (_376 * 0.933000028133392333984375), (_376 * 0.36000001430511474609375) - (_374 * 0.933000028133392333984375)) * 3.099999904632568359375) * vec2(0.4000000059604644775390625)) + vec2(0.61000001430511474609375));
    float _417 = _416.x;
    float _419 = _416.y;
    float _443 = 1.0 - _361;
    vec2 _444 = dFdx(pass_TEXCOORD0.xz);
    vec2 _445 = dFdy(pass_TEXCOORD0.xz);
    float _446 = _444.x;
    float _447 = _445.y;
    float _449 = _444.y;
    float _450 = _445.x;
    float _452 = (_446 * _447) - (_449 * _450);
    vec2 _461 = vec2((abs(_452) > 9.9999999600419720025001879548654e-13) ? _452 : 9.9999999600419720025001879548654e-13);
    vec2 _462 = ((dFdx(_366) * _447) - (dFdy(_366) * _449)) / _461;
    vec2 _468 = ((dFdy(_366) * _446) - (dFdx(_366) * _450)) / _461;
    float _488 = _373.x;
    float _490 = _373.y;
    vec4 _501 = texture(texture2, _373 * vec2(0.4000000059604644775390625));
    vec4 _507 = texture(texture2, (vec2((_488 * 0.790000021457672119140625) - (_490 * 0.612999975681304931640625), (_488 * 0.612999975681304931640625) + (_490 * 0.790000021457672119140625)) * vec2(0.108108110725879669189453125)) + vec2(0.37000000476837158203125));
    float _508 = _507.x;
    float _510 = _507.y;
    vec4 _530 = texture(texture2, ((vec2((_488 * 0.36000001430511474609375) + (_490 * 0.933000028133392333984375), (_490 * 0.36000001430511474609375) - (_488 * 0.933000028133392333984375)) * 3.099999904632568359375) * vec2(0.4000000059604644775390625)) + vec2(0.61000001430511474609375));
    float _531 = _530.x;
    float _533 = _530.y;
    vec2 _557 = dFdx(pass_TEXCOORD0.xz);
    vec2 _558 = dFdy(pass_TEXCOORD0.xz);
    float _559 = _557.x;
    float _560 = _558.y;
    float _562 = _557.y;
    float _563 = _558.x;
    float _565 = (_559 * _560) - (_562 * _563);
    vec2 _574 = vec2((abs(_565) > 9.9999999600419720025001879548654e-13) ? _565 : 9.9999999600419720025001879548654e-13);
    vec2 _575 = ((dFdx(_373) * _560) - (dFdy(_373) * _562)) / _574;
    vec2 _581 = ((dFdy(_373) * _559) - (dFdx(_373) * _563)) / _574;
    vec4 _601 = (vec4((_387.xy + (vec2((_394 * 0.790000021457672119140625) + (_396 * 0.612999975681304931640625), (_396 * 0.790000021457672119140625) - (_394 * 0.612999975681304931640625)) * 0.800000011920928955078125)) + (vec2((_417 * 0.36000001430511474609375) - (_419 * 0.933000028133392333984375), (_419 * 0.36000001430511474609375) + (_417 * 0.933000028133392333984375)) * 0.60000002384185791015625), (_387.zw + (_393.zw * 0.63999998569488525390625)) + (_416.zw * 0.36000001430511474609375)) * (_443 * (0.20000000298023223876953125 + (0.800000011920928955078125 * smoothstep(0.25, 0.75, (2.0 * abs((_462.x * _468.y) - (_462.y * _468.x))) / max(dot(_462, _462) + dot(_468, _468), 9.9999999747524270787835121154785e-07)))))) + (vec4((_501.xy + (vec2((_508 * 0.790000021457672119140625) + (_510 * 0.612999975681304931640625), (_510 * 0.790000021457672119140625) - (_508 * 0.612999975681304931640625)) * 0.800000011920928955078125)) + (vec2((_531 * 0.36000001430511474609375) - (_533 * 0.933000028133392333984375), (_533 * 0.36000001430511474609375) + (_531 * 0.933000028133392333984375)) * 0.60000002384185791015625), (_501.zw + (_507.zw * 0.63999998569488525390625)) + (_530.zw * 0.36000001430511474609375)) * (_361 * (0.20000000298023223876953125 + (0.800000011920928955078125 * smoothstep(0.25, 0.75, (2.0 * abs((_575.x * _581.y) - (_575.y * _581.x))) / max(dot(_575, _575) + dot(_581, _581), 9.9999999747524270787835121154785e-07))))));
    vec2 _608 = _601.xy;
    vec2 _610 = ((-_330.xz) / vec2(max(_330.y, 0.100000001490116119384765625))) + (_608 * _354);
    vec2 _616 = max(_601.zw - (_608 * _608), vec2(0.0)) * (_354 * _354);
    vec3 _622 = normalize(vec3(-_610.x, 1.0, -_610.y));
    vec3 _627;
    if (_339)
    {
        _627 = -_622;
    }
    else
    {
        _627 = _622;
    }
    vec3 _633 = normalize(_627 + (_329 * max(0.02999999932944774627685546875 - dot(_627, _329), 0.0)));
    float _638 = sqrt((6.2499998421117197722196578979492e-06 + _616.x) + _616.y);
    float _639 = sqrt(_638);
    vec3 _640 = dFdx(_633);
    vec3 _641 = dFdy(_633);
    float _646 = _639 * _639;
    float _653 = clamp(sqrt(sqrt(clamp((_646 * _646) + min(0.25 * (dot(_640, _640) + dot(_641, _641)), 0.180000007152557373046875), 0.0, 1.0))), 0.0500000007450580596923828125, 0.3499999940395355224609375);
    float _655 = max(dot(_633, _329), 0.001000000047497451305389404296875);
    vec4 _659 = vec4(pass_TEXCOORD0.xyz, 1.0);
    vec4 _662 = toClip * _659;
    float _665 = _662.w;
    vec2 _667 = _662.xy / vec2(_665);
    bvec3 _668 = bvec3(_339);
    vec3 _669 = vec3(_668.x ? vec3(0.0, -1.0, 0.0).x : vec3(0.0, 1.0, 0.0).x, _668.y ? vec3(0.0, -1.0, 0.0).y : vec3(0.0, 1.0, 0.0).y, _668.z ? vec3(0.0, -1.0, 0.0).z : vec3(0.0, 1.0, 0.0).z);
    vec3 _670 = -_329;
    vec3 _672 = refract(_670, _633, _339 ? 1.3329999446868896484375 : 0.750187575817108154296875);
    bool _677;
    if (_339)
    {
        _677 = dot(_672, _672) < 0.5;
    }
    else
    {
        _677 = false;
    }
    bool _680 = distanceScale.x != 0.0;
    bool _684;
    if (_680)
    {
        _684 = !_339;
    }
    else
    {
        _684 = false;
    }
    float _716;
    if (_684)
    {
        float _704 = ((distanceScale.x / max(distanceScale.y - textureLod(texture1, (gl_FragCoord.xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07)) / _665) - 1.0;
        float _715;
        if (_704 > (-0.0500000007450580596923828125))
        {
            _715 = min(pass_TEXCOORD0.w, ((max(_704, 0.0) * _327) * _329.y) + 0.0199999995529651641845703125);
        }
        else
        {
            _715 = pass_TEXCOORD0.w;
        }
        _716 = _715;
    }
    else
    {
        _716 = pass_TEXCOORD0.w;
    }
    float _724;
    if (_339)
    {
        _724 = 0.0;
    }
    else
    {
        _724 = _716 / max(-_672.y, 0.20000000298023223876953125);
    }
    vec2 _773;
    if (_339)
    {
        vec4 _734 = toClip * vec4(pass_TEXCOORD0.xyz + (_672 * 3.0), 1.0);
        float _736 = max(_734.w, 0.00999999977648258209228515625);
        _773 = vec3(gl_FragCoord.xy + (((_734.xy / vec2(_736)) - _667) * sceneSpan.zw), _736).xy;
    }
    else
    {
        vec4 _757 = toClip * vec4(pass_TEXCOORD0.xyz + (_672 * min(_724, 30.0)), 1.0);
        float _759 = max(_757.w, 0.00999999977648258209228515625);
        _773 = vec3(gl_FragCoord.xy + (((_757.xy / vec2(_759)) - _667) * sceneSpan.zw), _759).xy;
    }
    bool _777;
    if (_680)
    {
        _777 = !_339;
    }
    else
    {
        _777 = false;
    }
    float _962;
    vec2 _963;
    if (_777)
    {
        float _782 = min((_724 * 1.60000002384185791015625) + 0.100000001490116119384765625, 30.0);
        vec2 _937;
        float _938;
        bool _939;
        do
        {
            float _787;
            float _792;
            vec2 _930;
            float _931;
            bool _932;
            vec2 _933;
            float _934;
            bool _935;
            float _786 = _665;
            int _789 = 1;
            float _791 = 0.0;
            for (;;)
            {
                if (_789 <= 8)
                {
                    float _797 = float(_789) * 0.125;
                    _792 = (_782 * _797) * sqrt(_797);
                    vec4 _806 = toClip * vec4(pass_TEXCOORD0.xyz + (_672 * _792), 1.0);
                    _787 = max(_806.w, 0.00999999977648258209228515625);
                    vec2 _820 = vec3(gl_FragCoord.xy + (((_806.xy / vec2(_787)) - _667) * sceneSpan.zw), _787).xy;
                    bool _831;
                    if (all(greaterThan(_820, sceneEnds.xy)))
                    {
                        _831 = all(lessThan(_820, sceneEnds.zw));
                    }
                    else
                    {
                        _831 = false;
                    }
                    if (!_831)
                    {
                        _930 = _276;
                        _931 = _275;
                        _932 = _274;
                        _933 = gl_FragCoord.xy;
                        _934 = _782;
                        _935 = false;
                        break;
                    }
                    float _850 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_820 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                    bool _855;
                    if (_850 < _787)
                    {
                        _855 = _850 > _665;
                    }
                    else
                    {
                        _855 = false;
                    }
                    bool _861;
                    if (_855)
                    {
                        _861 = _850 > (min(_787, _786) - 1000000.0);
                    }
                    else
                    {
                        _861 = false;
                    }
                    if (_861)
                    {
                        float _868;
                        _868 = _792;
                        float _866;
                        float _869;
                        float _865 = _791;
                        int _870 = 0;
                        for (; _870 < 4; _865 = _866, _868 = _869, _870++)
                        {
                            float _876 = 0.5 * (_865 + _868);
                            vec4 _883 = toClip * vec4(pass_TEXCOORD0.xyz + (_672 * _876), 1.0);
                            float _885 = max(_883.w, 0.00999999977648258209228515625);
                            float _905 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_883.xy / vec2(_885)) - _667) * sceneSpan.zw), _885).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                            bool _910;
                            if (_905 < _885)
                            {
                                _910 = _905 > _665;
                            }
                            else
                            {
                                _910 = false;
                            }
                            _869 = _910 ? _876 : _868;
                            _866 = _910 ? _865 : _876;
                        }
                        vec4 _917 = toClip * vec4(pass_TEXCOORD0.xyz + (_672 * _868), 1.0);
                        float _919 = max(_917.w, 0.00999999977648258209228515625);
                        vec2 _929 = vec3(gl_FragCoord.xy + (((_917.xy / vec2(_919)) - _667) * sceneSpan.zw), _919).xy;
                        _930 = _929;
                        _931 = _868;
                        _932 = true;
                        _933 = _929;
                        _934 = _868;
                        _935 = true;
                        break;
                    }
                    _786 = _787;
                    _789++;
                    _791 = _792;
                    continue;
                }
                else
                {
                    _930 = _276;
                    _931 = _275;
                    _932 = _274;
                    _933 = gl_FragCoord.xy;
                    _934 = _782;
                    _935 = false;
                    break;
                }
            }
            if (_935)
            {
                _937 = _930;
                _938 = _931;
                _939 = _932;
                break;
            }
            _937 = _933;
            _938 = _934;
            _939 = _935;
            break;
        } while(false);
        bvec2 _941 = bvec2(_939);
        vec2 _942 = vec2(_941.x ? _937.x : _773.x, _941.y ? _937.y : _773.y);
        bvec2 _960 = bvec2((distanceScale.x / max(distanceScale.y - textureLod(texture1, (_942 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07)) < _665);
        _962 = _939 ? _938 : _724;
        _963 = vec2(_960.x ? gl_FragCoord.xy.x : _942.x, _960.y ? gl_FragCoord.xy.y : _942.y);
    }
    else
    {
        _962 = _724;
        _963 = _773;
    }
    vec2 _964 = _963 - gl_FragCoord.xy;
    float _978;
    if (_964.x < 0.0)
    {
        _978 = gl_FragCoord.x - sceneEnds.x;
    }
    else
    {
        _978 = sceneEnds.z - gl_FragCoord.x;
    }
    float _992;
    if (_964.y < 0.0)
    {
        _992 = gl_FragCoord.y - sceneEnds.y;
    }
    else
    {
        _992 = sceneEnds.w - gl_FragCoord.y;
    }
    float _1015;
    if (_677)
    {
        _1015 = 1.0;
    }
    else
    {
        _1015 = 0.0199999995529651641845703125 + (0.980000019073486328125 * (pow(1.0 - _655, 5.0 * exp((-1.89999997615814208984375) * _638)) / (1.0 + ((13.5 * _638) * _639))));
    }
    vec3 _1018 = normalize(sunDirection);
    float _1778;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec4 _1028 = lightViewProj * _659;
        float _1687;
        do
        {
            vec3 _1036 = ((_1028.xyz / vec3(_1028.w)) * 0.5) + vec3(0.5);
            vec3 _1037 = dFdx(_1036);
            vec3 _1038 = dFdy(_1036);
            if (shadowsEnabled == 0)
            {
                _1687 = 0.0;
                break;
            }
            float _1044 = dot(_669, _1018);
            if (_1044 <= 0.0)
            {
                _1687 = 1.0;
                break;
            }
            float _1048 = _1036.z;
            if (_1048 > 1.0)
            {
                _1687 = 0.0;
                break;
            }
            float _1055 = 1.0 - (32.0 * shadowTexel);
            vec2 _1059 = _1036.xy - vec2(0.5);
            vec2 _1064 = abs((_1059 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1068 = max(_1064.x, _1064.y) * 2.0;
            bool _1075;
            if (_1068 >= _1055)
            {
                _1075 = shadowCount > 1;
            }
            else
            {
                _1075 = false;
            }
            float _1089;
            if (_1075)
            {
                vec2 _1084 = abs((_1059 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1089 = max(_1084.x, _1084.y) * 2.0;
            }
            else
            {
                _1089 = _1068;
            }
            bool _1097;
            if (_1089 >= _1055)
            {
                _1097 = shadowCount > 2;
            }
            else
            {
                _1097 = false;
            }
            float _1111;
            if (_1097)
            {
                vec2 _1106 = abs((_1059 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1111 = max(_1106.x, _1106.y) * 2.0;
            }
            else
            {
                _1111 = _1089;
            }
            bool _1119;
            if (_1111 >= _1055)
            {
                _1119 = shadowCount > 3;
            }
            else
            {
                _1119 = false;
            }
            float _1133;
            if (_1119)
            {
                vec2 _1128 = abs((_1059 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1133 = max(_1128.x, _1128.y) * 2.0;
            }
            else
            {
                _1133 = _1111;
            }
            int _1134 = _1119 ? 3 : (_1097 ? 2 : int(_1075));
            if (_1133 >= _1055)
            {
                _1687 = 0.0;
                break;
            }
            float _1143 = _1037.x;
            float _1144 = _1038.y;
            float _1146 = _1037.y;
            float _1147 = _1038.x;
            float _1150 = _1037.z;
            float _1152 = _1038.z;
            float _1168 = min(max(sqrt(1.0 - min(_1044 * _1044, 1.0)) / _1044, ((length(vec2((_1150 * _1144) - (_1146 * _1152), (_1143 * _1152) - (_1150 * _1147))) / max(abs((_1143 * _1144) - (_1146 * _1147)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1172 = bvec3(abs(_1018.y) > 0.9900000095367431640625);
            vec3 _1175 = normalize(cross(vec3(_1172.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1172.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1172.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _1018));
            vec2 _1183 = (vec2(dot(_669, _1175), dot(_669, cross(_1018, _1175))) * 1.5) * clamp(_1168 * 0.25, 0.0, 1.0);
            float _1540;
            if (softShadows != 0)
            {
                float _1411;
                do
                {
                    vec2 _1206 = vec2(float(_1134 - 2 * (_1134 / 2)), float(_1134 / 2));
                    float _1214 = _1048 - ((shadowTexelDepth / shadowAreas[_1134].x) * (1.0 + (2.5 * _1168)));
                    vec3 _1217 = vec3(vec3(((_1059 * shadowAreas[_1134].x) + vec2(0.5)) + shadowAreas[_1134].yz, _1048).xy + (_1183 * shadowTexel), _1214);
                    float _1220 = tan(sunSize);
                    float _1227 = max(min(9.5 / max(_1220 * shadowAreas[_1134].x, 9.9999999747524270787835121154785e-07), _1214 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _1230 = ((_1227 * _1220) * shadowAreas[_1134].x) * shadowTexel;
                    float _1234 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _1238 = (((_1168 * _1230) / shadowTexel) * shadowTexelDepth) / shadowAreas[_1134].x;
                    vec2 _1242 = _1206 + _1217.xy;
                    float _1250;
                    _1250 = 1.0 - textureLod(shadowMap, vec3(_1242 * shadowSpace, _1214), 0.0);
                    for (int _1253 = 0; _1253 < 8; )
                    {
                        float _1257 = float(_1253);
                        float _1260 = (_1257 * 2.3999631404876708984375) + (_1234 * 6.283185482025146484375);
                        vec2 _1267 = vec2(cos(_1260), sin(_1260)) * sqrt((_1257 + 0.5) * 0.125);
                        float _1271 = (-_1238) * length(_1267);
                        _1250 += (1.0 - textureLod(shadowMap, vec3((_1242 + vec3(_1267 * _1230, _1271).xy) * shadowSpace, _1214 + min(_1271, 0.0)), 0.0));
                        _1253++;
                        continue;
                    }
                    bool _1289;
                    if (_1250 >= 0.00999999977648258209228515625)
                    {
                        _1289 = _1250 > 8.9899997711181640625;
                    }
                    else
                    {
                        _1289 = true;
                    }
                    if (_1289)
                    {
                        _1411 = float(_1250 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _1294 = _1037.xy;
                    vec2 _1297 = _1038.xy;
                    vec2 _1300 = abs(_1294 * shadowAreas[_1134].x) + abs(_1297 * shadowAreas[_1134].x);
                    float _1307 = min(1.0, (10.0 * shadowTexel) / max(max(_1300.x, _1300.y), 1.0000000116860974230803549289703e-07));
                    float _1309;
                    _1309 = 0.0;
                    float _1310;
                    for (int _1312 = 0; _1312 < 8; _1309 = _1310, _1312++)
                    {
                        float _1318 = float(_1312);
                        float _1319 = _1318 * 2.3999631404876708984375;
                        float _1321 = _1319 + ((1.0 - _1234) * 6.283185482025146484375);
                        float _1327 = sqrt((_1318 + 0.5) * 0.125);
                        vec2 _1330 = ((vec2(cos(_1321), sin(_1321)) * _1327) * 0.5) * _1307;
                        float _1331 = _1330.x;
                        float _1334 = _1330.y;
                        vec2 _1337 = ((_1294 * _1331) * shadowAreas[_1134].x) + ((_1297 * _1334) * shadowAreas[_1134].x);
                        vec3 _1345 = _1217 + vec3(_1337, min((_1331 * _1150) + (_1334 * _1152), 0.0));
                        float _1347 = _1319 + (_1234 * 6.283185482025146484375);
                        vec2 _1354 = (((vec2(cos(_1347), sin(_1347)) * _1327) * _1220) * shadowAreas[_1134].x) * shadowTexel;
                        float _1359;
                        float _1361;
                        _1359 = 1.0;
                        _1361 = 1.0;
                        float _1356 = 0.0;
                        int _1363 = 0;
                        for (; _1363 < (4 + min(softShadows, 0)); )
                        {
                            float _1373 = ((float(_1363) + 0.5) + (0.5 * _1234)) * 0.25;
                            float _1376 = ((_1227 - 1.0) * _1373) * _1373;
                            float _1357 = 1.0 + _1376;
                            vec2 _1377 = _1354 * _1357;
                            float _1379 = ((-1.0) - _1376) * shadowTexelDepth;
                            float _1380 = _1377.x;
                            vec2 _1386 = _1206 + _1345.xy;
                            float _1390 = _1345.z;
                            float _1360 = textureLod(shadowMap, vec3((_1386 + vec3(_1380, _1377.y, _1379).xy) * shadowSpace, _1390 + min(_1379, 0.0)), 0.0);
                            float _1394 = -_1356;
                            float _1395 = _1394 * shadowTexelDepth;
                            _1356 = _1357;
                            _1359 = _1360;
                            _1361 *= (1.0 - clamp(_1360 - textureLod(shadowMap, vec3((_1386 + vec3(_1380, _1377.y, _1395).xy) * shadowSpace, _1390 + min(_1395, 0.0)), 0.0), 0.0, 1.0));
                            _1363++;
                            continue;
                        }
                        _1310 = _1309 + (_1361 * _1359);
                    }
                    _1411 = _1309 * 0.125;
                    break;
                } while(false);
                _1540 = _1411;
            }
            else
            {
                vec3 _1426 = vec3(_1037.xy * shadowAreas[_1134].x, _1150);
                vec3 _1431 = vec3(_1038.xy * shadowAreas[_1134].x, _1152);
                float _1441 = shadowTexel * 0.75;
                float _1445 = _1048 - ((shadowTexelDepth / shadowAreas[_1134].x) * (1.0 + (2.5 * _1168)));
                vec2 _1453 = abs(_1426.xy) + abs(_1431.xy);
                float _1457 = max(max(_1453.x, _1453.y), 1.0000000116860974230803549289703e-07);
                float _1460 = min(1.0, (10.0 * shadowTexel) / _1457);
                float _1461 = 0.560000002384185791015625 * _1460;
                vec3 _1462 = _1426 * _1461;
                float _1463 = 0.189999997615814208984375 * _1460;
                vec3 _1464 = _1426 * _1463;
                vec3 _1465 = _1431 * _1461;
                vec3 _1466 = _1431 * _1463;
                float _1468 = shadowTexel * (-0.75);
                vec3 _1470 = (_1464 + _1465) + vec3(_1468, _1468, 0.0);
                vec2 _1474 = vec2(float(_1134 - 2 * (_1134 / 2)), float(_1134 / 2)) + vec3(vec3(((_1059 * shadowAreas[_1134].x) + vec2(0.5)) + shadowAreas[_1134].yz, _1048).xy + (_1183 * shadowTexel), _1445).xy;
                vec3 _1487 = (_1462 - _1466) + vec3(_1441, _1468, 0.0);
                vec3 _1501 = (_1466 - _1462) + vec3(_1468, _1441, 0.0);
                vec3 _1515 = (vec3(_1441, _1441, 0.0) - _1464) - _1465;
                float _1528 = 2.5 * shadowTexel;
                _1540 = clamp(((((((textureLod(shadowMap, vec3((_1474 + _1470.xy) * shadowSpace, _1445 + min(_1470.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1474 + _1487.xy) * shadowSpace, _1445 + min(_1487.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1474 + _1501.xy) * shadowSpace, _1445 + min(_1501.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1474 + _1515.xy) * shadowSpace, _1445 + min(_1515.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1528 / clamp(1.5 * _1457, shadowTexel * 0.3125, _1528), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _1544 = clamp(((_1133 - _1055) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _1685;
            if (_1544 > 0.0)
            {
                int _1548 = _1134 + 1;
                float _1683;
                if (_1548 < shadowCount)
                {
                    vec3 _1569 = vec3(_1037.xy * shadowAreas[_1548].x, _1150);
                    vec3 _1574 = vec3(_1038.xy * shadowAreas[_1548].x, _1152);
                    float _1584 = shadowTexel * 0.75;
                    float _1588 = _1048 - ((shadowTexelDepth / shadowAreas[_1548].x) * (1.0 + (2.5 * _1168)));
                    vec2 _1596 = abs(_1569.xy) + abs(_1574.xy);
                    float _1600 = max(max(_1596.x, _1596.y), 1.0000000116860974230803549289703e-07);
                    float _1603 = min(1.0, (10.0 * shadowTexel) / _1600);
                    float _1604 = 0.560000002384185791015625 * _1603;
                    vec3 _1605 = _1569 * _1604;
                    float _1606 = 0.189999997615814208984375 * _1603;
                    vec3 _1607 = _1569 * _1606;
                    vec3 _1608 = _1574 * _1604;
                    vec3 _1609 = _1574 * _1606;
                    float _1611 = shadowTexel * (-0.75);
                    vec3 _1613 = (_1607 + _1608) + vec3(_1611, _1611, 0.0);
                    vec2 _1617 = vec2(float(_1548 - 2 * (_1548 / 2)), float(_1548 / 2)) + vec3(vec3(((_1059 * shadowAreas[_1548].x) + vec2(0.5)) + shadowAreas[_1548].yz, _1048).xy + (_1183 * shadowTexel), _1588).xy;
                    vec3 _1630 = (_1605 - _1609) + vec3(_1584, _1611, 0.0);
                    vec3 _1644 = (_1609 - _1605) + vec3(_1611, _1584, 0.0);
                    vec3 _1658 = (vec3(_1584, _1584, 0.0) - _1607) - _1608;
                    float _1671 = 2.5 * shadowTexel;
                    _1683 = clamp(((((((textureLod(shadowMap, vec3((_1617 + _1613.xy) * shadowSpace, _1588 + min(_1613.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1617 + _1630.xy) * shadowSpace, _1588 + min(_1630.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1617 + _1644.xy) * shadowSpace, _1588 + min(_1644.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1617 + _1658.xy) * shadowSpace, _1588 + min(_1658.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1671 / clamp(1.5 * _1600, shadowTexel * 0.3125, _1671), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _1683 = 1.0;
                }
                _1685 = mix(_1540, _1683, _1544);
            }
            else
            {
                _1685 = _1540;
            }
            _1687 = 1.0 - _1685;
            break;
        } while(false);
        float _1688 = 1.0 - _1687;
        bool _1695;
        if (softShadows != 0)
        {
            _1695 = _665 > 0.0;
        }
        else
        {
            _1695 = false;
        }
        float _1733;
        if (_1695)
        {
            float _1709 = (0.02999999932944774627685546875 * _665) + 0.0199999995529651641845703125;
            bool _1712 = abs(dFdx(_665)) < _1709;
            float _1717 = float(abs(dFdy(_665)) < _1709);
            float _1728 = 2.0;
            float _1729 = 1.0;
            _1733 = ((_1688 + (float(_1712) * (_1688 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_1688))))) + (_1717 * (_1688 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_1688))))) / ((_1712 ? 2.0 : 1.0) + _1717);
        }
        else
        {
            _1733 = _1688;
        }
        float _1776;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1776 = 1.0;
                break;
            }
            vec2 _1753 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1755 = abs(_1753 - vec2(0.5));
            _1776 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1753, 0.0).x, clamp((0.5 - max(_1755.x, _1755.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1778 = _1733 * _1776;
    }
    else
    {
        _1778 = 0.0;
    }
    float _1781 = 1.0 - pass_TEXCOORD2.x;
    float _1787;
    if (_1781 > 0.01200000010430812835693359375)
    {
        _1787 = _1781 * 1.14999997615814208984375;
    }
    else
    {
        _1787 = 0.0;
    }
    float _2008;
    vec3 _2009;
    if (_1787 > 0.0)
    {
        vec2 _1795 = (_363 + (vec2(0.37000000476837158203125, 0.709999978542327880859375) * _364)) * vec2(0.58823525905609130859375);
        vec2 _1799 = ((_368 + (vec2(0.589999973773956298828125, 0.23000000417232513427734375) * _370)) + vec2(0.800000011920928955078125)) * vec2(0.58823525905609130859375);
        vec4 _1801 = texture(texture3, _1795);
        vec4 _1803 = texture(texture3, _1799);
        float _1813 = 0.4199999868869781494140625 + ((mix(_1801.x, _1803.x, _361) - 0.4199999868869781494140625) * inversesqrt((_361 * _361) + (_443 * _443)));
        bool _1814 = _361 > 0.5;
        float _1901;
        if (_1814)
        {
            vec2 _1821 = dFdx(pass_TEXCOORD0.xz);
            vec2 _1822 = dFdy(pass_TEXCOORD0.xz);
            float _1823 = _1821.x;
            float _1824 = _1822.y;
            float _1826 = _1821.y;
            float _1827 = _1822.x;
            float _1829 = (_1823 * _1824) - (_1826 * _1827);
            vec2 _1838 = vec2((abs(_1829) > 9.9999999600419720025001879548654e-13) ? _1829 : 9.9999999600419720025001879548654e-13);
            vec2 _1839 = ((dFdx(_1799) * _1824) - (dFdy(_1799) * _1826)) / _1838;
            vec2 _1845 = ((dFdy(_1799) * _1823) - (dFdx(_1799) * _1827)) / _1838;
            _1901 = smoothstep(0.25, 0.75, (2.0 * abs((_1839.x * _1845.y) - (_1839.y * _1845.x))) / max(dot(_1839, _1839) + dot(_1845, _1845), 9.9999999747524270787835121154785e-07));
        }
        else
        {
            vec2 _1861 = dFdx(pass_TEXCOORD0.xz);
            vec2 _1862 = dFdy(pass_TEXCOORD0.xz);
            float _1863 = _1861.x;
            float _1864 = _1862.y;
            float _1866 = _1861.y;
            float _1867 = _1862.x;
            float _1869 = (_1863 * _1864) - (_1866 * _1867);
            vec2 _1878 = vec2((abs(_1869) > 9.9999999600419720025001879548654e-13) ? _1869 : 9.9999999600419720025001879548654e-13);
            vec2 _1879 = ((dFdx(_1795) * _1864) - (dFdy(_1795) * _1866)) / _1878;
            vec2 _1885 = ((dFdy(_1795) * _1863) - (dFdx(_1795) * _1867)) / _1878;
            _1901 = smoothstep(0.25, 0.75, (2.0 * abs((_1879.x * _1885.y) - (_1879.y * _1885.x))) / max(dot(_1879, _1879) + dot(_1885, _1885), 9.9999999747524270787835121154785e-07));
        }
        vec4 _1903 = mix(vec4(0.0, 0.60000002384185791015625, 0.5, 0.5), mix(_1801, _1803, vec4(float(_1814))), vec4(_1901));
        float _1924 = (_1787 * mix(1.0, 0.449999988079071044921875 + (1.2999999523162841796875 * texture(texture3, vec2((pass_TEXCOORD0.x * 0.800000011920928955078125) - (pass_TEXCOORD0.z * 0.60000002384185791015625), (pass_TEXCOORD0.x * 0.60000002384185791015625) + (pass_TEXCOORD0.z * 0.800000011920928955078125)) * 0.1369999945163726806640625).x), clamp(1.60000002384185791015625 - _1787, 0.0, 1.0))) + (0.0599999986588954925537109375 * clamp(_1787 * 2.0, 0.0, 1.0));
        float _1929 = max(length(dFdx(pass_TEXCOORD0.xz)), length(dFdy(pass_TEXCOORD0.xz)));
        float _1946 = _1903.y;
        float _1948 = clamp((_1924 - _1813) + 0.20000000298023223876953125, 0.0, 1.0) * mix(0.699999988079071044921875, 1.0, _1946);
        vec2 _1954 = ((_1903.zw * 2.0) - vec2(1.0)) * (1.0 - (_1948 * 0.4000000059604644775390625));
        vec3 _1971 = normalize(normalize(_330 + (vec3(_1954.x, 0.0, _1954.y) * 0.60000002384185791015625)) * (_339 ? (-1.0) : 1.0));
        vec3 _1976 = _1971 * _1971;
        _2008 = (smoothstep(_1813, _1813 + ((mix(0.2199999988079071044921875, 0.119999997317790985107421875, clamp(_1787, 0.0, 1.0)) + (0.4000000059604644775390625 * clamp(_1929 * 12.0, 0.0, 1.0))) * 2.0), _1924) * clamp((_1787 * 6.0) - 0.20000000298023223876953125, 0.0, 1.0)) * mix((_1946 > 0.1500000059604644775390625) ? 1.0 : 0.3499999940395355224609375, 1.0, clamp((_1948 * 2.0) + (_1929 * 300.0), 0.0, 1.0));
        _2009 = (((((ambientCube[int(_1971.x < 0.0)] * _1976.x) + (ambientCube[(_1971.y < 0.0) ? 3 : 2] * _1976.y)) + (ambientCube[(_1971.z < 0.0) ? 5 : 4] * _1976.z)).xyz * mix(0.550000011920928955078125, 1.0, _1948)) + (sunColor * (_1778 * clamp((dot(_1971, _1018) + 0.1500000059604644775390625) * 0.8695652484893798828125, 0.0, 1.0)))) * mix(0.4199999868869781494140625, 0.7200000286102294921875, _1948);
    }
    else
    {
        _2008 = 0.0;
        _2009 = vec3(0.0);
    }
    vec3 _2027;
    if (_677)
    {
        _2027 = vec3(0.0);
    }
    else
    {
        _2027 = exp((-(lookTakes + vec3(_1787 * 2.5))) * _962);
    }
    vec3 _2039 = mix(waterColor, vec3(0.36000001430511474609375, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(clamp(_1787, 0.0, 1.0) * 0.449999988079071044921875)) * (((ambientCube[2] * 1.0).xyz * 0.89999997615814208984375) + (sunColor * ((_1778 * clamp(_1018.y, 0.0, 1.0)) * 0.5)));
    float _2042 = 1.0 - _1015;
    vec3 _2627;
    if (_339)
    {
        _2627 = _2039 * _1015;
    }
    else
    {
        vec3 _2048 = reflect(_670, _633);
        _2048.y = (abs(_2048.y) + 0.004999999888241291046142578125) + ((2.5 * _653) * _653);
        vec3 _2056 = normalize(_2048);
        float _2060 = clamp((_653 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
        float _2062 = min(floor(_2060), 4.0);
        vec4 _2064;
        _2064 = vec4(0.0);
        vec4 _2065;
        int _2067 = 0;
        for (;;)
        {
            bool _2077;
            if (_2067 < 4)
            {
                _2077 = _2067 < roomCount;
            }
            else
            {
                _2077 = false;
            }
            if (_2077)
            {
                vec3 _2086 = roomHigh[_2067].xyz - pass_TEXCOORD0.xyz;
                vec3 _2087 = min(pass_TEXCOORD0.xyz - roomLow[_2067].xyz, _2086);
                float _2093 = min(_2087.x, min(_2087.y, _2087.z)) + 0.0500000007450580596923828125;
                float _2098 = clamp(_2093 * 2.857142925262451171875, 0.0, 1.0) + ((_2093 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
                if (_2098 <= 0.0)
                {
                    _2065 = _2064;
                    int _2068 = _2067 + 1;
                    _2064 = _2065;
                    _2067 = _2068;
                    continue;
                }
                float _2102 = _2056.x;
                float _2109;
                if (_2102 < 0.0)
                {
                    _2109 = min(_2102, -9.9999997473787516355514526367188e-06);
                }
                else
                {
                    _2109 = max(_2102, 9.9999997473787516355514526367188e-06);
                }
                float _2110 = _2056.y;
                float _2117;
                if (_2110 < 0.0)
                {
                    _2117 = min(_2110, -9.9999997473787516355514526367188e-06);
                }
                else
                {
                    _2117 = max(_2110, 9.9999997473787516355514526367188e-06);
                }
                float _2118 = _2056.z;
                float _2125;
                if (_2118 < 0.0)
                {
                    _2125 = min(_2118, -9.9999997473787516355514526367188e-06);
                }
                else
                {
                    _2125 = max(_2118, 9.9999997473787516355514526367188e-06);
                }
                vec3 _2126 = vec3(_2109, _2117, _2125);
                vec3 _2130 = max((roomLow[_2067].xyz - pass_TEXCOORD0.xyz) / _2126, _2086 / _2126);
                vec3 _2143 = normalize((pass_TEXCOORD0.xyz + (_2126 * max(min(_2130.x, min(_2130.y, _2130.z)), 0.0))) - roomPlace[_2067].xyz);
                float _2145 = exp2(-_2062);
                vec2 _2148 = vec2(2.0, reflectionRows);
                float _2151 = reflectionSize * _2145;
                vec3 _2161 = _2143 / vec3((abs(_2143.x) + abs(_2143.y)) + abs(_2143.z));
                vec2 _2168 = vec2((_2161.x < 0.0) ? (-1.0) : 1.0, (_2161.z < 0.0) ? (-1.0) : 1.0);
                bool _2170 = _2161.y >= 0.0;
                vec2 _2179;
                if (_2170)
                {
                    _2179 = _2161.xz;
                }
                else
                {
                    _2179 = (vec2(1.0) - abs(_2161.zx)) * _2168;
                }
                float _2189 = float(_2067);
                float _2200 = exp2((-1.0) - _2062);
                float _2201 = reflectionSize * _2200;
                vec2 _2210;
                if (_2170)
                {
                    _2210 = _2161.xz;
                }
                else
                {
                    _2210 = (vec2(1.0) - abs(_2161.zx)) * _2168;
                }
                _2065 = _2064 + (vec4(mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _2145), _2189) + ((((((_2179 * 0.5) + vec2(0.5)) * (_2151 - 2.0)) + vec2(1.0)) / vec2(_2151)) * _2145)) / _2148, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _2200), _2189) + ((((((_2210 * 0.5) + vec2(0.5)) * (_2201 - 2.0)) + vec2(1.0)) / vec2(_2201)) * _2200)) / _2148, 0.0).xyz, vec3(_2060 - _2062)), 1.0) * _2098);
                int _2068 = _2067 + 1;
                _2064 = _2065;
                _2067 = _2068;
                continue;
            }
            else
            {
                break;
            }
        }
        vec4 _2252;
        if (_2064.w > 0.0)
        {
            _2252 = vec4(_2064.xyz / vec3(_2064.w), clamp(_2064.w * 4.0, 0.0, 1.0));
        }
        else
        {
            _2252 = vec4(0.0);
        }
        float _2253 = _653 * _653;
        vec3 _2256 = normalize(_2056 + vec3(0.0, _2253, 0.0));
        bool _2266;
        if (skyRow >= 0)
        {
            _2266 = bakedRange <= 0.0;
        }
        else
        {
            _2266 = false;
        }
        vec3 _2414;
        if (_2266)
        {
            float _2273 = clamp(((_653 * 0.5) - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
            float _2275 = min(floor(_2273), 4.0);
            float _2277 = exp2(-_2275);
            vec2 _2280 = vec2(2.0, reflectionRows);
            float _2283 = reflectionSize * _2277;
            vec3 _2293 = _2256 / vec3((abs(_2256.x) + abs(_2256.y)) + abs(_2256.z));
            vec2 _2300 = vec2((_2293.x < 0.0) ? (-1.0) : 1.0, (_2293.z < 0.0) ? (-1.0) : 1.0);
            bool _2302 = _2293.y >= 0.0;
            vec2 _2311;
            if (_2302)
            {
                _2311 = _2293.xz;
            }
            else
            {
                _2311 = (vec2(1.0) - abs(_2293.zx)) * _2300;
            }
            float _2321 = float(skyRow);
            float _2332 = exp2((-1.0) - _2275);
            float _2333 = reflectionSize * _2332;
            vec2 _2342;
            if (_2302)
            {
                _2342 = _2293.xz;
            }
            else
            {
                _2342 = (vec2(1.0) - abs(_2293.zx)) * _2300;
            }
            _2414 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _2277), _2321) + ((((((_2311 * 0.5) + vec2(0.5)) * (_2283 - 2.0)) + vec2(1.0)) / vec2(_2283)) * _2277)) / _2280, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _2332), _2321) + ((((((_2342 * 0.5) + vec2(0.5)) * (_2333 - 2.0)) + vec2(1.0)) / vec2(_2333)) * _2332)) / _2280, 0.0).xyz, vec3(_2273 - _2275));
        }
        else
        {
            vec3 _2413;
            do
            {
                if (bakedRange > 0.0)
                {
                    vec3 _2371 = _2256 * _2256;
                    _2413 = (((ambientCube[int(_2256.x < 0.0)] * _2371.x) + (ambientCube[(_2256.y < 0.0) ? 3 : 2] * _2371.y)) + (ambientCube[(_2256.z < 0.0) ? 5 : 4] * _2371.z)).xyz;
                    break;
                }
                float _2400 = _2256.y;
                float _2405 = 0.25 * _2253;
                _2413 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_2400, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _2405, 0.0199999995529651641845703125 + _2405, _2400)));
                break;
            } while(false);
            _2414 = _2413;
        }
        vec3 _2418 = mix(_2414, _2252.xyz, vec3(_2252.w));
        vec3 _2625;
        if (_680)
        {
            vec3 _2421 = vec3(0.0, -0.00999999977648258209228515625, 0.0);
            vec3 _2422 = vec3(0.0, 0.00999999977648258209228515625, 0.0);
            vec3 _2424 = pass_TEXCOORD0.xyz + vec3(_668.x ? vec3(0.0, -0.00999999977648258209228515625, 0.0).x : vec3(0.0, 0.00999999977648258209228515625, 0.0).x, _668.y ? vec3(0.0, -0.00999999977648258209228515625, 0.0).y : vec3(0.0, 0.00999999977648258209228515625, 0.0).y, _668.z ? vec3(0.0, -0.00999999977648258209228515625, 0.0).z : vec3(0.0, 0.00999999977648258209228515625, 0.0).z);
            float _2426 = (0.60000002384185791015625 * _665) + 4.0;
            float _2428 = 0.1500000059604644775390625 + (0.0199999995529651641845703125 * _665);
            vec2 _2581;
            bool _2582;
            do
            {
                float _2433;
                float _2438;
                vec2 _2576;
                bool _2577;
                vec2 _2578;
                bool _2579;
                float _2432 = _665;
                int _2435 = 1;
                float _2437 = 0.0;
                for (;;)
                {
                    if (_2435 <= 14)
                    {
                        float _2443 = float(_2435) * 0.071428574621677398681640625;
                        _2438 = (_2426 * _2443) * sqrt(_2443);
                        vec4 _2452 = toClip * vec4(_2424 + (_2056 * _2438), 1.0);
                        _2433 = max(_2452.w, 0.00999999977648258209228515625);
                        vec2 _2466 = vec3(gl_FragCoord.xy + (((_2452.xy / vec2(_2433)) - _667) * sceneSpan.zw), _2433).xy;
                        bool _2477;
                        if (all(greaterThan(_2466, sceneEnds.xy)))
                        {
                            _2477 = all(lessThan(_2466, sceneEnds.zw));
                        }
                        else
                        {
                            _2477 = false;
                        }
                        if (!_2477)
                        {
                            _2576 = _276;
                            _2577 = _274;
                            _2578 = gl_FragCoord.xy;
                            _2579 = false;
                            break;
                        }
                        float _2496 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_2466 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                        bool _2501;
                        if (_2496 < _2433)
                        {
                            _2501 = _2496 > 0.0;
                        }
                        else
                        {
                            _2501 = false;
                        }
                        bool _2507;
                        if (_2501)
                        {
                            _2507 = _2496 > (min(_2433, _2432) - _2428);
                        }
                        else
                        {
                            _2507 = false;
                        }
                        if (_2507)
                        {
                            float _2514;
                            _2514 = _2438;
                            float _2512;
                            float _2515;
                            float _2511 = _2437;
                            int _2516 = 0;
                            for (; _2516 < 4; _2511 = _2512, _2514 = _2515, _2516++)
                            {
                                float _2522 = 0.5 * (_2511 + _2514);
                                vec4 _2529 = toClip * vec4(_2424 + (_2056 * _2522), 1.0);
                                float _2531 = max(_2529.w, 0.00999999977648258209228515625);
                                float _2551 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_2529.xy / vec2(_2531)) - _667) * sceneSpan.zw), _2531).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                                bool _2556;
                                if (_2551 < _2531)
                                {
                                    _2556 = _2551 > 0.0;
                                }
                                else
                                {
                                    _2556 = false;
                                }
                                _2515 = _2556 ? _2522 : _2514;
                                _2512 = _2556 ? _2511 : _2522;
                            }
                            vec4 _2563 = toClip * vec4(_2424 + (_2056 * _2514), 1.0);
                            float _2565 = max(_2563.w, 0.00999999977648258209228515625);
                            vec2 _2575 = vec3(gl_FragCoord.xy + (((_2563.xy / vec2(_2565)) - _667) * sceneSpan.zw), _2565).xy;
                            _2576 = _2575;
                            _2577 = true;
                            _2578 = _2575;
                            _2579 = true;
                            break;
                        }
                        _2432 = _2433;
                        _2435++;
                        _2437 = _2438;
                        continue;
                    }
                    else
                    {
                        _2576 = _276;
                        _2577 = _274;
                        _2578 = gl_FragCoord.xy;
                        _2579 = false;
                        break;
                    }
                }
                if (_2579)
                {
                    _2581 = _2576;
                    _2582 = _2577;
                    break;
                }
                _2581 = _2578;
                _2582 = _2579;
                break;
            } while(false);
            vec3 _2624;
            if (_2582)
            {
                vec2 _2596 = min(_2581 - sceneEnds.xy, sceneEnds.zw - _2581) / abs(sceneSpan.zw);
                vec3 _2604 = textureLod(texture0, clamp(_2581, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
                _2624 = mix(_2418, mix(_2604 * vec3(0.077399380505084991455078125), pow(max((_2604 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _2604)) / vec3(max(exposure, 9.9999997473787516355514526367188e-05)), vec3(clamp(min(_2596.x, _2596.y) * 8.0, 0.0, 1.0)));
            }
            else
            {
                _2624 = _2418;
            }
            _2625 = _2624;
        }
        else
        {
            _2625 = _2418;
        }
        _2627 = _2625 * _1015;
    }
    float _2630 = clamp(dot(_633, _1018), 0.0, 1.0);
    vec3 _2632 = normalize(_1018 + _329);
    float _2634 = clamp(dot(_633, _2632), 0.0, 1.0);
    float _2637 = _653 * _653;
    float _2638 = _2637 * _2637;
    float _2642 = (((_2634 * _2638) - _2634) * _2634) + 1.0;
    float _2644 = _2637 / clamp(_2637, 0.0, 1.0);
    float _2650 = 1.0 - _2638;
    float _2653 = sqrt(((_655 * _655) * _2650) + _2638);
    vec3 _2674;
    _2674 = vec3(0.0);
    vec3 _2675;
    int _2677 = 0;
    for (;;)
    {
        bool _2687;
        if (_2677 < 32)
        {
            _2687 = _2677 < lightCount;
        }
        else
        {
            _2687 = false;
        }
        if (_2687)
        {
            int _2699 = int(lightColor[_2677].w);
            int _2700 = _2699 & 3;
            int _2703 = ((_2699 >> 2) & 15) - 1;
            vec3 _3018;
            do
            {
                if (_2700 == 2)
                {
                    vec3 _2826;
                    do
                    {
                        vec3 _2718 = lightPlace[_2677].xyz - pass_TEXCOORD0.xyz;
                        float _2719 = dot(_2718, lightAim[_2677].xyz);
                        float _2721 = dot(_2718, _2718);
                        bool _2727;
                        if ((-_2719) > 0.0)
                        {
                            _2727 = _2721 > (lightPlace[_2677].w * lightPlace[_2677].w);
                        }
                        else
                        {
                            _2727 = true;
                        }
                        if (_2727)
                        {
                            _2826 = vec3(0.0);
                            break;
                        }
                        vec3 _2734 = normalize(cross(lightAim[_2677].xyz, lightSide[_2677].xyz)) * lightSide[_2677].w;
                        float _2736 = _2721 / (lightPlace[_2677].w * lightPlace[_2677].w);
                        float _2739 = clamp(1.0 - (_2736 * _2736), 0.0, 1.0);
                        vec3 _2743 = reflect(_670, _633);
                        float _2744 = dot(_2743, lightAim[_2677].xyz);
                        float _2751;
                        if (_2744 < (-0.001000000047497451305389404296875))
                        {
                            _2751 = _2719 / _2744;
                        }
                        else
                        {
                            _2751 = sqrt(_2721);
                        }
                        vec3 _2754 = (pass_TEXCOORD0.xyz + (_2743 * _2751)) - lightPlace[_2677].xyz;
                        vec3 _2769 = ((lightPlace[_2677].xyz + (lightSide[_2677].xyz * clamp(dot(_2754, lightSide[_2677].xyz) / max(dot(lightSide[_2677].xyz, lightSide[_2677].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_2734 * clamp(dot(_2754, _2734) / max(dot(_2734, _2734), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0.xyz;
                        float _2771 = max(length(_2769), 0.001000000047497451305389404296875);
                        vec3 _2773 = vec3(_2771);
                        vec3 _2781 = _2769 / _2773;
                        float _2788 = clamp(dot(_633, _2781), 0.0, 1.0);
                        vec3 _2790 = normalize(_2781 + _329);
                        float _2792 = clamp(dot(_633, _2790), 0.0, 1.0);
                        float _2798 = (((_2792 * _2638) - _2792) * _2792) + 1.0;
                        float _2801 = _2637 / clamp(_2637 + clamp((sqrt((4.0 * length(lightSide[_2677].xyz)) * lightSide[_2677].w) * 0.25) / _2771, 0.0, 1.0), 0.0, 1.0);
                        _2826 = (((((lightColor[_2677].xyz * clamp(dot((-_2769) / _2773, lightAim[_2677].xyz), 0.0, 1.0)) / vec3(max(_2771 * _2771, 0.00999999977648258209228515625))) * _2788) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_329, _2790), 0.0, 1.0), 5.0))) * min((((_2638 / (_2798 * _2798)) * _2801) * _2801) * (0.5 / max((_2788 * _2653) + (_655 * sqrt(((_2788 * _2788) * _2650) + _2638)), 9.9999997473787516355514526367188e-05)), 64.0))) * _2739) * _2739;
                        break;
                    } while(false);
                    _3018 = _2826;
                    break;
                }
                vec3 _2827 = lightPlace[_2677].xyz - pass_TEXCOORD0.xyz;
                float _2828 = dot(_2827, _2827);
                bool _2829 = _2700 == 3;
                float _2836;
                if (_2829)
                {
                    _2836 = max(length(lightSide[_2677].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _2836 = 0.0;
                }
                float _2837 = lightPlace[_2677].w + _2836;
                if (_2828 > (_2837 * _2837))
                {
                    _3018 = vec3(0.0);
                    break;
                }
                vec3 _2842 = reflect(_670, _633);
                vec3 _2889;
                float _2890;
                vec3 _2891;
                if (_2829)
                {
                    vec3 _2847 = lightSide[_2677].xyz / vec3(_2836);
                    float _2848 = dot(_2827, _2847);
                    float _2855 = max(sqrt(max(_2828 - (_2848 * _2848), 0.0)), max(lightAim[_2677].w, 0.0500000007450580596923828125));
                    vec3 _2859 = lightPlace[_2677].xyz + (_2847 * clamp(-_2848, -_2836, _2836));
                    vec3 _2860 = _2859 - pass_TEXCOORD0.xyz;
                    float _2876 = dot(lightSide[_2677].xyz, _2842);
                    _2889 = lightPlace[_2677].xyz + (lightSide[_2677].xyz * clamp(((dot(_2842, _2827) * _2876) - dot(_2827, lightSide[_2677].xyz)) / max(dot(lightSide[_2677].xyz, lightSide[_2677].xyz) - (_2876 * _2876), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _2890 = ((atan((_2836 + _2848) / _2855) + atan((_2836 - _2848) / _2855)) / ((2.0 * _2836) * _2855)) * max(dot(_2860, _2860), max(lightAim[_2677].w * lightAim[_2677].w, 0.00999999977648258209228515625));
                    _2891 = _2859;
                }
                else
                {
                    _2889 = lightPlace[_2677].xyz;
                    _2890 = 1.0;
                    _2891 = lightPlace[_2677].xyz;
                }
                vec3 _2892 = _2891 - pass_TEXCOORD0.xyz;
                float _2893 = dot(_2892, _2892);
                float _2895 = _2893 / (lightPlace[_2677].w * lightPlace[_2677].w);
                float _2898 = clamp(1.0 - (_2895 * _2895), 0.0, 1.0);
                vec3 _2905 = (lightColor[_2677].xyz * ((_2898 * _2898) / max(_2893, max(lightAim[_2677].w * lightAim[_2677].w, 0.00999999977648258209228515625)))) * _2890;
                vec3 _2908 = _2892 * inversesqrt(max(_2893, 9.9999999747524270787835121154785e-07));
                vec3 _2921;
                if (_2700 == 1)
                {
                    float _2918 = clamp((dot(-_2908, lightAim[_2677].xyz) - lightSide[_2677].x) * lightSide[_2677].y, 0.0, 1.0);
                    _2921 = _2905 * (_2918 * _2918);
                }
                else
                {
                    _2921 = _2905;
                }
                bool _2926;
                if (lightAim[_2677].w <= 0.0)
                {
                    _2926 = _2700 != 3;
                }
                else
                {
                    _2926 = false;
                }
                if (_2926)
                {
                    float _2930 = clamp(dot(_633, _2908), 0.0, 1.0);
                    vec3 _2932 = normalize(_2908 + _329);
                    float _2934 = clamp(dot(_633, _2932), 0.0, 1.0);
                    float _2940 = (((_2934 * _2638) - _2934) * _2934) + 1.0;
                    _3018 = (_2921 * _2930) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_329, _2932), 0.0, 1.0), 5.0))) * min((((_2638 / (_2940 * _2940)) * _2644) * _2644) * (0.5 / max((_2930 * _2653) + (_655 * sqrt(((_2930 * _2930) * _2650) + _2638)), 9.9999997473787516355514526367188e-05)), 64.0));
                    break;
                }
                vec3 _2963 = _2889 - pass_TEXCOORD0.xyz;
                vec3 _2966 = (_2842 * dot(_2963, _2842)) - _2963;
                vec3 _2973 = _2963 + (_2966 * clamp(lightAim[_2677].w * inversesqrt(max(dot(_2966, _2966), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _2975 = max(length(_2973), 0.001000000047497451305389404296875);
                vec3 _2977 = _2973 / vec3(_2975);
                float _2982 = clamp(dot(_633, _2977), 0.0, 1.0);
                vec3 _2984 = normalize(_2977 + _329);
                float _2986 = clamp(dot(_633, _2984), 0.0, 1.0);
                float _2992 = (((_2986 * _2638) - _2986) * _2986) + 1.0;
                float _2995 = _2637 / clamp(_2637 + clamp((lightAim[_2677].w * 0.5) / _2975, 0.0, 1.0), 0.0, 1.0);
                _3018 = (_2921 * _2982) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_329, _2984), 0.0, 1.0), 5.0))) * min((((_2638 / (_2992 * _2992)) * _2995) * _2995) * (0.5 / max((_2982 * _2653) + (_655 * sqrt(((_2982 * _2982) * _2650) + _2638)), 9.9999997473787516355514526367188e-05)), 64.0));
                break;
            } while(false);
            bool _3024;
            if (_2703 >= 0)
            {
                _3024 = any(greaterThan(_3018, vec3(0.00200000009499490261077880859375)));
            }
            else
            {
                _3024 = false;
            }
            vec3 _3206;
            if (_3024)
            {
                float _3204;
                do
                {
                    vec3 _3031 = pass_TEXCOORD0.xyz - lightPlace[_2677].xyz;
                    float _3040 = ((2.0 * lightShadowPlace[_2703].w) * length(_3031)) / (lightShadowPlace[_2703].z / lightShadowTexel);
                    vec3 _3050 = _3031 + ((_633 * _3040) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_633, -normalize(_3031)), 0.0, 1.0)))));
                    bool _3056;
                    if (_2700 != 0)
                    {
                        _3056 = _2700 == 3;
                    }
                    else
                    {
                        _3056 = true;
                    }
                    vec3 _3134;
                    vec2 _3135;
                    if (_3056)
                    {
                        int _3113;
                        vec3 _3114;
                        do
                        {
                            vec3 _3062 = abs(_3050);
                            float _3063 = _3062.x;
                            float _3064 = _3062.y;
                            bool _3070;
                            if (_3063 >= _3064)
                            {
                                _3070 = _3063 >= _3062.z;
                            }
                            else
                            {
                                _3070 = false;
                            }
                            if (_3070)
                            {
                                bool _3074 = _3050.x > 0.0;
                                float _3082;
                                if (_3074)
                                {
                                    _3082 = _3050.z;
                                }
                                else
                                {
                                    _3082 = -_3050.z;
                                }
                                _3113 = _3074 ? 0 : 1;
                                _3114 = vec3(_3082, _3050.y, _3063);
                                break;
                            }
                            float _3085 = _3062.z;
                            if (_3064 >= _3085)
                            {
                                bool _3090 = _3050.y > 0.0;
                                float _3098;
                                if (_3090)
                                {
                                    _3098 = _3050.x;
                                }
                                else
                                {
                                    _3098 = -_3050.x;
                                }
                                _3113 = _3090 ? 2 : 3;
                                _3114 = vec3(_3098, _3050.z, _3064);
                                break;
                            }
                            bool _3102 = _3050.z > 0.0;
                            float _3110;
                            if (_3102)
                            {
                                _3110 = -_3050.x;
                            }
                            else
                            {
                                _3110 = _3050.x;
                            }
                            _3113 = _3102 ? 4 : 5;
                            _3114 = vec3(_3110, _3050.y, _3085);
                            break;
                        } while(false);
                        _3134 = _3114;
                        _3135 = lightShadowPlace[_2703].xy + (vec2(float(_3113 - 3 * (_3113 / 3)), float(_3113 / 3)) * lightShadowPlace[_2703].z);
                    }
                    else
                    {
                        bvec3 _3125 = bvec3(abs(lightAim[_2677].y) > 0.9900000095367431640625);
                        vec3 _3128 = normalize(cross(lightAim[_2677].xyz, vec3(_3125.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _3125.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _3125.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _3134 = vec3(dot(_3050, _3128), dot(_3050, cross(_3128, lightAim[_2677].xyz)), dot(_3050, lightAim[_2677].xyz));
                        _3135 = lightShadowPlace[_2703].xy;
                    }
                    if (_3134.z <= 0.0500000007450580596923828125)
                    {
                        _3204 = 1.0;
                        break;
                    }
                    vec2 _3145 = ((_3134.xy / vec2(_3134.z * lightShadowPlace[_2703].w)) * 0.5) + vec2(0.5);
                    bool _3153;
                    if (!any(lessThan(_3145, vec2(0.0))))
                    {
                        _3153 = any(greaterThan(_3145, vec2(1.0)));
                    }
                    else
                    {
                        _3153 = true;
                    }
                    if (_3153)
                    {
                        _3204 = 1.0;
                        break;
                    }
                    float _3163 = (lightPlace[_2677].w / (lightPlace[_2677].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_3134.z - (_3040 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _3164 = vec2(lightShadowTexel);
                    vec2 _3165 = _3135 + _3164;
                    vec2 _3168 = (_3135 + vec2(lightShadowPlace[_2703].z)) - _3164;
                    vec2 _3170 = _3135 + (_3145 * lightShadowPlace[_2703].z);
                    float _3171 = lightShadowTexel * 1.7000000476837158203125;
                    float _3179;
                    _3179 = textureLod(lightShadowMap, vec3(clamp(_3170, _3165, _3168), _3163), 0.0) * 1.5;
                    for (int _3182 = 0; _3182 < 8; )
                    {
                        float _3188 = (float(_3182) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _3179 += textureLod(lightShadowMap, vec3(clamp(_3170 + ((vec2(cos(_3188), sin(_3188)) * (((_3182 - 2 * (_3182 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _3171), _3165, _3168), _3163), 0.0);
                        _3182++;
                        continue;
                    }
                    _3204 = _3179 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _3206 = _3018 * _3204;
            }
            else
            {
                _3206 = _3018;
            }
            _2675 = _2674 + _3206;
            _2674 = _2675;
            _2677++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _3213 = (_2027 * _2042) * (1.0 - _2008);
    vec3 _3215 = max(vec3(1.0) - _3213, vec3(0.001000000047497451305389404296875));
    vec3 _3219 = (mix((((_2039 * (vec3(1.0) - _2027)) * _2042) + _2627) + ((((sunColor * _2630) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_329, _2632), 0.0, 1.0), 5.0))) * min((((_2638 / (_2642 * _2642)) * _2644) * _2644) * (0.5 / max((_2630 * _2653) + (_655 * sqrt(((_2630 * _2630) * _2650) + _2638)), 9.9999997473787516355514526367188e-05)), 64.0))) * _1778) + _2674), _2009, vec3(_2008)) / _3215) * exposure;
    vec3 _3290;
    do
    {
        if (airHides.y <= 0.0)
        {
            _3290 = _3219;
            break;
        }
        vec3 _3227 = pass_TEXCOORD0.xyz - viewPos;
        float _3229 = max(length(_3227), 0.001000000047497451305389404296875);
        float _3231 = dot(_3227, sunDirection) / _3229;
        float _3234 = airAhead * airAhead;
        float _3240 = inversesqrt(max((1.0 + _3234) - ((2.0 * airAhead) * _3231), 9.9999997473787516355514526367188e-05));
        float _3267 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _3270 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _3271 = _3270 - _3267;
        float _3285;
        if (abs(_3271) > 0.001000000047497451305389404296875)
        {
            _3285 = (exp(-_3267) - exp(-_3270)) / _3271;
        }
        else
        {
            _3285 = exp(-_3267);
        }
        _3290 = mix(((airEven * (1.0 + (_3231 * _3231))) + (airForward * ((((1.0 - _3234) * _3240) * _3240) * _3240))) + airAround, _3219, exp((-airHides) * (_3229 * _3285)));
        break;
    } while(false);
    vec3 _3328;
    if (isUnbounded != 0)
    {
        _3328 = _3290;
    }
    else
    {
        vec3 _3327;
        do
        {
            float _3303 = max(_3290.x, max(_3290.y, _3290.z));
            if (_3303 < 0.7599999904632568359375)
            {
                _3327 = _3290;
                break;
            }
            float _3309 = 1.0 - (0.0576000027358531951904296875 / (_3303 + (-0.519999980926513671875)));
            _3327 = mix(mix(vec3(_3309), (_3290 * _3309) / vec3(_3303), vec3(1.0 / ((0.1500000059604644775390625 * (_3303 - _3309)) + 1.0))), mix(_3290, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3290, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3290)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _3328 = _3327;
    }
    bool _3333;
    vec3 _3351;
    do
    {
        _3333 = mistAhead.w <= 0.0;
        if (_3333)
        {
            _3351 = viewPos;
            break;
        }
        vec3 _3338 = pass_TEXCOORD0.xyz - mistEye;
        _3351 = mistEye + (_3338 * min(1.0 / max(dot(_3338, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _3421;
    do
    {
        if (fogThickness <= 0.0)
        {
            _3421 = _3328;
            break;
        }
        vec3 _3359 = pass_TEXCOORD0.xyz - _3351;
        float _3364 = sqrt(dot(_3359, _3359) * dot(sunDirection.xz, sunDirection.xz));
        float _3373;
        if (_3364 > 9.9999997473787516355514526367188e-05)
        {
            _3373 = clamp(dot(_3359.xz, sunDirection.xz) / _3364, 0.0, 1.0);
        }
        else
        {
            _3373 = 0.0;
        }
        float _3398 = max((_3351.y - fogFloor) * fogThinning, -4.0);
        float _3401 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _3402 = _3401 - _3398;
        float _3416;
        if (abs(_3402) > 0.001000000047497451305389404296875)
        {
            _3416 = (exp(-_3398) - exp(-_3401)) / _3402;
        }
        else
        {
            _3416 = exp(-_3398);
        }
        _3421 = mix(mix(fogColor, fogSunColor, vec3(_3373)) + (fogGlow * pow(clamp(dot(normalize(_3359), sunDirection), 0.0, 1.0), 12.0)), _3328, vec3(exp(((-fogThickness) * length(_3359)) * _3416)));
        break;
    } while(false);
    vec3 _3555;
    do
    {
        if (_3333)
        {
            _3555 = _3421;
            break;
        }
        vec3 _3428 = pass_TEXCOORD0.xyz - mistEye;
        float _3432 = dot(_3428, mistAhead.xyz);
        vec2 _3446 = vec2(0.5) + ((vec2(dot(_3428, mistAcross.xyz), dot(_3428, mistUpward.xyz)) * 0.5) / vec2(max(_3432, 9.9999997473787516355514526367188e-05)));
        float _3454 = sqrt(clamp(_3432 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _3457 = floor(_3454 + (-0.5));
        float _3458 = (_3454 - 1.0) - _3457;
        float _3459 = _3457 - 1.0;
        vec4 _3484;
        do
        {
            if (_3459 < 0.0)
            {
                _3484 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3474 = mistTile.xy * 0.5;
            _3484 = textureLod(mistMap, (vec2(_3459 - mistTile.z * trunc(_3459 / mistTile.z), floor(_3459 / mistTile.z)) + clamp(_3446, _3474, vec2(1.0) - _3474)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3485 = 0.5 - _3458;
        float _3491 = min(_3457 + 1.0, mistUpward.w - 1.0);
        vec4 _3516;
        do
        {
            if (_3491 < 0.0)
            {
                _3516 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3506 = mistTile.xy * 0.5;
            _3516 = textureLod(mistMap, (vec2(_3491 - mistTile.z * trunc(_3491 / mistTile.z), floor(_3491 / mistTile.z)) + clamp(_3446, _3506, vec2(1.0) - _3506)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3517 = 0.5 + _3458;
        vec4 _3545;
        do
        {
            if (_3457 < 0.0)
            {
                _3545 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3535 = mistTile.xy * 0.5;
            _3545 = textureLod(mistMap, (vec2(_3457 - mistTile.z * trunc(_3457 / mistTile.z), floor(_3457 / mistTile.z)) + clamp(_3446, _3535, vec2(1.0) - _3535)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _3550 = ((_3484 * ((0.5 * _3485) * _3485)) + (_3545 * (0.75 - (_3458 * _3458)))) + (_3516 * ((0.5 * _3517) * _3517));
        _3555 = (_3421 * _3550.w) + _3550.xyz;
        break;
    } while(false);
    vec3 _3570 = textureLod(texture0, clamp(gl_FragCoord.xy + (_964 * clamp(vec2(_978, _992) / max(abs(_964) * 3.0, vec2(0.001000000047497451305389404296875)), vec2(0.0), vec2(1.0))), sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
    finalColor = vec4(max((pow(max((_3555 * _3215) + (mix(_3570 * vec3(0.077399380505084991455078125), pow(max((_3570 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _3570)) * _3213), vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), clamp(pass_TEXCOORD0.w * 249.9999847412109375, 0.0, 1.0));
}
