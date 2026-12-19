// Made from cloud_flat.frag.hlsl by tools/build_shaders.py; edit that file instead. e873a37abfb10a06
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
        float _375;
        bool _376;
        int _410;
        float _412;
        vec2 _328 = _157.xz * _322;
        float _524;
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
            vec4 _153 = textureLod(texture0, _336 + (vec2(dot(_328, _353) * _356, dot(_328, vec2(-_353.y, _353.x))) * _365), 0.0);
            _370 = uint(_237);
            _375 = clamp((_322 - 25.0) * 0.00999999977648258209228515625, 0.0, 1.0);
            _376 = _375 > 0.0;
            float _407;
            if (_376)
            {
                float _379 = _328.x;
                float _381 = _328.y;
                vec4 _154 = textureLod(texture0, cloudFronts.xy + (vec2((_379 * 0.800000011920928955078125) - (_381 * 0.60000002384185791015625), (_379 * 0.60000002384185791015625) + (_381 * 0.800000011920928955078125)) * cloudFronts.z), 0.0);
                _407 = _153[_370] * mix(1.0, smoothstep(0.0500000007450580596923828125, 0.60000002384185791015625, _154[_370] + (_153[_370] * 0.300000011920928955078125)) * 1.25, _375);
            }
            else
            {
                _407 = _153[_370];
            }
            _410 = _237 * 8;
            _412 = cloudSuns[_410].w;
            float _414 = clamp(((_407 * 1.5) - 0.3499999940395355224609375) + _412, 0.0, 1.0);
            if (_414 <= 0.0)
            {
                _524 = 0.0;
                break;
            }
            vec4 _428;
            if (_337)
            {
                _428 = cloudWays;
            }
            else
            {
                _428 = cloudMoreWays;
            }
            vec2 _434;
            if (_347)
            {
                _434 = _428.xy;
            }
            else
            {
                _434 = _428.zw;
            }
            vec3 _448 = cloudShapes[_237].xyz + (vec3(dot(_328, _434) * _356, dot(_328, vec2(-_434.y, _434.x)), _331.y * 0.3499999940395355224609375) * cloudShapes[_237].w);
            vec3 _449 = fract(_448);
            float _451 = _449.z * 64.0;
            float _453 = min(floor(_451), 63.0);
            vec4 _467 = textureLod(texture1, (((vec2(_453 - 8.0 * trunc(_453 / 8.0), floor(_453 * 0.125)) * 66.0) + vec2(1.0)) + (_449.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
            float _481 = _331.w * clamp(2.0 - (_322 * 0.066666670143604278564453125), 0.0, 1.0);
            float _513;
            if (_481 > 0.0)
            {
                vec3 _487 = fract(_448 * 5.0);
                float _489 = _487.z * 64.0;
                float _491 = min(floor(_489), 63.0);
                vec4 _505 = textureLod(texture1, (((vec2(_491 - 8.0 * trunc(_491 / 8.0), floor(_491 * 0.125)) * 66.0) + vec2(1.0)) + (_487.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _513 = mix(_505.xy, _505.zw, vec2(_489 - _491)).y - 0.4000000059604644775390625;
            }
            else
            {
                _513 = 0.0;
            }
            _524 = clamp((((mix(mix(_467.xy, _467.zw, vec2(_451 - _453)).x, 0.5, clamp(_322 * 0.008333333767950534820556640625, 0.0, 1.0)) - 1.0) + _414) * 1.5) - (((_513 * _481) * 0.3499999940395355224609375) * (1.0 - (_414 * 0.60000002384185791015625))), 0.0, 1.0);
            break;
        } while(false);
        if (_524 <= 0.0)
        {
            _196 = _195;
            _199 = _198;
            continue;
        }
        float _530 = cloudSpans[_237].z * cloudSpans[_237].y;
        float _724;
        if (_530 > 5.0)
        {
            vec2 _546 = _328 + ((sunDirection.xz / vec2(max(length(sunDirection.xz), 0.001000000047497451305389404296875))) * (cloudSpans[_237].y * 0.25));
            float _723;
            do
            {
                vec4 _558;
                if (_337)
                {
                    _558 = cloudWays;
                }
                else
                {
                    _558 = cloudMoreWays;
                }
                vec2 _564;
                if (_347)
                {
                    _564 = _558.xy;
                }
                else
                {
                    _564 = _558.zw;
                }
                vec4 _151 = textureLod(texture0, _336 + (vec2(dot(_546, _564) * _356, dot(_546, vec2(-_564.y, _564.x))) * _365), 0.0);
                float _609;
                if (_376)
                {
                    float _581 = _546.x;
                    float _583 = _546.y;
                    vec4 _152 = textureLod(texture0, cloudFronts.xy + (vec2((_581 * 0.800000011920928955078125) - (_583 * 0.60000002384185791015625), (_581 * 0.60000002384185791015625) + (_583 * 0.800000011920928955078125)) * cloudFronts.z), 0.0);
                    _609 = _151[_370] * mix(1.0, smoothstep(0.0500000007450580596923828125, 0.60000002384185791015625, _152[_370] + (_151[_370] * 0.300000011920928955078125)) * 1.25, _375);
                }
                else
                {
                    _609 = _151[_370];
                }
                float _613 = clamp(((_609 * 1.5) - 0.3499999940395355224609375) + _412, 0.0, 1.0);
                if (_613 <= 0.0)
                {
                    _723 = 0.0;
                    break;
                }
                vec4 _627;
                if (_337)
                {
                    _627 = cloudWays;
                }
                else
                {
                    _627 = cloudMoreWays;
                }
                vec2 _633;
                if (_347)
                {
                    _633 = _627.xy;
                }
                else
                {
                    _633 = _627.zw;
                }
                vec3 _647 = cloudShapes[_237].xyz + (vec3(dot(_546, _633) * _356, dot(_546, vec2(-_633.y, _633.x)), _331.y * 0.3499999940395355224609375) * cloudShapes[_237].w);
                vec3 _648 = fract(_647);
                float _650 = _648.z * 64.0;
                float _652 = min(floor(_650), 63.0);
                vec4 _666 = textureLod(texture1, (((vec2(_652 - 8.0 * trunc(_652 / 8.0), floor(_652 * 0.125)) * 66.0) + vec2(1.0)) + (_648.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                float _680 = _331.w * clamp(2.0 - (_322 * 0.066666670143604278564453125), 0.0, 1.0);
                float _712;
                if (_680 > 0.0)
                {
                    vec3 _686 = fract(_647 * 5.0);
                    float _688 = _686.z * 64.0;
                    float _690 = min(floor(_688), 63.0);
                    vec4 _704 = textureLod(texture1, (((vec2(_690 - 8.0 * trunc(_690 / 8.0), floor(_690 * 0.125)) * 66.0) + vec2(1.0)) + (_686.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    _712 = mix(_704.xy, _704.zw, vec2(_688 - _690)).y - 0.4000000059604644775390625;
                }
                else
                {
                    _712 = 0.0;
                }
                _723 = clamp((((mix(mix(_666.xy, _666.zw, vec2(_650 - _652)).x, 0.5, clamp(_322 * 0.008333333767950534820556640625, 0.0, 1.0)) - 1.0) + _613) * 1.5) - (((_712 * _680) * 0.3499999940395355224609375) * (1.0 - (_613 * 0.60000002384185791015625))), 0.0, 1.0);
                break;
            } while(false);
            _724 = _723;
        }
        else
        {
            _724 = _524;
        }
        float _729 = exp((-((min(_530 * 0.60000002384185791015625, 20.0) * _524) * _524)) / max(abs(_205), 0.300000011920928955078125));
        float _730 = 1.0 - _729;
        bool _742 = _205 >= 0.0;
        float _752;
        if (_742)
        {
            _752 = 0.5 - (0.3499999940395355224609375 * _524);
        }
        else
        {
            _752 = 0.60000002384185791015625 + (0.4000000059604644775390625 * _524);
        }
        float _759 = clamp(((_261 * sunDirection.y) + (_322 * _160)) / _261, -1.0, 1.0);
        float _768 = (((float(int(sign(_759))) * pow(abs(_759), 0.3333333432674407958984375)) * 0.5) + 0.5) * 7.0;
        int _770 = min(int(_768), 6);
        int _771 = _410 + _770;
        float _792 = clamp(_752, 0.0, 1.0);
        float _803 = _322 * 1000.0;
        float _808 = eye.y + ((_255 - cloudHeight) * 1000.0);
        vec3 _852;
        if (airHides.y > 0.0)
        {
            float _824 = max((eye.y - airFloor) * airThinning, -4.0);
            float _827 = max((_808 - airFloor) * airThinning, -4.0);
            float _828 = _827 - _824;
            float _842;
            if (abs(_828) > 0.001000000047497451305389404296875)
            {
                _842 = (exp(-_824) - exp(-_827)) / _828;
            }
            else
            {
                _842 = exp(-_824);
            }
            _852 = exp((-airHides) * (_803 * _842));
        }
        else
        {
            _852 = vec3(exp((-cloudHaze) * _322));
        }
        vec3 _888;
        if (fogThickness > 0.0)
        {
            float _866 = max((eye.y - fogFloor) * fogThinning, -4.0);
            float _869 = max((_808 - fogFloor) * fogThinning, -4.0);
            float _870 = _869 - _866;
            float _884;
            if (abs(_870) > 0.001000000047497451305389404296875)
            {
                _884 = (exp(-_866) - exp(-_869)) / _870;
            }
            else
            {
                _884 = exp(-_866);
            }
            _888 = _852 * exp(((-fogThickness) * _803) * _884);
        }
        else
        {
            _888 = _852;
        }
        vec3 _893 = _198.xyz + ((((((mix(cloudSuns[_771].xyz, cloudSuns[_771 + 1].xyz, vec3(_768 - float(_770))) * dot(_193, vec3(1.0, 0.75, 0.60000002384185791015625) * exp(vec3(1.0, 0.300000011920928955078125, 0.07999999821186065673828125) * (-(((min(_530 * (0.1599999964237213134765625 + (0.300000011920928955078125 * _412)), 22.0) * _524) * mix(1.39999997615814208984375, 0.5, clamp(0.5 + ((_524 - _724) * 1.2000000476837158203125), 0.0, 1.0))) * (_742 ? 1.0 : 0.25)))))) * 0.89999997615814208984375) + (mix(cloudBelow, cloudAbove, vec3(0.25 + (0.75 * _792))) * mix(0.550000011920928955078125, 1.0, _792))) * _730) * _195) * _888);
        vec4 _894 = vec4(_893.x, _893.y, _893.z, _198.w);
        _894.w = _198.w + ((_195 * _730) * dot(_888, vec3(0.3333333432674407958984375)));
        _196 = _195 * _729;
        _199 = _894;
    }
    if (_198.w < 0.00200000009499490261077880859375)
    {
        discard;
    }
    vec3 _907 = _198.xyz / vec3(_198.w);
    vec3 _951;
    if (isUnbounded != 0)
    {
        _951 = _907;
    }
    else
    {
        vec3 _950;
        do
        {
            float _926 = max(_907.x, max(_907.y, _907.z));
            if (_926 < 0.7599999904632568359375)
            {
                _950 = _907;
                break;
            }
            float _932 = 1.0 - (0.0576000027358531951904296875 / (_926 + (-0.519999980926513671875)));
            _950 = mix(mix(vec3(_932), (_907 * _932) / vec3(_926), vec3(1.0 / ((0.1500000059604644775390625 * (_926 - _932)) + 1.0))), mix(_907, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_907, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _907)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _951 = _950;
    }
    finalColor = vec4((max((pow(max(_951, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125)) * _198.w, _198.w);
}
