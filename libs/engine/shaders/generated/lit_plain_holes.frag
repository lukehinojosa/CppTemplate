// Made from lit_plain_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 45b421ab4dc94f31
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
uniform sampler2D texture5;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
in vec4 pass_TEXCOORD2;
in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _197 = texture(texture0, pass_TEXCOORD1);
    vec4 _201 = (_197 * colDiffuse) * pass_TEXCOORD2;
    float _202 = _201.w;
    if (_202 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _208 = _201.xyz;
    vec3 _213 = _208 * ((_208 * ((_208 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _218 = normalize(pass_TEXCOORD3);
    vec3 _222 = normalize(viewPos - pass_TEXCOORD0);
    float _235;
    if ((surfaceMaps & 1) != 0)
    {
        _235 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _235 = surfaceNumbers.x;
    }
    float _246;
    if ((surfaceMaps & 4) != 0)
    {
        _246 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _246 = surfaceNumbers.y;
    }
    float _256;
    if ((surfaceMaps & 8) != 0)
    {
        _256 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _256 = 1.0;
    }
    vec3 _308;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _271 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _272 = dFdx(pass_TEXCOORD0);
        vec2 _274 = dFdx(pass_TEXCOORD1);
        vec2 _275 = dFdy(pass_TEXCOORD1);
        vec3 _276 = cross(dFdy(pass_TEXCOORD0), _218);
        vec3 _277 = cross(_218, _272);
        vec3 _282 = (_276 * _274.x) + (_277 * _275.x);
        vec3 _287 = (_276 * _274.y) + (_277 * _275.y);
        float _296 = inversesqrt(max(max(dot(_282, _282), dot(_287, _287)), 9.9999996826552253889678874634872e-21)) * ((dot(_272, _276) < 0.0) ? (-1.0) : 1.0);
        _308 = normalize((((_282 * _296) * _271.x) - ((_287 * _296) * _271.y)) + (_218 * _271.z));
    }
    else
    {
        _308 = _218;
    }
    float _309 = clamp(_246, 0.07999999821186065673828125, 1.0);
    vec3 _310 = dFdx(_308);
    vec3 _311 = dFdy(_308);
    float _316 = _309 * _309;
    float _322 = sqrt(sqrt(clamp((_316 * _316) + min(0.25 * (dot(_310, _310) + dot(_311, _311)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _324 = _213 * (1.0 - _235);
    vec3 _326 = mix(vec3(0.039999999105930328369140625), _213, vec3(_235));
    vec3 _331 = normalize(sunDirection);
    float _332 = _322 * _322;
    float _333 = max(_332, 0.02999999932944774627685546875);
    vec3 _334 = _308 * _308;
    vec3 _358 = (((ambientCube[int(_308.x < 0.0)] * _334.x) + (ambientCube[(_308.y < 0.0) ? 3 : 2] * _334.y)) + (ambientCube[(_308.z < 0.0) ? 5 : 4] * _334.z)).xyz;
    float _406;
    vec3 _407;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _367 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _372 = _218 * _218;
        vec3 _400 = ((_367 * _367) * bakedRange) * clamp(_358 / max((((ambientCube[int(_218.x < 0.0)] * _372.x) + (ambientCube[(_218.y < 0.0) ? 3 : 2] * _372.y)) + (ambientCube[(_218.z < 0.0) ? 5 : 4] * _372.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _406 = clamp(dot(_400, vec3(0.333000004291534423828125)) / max(dot(_358, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _407 = _400;
    }
    else
    {
        _406 = 1.0;
        _407 = _358;
    }
    vec3 _409 = reflect(-_222, _308);
    vec4 _411 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _322) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _412 = _411.x;
    vec2 _422 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_412 * _412, exp2((-9.27999973297119140625) * max(dot(_308, _222), 0.001000000047497451305389404296875))) * _412) + _411.y)) + _411.zw;
    vec3 _481;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _440 = _409 * _409;
            _481 = (((ambientCube[int(_409.x < 0.0)] * _440.x) + (ambientCube[(_409.y < 0.0) ? 3 : 2] * _440.y)) + (ambientCube[(_409.z < 0.0) ? 5 : 4] * _440.z)).xyz;
            break;
        }
        float _469 = _409.y;
        _481 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_469, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _332, 0.0199999995529651641845703125 + _332, _469)));
        break;
    } while(false);
    vec3 _485 = ((_407 * _324) + ((_481 * _406) * ((_326 * _422.x) + vec3(_422.y * clamp(50.0 * _326.y, 0.0, 1.0))))) * _256;
    vec3 _761;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _495 = normalize(_331 + _222);
        vec3 _496 = cross(_308, _495);
        float _498 = clamp(dot(_331, _495), 0.0, 1.0);
        float _501 = clamp(dot(_308, _495), 0.0, 1.0) * _333;
        float _505 = _333 / (dot(_496, _496) + (_501 * _501));
        float _757;
        do
        {
            vec3 _526 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _527 = dFdx(_526);
            vec3 _528 = dFdy(_526);
            if (shadowsEnabled == 0)
            {
                _757 = 0.0;
                break;
            }
            float _534 = dot(_218, _331);
            if (_534 <= 0.0)
            {
                _757 = 1.0;
                break;
            }
            float _538 = _526.z;
            if (_538 > 1.0)
            {
                _757 = 0.0;
                break;
            }
            float _545 = 1.0 - (20.0 * shadowTexel);
            vec2 _549 = _526.xy - vec2(0.5);
            vec2 _554 = abs((_549 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _558 = max(_554.x, _554.y) * 2.0;
            bool _565;
            if (_558 >= _545)
            {
                _565 = shadowCount > 1;
            }
            else
            {
                _565 = false;
            }
            int _566 = int(_565);
            bool _567 = false;
            bool _568 = true;
            float _584;
            if (!_565)
            {
                _584 = _558;
            }
            else
            {
                vec2 _579 = abs((_549 * shadowAreas[1].x) + shadowAreas[1].yz);
                _584 = max(_579.x, _579.y) * 2.0;
            }
            if (_584 >= _545)
            {
                _757 = 0.0;
                break;
            }
            float _593 = _527.x;
            float _594 = _528.y;
            float _596 = _527.y;
            float _597 = _528.x;
            float _600 = _527.z;
            float _602 = _528.z;
            vec3 _632 = vec3(_527.xy * shadowAreas[_566].x, _600);
            vec3 _637 = vec3(_528.xy * shadowAreas[_566].x, _602);
            int _640 = 0;
            int _641 = 0;
            float _647 = shadowTexel * 0.75;
            float _648 = _538 - ((shadowTexelDepth / shadowAreas[_566].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_534 * _534, 1.0)) / _534, ((length(vec2((_600 * _594) - (_596 * _602), (_593 * _602) - (_600 * _597))) / max(abs((_593 * _594) - (_596 * _597)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _654 = abs(_632.xy) + abs(_637.xy);
            float _658 = max(max(_654.x, _654.y), 1.0000000116860974230803549289703e-07);
            float _661 = min(1.0, (10.0 * shadowTexel) / _658);
            float _662 = 0.560000002384185791015625 * _661;
            vec3 _663 = _632 * _662;
            float _664 = 0.189999997615814208984375 * _661;
            vec3 _665 = _632 * _664;
            vec3 _666 = _637 * _662;
            vec3 _667 = _637 * _664;
            float _669 = shadowTexel * (-0.75);
            vec3 _671 = (_665 + _666) + vec3(_669, _669, 0.0);
            vec2 _675 = vec2(float(_566 - 2 * (_566 / 2)), 0.0) + vec3(((_549 * shadowAreas[_566].x) + vec2(0.5)) + shadowAreas[_566].yz, _648).xy;
            vec3 _688 = (_663 - _667) + vec3(_647, _669, 0.0);
            vec3 _702 = (_667 - _663) + vec3(_669, _647, 0.0);
            vec3 _716 = (vec3(_647, _647, 0.0) - _665) - _666;
            float _729 = 2.5 * shadowTexel;
            float _740 = clamp(((((((textureLod(shadowMap, vec3((_675 + _671.xy) * shadowSpace, _648 + min(_671.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_675 + _688.xy) * shadowSpace, _648 + min(_688.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_675 + _702.xy) * shadowSpace, _648 + min(_702.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_675 + _716.xy) * shadowSpace, _648 + min(_716.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _729 / clamp(1.5 * _658, shadowTexel * 0.3125, _729), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _741 = 2;
            int _742 = 1;
            float _756;
            if ((_565 ? 2 : 1) < shadowCount)
            {
                _756 = 1.0 - _740;
            }
            else
            {
                _756 = (1.0 - _740) * clamp((_545 - _584) * 8.3333339691162109375, 0.0, 1.0);
            }
            _757 = _756;
            break;
        } while(false);
        _761 = _485 + (((sunColor * clamp(dot(_308, _331), 0.0, 1.0)) * (_324 + (_326 * min((_505 * _505) / (max(_498 * _498, 0.100000001490116119384765625) * ((_333 * 4.0) + 2.0)), 64.0)))) * (1.0 - _757));
    }
    else
    {
        _761 = _485;
    }
    vec3 _763;
    _763 = _761;
    vec3 _764;
    int _766 = 0;
    for (;;)
    {
        bool _776;
        if (_766 < 32)
        {
            _776 = _766 < lightCount;
        }
        else
        {
            _776 = false;
        }
        if (_776)
        {
            vec3 _781 = lightPlace[_766].xyz - pass_TEXCOORD0;
            float _782 = dot(_781, _781);
            float _785 = lightPlace[_766].w * lightPlace[_766].w;
            if (_782 < _785)
            {
                int _796 = int(lightColor[_766].w);
                int _797 = _796 & 3;
                vec3 _810;
                if (_797 >= 2)
                {
                    _810 = _781 + (lightSide[_766].xyz * clamp((-dot(_781, lightSide[_766].xyz)) / max(dot(lightSide[_766].xyz, lightSide[_766].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _810 = _781;
                }
                float _811 = dot(_810, _810);
                vec3 _814 = _810 * inversesqrt(max(_811, 9.9999999747524270787835121154785e-07));
                float _815 = _782 / _785;
                float _818 = clamp(1.0 - (_815 * _815), 0.0, 1.0);
                float _824 = (_818 * _818) / max(_811, max(lightAim[_766].w * lightAim[_766].w, 0.00999999977648258209228515625));
                float _848;
                if (_797 == 1)
                {
                    float _836 = clamp((dot(-_814, lightAim[_766].xyz) - lightSide[_766].x) * lightSide[_766].y, 0.0, 1.0);
                    _848 = _824 * (_836 * _836);
                }
                else
                {
                    float _847;
                    if (_797 == 2)
                    {
                        _847 = _824 * clamp(-dot(_814, lightAim[_766].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _847 = _824;
                    }
                    _848 = _847;
                }
                bvec3 _851 = bvec3((_796 & 64) != 0);
                vec3 _859 = normalize(_814 + _222);
                vec3 _860 = cross(_308, _859);
                float _862 = clamp(dot(_814, _859), 0.0, 1.0);
                float _865 = clamp(dot(_308, _859), 0.0, 1.0) * _333;
                float _869 = _333 / (dot(_860, _860) + (_865 * _865));
                _764 = _763 + ((min(lightColor[_766].xyz * _848, vec3(1000.0)) * clamp(dot(_308, _814), 0.0, 1.0)) * (vec3(_851.x ? vec3(0.0).x : _324.x, _851.y ? vec3(0.0).y : _324.y, _851.z ? vec3(0.0).z : _324.z) + (_326 * min((_869 * _869) / (max(_862 * _862, 0.100000001490116119384765625) * ((_333 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _764 = _763;
            }
            _763 = _764;
            _766++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _901;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _894 = texture(texture5, pass_TEXCOORD1).xyz;
        _901 = surfaceGlow.xyz * (_894 * ((_894 * ((_894 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _901 = surfaceGlow.xyz;
    }
    vec3 _905 = (_763 + _901) * exposure;
    vec3 _978;
    do
    {
        if (airHides.y <= 0.0)
        {
            _978 = _905;
            break;
        }
        vec3 _913 = pass_TEXCOORD0 - viewPos;
        float _915 = max(length(_913), 0.001000000047497451305389404296875);
        float _917 = dot(_913, sunDirection) / _915;
        float _920 = airAhead * airAhead;
        float _926 = inversesqrt(max((1.0 + _920) - ((2.0 * airAhead) * _917), 9.9999997473787516355514526367188e-05));
        float _955 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _958 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _959 = _958 - _955;
        float _973;
        if (abs(_959) > 0.001000000047497451305389404296875)
        {
            _973 = (exp(-_955) - exp(-_958)) / _959;
        }
        else
        {
            _973 = exp(-_955);
        }
        _978 = mix(((airEven * (1.0 + (_917 * _917))) + (airForward * ((((1.0 - _920) * _926) * _926) * _926))) + airAround, _905, exp((-airHides) * (_915 * _973)));
        break;
    } while(false);
    vec3 _1016;
    if (isUnbounded != 0)
    {
        _1016 = _978;
    }
    else
    {
        vec3 _1015;
        do
        {
            float _991 = max(_978.x, max(_978.y, _978.z));
            if (_991 < 0.7599999904632568359375)
            {
                _1015 = _978;
                break;
            }
            float _997 = 1.0 - (0.0576000027358531951904296875 / (_991 + (-0.519999980926513671875)));
            _1015 = mix(mix(vec3(_997), (_978 * _997) / vec3(_991), vec3(1.0 / ((0.1500000059604644775390625 * (_991 - _997)) + 1.0))), mix(_978, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_978, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _978)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1016 = _1015;
    }
    vec3 _1088;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1088 = _1016;
            break;
        }
        vec3 _1024 = pass_TEXCOORD0 - viewPos;
        vec2 _1025 = _1024.xz;
        float _1030 = sqrt(dot(_1025, _1025) * dot(sunDirection.xz, sunDirection.xz));
        float _1038;
        if (_1030 > 9.9999997473787516355514526367188e-05)
        {
            _1038 = clamp(dot(_1025, sunDirection.xz) / _1030, 0.0, 1.0);
        }
        else
        {
            _1038 = 0.0;
        }
        float _1065 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1068 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1069 = _1068 - _1065;
        float _1083;
        if (abs(_1069) > 0.001000000047497451305389404296875)
        {
            _1083 = (exp(-_1065) - exp(-_1068)) / _1069;
        }
        else
        {
            _1083 = exp(-_1065);
        }
        _1088 = mix(mix(fogColor, fogSunColor, vec3(_1038)) + (fogGlow * pow(clamp(dot(normalize(_1024), sunDirection), 0.0, 1.0), 12.0)), _1016, vec3(exp(((-fogThickness) * length(_1024)) * _1083)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1088, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _202);
}
