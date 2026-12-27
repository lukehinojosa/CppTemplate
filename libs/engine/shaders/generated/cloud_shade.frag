// Made from cloud_shade.frag.hlsl by tools/build_shaders.py; edit that file instead. 7a35c9c36c74faa7
uniform vec4 cloudSpans[4];
uniform vec4 cloudMaps[4];
uniform vec4 cloudShapes[4];
uniform vec4 cloudSuns[32];
uniform vec4 cloudWays;
uniform vec4 cloudMoreWays;
uniform vec4 cloudWeather[6];
uniform vec4 cloudPainted[32];
uniform int cloudPaintedCount;
uniform vec4 cloudTowers;
uniform vec4 cloudTowersAt;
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
uniform float isFlat;
uniform vec3 eye;
uniform float shadePad;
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
uniform vec4 shadeArea;

uniform sampler2D cloudMap;
uniform sampler2D cloudNoise;
uniform sampler2D towerShapes;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _151 = shadeArea.xy + (pass_TEXCOORD0 * shadeArea.z);
    float _157 = max(sunDirection.y, 0.0500000007450580596923828125);
    vec2 _159 = sunDirection.xz / vec2(_157);
    float _161 = min(1.0 / _157, 6.0);
    float _163;
    _163 = 0.0;
    float _164;
    int _166 = 0;
    for (;;)
    {
        bool _176;
        if (_166 < 4)
        {
            _176 = _166 < cloudCount;
        }
        else
        {
            _176 = false;
        }
        if (_176)
        {
            if (cloudSpans[_166].z <= 0.0)
            {
                _164 = _163;
                int _167 = _166 + 1;
                _163 = _164;
                _166 = _167;
                continue;
            }
            if (isFlat > 0.0)
            {
                vec2 _194 = _151 + (_159 * (cloudSpans[_166].x + (cloudSpans[_166].y * 0.4000000059604644775390625)));
                float _445;
                do
                {
                    float _199 = _194.x;
                    float _203 = _194.y;
                    vec4 _209 = sin(((cloudWeather[0] * _199) + (cloudWeather[1] * _203)) + cloudWeather[2]);
                    float _225;
                    _225 = 0.0;
                    for (int _228 = 0; _228 < cloudPaintedCount; )
                    {
                        vec2 _240 = (_194 - cloudPainted[_228].xy) * cloudPainted[_228].z;
                        float _243 = clamp(1.0 - dot(_240, _240), 0.0, 1.0);
                        _225 += ((cloudPainted[_228].w * _243) * _243);
                        _228++;
                        continue;
                    }
                    int _252 = _166 * 8;
                    bool _260 = _166 < 2;
                    vec4 _268;
                    if (_260)
                    {
                        _268 = cloudWays;
                    }
                    else
                    {
                        _268 = cloudMoreWays;
                    }
                    bool _270 = (_166 - 2 * (_166 / 2)) == 0;
                    vec2 _276;
                    if (_270)
                    {
                        _276 = _268.xy;
                    }
                    else
                    {
                        _276 = _268.zw;
                    }
                    vec2 _290 = cloudMaps[_166].xy + (vec2(dot(_194, _276) * cloudMaps[_166].w, dot(_194, vec2(-_276.y, _276.x))) * cloudMaps[_166].z);
                    vec4 _143 = textureLod(cloudMap, _290, 0.0);
                    float _332;
                    do
                    {
                        int _303 = _252 + 7;
                        if (cloudSuns[_303].w <= 0.0)
                        {
                            _332 = 1.0;
                            break;
                        }
                        float _309 = _290.x;
                        float _311 = _290.y;
                        _332 = 1.0 - ((cloudSuns[_303].w * 0.800000011920928955078125) * (0.5 - (0.5 * sin((295.309722900390625 * _311) + (1.7000000476837158203125 * (sin(6.283185482025146484375 * ((7.0 * _309) + (3.0 * _311))) + (0.60000002384185791015625 * sin(6.283185482025146484375 * ((17.0 * _309) - (5.0 * _311))))))))));
                        break;
                    } while(false);
                    float _339 = clamp((((clamp((_143[uint(_166)] - 4.0) + (((dot(_209, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _199) + (cloudWeather[4] * _203)) + cloudWeather[5]) + (_209.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) + _225) * cloudSuns[_252 + 1].w), 0.0, 1.0) * _332) * 1.5) - 0.3499999940395355224609375) + cloudSuns[_252].w, 0.0, 1.0);
                    if (_339 <= 0.0)
                    {
                        _445 = 0.0;
                        break;
                    }
                    vec4 _350;
                    if (_260)
                    {
                        _350 = cloudWays;
                    }
                    else
                    {
                        _350 = cloudMoreWays;
                    }
                    vec2 _356;
                    if (_270)
                    {
                        _356 = _350.xy;
                    }
                    else
                    {
                        _356 = _350.zw;
                    }
                    vec3 _369 = vec3(dot(_194, _356) * cloudMaps[_166].w, dot(_194, vec2(-_356.y, _356.x)), cloudSpans[_166].y * 0.3499999940395355224609375) * cloudShapes[_166].w;
                    vec3 _376 = cloudShapes[_166].xyz + vec3(dot(_369, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_369, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_369, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
                    vec3 _377 = fract(_376);
                    float _379 = _377.z * 64.0;
                    float _381 = min(floor(_379), 63.0);
                    vec4 _395 = textureLod(cloudNoise, (((vec2(_381 - 8.0 * trunc(_381 / 8.0), floor(_381 * 0.125)) * 66.0) + vec2(1.0)) + (_377.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _434;
                    if (cloudSpans[_166].w > 0.0)
                    {
                        vec3 _408 = fract(_376 * 5.0);
                        float _410 = _408.z * 64.0;
                        float _412 = min(floor(_410), 63.0);
                        vec4 _426 = textureLod(cloudNoise, (((vec2(_412 - 8.0 * trunc(_412 / 8.0), floor(_412 * 0.125)) * 66.0) + vec2(1.0)) + (_408.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        _434 = 0.60000002384185791015625 - mix(_426.xy, _426.zw, vec2(_410 - _412)).y;
                    }
                    else
                    {
                        _434 = 0.0;
                    }
                    _445 = clamp((((mix(_395.xy, _395.zw, vec2(_379 - _381)).x - 1.0) + _339) * 1.5) - (((_434 * cloudSpans[_166].w) * 0.3499999940395355224609375) * (1.0 - (_339 * 0.60000002384185791015625))), 0.0, 1.0);
                    break;
                } while(false);
                _164 = _163 + ((min((cloudSpans[_166].z * cloudSpans[_166].y) * 0.60000002384185791015625, 20.0) * _445) * _445);
                int _167 = _166 + 1;
                _163 = _164;
                _166 = _167;
                continue;
            }
            vec2 _458 = _151 + (_159 * cloudSpans[_166].x);
            float _461 = _458.x;
            float _465 = _458.y;
            vec4 _471 = sin(((cloudWeather[0] * _461) + (cloudWeather[1] * _465)) + cloudWeather[2]);
            float _487;
            _487 = 0.0;
            for (int _490 = 0; _490 < cloudPaintedCount; )
            {
                vec2 _502 = (_458 - cloudPainted[_490].xy) * cloudPainted[_490].z;
                float _505 = clamp(1.0 - dot(_502, _502), 0.0, 1.0);
                _487 += ((cloudPainted[_490].w * _505) * _505);
                _490++;
                continue;
            }
            float _513 = (dot(_471, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _461) + (cloudWeather[4] * _465)) + cloudWeather[5]) + (_471.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) + _487;
            float _515;
            _515 = _163;
            float _516;
            for (int _518 = 0; _518 < 10; _515 = _516, _518++)
            {
                float _524 = float(_518) + 0.5;
                bool _526 = _166 == 0;
                bool _532;
                if (_526)
                {
                    _532 = cloudTowers.x < 1.0;
                }
                else
                {
                    _532 = false;
                }
                float _539;
                if (_532)
                {
                    _539 = 0.010000000707805156707763671875 * (_524 * _524);
                }
                else
                {
                    _539 = _524 * 0.100000001490116119384765625;
                }
                float _541 = cloudSpans[_166].x + (cloudSpans[_166].y * _539);
                vec2 _543 = _151 + (_159 * _541);
                bool _549;
                if (_526)
                {
                    _549 = cloudTowers.z > 0.0;
                }
                else
                {
                    _549 = false;
                }
                vec2 _642;
                vec2 _643;
                float _644;
                float _645;
                float _646;
                vec2 _647;
                float _648;
                if (_549)
                {
                    vec2 _559 = floor(cloudTowersAt.xy + (_543 * cloudTowers.y));
                    vec4 _570 = fract((roundEven(fract(_559 * vec2(0.015625)) * 64.0) + vec2(cloudTowers.w)).xyxy * vec4(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125, 0.109899997711181640625));
                    vec4 _575 = _570 + vec4(dot(_570, _570.wzxy + vec4(33.3300018310546875)));
                    vec4 _581 = fract((_575.xxyz + _575.yzzw) * _575.zywx);
                    vec4 _583 = fract(_581 * vec4(61.700000762939453125, 83.3000030517578125, 47.90000152587890625, 71.09999847412109375));
                    float _585 = mix(0.5, 0.7200000286102294921875, _581.x);
                    vec2 _590 = vec2(0.5) + ((_581.yz - vec2(0.5)) * (1.0 - _585));
                    float _597 = _583.z * 6.283185482025146484375;
                    vec2 _604 = ((_559 + _590) - cloudTowersAt.xy) / vec2(cloudTowers.y);
                    _642 = _559;
                    _643 = _590;
                    _644 = _585;
                    _645 = mix(0.60000002384185791015625, 1.0, _583.x);
                    _646 = floor(_583.y * 3.999000072479248046875);
                    _647 = vec2(cos(_597), sin(_597));
                    _648 = min((((cloudTowers.z * 1.2999999523162841796875) - _581.w) + ((clamp(textureLod(cloudMap, cloudMaps[0].xy + (vec2(dot(_604, cloudWays.xy) * cloudMaps[0].w, dot(_604, vec2(-cloudWays.y, cloudWays.x))) * cloudMaps[0].z), 0.0).x - 4.0, 0.0, 1.0) - 0.5) * 0.300000011920928955078125)) * 3.0, 1.0);
                }
                else
                {
                    _642 = vec2(0.0);
                    _643 = vec2(0.0);
                    _644 = 1.0;
                    _645 = 1.0;
                    _646 = 0.0;
                    _647 = vec2(0.0);
                    _648 = -1.0;
                }
                vec3 _651 = vec3(_543.x, 0.0, _543.y);
                float _958;
                do
                {
                    float _654 = _541 - cloudSpans[_166].x;
                    float _662;
                    if (_526)
                    {
                        _662 = cloudTowers.x;
                    }
                    else
                    {
                        _662 = 1.0;
                    }
                    float _664 = _654 / (cloudSpans[_166].y * _662);
                    bool _670;
                    if (_664 > 0.0)
                    {
                        _670 = _541 >= (cloudSpans[_166].x + cloudSpans[_166].y);
                    }
                    else
                    {
                        _670 = true;
                    }
                    if (_670)
                    {
                        _958 = 0.0;
                        break;
                    }
                    float _778;
                    float _779;
                    if (_664 < 1.0)
                    {
                        vec2 _676 = _651.xz;
                        int _677 = _166 * 8;
                        vec4 _693;
                        if (_166 < 2)
                        {
                            _693 = cloudWays;
                        }
                        else
                        {
                            _693 = cloudMoreWays;
                        }
                        vec2 _701;
                        if ((_166 - 2 * (_166 / 2)) == 0)
                        {
                            _701 = _693.xy;
                        }
                        else
                        {
                            _701 = _693.zw;
                        }
                        vec2 _715 = cloudMaps[_166].xy + (vec2(dot(_676, _701) * cloudMaps[_166].w, dot(_676, vec2(-_701.y, _701.x))) * cloudMaps[_166].z);
                        vec4 _142 = textureLod(cloudMap, _715, 0.0);
                        float _757;
                        do
                        {
                            int _728 = _677 + 7;
                            if (cloudSuns[_728].w <= 0.0)
                            {
                                _757 = 1.0;
                                break;
                            }
                            float _734 = _715.x;
                            float _736 = _715.y;
                            _757 = 1.0 - ((cloudSuns[_728].w * 0.800000011920928955078125) * (0.5 - (0.5 * sin((295.309722900390625 * _736) + (1.7000000476837158203125 * (sin(6.283185482025146484375 * ((7.0 * _734) + (3.0 * _736))) + (0.60000002384185791015625 * sin(6.283185482025146484375 * ((17.0 * _734) - (5.0 * _736))))))))));
                            break;
                        } while(false);
                        float _758 = clamp((_142[uint(_166)] - 4.0) + (_513 * cloudSuns[_677 + 1].w), 0.0, 1.0) * _757;
                        float _759 = mix(0.25, 1.0, _758);
                        float _765 = clamp(((_758 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_677].w, 0.0, 1.0);
                        _778 = smoothstep(0.0, 0.449999988079071044921875, _765);
                        _779 = (_765 * clamp((_664 - (0.100000001490116119384765625 * (1.0 - _758))) * 9.0, 0.0, 1.0)) * clamp((_759 - _664) / (_759 * 0.550000011920928955078125), 0.0, 1.0);
                    }
                    else
                    {
                        _778 = 1.0;
                        _779 = 0.0;
                    }
                    float _861;
                    if (_648 > 0.0)
                    {
                        float _860;
                        do
                        {
                            vec2 _797 = (((cloudTowersAt.xy + (_651.xz * cloudTowers.y)) - _642) - _643) / vec2(_644);
                            float _798 = _797.x;
                            float _801 = _797.y;
                            vec3 _811 = vec3((_798 * _647.x) - (_801 * _647.y), (_798 * _647.y) + (_801 * _647.x), ((_654 / cloudSpans[_166].y) / _645) - 0.5) + vec3(0.5);
                            bool _819;
                            if (!any(lessThan(_811, vec3(0.0))))
                            {
                                _819 = any(greaterThanEqual(_811, vec3(1.0)));
                            }
                            else
                            {
                                _819 = true;
                            }
                            if (_819)
                            {
                                _860 = -1.0;
                                break;
                            }
                            float _825 = max((_811.z * 64.0) - 0.5, 0.0);
                            float _830 = floor(_825) + (floor(_646 * 0.5) * 64.0);
                            vec4 _844 = textureLod(towerShapes, (((vec2(_830 - 16.0 * trunc(_830 / 16.0), floor(_830 * 0.0625)) * 66.0) + vec2(1.0)) + (_811.xy * 64.0)) * vec2(0.000946969725191593170166015625, 0.00189393945038318634033203125), 0.0);
                            vec2 _852;
                            if ((_646 - 2.0 * trunc(_646 / 2.0)) < 0.5)
                            {
                                _852 = _844.xy;
                            }
                            else
                            {
                                _852 = _844.zw;
                            }
                            _860 = (mix(_852.x, _852.y, fract(_825)) - 1.0) + (_648 * 0.5);
                            break;
                        } while(false);
                        _861 = _860;
                    }
                    else
                    {
                        _861 = -1.0;
                    }
                    bool _866;
                    if (_779 <= 0.0199999995529651641845703125)
                    {
                        _866 = _861 <= (-0.119999997317790985107421875);
                    }
                    else
                    {
                        _866 = false;
                    }
                    if (_866)
                    {
                        _958 = 0.0;
                        break;
                    }
                    vec2 _869 = _651.xz;
                    vec4 _878;
                    if (_166 < 2)
                    {
                        _878 = cloudWays;
                    }
                    else
                    {
                        _878 = cloudMoreWays;
                    }
                    vec2 _886;
                    if ((_166 - 2 * (_166 / 2)) == 0)
                    {
                        _886 = _878.xy;
                    }
                    else
                    {
                        _886 = _878.zw;
                    }
                    vec3 _900 = vec3(dot(_869, _886) * cloudMaps[_166].w, dot(_869, vec2(-_886.y, _886.x)), _654) * cloudShapes[_166].w;
                    vec3 _908 = fract(cloudShapes[_166].xyz + vec3(dot(_900, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_900, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_900, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375))));
                    float _910 = _908.z * 64.0;
                    float _912 = min(floor(_910), 63.0);
                    vec4 _926 = textureLod(cloudNoise, (((vec2(_912 - 8.0 * trunc(_912 / 8.0), floor(_912 * 0.125)) * 66.0) + vec2(1.0)) + (_908.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec2 _931 = mix(_926.xy, _926.zw, vec2(_910 - _912));
                    float _943;
                    if (_779 > 0.0199999995529651641845703125)
                    {
                        _943 = clamp(((_931.x - 1.0) + _779) / max(_779, 0.3499999940395355224609375), 0.0, 1.0) * _778;
                    }
                    else
                    {
                        _943 = 0.0;
                    }
                    _958 = max(_943, clamp((_861 + ((((_931.y * 0.449999988079071044921875) + (_931.x * 0.550000011920928955078125)) - 0.5) * 0.23999999463558197021484375)) * 4.0, 0.0, 1.0) * clamp(_664 * 9.0, 0.0, 1.0));
                    break;
                } while(false);
                float _965;
                if (_532)
                {
                    _965 = _524 * 0.20000000298023223876953125;
                }
                else
                {
                    _965 = 1.0;
                }
                _516 = _515 + (((((_958 * cloudSpans[_166].z) * cloudSpans[_166].y) * _965) * _161) * 0.100000001490116119384765625);
            }
            _164 = _515;
            int _167 = _166 + 1;
            _163 = _164;
            _166 = _167;
            continue;
        }
        else
        {
            break;
        }
    }
    float _971 = mix(0.0599999986588954925537109375, 1.0, exp(-_163));
    finalColor = vec4(_971, _971, _971, 1.0);
}
