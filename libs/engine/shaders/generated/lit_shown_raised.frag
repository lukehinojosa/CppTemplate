// Made from lit_shown_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. ae3ada2cf3c1d6dd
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

const vec3 _197[8] = vec3[](vec3(0.20000000298023223876953125, 0.4199999868869781494140625, 0.949999988079071044921875), vec3(0.1500000059604644775390625, 0.75, 0.89999997615814208984375), vec3(0.1500000059604644775390625, 0.7200000286102294921875, 0.4199999868869781494140625), vec3(0.62000000476837158203125, 0.800000011920928955078125, 0.20000000298023223876953125), vec3(0.959999978542327880859375, 0.819999992847442626953125, 0.180000007152557373046875), vec3(0.959999978542327880859375, 0.550000011920928955078125, 0.14000000059604644775390625), vec3(0.89999997615814208984375, 0.23999999463558197021484375, 0.20000000298023223876953125), vec3(0.800000011920928955078125, 0.25, 0.699999988079071044921875));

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
    vec3 _245;
    vec2 _208 = dFdx(pass_TEXCOORD1);
    vec2 _209 = dFdy(pass_TEXCOORD1);
    float _212 = _208.x;
    float _213 = _209.y;
    float _215 = _208.y;
    float _216 = _209.x;
    float _221 = max(sqrt(abs((_212 * _213) - (_215 * _216))), 9.9999999392252902907785028219223e-09);
    float _226 = max(log2(_221 * surfaceRaise.w), 0.0);
    vec2 _233 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_221 * 1.5)))));
    float _238 = fract(52.98291778564453125 * fract(dot(_233 - vec2(4096.0) * trunc(_233 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _242 = floor(max(_226 - 0.5, 0.0) + _238);
    float _514;
    vec2 _515;
    do
    {
        _245 = normalize(pass_TEXCOORD3);
        float _246 = length(pass_TEXCOORD6);
        float _251 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _246);
        vec3 _253 = pass_TEXCOORD6 / vec3(_246);
        float _254 = dot(_253, _245);
        float _255 = max(_254, 0.119999997317790985107421875);
        if (_251 <= 0.0)
        {
            _514 = gl_FragCoord.z;
            _515 = pass_TEXCOORD1;
            break;
        }
        vec3 _259 = dFdx(pass_TEXCOORD0);
        vec3 _260 = dFdy(pass_TEXCOORD0);
        float _263 = surfaceRaise.x * _251;
        vec3 _267 = (_253 - (_245 * _254)) * (_263 / _255);
        float _268 = dot(_259, _259);
        float _269 = dot(_259, _260);
        float _270 = dot(_260, _260);
        float _274 = max((_268 * _270) - (_269 * _269), 1.0000000031710768509710513471353e-30);
        float _275 = dot(_267, _259);
        float _277 = dot(_267, _260);
        vec2 _287 = (_208 * (((_270 * _275) - (_269 * _277)) / _274)) + (_209 * (((_268 * _277) - (_269 * _275)) / _274));
        vec2 _294 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _299 = dot(_294, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _304 = dot(vec2(-_294.y, _294.x), pass_TEXCOORD0.xz);
        vec3 _326 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _299) + (0.100000001490116119384765625 * _304))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _299) - (0.23000000417232513427734375 * _304)) + 1.7000000476837158203125)))));
        vec3 _329 = _326 - (_245 * dot(_326, _245));
        float _330 = dot(_329, _259);
        float _332 = dot(_329, _260);
        vec2 _343 = ((_208 * (((_270 * _330) - (_269 * _332)) / _274)) + (_209 * (((_268 * _332) - (_269 * _330)) / _274))) * _251;
        float _360 = floor(max((0.5 * (max(log2(max(min(length(_208), length(_209)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _226)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _238);
        int _367 = int(max(surfaceBend.w * clamp(2.0 / _246, 0.0, 1.0), 3.0));
        float _372 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _245)) / max(_263, 9.9999997473787516355514526367188e-06), 1.0);
        float _373 = length(_287);
        float _379 = 24.0 / max((_373 + (2.0 * length(_343))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _383 = ((_373 * surfaceDetail.w) / exp2(_360)) * 1.39999997615814208984375;
        float _388 = 0.5 * float((_367 - 1) * (_367 + 2));
        float _393;
        _393 = _372;
        float _391;
        float _395;
        int _397;
        float _399;
        float _456;
        float _457;
        float _458;
        float _390 = _388;
        float _394 = _372;
        int _396 = 0;
        float _398 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_396 < _367)
            {
                vec4 _415 = textureLod(texture1, ((pass_TEXCOORD1 + (_287 * _394)) - ((_343 * _394) * _394)) / vec2(surfaceDetail.y), _360);
                _399 = clamp(sqrt((_393 - _394) * _383) - 1.0, 0.0, 1.0);
                if ((_415.w + ((_415.w * (1.0 - _415.w)) * _399)) >= _394)
                {
                    _456 = _399;
                    _457 = _415.w;
                    _458 = _394;
                    break;
                }
                vec3 _433 = min(max(vec3(_394) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _415.xyz * _379);
                _397 = _396 + 1;
                float _452;
                if (_397 < _367)
                {
                    _452 = max(_394 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_396 + 2) * (0.5 + _238)) / _390, 1.0);
                }
                else
                {
                    _452 = _394;
                }
                _395 = _394 - max(max(_433.x, max(_433.y, _433.z)), _452);
                _391 = _390 - float(_396 + 2);
                _390 = _391;
                _393 = _394;
                _394 = _395;
                _396 = _397;
                _398 = _399;
                continue;
            }
            else
            {
                _456 = _398;
                _457 = 0.0;
                _458 = 0.0;
                break;
            }
        }
        float _463;
        float _465;
        _463 = _457;
        _465 = _458;
        float _460 = _393;
        int _467 = 0;
        SPIRV_CROSS_LOOP
        for (; _467 < 2; )
        {
            float _471 = _460 + _465;
            float _472 = 0.5 * _471;
            vec4 _485 = textureLod(texture1, ((pass_TEXCOORD1 + (_287 * _472)) - ((_343 * _472) * _472)) / vec2(surfaceDetail.y), _360);
            float _486 = _485.w;
            bool _491 = (_486 + ((_486 * (1.0 - _486)) * _456)) >= _472;
            _460 = _491 ? _460 : _472;
            _463 = _491 ? _486 : _463;
            _465 = _491 ? _472 : _465;
            _467++;
            continue;
        }
        float _500 = min(((0.5 * (min(_463, _465) + _465)) * _263) / (_255 * _246), 0.89999997615814208984375);
        _514 = gl_FragCoord.z + ((((0.5 * _500) / (1.0 - _500)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _515 = (pass_TEXCOORD1 + (_287 * _465)) - ((_343 * _465) * _465);
        break;
    } while(false);
    vec2 _570;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _570 = _515;
            break;
        }
        vec2 _523 = floor(_515);
        vec4 _529 = vec4(_523, _523 + vec2(1.0));
        uvec4 _535 = uvec4(_529 - (floor(_529 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _540 = (_535.xzxz * uvec4(2654435761u)) + (_535.yyww * uvec4(2246822519u));
        uvec4 _543 = (_540 ^ (_540 >> uvec4(15u))) * uvec4(739982445u);
        uint _559 = (2u * ((((_543.x >> 31u) + ((_543.y >> 31u) << 1u)) + ((_543.z >> 31u) << 2u)) + ((_543.w >> 31u) << 3u))) & 31u;
        _570 = ((vec2(float((825968358u >> _559) & 3u), float((259139418u >> _559) & 3u)) + _515) - _523) * 0.25;
        break;
    } while(false);
    vec4 _574 = textureLod(texture0, _570, _242);
    vec3 _579 = textureLod(texture0, _570, 20.0).xyz;
    vec4 _599 = (vec4(max(_579 + ((_574.xyz - _579) * (1.0 + clamp((_226 - 1.5) * 0.25, 0.0, 1.0))), _579 * 0.300000011920928955078125), _574.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    if (_599.w < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _606 = _599.xyz;
    vec3 _611 = _606 * ((_606 * ((_606 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _616 = normalize(pass_TEXCOORD6);
    float _618 = clamp(5.0 - _226, 0.0, 1.0);
    float _631;
    if ((surfaceMaps & 1) != 0)
    {
        _631 = surfaceNumbers.x * textureLod(texture1, _570, _242).x;
    }
    else
    {
        _631 = surfaceNumbers.x;
    }
    bool _637;
    if ((surfaceMaps & 4) != 0)
    {
        _637 = _618 > 0.0;
    }
    else
    {
        _637 = false;
    }
    float _647;
    if (_637)
    {
        _647 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _570, _242).x, _618);
    }
    else
    {
        _647 = surfaceNumbers.y;
    }
    bool _653;
    if ((surfaceMaps & 2) != 0)
    {
        _653 = _618 > 0.0;
    }
    else
    {
        _653 = false;
    }
    vec3 _698;
    if (_653)
    {
        float _658 = surfaceNumbers.z * _618;
        vec3 _667 = ((textureLod(texture2, _570, _242).xyz * 2.0) - vec3(1.0)) * vec3(_658, _658, 1.0);
        vec3 _668 = dFdx(pass_TEXCOORD0);
        vec3 _670 = cross(dFdy(pass_TEXCOORD0), _245);
        vec3 _671 = cross(_245, _668);
        vec3 _674 = (_670 * _212) + (_671 * _216);
        vec3 _677 = (_670 * _215) + (_671 * _213);
        float _686 = inversesqrt(max(max(dot(_674, _674), dot(_677, _677)), 9.9999996826552253889678874634872e-21)) * ((dot(_668, _670) < 0.0) ? (-1.0) : 1.0);
        _698 = normalize((((_674 * _686) * _667.x) - ((_677 * _686) * _667.y)) + (_245 * _667.z));
    }
    else
    {
        _698 = _245;
    }
    float _699 = clamp(_647, 0.07999999821186065673828125, 1.0);
    vec3 _700 = dFdx(_698);
    vec3 _701 = dFdy(_698);
    float _706 = _699 * _699;
    float _712 = sqrt(sqrt(clamp((_706 * _706) + min(0.25 * (dot(_700, _700) + dot(_701, _701)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _714 = _611 * (1.0 - _631);
    vec3 _720 = vec3(_631);
    vec3 _721 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _611, _720);
    float _723 = max(dot(_698, _616), 0.001000000047497451305389404296875);
    float _725 = 0.550000011920928955078125 + (0.449999988079071044921875 * _723);
    vec3 _1363;
    switch (shownPart)
    {
        case 1:
        {
            _1363 = (_698 * 0.5) + vec3(0.5);
            break;
        }
        case 2:
        {
            _1363 = _606;
            break;
        }
        case 3:
        {
            _1363 = vec3(_712);
            break;
        }
        case 4:
        {
            _1363 = _720;
            break;
        }
        case 5:
        {
            vec3 _1357;
            do
            {
                bool _1297;
                if (dot(_698, normalize(sunDirection)) > 0.0)
                {
                    _1297 = !any(greaterThan(sunColor, vec3(0.0)));
                }
                else
                {
                    _1297 = true;
                }
                if (_1297)
                {
                    _1357 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                if (shadowsEnabled == 0)
                {
                    _1357 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                vec3 _1311 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
                float _1315 = 1.0 - (32.0 * shadowTexel);
                int _1317;
                _1317 = -1;
                int _1318;
                for (int _1320 = 3; _1320 >= 0; _1317 = _1318, _1320--)
                {
                    bool _1344;
                    if (_1320 < shadowCount)
                    {
                        vec2 _1338 = abs(((_1311.xy - vec2(0.5)) * shadowAreas[_1320].x) + shadowAreas[_1320].yz);
                        _1344 = (max(_1338.x, _1338.y) * 2.0) < _1315;
                    }
                    else
                    {
                        _1344 = false;
                    }
                    _1318 = _1344 ? _1320 : _1317;
                }
                int _1347 = (_1311.z > 1.0) ? (-1) : _1317;
                vec3 _1356;
                if (_1347 < 0)
                {
                    _1356 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                }
                else
                {
                    _1356 = _197[(_1347 * 2) & 7];
                }
                _1357 = _1356;
                break;
            } while(false);
            _1363 = _1357 * _725;
            break;
        }
        case 6:
        {
            vec3 _1281;
            do
            {
                int _742;
                _742 = -1;
                float _740;
                int _743;
                float _739 = 9.9999997473787516355514526367188e-05;
                int _744 = 0;
                for (;;)
                {
                    bool _754;
                    if (_744 < 32)
                    {
                        _754 = _744 < lightCount;
                    }
                    else
                    {
                        _754 = false;
                    }
                    if (_754)
                    {
                        int _766 = int(lightColor[_744].w);
                        int _767 = _766 & 3;
                        float _1267;
                        if ((((_766 >> 2) & 15) - 1) >= 0)
                        {
                            vec3 _1265;
                            do
                            {
                                if (_767 == 2)
                                {
                                    vec3 _1040;
                                    do
                                    {
                                        vec3 _789 = lightPlace[_744].xyz - pass_TEXCOORD0;
                                        float _790 = dot(_789, lightAim[_744].xyz);
                                        float _792 = dot(_789, _789);
                                        bool _798;
                                        if ((-_790) > 0.0)
                                        {
                                            _798 = _792 > (lightPlace[_744].w * lightPlace[_744].w);
                                        }
                                        else
                                        {
                                            _798 = true;
                                        }
                                        if (_798)
                                        {
                                            _1040 = vec3(0.0);
                                            break;
                                        }
                                        vec3 _805 = normalize(cross(lightAim[_744].xyz, lightSide[_744].xyz)) * lightSide[_744].w;
                                        vec3 _806 = lightPlace[_744].xyz - lightSide[_744].xyz;
                                        vec3 _809 = normalize((_806 - _805) - pass_TEXCOORD0);
                                        vec3 _810 = lightPlace[_744].xyz + lightSide[_744].xyz;
                                        vec3 _813 = normalize((_810 - _805) - pass_TEXCOORD0);
                                        vec3 _816 = normalize((_810 + _805) - pass_TEXCOORD0);
                                        vec3 _819 = normalize((_806 + _805) - pass_TEXCOORD0);
                                        float _821 = dot(_809, _813);
                                        float _822 = abs(_821);
                                        float _830 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _822)) * _822)) / (3.41759395599365234375 + ((4.1616725921630859375 + _822) * _822));
                                        float _841;
                                        if (_821 > 0.0)
                                        {
                                            _841 = _830;
                                        }
                                        else
                                        {
                                            _841 = (0.5 * inversesqrt(max(1.0 - (_821 * _821), 1.0000000116860974230803549289703e-07))) - _830;
                                        }
                                        float _844 = dot(_813, _816);
                                        float _845 = abs(_844);
                                        float _853 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _845)) * _845)) / (3.41759395599365234375 + ((4.1616725921630859375 + _845) * _845));
                                        float _864;
                                        if (_844 > 0.0)
                                        {
                                            _864 = _853;
                                        }
                                        else
                                        {
                                            _864 = (0.5 * inversesqrt(max(1.0 - (_844 * _844), 1.0000000116860974230803549289703e-07))) - _853;
                                        }
                                        float _868 = dot(_816, _819);
                                        float _869 = abs(_868);
                                        float _877 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _869)) * _869)) / (3.41759395599365234375 + ((4.1616725921630859375 + _869) * _869));
                                        float _888;
                                        if (_868 > 0.0)
                                        {
                                            _888 = _877;
                                        }
                                        else
                                        {
                                            _888 = (0.5 * inversesqrt(max(1.0 - (_868 * _868), 1.0000000116860974230803549289703e-07))) - _877;
                                        }
                                        float _892 = dot(_819, _809);
                                        float _893 = abs(_892);
                                        float _901 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _893)) * _893)) / (3.41759395599365234375 + ((4.1616725921630859375 + _893) * _893));
                                        float _912;
                                        if (_892 > 0.0)
                                        {
                                            _912 = _901;
                                        }
                                        else
                                        {
                                            _912 = (0.5 * inversesqrt(max(1.0 - (_892 * _892), 1.0000000116860974230803549289703e-07))) - _901;
                                        }
                                        vec3 _914 = (((cross(_809, _813) * _841) + (cross(_813, _816) * _864)) + (cross(_816, _819) * _888)) + (cross(_819, _809) * _912);
                                        vec3 _921;
                                        if (dot(_914, _789) < 0.0)
                                        {
                                            _921 = -_914;
                                        }
                                        else
                                        {
                                            _921 = _914;
                                        }
                                        float _922 = length(_921);
                                        float _930 = _792 / (lightPlace[_744].w * lightPlace[_744].w);
                                        float _933 = clamp(1.0 - (_930 * _930), 0.0, 1.0);
                                        float _936 = (4.0 * length(lightSide[_744].xyz)) * lightSide[_744].w;
                                        vec3 _944 = reflect(-_616, _698);
                                        float _945 = dot(_944, lightAim[_744].xyz);
                                        float _952;
                                        if (_945 < (-0.001000000047497451305389404296875))
                                        {
                                            _952 = _790 / _945;
                                        }
                                        else
                                        {
                                            _952 = sqrt(_792);
                                        }
                                        vec3 _955 = (pass_TEXCOORD0 + (_944 * _952)) - lightPlace[_744].xyz;
                                        vec3 _970 = ((lightPlace[_744].xyz + (lightSide[_744].xyz * clamp(dot(_955, lightSide[_744].xyz) / max(dot(lightSide[_744].xyz, lightSide[_744].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_805 * clamp(dot(_955, _805) / max(dot(_805, _805), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                                        float _972 = max(length(_970), 0.001000000047497451305389404296875);
                                        vec3 _974 = vec3(_972);
                                        vec3 _982 = _970 / _974;
                                        float _989 = clamp(dot(_698, _982), 0.0, 1.0);
                                        vec3 _991 = normalize(_982 + _616);
                                        float _993 = clamp(dot(_698, _991), 0.0, 1.0);
                                        float _996 = _712 * _712;
                                        float _997 = _996 * _996;
                                        float _1001 = (((_993 * _997) - _993) * _993) + 1.0;
                                        float _1004 = _996 / clamp(_996 + clamp((sqrt(_936) * 0.25) / _972, 0.0, 1.0), 0.0, 1.0);
                                        float _1010 = 1.0 - _997;
                                        vec3 _1038 = (((((_714 * lightColor[_744].xyz) * max(((_922 * _922) + dot(_698, _921)) / (_922 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_936, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_744].xyz * clamp(dot((-_970) / _974, lightAim[_744].xyz), 0.0, 1.0)) / vec3(max(_972 * _972, 0.00999999977648258209228515625))) * _989) * ((_721 + ((vec3(clamp(50.0 * _721.y, 0.0, 1.0)) - _721) * pow(1.0 - clamp(dot(_616, _991), 0.0, 1.0), 5.0))) * min((((_997 / (_1001 * _1001)) * _1004) * _1004) * (0.5 / max((_989 * sqrt(((_723 * _723) * _1010) + _997)) + (_723 * sqrt(((_989 * _989) * _1010) + _997)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _933;
                                        _1040 = _1038 * _933;
                                        break;
                                    } while(false);
                                    _1265 = _1040;
                                    break;
                                }
                                vec3 _1041 = lightPlace[_744].xyz - pass_TEXCOORD0;
                                float _1042 = dot(_1041, _1041);
                                bool _1043 = _767 == 3;
                                float _1050;
                                if (_1043)
                                {
                                    _1050 = max(length(lightSide[_744].xyz), 0.001000000047497451305389404296875);
                                }
                                else
                                {
                                    _1050 = 0.0;
                                }
                                float _1051 = lightPlace[_744].w + _1050;
                                if (_1042 > (_1051 * _1051))
                                {
                                    _1265 = vec3(0.0);
                                    break;
                                }
                                vec3 _1057 = reflect(-_616, _698);
                                vec3 _1104;
                                float _1105;
                                vec3 _1106;
                                if (_1043)
                                {
                                    vec3 _1062 = lightSide[_744].xyz / vec3(_1050);
                                    float _1063 = dot(_1041, _1062);
                                    float _1070 = max(sqrt(max(_1042 - (_1063 * _1063), 0.0)), max(lightAim[_744].w, 0.0500000007450580596923828125));
                                    vec3 _1074 = lightPlace[_744].xyz + (_1062 * clamp(-_1063, -_1050, _1050));
                                    vec3 _1075 = _1074 - pass_TEXCOORD0;
                                    float _1091 = dot(lightSide[_744].xyz, _1057);
                                    _1104 = lightPlace[_744].xyz + (lightSide[_744].xyz * clamp(((dot(_1057, _1041) * _1091) - dot(_1041, lightSide[_744].xyz)) / max(dot(lightSide[_744].xyz, lightSide[_744].xyz) - (_1091 * _1091), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                                    _1105 = ((atan((_1050 + _1063) / _1070) + atan((_1050 - _1063) / _1070)) / ((2.0 * _1050) * _1070)) * max(dot(_1075, _1075), max(lightAim[_744].w * lightAim[_744].w, 0.00999999977648258209228515625));
                                    _1106 = _1074;
                                }
                                else
                                {
                                    _1104 = lightPlace[_744].xyz;
                                    _1105 = 1.0;
                                    _1106 = lightPlace[_744].xyz;
                                }
                                vec3 _1107 = _1106 - pass_TEXCOORD0;
                                float _1108 = dot(_1107, _1107);
                                float _1110 = _1108 / (lightPlace[_744].w * lightPlace[_744].w);
                                float _1113 = clamp(1.0 - (_1110 * _1110), 0.0, 1.0);
                                vec3 _1120 = (lightColor[_744].xyz * ((_1113 * _1113) / max(_1108, max(lightAim[_744].w * lightAim[_744].w, 0.00999999977648258209228515625)))) * _1105;
                                vec3 _1123 = _1107 * inversesqrt(max(_1108, 9.9999999747524270787835121154785e-07));
                                vec3 _1136;
                                if (_767 == 1)
                                {
                                    float _1133 = clamp((dot(-_1123, lightAim[_744].xyz) - lightSide[_744].x) * lightSide[_744].y, 0.0, 1.0);
                                    _1136 = _1120 * (_1133 * _1133);
                                }
                                else
                                {
                                    _1136 = _1120;
                                }
                                bool _1141;
                                if (lightAim[_744].w <= 0.0)
                                {
                                    _1141 = _767 != 3;
                                }
                                else
                                {
                                    _1141 = false;
                                }
                                if (_1141)
                                {
                                    float _1145 = clamp(dot(_698, _1123), 0.0, 1.0);
                                    vec3 _1147 = normalize(_1123 + _616);
                                    float _1149 = clamp(dot(_698, _1147), 0.0, 1.0);
                                    float _1152 = _712 * _712;
                                    float _1153 = _1152 * _1152;
                                    float _1157 = (((_1149 * _1153) - _1149) * _1149) + 1.0;
                                    float _1159 = _1152 / clamp(_1152, 0.0, 1.0);
                                    float _1165 = 1.0 - _1153;
                                    _1265 = (_1136 * _1145) * (_714 + ((_721 + ((vec3(clamp(50.0 * _721.y, 0.0, 1.0)) - _721) * pow(1.0 - clamp(dot(_616, _1147), 0.0, 1.0), 5.0))) * min((((_1153 / (_1157 * _1157)) * _1159) * _1159) * (0.5 / max((_1145 * sqrt(((_723 * _723) * _1165) + _1153)) + (_723 * sqrt(((_1145 * _1145) * _1165) + _1153)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                    break;
                                }
                                vec3 _1193 = _1104 - pass_TEXCOORD0;
                                vec3 _1196 = (_1057 * dot(_1193, _1057)) - _1193;
                                vec3 _1203 = _1193 + (_1196 * clamp(lightAim[_744].w * inversesqrt(max(dot(_1196, _1196), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                                float _1205 = max(length(_1203), 0.001000000047497451305389404296875);
                                vec3 _1211 = _1203 / vec3(_1205);
                                float _1216 = clamp(dot(_698, _1211), 0.0, 1.0);
                                vec3 _1218 = normalize(_1211 + _616);
                                float _1220 = clamp(dot(_698, _1218), 0.0, 1.0);
                                float _1223 = _712 * _712;
                                float _1224 = _1223 * _1223;
                                float _1228 = (((_1220 * _1224) - _1220) * _1220) + 1.0;
                                float _1231 = _1223 / clamp(_1223 + clamp((lightAim[_744].w * 0.5) / _1205, 0.0, 1.0), 0.0, 1.0);
                                float _1237 = 1.0 - _1224;
                                _1265 = ((_1136 * clamp(dot(_698, _1123), 0.0, 1.0)) * _714) + ((_1136 * _1216) * ((_721 + ((vec3(clamp(50.0 * _721.y, 0.0, 1.0)) - _721) * pow(1.0 - clamp(dot(_616, _1218), 0.0, 1.0), 5.0))) * min((((_1224 / (_1228 * _1228)) * _1231) * _1231) * (0.5 / max((_1216 * sqrt(((_723 * _723) * _1237) + _1224)) + (_723 * sqrt(((_1216 * _1216) * _1237) + _1224)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                break;
                            } while(false);
                            _1267 = dot(_1265, vec3(0.333000004291534423828125));
                        }
                        else
                        {
                            _1267 = 0.0;
                        }
                        _743 = (_1267 > _739) ? _744 : _742;
                        _740 = max(_739, _1267);
                        _739 = _740;
                        _742 = _743;
                        _744++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                if (_742 < 0)
                {
                    _1281 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                _1281 = _197[(((int(lightColor[_742].w) >> 2) & 15) - 1) & 7];
                break;
            } while(false);
            _1363 = _1281 * _725;
            break;
        }
        default:
        {
            _1363 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875) * _725;
            break;
        }
    }
    finalColor = vec4(_1363, 1.0);
    gl_FragDepth = _514;
}
