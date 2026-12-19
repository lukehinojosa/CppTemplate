// Made from air_sky.frag.hlsl by tools/build_shaders.py; edit that file instead. 0fb0b2f0cf2847a5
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

uniform sampler2D texture1;
uniform sampler2D texture0;

in vec3 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _164 = normalize(pass_TEXCOORD0);
    vec3 _165 = fwidth(_164);
    float _166 = length(_165);
    float _169 = dot(_164, sunDirection);
    float _172 = _164.y;
    float _177 = airRadius + airHeight;
    float _178 = _177 * _172;
    float _179 = 2.0 * airRadius;
    float _180 = airHeight + _179;
    float _181 = airHeight * _180;
    float _182 = _178 * _178;
    float _183 = _182 - _181;
    bool _184 = _172 < 0.0;
    bool _188;
    if (_184)
    {
        _188 = _183 > 0.0;
    }
    else
    {
        _188 = false;
    }
    float _195;
    if (_188)
    {
        _195 = _181 / (sqrt(_183) - _178);
    }
    else
    {
        _195 = -1.0;
    }
    bool _198 = airInside > 0.0;
    float _497;
    float _498;
    float _499;
    vec3 _500;
    float _501;
    vec3 _502;
    if (_198)
    {
        vec2 _411 = _164.xz;
        bool _420 = _195 >= 0.0;
        float _422 = acos(clamp(_172, -1.0, 1.0));
        float _440;
        if (_420)
        {
            _440 = sqrt(clamp((_422 - airHorizon) / (3.1415927410125732421875 - airHorizon), 0.0, 1.0));
        }
        else
        {
            _440 = 1.0 - sqrt(clamp(1.0 - (_422 / airHorizon), 0.0, 1.0));
        }
        float _442 = 64.5;
        float _443 = 0.5;
        vec3 _496;
        if (_420)
        {
            _496 = vec3(1.0);
        }
        else
        {
            float _461 = sqrt(_181);
            float _466 = sqrt(airTop * (airTop + _179));
            float _467 = airTop - airHeight;
            float _471 = _177 * max(_172, (-_461) / _177);
            _496 = textureLod(texture1, (vec2(0.5, 3.5) + (clamp(vec2(((sqrt(max((_471 * _471) - ((airHeight - airTop) * (_180 + airTop)), 0.0)) - _471) - _467) / ((_461 + _466) - _467), _461 / _466), vec2(0.0), vec2(1.0)) * vec2(191.0, 47.0))) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625;
        }
        _497 = airSunUp;
        _498 = _172;
        _499 = airHeight;
        _500 = _496;
        _501 = _195;
        _502 = textureLod(texture0, vec2(0.5 + (sqrt(clamp(0.5 - (0.5 * (dot(_411, sunHeading) / max(length(_411), 9.9999997473787516355514526367188e-06))), 0.0, 1.0)) * 191.0), (_420 ? 64.5 : 0.5) + (_440 * 63.0)) * vec2(0.0052083334885537624359130859375, 0.0078125), 0.0).xyz;
    }
    else
    {
        float _207 = _182 - ((airHeight - airTop) * (_180 + airTop));
        bool _211;
        if (_184)
        {
            _211 = _207 > 0.0;
        }
        else
        {
            _211 = false;
        }
        float _405;
        float _406;
        vec3 _407;
        float _408;
        vec3 _409;
        if (_211)
        {
            float _216 = (-_178) - sqrt(_207);
            float _217 = _178 + _216;
            float _218 = airRadius + airTop;
            float _219 = _217 / _218;
            float _222 = (_177 * airSunUp) + (_216 * _169);
            float _244;
            if (_195 >= 0.0)
            {
                float _229 = airTop * (airTop + _179);
                float _231 = (_217 * _217) - _229;
                bool _236;
                if (_219 < 0.0)
                {
                    _236 = _231 > 0.0;
                }
                else
                {
                    _236 = false;
                }
                float _243;
                if (_236)
                {
                    _243 = _229 / (sqrt(_231) - _217);
                }
                else
                {
                    _243 = -1.0;
                }
                _244 = _243;
            }
            else
            {
                _244 = -1.0;
            }
            float _253;
            if (_244 >= 0.0)
            {
                _253 = _244;
            }
            else
            {
                _253 = sqrt(max(_217 * _217, 0.0)) - _217;
            }
            float _255 = airTop * (airTop + _179);
            float _258 = 0.0596831031143665313720703125 * (1.0 + (_169 * _169));
            float _261 = airForwards * airForwards;
            float _270 = (0.079577468335628509521484375 * (1.0 - _261)) / pow(max((1.0 + _261) - ((2.0 * airForwards) * _169), 9.9999997473787516355514526367188e-05), 1.5);
            vec3 _272;
            vec3 _275;
            _272 = vec3(0.0);
            _275 = vec3(1.0);
            float _277 = 0.0;
            int _279 = 0;
            for (; _279 < 32; )
            {
                float _278 = _253 * ((float(_279) + 1.0) * 0.03125);
                float _287 = (_277 + _278) * 0.5;
                float _291 = _287 * (((2.0 * _218) * _219) + _287);
                float _299 = max((_255 + _291) / (sqrt(max((_218 * _218) + _291, 0.0)) + airRadius), 0.0);
                float _302 = airRadius + _299;
                float _304 = clamp((_222 + (_287 * _169)) / _302, -1.0, 1.0);
                float _307 = sqrt(clamp(_299 / airTop, 0.0, 1.0));
                vec2 _312 = clamp(vec2(_307, 0.0), vec2(0.0), vec2(1.0)) * vec2(255.0, 0.0);
                vec3 _318 = textureLod(texture1, (vec2(0.5) + _312) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625;
                vec3 _326 = textureLod(texture1, (vec2(0.5, 1.5) + _312) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625;
                vec3 _334 = textureLod(texture1, (vec2(0.5, 2.5) + _312) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625;
                float _338 = _299 + _179;
                float _340 = sqrt(_299 * _338);
                float _342 = (-_340) / _302;
                float _343 = sqrt(_255);
                float _344 = airTop - _299;
                float _346 = _302 * max(_304, _342);
                vec3 _399 = exp((-_334) * (_278 - _277));
                vec3 _404 = ((((((_318 * _258) + (_326 * _270)) * ((textureLod(texture1, (vec2(0.5, 3.5) + (clamp(vec2(((sqrt(max((_346 * _346) - ((_299 - airTop) * (_338 + airTop)), 0.0)) - _346) - _344) / ((_340 + _343) - _344), _340 / _343), vec2(0.0), vec2(1.0)) * vec2(191.0, 47.0))) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625) * clamp(((_304 - _342) / (2.0 * airSunSize)) + 0.5, 0.0, 1.0))) + ((_318 + _326) * (textureLod(texture1, (vec2(192.5, 3.5) + (clamp(vec2((_304 * 0.5) + 0.5, _307), vec2(0.0), vec2(1.0)) * vec2(31.0, 15.0))) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625))) * _275) * (vec3(1.0) - _399)) / max(_334, vec3(9.999999717180685365747194737196e-10));
                _272 += _404;
                _275 *= _399;
                _277 = _278;
                _279++;
                continue;
            }
            _405 = _222 / _218;
            _406 = _219;
            _407 = _275;
            _408 = _244;
            _409 = _272;
        }
        else
        {
            _405 = airSunUp;
            _406 = _172;
            _407 = vec3(1.0);
            _408 = _195;
            _409 = vec3(0.0);
        }
        _497 = _405;
        _498 = _406;
        _499 = _211 ? airTop : airHeight;
        _500 = _407;
        _501 = _408;
        _502 = _409;
    }
    bool _516 = _501 >= 0.0;
    vec3 _520 = (_502 * sunlight) + (mix(nightLevel, nightAbove, vec3(sqrt(clamp(_172, 0.0, 1.0)))) * (airShare * (_516 ? 0.2999999821186065673828125 : 1.0)));
    vec3 _859;
    vec3 _860;
    if (_516)
    {
        vec3 _691;
        if (_198)
        {
            float _622 = airRadius + _499;
            float _629 = airTop + _179;
            float _631 = sqrt(airTop * _629);
            float _633 = airRadius * max((-((_622 * _498) + _501)) / airRadius, -0.0);
            float _656 = _499 + _179;
            float _658 = sqrt(_499 * _656);
            float _659 = airTop - _499;
            float _663 = _622 * max(-_498, (-_658) / _622);
            _691 = clamp((textureLod(texture1, (vec2(0.5, 3.5) + (clamp(vec2(((sqrt(max((_633 * _633) - ((-airTop) * _629), 0.0)) - _633) - airTop) / (_631 - airTop), 0.0), vec2(0.0), vec2(1.0)) * vec2(191.0, 47.0))) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625) / max(textureLod(texture1, (vec2(0.5, 3.5) + (clamp(vec2(((sqrt(max((_663 * _663) - ((_499 - airTop) * (_656 + airTop)), 0.0)) - _663) - _659) / ((_658 + _631) - _659), _658 / _631), vec2(0.0), vec2(1.0)) * vec2(191.0, 47.0))) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625, vec3(9.9999999747524270787835121154785e-07)), vec3(0.0), vec3(1.0));
        }
        else
        {
            _691 = _500;
        }
        float _775;
        float _697 = clamp((((airRadius + _499) * _497) + (_501 * _169)) / airRadius, -1.0, 1.0);
        float _700 = airTop + _179;
        float _704 = airRadius * max(_697, -0.0);
        float _760 = eye.y - (airHeight * 1000.0);
        vec3 _767 = vec3(eye.x + ((_164.x * _195) * 1000.0), _760, eye.z + ((_164.z * _195) * 1000.0));
        vec3 _771 = (sunlight * ((((textureLod(texture1, (vec2(0.5, 3.5) + (clamp(vec2(((sqrt(max((_704 * _704) - ((-airTop) * _700), 0.0)) - _704) - airTop) / (sqrt(airTop * _700) - airTop), 0.0), vec2(0.0), vec2(1.0)) * vec2(191.0, 47.0))) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625) * clamp((_697 / (2.0 * airSunSize)) + 0.5, 0.0, 1.0)) * (max(_697, 0.0) * 0.3183098733425140380859375)) + ((textureLod(texture1, (vec2(192.5, 3.5) + (clamp(vec2((_697 * 0.5) + 0.5, 0.0), vec2(0.0), vec2(1.0)) * vec2(31.0, 15.0))) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625) * 2.0))) * groundColor;
        vec3 _841;
        do
        {
            _775 = fogThickness;
            if (_775 <= 0.0)
            {
                _841 = _771;
                break;
            }
            vec3 _779 = _767 - eye;
            vec2 _780 = _779.xz;
            float _785 = sqrt(dot(_780, _780) * dot(sunDirection.xz, sunDirection.xz));
            float _793;
            if (_785 > 9.9999997473787516355514526367188e-05)
            {
                _793 = clamp(dot(_780, sunDirection.xz) / _785, 0.0, 1.0);
            }
            else
            {
                _793 = 0.0;
            }
            float _818 = max((eye.y - fogFloor) * fogThinning, -4.0);
            float _821 = max((_760 - fogFloor) * fogThinning, -4.0);
            float _822 = _821 - _818;
            float _836;
            if (abs(_822) > 0.001000000047497451305389404296875)
            {
                _836 = (exp(-_818) - exp(-_821)) / _822;
            }
            else
            {
                _836 = exp(-_818);
            }
            _841 = mix(mix(fogColor, fogSunColor, vec3(_793)) + (fogGlow * pow(clamp(dot(normalize(_779), sunDirection), 0.0, 1.0), 12.0)), _771, vec3(exp(((-_775) * length(_779)) * _836)));
            break;
        } while(false);
        float _854;
        if (_775 > 0.0)
        {
            _854 = clamp(exp((fogFloor - eye.y) * fogThinning), 0.0, 1.0);
        }
        else
        {
            _854 = 1.0;
        }
        _859 = _767;
        _860 = _520 + (mix(_841, _771, vec3(_854)) * _691);
    }
    else
    {
        vec3 _619;
        if (discAmount > 0.0)
        {
            vec3 _546 = _520 + ((sunlight * _500) * (19.0985927581787109375 * clamp(((airSunSize - length(_164 - sunDirection)) / max(_166, airSunSize * 0.100000001490116119384765625)) + 0.5, 0.0, 1.0)));
            float _553 = stars * clamp(1.0 - (dot(_546, vec3(0.333000004291534423828125)) * 12.0), 0.0, 1.0);
            vec3 _618;
            if (_553 > 0.0)
            {
                vec3 _558 = floor(_164 * 120.0);
                vec3 _561 = fract((_558 + vec3(200.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
                vec3 _566 = _561 + vec3(dot(_561, _561.yxz + vec3(33.3300018310546875)));
                vec3 _572 = fract((_566.xxy + _566.yxx) * _566.zyx);
                vec3 _576 = fract((_558 + vec3(500.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
                vec3 _581 = _576 + vec3(dot(_576, _576.yxz + vec3(33.3300018310546875)));
                vec3 _589 = (_558 + vec3(0.20000000298023223876953125)) + (fract((_581.xxy + _581.yxx) * _581.zyx) * 0.60000002384185791015625);
                _618 = _546 + (((mix(vec3(1.0, 0.75, 0.550000011920928955078125), vec3(0.699999988079071044921875, 0.819999992847442626953125, 1.0), vec3(_572.y)) * ((((0.0199999995529651641845703125 + (1.5 * pow(_572.x, 40.0))) * step(0.5, _572.z)) * step(abs(length(_589) - 120.0), 0.20000000298023223876953125)) * clamp(1.5 - (length(_164 - normalize(_589)) / max(_166 * 0.800000011920928955078125, 0.000600000028498470783233642578125)), 0.0, 1.0))) * _500) * _553);
            }
            else
            {
                _618 = _546;
            }
            _619 = _618;
        }
        else
        {
            _619 = _520;
        }
        _859 = eye + (_164 * 60000.0);
        _860 = _619;
    }
    vec3 _898;
    if (isUnbounded != 0)
    {
        _898 = _860;
    }
    else
    {
        vec3 _897;
        do
        {
            float _873 = max(_860.x, max(_860.y, _860.z));
            if (_873 < 0.7599999904632568359375)
            {
                _897 = _860;
                break;
            }
            float _879 = 1.0 - (0.0576000027358531951904296875 / (_873 + (-0.519999980926513671875)));
            _897 = mix(mix(vec3(_879), (_860 * _879) / vec3(_873), vec3(1.0 / ((0.1500000059604644775390625 * (_873 - _879)) + 1.0))), mix(_860, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_860, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _860)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _898 = _897;
    }
    float _902;
    vec3 _969;
    do
    {
        _902 = fogThickness;
        if (_902 <= 0.0)
        {
            _969 = _898;
            break;
        }
        vec3 _906 = _859 - eye;
        vec2 _907 = _906.xz;
        float _912 = sqrt(dot(_907, _907) * dot(sunDirection.xz, sunDirection.xz));
        float _920;
        if (_912 > 9.9999997473787516355514526367188e-05)
        {
            _920 = clamp(dot(_907, sunDirection.xz) / _912, 0.0, 1.0);
        }
        else
        {
            _920 = 0.0;
        }
        float _946 = max((eye.y - fogFloor) * fogThinning, -4.0);
        float _949 = max((_859.y - fogFloor) * fogThinning, -4.0);
        float _950 = _949 - _946;
        float _964;
        if (abs(_950) > 0.001000000047497451305389404296875)
        {
            _964 = (exp(-_946) - exp(-_949)) / _950;
        }
        else
        {
            _964 = exp(-_946);
        }
        _969 = mix(mix(fogColor, fogSunColor, vec3(_920)) + (fogGlow * pow(clamp(dot(normalize(_906), sunDirection), 0.0, 1.0), 12.0)), _898, vec3(exp(((-_902) * length(_906)) * _964)));
        break;
    } while(false);
    float _988;
    if (_516)
    {
        float _987;
        if (_902 > 0.0)
        {
            _987 = clamp(exp((fogFloor - eye.y) * fogThinning), 0.0, 1.0);
        }
        else
        {
            _987 = 1.0;
        }
        _988 = _987;
    }
    else
    {
        _988 = 1.0;
    }
    finalColor = vec4(max((pow(max(mix(_898, _969, vec3(_988)), vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125), 1.0);
}
