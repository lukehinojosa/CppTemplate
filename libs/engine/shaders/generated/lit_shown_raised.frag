// Made from lit_shown_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. 0927e1811add10cd
#if defined(GL_EXT_control_flow_attributes)
#extension GL_EXT_control_flow_attributes : require
#define SPIRV_CROSS_FLATTEN [[flatten]]
#define SPIRV_CROSS_BRANCH [[dont_flatten]]
#define SPIRV_CROSS_UNROLL [[unroll]]
#define SPIRV_CROSS_LOOP [[dont_unroll]]
#else
#define SPIRV_CROSS_FLATTEN
#define SPIRV_CROSS_BRANCH
#define SPIRV_CROSS_UNROLL
#define SPIRV_CROSS_LOOP
#endif

const vec3 _206[8] = vec3[](vec3(0.20000000298023223876953125, 0.4199999868869781494140625, 0.949999988079071044921875), vec3(0.1500000059604644775390625, 0.75, 0.89999997615814208984375), vec3(0.1500000059604644775390625, 0.7200000286102294921875, 0.4199999868869781494140625), vec3(0.62000000476837158203125, 0.800000011920928955078125, 0.20000000298023223876953125), vec3(0.959999978542327880859375, 0.819999992847442626953125, 0.180000007152557373046875), vec3(0.959999978542327880859375, 0.550000011920928955078125, 0.14000000059604644775390625), vec3(0.89999997615814208984375, 0.23999999463558197021484375, 0.20000000298023223876953125), vec3(0.800000011920928955078125, 0.25, 0.699999988079071044921875));

uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
uniform vec4 surfaceRaise;
uniform vec4 surfaceBend;
uniform vec4 surfaceDetail;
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
uniform int shownPart;
uniform vec3 shownPad;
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

uniform sampler2D texture1;
uniform sampler2D texture0;
uniform sampler2D texture3;
uniform sampler2D texture2;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec3 pass_TEXCOORD6;
in vec2 pass_TEXCOORD8;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _254;
    vec2 _217 = dFdx(pass_TEXCOORD1);
    vec2 _218 = dFdy(pass_TEXCOORD1);
    float _221 = _217.x;
    float _222 = _218.y;
    float _224 = _217.y;
    float _225 = _218.x;
    float _230 = max(sqrt(abs((_221 * _222) - (_224 * _225))), 9.9999999392252902907785028219223e-09);
    float _235 = max(log2(_230 * surfaceRaise.w), 0.0);
    vec2 _242 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_230 * 1.5)))));
    float _247 = fract(52.98291778564453125 * fract(dot(_242 - vec2(4096.0) * trunc(_242 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _251 = floor(max(_235 - 0.5, 0.0) + _247);
    float _523;
    vec2 _524;
    do
    {
        _254 = normalize(pass_TEXCOORD3);
        float _255 = length(pass_TEXCOORD6);
        float _260 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _255);
        vec3 _262 = pass_TEXCOORD6 / vec3(_255);
        float _263 = dot(_262, _254);
        float _264 = max(_263, 0.119999997317790985107421875);
        if (_260 <= 0.0)
        {
            _523 = gl_FragCoord.z;
            _524 = pass_TEXCOORD1;
            break;
        }
        vec3 _268 = dFdx(pass_TEXCOORD0);
        vec3 _269 = dFdy(pass_TEXCOORD0);
        float _272 = surfaceRaise.x * _260;
        vec3 _276 = (_262 - (_254 * _263)) * (_272 / _264);
        float _277 = dot(_268, _268);
        float _278 = dot(_268, _269);
        float _279 = dot(_269, _269);
        float _283 = max((_277 * _279) - (_278 * _278), 1.0000000031710768509710513471353e-30);
        float _284 = dot(_276, _268);
        float _286 = dot(_276, _269);
        vec2 _296 = (_217 * (((_279 * _284) - (_278 * _286)) / _283)) + (_218 * (((_277 * _286) - (_278 * _284)) / _283));
        vec2 _303 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _308 = dot(_303, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _313 = dot(vec2(-_303.y, _303.x), pass_TEXCOORD0.xz);
        vec3 _335 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _308) + (0.100000001490116119384765625 * _313))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _308) - (0.23000000417232513427734375 * _313)) + 1.7000000476837158203125)))));
        vec3 _338 = _335 - (_254 * dot(_335, _254));
        float _339 = dot(_338, _268);
        float _341 = dot(_338, _269);
        vec2 _352 = ((_217 * (((_279 * _339) - (_278 * _341)) / _283)) + (_218 * (((_277 * _341) - (_278 * _339)) / _283))) * _260;
        float _369 = floor(max((0.5 * (max(log2(max(min(length(_217), length(_218)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _235)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _247);
        int _376 = int(max(surfaceBend.w * clamp(2.0 / _255, 0.0, 1.0), 3.0));
        float _381 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _254)) / max(_272, 9.9999997473787516355514526367188e-06), 1.0);
        float _382 = length(_296);
        float _388 = 24.0 / max((_382 + (2.0 * length(_352))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _392 = ((_382 * surfaceDetail.w) / exp2(_369)) * 1.39999997615814208984375;
        float _397 = 0.5 * float((_376 - 1) * (_376 + 2));
        float _402;
        _402 = _381;
        float _400;
        float _404;
        int _406;
        float _408;
        float _465;
        float _466;
        float _467;
        float _399 = _397;
        float _403 = _381;
        int _405 = 0;
        float _407 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_405 < _376)
            {
                vec4 _424 = textureLod(texture1, ((pass_TEXCOORD1 + (_296 * _403)) - ((_352 * _403) * _403)) / vec2(surfaceDetail.y), _369);
                _408 = clamp(sqrt((_402 - _403) * _392) - 1.0, 0.0, 1.0);
                if ((_424.w + ((_424.w * (1.0 - _424.w)) * _408)) >= _403)
                {
                    _465 = _408;
                    _466 = _424.w;
                    _467 = _403;
                    break;
                }
                vec3 _442 = min(max(vec3(_403) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _424.xyz * _388);
                _406 = _405 + 1;
                float _461;
                if (_406 < _376)
                {
                    _461 = max(_403 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_405 + 2) * (0.5 + _247)) / _399, 1.0);
                }
                else
                {
                    _461 = _403;
                }
                _404 = _403 - max(max(_442.x, max(_442.y, _442.z)), _461);
                _400 = _399 - float(_405 + 2);
                _399 = _400;
                _402 = _403;
                _403 = _404;
                _405 = _406;
                _407 = _408;
                continue;
            }
            else
            {
                _465 = _407;
                _466 = 0.0;
                _467 = 0.0;
                break;
            }
        }
        float _472;
        float _474;
        _472 = _466;
        _474 = _467;
        float _469 = _402;
        int _476 = 0;
        SPIRV_CROSS_LOOP
        for (; _476 < 2; )
        {
            float _480 = _469 + _474;
            float _481 = 0.5 * _480;
            vec4 _494 = textureLod(texture1, ((pass_TEXCOORD1 + (_296 * _481)) - ((_352 * _481) * _481)) / vec2(surfaceDetail.y), _369);
            float _495 = _494.w;
            bool _500 = (_495 + ((_495 * (1.0 - _495)) * _465)) >= _481;
            _469 = _500 ? _469 : _481;
            _472 = _500 ? _495 : _472;
            _474 = _500 ? _481 : _474;
            _476++;
            continue;
        }
        float _509 = min(((0.5 * (min(_472, _474) + _474)) * _272) / (_264 * _255), 0.89999997615814208984375);
        _523 = gl_FragCoord.z + ((((0.5 * _509) / (1.0 - _509)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _524 = (pass_TEXCOORD1 + (_296 * _474)) - ((_352 * _474) * _474);
        break;
    } while(false);
    vec2 _579;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _579 = _524;
            break;
        }
        vec2 _532 = floor(_524);
        vec4 _538 = vec4(_532, _532 + vec2(1.0));
        uvec4 _544 = uvec4(_538 - (floor(_538 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _549 = (_544.xzxz * uvec4(2654435761u)) + (_544.yyww * uvec4(2246822519u));
        uvec4 _552 = (_549 ^ (_549 >> uvec4(15u))) * uvec4(739982445u);
        uint _568 = (2u * ((((_552.x >> 31u) + ((_552.y >> 31u) << 1u)) + ((_552.z >> 31u) << 2u)) + ((_552.w >> 31u) << 3u))) & 31u;
        _579 = ((vec2(float((825968358u >> _568) & 3u), float((259139418u >> _568) & 3u)) + _524) - _532) * 0.25;
        break;
    } while(false);
    vec4 _583 = textureLod(texture0, _579, _251);
    vec3 _588 = textureLod(texture0, _579, 20.0).xyz;
    vec4 _608 = (vec4(max(_588 + ((_583.xyz - _588) * (1.0 + clamp((_235 - 1.5) * 0.25, 0.0, 1.0))), _588 * 0.300000011920928955078125), _583.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    if (_608.w < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _615 = _608.xyz;
    vec3 _620 = _615 * ((_615 * ((_615 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _625 = normalize(pass_TEXCOORD6);
    float _627 = clamp(5.0 - _235, 0.0, 1.0);
    float _640;
    if ((surfaceMaps & 1) != 0)
    {
        _640 = surfaceNumbers.x * textureLod(texture1, _579, _251).x;
    }
    else
    {
        _640 = surfaceNumbers.x;
    }
    bool _646;
    if ((surfaceMaps & 4) != 0)
    {
        _646 = _627 > 0.0;
    }
    else
    {
        _646 = false;
    }
    float _656;
    if (_646)
    {
        _656 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _579, _251).x, _627);
    }
    else
    {
        _656 = surfaceNumbers.y;
    }
    bool _662;
    if ((surfaceMaps & 2) != 0)
    {
        _662 = _627 > 0.0;
    }
    else
    {
        _662 = false;
    }
    vec3 _707;
    if (_662)
    {
        float _667 = surfaceNumbers.z * _627;
        vec3 _676 = ((textureLod(texture2, _579, _251).xyz * 2.0) - vec3(1.0)) * vec3(_667, _667, 1.0);
        vec3 _677 = dFdx(pass_TEXCOORD0);
        vec3 _679 = cross(dFdy(pass_TEXCOORD0), _254);
        vec3 _680 = cross(_254, _677);
        vec3 _683 = (_679 * _221) + (_680 * _225);
        vec3 _686 = (_679 * _224) + (_680 * _222);
        float _695 = inversesqrt(max(max(dot(_683, _683), dot(_686, _686)), 9.9999996826552253889678874634872e-21)) * ((dot(_677, _679) < 0.0) ? (-1.0) : 1.0);
        _707 = normalize((((_683 * _695) * _676.x) - ((_686 * _695) * _676.y)) + (_254 * _676.z));
    }
    else
    {
        _707 = _254;
    }
    vec3 _755;
    float _756;
    if (surfaceWetness > 0.0)
    {
        vec3 _713 = pass_TEXCOORD0 * 9.0;
        float _714 = _713.x;
        float _715 = _713.z;
        float _723 = _713.y;
        float _748 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_714 + (2.099999904632568359375 * sin(_715 * 0.699999988079071044921875))) + sin((_715 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_714 * 0.800000011920928955078125) + _723)))) + (0.5 * sin(((_714 + _715) * 2.900000095367431640625) + (_723 * 2.0)))) * 0.01200000010430812835693359375)));
        _755 = _620 * mix(1.0, 0.5, _748 * (1.0 - _640));
        _756 = mix(_656, min(_656, 0.180000007152557373046875), _748);
    }
    else
    {
        _755 = _620;
        _756 = _656;
    }
    float _757 = clamp(_756, 0.07999999821186065673828125, 1.0);
    vec3 _758 = dFdx(_707);
    vec3 _759 = dFdy(_707);
    float _764 = _757 * _757;
    float _770 = sqrt(sqrt(clamp((_764 * _764) + min(0.25 * (dot(_758, _758) + dot(_759, _759)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _772 = _755 * (1.0 - _640);
    vec3 _778 = vec3(_640);
    vec3 _779 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _755, _778);
    float _781 = max(dot(_707, _625), 0.001000000047497451305389404296875);
    float _783 = 0.550000011920928955078125 + (0.449999988079071044921875 * _781);
    vec3 _1421;
    switch (shownPart)
    {
        case 1:
        {
            _1421 = (_707 * 0.5) + vec3(0.5);
            break;
        }
        case 2:
        {
            _1421 = _615;
            break;
        }
        case 3:
        {
            _1421 = vec3(_770);
            break;
        }
        case 4:
        {
            _1421 = _778;
            break;
        }
        case 5:
        {
            vec3 _1415;
            do
            {
                bool _1355;
                if (dot(_707, normalize(sunDirection)) > 0.0)
                {
                    _1355 = !any(greaterThan(sunColor, vec3(0.0)));
                }
                else
                {
                    _1355 = true;
                }
                if (_1355)
                {
                    _1415 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                if (shadowsEnabled == 0)
                {
                    _1415 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                vec3 _1369 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
                float _1373 = 1.0 - (32.0 * shadowTexel);
                int _1375;
                _1375 = -1;
                int _1376;
                for (int _1378 = 3; _1378 >= 0; _1375 = _1376, _1378--)
                {
                    bool _1402;
                    if (_1378 < shadowCount)
                    {
                        vec2 _1396 = abs(((_1369.xy - vec2(0.5)) * shadowAreas[_1378].x) + shadowAreas[_1378].yz);
                        _1402 = (max(_1396.x, _1396.y) * 2.0) < _1373;
                    }
                    else
                    {
                        _1402 = false;
                    }
                    _1376 = _1402 ? _1378 : _1375;
                }
                int _1405 = (_1369.z > 1.0) ? (-1) : _1375;
                vec3 _1414;
                if (_1405 < 0)
                {
                    _1414 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                }
                else
                {
                    _1414 = _206[(_1405 * 2) & 7];
                }
                _1415 = _1414;
                break;
            } while(false);
            _1421 = _1415 * _783;
            break;
        }
        case 6:
        {
            vec3 _1339;
            do
            {
                int _800;
                _800 = -1;
                float _798;
                int _801;
                float _797 = 9.9999997473787516355514526367188e-05;
                int _802 = 0;
                for (;;)
                {
                    bool _812;
                    if (_802 < 32)
                    {
                        _812 = _802 < lightCount;
                    }
                    else
                    {
                        _812 = false;
                    }
                    if (_812)
                    {
                        int _824 = int(lightColor[_802].w);
                        int _825 = _824 & 3;
                        float _1325;
                        if ((((_824 >> 2) & 15) - 1) >= 0)
                        {
                            vec3 _1323;
                            do
                            {
                                if (_825 == 2)
                                {
                                    vec3 _1098;
                                    do
                                    {
                                        vec3 _847 = lightPlace[_802].xyz - pass_TEXCOORD0;
                                        float _848 = dot(_847, lightAim[_802].xyz);
                                        float _850 = dot(_847, _847);
                                        bool _856;
                                        if ((-_848) > 0.0)
                                        {
                                            _856 = _850 > (lightPlace[_802].w * lightPlace[_802].w);
                                        }
                                        else
                                        {
                                            _856 = true;
                                        }
                                        if (_856)
                                        {
                                            _1098 = vec3(0.0);
                                            break;
                                        }
                                        vec3 _863 = normalize(cross(lightAim[_802].xyz, lightSide[_802].xyz)) * lightSide[_802].w;
                                        vec3 _864 = lightPlace[_802].xyz - lightSide[_802].xyz;
                                        vec3 _867 = normalize((_864 - _863) - pass_TEXCOORD0);
                                        vec3 _868 = lightPlace[_802].xyz + lightSide[_802].xyz;
                                        vec3 _871 = normalize((_868 - _863) - pass_TEXCOORD0);
                                        vec3 _874 = normalize((_868 + _863) - pass_TEXCOORD0);
                                        vec3 _877 = normalize((_864 + _863) - pass_TEXCOORD0);
                                        float _879 = dot(_867, _871);
                                        float _880 = abs(_879);
                                        float _888 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _880)) * _880)) / (3.41759395599365234375 + ((4.1616725921630859375 + _880) * _880));
                                        float _899;
                                        if (_879 > 0.0)
                                        {
                                            _899 = _888;
                                        }
                                        else
                                        {
                                            _899 = (0.5 * inversesqrt(max(1.0 - (_879 * _879), 1.0000000116860974230803549289703e-07))) - _888;
                                        }
                                        float _902 = dot(_871, _874);
                                        float _903 = abs(_902);
                                        float _911 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _903)) * _903)) / (3.41759395599365234375 + ((4.1616725921630859375 + _903) * _903));
                                        float _922;
                                        if (_902 > 0.0)
                                        {
                                            _922 = _911;
                                        }
                                        else
                                        {
                                            _922 = (0.5 * inversesqrt(max(1.0 - (_902 * _902), 1.0000000116860974230803549289703e-07))) - _911;
                                        }
                                        float _926 = dot(_874, _877);
                                        float _927 = abs(_926);
                                        float _935 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _927)) * _927)) / (3.41759395599365234375 + ((4.1616725921630859375 + _927) * _927));
                                        float _946;
                                        if (_926 > 0.0)
                                        {
                                            _946 = _935;
                                        }
                                        else
                                        {
                                            _946 = (0.5 * inversesqrt(max(1.0 - (_926 * _926), 1.0000000116860974230803549289703e-07))) - _935;
                                        }
                                        float _950 = dot(_877, _867);
                                        float _951 = abs(_950);
                                        float _959 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _951)) * _951)) / (3.41759395599365234375 + ((4.1616725921630859375 + _951) * _951));
                                        float _970;
                                        if (_950 > 0.0)
                                        {
                                            _970 = _959;
                                        }
                                        else
                                        {
                                            _970 = (0.5 * inversesqrt(max(1.0 - (_950 * _950), 1.0000000116860974230803549289703e-07))) - _959;
                                        }
                                        vec3 _972 = (((cross(_867, _871) * _899) + (cross(_871, _874) * _922)) + (cross(_874, _877) * _946)) + (cross(_877, _867) * _970);
                                        vec3 _979;
                                        if (dot(_972, _847) < 0.0)
                                        {
                                            _979 = -_972;
                                        }
                                        else
                                        {
                                            _979 = _972;
                                        }
                                        float _980 = length(_979);
                                        float _988 = _850 / (lightPlace[_802].w * lightPlace[_802].w);
                                        float _991 = clamp(1.0 - (_988 * _988), 0.0, 1.0);
                                        float _994 = (4.0 * length(lightSide[_802].xyz)) * lightSide[_802].w;
                                        vec3 _1002 = reflect(-_625, _707);
                                        float _1003 = dot(_1002, lightAim[_802].xyz);
                                        float _1010;
                                        if (_1003 < (-0.001000000047497451305389404296875))
                                        {
                                            _1010 = _848 / _1003;
                                        }
                                        else
                                        {
                                            _1010 = sqrt(_850);
                                        }
                                        vec3 _1013 = (pass_TEXCOORD0 + (_1002 * _1010)) - lightPlace[_802].xyz;
                                        vec3 _1028 = ((lightPlace[_802].xyz + (lightSide[_802].xyz * clamp(dot(_1013, lightSide[_802].xyz) / max(dot(lightSide[_802].xyz, lightSide[_802].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_863 * clamp(dot(_1013, _863) / max(dot(_863, _863), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                                        float _1030 = max(length(_1028), 0.001000000047497451305389404296875);
                                        vec3 _1032 = vec3(_1030);
                                        vec3 _1040 = _1028 / _1032;
                                        float _1047 = clamp(dot(_707, _1040), 0.0, 1.0);
                                        vec3 _1049 = normalize(_1040 + _625);
                                        float _1051 = clamp(dot(_707, _1049), 0.0, 1.0);
                                        float _1054 = _770 * _770;
                                        float _1055 = _1054 * _1054;
                                        float _1059 = (((_1051 * _1055) - _1051) * _1051) + 1.0;
                                        float _1062 = _1054 / clamp(_1054 + clamp((sqrt(_994) * 0.25) / _1030, 0.0, 1.0), 0.0, 1.0);
                                        float _1068 = 1.0 - _1055;
                                        vec3 _1096 = (((((_772 * lightColor[_802].xyz) * max(((_980 * _980) + dot(_707, _979)) / (_980 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_994, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_802].xyz * clamp(dot((-_1028) / _1032, lightAim[_802].xyz), 0.0, 1.0)) / vec3(max(_1030 * _1030, 0.00999999977648258209228515625))) * _1047) * ((_779 + ((vec3(clamp(50.0 * _779.y, 0.0, 1.0)) - _779) * pow(1.0 - clamp(dot(_625, _1049), 0.0, 1.0), 5.0))) * min((((_1055 / (_1059 * _1059)) * _1062) * _1062) * (0.5 / max((_1047 * sqrt(((_781 * _781) * _1068) + _1055)) + (_781 * sqrt(((_1047 * _1047) * _1068) + _1055)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _991;
                                        _1098 = _1096 * _991;
                                        break;
                                    } while(false);
                                    _1323 = _1098;
                                    break;
                                }
                                vec3 _1099 = lightPlace[_802].xyz - pass_TEXCOORD0;
                                float _1100 = dot(_1099, _1099);
                                bool _1101 = _825 == 3;
                                float _1108;
                                if (_1101)
                                {
                                    _1108 = max(length(lightSide[_802].xyz), 0.001000000047497451305389404296875);
                                }
                                else
                                {
                                    _1108 = 0.0;
                                }
                                float _1109 = lightPlace[_802].w + _1108;
                                if (_1100 > (_1109 * _1109))
                                {
                                    _1323 = vec3(0.0);
                                    break;
                                }
                                vec3 _1115 = reflect(-_625, _707);
                                vec3 _1162;
                                float _1163;
                                vec3 _1164;
                                if (_1101)
                                {
                                    vec3 _1120 = lightSide[_802].xyz / vec3(_1108);
                                    float _1121 = dot(_1099, _1120);
                                    float _1128 = max(sqrt(max(_1100 - (_1121 * _1121), 0.0)), max(lightAim[_802].w, 0.0500000007450580596923828125));
                                    vec3 _1132 = lightPlace[_802].xyz + (_1120 * clamp(-_1121, -_1108, _1108));
                                    vec3 _1133 = _1132 - pass_TEXCOORD0;
                                    float _1149 = dot(lightSide[_802].xyz, _1115);
                                    _1162 = lightPlace[_802].xyz + (lightSide[_802].xyz * clamp(((dot(_1115, _1099) * _1149) - dot(_1099, lightSide[_802].xyz)) / max(dot(lightSide[_802].xyz, lightSide[_802].xyz) - (_1149 * _1149), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                                    _1163 = ((atan((_1108 + _1121) / _1128) + atan((_1108 - _1121) / _1128)) / ((2.0 * _1108) * _1128)) * max(dot(_1133, _1133), max(lightAim[_802].w * lightAim[_802].w, 0.00999999977648258209228515625));
                                    _1164 = _1132;
                                }
                                else
                                {
                                    _1162 = lightPlace[_802].xyz;
                                    _1163 = 1.0;
                                    _1164 = lightPlace[_802].xyz;
                                }
                                vec3 _1165 = _1164 - pass_TEXCOORD0;
                                float _1166 = dot(_1165, _1165);
                                float _1168 = _1166 / (lightPlace[_802].w * lightPlace[_802].w);
                                float _1171 = clamp(1.0 - (_1168 * _1168), 0.0, 1.0);
                                vec3 _1178 = (lightColor[_802].xyz * ((_1171 * _1171) / max(_1166, max(lightAim[_802].w * lightAim[_802].w, 0.00999999977648258209228515625)))) * _1163;
                                vec3 _1181 = _1165 * inversesqrt(max(_1166, 9.9999999747524270787835121154785e-07));
                                vec3 _1194;
                                if (_825 == 1)
                                {
                                    float _1191 = clamp((dot(-_1181, lightAim[_802].xyz) - lightSide[_802].x) * lightSide[_802].y, 0.0, 1.0);
                                    _1194 = _1178 * (_1191 * _1191);
                                }
                                else
                                {
                                    _1194 = _1178;
                                }
                                bool _1199;
                                if (lightAim[_802].w <= 0.0)
                                {
                                    _1199 = _825 != 3;
                                }
                                else
                                {
                                    _1199 = false;
                                }
                                if (_1199)
                                {
                                    float _1203 = clamp(dot(_707, _1181), 0.0, 1.0);
                                    vec3 _1205 = normalize(_1181 + _625);
                                    float _1207 = clamp(dot(_707, _1205), 0.0, 1.0);
                                    float _1210 = _770 * _770;
                                    float _1211 = _1210 * _1210;
                                    float _1215 = (((_1207 * _1211) - _1207) * _1207) + 1.0;
                                    float _1217 = _1210 / clamp(_1210, 0.0, 1.0);
                                    float _1223 = 1.0 - _1211;
                                    _1323 = (_1194 * _1203) * (_772 + ((_779 + ((vec3(clamp(50.0 * _779.y, 0.0, 1.0)) - _779) * pow(1.0 - clamp(dot(_625, _1205), 0.0, 1.0), 5.0))) * min((((_1211 / (_1215 * _1215)) * _1217) * _1217) * (0.5 / max((_1203 * sqrt(((_781 * _781) * _1223) + _1211)) + (_781 * sqrt(((_1203 * _1203) * _1223) + _1211)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                    break;
                                }
                                vec3 _1251 = _1162 - pass_TEXCOORD0;
                                vec3 _1254 = (_1115 * dot(_1251, _1115)) - _1251;
                                vec3 _1261 = _1251 + (_1254 * clamp(lightAim[_802].w * inversesqrt(max(dot(_1254, _1254), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                                float _1263 = max(length(_1261), 0.001000000047497451305389404296875);
                                vec3 _1269 = _1261 / vec3(_1263);
                                float _1274 = clamp(dot(_707, _1269), 0.0, 1.0);
                                vec3 _1276 = normalize(_1269 + _625);
                                float _1278 = clamp(dot(_707, _1276), 0.0, 1.0);
                                float _1281 = _770 * _770;
                                float _1282 = _1281 * _1281;
                                float _1286 = (((_1278 * _1282) - _1278) * _1278) + 1.0;
                                float _1289 = _1281 / clamp(_1281 + clamp((lightAim[_802].w * 0.5) / _1263, 0.0, 1.0), 0.0, 1.0);
                                float _1295 = 1.0 - _1282;
                                _1323 = ((_1194 * clamp(dot(_707, _1181), 0.0, 1.0)) * _772) + ((_1194 * _1274) * ((_779 + ((vec3(clamp(50.0 * _779.y, 0.0, 1.0)) - _779) * pow(1.0 - clamp(dot(_625, _1276), 0.0, 1.0), 5.0))) * min((((_1282 / (_1286 * _1286)) * _1289) * _1289) * (0.5 / max((_1274 * sqrt(((_781 * _781) * _1295) + _1282)) + (_781 * sqrt(((_1274 * _1274) * _1295) + _1282)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                break;
                            } while(false);
                            _1325 = dot(_1323, vec3(0.333000004291534423828125));
                        }
                        else
                        {
                            _1325 = 0.0;
                        }
                        _801 = (_1325 > _797) ? _802 : _800;
                        _798 = max(_797, _1325);
                        _797 = _798;
                        _800 = _801;
                        _802++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                if (_800 < 0)
                {
                    _1339 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                _1339 = _206[(((int(lightColor[_800].w) >> 2) & 15) - 1) & 7];
                break;
            } while(false);
            _1421 = _1339 * _783;
            break;
        }
        default:
        {
            _1421 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875) * _783;
            break;
        }
    }
    finalColor = vec4(_1421, 1.0);
    gl_FragDepth = _523;
}
