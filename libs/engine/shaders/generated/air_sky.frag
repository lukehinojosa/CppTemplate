// Made from air_sky.frag.hlsl by tools/build_shaders.py; edit that file instead. 3e9065105eacf888
uniform float airRadius;
uniform float airTop;
uniform float airSunSize;
uniform float airForwards;
uniform float airHeight;
uniform float airSunUp;
uniform float airInside;
uniform float airShare;
uniform float airHorizon;
uniform float airPad0;
uniform float airPad6;
uniform float airPad7;
uniform vec3 sunDirection;
uniform float discAmount;
uniform vec2 sunHeading;
uniform float stars;
uniform int isUnbounded;
uniform vec3 sunlight;
uniform float airPad1;
uniform vec3 groundColor;
uniform float airPad2;
uniform vec3 nightAbove;
uniform float airPad3;
uniform vec3 nightLevel;
uniform float airPad4;
uniform vec3 eye;
uniform float airPad5;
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
uniform vec4 mistAcross;
uniform vec4 mistUpward;
uniform vec4 mistAhead;
uniform vec4 mistTile;
uniform vec3 mistEye;
uniform float mistSpare;

uniform sampler2D texture1;
uniform sampler2D texture0;
uniform sampler2D mistMap;

in vec3 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _174 = normalize(pass_TEXCOORD0);
    vec3 _175 = fwidth(_174);
    float _176 = length(_175);
    float _179 = dot(_174, sunDirection);
    float _182 = _174.y;
    float _187 = airRadius + airHeight;
    float _188 = _187 * _182;
    float _189 = 2.0 * airRadius;
    float _190 = airHeight + _189;
    float _191 = airHeight * _190;
    float _192 = _188 * _188;
    float _193 = _192 - _191;
    bool _194 = _182 < 0.0;
    bool _198;
    if (_194)
    {
        _198 = _193 > 0.0;
    }
    else
    {
        _198 = false;
    }
    float _205;
    if (_198)
    {
        _205 = _191 / (sqrt(_193) - _188);
    }
    else
    {
        _205 = -1.0;
    }
    bool _208 = airInside > 0.0;
    float _507;
    float _508;
    float _509;
    vec3 _510;
    float _511;
    vec3 _512;
    if (_208)
    {
        vec2 _421 = _174.xz;
        bool _430 = _205 >= 0.0;
        float _432 = acos(clamp(_182, -1.0, 1.0));
        float _450;
        if (_430)
        {
            _450 = sqrt(clamp((_432 - airHorizon) / (3.1415927410125732421875 - airHorizon), 0.0, 1.0));
        }
        else
        {
            _450 = 1.0 - sqrt(clamp(1.0 - (_432 / airHorizon), 0.0, 1.0));
        }
        float _452 = 64.5;
        float _453 = 0.5;
        vec3 _506;
        if (_430)
        {
            _506 = vec3(1.0);
        }
        else
        {
            float _471 = sqrt(_191);
            float _476 = sqrt(airTop * (airTop + _189));
            float _477 = airTop - airHeight;
            float _481 = _187 * max(_182, (-_471) / _187);
            _506 = textureLod(texture1, (vec2(0.5, 3.5) + (clamp(vec2(((sqrt(max((_481 * _481) - ((airHeight - airTop) * (_190 + airTop)), 0.0)) - _481) - _477) / ((_471 + _476) - _477), _471 / _476), vec2(0.0), vec2(1.0)) * vec2(191.0, 47.0))) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625;
        }
        _507 = airSunUp;
        _508 = _182;
        _509 = airHeight;
        _510 = _506;
        _511 = _205;
        _512 = textureLod(texture0, vec2(0.5 + (sqrt(clamp(0.5 - (0.5 * (dot(_421, sunHeading) / max(length(_421), 9.9999997473787516355514526367188e-06))), 0.0, 1.0)) * 191.0), (_430 ? 64.5 : 0.5) + (_450 * 63.0)) * vec2(0.0052083334885537624359130859375, 0.0078125), 0.0).xyz;
    }
    else
    {
        float _217 = _192 - ((airHeight - airTop) * (_190 + airTop));
        bool _221;
        if (_194)
        {
            _221 = _217 > 0.0;
        }
        else
        {
            _221 = false;
        }
        float _415;
        float _416;
        vec3 _417;
        float _418;
        vec3 _419;
        if (_221)
        {
            float _226 = (-_188) - sqrt(_217);
            float _227 = _188 + _226;
            float _228 = airRadius + airTop;
            float _229 = _227 / _228;
            float _232 = (_187 * airSunUp) + (_226 * _179);
            float _254;
            if (_205 >= 0.0)
            {
                float _239 = airTop * (airTop + _189);
                float _241 = (_227 * _227) - _239;
                bool _246;
                if (_229 < 0.0)
                {
                    _246 = _241 > 0.0;
                }
                else
                {
                    _246 = false;
                }
                float _253;
                if (_246)
                {
                    _253 = _239 / (sqrt(_241) - _227);
                }
                else
                {
                    _253 = -1.0;
                }
                _254 = _253;
            }
            else
            {
                _254 = -1.0;
            }
            float _263;
            if (_254 >= 0.0)
            {
                _263 = _254;
            }
            else
            {
                _263 = sqrt(max(_227 * _227, 0.0)) - _227;
            }
            float _265 = airTop * (airTop + _189);
            float _268 = 0.0596831031143665313720703125 * (1.0 + (_179 * _179));
            float _271 = airForwards * airForwards;
            float _280 = (0.079577468335628509521484375 * (1.0 - _271)) / pow(max((1.0 + _271) - ((2.0 * airForwards) * _179), 9.9999997473787516355514526367188e-05), 1.5);
            vec3 _282;
            vec3 _285;
            _282 = vec3(0.0);
            _285 = vec3(1.0);
            float _287 = 0.0;
            int _289 = 0;
            for (; _289 < 32; )
            {
                float _288 = _263 * ((float(_289) + 1.0) * 0.03125);
                float _297 = (_287 + _288) * 0.5;
                float _301 = _297 * (((2.0 * _228) * _229) + _297);
                float _309 = max((_265 + _301) / (sqrt(max((_228 * _228) + _301, 0.0)) + airRadius), 0.0);
                float _312 = airRadius + _309;
                float _314 = clamp((_232 + (_297 * _179)) / _312, -1.0, 1.0);
                float _317 = sqrt(clamp(_309 / airTop, 0.0, 1.0));
                vec2 _322 = clamp(vec2(_317, 0.0), vec2(0.0), vec2(1.0)) * vec2(255.0, 0.0);
                vec3 _328 = textureLod(texture1, (vec2(0.5) + _322) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625;
                vec3 _336 = textureLod(texture1, (vec2(0.5, 1.5) + _322) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625;
                vec3 _344 = textureLod(texture1, (vec2(0.5, 2.5) + _322) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625;
                float _348 = _309 + _189;
                float _350 = sqrt(_309 * _348);
                float _352 = (-_350) / _312;
                float _353 = sqrt(_265);
                float _354 = airTop - _309;
                float _356 = _312 * max(_314, _352);
                vec3 _409 = exp((-_344) * (_288 - _287));
                vec3 _414 = ((((((_328 * _268) + (_336 * _280)) * ((textureLod(texture1, (vec2(0.5, 3.5) + (clamp(vec2(((sqrt(max((_356 * _356) - ((_309 - airTop) * (_348 + airTop)), 0.0)) - _356) - _354) / ((_350 + _353) - _354), _350 / _353), vec2(0.0), vec2(1.0)) * vec2(191.0, 47.0))) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625) * clamp(((_314 - _352) / (2.0 * airSunSize)) + 0.5, 0.0, 1.0))) + ((_328 + _336) * (textureLod(texture1, (vec2(192.5, 3.5) + (clamp(vec2((_314 * 0.5) + 0.5, _317), vec2(0.0), vec2(1.0)) * vec2(31.0, 15.0))) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625))) * _285) * (vec3(1.0) - _409)) / max(_344, vec3(9.999999717180685365747194737196e-10));
                _282 += _414;
                _285 *= _409;
                _287 = _288;
                _289++;
                continue;
            }
            _415 = _232 / _228;
            _416 = _229;
            _417 = _285;
            _418 = _254;
            _419 = _282;
        }
        else
        {
            _415 = airSunUp;
            _416 = _182;
            _417 = vec3(1.0);
            _418 = _205;
            _419 = vec3(0.0);
        }
        _507 = _415;
        _508 = _416;
        _509 = _221 ? airTop : airHeight;
        _510 = _417;
        _511 = _418;
        _512 = _419;
    }
    bool _526 = _511 >= 0.0;
    vec3 _530 = (_512 * sunlight) + (mix(nightLevel, nightAbove, vec3(sqrt(clamp(_182, 0.0, 1.0)))) * (airShare * (_526 ? 0.2999999821186065673828125 : 1.0)));
    vec3 _892;
    vec3 _893;
    if (_526)
    {
        vec3 _701;
        if (_208)
        {
            float _632 = airRadius + _509;
            float _639 = airTop + _189;
            float _641 = sqrt(airTop * _639);
            float _643 = airRadius * max((-((_632 * _508) + _511)) / airRadius, -0.0);
            float _666 = _509 + _189;
            float _668 = sqrt(_509 * _666);
            float _669 = airTop - _509;
            float _673 = _632 * max(-_508, (-_668) / _632);
            _701 = clamp((textureLod(texture1, (vec2(0.5, 3.5) + (clamp(vec2(((sqrt(max((_643 * _643) - ((-airTop) * _639), 0.0)) - _643) - airTop) / (_641 - airTop), 0.0), vec2(0.0), vec2(1.0)) * vec2(191.0, 47.0))) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625) / max(textureLod(texture1, (vec2(0.5, 3.5) + (clamp(vec2(((sqrt(max((_673 * _673) - ((_509 - airTop) * (_666 + airTop)), 0.0)) - _673) - _669) / ((_668 + _641) - _669), _668 / _641), vec2(0.0), vec2(1.0)) * vec2(191.0, 47.0))) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625, vec3(9.9999999747524270787835121154785e-07)), vec3(0.0), vec3(1.0));
        }
        else
        {
            _701 = _510;
        }
        float _707 = clamp((((airRadius + _509) * _507) + (_511 * _179)) / airRadius, -1.0, 1.0);
        float _710 = airTop + _189;
        float _714 = airRadius * max(_707, -0.0);
        float _770 = eye.y - (airHeight * 1000.0);
        vec3 _777 = vec3(eye.x + ((_174.x * _205) * 1000.0), _770, eye.z + ((_174.z * _205) * 1000.0));
        vec3 _781 = (sunlight * ((((textureLod(texture1, (vec2(0.5, 3.5) + (clamp(vec2(((sqrt(max((_714 * _714) - ((-airTop) * _710), 0.0)) - _714) - airTop) / (sqrt(airTop * _710) - airTop), 0.0), vec2(0.0), vec2(1.0)) * vec2(191.0, 47.0))) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625) * clamp((_707 / (2.0 * airSunSize)) + 0.5, 0.0, 1.0)) * (max(_707, 0.0) * 0.3183098733425140380859375)) + ((textureLod(texture1, (vec2(192.5, 3.5) + (clamp(vec2((_707 * 0.5) + 0.5, 0.0), vec2(0.0), vec2(1.0)) * vec2(31.0, 15.0))) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625) * 2.0))) * groundColor;
        vec3 _804;
        do
        {
            if (mistAhead.w <= 0.0)
            {
                _804 = eye;
                break;
            }
            vec3 _792 = _777 - mistEye;
            _804 = mistEye + (_792 * min(1.0 / max(dot(_792, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
            break;
        } while(false);
        float _808;
        vec3 _874;
        do
        {
            _808 = fogThickness;
            if (_808 <= 0.0)
            {
                _874 = _781;
                break;
            }
            vec3 _812 = _777 - _804;
            float _817 = sqrt(dot(_812, _812) * dot(sunDirection.xz, sunDirection.xz));
            float _826;
            if (_817 > 9.9999997473787516355514526367188e-05)
            {
                _826 = clamp(dot(_812.xz, sunDirection.xz) / _817, 0.0, 1.0);
            }
            else
            {
                _826 = 0.0;
            }
            float _851 = max((_804.y - fogFloor) * fogThinning, -4.0);
            float _854 = max((_770 - fogFloor) * fogThinning, -4.0);
            float _855 = _854 - _851;
            float _869;
            if (abs(_855) > 0.001000000047497451305389404296875)
            {
                _869 = (exp(-_851) - exp(-_854)) / _855;
            }
            else
            {
                _869 = exp(-_851);
            }
            _874 = mix(mix(fogColor, fogSunColor, vec3(_826)) + (fogGlow * pow(clamp(dot(normalize(_812), sunDirection), 0.0, 1.0), 12.0)), _781, vec3(exp(((-_808) * length(_812)) * _869)));
            break;
        } while(false);
        float _887;
        if (_808 > 0.0)
        {
            _887 = clamp(exp((fogFloor - eye.y) * fogThinning), 0.0, 1.0);
        }
        else
        {
            _887 = 1.0;
        }
        _892 = _777;
        _893 = _530 + (mix(_874, _781, vec3(_887)) * _701);
    }
    else
    {
        vec3 _629;
        if (discAmount > 0.0)
        {
            vec3 _556 = _530 + ((sunlight * _510) * (19.0985927581787109375 * clamp(((airSunSize - length(_174 - sunDirection)) / max(_176, airSunSize * 0.100000001490116119384765625)) + 0.5, 0.0, 1.0)));
            float _563 = stars * clamp(1.0 - (dot(_556, vec3(0.333000004291534423828125)) * 12.0), 0.0, 1.0);
            vec3 _628;
            if (_563 > 0.0)
            {
                vec3 _568 = floor(_174 * 120.0);
                vec3 _571 = fract((_568 + vec3(200.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
                vec3 _576 = _571 + vec3(dot(_571, _571.yxz + vec3(33.3300018310546875)));
                vec3 _582 = fract((_576.xxy + _576.yxx) * _576.zyx);
                vec3 _586 = fract((_568 + vec3(500.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
                vec3 _591 = _586 + vec3(dot(_586, _586.yxz + vec3(33.3300018310546875)));
                vec3 _599 = (_568 + vec3(0.20000000298023223876953125)) + (fract((_591.xxy + _591.yxx) * _591.zyx) * 0.60000002384185791015625);
                _628 = _556 + (((mix(vec3(1.0, 0.75, 0.550000011920928955078125), vec3(0.699999988079071044921875, 0.819999992847442626953125, 1.0), vec3(_582.y)) * ((((0.0199999995529651641845703125 + (1.5 * pow(_582.x, 40.0))) * step(0.5, _582.z)) * step(abs(length(_599) - 120.0), 0.20000000298023223876953125)) * clamp(1.5 - (length(_174 - normalize(_599)) / max(_176 * 0.800000011920928955078125, 0.000600000028498470783233642578125)), 0.0, 1.0))) * _510) * _563);
            }
            else
            {
                _628 = _556;
            }
            _629 = _628;
        }
        else
        {
            _629 = _530;
        }
        _892 = eye + (_174 * 60000.0);
        _893 = _629;
    }
    vec3 _931;
    if (isUnbounded != 0)
    {
        _931 = _893;
    }
    else
    {
        vec3 _930;
        do
        {
            float _906 = max(_893.x, max(_893.y, _893.z));
            if (_906 < 0.7599999904632568359375)
            {
                _930 = _893;
                break;
            }
            float _912 = 1.0 - (0.0576000027358531951904296875 / (_906 + (-0.519999980926513671875)));
            _930 = mix(mix(vec3(_912), (_893 * _912) / vec3(_906), vec3(1.0 / ((0.1500000059604644775390625 * (_906 - _912)) + 1.0))), mix(_893, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_893, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _893)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _931 = _930;
    }
    bool _937;
    vec3 _954;
    do
    {
        _937 = mistAhead.w <= 0.0;
        if (_937)
        {
            _954 = eye;
            break;
        }
        vec3 _942 = _892 - mistEye;
        _954 = mistEye + (_942 * min(1.0 / max(dot(_942, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    float _958;
    vec3 _1025;
    do
    {
        _958 = fogThickness;
        if (_958 <= 0.0)
        {
            _1025 = _931;
            break;
        }
        vec3 _962 = _892 - _954;
        float _967 = sqrt(dot(_962, _962) * dot(sunDirection.xz, sunDirection.xz));
        float _976;
        if (_967 > 9.9999997473787516355514526367188e-05)
        {
            _976 = clamp(dot(_962.xz, sunDirection.xz) / _967, 0.0, 1.0);
        }
        else
        {
            _976 = 0.0;
        }
        float _1002 = max((_954.y - fogFloor) * fogThinning, -4.0);
        float _1005 = max((_892.y - fogFloor) * fogThinning, -4.0);
        float _1006 = _1005 - _1002;
        float _1020;
        if (abs(_1006) > 0.001000000047497451305389404296875)
        {
            _1020 = (exp(-_1002) - exp(-_1005)) / _1006;
        }
        else
        {
            _1020 = exp(-_1002);
        }
        _1025 = mix(mix(fogColor, fogSunColor, vec3(_976)) + (fogGlow * pow(clamp(dot(normalize(_962), sunDirection), 0.0, 1.0), 12.0)), _931, vec3(exp(((-_958) * length(_962)) * _1020)));
        break;
    } while(false);
    float _1044;
    if (_526)
    {
        float _1043;
        if (_958 > 0.0)
        {
            _1043 = clamp(exp((fogFloor - eye.y) * fogThinning), 0.0, 1.0);
        }
        else
        {
            _1043 = 1.0;
        }
        _1044 = _1043;
    }
    else
    {
        _1044 = 1.0;
    }
    vec3 _1046 = mix(_931, _1025, vec3(_1044));
    vec3 _1179;
    do
    {
        if (_937)
        {
            _1179 = _1046;
            break;
        }
        vec3 _1053 = _892 - mistEye;
        float _1056 = dot(_1053, mistAhead.xyz);
        vec2 _1070 = vec2(0.5) + ((vec2(dot(_1053, mistAcross.xyz), dot(_1053, mistUpward.xyz)) * 0.5) / vec2(max(_1056, 9.9999997473787516355514526367188e-05)));
        float _1078 = sqrt(clamp(_1056 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1081 = floor(_1078 + (-0.5));
        float _1082 = (_1078 - 1.0) - _1081;
        float _1083 = _1081 - 1.0;
        vec4 _1108;
        do
        {
            if (_1083 < 0.0)
            {
                _1108 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1098 = mistTile.xy * 0.5;
            _1108 = textureLod(mistMap, (vec2(_1083 - mistTile.z * trunc(_1083 / mistTile.z), floor(_1083 / mistTile.z)) + clamp(_1070, _1098, vec2(1.0) - _1098)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1109 = 0.5 - _1082;
        float _1115 = min(_1081 + 1.0, mistUpward.w - 1.0);
        vec4 _1140;
        do
        {
            if (_1115 < 0.0)
            {
                _1140 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1130 = mistTile.xy * 0.5;
            _1140 = textureLod(mistMap, (vec2(_1115 - mistTile.z * trunc(_1115 / mistTile.z), floor(_1115 / mistTile.z)) + clamp(_1070, _1130, vec2(1.0) - _1130)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1141 = 0.5 + _1082;
        vec4 _1169;
        do
        {
            if (_1081 < 0.0)
            {
                _1169 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1159 = mistTile.xy * 0.5;
            _1169 = textureLod(mistMap, (vec2(_1081 - mistTile.z * trunc(_1081 / mistTile.z), floor(_1081 / mistTile.z)) + clamp(_1070, _1159, vec2(1.0) - _1159)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1174 = ((_1108 * ((0.5 * _1109) * _1109)) + (_1169 * (0.75 - (_1082 * _1082)))) + (_1140 * ((0.5 * _1141) * _1141));
        _1179 = (_1046 * _1174.w) + _1174.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1179, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125), 1.0);
}
