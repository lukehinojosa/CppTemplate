// Made from cloud_flat_over.frag.hlsl by tools/build_shaders.py; edit that file instead. 2acf407d930a361c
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
    vec3 _161 = normalize(pass_TEXCOORD0);
    float _164 = dot(_161, sunDirection);
    vec3 _197 = mix(vec3(0.074603877961635589599609375 / pow(max(1.0625 - ((-0.5) * _164), 9.9999997473787516355514526367188e-05), 1.5), 0.078431554138660430908203125 / pow(max(1.014400005340576171875 - ((-0.23999999463558197021484375) * _164), 9.9999997473787516355514526367188e-05), 1.5), 0.07929098606109619140625 / pow(max(1.00360000133514404296875 - ((-0.119999997317790985107421875) * _164), 9.9999997473787516355514526367188e-05), 1.5)), vec3(0.02864788472652435302734375 / pow(max(1.6400001049041748046875 - (1.60000002384185791015625 * _164), 9.9999997473787516355514526367188e-05), 1.5), 0.06684507429599761962890625 / pow(max(1.15999996662139892578125 - (0.800000011920928955078125 * _164), 9.9999997473787516355514526367188e-05), 1.5), 0.07639436423778533935546875 / pow(max(1.03999996185302734375 - (0.4000000059604644775390625 * _164), 9.9999997473787516355514526367188e-05), 1.5)), vec3(0.60000002384185791015625));
    float _202;
    vec4 _204;
    _202 = 0.0;
    _204 = vec4(0.0);
    float _200;
    float _203;
    vec4 _205;
    float _199 = 1.0;
    int _206 = 0;
    for (; _206 < 4; _199 = _200, _202 = _203, _204 = _205, _206++)
    {
        float _211 = _161.y;
        int _232 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
        bool _233 = _211 < 0.0;
        bool _237;
        if (_233)
        {
            _237 = _206 < _232;
        }
        else
        {
            _237 = false;
        }
        int _243;
        if (_237)
        {
            _243 = (_232 - 1) - _206;
        }
        else
        {
            _243 = _206;
        }
        bool _252;
        if (_243 < cloudCount)
        {
            _252 = cloudSpans[_243].z <= 0.0;
        }
        else
        {
            _252 = true;
        }
        if (_252)
        {
            _200 = _199;
            _203 = _202;
            _205 = _204;
            continue;
        }
        float _267;
        float _261 = cloudSpans[_243].x + (cloudSpans[_243].y * 0.4000000059604644775390625);
        float _262 = _261 + 0.001000000047497451305389404296875;
        float _328;
        bool _329;
        do
        {
            _267 = cloudRadius + cloudHeight;
            float _268 = _267 * _211;
            float _271 = 2.0 * cloudRadius;
            float _273 = (cloudHeight - _262) * ((cloudHeight + _262) + _271);
            float _277 = (cloudHeight - _261) * ((cloudHeight + _261) + _271);
            float _278 = _268 * _268;
            float _282 = _278 - _273;
            float _283 = _278 - _277;
            if (_282 <= 0.0)
            {
                _328 = 0.0;
                _329 = false;
                break;
            }
            if (cloudHeight < _261)
            {
                bool _293;
                if (_233)
                {
                    _293 = (_278 - (cloudHeight * (cloudHeight + _271))) > 0.0;
                }
                else
                {
                    _293 = false;
                }
                if (_293)
                {
                    _328 = 0.0;
                    _329 = false;
                    break;
                }
                _328 = (-_277) / (sqrt(_283) + _268);
                _329 = true;
                break;
            }
            bool _300 = cloudHeight > _262;
            bool _304;
            if (_300)
            {
                _304 = _211 >= 0.0;
            }
            else
            {
                _304 = false;
            }
            if (_304)
            {
                _328 = 0.0;
                _329 = false;
                break;
            }
            float _313;
            if (_300)
            {
                _313 = _273 / (sqrt(_282) - _268);
            }
            else
            {
                _313 = 0.0;
            }
            bool _317;
            if (_233)
            {
                _317 = _283 > 0.0;
            }
            else
            {
                _317 = false;
            }
            float _326;
            if (_317)
            {
                _326 = _277 / (sqrt(_283) - _268);
            }
            else
            {
                _326 = sqrt(_282) - _268;
            }
            _328 = _313;
            _329 = _326 > _313;
            break;
        } while(false);
        if (!_329)
        {
            _200 = _199;
            _203 = _202;
            _205 = _204;
            continue;
        }
        vec4 _337;
        vec2 _342;
        bool _343;
        bool _353;
        float _362;
        float _371;
        uint _376;
        vec4 _381;
        vec4 _385;
        vec4 _390;
        vec4 _394;
        vec4 _397;
        vec4 _401;
        int _410;
        float _413;
        float _420;
        vec2 _334 = _161.xz * _328;
        float _532;
        do
        {
            _337 = cloudSpans[_243];
            _342 = cloudMaps[_243].xy;
            _343 = _243 < 2;
            vec4 _351;
            if (_343)
            {
                _351 = cloudWays;
            }
            else
            {
                _351 = cloudMoreWays;
            }
            _353 = (_243 - 2 * (_243 / 2)) == 0;
            vec2 _359;
            if (_353)
            {
                _359 = _351.xy;
            }
            else
            {
                _359 = _351.zw;
            }
            _362 = cloudMaps[_243].w;
            _371 = cloudMaps[_243].z;
            vec4 _158 = textureLod(texture0, _342 + (vec2(dot(_334, _359) * _362, dot(_334, vec2(-_359.y, _359.x))) * _371), 0.0);
            _376 = uint(_243);
            _381 = cloudWeather[0];
            float _382 = _334.x;
            _385 = cloudWeather[1];
            float _386 = _334.y;
            _390 = cloudWeather[2];
            vec4 _392 = sin(((_381 * _382) + (_385 * _386)) + _390);
            _394 = cloudWeather[3];
            _397 = cloudWeather[4];
            _401 = cloudWeather[5];
            _410 = _243 * 8;
            _413 = cloudSuns[_410 + 1].w;
            _420 = cloudSuns[_410].w;
            float _422 = clamp(((clamp((_158[_376] - 4.0) + ((dot(_392, vec4(0.300000011920928955078125)) + dot(sin((((_394 * _382) + (_397 * _386)) + _401) + (_392.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * _413), 0.0, 1.0) * 1.5) - 0.3499999940395355224609375) + _420, 0.0, 1.0);
            if (_422 <= 0.0)
            {
                _532 = 0.0;
                break;
            }
            vec4 _436;
            if (_343)
            {
                _436 = cloudWays;
            }
            else
            {
                _436 = cloudMoreWays;
            }
            vec2 _442;
            if (_353)
            {
                _442 = _436.xy;
            }
            else
            {
                _442 = _436.zw;
            }
            vec3 _456 = cloudShapes[_243].xyz + (vec3(dot(_334, _442) * _362, dot(_334, vec2(-_442.y, _442.x)), _337.y * 0.3499999940395355224609375) * cloudShapes[_243].w);
            vec3 _457 = fract(_456);
            float _459 = _457.z * 64.0;
            float _461 = min(floor(_459), 63.0);
            vec4 _475 = textureLod(texture1, (((vec2(_461 - 8.0 * trunc(_461 / 8.0), floor(_461 * 0.125)) * 66.0) + vec2(1.0)) + (_457.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
            float _489 = _337.w * clamp(2.0 - (_328 * 0.066666670143604278564453125), 0.0, 1.0);
            float _521;
            if (_489 > 0.0)
            {
                vec3 _495 = fract(_456 * 5.0);
                float _497 = _495.z * 64.0;
                float _499 = min(floor(_497), 63.0);
                vec4 _513 = textureLod(texture1, (((vec2(_499 - 8.0 * trunc(_499 / 8.0), floor(_499 * 0.125)) * 66.0) + vec2(1.0)) + (_495.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _521 = mix(_513.xy, _513.zw, vec2(_497 - _499)).y - 0.4000000059604644775390625;
            }
            else
            {
                _521 = 0.0;
            }
            _532 = clamp((((mix(mix(_475.xy, _475.zw, vec2(_459 - _461)).x, 0.5, clamp(_328 * 0.008333333767950534820556640625, 0.0, 1.0)) - 1.0) + _422) * 1.5) - (((_521 * _489) * 0.3499999940395355224609375) * (1.0 - (_422 * 0.60000002384185791015625))), 0.0, 1.0);
            break;
        } while(false);
        if (_532 <= 0.0)
        {
            _200 = _199;
            _203 = _202;
            _205 = _204;
            continue;
        }
        float _538 = cloudSpans[_243].z * cloudSpans[_243].y;
        float _723;
        if (_538 > 5.0)
        {
            vec2 _554 = _334 + ((sunDirection.xz / vec2(max(length(sunDirection.xz), 0.001000000047497451305389404296875))) * (cloudSpans[_243].y * 0.25));
            float _722;
            do
            {
                vec4 _566;
                if (_343)
                {
                    _566 = cloudWays;
                }
                else
                {
                    _566 = cloudMoreWays;
                }
                vec2 _572;
                if (_353)
                {
                    _572 = _566.xy;
                }
                else
                {
                    _572 = _566.zw;
                }
                vec4 _157 = textureLod(texture0, _342 + (vec2(dot(_554, _572) * _362, dot(_554, vec2(-_572.y, _572.x))) * _371), 0.0);
                float _588 = _554.x;
                float _590 = _554.y;
                vec4 _594 = sin(((_381 * _588) + (_385 * _590)) + _390);
                float _612 = clamp(((clamp((_157[_376] - 4.0) + ((dot(_594, vec4(0.300000011920928955078125)) + dot(sin((((_394 * _588) + (_397 * _590)) + _401) + (_594.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * _413), 0.0, 1.0) * 1.5) - 0.3499999940395355224609375) + _420, 0.0, 1.0);
                if (_612 <= 0.0)
                {
                    _722 = 0.0;
                    break;
                }
                vec4 _626;
                if (_343)
                {
                    _626 = cloudWays;
                }
                else
                {
                    _626 = cloudMoreWays;
                }
                vec2 _632;
                if (_353)
                {
                    _632 = _626.xy;
                }
                else
                {
                    _632 = _626.zw;
                }
                vec3 _646 = cloudShapes[_243].xyz + (vec3(dot(_554, _632) * _362, dot(_554, vec2(-_632.y, _632.x)), _337.y * 0.3499999940395355224609375) * cloudShapes[_243].w);
                vec3 _647 = fract(_646);
                float _649 = _647.z * 64.0;
                float _651 = min(floor(_649), 63.0);
                vec4 _665 = textureLod(texture1, (((vec2(_651 - 8.0 * trunc(_651 / 8.0), floor(_651 * 0.125)) * 66.0) + vec2(1.0)) + (_647.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                float _679 = _337.w * clamp(2.0 - (_328 * 0.066666670143604278564453125), 0.0, 1.0);
                float _711;
                if (_679 > 0.0)
                {
                    vec3 _685 = fract(_646 * 5.0);
                    float _687 = _685.z * 64.0;
                    float _689 = min(floor(_687), 63.0);
                    vec4 _703 = textureLod(texture1, (((vec2(_689 - 8.0 * trunc(_689 / 8.0), floor(_689 * 0.125)) * 66.0) + vec2(1.0)) + (_685.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    _711 = mix(_703.xy, _703.zw, vec2(_687 - _689)).y - 0.4000000059604644775390625;
                }
                else
                {
                    _711 = 0.0;
                }
                _722 = clamp((((mix(mix(_665.xy, _665.zw, vec2(_649 - _651)).x, 0.5, clamp(_328 * 0.008333333767950534820556640625, 0.0, 1.0)) - 1.0) + _612) * 1.5) - (((_711 * _679) * 0.3499999940395355224609375) * (1.0 - (_612 * 0.60000002384185791015625))), 0.0, 1.0);
                break;
            } while(false);
            _723 = _722;
        }
        else
        {
            _723 = _532;
        }
        float _728 = exp((-((min(_538 * 0.60000002384185791015625, 20.0) * _532) * _532)) / max(abs(_211), 0.300000011920928955078125));
        float _729 = 1.0 - _728;
        bool _741 = _211 >= 0.0;
        float _751;
        if (_741)
        {
            _751 = 0.5 - (0.3499999940395355224609375 * _532);
        }
        else
        {
            _751 = 0.60000002384185791015625 + (0.4000000059604644775390625 * _532);
        }
        float _760 = clamp(((_267 * sunDirection.y) + (_328 * _164)) / _267, -1.0, 1.0);
        float _769 = (((float(int(sign(_760))) * pow(abs(_760), 0.3333333432674407958984375)) * 0.5) + 0.5) * 7.0;
        int _771 = min(int(_769), 6);
        int _772 = _410 + _771;
        float _793 = clamp(_751, 0.0, 1.0);
        float _804 = _328 * 1000.0;
        float _809 = eye.y + ((_261 - cloudHeight) * 1000.0);
        vec3 _853;
        if (airHides.y > 0.0)
        {
            float _825 = max((eye.y - airFloor) * airThinning, -4.0);
            float _828 = max((_809 - airFloor) * airThinning, -4.0);
            float _829 = _828 - _825;
            float _843;
            if (abs(_829) > 0.001000000047497451305389404296875)
            {
                _843 = (exp(-_825) - exp(-_828)) / _829;
            }
            else
            {
                _843 = exp(-_825);
            }
            _853 = exp((-airHides) * (_804 * _843));
        }
        else
        {
            _853 = vec3(exp((-cloudHaze) * _328));
        }
        vec3 _889;
        if (fogThickness > 0.0)
        {
            float _867 = max((eye.y - fogFloor) * fogThinning, -4.0);
            float _870 = max((_809 - fogFloor) * fogThinning, -4.0);
            float _871 = _870 - _867;
            float _885;
            if (abs(_871) > 0.001000000047497451305389404296875)
            {
                _885 = (exp(-_867) - exp(-_870)) / _871;
            }
            else
            {
                _885 = exp(-_867);
            }
            _889 = _853 * exp(((-fogThickness) * _804) * _885);
        }
        else
        {
            _889 = _853;
        }
        vec3 _894 = _204.xyz + ((((((mix(cloudSuns[_772].xyz, cloudSuns[_772 + 1].xyz, vec3(_769 - float(_771))) * dot(_197, vec3(1.0, 0.75, 0.60000002384185791015625) * exp(vec3(1.0, 0.300000011920928955078125, 0.07999999821186065673828125) * (-(((min(_538 * (0.1599999964237213134765625 + (0.300000011920928955078125 * _420)), 22.0) * _532) * mix(1.39999997615814208984375, 0.5, clamp(0.5 + ((_532 - _723) * 1.2000000476837158203125), 0.0, 1.0))) * (_741 ? 1.0 : 0.25)))))) * 0.89999997615814208984375) + (mix(cloudBelow, cloudAbove, vec3(0.25 + (0.75 * _793))) * mix(0.550000011920928955078125, 1.0, _793))) * _729) * _199) * _889);
        vec4 _895 = vec4(_894.x, _894.y, _894.z, _204.w);
        _895.w = _204.w + ((_199 * _729) * dot(_889, vec3(0.3333333432674407958984375)));
        _200 = _199 * _728;
        _203 = (_202 > 0.0) ? _202 : _328;
        _205 = _895;
    }
    if (_204.w < 0.00200000009499490261077880859375)
    {
        discard;
    }
    vec3 _908 = _204.xyz / vec3(_204.w);
    vec3 _952;
    if (isUnbounded != 0)
    {
        _952 = _908;
    }
    else
    {
        vec3 _951;
        do
        {
            float _927 = max(_908.x, max(_908.y, _908.z));
            if (_927 < 0.7599999904632568359375)
            {
                _951 = _908;
                break;
            }
            float _933 = 1.0 - (0.0576000027358531951904296875 / (_927 + (-0.519999980926513671875)));
            _951 = mix(mix(vec3(_933), (_908 * _933) / vec3(_927), vec3(1.0 / ((0.1500000059604644775390625 * (_927 - _933)) + 1.0))), mix(_908, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_908, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _908)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _952 = _951;
    }
    float _986;
    if (_202 > 0.0)
    {
        _986 = clamp(cloudToDepth.y - (cloudToDepth.x / ((_202 * 1000.0) * max(dot(_161, cloudForward), 0.001000000047497451305389404296875))), 0.0, 1.0);
    }
    else
    {
        _986 = 1.0;
    }
    finalColor = vec4((max((pow(max(_952, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125)) * _204.w, _204.w) * shownShare.x;
    gl_FragDepth = _986;
}
