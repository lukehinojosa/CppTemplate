// Made from cloud_flat.frag.hlsl by tools/build_shaders.py; edit that file instead. 4926ee3a252aae4f
uniform vec4 cloudSpans[4];
uniform vec4 cloudMaps[4];
uniform vec4 cloudShapes[4];
uniform vec4 cloudSuns[32];
uniform vec4 cloudWays;
uniform vec4 cloudMoreWays;
uniform vec4 cloudWeather[6];
uniform vec3 cloudAbove;
uniform float cloudRadius;
uniform vec3 cloudBelow;
uniform float cloudHeight;
uniform vec3 cloudForward;
uniform int cloudCount;
uniform vec2 cloudToDepth;
uniform float cloudHaze;
uniform float cloudSeed;
uniform vec3 sunDirection;
uniform int isUnbounded;
uniform vec3 eye;
uniform float exposure;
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
uniform vec4 shownShare;

uniform sampler2D texture0;
uniform sampler2D texture1;

in vec3 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _157 = normalize(pass_TEXCOORD0);
    float _160 = dot(_157, sunDirection);
    vec3 _193 = mix(vec3(0.074603877961635589599609375 / pow(max(1.0625 - ((-0.5) * _160), 9.9999997473787516355514526367188e-05), 1.5), 0.078431554138660430908203125 / pow(max(1.014400005340576171875 - ((-0.23999999463558197021484375) * _160), 9.9999997473787516355514526367188e-05), 1.5), 0.07929098606109619140625 / pow(max(1.00360000133514404296875 - ((-0.119999997317790985107421875) * _160), 9.9999997473787516355514526367188e-05), 1.5)), vec3(0.02864788472652435302734375 / pow(max(1.6400001049041748046875 - (1.60000002384185791015625 * _160), 9.9999997473787516355514526367188e-05), 1.5), 0.06684507429599761962890625 / pow(max(1.15999996662139892578125 - (0.800000011920928955078125 * _160), 9.9999997473787516355514526367188e-05), 1.5), 0.07639436423778533935546875 / pow(max(1.03999996185302734375 - (0.4000000059604644775390625 * _160), 9.9999997473787516355514526367188e-05), 1.5)), vec3(0.60000002384185791015625));
    vec4 _198;
    _198 = vec4(0.0);
    float _196;
    vec4 _199;
    float _195 = 1.0;
    int _200 = 0;
    for (; _200 < 4; _195 = _196, _198 = _199, _200++)
    {
        float _205 = _157.y;
        int _226 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
        bool _227 = _205 < 0.0;
        bool _231;
        if (_227)
        {
            _231 = _200 < _226;
        }
        else
        {
            _231 = false;
        }
        int _237;
        if (_231)
        {
            _237 = (_226 - 1) - _200;
        }
        else
        {
            _237 = _200;
        }
        bool _246;
        if (_237 < cloudCount)
        {
            _246 = cloudSpans[_237].z <= 0.0;
        }
        else
        {
            _246 = true;
        }
        if (_246)
        {
            _196 = _195;
            _199 = _198;
            continue;
        }
        float _261;
        float _255 = cloudSpans[_237].x + (cloudSpans[_237].y * 0.4000000059604644775390625);
        float _256 = _255 + 0.001000000047497451305389404296875;
        float _322;
        bool _323;
        do
        {
            _261 = cloudRadius + cloudHeight;
            float _262 = _261 * _205;
            float _265 = 2.0 * cloudRadius;
            float _267 = (cloudHeight - _256) * ((cloudHeight + _256) + _265);
            float _271 = (cloudHeight - _255) * ((cloudHeight + _255) + _265);
            float _272 = _262 * _262;
            float _276 = _272 - _267;
            float _277 = _272 - _271;
            if (_276 <= 0.0)
            {
                _322 = 0.0;
                _323 = false;
                break;
            }
            if (cloudHeight < _255)
            {
                bool _287;
                if (_227)
                {
                    _287 = (_272 - (cloudHeight * (cloudHeight + _265))) > 0.0;
                }
                else
                {
                    _287 = false;
                }
                if (_287)
                {
                    _322 = 0.0;
                    _323 = false;
                    break;
                }
                _322 = (-_271) / (sqrt(_277) + _262);
                _323 = true;
                break;
            }
            bool _294 = cloudHeight > _256;
            bool _298;
            if (_294)
            {
                _298 = _205 >= 0.0;
            }
            else
            {
                _298 = false;
            }
            if (_298)
            {
                _322 = 0.0;
                _323 = false;
                break;
            }
            float _307;
            if (_294)
            {
                _307 = _267 / (sqrt(_276) - _262);
            }
            else
            {
                _307 = 0.0;
            }
            bool _311;
            if (_227)
            {
                _311 = _277 > 0.0;
            }
            else
            {
                _311 = false;
            }
            float _320;
            if (_311)
            {
                _320 = _271 / (sqrt(_277) - _262);
            }
            else
            {
                _320 = sqrt(_276) - _262;
            }
            _322 = _307;
            _323 = _320 > _307;
            break;
        } while(false);
        if (!_323)
        {
            _196 = _195;
            _199 = _198;
            continue;
        }
        vec4 _331;
        vec2 _336;
        bool _337;
        bool _347;
        float _356;
        float _365;
        uint _370;
        vec4 _375;
        vec4 _379;
        vec4 _384;
        vec4 _388;
        vec4 _391;
        vec4 _395;
        int _404;
        float _407;
        float _414;
        vec2 _328 = _157.xz * _322;
        float _526;
        do
        {
            _331 = cloudSpans[_237];
            _336 = cloudMaps[_237].xy;
            _337 = _237 < 2;
            vec4 _345;
            if (_337)
            {
                _345 = cloudWays;
            }
            else
            {
                _345 = cloudMoreWays;
            }
            _347 = (_237 - 2 * (_237 / 2)) == 0;
            vec2 _353;
            if (_347)
            {
                _353 = _345.xy;
            }
            else
            {
                _353 = _345.zw;
            }
            _356 = cloudMaps[_237].w;
            _365 = cloudMaps[_237].z;
            vec4 _154 = textureLod(texture0, _336 + (vec2(dot(_328, _353) * _356, dot(_328, vec2(-_353.y, _353.x))) * _365), 0.0);
            _370 = uint(_237);
            _375 = cloudWeather[0];
            float _376 = _328.x;
            _379 = cloudWeather[1];
            float _380 = _328.y;
            _384 = cloudWeather[2];
            vec4 _386 = sin(((_375 * _376) + (_379 * _380)) + _384);
            _388 = cloudWeather[3];
            _391 = cloudWeather[4];
            _395 = cloudWeather[5];
            _404 = _237 * 8;
            _407 = cloudSuns[_404 + 1].w;
            _414 = cloudSuns[_404].w;
            float _416 = clamp(((clamp((_154[_370] - 4.0) + ((dot(_386, vec4(0.300000011920928955078125)) + dot(sin((((_388 * _376) + (_391 * _380)) + _395) + (_386.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * _407), 0.0, 1.0) * 1.5) - 0.3499999940395355224609375) + _414, 0.0, 1.0);
            if (_416 <= 0.0)
            {
                _526 = 0.0;
                break;
            }
            vec4 _430;
            if (_337)
            {
                _430 = cloudWays;
            }
            else
            {
                _430 = cloudMoreWays;
            }
            vec2 _436;
            if (_347)
            {
                _436 = _430.xy;
            }
            else
            {
                _436 = _430.zw;
            }
            vec3 _450 = cloudShapes[_237].xyz + (vec3(dot(_328, _436) * _356, dot(_328, vec2(-_436.y, _436.x)), _331.y * 0.3499999940395355224609375) * cloudShapes[_237].w);
            vec3 _451 = fract(_450);
            float _453 = _451.z * 64.0;
            float _455 = min(floor(_453), 63.0);
            vec4 _469 = textureLod(texture1, (((vec2(_455 - 8.0 * trunc(_455 / 8.0), floor(_455 * 0.125)) * 66.0) + vec2(1.0)) + (_451.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
            float _483 = _331.w * clamp(2.0 - (_322 * 0.066666670143604278564453125), 0.0, 1.0);
            float _515;
            if (_483 > 0.0)
            {
                vec3 _489 = fract(_450 * 5.0);
                float _491 = _489.z * 64.0;
                float _493 = min(floor(_491), 63.0);
                vec4 _507 = textureLod(texture1, (((vec2(_493 - 8.0 * trunc(_493 / 8.0), floor(_493 * 0.125)) * 66.0) + vec2(1.0)) + (_489.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _515 = mix(_507.xy, _507.zw, vec2(_491 - _493)).y - 0.4000000059604644775390625;
            }
            else
            {
                _515 = 0.0;
            }
            _526 = clamp((((mix(mix(_469.xy, _469.zw, vec2(_453 - _455)).x, 0.5, clamp(_322 * 0.008333333767950534820556640625, 0.0, 1.0)) - 1.0) + _416) * 1.5) - (((_515 * _483) * 0.3499999940395355224609375) * (1.0 - (_416 * 0.60000002384185791015625))), 0.0, 1.0);
            break;
        } while(false);
        if (_526 <= 0.0)
        {
            _196 = _195;
            _199 = _198;
            continue;
        }
        float _532 = cloudSpans[_237].z * cloudSpans[_237].y;
        float _717;
        if (_532 > 5.0)
        {
            vec2 _548 = _328 + ((sunDirection.xz / vec2(max(length(sunDirection.xz), 0.001000000047497451305389404296875))) * (cloudSpans[_237].y * 0.25));
            float _716;
            do
            {
                vec4 _560;
                if (_337)
                {
                    _560 = cloudWays;
                }
                else
                {
                    _560 = cloudMoreWays;
                }
                vec2 _566;
                if (_347)
                {
                    _566 = _560.xy;
                }
                else
                {
                    _566 = _560.zw;
                }
                vec4 _153 = textureLod(texture0, _336 + (vec2(dot(_548, _566) * _356, dot(_548, vec2(-_566.y, _566.x))) * _365), 0.0);
                float _582 = _548.x;
                float _584 = _548.y;
                vec4 _588 = sin(((_375 * _582) + (_379 * _584)) + _384);
                float _606 = clamp(((clamp((_153[_370] - 4.0) + ((dot(_588, vec4(0.300000011920928955078125)) + dot(sin((((_388 * _582) + (_391 * _584)) + _395) + (_588.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * _407), 0.0, 1.0) * 1.5) - 0.3499999940395355224609375) + _414, 0.0, 1.0);
                if (_606 <= 0.0)
                {
                    _716 = 0.0;
                    break;
                }
                vec4 _620;
                if (_337)
                {
                    _620 = cloudWays;
                }
                else
                {
                    _620 = cloudMoreWays;
                }
                vec2 _626;
                if (_347)
                {
                    _626 = _620.xy;
                }
                else
                {
                    _626 = _620.zw;
                }
                vec3 _640 = cloudShapes[_237].xyz + (vec3(dot(_548, _626) * _356, dot(_548, vec2(-_626.y, _626.x)), _331.y * 0.3499999940395355224609375) * cloudShapes[_237].w);
                vec3 _641 = fract(_640);
                float _643 = _641.z * 64.0;
                float _645 = min(floor(_643), 63.0);
                vec4 _659 = textureLod(texture1, (((vec2(_645 - 8.0 * trunc(_645 / 8.0), floor(_645 * 0.125)) * 66.0) + vec2(1.0)) + (_641.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                float _673 = _331.w * clamp(2.0 - (_322 * 0.066666670143604278564453125), 0.0, 1.0);
                float _705;
                if (_673 > 0.0)
                {
                    vec3 _679 = fract(_640 * 5.0);
                    float _681 = _679.z * 64.0;
                    float _683 = min(floor(_681), 63.0);
                    vec4 _697 = textureLod(texture1, (((vec2(_683 - 8.0 * trunc(_683 / 8.0), floor(_683 * 0.125)) * 66.0) + vec2(1.0)) + (_679.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    _705 = mix(_697.xy, _697.zw, vec2(_681 - _683)).y - 0.4000000059604644775390625;
                }
                else
                {
                    _705 = 0.0;
                }
                _716 = clamp((((mix(mix(_659.xy, _659.zw, vec2(_643 - _645)).x, 0.5, clamp(_322 * 0.008333333767950534820556640625, 0.0, 1.0)) - 1.0) + _606) * 1.5) - (((_705 * _673) * 0.3499999940395355224609375) * (1.0 - (_606 * 0.60000002384185791015625))), 0.0, 1.0);
                break;
            } while(false);
            _717 = _716;
        }
        else
        {
            _717 = _526;
        }
        float _722 = exp((-((min(_532 * 0.60000002384185791015625, 20.0) * _526) * _526)) / max(abs(_205), 0.300000011920928955078125));
        float _723 = 1.0 - _722;
        bool _735 = _205 >= 0.0;
        float _745;
        if (_735)
        {
            _745 = 0.5 - (0.3499999940395355224609375 * _526);
        }
        else
        {
            _745 = 0.60000002384185791015625 + (0.4000000059604644775390625 * _526);
        }
        float _752 = clamp(((_261 * sunDirection.y) + (_322 * _160)) / _261, -1.0, 1.0);
        float _761 = (((float(int(sign(_752))) * pow(abs(_752), 0.3333333432674407958984375)) * 0.5) + 0.5) * 7.0;
        int _763 = min(int(_761), 6);
        int _764 = _404 + _763;
        float _785 = clamp(_745, 0.0, 1.0);
        float _796 = _322 * 1000.0;
        float _801 = eye.y + ((_255 - cloudHeight) * 1000.0);
        vec3 _845;
        if (airHides.y > 0.0)
        {
            float _817 = max((eye.y - airFloor) * airThinning, -4.0);
            float _820 = max((_801 - airFloor) * airThinning, -4.0);
            float _821 = _820 - _817;
            float _835;
            if (abs(_821) > 0.001000000047497451305389404296875)
            {
                _835 = (exp(-_817) - exp(-_820)) / _821;
            }
            else
            {
                _835 = exp(-_817);
            }
            _845 = exp((-airHides) * (_796 * _835));
        }
        else
        {
            _845 = vec3(exp((-cloudHaze) * _322));
        }
        vec3 _881;
        if (fogThickness > 0.0)
        {
            float _859 = max((eye.y - fogFloor) * fogThinning, -4.0);
            float _862 = max((_801 - fogFloor) * fogThinning, -4.0);
            float _863 = _862 - _859;
            float _877;
            if (abs(_863) > 0.001000000047497451305389404296875)
            {
                _877 = (exp(-_859) - exp(-_862)) / _863;
            }
            else
            {
                _877 = exp(-_859);
            }
            _881 = _845 * exp(((-fogThickness) * _796) * _877);
        }
        else
        {
            _881 = _845;
        }
        vec3 _886 = _198.xyz + ((((((mix(cloudSuns[_764].xyz, cloudSuns[_764 + 1].xyz, vec3(_761 - float(_763))) * dot(_193, vec3(1.0, 0.75, 0.60000002384185791015625) * exp(vec3(1.0, 0.300000011920928955078125, 0.07999999821186065673828125) * (-(((min(_532 * (0.1599999964237213134765625 + (0.300000011920928955078125 * _414)), 22.0) * _526) * mix(1.39999997615814208984375, 0.5, clamp(0.5 + ((_526 - _717) * 1.2000000476837158203125), 0.0, 1.0))) * (_735 ? 1.0 : 0.25)))))) * 0.89999997615814208984375) + (mix(cloudBelow, cloudAbove, vec3(0.25 + (0.75 * _785))) * mix(0.550000011920928955078125, 1.0, _785))) * _723) * _195) * _881);
        vec4 _887 = vec4(_886.x, _886.y, _886.z, _198.w);
        _887.w = _198.w + ((_195 * _723) * dot(_881, vec3(0.3333333432674407958984375)));
        _196 = _195 * _722;
        _199 = _887;
    }
    if (_198.w < 0.00200000009499490261077880859375)
    {
        discard;
    }
    vec3 _900 = _198.xyz / vec3(_198.w);
    vec3 _944;
    if (isUnbounded != 0)
    {
        _944 = _900;
    }
    else
    {
        vec3 _943;
        do
        {
            float _919 = max(_900.x, max(_900.y, _900.z));
            if (_919 < 0.7599999904632568359375)
            {
                _943 = _900;
                break;
            }
            float _925 = 1.0 - (0.0576000027358531951904296875 / (_919 + (-0.519999980926513671875)));
            _943 = mix(mix(vec3(_925), (_900 * _925) / vec3(_919), vec3(1.0 / ((0.1500000059604644775390625 * (_919 - _925)) + 1.0))), mix(_900, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_900, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _900)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _944 = _943;
    }
    finalColor = vec4((max((pow(max(_944, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125)) * _198.w, _198.w) * shownShare.x;
}
