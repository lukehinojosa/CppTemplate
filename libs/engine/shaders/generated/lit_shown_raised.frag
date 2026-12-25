// Made from lit_shown_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. 464b8aa021576387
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
uniform int shownPart;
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
    vec3 _1361;
    switch (shownPart)
    {
        case 1:
        {
            _1361 = (_698 * 0.5) + vec3(0.5);
            break;
        }
        case 2:
        {
            _1361 = _606;
            break;
        }
        case 3:
        {
            _1361 = vec3(_712);
            break;
        }
        case 4:
        {
            _1361 = _720;
            break;
        }
        case 5:
        {
            vec3 _809;
            do
            {
                bool _749;
                if (dot(_698, normalize(sunDirection)) > 0.0)
                {
                    _749 = !any(greaterThan(sunColor, vec3(0.0)));
                }
                else
                {
                    _749 = true;
                }
                if (_749)
                {
                    _809 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                if (shadowsEnabled == 0)
                {
                    _809 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                vec3 _763 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
                float _767 = 1.0 - (32.0 * shadowTexel);
                int _769;
                _769 = -1;
                int _770;
                for (int _772 = 3; _772 >= 0; _769 = _770, _772--)
                {
                    bool _796;
                    if (_772 < shadowCount)
                    {
                        vec2 _790 = abs(((_763.xy - vec2(0.5)) * shadowAreas[_772].x) + shadowAreas[_772].yz);
                        _796 = (max(_790.x, _790.y) * 2.0) < _767;
                    }
                    else
                    {
                        _796 = false;
                    }
                    _770 = _796 ? _772 : _769;
                }
                int _799 = (_763.z > 1.0) ? (-1) : _769;
                vec3 _808;
                if (_799 < 0)
                {
                    _808 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                }
                else
                {
                    _808 = _197[(_799 * 2) & 7];
                }
                _809 = _808;
                break;
            } while(false);
            _1361 = _809 * _725;
            break;
        }
        default:
        {
            vec3 _1359;
            do
            {
                int _820;
                _820 = -1;
                float _818;
                int _821;
                float _817 = 9.9999997473787516355514526367188e-05;
                int _822 = 0;
                for (;;)
                {
                    bool _832;
                    if (_822 < 32)
                    {
                        _832 = _822 < lightCount;
                    }
                    else
                    {
                        _832 = false;
                    }
                    if (_832)
                    {
                        int _844 = int(lightColor[_822].w);
                        int _845 = _844 & 3;
                        float _1345;
                        if ((((_844 >> 2) & 15) - 1) >= 0)
                        {
                            vec3 _1343;
                            do
                            {
                                if (_845 == 2)
                                {
                                    vec3 _1118;
                                    do
                                    {
                                        vec3 _867 = lightPlace[_822].xyz - pass_TEXCOORD0;
                                        float _868 = dot(_867, lightAim[_822].xyz);
                                        float _870 = dot(_867, _867);
                                        bool _876;
                                        if ((-_868) > 0.0)
                                        {
                                            _876 = _870 > (lightPlace[_822].w * lightPlace[_822].w);
                                        }
                                        else
                                        {
                                            _876 = true;
                                        }
                                        if (_876)
                                        {
                                            _1118 = vec3(0.0);
                                            break;
                                        }
                                        vec3 _883 = normalize(cross(lightAim[_822].xyz, lightSide[_822].xyz)) * lightSide[_822].w;
                                        vec3 _884 = lightPlace[_822].xyz - lightSide[_822].xyz;
                                        vec3 _887 = normalize((_884 - _883) - pass_TEXCOORD0);
                                        vec3 _888 = lightPlace[_822].xyz + lightSide[_822].xyz;
                                        vec3 _891 = normalize((_888 - _883) - pass_TEXCOORD0);
                                        vec3 _894 = normalize((_888 + _883) - pass_TEXCOORD0);
                                        vec3 _897 = normalize((_884 + _883) - pass_TEXCOORD0);
                                        float _899 = dot(_887, _891);
                                        float _900 = abs(_899);
                                        float _908 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _900)) * _900)) / (3.41759395599365234375 + ((4.1616725921630859375 + _900) * _900));
                                        float _919;
                                        if (_899 > 0.0)
                                        {
                                            _919 = _908;
                                        }
                                        else
                                        {
                                            _919 = (0.5 * inversesqrt(max(1.0 - (_899 * _899), 1.0000000116860974230803549289703e-07))) - _908;
                                        }
                                        float _922 = dot(_891, _894);
                                        float _923 = abs(_922);
                                        float _931 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _923)) * _923)) / (3.41759395599365234375 + ((4.1616725921630859375 + _923) * _923));
                                        float _942;
                                        if (_922 > 0.0)
                                        {
                                            _942 = _931;
                                        }
                                        else
                                        {
                                            _942 = (0.5 * inversesqrt(max(1.0 - (_922 * _922), 1.0000000116860974230803549289703e-07))) - _931;
                                        }
                                        float _946 = dot(_894, _897);
                                        float _947 = abs(_946);
                                        float _955 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _947)) * _947)) / (3.41759395599365234375 + ((4.1616725921630859375 + _947) * _947));
                                        float _966;
                                        if (_946 > 0.0)
                                        {
                                            _966 = _955;
                                        }
                                        else
                                        {
                                            _966 = (0.5 * inversesqrt(max(1.0 - (_946 * _946), 1.0000000116860974230803549289703e-07))) - _955;
                                        }
                                        float _970 = dot(_897, _887);
                                        float _971 = abs(_970);
                                        float _979 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _971)) * _971)) / (3.41759395599365234375 + ((4.1616725921630859375 + _971) * _971));
                                        float _990;
                                        if (_970 > 0.0)
                                        {
                                            _990 = _979;
                                        }
                                        else
                                        {
                                            _990 = (0.5 * inversesqrt(max(1.0 - (_970 * _970), 1.0000000116860974230803549289703e-07))) - _979;
                                        }
                                        vec3 _992 = (((cross(_887, _891) * _919) + (cross(_891, _894) * _942)) + (cross(_894, _897) * _966)) + (cross(_897, _887) * _990);
                                        vec3 _999;
                                        if (dot(_992, _867) < 0.0)
                                        {
                                            _999 = -_992;
                                        }
                                        else
                                        {
                                            _999 = _992;
                                        }
                                        float _1000 = length(_999);
                                        float _1008 = _870 / (lightPlace[_822].w * lightPlace[_822].w);
                                        float _1011 = clamp(1.0 - (_1008 * _1008), 0.0, 1.0);
                                        float _1014 = (4.0 * length(lightSide[_822].xyz)) * lightSide[_822].w;
                                        vec3 _1022 = reflect(-_616, _698);
                                        float _1023 = dot(_1022, lightAim[_822].xyz);
                                        float _1030;
                                        if (_1023 < (-0.001000000047497451305389404296875))
                                        {
                                            _1030 = _868 / _1023;
                                        }
                                        else
                                        {
                                            _1030 = sqrt(_870);
                                        }
                                        vec3 _1033 = (pass_TEXCOORD0 + (_1022 * _1030)) - lightPlace[_822].xyz;
                                        vec3 _1048 = ((lightPlace[_822].xyz + (lightSide[_822].xyz * clamp(dot(_1033, lightSide[_822].xyz) / max(dot(lightSide[_822].xyz, lightSide[_822].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_883 * clamp(dot(_1033, _883) / max(dot(_883, _883), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                                        float _1050 = max(length(_1048), 0.001000000047497451305389404296875);
                                        vec3 _1052 = vec3(_1050);
                                        vec3 _1060 = _1048 / _1052;
                                        float _1067 = clamp(dot(_698, _1060), 0.0, 1.0);
                                        vec3 _1069 = normalize(_1060 + _616);
                                        float _1071 = clamp(dot(_698, _1069), 0.0, 1.0);
                                        float _1074 = _712 * _712;
                                        float _1075 = _1074 * _1074;
                                        float _1079 = (((_1071 * _1075) - _1071) * _1071) + 1.0;
                                        float _1082 = _1074 / clamp(_1074 + clamp((sqrt(_1014) * 0.25) / _1050, 0.0, 1.0), 0.0, 1.0);
                                        float _1088 = 1.0 - _1075;
                                        vec3 _1116 = (((((_714 * lightColor[_822].xyz) * max(((_1000 * _1000) + dot(_698, _999)) / (_1000 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_1014, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_822].xyz * clamp(dot((-_1048) / _1052, lightAim[_822].xyz), 0.0, 1.0)) / vec3(max(_1050 * _1050, 0.00999999977648258209228515625))) * _1067) * ((_721 + ((vec3(clamp(50.0 * _721.y, 0.0, 1.0)) - _721) * pow(1.0 - clamp(dot(_616, _1069), 0.0, 1.0), 5.0))) * min((((_1075 / (_1079 * _1079)) * _1082) * _1082) * (0.5 / max((_1067 * sqrt(((_723 * _723) * _1088) + _1075)) + (_723 * sqrt(((_1067 * _1067) * _1088) + _1075)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _1011;
                                        _1118 = _1116 * _1011;
                                        break;
                                    } while(false);
                                    _1343 = _1118;
                                    break;
                                }
                                vec3 _1119 = lightPlace[_822].xyz - pass_TEXCOORD0;
                                float _1120 = dot(_1119, _1119);
                                bool _1121 = _845 == 3;
                                float _1128;
                                if (_1121)
                                {
                                    _1128 = max(length(lightSide[_822].xyz), 0.001000000047497451305389404296875);
                                }
                                else
                                {
                                    _1128 = 0.0;
                                }
                                float _1129 = lightPlace[_822].w + _1128;
                                if (_1120 > (_1129 * _1129))
                                {
                                    _1343 = vec3(0.0);
                                    break;
                                }
                                vec3 _1135 = reflect(-_616, _698);
                                vec3 _1182;
                                float _1183;
                                vec3 _1184;
                                if (_1121)
                                {
                                    vec3 _1140 = lightSide[_822].xyz / vec3(_1128);
                                    float _1141 = dot(_1119, _1140);
                                    float _1148 = max(sqrt(max(_1120 - (_1141 * _1141), 0.0)), max(lightAim[_822].w, 0.0500000007450580596923828125));
                                    vec3 _1152 = lightPlace[_822].xyz + (_1140 * clamp(-_1141, -_1128, _1128));
                                    vec3 _1153 = _1152 - pass_TEXCOORD0;
                                    float _1169 = dot(lightSide[_822].xyz, _1135);
                                    _1182 = lightPlace[_822].xyz + (lightSide[_822].xyz * clamp(((dot(_1135, _1119) * _1169) - dot(_1119, lightSide[_822].xyz)) / max(dot(lightSide[_822].xyz, lightSide[_822].xyz) - (_1169 * _1169), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                                    _1183 = ((atan((_1128 + _1141) / _1148) + atan((_1128 - _1141) / _1148)) / ((2.0 * _1128) * _1148)) * max(dot(_1153, _1153), max(lightAim[_822].w * lightAim[_822].w, 0.00999999977648258209228515625));
                                    _1184 = _1152;
                                }
                                else
                                {
                                    _1182 = lightPlace[_822].xyz;
                                    _1183 = 1.0;
                                    _1184 = lightPlace[_822].xyz;
                                }
                                vec3 _1185 = _1184 - pass_TEXCOORD0;
                                float _1186 = dot(_1185, _1185);
                                float _1188 = _1186 / (lightPlace[_822].w * lightPlace[_822].w);
                                float _1191 = clamp(1.0 - (_1188 * _1188), 0.0, 1.0);
                                vec3 _1198 = (lightColor[_822].xyz * ((_1191 * _1191) / max(_1186, max(lightAim[_822].w * lightAim[_822].w, 0.00999999977648258209228515625)))) * _1183;
                                vec3 _1201 = _1185 * inversesqrt(max(_1186, 9.9999999747524270787835121154785e-07));
                                vec3 _1214;
                                if (_845 == 1)
                                {
                                    float _1211 = clamp((dot(-_1201, lightAim[_822].xyz) - lightSide[_822].x) * lightSide[_822].y, 0.0, 1.0);
                                    _1214 = _1198 * (_1211 * _1211);
                                }
                                else
                                {
                                    _1214 = _1198;
                                }
                                bool _1219;
                                if (lightAim[_822].w <= 0.0)
                                {
                                    _1219 = _845 != 3;
                                }
                                else
                                {
                                    _1219 = false;
                                }
                                if (_1219)
                                {
                                    float _1223 = clamp(dot(_698, _1201), 0.0, 1.0);
                                    vec3 _1225 = normalize(_1201 + _616);
                                    float _1227 = clamp(dot(_698, _1225), 0.0, 1.0);
                                    float _1230 = _712 * _712;
                                    float _1231 = _1230 * _1230;
                                    float _1235 = (((_1227 * _1231) - _1227) * _1227) + 1.0;
                                    float _1237 = _1230 / clamp(_1230, 0.0, 1.0);
                                    float _1243 = 1.0 - _1231;
                                    _1343 = (_1214 * _1223) * (_714 + ((_721 + ((vec3(clamp(50.0 * _721.y, 0.0, 1.0)) - _721) * pow(1.0 - clamp(dot(_616, _1225), 0.0, 1.0), 5.0))) * min((((_1231 / (_1235 * _1235)) * _1237) * _1237) * (0.5 / max((_1223 * sqrt(((_723 * _723) * _1243) + _1231)) + (_723 * sqrt(((_1223 * _1223) * _1243) + _1231)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                    break;
                                }
                                vec3 _1271 = _1182 - pass_TEXCOORD0;
                                vec3 _1274 = (_1135 * dot(_1271, _1135)) - _1271;
                                vec3 _1281 = _1271 + (_1274 * clamp(lightAim[_822].w * inversesqrt(max(dot(_1274, _1274), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                                float _1283 = max(length(_1281), 0.001000000047497451305389404296875);
                                vec3 _1289 = _1281 / vec3(_1283);
                                float _1294 = clamp(dot(_698, _1289), 0.0, 1.0);
                                vec3 _1296 = normalize(_1289 + _616);
                                float _1298 = clamp(dot(_698, _1296), 0.0, 1.0);
                                float _1301 = _712 * _712;
                                float _1302 = _1301 * _1301;
                                float _1306 = (((_1298 * _1302) - _1298) * _1298) + 1.0;
                                float _1309 = _1301 / clamp(_1301 + clamp((lightAim[_822].w * 0.5) / _1283, 0.0, 1.0), 0.0, 1.0);
                                float _1315 = 1.0 - _1302;
                                _1343 = ((_1214 * clamp(dot(_698, _1201), 0.0, 1.0)) * _714) + ((_1214 * _1294) * ((_721 + ((vec3(clamp(50.0 * _721.y, 0.0, 1.0)) - _721) * pow(1.0 - clamp(dot(_616, _1296), 0.0, 1.0), 5.0))) * min((((_1302 / (_1306 * _1306)) * _1309) * _1309) * (0.5 / max((_1294 * sqrt(((_723 * _723) * _1315) + _1302)) + (_723 * sqrt(((_1294 * _1294) * _1315) + _1302)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                break;
                            } while(false);
                            _1345 = dot(_1343, vec3(0.333000004291534423828125));
                        }
                        else
                        {
                            _1345 = 0.0;
                        }
                        _821 = (_1345 > _817) ? _822 : _820;
                        _818 = max(_817, _1345);
                        _817 = _818;
                        _820 = _821;
                        _822++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                if (_820 < 0)
                {
                    _1359 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                _1359 = _197[(((int(lightColor[_820].w) >> 2) & 15) - 1) & 7];
                break;
            } while(false);
            _1361 = _1359 * _725;
            break;
        }
    }
    finalColor = vec4(_1361, 1.0);
    gl_FragDepth = _514;
}
