// Made from lit_plain.frag.hlsl by tools/build_shaders.py; edit that file instead. a8b9a59f272dc40b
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

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
in vec4 pass_TEXCOORD2;
in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _202 = texture(texture0, pass_TEXCOORD1);
    vec4 _206 = (_202 * colDiffuse) * pass_TEXCOORD2;
    vec3 _207 = _206.xyz;
    vec3 _212 = _207 * ((_207 * ((_207 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _217 = normalize(pass_TEXCOORD3);
    vec3 _221 = normalize(viewPos - pass_TEXCOORD0);
    float _234;
    if ((surfaceMaps & 1) != 0)
    {
        _234 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _234 = surfaceNumbers.x;
    }
    float _245;
    if ((surfaceMaps & 4) != 0)
    {
        _245 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _245 = surfaceNumbers.y;
    }
    float _255;
    if ((surfaceMaps & 8) != 0)
    {
        _255 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _255 = 1.0;
    }
    vec3 _307;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _270 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _271 = dFdx(pass_TEXCOORD0);
        vec2 _273 = dFdx(pass_TEXCOORD1);
        vec2 _274 = dFdy(pass_TEXCOORD1);
        vec3 _275 = cross(dFdy(pass_TEXCOORD0), _217);
        vec3 _276 = cross(_217, _271);
        vec3 _281 = (_275 * _273.x) + (_276 * _274.x);
        vec3 _286 = (_275 * _273.y) + (_276 * _274.y);
        float _295 = inversesqrt(max(max(dot(_281, _281), dot(_286, _286)), 9.9999996826552253889678874634872e-21)) * ((dot(_271, _275) < 0.0) ? (-1.0) : 1.0);
        _307 = normalize((((_281 * _295) * _270.x) - ((_286 * _295) * _270.y)) + (_217 * _270.z));
    }
    else
    {
        _307 = _217;
    }
    float _308 = clamp(_245, 0.07999999821186065673828125, 1.0);
    vec3 _309 = dFdx(_307);
    vec3 _310 = dFdy(_307);
    float _315 = _308 * _308;
    float _321 = sqrt(sqrt(clamp((_315 * _315) + min(0.25 * (dot(_309, _309) + dot(_310, _310)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _323 = _212 * (1.0 - _234);
    vec3 _325 = mix(vec3(0.039999999105930328369140625), _212, vec3(_234));
    vec3 _330 = normalize(sunDirection);
    float _331 = _321 * _321;
    float _332 = max(_331, 0.02999999932944774627685546875);
    vec3 _333 = _307 * _307;
    vec3 _357 = (((ambientCube[int(_307.x < 0.0)] * _333.x) + (ambientCube[(_307.y < 0.0) ? 3 : 2] * _333.y)) + (ambientCube[(_307.z < 0.0) ? 5 : 4] * _333.z)).xyz;
    float _405;
    vec3 _406;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _366 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _371 = _217 * _217;
        vec3 _399 = ((_366 * _366) * bakedRange) * clamp(_357 / max((((ambientCube[int(_217.x < 0.0)] * _371.x) + (ambientCube[(_217.y < 0.0) ? 3 : 2] * _371.y)) + (ambientCube[(_217.z < 0.0) ? 5 : 4] * _371.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _405 = clamp(dot(_399, vec3(0.333000004291534423828125)) / max(dot(_357, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _406 = _399;
    }
    else
    {
        _405 = 1.0;
        _406 = _357;
    }
    vec3 _408 = reflect(-_221, _307);
    vec4 _410 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _321) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _411 = _410.x;
    vec2 _421 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_411 * _411, exp2((-9.27999973297119140625) * max(dot(_307, _221), 0.001000000047497451305389404296875))) * _411) + _410.y)) + _410.zw;
    vec3 _480;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _439 = _408 * _408;
            _480 = (((ambientCube[int(_408.x < 0.0)] * _439.x) + (ambientCube[(_408.y < 0.0) ? 3 : 2] * _439.y)) + (ambientCube[(_408.z < 0.0) ? 5 : 4] * _439.z)).xyz;
            break;
        }
        float _468 = _408.y;
        _480 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_468, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _331, 0.0199999995529651641845703125 + _331, _468)));
        break;
    } while(false);
    vec3 _484 = ((_406 * _323) + ((_480 * _405) * ((_325 * _421.x) + vec3(_421.y * clamp(50.0 * _325.y, 0.0, 1.0))))) * _255;
    vec3 _807;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _494 = normalize(_330 + _221);
        vec3 _495 = cross(_307, _494);
        float _497 = clamp(dot(_330, _494), 0.0, 1.0);
        float _500 = clamp(dot(_307, _494), 0.0, 1.0) * _332;
        float _504 = _332 / (dot(_495, _495) + (_500 * _500));
        float _756;
        do
        {
            vec3 _525 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _526 = dFdx(_525);
            vec3 _527 = dFdy(_525);
            if (shadowsEnabled == 0)
            {
                _756 = 0.0;
                break;
            }
            float _533 = dot(_217, _330);
            if (_533 <= 0.0)
            {
                _756 = 1.0;
                break;
            }
            float _537 = _525.z;
            if (_537 > 1.0)
            {
                _756 = 0.0;
                break;
            }
            float _544 = 1.0 - (20.0 * shadowTexel);
            vec2 _548 = _525.xy - vec2(0.5);
            vec2 _553 = abs((_548 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _557 = max(_553.x, _553.y) * 2.0;
            bool _564;
            if (_557 >= _544)
            {
                _564 = shadowCount > 1;
            }
            else
            {
                _564 = false;
            }
            int _565 = int(_564);
            bool _566 = false;
            bool _567 = true;
            float _583;
            if (!_564)
            {
                _583 = _557;
            }
            else
            {
                vec2 _578 = abs((_548 * shadowAreas[1].x) + shadowAreas[1].yz);
                _583 = max(_578.x, _578.y) * 2.0;
            }
            if (_583 >= _544)
            {
                _756 = 0.0;
                break;
            }
            float _592 = _526.x;
            float _593 = _527.y;
            float _595 = _526.y;
            float _596 = _527.x;
            float _599 = _526.z;
            float _601 = _527.z;
            vec3 _631 = vec3(_526.xy * shadowAreas[_565].x, _599);
            vec3 _636 = vec3(_527.xy * shadowAreas[_565].x, _601);
            int _639 = 0;
            int _640 = 0;
            float _646 = shadowTexel * 0.75;
            float _647 = _537 - ((shadowTexelDepth / shadowAreas[_565].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_533 * _533, 1.0)) / _533, ((length(vec2((_599 * _593) - (_595 * _601), (_592 * _601) - (_599 * _596))) / max(abs((_592 * _593) - (_595 * _596)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _653 = abs(_631.xy) + abs(_636.xy);
            float _657 = max(max(_653.x, _653.y), 1.0000000116860974230803549289703e-07);
            float _660 = min(1.0, (10.0 * shadowTexel) / _657);
            float _661 = 0.560000002384185791015625 * _660;
            vec3 _662 = _631 * _661;
            float _663 = 0.189999997615814208984375 * _660;
            vec3 _664 = _631 * _663;
            vec3 _665 = _636 * _661;
            vec3 _666 = _636 * _663;
            float _668 = shadowTexel * (-0.75);
            vec3 _670 = (_664 + _665) + vec3(_668, _668, 0.0);
            vec2 _674 = vec2(float(_565 - 2 * (_565 / 2)), 0.0) + vec3(((_548 * shadowAreas[_565].x) + vec2(0.5)) + shadowAreas[_565].yz, _647).xy;
            vec3 _687 = (_662 - _666) + vec3(_646, _668, 0.0);
            vec3 _701 = (_666 - _662) + vec3(_668, _646, 0.0);
            vec3 _715 = (vec3(_646, _646, 0.0) - _664) - _665;
            float _728 = 2.5 * shadowTexel;
            float _739 = clamp(((((((textureLod(shadowMap, vec3((_674 + _670.xy) * shadowSpace, _647 + min(_670.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_674 + _687.xy) * shadowSpace, _647 + min(_687.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_674 + _701.xy) * shadowSpace, _647 + min(_701.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_674 + _715.xy) * shadowSpace, _647 + min(_715.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _728 / clamp(1.5 * _657, shadowTexel * 0.3125, _728), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _740 = 2;
            int _741 = 1;
            float _755;
            if ((_564 ? 2 : 1) < shadowCount)
            {
                _755 = 1.0 - _739;
            }
            else
            {
                _755 = (1.0 - _739) * clamp((_544 - _583) * 8.3333339691162109375, 0.0, 1.0);
            }
            _756 = _755;
            break;
        } while(false);
        float _803;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _803 = 1.0;
                break;
            }
            vec2 _780 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _782 = abs(_780 - vec2(0.5));
            _803 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _780, 0.0).x, clamp((0.5 - max(_782.x, _782.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _807 = _484 + (((sunColor * clamp(dot(_307, _330), 0.0, 1.0)) * (_323 + (_325 * min((_504 * _504) / (max(_497 * _497, 0.100000001490116119384765625) * ((_332 * 4.0) + 2.0)), 64.0)))) * ((1.0 - _756) * _803));
    }
    else
    {
        _807 = _484;
    }
    vec3 _809;
    _809 = _807;
    vec3 _810;
    int _812 = 0;
    for (;;)
    {
        bool _822;
        if (_812 < 32)
        {
            _822 = _812 < lightCount;
        }
        else
        {
            _822 = false;
        }
        if (_822)
        {
            vec3 _827 = lightPlace[_812].xyz - pass_TEXCOORD0;
            float _828 = dot(_827, _827);
            float _831 = lightPlace[_812].w * lightPlace[_812].w;
            if (_828 < _831)
            {
                int _842 = int(lightColor[_812].w);
                int _843 = _842 & 3;
                vec3 _856;
                if (_843 >= 2)
                {
                    _856 = _827 + (lightSide[_812].xyz * clamp((-dot(_827, lightSide[_812].xyz)) / max(dot(lightSide[_812].xyz, lightSide[_812].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _856 = _827;
                }
                float _857 = dot(_856, _856);
                vec3 _860 = _856 * inversesqrt(max(_857, 9.9999999747524270787835121154785e-07));
                float _861 = _828 / _831;
                float _864 = clamp(1.0 - (_861 * _861), 0.0, 1.0);
                float _870 = (_864 * _864) / max(_857, max(lightAim[_812].w * lightAim[_812].w, 0.00999999977648258209228515625));
                float _894;
                if (_843 == 1)
                {
                    float _882 = clamp((dot(-_860, lightAim[_812].xyz) - lightSide[_812].x) * lightSide[_812].y, 0.0, 1.0);
                    _894 = _870 * (_882 * _882);
                }
                else
                {
                    float _893;
                    if (_843 == 2)
                    {
                        _893 = _870 * clamp(-dot(_860, lightAim[_812].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _893 = _870;
                    }
                    _894 = _893;
                }
                bvec3 _897 = bvec3((_842 & 64) != 0);
                vec3 _905 = normalize(_860 + _221);
                vec3 _906 = cross(_307, _905);
                float _908 = clamp(dot(_860, _905), 0.0, 1.0);
                float _911 = clamp(dot(_307, _905), 0.0, 1.0) * _332;
                float _915 = _332 / (dot(_906, _906) + (_911 * _911));
                _810 = _809 + ((min(lightColor[_812].xyz * _894, vec3(1000.0)) * clamp(dot(_307, _860), 0.0, 1.0)) * (vec3(_897.x ? vec3(0.0).x : _323.x, _897.y ? vec3(0.0).y : _323.y, _897.z ? vec3(0.0).z : _323.z) + (_325 * min((_915 * _915) / (max(_908 * _908, 0.100000001490116119384765625) * ((_332 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _810 = _809;
            }
            _809 = _810;
            _812++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _947;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _940 = texture(texture5, pass_TEXCOORD1).xyz;
        _947 = surfaceGlow.xyz * (_940 * ((_940 * ((_940 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _947 = surfaceGlow.xyz;
    }
    vec3 _951 = (_809 + _947) * exposure;
    vec3 _1024;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1024 = _951;
            break;
        }
        vec3 _959 = pass_TEXCOORD0 - viewPos;
        float _961 = max(length(_959), 0.001000000047497451305389404296875);
        float _963 = dot(_959, sunDirection) / _961;
        float _966 = airAhead * airAhead;
        float _972 = inversesqrt(max((1.0 + _966) - ((2.0 * airAhead) * _963), 9.9999997473787516355514526367188e-05));
        float _1001 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1004 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1005 = _1004 - _1001;
        float _1019;
        if (abs(_1005) > 0.001000000047497451305389404296875)
        {
            _1019 = (exp(-_1001) - exp(-_1004)) / _1005;
        }
        else
        {
            _1019 = exp(-_1001);
        }
        _1024 = mix(((airEven * (1.0 + (_963 * _963))) + (airForward * ((((1.0 - _966) * _972) * _972) * _972))) + airAround, _951, exp((-airHides) * (_961 * _1019)));
        break;
    } while(false);
    vec3 _1062;
    if (isUnbounded != 0)
    {
        _1062 = _1024;
    }
    else
    {
        vec3 _1061;
        do
        {
            float _1037 = max(_1024.x, max(_1024.y, _1024.z));
            if (_1037 < 0.7599999904632568359375)
            {
                _1061 = _1024;
                break;
            }
            float _1043 = 1.0 - (0.0576000027358531951904296875 / (_1037 + (-0.519999980926513671875)));
            _1061 = mix(mix(vec3(_1043), (_1024 * _1043) / vec3(_1037), vec3(1.0 / ((0.1500000059604644775390625 * (_1037 - _1043)) + 1.0))), mix(_1024, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1024, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1024)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1062 = _1061;
    }
    vec3 _1134;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1134 = _1062;
            break;
        }
        vec3 _1070 = pass_TEXCOORD0 - viewPos;
        vec2 _1071 = _1070.xz;
        float _1076 = sqrt(dot(_1071, _1071) * dot(sunDirection.xz, sunDirection.xz));
        float _1084;
        if (_1076 > 9.9999997473787516355514526367188e-05)
        {
            _1084 = clamp(dot(_1071, sunDirection.xz) / _1076, 0.0, 1.0);
        }
        else
        {
            _1084 = 0.0;
        }
        float _1111 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1114 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1115 = _1114 - _1111;
        float _1129;
        if (abs(_1115) > 0.001000000047497451305389404296875)
        {
            _1129 = (exp(-_1111) - exp(-_1114)) / _1115;
        }
        else
        {
            _1129 = exp(-_1111);
        }
        _1134 = mix(mix(fogColor, fogSunColor, vec3(_1084)) + (fogGlow * pow(clamp(dot(normalize(_1070), sunDirection), 0.0, 1.0), 12.0)), _1062, vec3(exp(((-fogThickness) * length(_1070)) * _1129)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1134, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _206.w);
}
