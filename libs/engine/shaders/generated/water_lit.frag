// Made from water_lit.frag.hlsl by tools/build_shaders.py; edit that file instead. 799ebf9714962b3f
bool _277;
float _278;
vec2 _279;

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
    vec3 _329 = viewPos - pass_TEXCOORD0.xyz;
    float _330 = length(_329);
    vec3 _332 = _329 / vec3(_330);
    vec3 _333 = normalize(pass_TEXCOORD1);
    bool _342;
    if (dot(_333, _332) < 0.0)
    {
        _342 = viewPos.y < pass_TEXCOORD0.y;
    }
    else
    {
        _342 = false;
    }
    float _357 = (ripplesSteep * clamp((pass_TEXCOORD0.w - 0.004999999888241291046142578125) * 16.666667938232421875, 0.0, 1.0)) * (1.0 + clamp(length(((pass_TEXCOORD2.yz * 2.0) - vec2(1.0)) * 4.0) * 0.5, 0.0, 1.0));
    float _364 = abs((fract(waterTurn) * 2.0) - 1.0);
    vec2 _366 = pass_TEXCOORD0.xz - pass_TEXCOORD3.xy;
    float _367 = floor(waterTurn);
    vec2 _369 = _366 + (vec2(0.730000019073486328125, 1.309999942779541015625) * _367);
    vec2 _371 = pass_TEXCOORD0.xz - pass_TEXCOORD3.zw;
    float _373 = floor(waterTurn + 0.5);
    vec2 _376 = (_371 + (vec2(0.730000019073486328125, 1.309999942779541015625) * _373)) + vec2(1.10000002384185791015625, 0.4000000059604644775390625);
    float _377 = _369.x;
    float _379 = _369.y;
    vec4 _390 = texture(texture2, _369 * vec2(0.4000000059604644775390625));
    vec4 _396 = texture(texture2, (vec2((_377 * 0.790000021457672119140625) - (_379 * 0.612999975681304931640625), (_377 * 0.612999975681304931640625) + (_379 * 0.790000021457672119140625)) * vec2(0.108108110725879669189453125)) + vec2(0.37000000476837158203125));
    float _397 = _396.x;
    float _399 = _396.y;
    vec4 _419 = texture(texture2, ((vec2((_377 * 0.36000001430511474609375) + (_379 * 0.933000028133392333984375), (_379 * 0.36000001430511474609375) - (_377 * 0.933000028133392333984375)) * 3.099999904632568359375) * vec2(0.4000000059604644775390625)) + vec2(0.61000001430511474609375));
    float _420 = _419.x;
    float _422 = _419.y;
    float _446 = 1.0 - _364;
    vec2 _447 = dFdx(pass_TEXCOORD0.xz);
    vec2 _448 = dFdy(pass_TEXCOORD0.xz);
    float _449 = _447.x;
    float _450 = _448.y;
    float _452 = _447.y;
    float _453 = _448.x;
    float _455 = (_449 * _450) - (_452 * _453);
    vec2 _464 = vec2((abs(_455) > 9.9999999600419720025001879548654e-13) ? _455 : 9.9999999600419720025001879548654e-13);
    vec2 _465 = ((dFdx(_369) * _450) - (dFdy(_369) * _452)) / _464;
    vec2 _471 = ((dFdy(_369) * _449) - (dFdx(_369) * _453)) / _464;
    float _491 = _376.x;
    float _493 = _376.y;
    vec4 _504 = texture(texture2, _376 * vec2(0.4000000059604644775390625));
    vec4 _510 = texture(texture2, (vec2((_491 * 0.790000021457672119140625) - (_493 * 0.612999975681304931640625), (_491 * 0.612999975681304931640625) + (_493 * 0.790000021457672119140625)) * vec2(0.108108110725879669189453125)) + vec2(0.37000000476837158203125));
    float _511 = _510.x;
    float _513 = _510.y;
    vec4 _533 = texture(texture2, ((vec2((_491 * 0.36000001430511474609375) + (_493 * 0.933000028133392333984375), (_493 * 0.36000001430511474609375) - (_491 * 0.933000028133392333984375)) * 3.099999904632568359375) * vec2(0.4000000059604644775390625)) + vec2(0.61000001430511474609375));
    float _534 = _533.x;
    float _536 = _533.y;
    vec2 _560 = dFdx(pass_TEXCOORD0.xz);
    vec2 _561 = dFdy(pass_TEXCOORD0.xz);
    float _562 = _560.x;
    float _563 = _561.y;
    float _565 = _560.y;
    float _566 = _561.x;
    float _568 = (_562 * _563) - (_565 * _566);
    vec2 _577 = vec2((abs(_568) > 9.9999999600419720025001879548654e-13) ? _568 : 9.9999999600419720025001879548654e-13);
    vec2 _578 = ((dFdx(_376) * _563) - (dFdy(_376) * _565)) / _577;
    vec2 _584 = ((dFdy(_376) * _562) - (dFdx(_376) * _566)) / _577;
    vec4 _604 = (vec4((_390.xy + (vec2((_397 * 0.790000021457672119140625) + (_399 * 0.612999975681304931640625), (_399 * 0.790000021457672119140625) - (_397 * 0.612999975681304931640625)) * 0.800000011920928955078125)) + (vec2((_420 * 0.36000001430511474609375) - (_422 * 0.933000028133392333984375), (_422 * 0.36000001430511474609375) + (_420 * 0.933000028133392333984375)) * 0.60000002384185791015625), (_390.zw + (_396.zw * 0.63999998569488525390625)) + (_419.zw * 0.36000001430511474609375)) * (_446 * (0.20000000298023223876953125 + (0.800000011920928955078125 * smoothstep(0.25, 0.75, (2.0 * abs((_465.x * _471.y) - (_465.y * _471.x))) / max(dot(_465, _465) + dot(_471, _471), 9.9999999747524270787835121154785e-07)))))) + (vec4((_504.xy + (vec2((_511 * 0.790000021457672119140625) + (_513 * 0.612999975681304931640625), (_513 * 0.790000021457672119140625) - (_511 * 0.612999975681304931640625)) * 0.800000011920928955078125)) + (vec2((_534 * 0.36000001430511474609375) - (_536 * 0.933000028133392333984375), (_536 * 0.36000001430511474609375) + (_534 * 0.933000028133392333984375)) * 0.60000002384185791015625), (_504.zw + (_510.zw * 0.63999998569488525390625)) + (_533.zw * 0.36000001430511474609375)) * (_364 * (0.20000000298023223876953125 + (0.800000011920928955078125 * smoothstep(0.25, 0.75, (2.0 * abs((_578.x * _584.y) - (_578.y * _584.x))) / max(dot(_578, _578) + dot(_584, _584), 9.9999999747524270787835121154785e-07))))));
    vec2 _611 = _604.xy;
    vec2 _613 = ((-_333.xz) / vec2(max(_333.y, 0.100000001490116119384765625))) + (_611 * _357);
    vec2 _619 = max(_604.zw - (_611 * _611), vec2(0.0)) * (_357 * _357);
    vec3 _625 = normalize(vec3(-_613.x, 1.0, -_613.y));
    vec3 _630;
    if (_342)
    {
        _630 = -_625;
    }
    else
    {
        _630 = _625;
    }
    vec3 _636 = normalize(_630 + (_332 * max(0.02999999932944774627685546875 - dot(_630, _332), 0.0)));
    float _641 = sqrt((6.2499998421117197722196578979492e-06 + _619.x) + _619.y);
    float _642 = sqrt(_641);
    vec3 _643 = dFdx(_636);
    vec3 _644 = dFdy(_636);
    float _649 = _642 * _642;
    float _656 = clamp(sqrt(sqrt(clamp((_649 * _649) + min(0.25 * (dot(_643, _643) + dot(_644, _644)), 0.180000007152557373046875), 0.0, 1.0))), 0.0500000007450580596923828125, 0.3499999940395355224609375);
    float _658 = max(dot(_636, _332), 0.001000000047497451305389404296875);
    vec4 _662 = vec4(pass_TEXCOORD0.xyz, 1.0);
    vec4 _665 = toClip * _662;
    float _668 = _665.w;
    vec2 _670 = _665.xy / vec2(_668);
    bvec3 _671 = bvec3(_342);
    vec3 _672 = vec3(_671.x ? vec3(0.0, -1.0, 0.0).x : vec3(0.0, 1.0, 0.0).x, _671.y ? vec3(0.0, -1.0, 0.0).y : vec3(0.0, 1.0, 0.0).y, _671.z ? vec3(0.0, -1.0, 0.0).z : vec3(0.0, 1.0, 0.0).z);
    vec3 _673 = -_332;
    vec3 _675 = refract(_673, _636, _342 ? 1.3329999446868896484375 : 0.750187575817108154296875);
    bool _680;
    if (_342)
    {
        _680 = dot(_675, _675) < 0.5;
    }
    else
    {
        _680 = false;
    }
    bool _683 = distanceScale.x != 0.0;
    bool _687;
    if (_683)
    {
        _687 = !_342;
    }
    else
    {
        _687 = false;
    }
    float _719;
    if (_687)
    {
        float _707 = ((distanceScale.x / max(distanceScale.y - textureLod(texture1, (gl_FragCoord.xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07)) / _668) - 1.0;
        float _718;
        if (_707 > (-0.0500000007450580596923828125))
        {
            _718 = min(pass_TEXCOORD0.w, ((max(_707, 0.0) * _330) * _332.y) + 0.0199999995529651641845703125);
        }
        else
        {
            _718 = pass_TEXCOORD0.w;
        }
        _719 = _718;
    }
    else
    {
        _719 = pass_TEXCOORD0.w;
    }
    float _727;
    if (_342)
    {
        _727 = 0.0;
    }
    else
    {
        _727 = _719 / max(-_675.y, 0.20000000298023223876953125);
    }
    vec2 _776;
    if (_342)
    {
        vec4 _737 = toClip * vec4(pass_TEXCOORD0.xyz + (_675 * 3.0), 1.0);
        float _739 = max(_737.w, 0.00999999977648258209228515625);
        _776 = vec3(gl_FragCoord.xy + (((_737.xy / vec2(_739)) - _670) * sceneSpan.zw), _739).xy;
    }
    else
    {
        vec4 _760 = toClip * vec4(pass_TEXCOORD0.xyz + (_675 * min(_727, 30.0)), 1.0);
        float _762 = max(_760.w, 0.00999999977648258209228515625);
        _776 = vec3(gl_FragCoord.xy + (((_760.xy / vec2(_762)) - _670) * sceneSpan.zw), _762).xy;
    }
    bool _780;
    if (_683)
    {
        _780 = !_342;
    }
    else
    {
        _780 = false;
    }
    float _946;
    vec2 _947;
    if (_780)
    {
        float _785 = min((_727 * 1.60000002384185791015625) + 0.100000001490116119384765625, 30.0);
        vec2 _940;
        float _941;
        bool _942;
        do
        {
            float _790;
            float _795;
            vec2 _933;
            float _934;
            bool _935;
            vec2 _936;
            float _937;
            bool _938;
            float _789 = _668;
            int _792 = 1;
            float _794 = 0.0;
            for (;;)
            {
                if (_792 <= 8)
                {
                    float _800 = float(_792) * 0.125;
                    _795 = (_785 * _800) * sqrt(_800);
                    vec4 _809 = toClip * vec4(pass_TEXCOORD0.xyz + (_675 * _795), 1.0);
                    _790 = max(_809.w, 0.00999999977648258209228515625);
                    vec2 _823 = vec3(gl_FragCoord.xy + (((_809.xy / vec2(_790)) - _670) * sceneSpan.zw), _790).xy;
                    bool _834;
                    if (all(greaterThan(_823, sceneEnds.xy)))
                    {
                        _834 = all(lessThan(_823, sceneEnds.zw));
                    }
                    else
                    {
                        _834 = false;
                    }
                    if (!_834)
                    {
                        _933 = _279;
                        _934 = _278;
                        _935 = _277;
                        _936 = gl_FragCoord.xy;
                        _937 = _785;
                        _938 = false;
                        break;
                    }
                    float _853 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_823 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                    bool _858;
                    if (_853 < _790)
                    {
                        _858 = _853 > _668;
                    }
                    else
                    {
                        _858 = false;
                    }
                    bool _864;
                    if (_858)
                    {
                        _864 = _853 > (min(_790, _789) - 1000000.0);
                    }
                    else
                    {
                        _864 = false;
                    }
                    if (_864)
                    {
                        float _871;
                        _871 = _795;
                        float _869;
                        float _872;
                        float _868 = _794;
                        int _873 = 0;
                        for (; _873 < 4; _868 = _869, _871 = _872, _873++)
                        {
                            float _879 = 0.5 * (_868 + _871);
                            vec4 _886 = toClip * vec4(pass_TEXCOORD0.xyz + (_675 * _879), 1.0);
                            float _888 = max(_886.w, 0.00999999977648258209228515625);
                            float _908 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_886.xy / vec2(_888)) - _670) * sceneSpan.zw), _888).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                            bool _913;
                            if (_908 < _888)
                            {
                                _913 = _908 > _668;
                            }
                            else
                            {
                                _913 = false;
                            }
                            _872 = _913 ? _879 : _871;
                            _869 = _913 ? _868 : _879;
                        }
                        vec4 _920 = toClip * vec4(pass_TEXCOORD0.xyz + (_675 * _871), 1.0);
                        float _922 = max(_920.w, 0.00999999977648258209228515625);
                        vec2 _932 = vec3(gl_FragCoord.xy + (((_920.xy / vec2(_922)) - _670) * sceneSpan.zw), _922).xy;
                        _933 = _932;
                        _934 = _871;
                        _935 = true;
                        _936 = _932;
                        _937 = _871;
                        _938 = true;
                        break;
                    }
                    _789 = _790;
                    _792++;
                    _794 = _795;
                    continue;
                }
                else
                {
                    _933 = _279;
                    _934 = _278;
                    _935 = _277;
                    _936 = gl_FragCoord.xy;
                    _937 = _785;
                    _938 = false;
                    break;
                }
            }
            if (_938)
            {
                _940 = _933;
                _941 = _934;
                _942 = _935;
                break;
            }
            _940 = _936;
            _941 = _937;
            _942 = _938;
            break;
        } while(false);
        bvec2 _944 = bvec2(_942);
        _946 = _942 ? _941 : _727;
        _947 = vec2(_944.x ? _940.x : _776.x, _944.y ? _940.y : _776.y);
    }
    else
    {
        _946 = _727;
        _947 = _776;
    }
    vec2 _948 = _947 - gl_FragCoord.xy;
    float _962;
    if (_948.x < 0.0)
    {
        _962 = gl_FragCoord.x - sceneEnds.x;
    }
    else
    {
        _962 = sceneEnds.z - gl_FragCoord.x;
    }
    float _976;
    if (_948.y < 0.0)
    {
        _976 = gl_FragCoord.y - sceneEnds.y;
    }
    else
    {
        _976 = sceneEnds.w - gl_FragCoord.y;
    }
    vec2 _984 = gl_FragCoord.xy + (_948 * clamp(vec2(_962, _976) / max(abs(_948) * 3.0, vec2(0.001000000047497451305389404296875)), vec2(0.0), vec2(1.0)));
    bool _1041;
    if (_683)
    {
        _1041 = min(min(distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_984 + vec2(-1.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07), distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_984 + vec2(1.0, -1.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07)), min(distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_984 + vec2(-1.0, 1.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07), distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_984 + vec2(1.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07))) < _668;
    }
    else
    {
        _1041 = false;
    }
    bvec2 _1042 = bvec2(_1041);
    float _1058;
    if (_680)
    {
        _1058 = 1.0;
    }
    else
    {
        _1058 = 0.0199999995529651641845703125 + (0.980000019073486328125 * (pow(1.0 - _658, 5.0 * exp((-1.89999997615814208984375) * _641)) / (1.0 + ((13.5 * _641) * _642))));
    }
    vec3 _1061 = normalize(sunDirection);
    float _1821;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec4 _1071 = lightViewProj * _662;
        float _1730;
        do
        {
            vec3 _1079 = ((_1071.xyz / vec3(_1071.w)) * 0.5) + vec3(0.5);
            vec3 _1080 = dFdx(_1079);
            vec3 _1081 = dFdy(_1079);
            if (shadowsEnabled == 0)
            {
                _1730 = 0.0;
                break;
            }
            float _1087 = dot(_672, _1061);
            if (_1087 <= 0.0)
            {
                _1730 = 1.0;
                break;
            }
            float _1091 = _1079.z;
            if (_1091 > 1.0)
            {
                _1730 = 0.0;
                break;
            }
            float _1098 = 1.0 - (32.0 * shadowTexel);
            vec2 _1102 = _1079.xy - vec2(0.5);
            vec2 _1107 = abs((_1102 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1111 = max(_1107.x, _1107.y) * 2.0;
            bool _1118;
            if (_1111 >= _1098)
            {
                _1118 = shadowCount > 1;
            }
            else
            {
                _1118 = false;
            }
            float _1132;
            if (_1118)
            {
                vec2 _1127 = abs((_1102 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1132 = max(_1127.x, _1127.y) * 2.0;
            }
            else
            {
                _1132 = _1111;
            }
            bool _1140;
            if (_1132 >= _1098)
            {
                _1140 = shadowCount > 2;
            }
            else
            {
                _1140 = false;
            }
            float _1154;
            if (_1140)
            {
                vec2 _1149 = abs((_1102 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1154 = max(_1149.x, _1149.y) * 2.0;
            }
            else
            {
                _1154 = _1132;
            }
            bool _1162;
            if (_1154 >= _1098)
            {
                _1162 = shadowCount > 3;
            }
            else
            {
                _1162 = false;
            }
            float _1176;
            if (_1162)
            {
                vec2 _1171 = abs((_1102 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1176 = max(_1171.x, _1171.y) * 2.0;
            }
            else
            {
                _1176 = _1154;
            }
            int _1177 = _1162 ? 3 : (_1140 ? 2 : int(_1118));
            if (_1176 >= _1098)
            {
                _1730 = 0.0;
                break;
            }
            float _1186 = _1080.x;
            float _1187 = _1081.y;
            float _1189 = _1080.y;
            float _1190 = _1081.x;
            float _1193 = _1080.z;
            float _1195 = _1081.z;
            float _1211 = min(max(sqrt(1.0 - min(_1087 * _1087, 1.0)) / _1087, ((length(vec2((_1193 * _1187) - (_1189 * _1195), (_1186 * _1195) - (_1193 * _1190))) / max(abs((_1186 * _1187) - (_1189 * _1190)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1215 = bvec3(abs(_1061.y) > 0.9900000095367431640625);
            vec3 _1218 = normalize(cross(vec3(_1215.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1215.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1215.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _1061));
            vec2 _1226 = (vec2(dot(_672, _1218), dot(_672, cross(_1061, _1218))) * 1.5) * clamp(_1211 * 0.25, 0.0, 1.0);
            float _1583;
            if (softShadows != 0)
            {
                float _1454;
                do
                {
                    vec2 _1249 = vec2(float(_1177 - 2 * (_1177 / 2)), float(_1177 / 2));
                    float _1257 = _1091 - ((shadowTexelDepth / shadowAreas[_1177].x) * (1.0 + (2.5 * _1211)));
                    vec3 _1260 = vec3(vec3(((_1102 * shadowAreas[_1177].x) + vec2(0.5)) + shadowAreas[_1177].yz, _1091).xy + (_1226 * shadowTexel), _1257);
                    float _1263 = tan(sunSize);
                    float _1270 = max(min(9.5 / max(_1263 * shadowAreas[_1177].x, 9.9999999747524270787835121154785e-07), _1257 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _1273 = ((_1270 * _1263) * shadowAreas[_1177].x) * shadowTexel;
                    float _1277 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _1281 = (((_1211 * _1273) / shadowTexel) * shadowTexelDepth) / shadowAreas[_1177].x;
                    vec2 _1285 = _1249 + _1260.xy;
                    float _1293;
                    _1293 = 1.0 - textureLod(shadowMap, vec3(_1285 * shadowSpace, _1257), 0.0);
                    for (int _1296 = 0; _1296 < 8; )
                    {
                        float _1300 = float(_1296);
                        float _1303 = (_1300 * 2.3999631404876708984375) + (_1277 * 6.283185482025146484375);
                        vec2 _1310 = vec2(cos(_1303), sin(_1303)) * sqrt((_1300 + 0.5) * 0.125);
                        float _1314 = (-_1281) * length(_1310);
                        _1293 += (1.0 - textureLod(shadowMap, vec3((_1285 + vec3(_1310 * _1273, _1314).xy) * shadowSpace, _1257 + min(_1314, 0.0)), 0.0));
                        _1296++;
                        continue;
                    }
                    bool _1332;
                    if (_1293 >= 0.00999999977648258209228515625)
                    {
                        _1332 = _1293 > 8.9899997711181640625;
                    }
                    else
                    {
                        _1332 = true;
                    }
                    if (_1332)
                    {
                        _1454 = float(_1293 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _1337 = _1080.xy;
                    vec2 _1340 = _1081.xy;
                    vec2 _1343 = abs(_1337 * shadowAreas[_1177].x) + abs(_1340 * shadowAreas[_1177].x);
                    float _1350 = min(1.0, (10.0 * shadowTexel) / max(max(_1343.x, _1343.y), 1.0000000116860974230803549289703e-07));
                    float _1352;
                    _1352 = 0.0;
                    float _1353;
                    for (int _1355 = 0; _1355 < 8; _1352 = _1353, _1355++)
                    {
                        float _1361 = float(_1355);
                        float _1362 = _1361 * 2.3999631404876708984375;
                        float _1364 = _1362 + ((1.0 - _1277) * 6.283185482025146484375);
                        float _1370 = sqrt((_1361 + 0.5) * 0.125);
                        vec2 _1373 = ((vec2(cos(_1364), sin(_1364)) * _1370) * 0.5) * _1350;
                        float _1374 = _1373.x;
                        float _1377 = _1373.y;
                        vec2 _1380 = ((_1337 * _1374) * shadowAreas[_1177].x) + ((_1340 * _1377) * shadowAreas[_1177].x);
                        vec3 _1388 = _1260 + vec3(_1380, min((_1374 * _1193) + (_1377 * _1195), 0.0));
                        float _1390 = _1362 + (_1277 * 6.283185482025146484375);
                        vec2 _1397 = (((vec2(cos(_1390), sin(_1390)) * _1370) * _1263) * shadowAreas[_1177].x) * shadowTexel;
                        float _1402;
                        float _1404;
                        _1402 = 1.0;
                        _1404 = 1.0;
                        float _1399 = 0.0;
                        int _1406 = 0;
                        for (; _1406 < (4 + min(softShadows, 0)); )
                        {
                            float _1416 = ((float(_1406) + 0.5) + (0.5 * _1277)) * 0.25;
                            float _1419 = ((_1270 - 1.0) * _1416) * _1416;
                            float _1400 = 1.0 + _1419;
                            vec2 _1420 = _1397 * _1400;
                            float _1422 = ((-1.0) - _1419) * shadowTexelDepth;
                            float _1423 = _1420.x;
                            vec2 _1429 = _1249 + _1388.xy;
                            float _1433 = _1388.z;
                            float _1403 = textureLod(shadowMap, vec3((_1429 + vec3(_1423, _1420.y, _1422).xy) * shadowSpace, _1433 + min(_1422, 0.0)), 0.0);
                            float _1437 = -_1399;
                            float _1438 = _1437 * shadowTexelDepth;
                            _1399 = _1400;
                            _1402 = _1403;
                            _1404 *= (1.0 - clamp(_1403 - textureLod(shadowMap, vec3((_1429 + vec3(_1423, _1420.y, _1438).xy) * shadowSpace, _1433 + min(_1438, 0.0)), 0.0), 0.0, 1.0));
                            _1406++;
                            continue;
                        }
                        _1353 = _1352 + (_1404 * _1402);
                    }
                    _1454 = _1352 * 0.125;
                    break;
                } while(false);
                _1583 = _1454;
            }
            else
            {
                vec3 _1469 = vec3(_1080.xy * shadowAreas[_1177].x, _1193);
                vec3 _1474 = vec3(_1081.xy * shadowAreas[_1177].x, _1195);
                float _1484 = shadowTexel * 0.75;
                float _1488 = _1091 - ((shadowTexelDepth / shadowAreas[_1177].x) * (1.0 + (2.5 * _1211)));
                vec2 _1496 = abs(_1469.xy) + abs(_1474.xy);
                float _1500 = max(max(_1496.x, _1496.y), 1.0000000116860974230803549289703e-07);
                float _1503 = min(1.0, (10.0 * shadowTexel) / _1500);
                float _1504 = 0.560000002384185791015625 * _1503;
                vec3 _1505 = _1469 * _1504;
                float _1506 = 0.189999997615814208984375 * _1503;
                vec3 _1507 = _1469 * _1506;
                vec3 _1508 = _1474 * _1504;
                vec3 _1509 = _1474 * _1506;
                float _1511 = shadowTexel * (-0.75);
                vec3 _1513 = (_1507 + _1508) + vec3(_1511, _1511, 0.0);
                vec2 _1517 = vec2(float(_1177 - 2 * (_1177 / 2)), float(_1177 / 2)) + vec3(vec3(((_1102 * shadowAreas[_1177].x) + vec2(0.5)) + shadowAreas[_1177].yz, _1091).xy + (_1226 * shadowTexel), _1488).xy;
                vec3 _1530 = (_1505 - _1509) + vec3(_1484, _1511, 0.0);
                vec3 _1544 = (_1509 - _1505) + vec3(_1511, _1484, 0.0);
                vec3 _1558 = (vec3(_1484, _1484, 0.0) - _1507) - _1508;
                float _1571 = 2.5 * shadowTexel;
                _1583 = clamp(((((((textureLod(shadowMap, vec3((_1517 + _1513.xy) * shadowSpace, _1488 + min(_1513.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1517 + _1530.xy) * shadowSpace, _1488 + min(_1530.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1517 + _1544.xy) * shadowSpace, _1488 + min(_1544.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1517 + _1558.xy) * shadowSpace, _1488 + min(_1558.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1571 / clamp(1.5 * _1500, shadowTexel * 0.3125, _1571), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _1587 = clamp(((_1176 - _1098) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _1728;
            if (_1587 > 0.0)
            {
                int _1591 = _1177 + 1;
                float _1726;
                if (_1591 < shadowCount)
                {
                    vec3 _1612 = vec3(_1080.xy * shadowAreas[_1591].x, _1193);
                    vec3 _1617 = vec3(_1081.xy * shadowAreas[_1591].x, _1195);
                    float _1627 = shadowTexel * 0.75;
                    float _1631 = _1091 - ((shadowTexelDepth / shadowAreas[_1591].x) * (1.0 + (2.5 * _1211)));
                    vec2 _1639 = abs(_1612.xy) + abs(_1617.xy);
                    float _1643 = max(max(_1639.x, _1639.y), 1.0000000116860974230803549289703e-07);
                    float _1646 = min(1.0, (10.0 * shadowTexel) / _1643);
                    float _1647 = 0.560000002384185791015625 * _1646;
                    vec3 _1648 = _1612 * _1647;
                    float _1649 = 0.189999997615814208984375 * _1646;
                    vec3 _1650 = _1612 * _1649;
                    vec3 _1651 = _1617 * _1647;
                    vec3 _1652 = _1617 * _1649;
                    float _1654 = shadowTexel * (-0.75);
                    vec3 _1656 = (_1650 + _1651) + vec3(_1654, _1654, 0.0);
                    vec2 _1660 = vec2(float(_1591 - 2 * (_1591 / 2)), float(_1591 / 2)) + vec3(vec3(((_1102 * shadowAreas[_1591].x) + vec2(0.5)) + shadowAreas[_1591].yz, _1091).xy + (_1226 * shadowTexel), _1631).xy;
                    vec3 _1673 = (_1648 - _1652) + vec3(_1627, _1654, 0.0);
                    vec3 _1687 = (_1652 - _1648) + vec3(_1654, _1627, 0.0);
                    vec3 _1701 = (vec3(_1627, _1627, 0.0) - _1650) - _1651;
                    float _1714 = 2.5 * shadowTexel;
                    _1726 = clamp(((((((textureLod(shadowMap, vec3((_1660 + _1656.xy) * shadowSpace, _1631 + min(_1656.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1660 + _1673.xy) * shadowSpace, _1631 + min(_1673.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1660 + _1687.xy) * shadowSpace, _1631 + min(_1687.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1660 + _1701.xy) * shadowSpace, _1631 + min(_1701.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1714 / clamp(1.5 * _1643, shadowTexel * 0.3125, _1714), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _1726 = 1.0;
                }
                _1728 = mix(_1583, _1726, _1587);
            }
            else
            {
                _1728 = _1583;
            }
            _1730 = 1.0 - _1728;
            break;
        } while(false);
        float _1731 = 1.0 - _1730;
        bool _1738;
        if (softShadows != 0)
        {
            _1738 = _668 > 0.0;
        }
        else
        {
            _1738 = false;
        }
        float _1776;
        if (_1738)
        {
            float _1752 = (0.02999999932944774627685546875 * _668) + 0.0199999995529651641845703125;
            bool _1755 = abs(dFdx(_668)) < _1752;
            float _1760 = float(abs(dFdy(_668)) < _1752);
            float _1771 = 2.0;
            float _1772 = 1.0;
            _1776 = ((_1731 + (float(_1755) * (_1731 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_1731))))) + (_1760 * (_1731 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_1731))))) / ((_1755 ? 2.0 : 1.0) + _1760);
        }
        else
        {
            _1776 = _1731;
        }
        float _1819;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1819 = 1.0;
                break;
            }
            vec2 _1796 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1798 = abs(_1796 - vec2(0.5));
            _1819 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1796, 0.0).x, clamp((0.5 - max(_1798.x, _1798.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1821 = _1776 * _1819;
    }
    else
    {
        _1821 = 0.0;
    }
    float _1824 = 1.0 - pass_TEXCOORD2.x;
    float _1830;
    if (_1824 > 0.01200000010430812835693359375)
    {
        _1830 = _1824 * 1.14999997615814208984375;
    }
    else
    {
        _1830 = 0.0;
    }
    float _2051;
    vec3 _2052;
    if (_1830 > 0.0)
    {
        vec2 _1838 = (_366 + (vec2(0.37000000476837158203125, 0.709999978542327880859375) * _367)) * vec2(0.58823525905609130859375);
        vec2 _1842 = ((_371 + (vec2(0.589999973773956298828125, 0.23000000417232513427734375) * _373)) + vec2(0.800000011920928955078125)) * vec2(0.58823525905609130859375);
        vec4 _1844 = texture(texture3, _1838);
        vec4 _1846 = texture(texture3, _1842);
        float _1856 = 0.4199999868869781494140625 + ((mix(_1844.x, _1846.x, _364) - 0.4199999868869781494140625) * inversesqrt((_364 * _364) + (_446 * _446)));
        bool _1857 = _364 > 0.5;
        float _1944;
        if (_1857)
        {
            vec2 _1864 = dFdx(pass_TEXCOORD0.xz);
            vec2 _1865 = dFdy(pass_TEXCOORD0.xz);
            float _1866 = _1864.x;
            float _1867 = _1865.y;
            float _1869 = _1864.y;
            float _1870 = _1865.x;
            float _1872 = (_1866 * _1867) - (_1869 * _1870);
            vec2 _1881 = vec2((abs(_1872) > 9.9999999600419720025001879548654e-13) ? _1872 : 9.9999999600419720025001879548654e-13);
            vec2 _1882 = ((dFdx(_1842) * _1867) - (dFdy(_1842) * _1869)) / _1881;
            vec2 _1888 = ((dFdy(_1842) * _1866) - (dFdx(_1842) * _1870)) / _1881;
            _1944 = smoothstep(0.25, 0.75, (2.0 * abs((_1882.x * _1888.y) - (_1882.y * _1888.x))) / max(dot(_1882, _1882) + dot(_1888, _1888), 9.9999999747524270787835121154785e-07));
        }
        else
        {
            vec2 _1904 = dFdx(pass_TEXCOORD0.xz);
            vec2 _1905 = dFdy(pass_TEXCOORD0.xz);
            float _1906 = _1904.x;
            float _1907 = _1905.y;
            float _1909 = _1904.y;
            float _1910 = _1905.x;
            float _1912 = (_1906 * _1907) - (_1909 * _1910);
            vec2 _1921 = vec2((abs(_1912) > 9.9999999600419720025001879548654e-13) ? _1912 : 9.9999999600419720025001879548654e-13);
            vec2 _1922 = ((dFdx(_1838) * _1907) - (dFdy(_1838) * _1909)) / _1921;
            vec2 _1928 = ((dFdy(_1838) * _1906) - (dFdx(_1838) * _1910)) / _1921;
            _1944 = smoothstep(0.25, 0.75, (2.0 * abs((_1922.x * _1928.y) - (_1922.y * _1928.x))) / max(dot(_1922, _1922) + dot(_1928, _1928), 9.9999999747524270787835121154785e-07));
        }
        vec4 _1946 = mix(vec4(0.0, 0.60000002384185791015625, 0.5, 0.5), mix(_1844, _1846, vec4(float(_1857))), vec4(_1944));
        float _1967 = (_1830 * mix(1.0, 0.449999988079071044921875 + (1.2999999523162841796875 * texture(texture3, vec2((pass_TEXCOORD0.x * 0.800000011920928955078125) - (pass_TEXCOORD0.z * 0.60000002384185791015625), (pass_TEXCOORD0.x * 0.60000002384185791015625) + (pass_TEXCOORD0.z * 0.800000011920928955078125)) * 0.1369999945163726806640625).x), clamp(1.60000002384185791015625 - _1830, 0.0, 1.0))) + (0.0599999986588954925537109375 * clamp(_1830 * 2.0, 0.0, 1.0));
        float _1972 = max(length(dFdx(pass_TEXCOORD0.xz)), length(dFdy(pass_TEXCOORD0.xz)));
        float _1989 = _1946.y;
        float _1991 = clamp((_1967 - _1856) + 0.20000000298023223876953125, 0.0, 1.0) * mix(0.699999988079071044921875, 1.0, _1989);
        vec2 _1997 = ((_1946.zw * 2.0) - vec2(1.0)) * (1.0 - (_1991 * 0.4000000059604644775390625));
        vec3 _2014 = normalize(normalize(_333 + (vec3(_1997.x, 0.0, _1997.y) * 0.60000002384185791015625)) * (_342 ? (-1.0) : 1.0));
        vec3 _2019 = _2014 * _2014;
        _2051 = (smoothstep(_1856, _1856 + ((mix(0.2199999988079071044921875, 0.119999997317790985107421875, clamp(_1830, 0.0, 1.0)) + (0.4000000059604644775390625 * clamp(_1972 * 12.0, 0.0, 1.0))) * 2.0), _1967) * clamp((_1830 * 6.0) - 0.20000000298023223876953125, 0.0, 1.0)) * mix((_1989 > 0.1500000059604644775390625) ? 1.0 : 0.3499999940395355224609375, 1.0, clamp((_1991 * 2.0) + (_1972 * 300.0), 0.0, 1.0));
        _2052 = (((((ambientCube[int(_2014.x < 0.0)] * _2019.x) + (ambientCube[(_2014.y < 0.0) ? 3 : 2] * _2019.y)) + (ambientCube[(_2014.z < 0.0) ? 5 : 4] * _2019.z)).xyz * mix(0.550000011920928955078125, 1.0, _1991)) + (sunColor * (_1821 * clamp((dot(_2014, _1061) + 0.1500000059604644775390625) * 0.8695652484893798828125, 0.0, 1.0)))) * mix(0.4199999868869781494140625, 0.7200000286102294921875, _1991);
    }
    else
    {
        _2051 = 0.0;
        _2052 = vec3(0.0);
    }
    vec3 _2070;
    if (_680)
    {
        _2070 = vec3(0.0);
    }
    else
    {
        _2070 = exp((-(lookTakes + vec3(_1830 * 2.5))) * _946);
    }
    vec3 _2082 = mix(waterColor, vec3(0.36000001430511474609375, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(clamp(_1830, 0.0, 1.0) * 0.449999988079071044921875)) * (((ambientCube[2] * 1.0).xyz * 0.89999997615814208984375) + (sunColor * ((_1821 * clamp(_1061.y, 0.0, 1.0)) * 0.5)));
    float _2085 = 1.0 - _1058;
    vec3 _2670;
    if (_342)
    {
        _2670 = _2082 * _1058;
    }
    else
    {
        vec3 _2091 = reflect(_673, _636);
        _2091.y = (abs(_2091.y) + 0.004999999888241291046142578125) + ((2.5 * _656) * _656);
        vec3 _2099 = normalize(_2091);
        float _2103 = clamp((_656 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
        float _2105 = min(floor(_2103), 4.0);
        vec4 _2107;
        _2107 = vec4(0.0);
        vec4 _2108;
        int _2110 = 0;
        for (;;)
        {
            bool _2120;
            if (_2110 < 4)
            {
                _2120 = _2110 < roomCount;
            }
            else
            {
                _2120 = false;
            }
            if (_2120)
            {
                vec3 _2129 = roomHigh[_2110].xyz - pass_TEXCOORD0.xyz;
                vec3 _2130 = min(pass_TEXCOORD0.xyz - roomLow[_2110].xyz, _2129);
                float _2136 = min(_2130.x, min(_2130.y, _2130.z)) + 0.0500000007450580596923828125;
                float _2141 = clamp(_2136 * 2.857142925262451171875, 0.0, 1.0) + ((_2136 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
                if (_2141 <= 0.0)
                {
                    _2108 = _2107;
                    int _2111 = _2110 + 1;
                    _2107 = _2108;
                    _2110 = _2111;
                    continue;
                }
                float _2145 = _2099.x;
                float _2152;
                if (_2145 < 0.0)
                {
                    _2152 = min(_2145, -9.9999997473787516355514526367188e-06);
                }
                else
                {
                    _2152 = max(_2145, 9.9999997473787516355514526367188e-06);
                }
                float _2153 = _2099.y;
                float _2160;
                if (_2153 < 0.0)
                {
                    _2160 = min(_2153, -9.9999997473787516355514526367188e-06);
                }
                else
                {
                    _2160 = max(_2153, 9.9999997473787516355514526367188e-06);
                }
                float _2161 = _2099.z;
                float _2168;
                if (_2161 < 0.0)
                {
                    _2168 = min(_2161, -9.9999997473787516355514526367188e-06);
                }
                else
                {
                    _2168 = max(_2161, 9.9999997473787516355514526367188e-06);
                }
                vec3 _2169 = vec3(_2152, _2160, _2168);
                vec3 _2173 = max((roomLow[_2110].xyz - pass_TEXCOORD0.xyz) / _2169, _2129 / _2169);
                vec3 _2186 = normalize((pass_TEXCOORD0.xyz + (_2169 * max(min(_2173.x, min(_2173.y, _2173.z)), 0.0))) - roomPlace[_2110].xyz);
                float _2188 = exp2(-_2105);
                vec2 _2191 = vec2(2.0, reflectionRows);
                float _2194 = reflectionSize * _2188;
                vec3 _2204 = _2186 / vec3((abs(_2186.x) + abs(_2186.y)) + abs(_2186.z));
                vec2 _2211 = vec2((_2204.x < 0.0) ? (-1.0) : 1.0, (_2204.z < 0.0) ? (-1.0) : 1.0);
                bool _2213 = _2204.y >= 0.0;
                vec2 _2222;
                if (_2213)
                {
                    _2222 = _2204.xz;
                }
                else
                {
                    _2222 = (vec2(1.0) - abs(_2204.zx)) * _2211;
                }
                float _2232 = float(_2110);
                float _2243 = exp2((-1.0) - _2105);
                float _2244 = reflectionSize * _2243;
                vec2 _2253;
                if (_2213)
                {
                    _2253 = _2204.xz;
                }
                else
                {
                    _2253 = (vec2(1.0) - abs(_2204.zx)) * _2211;
                }
                _2108 = _2107 + (vec4(mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _2188), _2232) + ((((((_2222 * 0.5) + vec2(0.5)) * (_2194 - 2.0)) + vec2(1.0)) / vec2(_2194)) * _2188)) / _2191, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _2243), _2232) + ((((((_2253 * 0.5) + vec2(0.5)) * (_2244 - 2.0)) + vec2(1.0)) / vec2(_2244)) * _2243)) / _2191, 0.0).xyz, vec3(_2103 - _2105)), 1.0) * _2141);
                int _2111 = _2110 + 1;
                _2107 = _2108;
                _2110 = _2111;
                continue;
            }
            else
            {
                break;
            }
        }
        vec4 _2295;
        if (_2107.w > 0.0)
        {
            _2295 = vec4(_2107.xyz / vec3(_2107.w), clamp(_2107.w * 4.0, 0.0, 1.0));
        }
        else
        {
            _2295 = vec4(0.0);
        }
        float _2296 = _656 * _656;
        vec3 _2299 = normalize(_2099 + vec3(0.0, _2296, 0.0));
        bool _2309;
        if (skyRow >= 0)
        {
            _2309 = bakedRange <= 0.0;
        }
        else
        {
            _2309 = false;
        }
        vec3 _2457;
        if (_2309)
        {
            float _2316 = clamp(((_656 * 0.5) - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
            float _2318 = min(floor(_2316), 4.0);
            float _2320 = exp2(-_2318);
            vec2 _2323 = vec2(2.0, reflectionRows);
            float _2326 = reflectionSize * _2320;
            vec3 _2336 = _2299 / vec3((abs(_2299.x) + abs(_2299.y)) + abs(_2299.z));
            vec2 _2343 = vec2((_2336.x < 0.0) ? (-1.0) : 1.0, (_2336.z < 0.0) ? (-1.0) : 1.0);
            bool _2345 = _2336.y >= 0.0;
            vec2 _2354;
            if (_2345)
            {
                _2354 = _2336.xz;
            }
            else
            {
                _2354 = (vec2(1.0) - abs(_2336.zx)) * _2343;
            }
            float _2364 = float(skyRow);
            float _2375 = exp2((-1.0) - _2318);
            float _2376 = reflectionSize * _2375;
            vec2 _2385;
            if (_2345)
            {
                _2385 = _2336.xz;
            }
            else
            {
                _2385 = (vec2(1.0) - abs(_2336.zx)) * _2343;
            }
            _2457 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _2320), _2364) + ((((((_2354 * 0.5) + vec2(0.5)) * (_2326 - 2.0)) + vec2(1.0)) / vec2(_2326)) * _2320)) / _2323, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _2375), _2364) + ((((((_2385 * 0.5) + vec2(0.5)) * (_2376 - 2.0)) + vec2(1.0)) / vec2(_2376)) * _2375)) / _2323, 0.0).xyz, vec3(_2316 - _2318));
        }
        else
        {
            vec3 _2456;
            do
            {
                if (bakedRange > 0.0)
                {
                    vec3 _2414 = _2299 * _2299;
                    _2456 = (((ambientCube[int(_2299.x < 0.0)] * _2414.x) + (ambientCube[(_2299.y < 0.0) ? 3 : 2] * _2414.y)) + (ambientCube[(_2299.z < 0.0) ? 5 : 4] * _2414.z)).xyz;
                    break;
                }
                float _2443 = _2299.y;
                float _2448 = 0.25 * _2296;
                _2456 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_2443, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _2448, 0.0199999995529651641845703125 + _2448, _2443)));
                break;
            } while(false);
            _2457 = _2456;
        }
        vec3 _2461 = mix(_2457, _2295.xyz, vec3(_2295.w));
        vec3 _2668;
        if (_683)
        {
            vec3 _2464 = vec3(0.0, -0.00999999977648258209228515625, 0.0);
            vec3 _2465 = vec3(0.0, 0.00999999977648258209228515625, 0.0);
            vec3 _2467 = pass_TEXCOORD0.xyz + vec3(_671.x ? vec3(0.0, -0.00999999977648258209228515625, 0.0).x : vec3(0.0, 0.00999999977648258209228515625, 0.0).x, _671.y ? vec3(0.0, -0.00999999977648258209228515625, 0.0).y : vec3(0.0, 0.00999999977648258209228515625, 0.0).y, _671.z ? vec3(0.0, -0.00999999977648258209228515625, 0.0).z : vec3(0.0, 0.00999999977648258209228515625, 0.0).z);
            float _2469 = (0.60000002384185791015625 * _668) + 4.0;
            float _2471 = 0.1500000059604644775390625 + (0.0199999995529651641845703125 * _668);
            vec2 _2624;
            bool _2625;
            do
            {
                float _2476;
                float _2481;
                vec2 _2619;
                bool _2620;
                vec2 _2621;
                bool _2622;
                float _2475 = _668;
                int _2478 = 1;
                float _2480 = 0.0;
                for (;;)
                {
                    if (_2478 <= 14)
                    {
                        float _2486 = float(_2478) * 0.071428574621677398681640625;
                        _2481 = (_2469 * _2486) * sqrt(_2486);
                        vec4 _2495 = toClip * vec4(_2467 + (_2099 * _2481), 1.0);
                        _2476 = max(_2495.w, 0.00999999977648258209228515625);
                        vec2 _2509 = vec3(gl_FragCoord.xy + (((_2495.xy / vec2(_2476)) - _670) * sceneSpan.zw), _2476).xy;
                        bool _2520;
                        if (all(greaterThan(_2509, sceneEnds.xy)))
                        {
                            _2520 = all(lessThan(_2509, sceneEnds.zw));
                        }
                        else
                        {
                            _2520 = false;
                        }
                        if (!_2520)
                        {
                            _2619 = _279;
                            _2620 = _277;
                            _2621 = gl_FragCoord.xy;
                            _2622 = false;
                            break;
                        }
                        float _2539 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_2509 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                        bool _2544;
                        if (_2539 < _2476)
                        {
                            _2544 = _2539 > 0.0;
                        }
                        else
                        {
                            _2544 = false;
                        }
                        bool _2550;
                        if (_2544)
                        {
                            _2550 = _2539 > (min(_2476, _2475) - _2471);
                        }
                        else
                        {
                            _2550 = false;
                        }
                        if (_2550)
                        {
                            float _2557;
                            _2557 = _2481;
                            float _2555;
                            float _2558;
                            float _2554 = _2480;
                            int _2559 = 0;
                            for (; _2559 < 4; _2554 = _2555, _2557 = _2558, _2559++)
                            {
                                float _2565 = 0.5 * (_2554 + _2557);
                                vec4 _2572 = toClip * vec4(_2467 + (_2099 * _2565), 1.0);
                                float _2574 = max(_2572.w, 0.00999999977648258209228515625);
                                float _2594 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_2572.xy / vec2(_2574)) - _670) * sceneSpan.zw), _2574).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                                bool _2599;
                                if (_2594 < _2574)
                                {
                                    _2599 = _2594 > 0.0;
                                }
                                else
                                {
                                    _2599 = false;
                                }
                                _2558 = _2599 ? _2565 : _2557;
                                _2555 = _2599 ? _2554 : _2565;
                            }
                            vec4 _2606 = toClip * vec4(_2467 + (_2099 * _2557), 1.0);
                            float _2608 = max(_2606.w, 0.00999999977648258209228515625);
                            vec2 _2618 = vec3(gl_FragCoord.xy + (((_2606.xy / vec2(_2608)) - _670) * sceneSpan.zw), _2608).xy;
                            _2619 = _2618;
                            _2620 = true;
                            _2621 = _2618;
                            _2622 = true;
                            break;
                        }
                        _2475 = _2476;
                        _2478++;
                        _2480 = _2481;
                        continue;
                    }
                    else
                    {
                        _2619 = _279;
                        _2620 = _277;
                        _2621 = gl_FragCoord.xy;
                        _2622 = false;
                        break;
                    }
                }
                if (_2622)
                {
                    _2624 = _2619;
                    _2625 = _2620;
                    break;
                }
                _2624 = _2621;
                _2625 = _2622;
                break;
            } while(false);
            vec3 _2667;
            if (_2625)
            {
                vec2 _2639 = min(_2624 - sceneEnds.xy, sceneEnds.zw - _2624) / abs(sceneSpan.zw);
                vec3 _2647 = textureLod(texture0, clamp(_2624, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
                _2667 = mix(_2461, mix(_2647 * vec3(0.077399380505084991455078125), pow(max((_2647 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _2647)) / vec3(max(exposure, 9.9999997473787516355514526367188e-05)), vec3(clamp(min(_2639.x, _2639.y) * 8.0, 0.0, 1.0)));
            }
            else
            {
                _2667 = _2461;
            }
            _2668 = _2667;
        }
        else
        {
            _2668 = _2461;
        }
        _2670 = _2668 * _1058;
    }
    float _2673 = clamp(dot(_636, _1061), 0.0, 1.0);
    vec3 _2675 = normalize(_1061 + _332);
    float _2677 = clamp(dot(_636, _2675), 0.0, 1.0);
    float _2680 = _656 * _656;
    float _2681 = _2680 * _2680;
    float _2685 = (((_2677 * _2681) - _2677) * _2677) + 1.0;
    float _2687 = _2680 / clamp(_2680, 0.0, 1.0);
    float _2693 = 1.0 - _2681;
    float _2696 = sqrt(((_658 * _658) * _2693) + _2681);
    vec3 _2717;
    _2717 = vec3(0.0);
    vec3 _2718;
    int _2720 = 0;
    for (;;)
    {
        bool _2730;
        if (_2720 < 32)
        {
            _2730 = _2720 < lightCount;
        }
        else
        {
            _2730 = false;
        }
        if (_2730)
        {
            int _2742 = int(lightColor[_2720].w);
            int _2743 = _2742 & 3;
            int _2746 = ((_2742 >> 2) & 15) - 1;
            vec3 _3061;
            do
            {
                if (_2743 == 2)
                {
                    vec3 _2869;
                    do
                    {
                        vec3 _2761 = lightPlace[_2720].xyz - pass_TEXCOORD0.xyz;
                        float _2762 = dot(_2761, lightAim[_2720].xyz);
                        float _2764 = dot(_2761, _2761);
                        bool _2770;
                        if ((-_2762) > 0.0)
                        {
                            _2770 = _2764 > (lightPlace[_2720].w * lightPlace[_2720].w);
                        }
                        else
                        {
                            _2770 = true;
                        }
                        if (_2770)
                        {
                            _2869 = vec3(0.0);
                            break;
                        }
                        vec3 _2777 = normalize(cross(lightAim[_2720].xyz, lightSide[_2720].xyz)) * lightSide[_2720].w;
                        float _2779 = _2764 / (lightPlace[_2720].w * lightPlace[_2720].w);
                        float _2782 = clamp(1.0 - (_2779 * _2779), 0.0, 1.0);
                        vec3 _2786 = reflect(_673, _636);
                        float _2787 = dot(_2786, lightAim[_2720].xyz);
                        float _2794;
                        if (_2787 < (-0.001000000047497451305389404296875))
                        {
                            _2794 = _2762 / _2787;
                        }
                        else
                        {
                            _2794 = sqrt(_2764);
                        }
                        vec3 _2797 = (pass_TEXCOORD0.xyz + (_2786 * _2794)) - lightPlace[_2720].xyz;
                        vec3 _2812 = ((lightPlace[_2720].xyz + (lightSide[_2720].xyz * clamp(dot(_2797, lightSide[_2720].xyz) / max(dot(lightSide[_2720].xyz, lightSide[_2720].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_2777 * clamp(dot(_2797, _2777) / max(dot(_2777, _2777), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0.xyz;
                        float _2814 = max(length(_2812), 0.001000000047497451305389404296875);
                        vec3 _2816 = vec3(_2814);
                        vec3 _2824 = _2812 / _2816;
                        float _2831 = clamp(dot(_636, _2824), 0.0, 1.0);
                        vec3 _2833 = normalize(_2824 + _332);
                        float _2835 = clamp(dot(_636, _2833), 0.0, 1.0);
                        float _2841 = (((_2835 * _2681) - _2835) * _2835) + 1.0;
                        float _2844 = _2680 / clamp(_2680 + clamp((sqrt((4.0 * length(lightSide[_2720].xyz)) * lightSide[_2720].w) * 0.25) / _2814, 0.0, 1.0), 0.0, 1.0);
                        _2869 = (((((lightColor[_2720].xyz * clamp(dot((-_2812) / _2816, lightAim[_2720].xyz), 0.0, 1.0)) / vec3(max(_2814 * _2814, 0.00999999977648258209228515625))) * _2831) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_332, _2833), 0.0, 1.0), 5.0))) * min((((_2681 / (_2841 * _2841)) * _2844) * _2844) * (0.5 / max((_2831 * _2696) + (_658 * sqrt(((_2831 * _2831) * _2693) + _2681)), 9.9999997473787516355514526367188e-05)), 64.0))) * _2782) * _2782;
                        break;
                    } while(false);
                    _3061 = _2869;
                    break;
                }
                vec3 _2870 = lightPlace[_2720].xyz - pass_TEXCOORD0.xyz;
                float _2871 = dot(_2870, _2870);
                bool _2872 = _2743 == 3;
                float _2879;
                if (_2872)
                {
                    _2879 = max(length(lightSide[_2720].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _2879 = 0.0;
                }
                float _2880 = lightPlace[_2720].w + _2879;
                if (_2871 > (_2880 * _2880))
                {
                    _3061 = vec3(0.0);
                    break;
                }
                vec3 _2885 = reflect(_673, _636);
                vec3 _2932;
                float _2933;
                vec3 _2934;
                if (_2872)
                {
                    vec3 _2890 = lightSide[_2720].xyz / vec3(_2879);
                    float _2891 = dot(_2870, _2890);
                    float _2898 = max(sqrt(max(_2871 - (_2891 * _2891), 0.0)), max(lightAim[_2720].w, 0.0500000007450580596923828125));
                    vec3 _2902 = lightPlace[_2720].xyz + (_2890 * clamp(-_2891, -_2879, _2879));
                    vec3 _2903 = _2902 - pass_TEXCOORD0.xyz;
                    float _2919 = dot(lightSide[_2720].xyz, _2885);
                    _2932 = lightPlace[_2720].xyz + (lightSide[_2720].xyz * clamp(((dot(_2885, _2870) * _2919) - dot(_2870, lightSide[_2720].xyz)) / max(dot(lightSide[_2720].xyz, lightSide[_2720].xyz) - (_2919 * _2919), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _2933 = ((atan((_2879 + _2891) / _2898) + atan((_2879 - _2891) / _2898)) / ((2.0 * _2879) * _2898)) * max(dot(_2903, _2903), max(lightAim[_2720].w * lightAim[_2720].w, 0.00999999977648258209228515625));
                    _2934 = _2902;
                }
                else
                {
                    _2932 = lightPlace[_2720].xyz;
                    _2933 = 1.0;
                    _2934 = lightPlace[_2720].xyz;
                }
                vec3 _2935 = _2934 - pass_TEXCOORD0.xyz;
                float _2936 = dot(_2935, _2935);
                float _2938 = _2936 / (lightPlace[_2720].w * lightPlace[_2720].w);
                float _2941 = clamp(1.0 - (_2938 * _2938), 0.0, 1.0);
                vec3 _2948 = (lightColor[_2720].xyz * ((_2941 * _2941) / max(_2936, max(lightAim[_2720].w * lightAim[_2720].w, 0.00999999977648258209228515625)))) * _2933;
                vec3 _2951 = _2935 * inversesqrt(max(_2936, 9.9999999747524270787835121154785e-07));
                vec3 _2964;
                if (_2743 == 1)
                {
                    float _2961 = clamp((dot(-_2951, lightAim[_2720].xyz) - lightSide[_2720].x) * lightSide[_2720].y, 0.0, 1.0);
                    _2964 = _2948 * (_2961 * _2961);
                }
                else
                {
                    _2964 = _2948;
                }
                bool _2969;
                if (lightAim[_2720].w <= 0.0)
                {
                    _2969 = _2743 != 3;
                }
                else
                {
                    _2969 = false;
                }
                if (_2969)
                {
                    float _2973 = clamp(dot(_636, _2951), 0.0, 1.0);
                    vec3 _2975 = normalize(_2951 + _332);
                    float _2977 = clamp(dot(_636, _2975), 0.0, 1.0);
                    float _2983 = (((_2977 * _2681) - _2977) * _2977) + 1.0;
                    _3061 = (_2964 * _2973) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_332, _2975), 0.0, 1.0), 5.0))) * min((((_2681 / (_2983 * _2983)) * _2687) * _2687) * (0.5 / max((_2973 * _2696) + (_658 * sqrt(((_2973 * _2973) * _2693) + _2681)), 9.9999997473787516355514526367188e-05)), 64.0));
                    break;
                }
                vec3 _3006 = _2932 - pass_TEXCOORD0.xyz;
                vec3 _3009 = (_2885 * dot(_3006, _2885)) - _3006;
                vec3 _3016 = _3006 + (_3009 * clamp(lightAim[_2720].w * inversesqrt(max(dot(_3009, _3009), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _3018 = max(length(_3016), 0.001000000047497451305389404296875);
                vec3 _3020 = _3016 / vec3(_3018);
                float _3025 = clamp(dot(_636, _3020), 0.0, 1.0);
                vec3 _3027 = normalize(_3020 + _332);
                float _3029 = clamp(dot(_636, _3027), 0.0, 1.0);
                float _3035 = (((_3029 * _2681) - _3029) * _3029) + 1.0;
                float _3038 = _2680 / clamp(_2680 + clamp((lightAim[_2720].w * 0.5) / _3018, 0.0, 1.0), 0.0, 1.0);
                _3061 = (_2964 * _3025) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_332, _3027), 0.0, 1.0), 5.0))) * min((((_2681 / (_3035 * _3035)) * _3038) * _3038) * (0.5 / max((_3025 * _2696) + (_658 * sqrt(((_3025 * _3025) * _2693) + _2681)), 9.9999997473787516355514526367188e-05)), 64.0));
                break;
            } while(false);
            bool _3067;
            if (_2746 >= 0)
            {
                _3067 = any(greaterThan(_3061, vec3(0.00200000009499490261077880859375)));
            }
            else
            {
                _3067 = false;
            }
            vec3 _3249;
            if (_3067)
            {
                float _3247;
                do
                {
                    vec3 _3074 = pass_TEXCOORD0.xyz - lightPlace[_2720].xyz;
                    float _3083 = ((2.0 * lightShadowPlace[_2746].w) * length(_3074)) / (lightShadowPlace[_2746].z / lightShadowTexel);
                    vec3 _3093 = _3074 + ((_636 * _3083) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_636, -normalize(_3074)), 0.0, 1.0)))));
                    bool _3099;
                    if (_2743 != 0)
                    {
                        _3099 = _2743 == 3;
                    }
                    else
                    {
                        _3099 = true;
                    }
                    vec3 _3177;
                    vec2 _3178;
                    if (_3099)
                    {
                        int _3156;
                        vec3 _3157;
                        do
                        {
                            vec3 _3105 = abs(_3093);
                            float _3106 = _3105.x;
                            float _3107 = _3105.y;
                            bool _3113;
                            if (_3106 >= _3107)
                            {
                                _3113 = _3106 >= _3105.z;
                            }
                            else
                            {
                                _3113 = false;
                            }
                            if (_3113)
                            {
                                bool _3117 = _3093.x > 0.0;
                                float _3125;
                                if (_3117)
                                {
                                    _3125 = _3093.z;
                                }
                                else
                                {
                                    _3125 = -_3093.z;
                                }
                                _3156 = _3117 ? 0 : 1;
                                _3157 = vec3(_3125, _3093.y, _3106);
                                break;
                            }
                            float _3128 = _3105.z;
                            if (_3107 >= _3128)
                            {
                                bool _3133 = _3093.y > 0.0;
                                float _3141;
                                if (_3133)
                                {
                                    _3141 = _3093.x;
                                }
                                else
                                {
                                    _3141 = -_3093.x;
                                }
                                _3156 = _3133 ? 2 : 3;
                                _3157 = vec3(_3141, _3093.z, _3107);
                                break;
                            }
                            bool _3145 = _3093.z > 0.0;
                            float _3153;
                            if (_3145)
                            {
                                _3153 = -_3093.x;
                            }
                            else
                            {
                                _3153 = _3093.x;
                            }
                            _3156 = _3145 ? 4 : 5;
                            _3157 = vec3(_3153, _3093.y, _3128);
                            break;
                        } while(false);
                        _3177 = _3157;
                        _3178 = lightShadowPlace[_2746].xy + (vec2(float(_3156 - 3 * (_3156 / 3)), float(_3156 / 3)) * lightShadowPlace[_2746].z);
                    }
                    else
                    {
                        bvec3 _3168 = bvec3(abs(lightAim[_2720].y) > 0.9900000095367431640625);
                        vec3 _3171 = normalize(cross(lightAim[_2720].xyz, vec3(_3168.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _3168.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _3168.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _3177 = vec3(dot(_3093, _3171), dot(_3093, cross(_3171, lightAim[_2720].xyz)), dot(_3093, lightAim[_2720].xyz));
                        _3178 = lightShadowPlace[_2746].xy;
                    }
                    if (_3177.z <= 0.0500000007450580596923828125)
                    {
                        _3247 = 1.0;
                        break;
                    }
                    vec2 _3188 = ((_3177.xy / vec2(_3177.z * lightShadowPlace[_2746].w)) * 0.5) + vec2(0.5);
                    bool _3196;
                    if (!any(lessThan(_3188, vec2(0.0))))
                    {
                        _3196 = any(greaterThan(_3188, vec2(1.0)));
                    }
                    else
                    {
                        _3196 = true;
                    }
                    if (_3196)
                    {
                        _3247 = 1.0;
                        break;
                    }
                    float _3206 = (lightPlace[_2720].w / (lightPlace[_2720].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_3177.z - (_3083 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _3207 = vec2(lightShadowTexel);
                    vec2 _3208 = _3178 + _3207;
                    vec2 _3211 = (_3178 + vec2(lightShadowPlace[_2746].z)) - _3207;
                    vec2 _3213 = _3178 + (_3188 * lightShadowPlace[_2746].z);
                    float _3214 = lightShadowTexel * 1.7000000476837158203125;
                    float _3222;
                    _3222 = textureLod(lightShadowMap, vec3(clamp(_3213, _3208, _3211), _3206), 0.0) * 1.5;
                    for (int _3225 = 0; _3225 < 8; )
                    {
                        float _3231 = (float(_3225) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _3222 += textureLod(lightShadowMap, vec3(clamp(_3213 + ((vec2(cos(_3231), sin(_3231)) * (((_3225 - 2 * (_3225 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _3214), _3208, _3211), _3206), 0.0);
                        _3225++;
                        continue;
                    }
                    _3247 = _3222 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _3249 = _3061 * _3247;
            }
            else
            {
                _3249 = _3061;
            }
            _2718 = _2717 + _3249;
            _2717 = _2718;
            _2720++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _3256 = (_2070 * _2085) * (1.0 - _2051);
    vec3 _3258 = max(vec3(1.0) - _3256, vec3(0.001000000047497451305389404296875));
    vec3 _3262 = (mix((((_2082 * (vec3(1.0) - _2070)) * _2085) + _2670) + ((((sunColor * _2673) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_332, _2675), 0.0, 1.0), 5.0))) * min((((_2681 / (_2685 * _2685)) * _2687) * _2687) * (0.5 / max((_2673 * _2696) + (_658 * sqrt(((_2673 * _2673) * _2693) + _2681)), 9.9999997473787516355514526367188e-05)), 64.0))) * _1821) + _2717), _2052, vec3(_2051)) / _3258) * exposure;
    vec3 _3333;
    do
    {
        if (airHides.y <= 0.0)
        {
            _3333 = _3262;
            break;
        }
        vec3 _3270 = pass_TEXCOORD0.xyz - viewPos;
        float _3272 = max(length(_3270), 0.001000000047497451305389404296875);
        float _3274 = dot(_3270, sunDirection) / _3272;
        float _3277 = airAhead * airAhead;
        float _3283 = inversesqrt(max((1.0 + _3277) - ((2.0 * airAhead) * _3274), 9.9999997473787516355514526367188e-05));
        float _3310 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _3313 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _3314 = _3313 - _3310;
        float _3328;
        if (abs(_3314) > 0.001000000047497451305389404296875)
        {
            _3328 = (exp(-_3310) - exp(-_3313)) / _3314;
        }
        else
        {
            _3328 = exp(-_3310);
        }
        _3333 = mix(((airEven * (1.0 + (_3274 * _3274))) + (airForward * ((((1.0 - _3277) * _3283) * _3283) * _3283))) + airAround, _3262, exp((-airHides) * (_3272 * _3328)));
        break;
    } while(false);
    vec3 _3371;
    if (isUnbounded != 0)
    {
        _3371 = _3333;
    }
    else
    {
        vec3 _3370;
        do
        {
            float _3346 = max(_3333.x, max(_3333.y, _3333.z));
            if (_3346 < 0.7599999904632568359375)
            {
                _3370 = _3333;
                break;
            }
            float _3352 = 1.0 - (0.0576000027358531951904296875 / (_3346 + (-0.519999980926513671875)));
            _3370 = mix(mix(vec3(_3352), (_3333 * _3352) / vec3(_3346), vec3(1.0 / ((0.1500000059604644775390625 * (_3346 - _3352)) + 1.0))), mix(_3333, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3333, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3333)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _3371 = _3370;
    }
    bool _3376;
    vec3 _3394;
    do
    {
        _3376 = mistAhead.w <= 0.0;
        if (_3376)
        {
            _3394 = viewPos;
            break;
        }
        vec3 _3381 = pass_TEXCOORD0.xyz - mistEye;
        _3394 = mistEye + (_3381 * min(1.0 / max(dot(_3381, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _3464;
    do
    {
        if (fogThickness <= 0.0)
        {
            _3464 = _3371;
            break;
        }
        vec3 _3402 = pass_TEXCOORD0.xyz - _3394;
        float _3407 = sqrt(dot(_3402, _3402) * dot(sunDirection.xz, sunDirection.xz));
        float _3416;
        if (_3407 > 9.9999997473787516355514526367188e-05)
        {
            _3416 = clamp(dot(_3402.xz, sunDirection.xz) / _3407, 0.0, 1.0);
        }
        else
        {
            _3416 = 0.0;
        }
        float _3441 = max((_3394.y - fogFloor) * fogThinning, -4.0);
        float _3444 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _3445 = _3444 - _3441;
        float _3459;
        if (abs(_3445) > 0.001000000047497451305389404296875)
        {
            _3459 = (exp(-_3441) - exp(-_3444)) / _3445;
        }
        else
        {
            _3459 = exp(-_3441);
        }
        _3464 = mix(mix(fogColor, fogSunColor, vec3(_3416)) + (fogGlow * pow(clamp(dot(normalize(_3402), sunDirection), 0.0, 1.0), 12.0)), _3371, vec3(exp(((-fogThickness) * length(_3402)) * _3459)));
        break;
    } while(false);
    vec3 _3598;
    do
    {
        if (_3376)
        {
            _3598 = _3464;
            break;
        }
        vec3 _3471 = pass_TEXCOORD0.xyz - mistEye;
        float _3475 = dot(_3471, mistAhead.xyz);
        vec2 _3489 = vec2(0.5) + ((vec2(dot(_3471, mistAcross.xyz), dot(_3471, mistUpward.xyz)) * 0.5) / vec2(max(_3475, 9.9999997473787516355514526367188e-05)));
        float _3497 = sqrt(clamp(_3475 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _3500 = floor(_3497 + (-0.5));
        float _3501 = (_3497 - 1.0) - _3500;
        float _3502 = _3500 - 1.0;
        vec4 _3527;
        do
        {
            if (_3502 < 0.0)
            {
                _3527 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3517 = mistTile.xy * 0.5;
            _3527 = textureLod(mistMap, (vec2(_3502 - mistTile.z * trunc(_3502 / mistTile.z), floor(_3502 / mistTile.z)) + clamp(_3489, _3517, vec2(1.0) - _3517)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3528 = 0.5 - _3501;
        float _3534 = min(_3500 + 1.0, mistUpward.w - 1.0);
        vec4 _3559;
        do
        {
            if (_3534 < 0.0)
            {
                _3559 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3549 = mistTile.xy * 0.5;
            _3559 = textureLod(mistMap, (vec2(_3534 - mistTile.z * trunc(_3534 / mistTile.z), floor(_3534 / mistTile.z)) + clamp(_3489, _3549, vec2(1.0) - _3549)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3560 = 0.5 + _3501;
        vec4 _3588;
        do
        {
            if (_3500 < 0.0)
            {
                _3588 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3578 = mistTile.xy * 0.5;
            _3588 = textureLod(mistMap, (vec2(_3500 - mistTile.z * trunc(_3500 / mistTile.z), floor(_3500 / mistTile.z)) + clamp(_3489, _3578, vec2(1.0) - _3578)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _3593 = ((_3527 * ((0.5 * _3528) * _3528)) + (_3588 * (0.75 - (_3501 * _3501)))) + (_3559 * ((0.5 * _3560) * _3560));
        _3598 = (_3464 * _3593.w) + _3593.xyz;
        break;
    } while(false);
    vec3 _3613 = textureLod(texture0, clamp(vec2(_1042.x ? gl_FragCoord.xy.x : _984.x, _1042.y ? gl_FragCoord.xy.y : _984.y), sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
    finalColor = vec4(max((pow(max((_3598 * _3258) + (mix(_3613 * vec3(0.077399380505084991455078125), pow(max((_3613 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _3613)) * _3256), vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), clamp(pass_TEXCOORD0.w * 249.9999847412109375, 0.0, 1.0));
}
