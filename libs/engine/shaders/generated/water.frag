// Made from water.frag.hlsl by tools/build_shaders.py; edit that file instead. 1e22a11a87b41601
uniform vec3 viewPos;
uniform float exposure;
uniform vec3 sunDirection;
uniform int isUnbounded;
uniform vec3 sunColor;
uniform float clearness;
uniform vec3 waterColor;
uniform int isOnlyNearness;
uniform vec3 skyAbove;
uniform float waterTurn;
uniform vec3 skyLevel;
uniform float valuePad3;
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

uniform sampler2D texture0;

in vec4 pass_TEXCOORD0;
in vec3 pass_TEXCOORD1;
in vec4 pass_TEXCOORD2;
in vec4 pass_TEXCOORD3;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _612;
    do
    {
        if ((pass_TEXCOORD0.w - 9.9999997473787516355514526367188e-05) < 0.0)
        {
            discard;
        }
        if (isOnlyNearness != 0)
        {
            _612 = vec4(0.0);
            break;
        }
        vec3 _144 = normalize(viewPos - pass_TEXCOORD0.xyz);
        vec3 _145 = normalize(pass_TEXCOORD1);
        float _147 = clamp(dot(_145, _144), 0.0, 1.0);
        float _150 = 0.980000019073486328125 * pow(1.0 - _147, 5.0);
        vec3 _153 = reflect(-_144, _145);
        float _183 = exp((-max(pass_TEXCOORD0.w, 0.0)) / (clearness * sqrt(1.0 - ((1.0 - (_147 * _147)) * 0.564971745014190673828125))));
        float _196 = 1.0 - pass_TEXCOORD2.x;
        float _202;
        if (_196 > 0.01200000010430812835693359375)
        {
            _202 = _196 * 1.14999997615814208984375;
        }
        else
        {
            _202 = 0.0;
        }
        float _389;
        float _390;
        if (_202 > 0.0)
        {
            float _214 = abs((fract(waterTurn) * 2.0) - 1.0);
            vec2 _220 = ((pass_TEXCOORD0.xz - pass_TEXCOORD3.xy) + (vec2(0.37000000476837158203125, 0.709999978542327880859375) * floor(waterTurn))) * vec2(0.58823525905609130859375);
            vec2 _228 = (((pass_TEXCOORD0.xz - pass_TEXCOORD3.zw) + (vec2(0.589999973773956298828125, 0.23000000417232513427734375) * floor(waterTurn + 0.5))) + vec2(0.800000011920928955078125)) * vec2(0.58823525905609130859375);
            vec4 _230 = texture(texture0, _220);
            vec4 _232 = texture(texture0, _228);
            float _234 = 1.0 - _214;
            float _243 = 0.4199999868869781494140625 + ((mix(_230.x, _232.x, _214) - 0.4199999868869781494140625) * inversesqrt((_214 * _214) + (_234 * _234)));
            bool _244 = _214 > 0.5;
            float _331;
            if (_244)
            {
                vec2 _251 = dFdx(pass_TEXCOORD0.xz);
                vec2 _252 = dFdy(pass_TEXCOORD0.xz);
                float _253 = _251.x;
                float _254 = _252.y;
                float _256 = _251.y;
                float _257 = _252.x;
                float _259 = (_253 * _254) - (_256 * _257);
                vec2 _268 = vec2((abs(_259) > 9.9999999600419720025001879548654e-13) ? _259 : 9.9999999600419720025001879548654e-13);
                vec2 _269 = ((dFdx(_228) * _254) - (dFdy(_228) * _256)) / _268;
                vec2 _275 = ((dFdy(_228) * _253) - (dFdx(_228) * _257)) / _268;
                _331 = smoothstep(0.25, 0.75, (2.0 * abs((_269.x * _275.y) - (_269.y * _275.x))) / max(dot(_269, _269) + dot(_275, _275), 9.9999999747524270787835121154785e-07));
            }
            else
            {
                vec2 _291 = dFdx(pass_TEXCOORD0.xz);
                vec2 _292 = dFdy(pass_TEXCOORD0.xz);
                float _293 = _291.x;
                float _294 = _292.y;
                float _296 = _291.y;
                float _297 = _292.x;
                float _299 = (_293 * _294) - (_296 * _297);
                vec2 _308 = vec2((abs(_299) > 9.9999999600419720025001879548654e-13) ? _299 : 9.9999999600419720025001879548654e-13);
                vec2 _309 = ((dFdx(_220) * _294) - (dFdy(_220) * _296)) / _308;
                vec2 _315 = ((dFdy(_220) * _293) - (dFdx(_220) * _297)) / _308;
                _331 = smoothstep(0.25, 0.75, (2.0 * abs((_309.x * _315.y) - (_309.y * _315.x))) / max(dot(_309, _309) + dot(_315, _315), 9.9999999747524270787835121154785e-07));
            }
            vec4 _333 = mix(vec4(0.0, 0.60000002384185791015625, 0.5, 0.5), mix(_230, _232, vec4(float(_244))), vec4(_331));
            float _356 = (_202 * mix(1.0, 0.449999988079071044921875 + (1.2999999523162841796875 * texture(texture0, vec2((pass_TEXCOORD0.x * 0.800000011920928955078125) - (pass_TEXCOORD0.z * 0.60000002384185791015625), (pass_TEXCOORD0.x * 0.60000002384185791015625) + (pass_TEXCOORD0.z * 0.800000011920928955078125)) * 0.1369999945163726806640625).x), clamp(1.60000002384185791015625 - _202, 0.0, 1.0))) + (0.0599999986588954925537109375 * clamp(_202 * 2.0, 0.0, 1.0));
            float _361 = max(length(dFdx(pass_TEXCOORD0.xz)), length(dFdy(pass_TEXCOORD0.xz)));
            float _378 = _333.y;
            float _380 = clamp((_356 - _243) + 0.20000000298023223876953125, 0.0, 1.0) * mix(0.699999988079071044921875, 1.0, _378);
            _389 = (smoothstep(_243, _243 + ((mix(0.2199999988079071044921875, 0.119999997317790985107421875, clamp(_202, 0.0, 1.0)) + (0.4000000059604644775390625 * clamp(_361 * 12.0, 0.0, 1.0))) * 2.0), _356) * clamp((_202 * 6.0) - 0.20000000298023223876953125, 0.0, 1.0)) * mix((_378 > 0.1500000059604644775390625) ? 1.0 : 0.3499999940395355224609375, 1.0, clamp((_380 * 2.0) + (_361 * 300.0), 0.0, 1.0));
            _390 = _380;
        }
        else
        {
            _389 = 0.0;
            _390 = 0.0;
        }
        float _399 = 0.980000019073486328125 - _150;
        float _410 = 1.0 - ((_399 * _183) * (1.0 - _389));
        vec3 _412 = vec3(max(_410, 0.001000000047497451305389404296875));
        vec3 _420 = mix((((((waterColor * ((skyAbove * 0.699999988079071044921875) + ((sunColor * clamp(sunDirection.y, 0.0, 1.0)) * 0.3499999940395355224609375))) * _399) * (1.0 - _183)) + (mix(skyLevel, skyAbove, vec3(sqrt(clamp(_153.y, 0.0, 1.0)))) * (0.0199999995529651641845703125 + _150))) / _412) + ((sunColor * pow(clamp(dot(_153, sunDirection), 0.0, 1.0), 600.0)) * 2.0), (((skyAbove * 0.800000011920928955078125) + (sunColor * clamp((sunDirection.y * 0.800000011920928955078125) + 0.20000000298023223876953125, 0.0, 1.0))) * mix(0.4199999868869781494140625, 0.7200000286102294921875, _390)) / _412, vec3(_389)) * exposure;
        vec3 _492;
        do
        {
            if (airHides.y <= 0.0)
            {
                _492 = _420;
                break;
            }
            vec3 _428 = pass_TEXCOORD0.xyz - viewPos;
            float _430 = max(length(_428), 0.001000000047497451305389404296875);
            float _432 = dot(_428, sunDirection) / _430;
            float _435 = airAhead * airAhead;
            float _441 = inversesqrt(max((1.0 + _435) - ((2.0 * airAhead) * _432), 9.9999997473787516355514526367188e-05));
            float _469 = max((viewPos.y - airFloor) * airThinning, -4.0);
            float _472 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
            float _473 = _472 - _469;
            float _487;
            if (abs(_473) > 0.001000000047497451305389404296875)
            {
                _487 = (exp(-_469) - exp(-_472)) / _473;
            }
            else
            {
                _487 = exp(-_469);
            }
            _492 = mix(((airEven * (1.0 + (_432 * _432))) + (airForward * ((((1.0 - _435) * _441) * _441) * _441))) + airAround, _420, exp((-airHides) * (_430 * _487)));
            break;
        } while(false);
        vec3 _530;
        if (isUnbounded != 0)
        {
            _530 = _492;
        }
        else
        {
            vec3 _529;
            do
            {
                float _505 = max(_492.x, max(_492.y, _492.z));
                if (_505 < 0.7599999904632568359375)
                {
                    _529 = _492;
                    break;
                }
                float _511 = 1.0 - (0.0576000027358531951904296875 / (_505 + (-0.519999980926513671875)));
                _529 = mix(mix(vec3(_511), (_492 * _511) / vec3(_505), vec3(1.0 / ((0.1500000059604644775390625 * (_505 - _511)) + 1.0))), mix(_492, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_492, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _492)), vec3(0.699999988079071044921875));
                break;
            } while(false);
            _530 = _529;
        }
        vec3 _601;
        do
        {
            if (fogThickness <= 0.0)
            {
                _601 = _530;
                break;
            }
            vec3 _538 = pass_TEXCOORD0.xyz - viewPos;
            float _543 = sqrt(dot(_538, _538) * dot(sunDirection.xz, sunDirection.xz));
            float _552;
            if (_543 > 9.9999997473787516355514526367188e-05)
            {
                _552 = clamp(dot(_538.xz, sunDirection.xz) / _543, 0.0, 1.0);
            }
            else
            {
                _552 = 0.0;
            }
            float _578 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
            float _581 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
            float _582 = _581 - _578;
            float _596;
            if (abs(_582) > 0.001000000047497451305389404296875)
            {
                _596 = (exp(-_578) - exp(-_581)) / _582;
            }
            else
            {
                _596 = exp(-_578);
            }
            _601 = mix(mix(fogColor, fogSunColor, vec3(_552)) + (fogGlow * pow(clamp(dot(normalize(_538), sunDirection), 0.0, 1.0), 12.0)), _530, vec3(exp(((-fogThickness) * length(_538)) * _596)));
            break;
        } while(false);
        _612 = vec4(max((pow(max(_601, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _410 * clamp(pass_TEXCOORD0.w * 249.9999847412109375, 0.0, 1.0));
        break;
    } while(false);
    finalColor = _612;
}
