// Made from cloud_flat_over.frag.hlsl by tools/build_shaders.py; edit that file instead. fc92f1ddd9da8dd7
uniform vec4 cloudSpans[4];
uniform vec4 cloudMaps[4];
uniform vec4 cloudShapes[4];
uniform vec4 cloudSuns[32];
uniform vec4 cloudWays;
uniform vec4 cloudMoreWays;
uniform vec4 cloudFronts;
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
        float _381;
        bool _382;
        int _416;
        float _418;
        vec2 _334 = _161.xz * _328;
        float _530;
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
            vec4 _157 = textureLod(texture0, _342 + (vec2(dot(_334, _359) * _362, dot(_334, vec2(-_359.y, _359.x))) * _371), 0.0);
            _376 = uint(_243);
            _381 = clamp((_328 - 25.0) * 0.00999999977648258209228515625, 0.0, 1.0);
            _382 = _381 > 0.0;
            float _413;
            if (_382)
            {
                float _385 = _334.x;
                float _387 = _334.y;
                vec4 _158 = textureLod(texture0, cloudFronts.xy + (vec2((_385 * 0.800000011920928955078125) - (_387 * 0.60000002384185791015625), (_385 * 0.60000002384185791015625) + (_387 * 0.800000011920928955078125)) * cloudFronts.z), 0.0);
                _413 = _157[_376] * mix(1.0, smoothstep(0.0500000007450580596923828125, 0.60000002384185791015625, _158[_376] + (_157[_376] * 0.300000011920928955078125)) * 1.25, _381);
            }
            else
            {
                _413 = _157[_376];
            }
            _416 = _243 * 8;
            _418 = cloudSuns[_416].w;
            float _420 = clamp(((_413 * 1.5) - 0.3499999940395355224609375) + _418, 0.0, 1.0);
            if (_420 <= 0.0)
            {
                _530 = 0.0;
                break;
            }
            vec4 _434;
            if (_343)
            {
                _434 = cloudWays;
            }
            else
            {
                _434 = cloudMoreWays;
            }
            vec2 _440;
            if (_353)
            {
                _440 = _434.xy;
            }
            else
            {
                _440 = _434.zw;
            }
            vec3 _454 = cloudShapes[_243].xyz + (vec3(dot(_334, _440) * _362, dot(_334, vec2(-_440.y, _440.x)), _337.y * 0.3499999940395355224609375) * cloudShapes[_243].w);
            vec3 _455 = fract(_454);
            float _457 = _455.z * 64.0;
            float _459 = min(floor(_457), 63.0);
            vec4 _473 = textureLod(texture1, (((vec2(_459 - 8.0 * trunc(_459 / 8.0), floor(_459 * 0.125)) * 66.0) + vec2(1.0)) + (_455.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
            float _487 = _337.w * clamp(2.0 - (_328 * 0.066666670143604278564453125), 0.0, 1.0);
            float _519;
            if (_487 > 0.0)
            {
                vec3 _493 = fract(_454 * 5.0);
                float _495 = _493.z * 64.0;
                float _497 = min(floor(_495), 63.0);
                vec4 _511 = textureLod(texture1, (((vec2(_497 - 8.0 * trunc(_497 / 8.0), floor(_497 * 0.125)) * 66.0) + vec2(1.0)) + (_493.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _519 = mix(_511.xy, _511.zw, vec2(_495 - _497)).y - 0.4000000059604644775390625;
            }
            else
            {
                _519 = 0.0;
            }
            _530 = clamp((((mix(mix(_473.xy, _473.zw, vec2(_457 - _459)).x, 0.5, clamp(_328 * 0.008333333767950534820556640625, 0.0, 1.0)) - 1.0) + _420) * 1.5) - (((_519 * _487) * 0.3499999940395355224609375) * (1.0 - (_420 * 0.60000002384185791015625))), 0.0, 1.0);
            break;
        } while(false);
        if (_530 <= 0.0)
        {
            _200 = _199;
            _203 = _202;
            _205 = _204;
            continue;
        }
        float _536 = cloudSpans[_243].z * cloudSpans[_243].y;
        float _730;
        if (_536 > 5.0)
        {
            vec2 _552 = _334 + ((sunDirection.xz / vec2(max(length(sunDirection.xz), 0.001000000047497451305389404296875))) * (cloudSpans[_243].y * 0.25));
            float _729;
            do
            {
                vec4 _564;
                if (_343)
                {
                    _564 = cloudWays;
                }
                else
                {
                    _564 = cloudMoreWays;
                }
                vec2 _570;
                if (_353)
                {
                    _570 = _564.xy;
                }
                else
                {
                    _570 = _564.zw;
                }
                vec4 _155 = textureLod(texture0, _342 + (vec2(dot(_552, _570) * _362, dot(_552, vec2(-_570.y, _570.x))) * _371), 0.0);
                float _615;
                if (_382)
                {
                    float _587 = _552.x;
                    float _589 = _552.y;
                    vec4 _156 = textureLod(texture0, cloudFronts.xy + (vec2((_587 * 0.800000011920928955078125) - (_589 * 0.60000002384185791015625), (_587 * 0.60000002384185791015625) + (_589 * 0.800000011920928955078125)) * cloudFronts.z), 0.0);
                    _615 = _155[_376] * mix(1.0, smoothstep(0.0500000007450580596923828125, 0.60000002384185791015625, _156[_376] + (_155[_376] * 0.300000011920928955078125)) * 1.25, _381);
                }
                else
                {
                    _615 = _155[_376];
                }
                float _619 = clamp(((_615 * 1.5) - 0.3499999940395355224609375) + _418, 0.0, 1.0);
                if (_619 <= 0.0)
                {
                    _729 = 0.0;
                    break;
                }
                vec4 _633;
                if (_343)
                {
                    _633 = cloudWays;
                }
                else
                {
                    _633 = cloudMoreWays;
                }
                vec2 _639;
                if (_353)
                {
                    _639 = _633.xy;
                }
                else
                {
                    _639 = _633.zw;
                }
                vec3 _653 = cloudShapes[_243].xyz + (vec3(dot(_552, _639) * _362, dot(_552, vec2(-_639.y, _639.x)), _337.y * 0.3499999940395355224609375) * cloudShapes[_243].w);
                vec3 _654 = fract(_653);
                float _656 = _654.z * 64.0;
                float _658 = min(floor(_656), 63.0);
                vec4 _672 = textureLod(texture1, (((vec2(_658 - 8.0 * trunc(_658 / 8.0), floor(_658 * 0.125)) * 66.0) + vec2(1.0)) + (_654.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                float _686 = _337.w * clamp(2.0 - (_328 * 0.066666670143604278564453125), 0.0, 1.0);
                float _718;
                if (_686 > 0.0)
                {
                    vec3 _692 = fract(_653 * 5.0);
                    float _694 = _692.z * 64.0;
                    float _696 = min(floor(_694), 63.0);
                    vec4 _710 = textureLod(texture1, (((vec2(_696 - 8.0 * trunc(_696 / 8.0), floor(_696 * 0.125)) * 66.0) + vec2(1.0)) + (_692.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    _718 = mix(_710.xy, _710.zw, vec2(_694 - _696)).y - 0.4000000059604644775390625;
                }
                else
                {
                    _718 = 0.0;
                }
                _729 = clamp((((mix(mix(_672.xy, _672.zw, vec2(_656 - _658)).x, 0.5, clamp(_328 * 0.008333333767950534820556640625, 0.0, 1.0)) - 1.0) + _619) * 1.5) - (((_718 * _686) * 0.3499999940395355224609375) * (1.0 - (_619 * 0.60000002384185791015625))), 0.0, 1.0);
                break;
            } while(false);
            _730 = _729;
        }
        else
        {
            _730 = _530;
        }
        float _735 = exp((-((min(_536 * 0.60000002384185791015625, 20.0) * _530) * _530)) / max(abs(_211), 0.300000011920928955078125));
        float _736 = 1.0 - _735;
        bool _748 = _211 >= 0.0;
        float _758;
        if (_748)
        {
            _758 = 0.5 - (0.3499999940395355224609375 * _530);
        }
        else
        {
            _758 = 0.60000002384185791015625 + (0.4000000059604644775390625 * _530);
        }
        float _767 = clamp(((_267 * sunDirection.y) + (_328 * _164)) / _267, -1.0, 1.0);
        float _776 = (((float(int(sign(_767))) * pow(abs(_767), 0.3333333432674407958984375)) * 0.5) + 0.5) * 7.0;
        int _778 = min(int(_776), 6);
        int _779 = _416 + _778;
        float _800 = clamp(_758, 0.0, 1.0);
        float _811 = _328 * 1000.0;
        float _816 = eye.y + ((_261 - cloudHeight) * 1000.0);
        vec3 _860;
        if (airHides.y > 0.0)
        {
            float _832 = max((eye.y - airFloor) * airThinning, -4.0);
            float _835 = max((_816 - airFloor) * airThinning, -4.0);
            float _836 = _835 - _832;
            float _850;
            if (abs(_836) > 0.001000000047497451305389404296875)
            {
                _850 = (exp(-_832) - exp(-_835)) / _836;
            }
            else
            {
                _850 = exp(-_832);
            }
            _860 = exp((-airHides) * (_811 * _850));
        }
        else
        {
            _860 = vec3(exp((-cloudHaze) * _328));
        }
        vec3 _896;
        if (fogThickness > 0.0)
        {
            float _874 = max((eye.y - fogFloor) * fogThinning, -4.0);
            float _877 = max((_816 - fogFloor) * fogThinning, -4.0);
            float _878 = _877 - _874;
            float _892;
            if (abs(_878) > 0.001000000047497451305389404296875)
            {
                _892 = (exp(-_874) - exp(-_877)) / _878;
            }
            else
            {
                _892 = exp(-_874);
            }
            _896 = _860 * exp(((-fogThickness) * _811) * _892);
        }
        else
        {
            _896 = _860;
        }
        vec3 _901 = _204.xyz + ((((((mix(cloudSuns[_779].xyz, cloudSuns[_779 + 1].xyz, vec3(_776 - float(_778))) * dot(_197, vec3(1.0, 0.75, 0.60000002384185791015625) * exp(vec3(1.0, 0.300000011920928955078125, 0.07999999821186065673828125) * (-(((min(_536 * (0.1599999964237213134765625 + (0.300000011920928955078125 * _418)), 22.0) * _530) * mix(1.39999997615814208984375, 0.5, clamp(0.5 + ((_530 - _730) * 1.2000000476837158203125), 0.0, 1.0))) * (_748 ? 1.0 : 0.25)))))) * 0.89999997615814208984375) + (mix(cloudBelow, cloudAbove, vec3(0.25 + (0.75 * _800))) * mix(0.550000011920928955078125, 1.0, _800))) * _736) * _199) * _896);
        vec4 _902 = vec4(_901.x, _901.y, _901.z, _204.w);
        _902.w = _204.w + ((_199 * _736) * dot(_896, vec3(0.3333333432674407958984375)));
        _200 = _199 * _735;
        _203 = (_202 > 0.0) ? _202 : _328;
        _205 = _902;
    }
    if (_204.w < 0.00200000009499490261077880859375)
    {
        discard;
    }
    vec3 _915 = _204.xyz / vec3(_204.w);
    vec3 _959;
    if (isUnbounded != 0)
    {
        _959 = _915;
    }
    else
    {
        vec3 _958;
        do
        {
            float _934 = max(_915.x, max(_915.y, _915.z));
            if (_934 < 0.7599999904632568359375)
            {
                _958 = _915;
                break;
            }
            float _940 = 1.0 - (0.0576000027358531951904296875 / (_934 + (-0.519999980926513671875)));
            _958 = mix(mix(vec3(_940), (_915 * _940) / vec3(_934), vec3(1.0 / ((0.1500000059604644775390625 * (_934 - _940)) + 1.0))), mix(_915, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_915, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _915)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _959 = _958;
    }
    float _990;
    if (_202 > 0.0)
    {
        _990 = clamp(cloudToDepth.y - (cloudToDepth.x / ((_202 * 1000.0) * max(dot(_161, cloudForward), 0.001000000047497451305389404296875))), 0.0, 1.0);
    }
    else
    {
        _990 = 1.0;
    }
    finalColor = vec4((max((pow(max(_959, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125)) * _204.w, _204.w);
    gl_FragDepth = _990;
}
