// Made from cloud_shade.frag.hlsl by tools/build_shaders.py; edit that file instead. c8ffd09daae14b44
uniform vec4 cloudSpans[4];
uniform vec4 cloudMaps[4];
uniform vec4 cloudShapes[4];
uniform vec4 cloudSuns[32];
uniform vec4 cloudWays;
uniform vec4 cloudMoreWays;
uniform vec4 cloudWeather[6];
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
    vec2 _150 = shadeArea.xy + (pass_TEXCOORD0 * shadeArea.z);
    float _156 = max(sunDirection.y, 0.0500000007450580596923828125);
    vec2 _158 = sunDirection.xz / vec2(_156);
    float _160 = min(1.0 / _156, 6.0);
    float _162;
    _162 = 0.0;
    float _163;
    int _165 = 0;
    for (;;)
    {
        bool _175;
        if (_165 < 4)
        {
            _175 = _165 < cloudCount;
        }
        else
        {
            _175 = false;
        }
        if (_175)
        {
            if (cloudSpans[_165].z <= 0.0)
            {
                _163 = _162;
                int _166 = _165 + 1;
                _162 = _163;
                _165 = _166;
                continue;
            }
            if (isFlat > 0.0)
            {
                vec2 _193 = _150 + (_158 * (cloudSpans[_165].x + (cloudSpans[_165].y * 0.4000000059604644775390625)));
                float _419;
                do
                {
                    float _198 = _193.x;
                    float _202 = _193.y;
                    vec4 _208 = sin(((cloudWeather[0] * _198) + (cloudWeather[1] * _202)) + cloudWeather[2]);
                    int _226 = _165 * 8;
                    bool _234 = _165 < 2;
                    vec4 _242;
                    if (_234)
                    {
                        _242 = cloudWays;
                    }
                    else
                    {
                        _242 = cloudMoreWays;
                    }
                    bool _244 = (_165 - 2 * (_165 / 2)) == 0;
                    vec2 _250;
                    if (_244)
                    {
                        _250 = _242.xy;
                    }
                    else
                    {
                        _250 = _242.zw;
                    }
                    vec2 _264 = cloudMaps[_165].xy + (vec2(dot(_193, _250) * cloudMaps[_165].w, dot(_193, vec2(-_250.y, _250.x))) * cloudMaps[_165].z);
                    vec4 _142 = textureLod(cloudMap, _264, 0.0);
                    float _306;
                    do
                    {
                        int _277 = _226 + 7;
                        if (cloudSuns[_277].w <= 0.0)
                        {
                            _306 = 1.0;
                            break;
                        }
                        float _283 = _264.x;
                        float _285 = _264.y;
                        _306 = 1.0 - ((cloudSuns[_277].w * 0.800000011920928955078125) * (0.5 - (0.5 * sin((295.309722900390625 * _285) + (1.7000000476837158203125 * (sin(6.283185482025146484375 * ((7.0 * _283) + (3.0 * _285))) + (0.60000002384185791015625 * sin(6.283185482025146484375 * ((17.0 * _283) - (5.0 * _285))))))))));
                        break;
                    } while(false);
                    float _313 = clamp((((clamp((_142[uint(_165)] - 4.0) + ((dot(_208, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _198) + (cloudWeather[4] * _202)) + cloudWeather[5]) + (_208.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_226 + 1].w), 0.0, 1.0) * _306) * 1.5) - 0.3499999940395355224609375) + cloudSuns[_226].w, 0.0, 1.0);
                    if (_313 <= 0.0)
                    {
                        _419 = 0.0;
                        break;
                    }
                    vec4 _324;
                    if (_234)
                    {
                        _324 = cloudWays;
                    }
                    else
                    {
                        _324 = cloudMoreWays;
                    }
                    vec2 _330;
                    if (_244)
                    {
                        _330 = _324.xy;
                    }
                    else
                    {
                        _330 = _324.zw;
                    }
                    vec3 _343 = vec3(dot(_193, _330) * cloudMaps[_165].w, dot(_193, vec2(-_330.y, _330.x)), cloudSpans[_165].y * 0.3499999940395355224609375) * cloudShapes[_165].w;
                    vec3 _350 = cloudShapes[_165].xyz + vec3(dot(_343, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_343, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_343, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
                    vec3 _351 = fract(_350);
                    float _353 = _351.z * 64.0;
                    float _355 = min(floor(_353), 63.0);
                    vec4 _369 = textureLod(cloudNoise, (((vec2(_355 - 8.0 * trunc(_355 / 8.0), floor(_355 * 0.125)) * 66.0) + vec2(1.0)) + (_351.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _408;
                    if (cloudSpans[_165].w > 0.0)
                    {
                        vec3 _382 = fract(_350 * 5.0);
                        float _384 = _382.z * 64.0;
                        float _386 = min(floor(_384), 63.0);
                        vec4 _400 = textureLod(cloudNoise, (((vec2(_386 - 8.0 * trunc(_386 / 8.0), floor(_386 * 0.125)) * 66.0) + vec2(1.0)) + (_382.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        _408 = 0.60000002384185791015625 - mix(_400.xy, _400.zw, vec2(_384 - _386)).y;
                    }
                    else
                    {
                        _408 = 0.0;
                    }
                    _419 = clamp((((mix(_369.xy, _369.zw, vec2(_353 - _355)).x - 1.0) + _313) * 1.5) - (((_408 * cloudSpans[_165].w) * 0.3499999940395355224609375) * (1.0 - (_313 * 0.60000002384185791015625))), 0.0, 1.0);
                    break;
                } while(false);
                _163 = _162 + ((min((cloudSpans[_165].z * cloudSpans[_165].y) * 0.60000002384185791015625, 20.0) * _419) * _419);
                int _166 = _165 + 1;
                _162 = _163;
                _165 = _166;
                continue;
            }
            vec2 _432 = _150 + (_158 * cloudSpans[_165].x);
            float _435 = _432.x;
            float _439 = _432.y;
            vec4 _445 = sin(((cloudWeather[0] * _435) + (cloudWeather[1] * _439)) + cloudWeather[2]);
            float _462 = dot(_445, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _435) + (cloudWeather[4] * _439)) + cloudWeather[5]) + (_445.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125));
            float _464;
            _464 = _162;
            float _465;
            for (int _467 = 0; _467 < 10; _464 = _465, _467++)
            {
                float _473 = float(_467) + 0.5;
                bool _475 = _165 == 0;
                bool _481;
                if (_475)
                {
                    _481 = cloudTowers.x < 1.0;
                }
                else
                {
                    _481 = false;
                }
                float _488;
                if (_481)
                {
                    _488 = 0.010000000707805156707763671875 * (_473 * _473);
                }
                else
                {
                    _488 = _473 * 0.100000001490116119384765625;
                }
                float _490 = cloudSpans[_165].x + (cloudSpans[_165].y * _488);
                vec2 _492 = _150 + (_158 * _490);
                bool _498;
                if (_475)
                {
                    _498 = cloudTowers.z > 0.0;
                }
                else
                {
                    _498 = false;
                }
                vec2 _591;
                vec2 _592;
                float _593;
                float _594;
                float _595;
                vec2 _596;
                float _597;
                if (_498)
                {
                    vec2 _508 = floor(cloudTowersAt.xy + (_492 * cloudTowers.y));
                    vec4 _519 = fract((roundEven(fract(_508 * vec2(0.015625)) * 64.0) + vec2(cloudTowers.w)).xyxy * vec4(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125, 0.109899997711181640625));
                    vec4 _524 = _519 + vec4(dot(_519, _519.wzxy + vec4(33.3300018310546875)));
                    vec4 _530 = fract((_524.xxyz + _524.yzzw) * _524.zywx);
                    vec4 _532 = fract(_530 * vec4(61.700000762939453125, 83.3000030517578125, 47.90000152587890625, 71.09999847412109375));
                    float _534 = mix(0.5, 0.7200000286102294921875, _530.x);
                    vec2 _539 = vec2(0.5) + ((_530.yz - vec2(0.5)) * (1.0 - _534));
                    float _546 = _532.z * 6.283185482025146484375;
                    vec2 _553 = ((_508 + _539) - cloudTowersAt.xy) / vec2(cloudTowers.y);
                    _591 = _508;
                    _592 = _539;
                    _593 = _534;
                    _594 = mix(0.60000002384185791015625, 1.0, _532.x);
                    _595 = floor(_532.y * 3.999000072479248046875);
                    _596 = vec2(cos(_546), sin(_546));
                    _597 = min((((cloudTowers.z * 1.2999999523162841796875) - _530.w) + ((clamp(textureLod(cloudMap, cloudMaps[0].xy + (vec2(dot(_553, cloudWays.xy) * cloudMaps[0].w, dot(_553, vec2(-cloudWays.y, cloudWays.x))) * cloudMaps[0].z), 0.0).x - 4.0, 0.0, 1.0) - 0.5) * 0.300000011920928955078125)) * 3.0, 1.0);
                }
                else
                {
                    _591 = vec2(0.0);
                    _592 = vec2(0.0);
                    _593 = 1.0;
                    _594 = 1.0;
                    _595 = 0.0;
                    _596 = vec2(0.0);
                    _597 = -1.0;
                }
                vec3 _600 = vec3(_492.x, 0.0, _492.y);
                float _907;
                do
                {
                    float _603 = _490 - cloudSpans[_165].x;
                    float _611;
                    if (_475)
                    {
                        _611 = cloudTowers.x;
                    }
                    else
                    {
                        _611 = 1.0;
                    }
                    float _613 = _603 / (cloudSpans[_165].y * _611);
                    bool _619;
                    if (_613 > 0.0)
                    {
                        _619 = _490 >= (cloudSpans[_165].x + cloudSpans[_165].y);
                    }
                    else
                    {
                        _619 = true;
                    }
                    if (_619)
                    {
                        _907 = 0.0;
                        break;
                    }
                    float _727;
                    float _728;
                    if (_613 < 1.0)
                    {
                        vec2 _625 = _600.xz;
                        int _626 = _165 * 8;
                        vec4 _642;
                        if (_165 < 2)
                        {
                            _642 = cloudWays;
                        }
                        else
                        {
                            _642 = cloudMoreWays;
                        }
                        vec2 _650;
                        if ((_165 - 2 * (_165 / 2)) == 0)
                        {
                            _650 = _642.xy;
                        }
                        else
                        {
                            _650 = _642.zw;
                        }
                        vec2 _664 = cloudMaps[_165].xy + (vec2(dot(_625, _650) * cloudMaps[_165].w, dot(_625, vec2(-_650.y, _650.x))) * cloudMaps[_165].z);
                        vec4 _141 = textureLod(cloudMap, _664, 0.0);
                        float _706;
                        do
                        {
                            int _677 = _626 + 7;
                            if (cloudSuns[_677].w <= 0.0)
                            {
                                _706 = 1.0;
                                break;
                            }
                            float _683 = _664.x;
                            float _685 = _664.y;
                            _706 = 1.0 - ((cloudSuns[_677].w * 0.800000011920928955078125) * (0.5 - (0.5 * sin((295.309722900390625 * _685) + (1.7000000476837158203125 * (sin(6.283185482025146484375 * ((7.0 * _683) + (3.0 * _685))) + (0.60000002384185791015625 * sin(6.283185482025146484375 * ((17.0 * _683) - (5.0 * _685))))))))));
                            break;
                        } while(false);
                        float _707 = clamp((_141[uint(_165)] - 4.0) + (_462 * cloudSuns[_626 + 1].w), 0.0, 1.0) * _706;
                        float _708 = mix(0.25, 1.0, _707);
                        float _714 = clamp(((_707 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_626].w, 0.0, 1.0);
                        _727 = smoothstep(0.0, 0.449999988079071044921875, _714);
                        _728 = (_714 * clamp((_613 - (0.100000001490116119384765625 * (1.0 - _707))) * 9.0, 0.0, 1.0)) * clamp((_708 - _613) / (_708 * 0.550000011920928955078125), 0.0, 1.0);
                    }
                    else
                    {
                        _727 = 1.0;
                        _728 = 0.0;
                    }
                    float _810;
                    if (_597 > 0.0)
                    {
                        float _809;
                        do
                        {
                            vec2 _746 = (((cloudTowersAt.xy + (_600.xz * cloudTowers.y)) - _591) - _592) / vec2(_593);
                            float _747 = _746.x;
                            float _750 = _746.y;
                            vec3 _760 = vec3((_747 * _596.x) - (_750 * _596.y), (_747 * _596.y) + (_750 * _596.x), ((_603 / cloudSpans[_165].y) / _594) - 0.5) + vec3(0.5);
                            bool _768;
                            if (!any(lessThan(_760, vec3(0.0))))
                            {
                                _768 = any(greaterThanEqual(_760, vec3(1.0)));
                            }
                            else
                            {
                                _768 = true;
                            }
                            if (_768)
                            {
                                _809 = -1.0;
                                break;
                            }
                            float _774 = max((_760.z * 64.0) - 0.5, 0.0);
                            float _779 = floor(_774) + (floor(_595 * 0.5) * 64.0);
                            vec4 _793 = textureLod(towerShapes, (((vec2(_779 - 16.0 * trunc(_779 / 16.0), floor(_779 * 0.0625)) * 66.0) + vec2(1.0)) + (_760.xy * 64.0)) * vec2(0.000946969725191593170166015625, 0.00189393945038318634033203125), 0.0);
                            vec2 _801;
                            if ((_595 - 2.0 * trunc(_595 / 2.0)) < 0.5)
                            {
                                _801 = _793.xy;
                            }
                            else
                            {
                                _801 = _793.zw;
                            }
                            _809 = (mix(_801.x, _801.y, fract(_774)) - 1.0) + (_597 * 0.5);
                            break;
                        } while(false);
                        _810 = _809;
                    }
                    else
                    {
                        _810 = -1.0;
                    }
                    bool _815;
                    if (_728 <= 0.0199999995529651641845703125)
                    {
                        _815 = _810 <= (-0.119999997317790985107421875);
                    }
                    else
                    {
                        _815 = false;
                    }
                    if (_815)
                    {
                        _907 = 0.0;
                        break;
                    }
                    vec2 _818 = _600.xz;
                    vec4 _827;
                    if (_165 < 2)
                    {
                        _827 = cloudWays;
                    }
                    else
                    {
                        _827 = cloudMoreWays;
                    }
                    vec2 _835;
                    if ((_165 - 2 * (_165 / 2)) == 0)
                    {
                        _835 = _827.xy;
                    }
                    else
                    {
                        _835 = _827.zw;
                    }
                    vec3 _849 = vec3(dot(_818, _835) * cloudMaps[_165].w, dot(_818, vec2(-_835.y, _835.x)), _603) * cloudShapes[_165].w;
                    vec3 _857 = fract(cloudShapes[_165].xyz + vec3(dot(_849, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_849, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_849, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375))));
                    float _859 = _857.z * 64.0;
                    float _861 = min(floor(_859), 63.0);
                    vec4 _875 = textureLod(cloudNoise, (((vec2(_861 - 8.0 * trunc(_861 / 8.0), floor(_861 * 0.125)) * 66.0) + vec2(1.0)) + (_857.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec2 _880 = mix(_875.xy, _875.zw, vec2(_859 - _861));
                    float _892;
                    if (_728 > 0.0199999995529651641845703125)
                    {
                        _892 = clamp(((_880.x - 1.0) + _728) / max(_728, 0.3499999940395355224609375), 0.0, 1.0) * _727;
                    }
                    else
                    {
                        _892 = 0.0;
                    }
                    _907 = max(_892, clamp((_810 + ((((_880.y * 0.449999988079071044921875) + (_880.x * 0.550000011920928955078125)) - 0.5) * 0.23999999463558197021484375)) * 4.0, 0.0, 1.0) * clamp(_613 * 9.0, 0.0, 1.0));
                    break;
                } while(false);
                float _914;
                if (_481)
                {
                    _914 = _473 * 0.20000000298023223876953125;
                }
                else
                {
                    _914 = 1.0;
                }
                _465 = _464 + (((((_907 * cloudSpans[_165].z) * cloudSpans[_165].y) * _914) * _160) * 0.100000001490116119384765625);
            }
            _163 = _464;
            int _166 = _165 + 1;
            _162 = _163;
            _165 = _166;
            continue;
        }
        else
        {
            break;
        }
    }
    float _920 = mix(0.0599999986588954925537109375, 1.0, exp(-_162));
    finalColor = vec4(_920, _920, _920, 1.0);
}
