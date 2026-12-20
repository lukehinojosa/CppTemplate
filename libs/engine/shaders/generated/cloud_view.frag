// Made from cloud_view.frag.hlsl by tools/build_shaders.py; edit that file instead. f10046ef6ff45211
float _196;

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
uniform float followPad;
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
uniform vec3 rayCorner;
uniform float depthScale;
uniform vec3 rayAcross;
uniform float depthEnd;
uniform vec3 rayAlong;
uniform float eyePad;
uniform vec3 eye;
uniform float eyePad2;
uniform vec4 gridPlace;

uniform sampler2D cloudMap;
uniform sampler2D cloudNoise;
uniform sampler2D towerShapes;
uniform sampler2D gridMap;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _252 = normalize((rayCorner + (rayAcross * pass_TEXCOORD0.x)) + (rayAlong * pass_TEXCOORD0.y));
    float _262 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy + vec2(5.588237762451171875 * cloudSeed), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _265 = dot(_252, sunDirection);
    float _266 = min(_265, 0.99940001964569091796875);
    vec3 _298 = vec3((0.00043010161607526242733001708984375 / pow(max(1.9892292022705078125 - (1.98919999599456787109375 * _266), 9.9999997473787516355514526367188e-05), 1.5)) + ((0.02566655538976192474365234375 / pow(max(1.3525984287261962890625 - (1.18760001659393310546875 * _266), 9.9999997473787516355514526367188e-05), 1.5)) * (0.0608999989926815032958984375 + ((1.6521999835968017578125 * _266) * _266))), (0.102192811667919158935546875 / pow(max(1.31337606906890869140625 - (1.1196000576019287109375 * _266), 9.9999997473787516355514526367188e-05), 1.5)) + (0.01720956526696681976318359375 / pow(max(1.05973136425018310546875 - ((-0.488799989223480224609375) * _266), 9.9999997473787516355514526367188e-05), 1.5)), 0.0291106365621089935302734375 / pow(max(1.01157772541046142578125 - (0.215200006961822509765625 * _266), 9.9999997473787516355514526367188e-05), 1.5));
    vec4 _307;
    _307 = vec4(0.0);
    float _301;
    float _304;
    float _306;
    vec4 _308;
    float _300;
    float _303;
    float _305 = 1.0;
    int _309 = 0;
    for (; _309 < 4; _300 = _301, _303 = _304, _305 = _306, _307 = _308, _309++)
    {
        float _314 = _252.y;
        int _336 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
        bool _337 = _314 < 0.0;
        bool _341;
        if (_337)
        {
            _341 = _309 < _336;
        }
        else
        {
            _341 = false;
        }
        int _347;
        if (_341)
        {
            _347 = (_336 - 1) - _309;
        }
        else
        {
            _347 = _309;
        }
        bool _356;
        if (_347 < cloudCount)
        {
            _356 = cloudSpans[_347].z <= 0.0;
        }
        else
        {
            _356 = true;
        }
        bool _361;
        if (!_356)
        {
            _361 = _305 < 0.00999999977648258209228515625;
        }
        else
        {
            _361 = true;
        }
        bool _443;
        if (!_361)
        {
            float _369 = cloudSpans[_347].x + cloudSpans[_347].y;
            float _439;
            float _440;
            bool _441;
            do
            {
                float _375 = (cloudRadius + cloudHeight) * _314;
                float _378 = 2.0 * cloudRadius;
                float _380 = (cloudHeight - _369) * ((cloudHeight + _369) + _378);
                float _384 = (cloudHeight - cloudSpans[_347].x) * ((cloudHeight + cloudSpans[_347].x) + _378);
                float _385 = _375 * _375;
                float _389 = _385 - _380;
                float _390 = _385 - _384;
                if (_389 <= 0.0)
                {
                    _439 = 0.0;
                    _440 = 0.0;
                    _441 = false;
                    break;
                }
                if (cloudHeight < cloudSpans[_347].x)
                {
                    bool _400;
                    if (_337)
                    {
                        _400 = (_385 - (cloudHeight * (cloudHeight + _378))) > 0.0;
                    }
                    else
                    {
                        _400 = false;
                    }
                    if (_400)
                    {
                        _439 = 0.0;
                        _440 = 0.0;
                        _441 = false;
                        break;
                    }
                    _439 = (-_380) / (sqrt(_389) + _375);
                    _440 = (-_384) / (sqrt(_390) + _375);
                    _441 = true;
                    break;
                }
                bool _411 = cloudHeight > _369;
                bool _415;
                if (_411)
                {
                    _415 = _314 >= 0.0;
                }
                else
                {
                    _415 = false;
                }
                if (_415)
                {
                    _439 = 0.0;
                    _440 = 0.0;
                    _441 = false;
                    break;
                }
                float _424;
                if (_411)
                {
                    _424 = _380 / (sqrt(_389) - _375);
                }
                else
                {
                    _424 = 0.0;
                }
                bool _428;
                if (_337)
                {
                    _428 = _390 > 0.0;
                }
                else
                {
                    _428 = false;
                }
                float _437;
                if (_428)
                {
                    _437 = _384 / (sqrt(_390) - _375);
                }
                else
                {
                    _437 = sqrt(_389) - _375;
                }
                _439 = _437;
                _440 = _424;
                _441 = _437 > _424;
                break;
            } while(false);
            _301 = _439;
            _304 = _440;
            _443 = !_441;
        }
        else
        {
            _301 = _300;
            _304 = _303;
            _443 = true;
        }
        if (_443)
        {
            _306 = _305;
            _308 = _307;
            continue;
        }
        float _450 = min(cloudSpans[_347].y * 0.0333333350718021392822265625, 0.0599999986588954925537109375);
        float _462 = max(0.00999999977648258209228515625, min((1.0 + log(max((_301 * 0.0199999995529651641845703125) / _450, 1.0))) * 0.00434027798473834991455078125, log(_301 / max(_304, 0.001000000047497451305389404296875)) * 0.00434027798473834991455078125));
        float _464 = (_301 - _304) * 0.100000001490116119384765625;
        float _473 = _304 + ((min(min(max(_450, _304 * _462), max(_304 * 0.300000011920928955078125, 0.011999999172985553741455078125)), _464) * 1.60000002384185791015625) * _262);
        float _476 = cloudRadius + cloudHeight;
        float _483 = clamp(((_476 * sunDirection.y) + (_304 * _265)) / _476, -1.0, 1.0);
        float _492 = (((float(int(sign(_483))) * pow(abs(_483), 0.3333333432674407958984375)) * 0.5) + 0.5) * 7.0;
        int _494 = min(int(_492), 6);
        int _495 = _347 * 8;
        int _496 = _495 + _494;
        vec3 _507 = mix(cloudSuns[_496].xyz, cloudSuns[_496 + 1].xyz, vec3(_492 - float(_494)));
        vec2 _509;
        vec3 _512;
        float _526;
        _509 = vec2(0.0);
        _512 = vec3(0.0);
        _526 = 1.0;
        vec2 _510;
        vec3 _513;
        float _515;
        float _517;
        float _519;
        float _521;
        float _523;
        float _525;
        float _527;
        float _529;
        float _514 = _304;
        float _516 = 0.0;
        float _518 = -1.0;
        float _520 = 0.0;
        float _522 = 0.0;
        float _524 = -1.0;
        float _528 = _473;
        int _530 = 0;
        for (; _530 < 180; _509 = _510, _512 = _513, _514 = _515, _516 = _517, _518 = _519, _520 = _521, _522 = _523, _524 = _525, _526 = _527, _528 = _529, _530++)
        {
            bool _539;
            if (_528 < _301)
            {
                _539 = _526 < 0.00999999977648258209228515625;
            }
            else
            {
                _539 = true;
            }
            if (_539)
            {
                break;
            }
            float _547 = min(min(max(_450, _528 * _462), max(_528 * 0.300000011920928955078125, 0.011999999172985553741455078125)), _464);
            vec2 _548 = _252.xz;
            vec2 _549 = _548 * _528;
            float _995;
            do
            {
                if (_528 <= 70.0)
                {
                    _995 = 0.0;
                    break;
                }
                float _558 = _528 * 0.00179999996908009052276611328125;
                float _562 = clamp(_528 / max(abs(cloudHeight - cloudSpans[_347].x), 0.00999999977648258209228515625), 1.0, 10.0);
                vec2 _566 = _549 / vec2(max(length(_549), 0.001000000047497451305389404296875));
                float _574 = smoothstep(2.0, 5.0, (_558 * sqrt(_562)) / (0.0078125 / cloudMaps[_347].z));
                float _577 = _549.x;
                float _581 = _549.y;
                vec4 _587 = sin(((cloudWeather[0] * _577) + (cloudWeather[1] * _581)) + cloudWeather[2]);
                float _608 = (dot(_587, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _577) + (cloudWeather[4] * _581)) + cloudWeather[5]) + (_587.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_495 + 1].w;
                float _775;
                if (_574 < 1.0)
                {
                    vec2 _613 = _566 * (_558 * _562);
                    vec2 _618 = vec2(-_566.y, _566.x) * _558;
                    vec2 _619 = _613 * 0.375;
                    vec2 _621 = _618 * 0.125;
                    vec2 _622 = (_549 + _619) + _621;
                    bool _627 = _347 < 2;
                    vec4 _635;
                    if (_627)
                    {
                        _635 = cloudWays;
                    }
                    else
                    {
                        _635 = cloudMoreWays;
                    }
                    bool _637 = (_347 - 2 * (_347 / 2)) == 0;
                    vec2 _643;
                    if (_637)
                    {
                        _643 = _635.xy;
                    }
                    else
                    {
                        _643 = _635.zw;
                    }
                    vec4 _237 = textureLod(cloudMap, cloudMaps[_347].xy + (vec2(dot(_622, _643) * cloudMaps[_347].w, dot(_622, vec2(-_643.y, _643.x))) * cloudMaps[_347].z), 0.0);
                    uint _658 = uint(_347);
                    vec2 _665 = (_549 - _619) - _621;
                    vec4 _675;
                    if (_627)
                    {
                        _675 = cloudWays;
                    }
                    else
                    {
                        _675 = cloudMoreWays;
                    }
                    vec2 _681;
                    if (_637)
                    {
                        _681 = _675.xy;
                    }
                    else
                    {
                        _681 = _675.zw;
                    }
                    vec4 _236 = textureLod(cloudMap, cloudMaps[_347].xy + (vec2(dot(_665, _681) * cloudMaps[_347].w, dot(_665, vec2(-_681.y, _681.x))) * cloudMaps[_347].z), 0.0);
                    vec2 _700 = _613 * 0.125;
                    vec2 _702 = _618 * 0.375;
                    vec2 _703 = (_549 + _700) - _702;
                    vec4 _713;
                    if (_627)
                    {
                        _713 = cloudWays;
                    }
                    else
                    {
                        _713 = cloudMoreWays;
                    }
                    vec2 _719;
                    if (_637)
                    {
                        _719 = _713.xy;
                    }
                    else
                    {
                        _719 = _713.zw;
                    }
                    vec4 _235 = textureLod(cloudMap, cloudMaps[_347].xy + (vec2(dot(_703, _719) * cloudMaps[_347].w, dot(_703, vec2(-_719.y, _719.x))) * cloudMaps[_347].z), 0.0);
                    vec2 _739 = (_549 - _700) + _702;
                    vec4 _749;
                    if (_627)
                    {
                        _749 = cloudWays;
                    }
                    else
                    {
                        _749 = cloudMoreWays;
                    }
                    vec2 _755;
                    if (_637)
                    {
                        _755 = _749.xy;
                    }
                    else
                    {
                        _755 = _749.zw;
                    }
                    vec4 _234 = textureLod(cloudMap, cloudMaps[_347].xy + (vec2(dot(_739, _755) * cloudMaps[_347].w, dot(_739, vec2(-_755.y, _755.x))) * cloudMaps[_347].z), 0.0);
                    _775 = (((clamp((_237[_658] - 4.0) + _608, 0.0, 1.0) + clamp((_236[_658] - 4.0) + _608, 0.0, 1.0)) + clamp((_235[_658] - 4.0) + _608, 0.0, 1.0)) + clamp((_234[_658] - 4.0) + _608, 0.0, 1.0)) * 0.25;
                }
                else
                {
                    _775 = 0.0;
                }
                float _920;
                if (_574 > 0.0)
                {
                    vec4 _794;
                    if (_347 < 2)
                    {
                        _794 = cloudWays;
                    }
                    else
                    {
                        _794 = cloudMoreWays;
                    }
                    vec2 _802;
                    if ((_347 - 2 * (_347 / 2)) == 0)
                    {
                        _802 = _794.xy;
                    }
                    else
                    {
                        _802 = _794.zw;
                    }
                    vec3 _818 = vec3(vec2(cloudSuns[_495 + 5].w, cloudSuns[_495 + 6].w) + (vec2(dot(_549, _802) * cloudMaps[_347].w, dot(_549, vec2(-_802.y, _802.x))) * (cloudMaps[_347].z * 0.125)), 0.0);
                    vec3 _821 = fract((_818 * 12.0) + vec3(0.4000000059604644775390625));
                    float _823 = _821.z * 64.0;
                    float _825 = min(floor(_823), 63.0);
                    vec4 _839 = textureLod(cloudNoise, (((vec2(_825 - 8.0 * trunc(_825 / 8.0), floor(_825 * 0.125)) * 66.0) + vec2(1.0)) + (_821.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _848 = fract((_818 * 3.0) + vec3(0.2700000107288360595703125));
                    float _850 = _848.z * 64.0;
                    float _852 = min(floor(_850), 63.0);
                    vec4 _866 = textureLod(cloudNoise, (((vec2(_852 - 8.0 * trunc(_852 / 8.0), floor(_852 * 0.125)) * 66.0) + vec2(1.0)) + (_848.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _876 = fract(_818 + vec3(0.61000001430511474609375));
                    float _878 = _876.z * 64.0;
                    float _880 = min(floor(_878), 63.0);
                    vec4 _894 = textureLod(cloudNoise, (((vec2(_880 - 8.0 * trunc(_880 / 8.0), floor(_880 * 0.125)) * 66.0) + vec2(1.0)) + (_876.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _908 = max(cloudSuns[_495 + 4].w, 0.00999999977648258209228515625);
                    _920 = mix(_775, smoothstep(-_908, _908, ((cloudSuns[_495 + 3].w + _608) - 0.5) + ((((((mix(_839.xy, _839.zw, vec2(_823 - _825)).x + (mix(_866.xy, _866.zw, vec2(_850 - _852)).x * 0.800000011920928955078125)) + (mix(_894.xy, _894.zw, vec2(_878 - _880)).x * 0.60000002384185791015625)) * 0.4166666567325592041015625) - 0.5) * _908) * 3.0)), _574);
                }
                else
                {
                    _920 = _775;
                }
                vec4 _936;
                if (_347 < 2)
                {
                    _936 = cloudWays;
                }
                else
                {
                    _936 = cloudMoreWays;
                }
                vec2 _944;
                if ((_347 - 2 * (_347 / 2)) == 0)
                {
                    _944 = _936.xy;
                }
                else
                {
                    _944 = _936.zw;
                }
                vec3 _963 = fract((vec3(vec2(cloudSuns[_495 + 5].w, cloudSuns[_495 + 6].w) + (vec2(dot(_549, _944) * cloudMaps[_347].w, dot(_549, vec2(-_944.y, _944.x))) * (cloudMaps[_347].z * 0.125)), 0.0) * 39.0) + vec3(0.310000002384185791015625));
                float _965 = _963.z * 64.0;
                float _967 = min(floor(_965), 63.0);
                vec4 _981 = textureLod(cloudNoise, (((vec2(_967 - 8.0 * trunc(_967 / 8.0), floor(_967 * 0.125)) * 66.0) + vec2(1.0)) + (_963.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _995 = clamp(_920 + ((((mix(_981.xy, _981.zw, vec2(_965 - _967)).x - 0.5) * 2.400000095367431640625) * _920) * (1.0 - _920)), 0.0, 1.0);
                break;
            } while(false);
            if (_528 > _524)
            {
                bool _1000 = _528 > (_524 + _547);
                float _1034;
                if (_1000)
                {
                    float _1006 = _549.x;
                    float _1010 = _549.y;
                    vec4 _1016 = sin(((cloudWeather[0] * _1006) + (cloudWeather[1] * _1010)) + cloudWeather[2]);
                    _1034 = dot(_1016, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _1006) + (cloudWeather[4] * _1010)) + cloudWeather[5]) + (_1016.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125));
                }
                else
                {
                    _1034 = _522;
                }
                float _1038 = _528 + max(4.0, _547 * 2.0);
                vec2 _1039 = _548 * _1038;
                float _1042 = _1039.x;
                float _1046 = _1039.y;
                vec4 _1052 = sin(((cloudWeather[0] * _1042) + (cloudWeather[1] * _1046)) + cloudWeather[2]);
                _525 = _1038;
                _519 = _1000 ? _528 : _524;
                _523 = dot(_1052, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _1042) + (cloudWeather[4] * _1046)) + cloudWeather[5]) + (_1052.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125));
                _521 = _1034;
            }
            else
            {
                _525 = _524;
                _519 = _518;
                _523 = _522;
                _521 = _520;
            }
            float _1073 = mix(_521, _523, (_528 - _519) / (_525 - _519));
            bool _1074 = _347 == 0;
            bool _1080;
            if (_1074)
            {
                _1080 = cloudTowers.z > 0.0;
            }
            else
            {
                _1080 = false;
            }
            vec2 _1173;
            vec2 _1174;
            float _1175;
            float _1176;
            float _1177;
            vec2 _1178;
            float _1179;
            if (_1080)
            {
                vec2 _1090 = floor(cloudTowersAt.xy + (_549 * cloudTowers.y));
                vec4 _1101 = fract((roundEven(fract(_1090 * vec2(0.015625)) * 64.0) + vec2(cloudTowers.w)).xyxy * vec4(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125, 0.109899997711181640625));
                vec4 _1106 = _1101 + vec4(dot(_1101, _1101.wzxy + vec4(33.3300018310546875)));
                vec4 _1112 = fract((_1106.xxyz + _1106.yzzw) * _1106.zywx);
                vec4 _1114 = fract(_1112 * vec4(61.700000762939453125, 83.3000030517578125, 47.90000152587890625, 71.09999847412109375));
                float _1116 = mix(0.5, 0.7200000286102294921875, _1112.x);
                vec2 _1121 = vec2(0.5) + ((_1112.yz - vec2(0.5)) * (1.0 - _1116));
                float _1128 = _1114.z * 6.283185482025146484375;
                vec2 _1135 = ((_1090 + _1121) - cloudTowersAt.xy) / vec2(cloudTowers.y);
                _1173 = _1090;
                _1174 = _1121;
                _1175 = _1116;
                _1176 = mix(0.60000002384185791015625, 1.0, _1114.x);
                _1177 = floor(_1114.y * 3.999000072479248046875);
                _1178 = vec2(cos(_1128), sin(_1128));
                _1179 = min((((cloudTowers.z * 1.2999999523162841796875) - _1112.w) + ((clamp(textureLod(cloudMap, cloudMaps[0].xy + (vec2(dot(_1135, cloudWays.xy) * cloudMaps[0].w, dot(_1135, vec2(-cloudWays.y, cloudWays.x))) * cloudMaps[0].z), 0.0).x - 4.0, 0.0, 1.0) - 0.5) * 0.300000011920928955078125)) * 3.0, 1.0);
            }
            else
            {
                _1173 = vec2(0.0);
                _1174 = vec2(0.0);
                _1175 = 1.0;
                _1176 = 1.0;
                _1177 = 0.0;
                _1178 = vec2(0.0);
                _1179 = -1.0;
            }
            vec4 _1194;
            float _1195;
            vec3 _1180 = _252 * _528;
            float _1182 = (2.0 * _476) * _314;
            float _1184 = _528 * (_1182 + _528);
            float _1185 = _476 * _476;
            float _1191 = cloudHeight + (_1184 / (sqrt(max(_1185 + _1184, 0.0)) + _476));
            float _1577;
            do
            {
                _1194 = cloudSpans[_347];
                _1195 = _1194.x;
                float _1196 = _1191 - _1195;
                float _1202;
                if (_1074)
                {
                    _1202 = cloudTowers.x;
                }
                else
                {
                    _1202 = 1.0;
                }
                float _1204 = _1196 / (cloudSpans[_347].y * _1202);
                bool _1211;
                if (_1204 > 0.0)
                {
                    _1211 = _1191 >= (_1195 + _1194.y);
                }
                else
                {
                    _1211 = true;
                }
                if (_1211)
                {
                    _1577 = 0.0;
                    break;
                }
                float _1214 = smoothstep(70.0, 260.0, _528);
                bool _1219;
                if (_1214 > 0.0)
                {
                    _1219 = _1204 < 1.0;
                }
                else
                {
                    _1219 = false;
                }
                float _1247;
                if (_1219)
                {
                    float _1223 = mix(0.4000000059604644775390625, 1.0, _995);
                    float _1232 = ((_995 * 0.949999988079071044921875) * clamp(_1204 * 9.0, 0.0, 1.0)) * clamp((_1223 - _1204) / (_1223 * 0.550000011920928955078125), 0.0, 1.0);
                    float _1233 = _1232 * 0.5;
                    _1247 = mix(min((-log(1.0 - (0.9900000095367431640625 * _1232))) / max((cloudSpans[_347].y * cloudSpans[_347].z) * 0.5, 0.001000000047497451305389404296875), _1233), _1233, pow(_1232, 8.0));
                }
                else
                {
                    _1247 = 0.0;
                }
                if (_1214 >= 1.0)
                {
                    _1577 = _1247;
                    break;
                }
                float _1318;
                if (_1204 < 1.0)
                {
                    vec2 _1254 = _1180.xz;
                    vec4 _1272;
                    if (_347 < 2)
                    {
                        _1272 = cloudWays;
                    }
                    else
                    {
                        _1272 = cloudMoreWays;
                    }
                    vec2 _1280;
                    if ((_347 - 2 * (_347 / 2)) == 0)
                    {
                        _1280 = _1272.xy;
                    }
                    else
                    {
                        _1280 = _1272.zw;
                    }
                    vec4 _233 = textureLod(cloudMap, cloudMaps[_347].xy + (vec2(dot(_1254, _1280) * cloudMaps[_347].w, dot(_1254, vec2(-_1280.y, _1280.x))) * cloudMaps[_347].z), 0.0);
                    float _1302 = clamp((_233[uint(_347)] - 4.0) + (_1073 * cloudSuns[_495 + 1].w), 0.0, 1.0);
                    float _1303 = mix(0.25, 1.0, _1302);
                    _1318 = (clamp(((_1302 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_495].w, 0.0, 1.0) * clamp(_1204 * 9.0, 0.0, 1.0)) * clamp((_1303 - _1204) / (_1303 * 0.550000011920928955078125), 0.0, 1.0);
                }
                else
                {
                    _1318 = 0.0;
                }
                float _1401;
                if (_1179 > 0.0)
                {
                    float _1400;
                    do
                    {
                        vec2 _1337 = (((cloudTowersAt.xy + (_1180.xz * cloudTowers.y)) - _1173) - _1174) / vec2(_1175);
                        float _1338 = _1337.x;
                        float _1341 = _1337.y;
                        vec3 _1351 = vec3((_1338 * _1178.x) - (_1341 * _1178.y), (_1338 * _1178.y) + (_1341 * _1178.x), ((_1196 / _1194.y) / _1176) - 0.5) + vec3(0.5);
                        bool _1359;
                        if (!any(lessThan(_1351, vec3(0.0))))
                        {
                            _1359 = any(greaterThanEqual(_1351, vec3(1.0)));
                        }
                        else
                        {
                            _1359 = true;
                        }
                        if (_1359)
                        {
                            _1400 = -1.0;
                            break;
                        }
                        float _1365 = max((_1351.z * 64.0) - 0.5, 0.0);
                        float _1370 = floor(_1365) + (floor(_1177 * 0.5) * 64.0);
                        vec4 _1384 = textureLod(towerShapes, (((vec2(_1370 - 16.0 * trunc(_1370 / 16.0), floor(_1370 * 0.0625)) * 66.0) + vec2(1.0)) + (_1351.xy * 64.0)) * vec2(0.000946969725191593170166015625, 0.00189393945038318634033203125), 0.0);
                        vec2 _1392;
                        if ((_1177 - 2.0 * trunc(_1177 / 2.0)) < 0.5)
                        {
                            _1392 = _1384.xy;
                        }
                        else
                        {
                            _1392 = _1384.zw;
                        }
                        _1400 = (mix(_1392.x, _1392.y, fract(_1365)) - 1.0) + (_1179 * 0.5);
                        break;
                    } while(false);
                    _1401 = _1400;
                }
                else
                {
                    _1401 = -1.0;
                }
                bool _1406;
                if (_1318 <= 0.0199999995529651641845703125)
                {
                    _1406 = _1401 <= (-0.1500000059604644775390625);
                }
                else
                {
                    _1406 = false;
                }
                if (_1406)
                {
                    _1577 = _1247 * _1214;
                    break;
                }
                vec2 _1410 = _1180.xz;
                vec4 _1419;
                if (_347 < 2)
                {
                    _1419 = cloudWays;
                }
                else
                {
                    _1419 = cloudMoreWays;
                }
                vec2 _1427;
                if ((_347 - 2 * (_347 / 2)) == 0)
                {
                    _1427 = _1419.xy;
                }
                else
                {
                    _1427 = _1419.zw;
                }
                vec3 _1441 = vec3(dot(_1410, _1427) * cloudMaps[_347].w, dot(_1410, vec2(-_1427.y, _1427.x)), _1196) * cloudShapes[_347].w;
                vec3 _1448 = cloudShapes[_347].xyz + vec3(dot(_1441, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_1441, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_1441, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
                vec3 _1449 = fract(_1448);
                float _1451 = _1449.z * 64.0;
                float _1453 = min(floor(_1451), 63.0);
                vec4 _1467 = textureLod(cloudNoise, (((vec2(_1453 - 8.0 * trunc(_1453 / 8.0), floor(_1453 * 0.125)) * 66.0) + vec2(1.0)) + (_1449.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec2 _1472 = mix(_1467.xy, _1467.zw, vec2(_1451 - _1453));
                float _1483;
                if (_1318 > 0.0199999995529651641845703125)
                {
                    _1483 = clamp(((_1472.x - 1.0) + _1318) / max(_1318, 0.0500000007450580596923828125), 0.0, 1.0);
                }
                else
                {
                    _1483 = 0.0;
                }
                float _1494 = mix(max(_1483, clamp((_1401 + ((_1472.x - 0.5) * 0.300000011920928955078125)) * 4.0, 0.0, 1.0) * clamp(_1204 * 9.0, 0.0, 1.0)), _1247, _1214);
                float _1576;
                if (_1494 > 0.0)
                {
                    vec3 _1503 = _1448 * 5.0;
                    vec3 _1504 = fract(_1503);
                    float _1506 = _1504.z * 64.0;
                    float _1508 = min(floor(_1506), 63.0);
                    vec4 _1522 = textureLod(cloudNoise, (((vec2(_1508 - 8.0 * trunc(_1508 / 8.0), floor(_1508 * 0.125)) * 66.0) + vec2(1.0)) + (_1504.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _1531 = fract((_1503 * 3.0) + vec3(0.37000000476837158203125));
                    float _1533 = _1531.z * 64.0;
                    float _1535 = min(floor(_1533), 63.0);
                    vec4 _1549 = textureLod(cloudNoise, (((vec2(_1535 - 8.0 * trunc(_1535 / 8.0), floor(_1535 * 0.125)) * 66.0) + vec2(1.0)) + (_1531.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec2 _1556 = (mix(_1522.xy, _1522.zw, vec2(_1506 - _1508)) * 0.60000002384185791015625) + (mix(_1549.xy, _1549.zw, vec2(_1533 - _1535)) * 0.4000000059604644775390625);
                    float _1571 = (mix(abs((_1556.x * 2.0) - 1.0), 1.0 - ((_1472.y * 0.1500000059604644775390625) + (_1556.y * 0.85000002384185791015625)), clamp(_1204 * 4.0, 0.0, 1.0)) * (_1194.w * clamp(2.0 - (_528 * 0.066666670143604278564453125), 0.0, 1.0))) * 0.699999988079071044921875;
                    _1576 = clamp((_1494 - _1571) / (1.0 - _1571), 0.0, 1.0);
                }
                else
                {
                    _1576 = _1494;
                }
                _1577 = _1576;
                break;
            } while(false);
            if (_1577 <= 0.0)
            {
                _510 = _509;
                _513 = _512;
                _515 = _528;
                _517 = 0.0;
                _527 = _526;
                _529 = _528 + (_547 * 1.60000002384185791015625);
                continue;
            }
            float _1589 = clamp(min(_547 / _450, cloudSpans[_347].z * _547) - 1.0, 0.0, 1.0);
            bool _1594;
            if (_516 <= 0.0)
            {
                _1594 = _1589 > 0.0;
            }
            else
            {
                _1594 = false;
            }
            float _2393;
            float _2394;
            if (_1594)
            {
                float _1601;
                _1601 = _528;
                float _1599;
                float _1602;
                float _1598 = _514;
                int _1603 = 0;
                for (; _1603 < 4; _1598 = _1599, _1601 = _1602, _1603++)
                {
                    float _1608 = _1598 + _1601;
                    float _1609 = _1608 * 0.5;
                    vec3 _1610 = _252 * _1609;
                    float _1612 = _1609 * (_1182 + _1609);
                    float _1618 = cloudHeight + (_1612 / (sqrt(max(_1185 + _1612, 0.0)) + _476));
                    float _2000;
                    do
                    {
                        float _1621 = _1618 - _1195;
                        float _1627;
                        if (_1074)
                        {
                            _1627 = cloudTowers.x;
                        }
                        else
                        {
                            _1627 = 1.0;
                        }
                        float _1629 = _1621 / (cloudSpans[_347].y * _1627);
                        bool _1636;
                        if (_1629 > 0.0)
                        {
                            _1636 = _1618 >= (_1195 + _1194.y);
                        }
                        else
                        {
                            _1636 = true;
                        }
                        if (_1636)
                        {
                            _2000 = 0.0;
                            break;
                        }
                        float _1639 = smoothstep(70.0, 260.0, _1609);
                        bool _1644;
                        if (_1639 > 0.0)
                        {
                            _1644 = _1629 < 1.0;
                        }
                        else
                        {
                            _1644 = false;
                        }
                        float _1670;
                        if (_1644)
                        {
                            float _1648 = mix(0.4000000059604644775390625, 1.0, _995);
                            float _1657 = ((_995 * 0.949999988079071044921875) * clamp(_1629 * 9.0, 0.0, 1.0)) * clamp((_1648 - _1629) / (_1648 * 0.550000011920928955078125), 0.0, 1.0);
                            float _1658 = _1657 * 0.5;
                            _1670 = mix(min((-log(1.0 - (0.9900000095367431640625 * _1657))) / max((cloudSpans[_347].y * cloudSpans[_347].z) * 0.5, 0.001000000047497451305389404296875), _1658), _1658, pow(_1657, 8.0));
                        }
                        else
                        {
                            _1670 = 0.0;
                        }
                        if (_1639 >= 1.0)
                        {
                            _2000 = _1670;
                            break;
                        }
                        float _1741;
                        if (_1629 < 1.0)
                        {
                            vec2 _1677 = _1610.xz;
                            vec4 _1695;
                            if (_347 < 2)
                            {
                                _1695 = cloudWays;
                            }
                            else
                            {
                                _1695 = cloudMoreWays;
                            }
                            vec2 _1703;
                            if ((_347 - 2 * (_347 / 2)) == 0)
                            {
                                _1703 = _1695.xy;
                            }
                            else
                            {
                                _1703 = _1695.zw;
                            }
                            vec4 _232 = textureLod(cloudMap, cloudMaps[_347].xy + (vec2(dot(_1677, _1703) * cloudMaps[_347].w, dot(_1677, vec2(-_1703.y, _1703.x))) * cloudMaps[_347].z), 0.0);
                            float _1725 = clamp((_232[uint(_347)] - 4.0) + (_1073 * cloudSuns[_495 + 1].w), 0.0, 1.0);
                            float _1726 = mix(0.25, 1.0, _1725);
                            _1741 = (clamp(((_1725 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_495].w, 0.0, 1.0) * clamp(_1629 * 9.0, 0.0, 1.0)) * clamp((_1726 - _1629) / (_1726 * 0.550000011920928955078125), 0.0, 1.0);
                        }
                        else
                        {
                            _1741 = 0.0;
                        }
                        float _1824;
                        if (_1179 > 0.0)
                        {
                            float _1823;
                            do
                            {
                                vec2 _1760 = (((cloudTowersAt.xy + (_1610.xz * cloudTowers.y)) - _1173) - _1174) / vec2(_1175);
                                float _1761 = _1760.x;
                                float _1764 = _1760.y;
                                vec3 _1774 = vec3((_1761 * _1178.x) - (_1764 * _1178.y), (_1761 * _1178.y) + (_1764 * _1178.x), ((_1621 / _1194.y) / _1176) - 0.5) + vec3(0.5);
                                bool _1782;
                                if (!any(lessThan(_1774, vec3(0.0))))
                                {
                                    _1782 = any(greaterThanEqual(_1774, vec3(1.0)));
                                }
                                else
                                {
                                    _1782 = true;
                                }
                                if (_1782)
                                {
                                    _1823 = -1.0;
                                    break;
                                }
                                float _1788 = max((_1774.z * 64.0) - 0.5, 0.0);
                                float _1793 = floor(_1788) + (floor(_1177 * 0.5) * 64.0);
                                vec4 _1807 = textureLod(towerShapes, (((vec2(_1793 - 16.0 * trunc(_1793 / 16.0), floor(_1793 * 0.0625)) * 66.0) + vec2(1.0)) + (_1774.xy * 64.0)) * vec2(0.000946969725191593170166015625, 0.00189393945038318634033203125), 0.0);
                                vec2 _1815;
                                if ((_1177 - 2.0 * trunc(_1177 / 2.0)) < 0.5)
                                {
                                    _1815 = _1807.xy;
                                }
                                else
                                {
                                    _1815 = _1807.zw;
                                }
                                _1823 = (mix(_1815.x, _1815.y, fract(_1788)) - 1.0) + (_1179 * 0.5);
                                break;
                            } while(false);
                            _1824 = _1823;
                        }
                        else
                        {
                            _1824 = -1.0;
                        }
                        bool _1829;
                        if (_1741 <= 0.0199999995529651641845703125)
                        {
                            _1829 = _1824 <= (-0.1500000059604644775390625);
                        }
                        else
                        {
                            _1829 = false;
                        }
                        if (_1829)
                        {
                            _2000 = _1670 * _1639;
                            break;
                        }
                        vec2 _1833 = _1610.xz;
                        vec4 _1842;
                        if (_347 < 2)
                        {
                            _1842 = cloudWays;
                        }
                        else
                        {
                            _1842 = cloudMoreWays;
                        }
                        vec2 _1850;
                        if ((_347 - 2 * (_347 / 2)) == 0)
                        {
                            _1850 = _1842.xy;
                        }
                        else
                        {
                            _1850 = _1842.zw;
                        }
                        vec3 _1864 = vec3(dot(_1833, _1850) * cloudMaps[_347].w, dot(_1833, vec2(-_1850.y, _1850.x)), _1621) * cloudShapes[_347].w;
                        vec3 _1871 = cloudShapes[_347].xyz + vec3(dot(_1864, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_1864, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_1864, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
                        vec3 _1872 = fract(_1871);
                        float _1874 = _1872.z * 64.0;
                        float _1876 = min(floor(_1874), 63.0);
                        vec4 _1890 = textureLod(cloudNoise, (((vec2(_1876 - 8.0 * trunc(_1876 / 8.0), floor(_1876 * 0.125)) * 66.0) + vec2(1.0)) + (_1872.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        vec2 _1895 = mix(_1890.xy, _1890.zw, vec2(_1874 - _1876));
                        float _1906;
                        if (_1741 > 0.0199999995529651641845703125)
                        {
                            _1906 = clamp(((_1895.x - 1.0) + _1741) / max(_1741, 0.0500000007450580596923828125), 0.0, 1.0);
                        }
                        else
                        {
                            _1906 = 0.0;
                        }
                        float _1917 = mix(max(_1906, clamp((_1824 + ((_1895.x - 0.5) * 0.300000011920928955078125)) * 4.0, 0.0, 1.0) * clamp(_1629 * 9.0, 0.0, 1.0)), _1670, _1639);
                        float _1999;
                        if (_1917 > 0.0)
                        {
                            vec3 _1926 = _1871 * 5.0;
                            vec3 _1927 = fract(_1926);
                            float _1929 = _1927.z * 64.0;
                            float _1931 = min(floor(_1929), 63.0);
                            vec4 _1945 = textureLod(cloudNoise, (((vec2(_1931 - 8.0 * trunc(_1931 / 8.0), floor(_1931 * 0.125)) * 66.0) + vec2(1.0)) + (_1927.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                            vec3 _1954 = fract((_1926 * 3.0) + vec3(0.37000000476837158203125));
                            float _1956 = _1954.z * 64.0;
                            float _1958 = min(floor(_1956), 63.0);
                            vec4 _1972 = textureLod(cloudNoise, (((vec2(_1958 - 8.0 * trunc(_1958 / 8.0), floor(_1958 * 0.125)) * 66.0) + vec2(1.0)) + (_1954.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                            vec2 _1979 = (mix(_1945.xy, _1945.zw, vec2(_1929 - _1931)) * 0.60000002384185791015625) + (mix(_1972.xy, _1972.zw, vec2(_1956 - _1958)) * 0.4000000059604644775390625);
                            float _1994 = (mix(abs((_1979.x * 2.0) - 1.0), 1.0 - ((_1895.y * 0.1500000059604644775390625) + (_1979.y * 0.85000002384185791015625)), clamp(_1629 * 4.0, 0.0, 1.0)) * (_1194.w * clamp(2.0 - (_1608 * 0.0333333350718021392822265625), 0.0, 1.0))) * 0.699999988079071044921875;
                            _1999 = clamp((_1917 - _1994) / (1.0 - _1994), 0.0, 1.0);
                        }
                        else
                        {
                            _1999 = _1917;
                        }
                        _2000 = _1999;
                        break;
                    } while(false);
                    bool _2001 = _2000 > 0.0;
                    _1599 = _2001 ? _1598 : _1609;
                    _1602 = _2001 ? _1609 : _1601;
                }
                vec3 _2002 = _252 * _1601;
                float _2004 = _1601 * (_1182 + _1601);
                float _2010 = cloudHeight + (_2004 / (sqrt(max(_1185 + _2004, 0.0)) + _476));
                float _2392;
                do
                {
                    float _2013 = _2010 - _1195;
                    float _2019;
                    if (_1074)
                    {
                        _2019 = cloudTowers.x;
                    }
                    else
                    {
                        _2019 = 1.0;
                    }
                    float _2021 = _2013 / (cloudSpans[_347].y * _2019);
                    bool _2028;
                    if (_2021 > 0.0)
                    {
                        _2028 = _2010 >= (_1195 + _1194.y);
                    }
                    else
                    {
                        _2028 = true;
                    }
                    if (_2028)
                    {
                        _2392 = 0.0;
                        break;
                    }
                    float _2031 = smoothstep(70.0, 260.0, _1601);
                    bool _2036;
                    if (_2031 > 0.0)
                    {
                        _2036 = _2021 < 1.0;
                    }
                    else
                    {
                        _2036 = false;
                    }
                    float _2062;
                    if (_2036)
                    {
                        float _2040 = mix(0.4000000059604644775390625, 1.0, _995);
                        float _2049 = ((_995 * 0.949999988079071044921875) * clamp(_2021 * 9.0, 0.0, 1.0)) * clamp((_2040 - _2021) / (_2040 * 0.550000011920928955078125), 0.0, 1.0);
                        float _2050 = _2049 * 0.5;
                        _2062 = mix(min((-log(1.0 - (0.9900000095367431640625 * _2049))) / max((cloudSpans[_347].y * cloudSpans[_347].z) * 0.5, 0.001000000047497451305389404296875), _2050), _2050, pow(_2049, 8.0));
                    }
                    else
                    {
                        _2062 = 0.0;
                    }
                    if (_2031 >= 1.0)
                    {
                        _2392 = _2062;
                        break;
                    }
                    float _2133;
                    if (_2021 < 1.0)
                    {
                        vec2 _2069 = _2002.xz;
                        vec4 _2087;
                        if (_347 < 2)
                        {
                            _2087 = cloudWays;
                        }
                        else
                        {
                            _2087 = cloudMoreWays;
                        }
                        vec2 _2095;
                        if ((_347 - 2 * (_347 / 2)) == 0)
                        {
                            _2095 = _2087.xy;
                        }
                        else
                        {
                            _2095 = _2087.zw;
                        }
                        vec4 _231 = textureLod(cloudMap, cloudMaps[_347].xy + (vec2(dot(_2069, _2095) * cloudMaps[_347].w, dot(_2069, vec2(-_2095.y, _2095.x))) * cloudMaps[_347].z), 0.0);
                        float _2117 = clamp((_231[uint(_347)] - 4.0) + (_1073 * cloudSuns[_495 + 1].w), 0.0, 1.0);
                        float _2118 = mix(0.25, 1.0, _2117);
                        _2133 = (clamp(((_2117 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_495].w, 0.0, 1.0) * clamp(_2021 * 9.0, 0.0, 1.0)) * clamp((_2118 - _2021) / (_2118 * 0.550000011920928955078125), 0.0, 1.0);
                    }
                    else
                    {
                        _2133 = 0.0;
                    }
                    float _2216;
                    if (_1179 > 0.0)
                    {
                        float _2215;
                        do
                        {
                            vec2 _2152 = (((cloudTowersAt.xy + (_2002.xz * cloudTowers.y)) - _1173) - _1174) / vec2(_1175);
                            float _2153 = _2152.x;
                            float _2156 = _2152.y;
                            vec3 _2166 = vec3((_2153 * _1178.x) - (_2156 * _1178.y), (_2153 * _1178.y) + (_2156 * _1178.x), ((_2013 / _1194.y) / _1176) - 0.5) + vec3(0.5);
                            bool _2174;
                            if (!any(lessThan(_2166, vec3(0.0))))
                            {
                                _2174 = any(greaterThanEqual(_2166, vec3(1.0)));
                            }
                            else
                            {
                                _2174 = true;
                            }
                            if (_2174)
                            {
                                _2215 = -1.0;
                                break;
                            }
                            float _2180 = max((_2166.z * 64.0) - 0.5, 0.0);
                            float _2185 = floor(_2180) + (floor(_1177 * 0.5) * 64.0);
                            vec4 _2199 = textureLod(towerShapes, (((vec2(_2185 - 16.0 * trunc(_2185 / 16.0), floor(_2185 * 0.0625)) * 66.0) + vec2(1.0)) + (_2166.xy * 64.0)) * vec2(0.000946969725191593170166015625, 0.00189393945038318634033203125), 0.0);
                            vec2 _2207;
                            if ((_1177 - 2.0 * trunc(_1177 / 2.0)) < 0.5)
                            {
                                _2207 = _2199.xy;
                            }
                            else
                            {
                                _2207 = _2199.zw;
                            }
                            _2215 = (mix(_2207.x, _2207.y, fract(_2180)) - 1.0) + (_1179 * 0.5);
                            break;
                        } while(false);
                        _2216 = _2215;
                    }
                    else
                    {
                        _2216 = -1.0;
                    }
                    bool _2221;
                    if (_2133 <= 0.0199999995529651641845703125)
                    {
                        _2221 = _2216 <= (-0.1500000059604644775390625);
                    }
                    else
                    {
                        _2221 = false;
                    }
                    if (_2221)
                    {
                        _2392 = _2062 * _2031;
                        break;
                    }
                    vec2 _2225 = _2002.xz;
                    vec4 _2234;
                    if (_347 < 2)
                    {
                        _2234 = cloudWays;
                    }
                    else
                    {
                        _2234 = cloudMoreWays;
                    }
                    vec2 _2242;
                    if ((_347 - 2 * (_347 / 2)) == 0)
                    {
                        _2242 = _2234.xy;
                    }
                    else
                    {
                        _2242 = _2234.zw;
                    }
                    vec3 _2256 = vec3(dot(_2225, _2242) * cloudMaps[_347].w, dot(_2225, vec2(-_2242.y, _2242.x)), _2013) * cloudShapes[_347].w;
                    vec3 _2263 = cloudShapes[_347].xyz + vec3(dot(_2256, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_2256, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_2256, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
                    vec3 _2264 = fract(_2263);
                    float _2266 = _2264.z * 64.0;
                    float _2268 = min(floor(_2266), 63.0);
                    vec4 _2282 = textureLod(cloudNoise, (((vec2(_2268 - 8.0 * trunc(_2268 / 8.0), floor(_2268 * 0.125)) * 66.0) + vec2(1.0)) + (_2264.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec2 _2287 = mix(_2282.xy, _2282.zw, vec2(_2266 - _2268));
                    float _2298;
                    if (_2133 > 0.0199999995529651641845703125)
                    {
                        _2298 = clamp(((_2287.x - 1.0) + _2133) / max(_2133, 0.0500000007450580596923828125), 0.0, 1.0);
                    }
                    else
                    {
                        _2298 = 0.0;
                    }
                    float _2309 = mix(max(_2298, clamp((_2216 + ((_2287.x - 0.5) * 0.300000011920928955078125)) * 4.0, 0.0, 1.0) * clamp(_2021 * 9.0, 0.0, 1.0)), _2062, _2031);
                    float _2391;
                    if (_2309 > 0.0)
                    {
                        vec3 _2318 = _2263 * 5.0;
                        vec3 _2319 = fract(_2318);
                        float _2321 = _2319.z * 64.0;
                        float _2323 = min(floor(_2321), 63.0);
                        vec4 _2337 = textureLod(cloudNoise, (((vec2(_2323 - 8.0 * trunc(_2323 / 8.0), floor(_2323 * 0.125)) * 66.0) + vec2(1.0)) + (_2319.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        vec3 _2346 = fract((_2318 * 3.0) + vec3(0.37000000476837158203125));
                        float _2348 = _2346.z * 64.0;
                        float _2350 = min(floor(_2348), 63.0);
                        vec4 _2364 = textureLod(cloudNoise, (((vec2(_2350 - 8.0 * trunc(_2350 / 8.0), floor(_2350 * 0.125)) * 66.0) + vec2(1.0)) + (_2346.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        vec2 _2371 = (mix(_2337.xy, _2337.zw, vec2(_2321 - _2323)) * 0.60000002384185791015625) + (mix(_2364.xy, _2364.zw, vec2(_2348 - _2350)) * 0.4000000059604644775390625);
                        float _2386 = (mix(abs((_2371.x * 2.0) - 1.0), 1.0 - ((_2287.y * 0.1500000059604644775390625) + (_2371.y * 0.85000002384185791015625)), clamp(_2021 * 4.0, 0.0, 1.0)) * (_1194.w * clamp(2.0 - (_1601 * 0.066666670143604278564453125), 0.0, 1.0))) * 0.699999988079071044921875;
                        _2391 = clamp((_2309 - _2386) / (1.0 - _2386), 0.0, 1.0);
                    }
                    else
                    {
                        _2391 = _2309;
                    }
                    _2392 = _2391;
                    break;
                } while(false);
                _2393 = _2392;
                _2394 = _1601;
            }
            else
            {
                _2393 = _1577;
                _2394 = _528;
            }
            float _2405;
            if (_516 > 0.0)
            {
                _2405 = _516;
            }
            else
            {
                _2405 = mix(1.0, 0.20000000298023223876953125, _1589);
            }
            vec3 _2406 = _252 * _2394;
            float _2408 = _2394 * (_1182 + _2394);
            float _2414 = cloudHeight + (_2408 / (sqrt(max(_1185 + _2408, 0.0)) + _476));
            float _2417 = (_547 * _2405) * mix(1.0, 1.0, _526);
            float _2423 = exp(((-(_2393 * smoothstep(0.0, cloudSuns[2].w + 9.9999997473787516355514526367188e-06, _2394))) * cloudSpans[_347].z) * _2417);
            float _2425 = _526 * (1.0 - _2423);
            float _2432;
            if (_1074)
            {
                _2432 = cloudTowers.x;
            }
            else
            {
                _2432 = 1.0;
            }
            bool _2449;
            if (_1074)
            {
                _2449 = (max(abs(_2406.x), abs(_2406.z)) * gridPlace.z) < (253.0 * (1.0 - (0.1500000059604644775390625 * _262)));
            }
            else
            {
                _2449 = false;
            }
            bool _2455;
            if (_2449)
            {
                _2455 = gridPlace.z > 0.0;
            }
            else
            {
                _2455 = false;
            }
            float _3242;
            if (_2455)
            {
                float _2882;
                float _2872 = cloudSpans[0].y * cloudTowers.x;
                float _2873 = _2872 * 0.0500000007450580596923828125;
                vec3 _2876 = _2406 + (sunDirection * (_2872 * 0.02500000037252902984619140625));
                float _2877 = sunDirection.y * _2873;
                float _2879 = _2414 + (_2877 * 0.5);
                float _3192;
                do
                {
                    _2882 = cloudSpans[0].x;
                    float _2883 = _2879 - _2882;
                    float _2884 = _2883 / _2872;
                    bool _2891;
                    if (_2884 > 0.0)
                    {
                        _2891 = _2879 >= (_2882 + cloudSpans[0].y);
                    }
                    else
                    {
                        _2891 = true;
                    }
                    if (_2891)
                    {
                        _3192 = 0.0;
                        break;
                    }
                    float _2894 = smoothstep(70.0, 260.0, _2394);
                    if (_2894 >= 1.0)
                    {
                        _3192 = 0.0;
                        break;
                    }
                    float _2948;
                    if (_2884 < 1.0)
                    {
                        vec2 _2901 = _2876.xz;
                        float _2932 = clamp((textureLod(cloudMap, cloudMaps[0].xy + (vec2(dot(_2901, cloudWays.xy) * cloudMaps[0].w, dot(_2901, vec2(-cloudWays.y, cloudWays.x))) * cloudMaps[0].z), 0.0).x - 4.0) + (_1073 * cloudSuns[1].w), 0.0, 1.0);
                        float _2933 = mix(0.25, 1.0, _2932);
                        _2948 = (clamp(((_2932 * 1.5) - 0.3499999940395355224609375) + cloudSuns[0].w, 0.0, 1.0) * clamp(_2884 * 9.0, 0.0, 1.0)) * clamp((_2933 - _2884) / (_2933 * 0.550000011920928955078125), 0.0, 1.0);
                    }
                    else
                    {
                        _2948 = 0.0;
                    }
                    float _3031;
                    if (_1179 > 0.0)
                    {
                        float _3030;
                        do
                        {
                            vec2 _2967 = (((cloudTowersAt.xy + (_2876.xz * cloudTowers.y)) - _1173) - _1174) / vec2(_1175);
                            float _2968 = _2967.x;
                            float _2971 = _2967.y;
                            vec3 _2981 = vec3((_2968 * _1178.x) - (_2971 * _1178.y), (_2968 * _1178.y) + (_2971 * _1178.x), ((_2883 / cloudSpans[0].y) / _1176) - 0.5) + vec3(0.5);
                            bool _2989;
                            if (!any(lessThan(_2981, vec3(0.0))))
                            {
                                _2989 = any(greaterThanEqual(_2981, vec3(1.0)));
                            }
                            else
                            {
                                _2989 = true;
                            }
                            if (_2989)
                            {
                                _3030 = -1.0;
                                break;
                            }
                            float _2995 = max((_2981.z * 64.0) - 0.5, 0.0);
                            float _3000 = floor(_2995) + (floor(_1177 * 0.5) * 64.0);
                            vec4 _3014 = textureLod(towerShapes, (((vec2(_3000 - 16.0 * trunc(_3000 / 16.0), floor(_3000 * 0.0625)) * 66.0) + vec2(1.0)) + (_2981.xy * 64.0)) * vec2(0.000946969725191593170166015625, 0.00189393945038318634033203125), 0.0);
                            vec2 _3022;
                            if ((_1177 - 2.0 * trunc(_1177 / 2.0)) < 0.5)
                            {
                                _3022 = _3014.xy;
                            }
                            else
                            {
                                _3022 = _3014.zw;
                            }
                            _3030 = (mix(_3022.x, _3022.y, fract(_2995)) - 1.0) + (_1179 * 0.5);
                            break;
                        } while(false);
                        _3031 = _3030;
                    }
                    else
                    {
                        _3031 = -1.0;
                    }
                    bool _3036;
                    if (_2948 <= 0.0199999995529651641845703125)
                    {
                        _3036 = _3031 <= (-0.1500000059604644775390625);
                    }
                    else
                    {
                        _3036 = false;
                    }
                    if (_3036)
                    {
                        _3192 = 0.0;
                        break;
                    }
                    vec2 _3039 = _2876.xz;
                    vec3 _3056 = vec3(dot(_3039, cloudWays.xy) * cloudMaps[0].w, dot(_3039, vec2(-cloudWays.y, cloudWays.x)), _2883) * cloudShapes[0].w;
                    vec3 _3063 = cloudShapes[0].xyz + vec3(dot(_3056, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_3056, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_3056, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
                    vec3 _3064 = fract(_3063);
                    float _3066 = _3064.z * 64.0;
                    float _3068 = min(floor(_3066), 63.0);
                    vec4 _3082 = textureLod(cloudNoise, (((vec2(_3068 - 8.0 * trunc(_3068 / 8.0), floor(_3068 * 0.125)) * 66.0) + vec2(1.0)) + (_3064.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec2 _3087 = mix(_3082.xy, _3082.zw, vec2(_3066 - _3068));
                    float _3098;
                    if (_2948 > 0.0199999995529651641845703125)
                    {
                        _3098 = clamp(((_3087.x - 1.0) + _2948) / max(_2948, 0.0500000007450580596923828125), 0.0, 1.0);
                    }
                    else
                    {
                        _3098 = 0.0;
                    }
                    float _3109 = mix(max(_3098, clamp((_3031 + ((_3087.x - 0.5) * 0.300000011920928955078125)) * 4.0, 0.0, 1.0) * clamp(_2884 * 9.0, 0.0, 1.0)), 0.0, _2894);
                    float _3191;
                    if (_3109 > 0.0)
                    {
                        vec3 _3118 = _3063 * 5.0;
                        vec3 _3119 = fract(_3118);
                        float _3121 = _3119.z * 64.0;
                        float _3123 = min(floor(_3121), 63.0);
                        vec4 _3137 = textureLod(cloudNoise, (((vec2(_3123 - 8.0 * trunc(_3123 / 8.0), floor(_3123 * 0.125)) * 66.0) + vec2(1.0)) + (_3119.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        vec3 _3146 = fract((_3118 * 3.0) + vec3(0.37000000476837158203125));
                        float _3148 = _3146.z * 64.0;
                        float _3150 = min(floor(_3148), 63.0);
                        vec4 _3164 = textureLod(cloudNoise, (((vec2(_3150 - 8.0 * trunc(_3150 / 8.0), floor(_3150 * 0.125)) * 66.0) + vec2(1.0)) + (_3146.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        vec2 _3171 = (mix(_3137.xy, _3137.zw, vec2(_3121 - _3123)) * 0.60000002384185791015625) + (mix(_3164.xy, _3164.zw, vec2(_3148 - _3150)) * 0.4000000059604644775390625);
                        float _3186 = (mix(abs((_3171.x * 2.0) - 1.0), 1.0 - ((_3087.y * 0.1500000059604644775390625) + (_3171.y * 0.85000002384185791015625)), clamp(_2884 * 4.0, 0.0, 1.0)) * (cloudSpans[0].w * clamp(2.0 - (_2394 * 0.066666670143604278564453125), 0.0, 1.0))) * 0.699999988079071044921875;
                        _3191 = clamp((_3109 - _3186) / (1.0 - _3186), 0.0, 1.0);
                    }
                    else
                    {
                        _3191 = _3109;
                    }
                    _3192 = _3191;
                    break;
                } while(false);
                float _3206 = pow(clamp(((_2414 + _2877) - _2882) / cloudSpans[0].y, 0.0, 1.0), gridPlace.w);
                float _3210 = min(floor(_3206 * 8.0), 7.0);
                vec2 _3227 = fract((gridPlace.xy + ((_2406 + (sunDirection * _2873)).xz * gridPlace.z)) * vec2(0.001953125)) * 512.0;
                _3242 = ((_3192 * _2873) * cloudSpans[0].z) + dot(textureLod(gridMap, vec2(_3227.x * 0.001953125, ((_3227.y + 1.0) + (_3210 * 514.0)) * 0.00024319066142197698354721069335938), 0.0), clamp(vec4(1.0) - abs(vec4((_3206 * 24.0) - (_3210 * 3.0)) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0)));
            }
            else
            {
                float _2460 = _1194.y * 0.0350000001490116119384765625;
                float _2462_copy;
                float _2466;
                _2466 = 0.0;
                float _2463;
                float _2467;
                float _2462 = _2460;
                float _2465 = 0.0;
                int _2468 = 0;
                for (; _2468 < 5; _2462_copy = _2462, _2462 = _2463, _2465 = _2462_copy, _2466 = _2467, _2468++)
                {
                    float _2474 = (_2465 + _2462) * 0.5;
                    vec3 _2476 = _2406 + (sunDirection * _2474);
                    float _2478 = _2414 + (sunDirection.y * _2474);
                    float _2862;
                    do
                    {
                        float _2482 = _2478 - _1195;
                        float _2488;
                        if (_1074)
                        {
                            _2488 = cloudTowers.x;
                        }
                        else
                        {
                            _2488 = 1.0;
                        }
                        float _2490 = _2482 / (cloudSpans[_347].y * _2488);
                        bool _2496;
                        if (_2490 > 0.0)
                        {
                            _2496 = _2478 >= (_1195 + _1194.y);
                        }
                        else
                        {
                            _2496 = true;
                        }
                        if (_2496)
                        {
                            _2862 = 0.0;
                            break;
                        }
                        float _2499 = smoothstep(70.0, 260.0, _2394);
                        bool _2504;
                        if (_2499 > 0.0)
                        {
                            _2504 = _2490 < 1.0;
                        }
                        else
                        {
                            _2504 = false;
                        }
                        float _2530;
                        if (_2504)
                        {
                            float _2508 = mix(0.4000000059604644775390625, 1.0, _995);
                            float _2517 = ((_995 * 0.949999988079071044921875) * clamp(_2490 * 9.0, 0.0, 1.0)) * clamp((_2508 - _2490) / (_2508 * 0.550000011920928955078125), 0.0, 1.0);
                            float _2518 = _2517 * 0.5;
                            _2530 = mix(min((-log(1.0 - (0.9900000095367431640625 * _2517))) / max((cloudSpans[_347].y * cloudSpans[_347].z) * 0.5, 0.001000000047497451305389404296875), _2518), _2518, pow(_2517, 8.0));
                        }
                        else
                        {
                            _2530 = 0.0;
                        }
                        if (_2499 >= 1.0)
                        {
                            _2862 = _2530;
                            break;
                        }
                        float _2601;
                        if (_2490 < 1.0)
                        {
                            vec2 _2537 = _2476.xz;
                            vec4 _2555;
                            if (_347 < 2)
                            {
                                _2555 = cloudWays;
                            }
                            else
                            {
                                _2555 = cloudMoreWays;
                            }
                            vec2 _2563;
                            if ((_347 - 2 * (_347 / 2)) == 0)
                            {
                                _2563 = _2555.xy;
                            }
                            else
                            {
                                _2563 = _2555.zw;
                            }
                            vec4 _230 = textureLod(cloudMap, cloudMaps[_347].xy + (vec2(dot(_2537, _2563) * cloudMaps[_347].w, dot(_2537, vec2(-_2563.y, _2563.x))) * cloudMaps[_347].z), 0.0);
                            float _2585 = clamp((_230[uint(_347)] - 4.0) + (_1073 * cloudSuns[_495 + 1].w), 0.0, 1.0);
                            float _2586 = mix(0.25, 1.0, _2585);
                            _2601 = (clamp(((_2585 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_495].w, 0.0, 1.0) * clamp(_2490 * 9.0, 0.0, 1.0)) * clamp((_2586 - _2490) / (_2586 * 0.550000011920928955078125), 0.0, 1.0);
                        }
                        else
                        {
                            _2601 = 0.0;
                        }
                        float _2683;
                        if (_1179 > 0.0)
                        {
                            float _2682;
                            do
                            {
                                vec2 _2619 = (((cloudTowersAt.xy + (_2476.xz * cloudTowers.y)) - _1173) - _1174) / vec2(_1175);
                                float _2620 = _2619.x;
                                float _2623 = _2619.y;
                                vec3 _2633 = vec3((_2620 * _1178.x) - (_2623 * _1178.y), (_2620 * _1178.y) + (_2623 * _1178.x), ((_2482 / _1194.y) / _1176) - 0.5) + vec3(0.5);
                                bool _2641;
                                if (!any(lessThan(_2633, vec3(0.0))))
                                {
                                    _2641 = any(greaterThanEqual(_2633, vec3(1.0)));
                                }
                                else
                                {
                                    _2641 = true;
                                }
                                if (_2641)
                                {
                                    _2682 = -1.0;
                                    break;
                                }
                                float _2647 = max((_2633.z * 64.0) - 0.5, 0.0);
                                float _2652 = floor(_2647) + (floor(_1177 * 0.5) * 64.0);
                                vec4 _2666 = textureLod(towerShapes, (((vec2(_2652 - 16.0 * trunc(_2652 / 16.0), floor(_2652 * 0.0625)) * 66.0) + vec2(1.0)) + (_2633.xy * 64.0)) * vec2(0.000946969725191593170166015625, 0.00189393945038318634033203125), 0.0);
                                vec2 _2674;
                                if ((_1177 - 2.0 * trunc(_1177 / 2.0)) < 0.5)
                                {
                                    _2674 = _2666.xy;
                                }
                                else
                                {
                                    _2674 = _2666.zw;
                                }
                                _2682 = (mix(_2674.x, _2674.y, fract(_2647)) - 1.0) + (_1179 * 0.5);
                                break;
                            } while(false);
                            _2683 = _2682;
                        }
                        else
                        {
                            _2683 = -1.0;
                        }
                        bool _2688;
                        if (_2601 <= 0.0199999995529651641845703125)
                        {
                            _2688 = _2683 <= (-0.1500000059604644775390625);
                        }
                        else
                        {
                            _2688 = false;
                        }
                        if (_2688)
                        {
                            _2862 = _2530 * _2499;
                            break;
                        }
                        vec2 _2692 = _2476.xz;
                        vec4 _2701;
                        if (_347 < 2)
                        {
                            _2701 = cloudWays;
                        }
                        else
                        {
                            _2701 = cloudMoreWays;
                        }
                        vec2 _2709;
                        if ((_347 - 2 * (_347 / 2)) == 0)
                        {
                            _2709 = _2701.xy;
                        }
                        else
                        {
                            _2709 = _2701.zw;
                        }
                        vec3 _2723 = vec3(dot(_2692, _2709) * cloudMaps[_347].w, dot(_2692, vec2(-_2709.y, _2709.x)), _2482) * cloudShapes[_347].w;
                        vec3 _2730 = cloudShapes[_347].xyz + vec3(dot(_2723, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_2723, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_2723, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
                        vec3 _2731 = fract(_2730);
                        float _2733 = _2731.z * 64.0;
                        float _2735 = min(floor(_2733), 63.0);
                        vec4 _2749 = textureLod(cloudNoise, (((vec2(_2735 - 8.0 * trunc(_2735 / 8.0), floor(_2735 * 0.125)) * 66.0) + vec2(1.0)) + (_2731.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        vec2 _2754 = mix(_2749.xy, _2749.zw, vec2(_2733 - _2735));
                        float _2765;
                        if (_2601 > 0.0199999995529651641845703125)
                        {
                            _2765 = clamp(((_2754.x - 1.0) + _2601) / max(_2601, 0.0500000007450580596923828125), 0.0, 1.0);
                        }
                        else
                        {
                            _2765 = 0.0;
                        }
                        float _2776 = mix(max(_2765, clamp((_2683 + ((_2754.x - 0.5) * 0.300000011920928955078125)) * 4.0, 0.0, 1.0) * clamp(_2490 * 9.0, 0.0, 1.0)), _2530, _2499);
                        bool _2780;
                        if (_2468 < 2)
                        {
                            _2780 = _2776 > 0.0;
                        }
                        else
                        {
                            _2780 = false;
                        }
                        float _2861;
                        if (_2780)
                        {
                            vec3 _2788 = _2730 * 5.0;
                            vec3 _2789 = fract(_2788);
                            float _2791 = _2789.z * 64.0;
                            float _2793 = min(floor(_2791), 63.0);
                            vec4 _2807 = textureLod(cloudNoise, (((vec2(_2793 - 8.0 * trunc(_2793 / 8.0), floor(_2793 * 0.125)) * 66.0) + vec2(1.0)) + (_2789.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                            vec3 _2816 = fract((_2788 * 3.0) + vec3(0.37000000476837158203125));
                            float _2818 = _2816.z * 64.0;
                            float _2820 = min(floor(_2818), 63.0);
                            vec4 _2834 = textureLod(cloudNoise, (((vec2(_2820 - 8.0 * trunc(_2820 / 8.0), floor(_2820 * 0.125)) * 66.0) + vec2(1.0)) + (_2816.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                            vec2 _2841 = (mix(_2807.xy, _2807.zw, vec2(_2791 - _2793)) * 0.60000002384185791015625) + (mix(_2834.xy, _2834.zw, vec2(_2818 - _2820)) * 0.4000000059604644775390625);
                            float _2856 = (mix(abs((_2841.x * 2.0) - 1.0), 1.0 - ((_2754.y * 0.1500000059604644775390625) + (_2841.y * 0.85000002384185791015625)), clamp(_2490 * 4.0, 0.0, 1.0)) * (_1194.w * clamp(2.0 - (_2394 * 0.066666670143604278564453125), 0.0, 1.0))) * 0.699999988079071044921875;
                            _2861 = clamp((_2776 - _2856) / (1.0 - _2856), 0.0, 1.0);
                        }
                        else
                        {
                            _2861 = _2776;
                        }
                        _2862 = _2861;
                        break;
                    } while(false);
                    _2467 = _2466 + (_2862 * (_2462 - _2465));
                    _2463 = _2462 * 2.099999904632568359375;
                }
                _3242 = _2466 * _1194.z;
            }
            _510 = _509 + (vec2(_2394 + (_2417 * 0.5), 1.0) * _2425);
            _513 = _512 + (((_507 * dot(_298, exp(vec3(1.0, 0.19689999520778656005859375, 0.01400000043213367462158203125) * (-_3242)))) + mix(cloudBelow, cloudAbove, vec3(clamp((0.2800000011920928955078125 + (0.550000011920928955078125 * clamp((_2414 - cloudSpans[_347].x) / (cloudSpans[_347].y * _2432), 0.0, 1.0))) + (0.300000011920928955078125 * _314), 0.0, 1.0)))) * _2425);
            _515 = _514;
            _517 = min(_2405 * 1.60000002384185791015625, 1.0);
            _527 = _526 * _2423;
            _529 = _2394 + _2417;
        }
        float _3386;
        vec4 _3387;
        if (_509.y > 0.0)
        {
            float _3275 = _509.x / _509.y;
            float _3280 = _3275 * (((2.0 * _476) * _314) + _3275);
            float _3288 = _3275 * 1000.0;
            float _3293 = eye.y + (((cloudHeight + (_3280 / (sqrt(max((_476 * _476) + _3280, 0.0)) + _476))) - cloudHeight) * 1000.0);
            vec3 _3337;
            if (airHides.y > 0.0)
            {
                float _3315 = max((eye.y - airFloor) * airThinning, -4.0);
                float _3318 = max((_3293 - airFloor) * airThinning, -4.0);
                float _3319 = _3318 - _3315;
                float _3333;
                if (abs(_3319) > 0.001000000047497451305389404296875)
                {
                    _3333 = (exp(-_3315) - exp(-_3318)) / _3319;
                }
                else
                {
                    _3333 = exp(-_3315);
                }
                _3337 = exp((-airHides) * (_3288 * _3333));
            }
            else
            {
                _3337 = vec3(exp((-cloudHaze) * _3275));
            }
            vec3 _3373;
            if (fogThickness > 0.0)
            {
                float _3351 = max((eye.y - fogFloor) * fogThinning, -4.0);
                float _3354 = max((_3293 - fogFloor) * fogThinning, -4.0);
                float _3355 = _3354 - _3351;
                float _3369;
                if (abs(_3355) > 0.001000000047497451305389404296875)
                {
                    _3369 = (exp(-_3351) - exp(-_3354)) / _3355;
                }
                else
                {
                    _3369 = exp(-_3351);
                }
                _3373 = _3337 * exp(((-fogThickness) * _3288) * _3369);
            }
            else
            {
                _3373 = _3337;
            }
            vec3 _3378 = _307.xyz + ((_512 * _305) * _3373);
            vec4 _3379 = vec4(_3378.x, _3378.y, _3378.z, _307.w);
            _3379.w = _307.w + ((_305 * (1.0 - _526)) * dot(_3373, vec3(0.3333333432674407958984375)));
            _3386 = _305 * _526;
            _3387 = _3379;
        }
        else
        {
            _3386 = _305;
            _3387 = _307;
        }
        _306 = _3386;
        _308 = _3387;
    }
    finalColor = _307;
}
