// Made from cloud_shade.frag.hlsl by tools/build_shaders.py; edit that file instead. 5de872221d76b53d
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
    vec2 _143 = shadeArea.xy + (pass_TEXCOORD0 * shadeArea.z);
    float _149 = max(sunDirection.y, 0.0500000007450580596923828125);
    vec2 _151 = sunDirection.xz / vec2(_149);
    float _153 = min(1.0 / _149, 6.0);
    float _155;
    _155 = 0.0;
    float _156;
    int _158 = 0;
    for (;;)
    {
        bool _168;
        if (_158 < 4)
        {
            _168 = _158 < cloudCount;
        }
        else
        {
            _168 = false;
        }
        if (_168)
        {
            if (cloudSpans[_158].z <= 0.0)
            {
                _156 = _155;
                int _159 = _158 + 1;
                _155 = _156;
                _158 = _159;
                continue;
            }
            if (isFlat > 0.0)
            {
                vec2 _186 = _143 + (_151 * (cloudSpans[_158].x + (cloudSpans[_158].y * 0.4000000059604644775390625)));
                float _379;
                do
                {
                    float _191 = _186.x;
                    float _195 = _186.y;
                    vec4 _201 = sin(((cloudWeather[0] * _191) + (cloudWeather[1] * _195)) + cloudWeather[2]);
                    int _219 = _158 * 8;
                    bool _229 = _158 < 2;
                    vec4 _237;
                    if (_229)
                    {
                        _237 = cloudWays;
                    }
                    else
                    {
                        _237 = cloudMoreWays;
                    }
                    bool _239 = (_158 - 2 * (_158 / 2)) == 0;
                    vec2 _245;
                    if (_239)
                    {
                        _245 = _237.xy;
                    }
                    else
                    {
                        _245 = _237.zw;
                    }
                    vec4 _135 = textureLod(cloudMap, cloudMaps[_158].xy + (vec2(dot(_186, _245) * cloudMaps[_158].w, dot(_186, vec2(-_245.y, _245.x))) * cloudMaps[_158].z), 0.0);
                    float _273 = clamp(((clamp((_135[uint(_158)] - 4.0) + ((dot(_201, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _191) + (cloudWeather[4] * _195)) + cloudWeather[5]) + (_201.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_219 + 1].w), 0.0, 1.0) * 1.5) - 0.3499999940395355224609375) + cloudSuns[_219].w, 0.0, 1.0);
                    if (_273 <= 0.0)
                    {
                        _379 = 0.0;
                        break;
                    }
                    vec4 _284;
                    if (_229)
                    {
                        _284 = cloudWays;
                    }
                    else
                    {
                        _284 = cloudMoreWays;
                    }
                    vec2 _290;
                    if (_239)
                    {
                        _290 = _284.xy;
                    }
                    else
                    {
                        _290 = _284.zw;
                    }
                    vec3 _303 = vec3(dot(_186, _290) * cloudMaps[_158].w, dot(_186, vec2(-_290.y, _290.x)), cloudSpans[_158].y * 0.3499999940395355224609375) * cloudShapes[_158].w;
                    vec3 _310 = cloudShapes[_158].xyz + vec3(dot(_303, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_303, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_303, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
                    vec3 _311 = fract(_310);
                    float _313 = _311.z * 64.0;
                    float _315 = min(floor(_313), 63.0);
                    vec4 _329 = textureLod(cloudNoise, (((vec2(_315 - 8.0 * trunc(_315 / 8.0), floor(_315 * 0.125)) * 66.0) + vec2(1.0)) + (_311.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _368;
                    if (cloudSpans[_158].w > 0.0)
                    {
                        vec3 _342 = fract(_310 * 5.0);
                        float _344 = _342.z * 64.0;
                        float _346 = min(floor(_344), 63.0);
                        vec4 _360 = textureLod(cloudNoise, (((vec2(_346 - 8.0 * trunc(_346 / 8.0), floor(_346 * 0.125)) * 66.0) + vec2(1.0)) + (_342.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        _368 = 0.60000002384185791015625 - mix(_360.xy, _360.zw, vec2(_344 - _346)).y;
                    }
                    else
                    {
                        _368 = 0.0;
                    }
                    _379 = clamp((((mix(_329.xy, _329.zw, vec2(_313 - _315)).x - 1.0) + _273) * 1.5) - (((_368 * cloudSpans[_158].w) * 0.3499999940395355224609375) * (1.0 - (_273 * 0.60000002384185791015625))), 0.0, 1.0);
                    break;
                } while(false);
                _156 = _155 + ((min((cloudSpans[_158].z * cloudSpans[_158].y) * 0.60000002384185791015625, 20.0) * _379) * _379);
                int _159 = _158 + 1;
                _155 = _156;
                _158 = _159;
                continue;
            }
            vec2 _392 = _143 + (_151 * cloudSpans[_158].x);
            float _395 = _392.x;
            float _399 = _392.y;
            vec4 _405 = sin(((cloudWeather[0] * _395) + (cloudWeather[1] * _399)) + cloudWeather[2]);
            float _422 = dot(_405, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _395) + (cloudWeather[4] * _399)) + cloudWeather[5]) + (_405.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125));
            float _424;
            _424 = _155;
            float _425;
            for (int _427 = 0; _427 < 10; _424 = _425, _427++)
            {
                float _433 = float(_427) + 0.5;
                bool _435 = _158 == 0;
                bool _441;
                if (_435)
                {
                    _441 = cloudTowers.x < 1.0;
                }
                else
                {
                    _441 = false;
                }
                float _448;
                if (_441)
                {
                    _448 = 0.010000000707805156707763671875 * (_433 * _433);
                }
                else
                {
                    _448 = _433 * 0.100000001490116119384765625;
                }
                float _450 = cloudSpans[_158].x + (cloudSpans[_158].y * _448);
                vec2 _452 = _143 + (_151 * _450);
                bool _458;
                if (_435)
                {
                    _458 = cloudTowers.z > 0.0;
                }
                else
                {
                    _458 = false;
                }
                vec2 _551;
                vec2 _552;
                float _553;
                float _554;
                float _555;
                vec2 _556;
                float _557;
                if (_458)
                {
                    vec2 _468 = floor(cloudTowersAt.xy + (_452 * cloudTowers.y));
                    vec4 _479 = fract((roundEven(fract(_468 * vec2(0.015625)) * 64.0) + vec2(cloudTowers.w)).xyxy * vec4(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125, 0.109899997711181640625));
                    vec4 _484 = _479 + vec4(dot(_479, _479.wzxy + vec4(33.3300018310546875)));
                    vec4 _490 = fract((_484.xxyz + _484.yzzw) * _484.zywx);
                    vec4 _492 = fract(_490 * vec4(61.700000762939453125, 83.3000030517578125, 47.90000152587890625, 71.09999847412109375));
                    float _494 = mix(0.5, 0.7200000286102294921875, _490.x);
                    vec2 _499 = vec2(0.5) + ((_490.yz - vec2(0.5)) * (1.0 - _494));
                    float _506 = _492.z * 6.283185482025146484375;
                    vec2 _513 = ((_468 + _499) - cloudTowersAt.xy) / vec2(cloudTowers.y);
                    _551 = _468;
                    _552 = _499;
                    _553 = _494;
                    _554 = mix(0.60000002384185791015625, 1.0, _492.x);
                    _555 = floor(_492.y * 3.999000072479248046875);
                    _556 = vec2(cos(_506), sin(_506));
                    _557 = min((((cloudTowers.z * 1.2999999523162841796875) - _490.w) + ((clamp(textureLod(cloudMap, cloudMaps[0].xy + (vec2(dot(_513, cloudWays.xy) * cloudMaps[0].w, dot(_513, vec2(-cloudWays.y, cloudWays.x))) * cloudMaps[0].z), 0.0).x - 4.0, 0.0, 1.0) - 0.5) * 0.300000011920928955078125)) * 3.0, 1.0);
                }
                else
                {
                    _551 = vec2(0.0);
                    _552 = vec2(0.0);
                    _553 = 1.0;
                    _554 = 1.0;
                    _555 = 0.0;
                    _556 = vec2(0.0);
                    _557 = -1.0;
                }
                vec3 _560 = vec3(_452.x, 0.0, _452.y);
                float _824;
                do
                {
                    float _563 = _450 - cloudSpans[_158].x;
                    float _571;
                    if (_435)
                    {
                        _571 = cloudTowers.x;
                    }
                    else
                    {
                        _571 = 1.0;
                    }
                    float _573 = _563 / (cloudSpans[_158].y * _571);
                    bool _579;
                    if (_573 > 0.0)
                    {
                        _579 = _450 >= (cloudSpans[_158].x + cloudSpans[_158].y);
                    }
                    else
                    {
                        _579 = true;
                    }
                    if (_579)
                    {
                        _824 = 0.0;
                        break;
                    }
                    float _650;
                    if (_573 < 1.0)
                    {
                        vec2 _585 = _560.xz;
                        int _586 = _158 * 8;
                        vec4 _604;
                        if (_158 < 2)
                        {
                            _604 = cloudWays;
                        }
                        else
                        {
                            _604 = cloudMoreWays;
                        }
                        vec2 _612;
                        if ((_158 - 2 * (_158 / 2)) == 0)
                        {
                            _612 = _604.xy;
                        }
                        else
                        {
                            _612 = _604.zw;
                        }
                        vec4 _134 = textureLod(cloudMap, cloudMaps[_158].xy + (vec2(dot(_585, _612) * cloudMaps[_158].w, dot(_585, vec2(-_612.y, _612.x))) * cloudMaps[_158].z), 0.0);
                        float _634 = clamp((_134[uint(_158)] - 4.0) + (_422 * cloudSuns[_586 + 1].w), 0.0, 1.0);
                        float _635 = mix(0.25, 1.0, _634);
                        _650 = (clamp(((_634 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_586].w, 0.0, 1.0) * clamp(_573 * 9.0, 0.0, 1.0)) * clamp((_635 - _573) / (_635 * 0.550000011920928955078125), 0.0, 1.0);
                    }
                    else
                    {
                        _650 = 0.0;
                    }
                    float _732;
                    if (_557 > 0.0)
                    {
                        float _731;
                        do
                        {
                            vec2 _668 = (((cloudTowersAt.xy + (_560.xz * cloudTowers.y)) - _551) - _552) / vec2(_553);
                            float _669 = _668.x;
                            float _672 = _668.y;
                            vec3 _682 = vec3((_669 * _556.x) - (_672 * _556.y), (_669 * _556.y) + (_672 * _556.x), ((_563 / cloudSpans[_158].y) / _554) - 0.5) + vec3(0.5);
                            bool _690;
                            if (!any(lessThan(_682, vec3(0.0))))
                            {
                                _690 = any(greaterThanEqual(_682, vec3(1.0)));
                            }
                            else
                            {
                                _690 = true;
                            }
                            if (_690)
                            {
                                _731 = -1.0;
                                break;
                            }
                            float _696 = max((_682.z * 64.0) - 0.5, 0.0);
                            float _701 = floor(_696) + (floor(_555 * 0.5) * 64.0);
                            vec4 _715 = textureLod(towerShapes, (((vec2(_701 - 16.0 * trunc(_701 / 16.0), floor(_701 * 0.0625)) * 66.0) + vec2(1.0)) + (_682.xy * 64.0)) * vec2(0.000946969725191593170166015625, 0.00189393945038318634033203125), 0.0);
                            vec2 _723;
                            if ((_555 - 2.0 * trunc(_555 / 2.0)) < 0.5)
                            {
                                _723 = _715.xy;
                            }
                            else
                            {
                                _723 = _715.zw;
                            }
                            _731 = (mix(_723.x, _723.y, fract(_696)) - 1.0) + (_557 * 0.5);
                            break;
                        } while(false);
                        _732 = _731;
                    }
                    else
                    {
                        _732 = -1.0;
                    }
                    bool _737;
                    if (_650 <= 0.0199999995529651641845703125)
                    {
                        _737 = _732 <= (-0.1500000059604644775390625);
                    }
                    else
                    {
                        _737 = false;
                    }
                    if (_737)
                    {
                        _824 = 0.0;
                        break;
                    }
                    vec2 _740 = _560.xz;
                    vec4 _749;
                    if (_158 < 2)
                    {
                        _749 = cloudWays;
                    }
                    else
                    {
                        _749 = cloudMoreWays;
                    }
                    vec2 _757;
                    if ((_158 - 2 * (_158 / 2)) == 0)
                    {
                        _757 = _749.xy;
                    }
                    else
                    {
                        _757 = _749.zw;
                    }
                    vec3 _771 = vec3(dot(_740, _757) * cloudMaps[_158].w, dot(_740, vec2(-_757.y, _757.x)), _563) * cloudShapes[_158].w;
                    vec3 _779 = fract(cloudShapes[_158].xyz + vec3(dot(_771, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_771, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_771, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375))));
                    float _781 = _779.z * 64.0;
                    float _783 = min(floor(_781), 63.0);
                    vec4 _797 = textureLod(cloudNoise, (((vec2(_783 - 8.0 * trunc(_783 / 8.0), floor(_783 * 0.125)) * 66.0) + vec2(1.0)) + (_779.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec2 _802 = mix(_797.xy, _797.zw, vec2(_781 - _783));
                    float _813;
                    if (_650 > 0.0199999995529651641845703125)
                    {
                        _813 = clamp(((_802.x - 1.0) + _650) / max(_650, 0.0500000007450580596923828125), 0.0, 1.0);
                    }
                    else
                    {
                        _813 = 0.0;
                    }
                    _824 = max(_813, clamp((_732 + ((_802.x - 0.5) * 0.300000011920928955078125)) * 4.0, 0.0, 1.0) * clamp(_573 * 9.0, 0.0, 1.0));
                    break;
                } while(false);
                float _831;
                if (_441)
                {
                    _831 = _433 * 0.20000000298023223876953125;
                }
                else
                {
                    _831 = 1.0;
                }
                _425 = _424 + (((((_824 * cloudSpans[_158].z) * cloudSpans[_158].y) * _831) * _153) * 0.100000001490116119384765625);
            }
            _156 = _424;
            int _159 = _158 + 1;
            _155 = _156;
            _158 = _159;
            continue;
        }
        else
        {
            break;
        }
    }
    float _837 = mix(0.0599999986588954925537109375, 1.0, exp(-_155));
    finalColor = vec4(_837, _837, _837, 1.0);
}
