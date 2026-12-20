// Made from cloud_far.frag.hlsl by tools/build_shaders.py; edit that file instead. 4426df4c51a64918
float _152;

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

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _185 = normalize((rayCorner + (rayAcross * pass_TEXCOORD0.x)) + (rayAlong * pass_TEXCOORD0.y));
    vec2 _194;
    vec2 _196;
    _194 = vec2(0.0);
    _196 = vec2(0.0);
    float _188;
    float _191;
    float _193;
    vec2 _195;
    vec2 _197;
    float _187;
    float _190;
    float _192 = 1.0;
    int _198 = 0;
    for (; _198 < 4; _187 = _188, _190 = _191, _192 = _193, _194 = _195, _196 = _197, _198++)
    {
        float _203 = _185.y;
        int _224 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
        bool _225 = _203 < 0.0;
        bool _229;
        if (_225)
        {
            _229 = _198 < _224;
        }
        else
        {
            _229 = false;
        }
        int _235;
        if (_229)
        {
            _235 = (_224 - 1) - _198;
        }
        else
        {
            _235 = _198;
        }
        bool _244;
        if (_235 < cloudCount)
        {
            _244 = cloudSpans[_235].z <= 0.0;
        }
        else
        {
            _244 = true;
        }
        bool _249;
        if (!_244)
        {
            _249 = _192 < 0.00999999977648258209228515625;
        }
        else
        {
            _249 = true;
        }
        bool _331;
        if (!_249)
        {
            float _257 = cloudSpans[_235].x + cloudSpans[_235].y;
            float _327;
            float _328;
            bool _329;
            do
            {
                float _263 = (cloudRadius + cloudHeight) * _203;
                float _266 = 2.0 * cloudRadius;
                float _268 = (cloudHeight - _257) * ((cloudHeight + _257) + _266);
                float _272 = (cloudHeight - cloudSpans[_235].x) * ((cloudHeight + cloudSpans[_235].x) + _266);
                float _273 = _263 * _263;
                float _277 = _273 - _268;
                float _278 = _273 - _272;
                if (_277 <= 0.0)
                {
                    _327 = 0.0;
                    _328 = 0.0;
                    _329 = false;
                    break;
                }
                if (cloudHeight < cloudSpans[_235].x)
                {
                    bool _288;
                    if (_225)
                    {
                        _288 = (_273 - (cloudHeight * (cloudHeight + _266))) > 0.0;
                    }
                    else
                    {
                        _288 = false;
                    }
                    if (_288)
                    {
                        _327 = 0.0;
                        _328 = 0.0;
                        _329 = false;
                        break;
                    }
                    _327 = (-_268) / (sqrt(_277) + _263);
                    _328 = (-_272) / (sqrt(_278) + _263);
                    _329 = true;
                    break;
                }
                bool _299 = cloudHeight > _257;
                bool _303;
                if (_299)
                {
                    _303 = _203 >= 0.0;
                }
                else
                {
                    _303 = false;
                }
                if (_303)
                {
                    _327 = 0.0;
                    _328 = 0.0;
                    _329 = false;
                    break;
                }
                float _312;
                if (_299)
                {
                    _312 = _268 / (sqrt(_277) - _263);
                }
                else
                {
                    _312 = 0.0;
                }
                bool _316;
                if (_225)
                {
                    _316 = _278 > 0.0;
                }
                else
                {
                    _316 = false;
                }
                float _325;
                if (_316)
                {
                    _325 = _272 / (sqrt(_278) - _263);
                }
                else
                {
                    _325 = sqrt(_277) - _263;
                }
                _327 = _325;
                _328 = _312;
                _329 = _325 > _312;
                break;
            } while(false);
            _188 = _327;
            _191 = _328;
            _331 = !_329;
        }
        else
        {
            _188 = _187;
            _191 = _190;
            _331 = true;
        }
        if (_331)
        {
            _193 = _192;
            _195 = _194;
            _197 = _196;
            continue;
        }
        float _337 = cloudSpans[_235].y * 0.071428574621677398681640625;
        float _349 = max(0.00999999977648258209228515625, min((1.0 + log(max(0.2799999713897705078125 * (_188 / cloudSpans[_235].y), 1.0))) * 0.00434027798473834991455078125, log(_188 / max(_191, 0.001000000047497451305389404296875)) * 0.00434027798473834991455078125));
        float _351 = (_188 - _191) * 0.16666667163372039794921875;
        float _359 = _191 + (min(min(max(_337, _191 * _349), max(_191 * 0.300000011920928955078125, 0.0059999995864927768707275390625)), _351) * 0.800000011920928955078125);
        vec2 _361;
        vec2 _364;
        float _376;
        _361 = _194;
        _364 = vec2(0.0);
        _376 = 1.0;
        vec2 _362;
        vec2 _365;
        float _367;
        float _369;
        float _371;
        float _373;
        float _375;
        float _377;
        float _379;
        float _366 = 0.0;
        float _368 = -1.0;
        float _370 = 0.0;
        float _372 = 0.0;
        float _374 = -1.0;
        float _378 = _359;
        int _380 = 0;
        for (; _380 < 180; _361 = _362, _364 = _365, _366 = _367, _368 = _369, _370 = _371, _372 = _373, _374 = _375, _376 = _377, _378 = _379, _380++)
        {
            bool _389;
            if (_378 < _188)
            {
                _389 = _376 < 0.00999999977648258209228515625;
            }
            else
            {
                _389 = true;
            }
            if (_389)
            {
                break;
            }
            float _397 = min(min(max(_337, _378 * _349), max(_378 * 0.300000011920928955078125, 0.0059999995864927768707275390625)), _351);
            vec2 _398 = _185.xz;
            vec2 _399 = _398 * _378;
            float _966;
            do
            {
                if (_378 <= 70.0)
                {
                    _966 = 0.0;
                    break;
                }
                float _408 = _378 * 0.00179999996908009052276611328125;
                float _412 = clamp(_378 / max(abs(cloudHeight - cloudSpans[_235].x), 0.00999999977648258209228515625), 1.0, 10.0);
                vec2 _416 = _399 / vec2(max(length(_399), 0.001000000047497451305389404296875));
                float _424 = smoothstep(2.0, 5.0, (_408 * sqrt(_412)) / (0.0078125 / cloudMaps[_235].z));
                float _427 = _399.x;
                float _431 = _399.y;
                vec4 _437 = sin(((cloudWeather[0] * _427) + (cloudWeather[1] * _431)) + cloudWeather[2]);
                int _455 = _235 * 8;
                float _459 = (dot(_437, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _427) + (cloudWeather[4] * _431)) + cloudWeather[5]) + (_437.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_455 + 1].w;
                float _746;
                if (_424 < 1.0)
                {
                    vec2 _464 = _416 * (_408 * _412);
                    vec2 _469 = vec2(-_416.y, _416.x) * _408;
                    vec2 _470 = _464 * 0.375;
                    vec2 _472 = _469 * 0.125;
                    vec2 _473 = (_399 + _470) + _472;
                    bool _476 = _235 < 2;
                    vec4 _484;
                    if (_476)
                    {
                        _484 = cloudWays;
                    }
                    else
                    {
                        _484 = cloudMoreWays;
                    }
                    bool _486 = (_235 - 2 * (_235 / 2)) == 0;
                    vec2 _492;
                    if (_486)
                    {
                        _492 = _484.xy;
                    }
                    else
                    {
                        _492 = _484.zw;
                    }
                    float _519;
                    bool _520;
                    vec2 _504 = cloudMaps[_235].xy + (vec2(dot(_473, _492) * cloudMaps[_235].w, dot(_473, vec2(-_492.y, _492.x))) * cloudMaps[_235].z);
                    vec4 _171 = textureLod(cloudMap, _504, 0.0);
                    uint _509 = uint(_235);
                    float _546;
                    do
                    {
                        _519 = cloudSuns[_455 + 7].w;
                        _520 = _519 <= 0.0;
                        if (_520)
                        {
                            _546 = 1.0;
                            break;
                        }
                        float _523 = _504.x;
                        float _525 = _504.y;
                        _546 = 1.0 - ((_519 * 0.800000011920928955078125) * (0.5 - (0.5 * sin((295.309722900390625 * _525) + (1.7000000476837158203125 * (sin(6.283185482025146484375 * ((7.0 * _523) + (3.0 * _525))) + (0.60000002384185791015625 * sin(6.283185482025146484375 * ((17.0 * _523) - (5.0 * _525))))))))));
                        break;
                    } while(false);
                    vec2 _549 = (_399 - _470) - _472;
                    vec4 _557;
                    if (_476)
                    {
                        _557 = cloudWays;
                    }
                    else
                    {
                        _557 = cloudMoreWays;
                    }
                    vec2 _563;
                    if (_486)
                    {
                        _563 = _557.xy;
                    }
                    else
                    {
                        _563 = _557.zw;
                    }
                    vec2 _573 = cloudMaps[_235].xy + (vec2(dot(_549, _563) * cloudMaps[_235].w, dot(_549, vec2(-_563.y, _563.x))) * cloudMaps[_235].z);
                    vec4 _170 = textureLod(cloudMap, _573, 0.0);
                    float _610;
                    do
                    {
                        if (_520)
                        {
                            _610 = 1.0;
                            break;
                        }
                        float _587 = _573.x;
                        float _589 = _573.y;
                        _610 = 1.0 - ((_519 * 0.800000011920928955078125) * (0.5 - (0.5 * sin((295.309722900390625 * _589) + (1.7000000476837158203125 * (sin(6.283185482025146484375 * ((7.0 * _587) + (3.0 * _589))) + (0.60000002384185791015625 * sin(6.283185482025146484375 * ((17.0 * _587) - (5.0 * _589))))))))));
                        break;
                    } while(false);
                    vec2 _613 = _464 * 0.125;
                    vec2 _615 = _469 * 0.375;
                    vec2 _616 = (_399 + _613) - _615;
                    vec4 _624;
                    if (_476)
                    {
                        _624 = cloudWays;
                    }
                    else
                    {
                        _624 = cloudMoreWays;
                    }
                    vec2 _630;
                    if (_486)
                    {
                        _630 = _624.xy;
                    }
                    else
                    {
                        _630 = _624.zw;
                    }
                    vec2 _640 = cloudMaps[_235].xy + (vec2(dot(_616, _630) * cloudMaps[_235].w, dot(_616, vec2(-_630.y, _630.x))) * cloudMaps[_235].z);
                    vec4 _169 = textureLod(cloudMap, _640, 0.0);
                    float _677;
                    do
                    {
                        if (_520)
                        {
                            _677 = 1.0;
                            break;
                        }
                        float _654 = _640.x;
                        float _656 = _640.y;
                        _677 = 1.0 - ((_519 * 0.800000011920928955078125) * (0.5 - (0.5 * sin((295.309722900390625 * _656) + (1.7000000476837158203125 * (sin(6.283185482025146484375 * ((7.0 * _654) + (3.0 * _656))) + (0.60000002384185791015625 * sin(6.283185482025146484375 * ((17.0 * _654) - (5.0 * _656))))))))));
                        break;
                    } while(false);
                    vec2 _681 = (_399 - _613) + _615;
                    vec4 _689;
                    if (_476)
                    {
                        _689 = cloudWays;
                    }
                    else
                    {
                        _689 = cloudMoreWays;
                    }
                    vec2 _695;
                    if (_486)
                    {
                        _695 = _689.xy;
                    }
                    else
                    {
                        _695 = _689.zw;
                    }
                    vec2 _705 = cloudMaps[_235].xy + (vec2(dot(_681, _695) * cloudMaps[_235].w, dot(_681, vec2(-_695.y, _695.x))) * cloudMaps[_235].z);
                    vec4 _168 = textureLod(cloudMap, _705, 0.0);
                    float _742;
                    do
                    {
                        if (_520)
                        {
                            _742 = 1.0;
                            break;
                        }
                        float _719 = _705.x;
                        float _721 = _705.y;
                        _742 = 1.0 - ((_519 * 0.800000011920928955078125) * (0.5 - (0.5 * sin((295.309722900390625 * _721) + (1.7000000476837158203125 * (sin(6.283185482025146484375 * ((7.0 * _719) + (3.0 * _721))) + (0.60000002384185791015625 * sin(6.283185482025146484375 * ((17.0 * _719) - (5.0 * _721))))))))));
                        break;
                    } while(false);
                    _746 = ((((clamp((_171[_509] - 4.0) + _459, 0.0, 1.0) * _546) + (clamp((_170[_509] - 4.0) + _459, 0.0, 1.0) * _610)) + (clamp((_169[_509] - 4.0) + _459, 0.0, 1.0) * _677)) + (clamp((_168[_509] - 4.0) + _459, 0.0, 1.0) * _742)) * 0.25;
                }
                else
                {
                    _746 = 0.0;
                }
                float _891;
                if (_424 > 0.0)
                {
                    vec4 _765;
                    if (_235 < 2)
                    {
                        _765 = cloudWays;
                    }
                    else
                    {
                        _765 = cloudMoreWays;
                    }
                    vec2 _773;
                    if ((_235 - 2 * (_235 / 2)) == 0)
                    {
                        _773 = _765.xy;
                    }
                    else
                    {
                        _773 = _765.zw;
                    }
                    vec3 _789 = vec3(vec2(cloudSuns[_455 + 5].w, cloudSuns[_455 + 6].w) + (vec2(dot(_399, _773) * cloudMaps[_235].w, dot(_399, vec2(-_773.y, _773.x))) * (cloudMaps[_235].z * 0.125)), 0.0);
                    vec3 _792 = fract((_789 * 12.0) + vec3(0.4000000059604644775390625));
                    float _794 = _792.z * 64.0;
                    float _796 = min(floor(_794), 63.0);
                    vec4 _810 = textureLod(cloudNoise, (((vec2(_796 - 8.0 * trunc(_796 / 8.0), floor(_796 * 0.125)) * 66.0) + vec2(1.0)) + (_792.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _819 = fract((_789 * 3.0) + vec3(0.2700000107288360595703125));
                    float _821 = _819.z * 64.0;
                    float _823 = min(floor(_821), 63.0);
                    vec4 _837 = textureLod(cloudNoise, (((vec2(_823 - 8.0 * trunc(_823 / 8.0), floor(_823 * 0.125)) * 66.0) + vec2(1.0)) + (_819.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _847 = fract(_789 + vec3(0.61000001430511474609375));
                    float _849 = _847.z * 64.0;
                    float _851 = min(floor(_849), 63.0);
                    vec4 _865 = textureLod(cloudNoise, (((vec2(_851 - 8.0 * trunc(_851 / 8.0), floor(_851 * 0.125)) * 66.0) + vec2(1.0)) + (_847.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _879 = max(cloudSuns[_455 + 4].w, 0.00999999977648258209228515625);
                    _891 = mix(_746, smoothstep(-_879, _879, ((cloudSuns[_455 + 3].w + _459) - 0.5) + ((((((mix(_810.xy, _810.zw, vec2(_794 - _796)).x + (mix(_837.xy, _837.zw, vec2(_821 - _823)).x * 0.800000011920928955078125)) + (mix(_865.xy, _865.zw, vec2(_849 - _851)).x * 0.60000002384185791015625)) * 0.4166666567325592041015625) - 0.5) * _879) * 3.0)), _424);
                }
                else
                {
                    _891 = _746;
                }
                vec4 _907;
                if (_235 < 2)
                {
                    _907 = cloudWays;
                }
                else
                {
                    _907 = cloudMoreWays;
                }
                vec2 _915;
                if ((_235 - 2 * (_235 / 2)) == 0)
                {
                    _915 = _907.xy;
                }
                else
                {
                    _915 = _907.zw;
                }
                vec3 _934 = fract((vec3(vec2(cloudSuns[_455 + 5].w, cloudSuns[_455 + 6].w) + (vec2(dot(_399, _915) * cloudMaps[_235].w, dot(_399, vec2(-_915.y, _915.x))) * (cloudMaps[_235].z * 0.125)), 0.0) * 39.0) + vec3(0.310000002384185791015625));
                float _936 = _934.z * 64.0;
                float _938 = min(floor(_936), 63.0);
                vec4 _952 = textureLod(cloudNoise, (((vec2(_938 - 8.0 * trunc(_938 / 8.0), floor(_938 * 0.125)) * 66.0) + vec2(1.0)) + (_934.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _966 = clamp(_891 + ((((mix(_952.xy, _952.zw, vec2(_936 - _938)).x - 0.5) * 2.400000095367431640625) * _891) * (1.0 - _891)), 0.0, 1.0);
                break;
            } while(false);
            if (_378 > _374)
            {
                bool _971 = _378 > (_374 + _397);
                float _1005;
                if (_971)
                {
                    float _977 = _399.x;
                    float _981 = _399.y;
                    vec4 _987 = sin(((cloudWeather[0] * _977) + (cloudWeather[1] * _981)) + cloudWeather[2]);
                    _1005 = dot(_987, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _977) + (cloudWeather[4] * _981)) + cloudWeather[5]) + (_987.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125));
                }
                else
                {
                    _1005 = _372;
                }
                float _1009 = _378 + max(4.0, _397 * 2.0);
                vec2 _1010 = _398 * _1009;
                float _1013 = _1010.x;
                float _1017 = _1010.y;
                vec4 _1023 = sin(((cloudWeather[0] * _1013) + (cloudWeather[1] * _1017)) + cloudWeather[2]);
                _375 = _1009;
                _369 = _971 ? _378 : _374;
                _373 = dot(_1023, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _1013) + (cloudWeather[4] * _1017)) + cloudWeather[5]) + (_1023.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125));
                _371 = _1005;
            }
            else
            {
                _375 = _374;
                _369 = _368;
                _373 = _372;
                _371 = _370;
            }
            bool _1045 = _235 == 0;
            bool _1051;
            if (_1045)
            {
                _1051 = cloudTowers.z > 0.0;
            }
            else
            {
                _1051 = false;
            }
            vec2 _1144;
            vec2 _1145;
            float _1146;
            float _1147;
            float _1148;
            vec2 _1149;
            float _1150;
            if (_1051)
            {
                vec2 _1061 = floor(cloudTowersAt.xy + (_399 * cloudTowers.y));
                vec4 _1072 = fract((roundEven(fract(_1061 * vec2(0.015625)) * 64.0) + vec2(cloudTowers.w)).xyxy * vec4(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125, 0.109899997711181640625));
                vec4 _1077 = _1072 + vec4(dot(_1072, _1072.wzxy + vec4(33.3300018310546875)));
                vec4 _1083 = fract((_1077.xxyz + _1077.yzzw) * _1077.zywx);
                vec4 _1085 = fract(_1083 * vec4(61.700000762939453125, 83.3000030517578125, 47.90000152587890625, 71.09999847412109375));
                float _1087 = mix(0.5, 0.7200000286102294921875, _1083.x);
                vec2 _1092 = vec2(0.5) + ((_1083.yz - vec2(0.5)) * (1.0 - _1087));
                float _1099 = _1085.z * 6.283185482025146484375;
                vec2 _1106 = ((_1061 + _1092) - cloudTowersAt.xy) / vec2(cloudTowers.y);
                _1144 = _1061;
                _1145 = _1092;
                _1146 = _1087;
                _1147 = mix(0.60000002384185791015625, 1.0, _1085.x);
                _1148 = floor(_1085.y * 3.999000072479248046875);
                _1149 = vec2(cos(_1099), sin(_1099));
                _1150 = min((((cloudTowers.z * 1.2999999523162841796875) - _1083.w) + ((clamp(textureLod(cloudMap, cloudMaps[0].xy + (vec2(dot(_1106, cloudWays.xy) * cloudMaps[0].w, dot(_1106, vec2(-cloudWays.y, cloudWays.x))) * cloudMaps[0].z), 0.0).x - 4.0, 0.0, 1.0) - 0.5) * 0.300000011920928955078125)) * 3.0, 1.0);
            }
            else
            {
                _1144 = vec2(0.0);
                _1145 = vec2(0.0);
                _1146 = 1.0;
                _1147 = 1.0;
                _1148 = 0.0;
                _1149 = vec2(0.0);
                _1150 = -1.0;
            }
            vec3 _1151 = _185 * _378;
            float _1154 = cloudRadius + cloudHeight;
            float _1158 = _378 * (((2.0 * _1154) * _203) + _378);
            float _1165 = cloudHeight + (_1158 / (sqrt(max((_1154 * _1154) + _1158, 0.0)) + _1154));
            float _1513;
            do
            {
                float _1170 = _1165 - cloudSpans[_235].x;
                float _1176;
                if (_1045)
                {
                    _1176 = cloudTowers.x;
                }
                else
                {
                    _1176 = 1.0;
                }
                float _1178 = _1170 / (cloudSpans[_235].y * _1176);
                bool _1185;
                if (_1178 > 0.0)
                {
                    _1185 = _1165 >= (cloudSpans[_235].x + cloudSpans[_235].y);
                }
                else
                {
                    _1185 = true;
                }
                if (_1185)
                {
                    _1513 = 0.0;
                    break;
                }
                float _1188 = smoothstep(70.0, 260.0, _378);
                bool _1193;
                if (_1188 > 0.0)
                {
                    _1193 = _1178 < 1.0;
                }
                else
                {
                    _1193 = false;
                }
                float _1221;
                if (_1193)
                {
                    float _1197 = mix(0.4000000059604644775390625, 1.0, _966);
                    float _1206 = ((_966 * 0.949999988079071044921875) * clamp(_1178 * 9.0, 0.0, 1.0)) * clamp((_1197 - _1178) / (_1197 * 0.550000011920928955078125), 0.0, 1.0);
                    float _1207 = _1206 * 0.5;
                    _1221 = mix(min((-log(1.0 - (0.9900000095367431640625 * _1206))) / max((cloudSpans[_235].y * cloudSpans[_235].z) * 0.5, 0.001000000047497451305389404296875), _1207), _1207, pow(_1206, 8.0));
                }
                else
                {
                    _1221 = 0.0;
                }
                if (_1188 >= 1.0)
                {
                    _1513 = _1221;
                    break;
                }
                float _1330;
                float _1331;
                if (_1178 < 1.0)
                {
                    vec2 _1228 = _1151.xz;
                    int _1229 = _235 * 8;
                    vec4 _1245;
                    if (_235 < 2)
                    {
                        _1245 = cloudWays;
                    }
                    else
                    {
                        _1245 = cloudMoreWays;
                    }
                    vec2 _1253;
                    if ((_235 - 2 * (_235 / 2)) == 0)
                    {
                        _1253 = _1245.xy;
                    }
                    else
                    {
                        _1253 = _1245.zw;
                    }
                    vec2 _1267 = cloudMaps[_235].xy + (vec2(dot(_1228, _1253) * cloudMaps[_235].w, dot(_1228, vec2(-_1253.y, _1253.x))) * cloudMaps[_235].z);
                    vec4 _167 = textureLod(cloudMap, _1267, 0.0);
                    float _1309;
                    do
                    {
                        int _1280 = _1229 + 7;
                        if (cloudSuns[_1280].w <= 0.0)
                        {
                            _1309 = 1.0;
                            break;
                        }
                        float _1286 = _1267.x;
                        float _1288 = _1267.y;
                        _1309 = 1.0 - ((cloudSuns[_1280].w * 0.800000011920928955078125) * (0.5 - (0.5 * sin((295.309722900390625 * _1288) + (1.7000000476837158203125 * (sin(6.283185482025146484375 * ((7.0 * _1286) + (3.0 * _1288))) + (0.60000002384185791015625 * sin(6.283185482025146484375 * ((17.0 * _1286) - (5.0 * _1288))))))))));
                        break;
                    } while(false);
                    float _1310 = clamp((_167[uint(_235)] - 4.0) + (mix(_371, _373, (_378 - _369) / (_375 - _369)) * cloudSuns[_1229 + 1].w), 0.0, 1.0) * _1309;
                    float _1311 = mix(0.25, 1.0, _1310);
                    float _1317 = clamp(((_1310 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_1229].w, 0.0, 1.0);
                    _1330 = smoothstep(0.0, 0.449999988079071044921875, _1317);
                    _1331 = (_1317 * clamp((_1178 - (0.100000001490116119384765625 * (1.0 - _1310))) * 9.0, 0.0, 1.0)) * clamp((_1311 - _1178) / (_1311 * 0.550000011920928955078125), 0.0, 1.0);
                }
                else
                {
                    _1330 = 1.0;
                    _1331 = 0.0;
                }
                float _1414;
                if (_1150 > 0.0)
                {
                    float _1413;
                    do
                    {
                        vec2 _1350 = (((cloudTowersAt.xy + (_1151.xz * cloudTowers.y)) - _1144) - _1145) / vec2(_1146);
                        float _1351 = _1350.x;
                        float _1354 = _1350.y;
                        vec3 _1364 = vec3((_1351 * _1149.x) - (_1354 * _1149.y), (_1351 * _1149.y) + (_1354 * _1149.x), ((_1170 / cloudSpans[_235].y) / _1147) - 0.5) + vec3(0.5);
                        bool _1372;
                        if (!any(lessThan(_1364, vec3(0.0))))
                        {
                            _1372 = any(greaterThanEqual(_1364, vec3(1.0)));
                        }
                        else
                        {
                            _1372 = true;
                        }
                        if (_1372)
                        {
                            _1413 = -1.0;
                            break;
                        }
                        float _1378 = max((_1364.z * 64.0) - 0.5, 0.0);
                        float _1383 = floor(_1378) + (floor(_1148 * 0.5) * 64.0);
                        vec4 _1397 = textureLod(towerShapes, (((vec2(_1383 - 16.0 * trunc(_1383 / 16.0), floor(_1383 * 0.0625)) * 66.0) + vec2(1.0)) + (_1364.xy * 64.0)) * vec2(0.000946969725191593170166015625, 0.00189393945038318634033203125), 0.0);
                        vec2 _1405;
                        if ((_1148 - 2.0 * trunc(_1148 / 2.0)) < 0.5)
                        {
                            _1405 = _1397.xy;
                        }
                        else
                        {
                            _1405 = _1397.zw;
                        }
                        _1413 = (mix(_1405.x, _1405.y, fract(_1378)) - 1.0) + (_1150 * 0.5);
                        break;
                    } while(false);
                    _1414 = _1413;
                }
                else
                {
                    _1414 = -1.0;
                }
                bool _1419;
                if (_1331 <= 0.0199999995529651641845703125)
                {
                    _1419 = _1414 <= (-0.119999997317790985107421875);
                }
                else
                {
                    _1419 = false;
                }
                if (_1419)
                {
                    _1513 = _1221 * _1188;
                    break;
                }
                vec2 _1423 = _1151.xz;
                vec4 _1432;
                if (_235 < 2)
                {
                    _1432 = cloudWays;
                }
                else
                {
                    _1432 = cloudMoreWays;
                }
                vec2 _1440;
                if ((_235 - 2 * (_235 / 2)) == 0)
                {
                    _1440 = _1432.xy;
                }
                else
                {
                    _1440 = _1432.zw;
                }
                vec3 _1454 = vec3(dot(_1423, _1440) * cloudMaps[_235].w, dot(_1423, vec2(-_1440.y, _1440.x)), _1170) * cloudShapes[_235].w;
                vec3 _1462 = fract(cloudShapes[_235].xyz + vec3(dot(_1454, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_1454, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_1454, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375))));
                float _1464 = _1462.z * 64.0;
                float _1466 = min(floor(_1464), 63.0);
                vec4 _1480 = textureLod(cloudNoise, (((vec2(_1466 - 8.0 * trunc(_1466 / 8.0), floor(_1466 * 0.125)) * 66.0) + vec2(1.0)) + (_1462.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec2 _1485 = mix(_1480.xy, _1480.zw, vec2(_1464 - _1466));
                float _1497;
                if (_1331 > 0.0199999995529651641845703125)
                {
                    _1497 = clamp(((_1485.x - 1.0) + _1331) / max(_1331, 0.3499999940395355224609375), 0.0, 1.0) * _1330;
                }
                else
                {
                    _1497 = 0.0;
                }
                _1513 = mix(max(_1497, clamp((_1414 + ((((_1485.y * 0.449999988079071044921875) + (_1485.x * 0.550000011920928955078125)) - 0.5) * 0.23999999463558197021484375)) * 4.0, 0.0, 1.0) * clamp(_1178 * 9.0, 0.0, 1.0)), _1221, _1188);
                break;
            } while(false);
            if (_1513 <= 0.0)
            {
                _362 = _361;
                _365 = _364;
                _367 = 0.0;
                _377 = _376;
                _379 = _378 + (_397 * 1.60000002384185791015625);
                continue;
            }
            float _1525 = (_366 > 0.0) ? _366 : 1.0;
            float _1528 = (_397 * _1525) * mix(1.0, 1.0, _376);
            float _1536 = exp(((-(_1513 * smoothstep(0.0, cloudSuns[2].w + 9.9999997473787516355514526367188e-06, _378))) * cloudSpans[_235].z) * _1528);
            float _1538 = _376 * (1.0 - _1536);
            float _1551;
            if (_361.x > 0.0)
            {
                _1551 = _361.x;
            }
            else
            {
                _1551 = max(_378, 9.9999997473787516355514526367188e-05);
            }
            float _1552 = _378 + _1528;
            float _1559;
            if ((_1538 * _192) > 0.00999999977648258209228515625)
            {
                _1559 = _1552;
            }
            else
            {
                _1559 = _361.y;
            }
            _362 = vec2(_1551, _1559);
            _365 = _364 + (vec2(_378 + (_1528 * 0.5), 1.0) * _1538);
            _367 = min(_1525 * 1.60000002384185791015625, 1.0);
            _377 = _376 * _1536;
            _379 = _1552;
        }
        float _1572;
        vec2 _1573;
        if (_364.y > 0.0)
        {
            _1572 = _192 * _376;
            _1573 = _196 + ((vec2(_364.x / _364.y, 1.0) * _364.y) * _192);
        }
        else
        {
            _1572 = _192;
            _1573 = _196;
        }
        _193 = _1572;
        _195 = _361;
        _197 = _1573;
    }
    float _1581;
    if (_196.y > 0.001000000047497451305389404296875)
    {
        _1581 = _196.x / _196.y;
    }
    else
    {
        _1581 = 0.0;
    }
    finalColor = vec4(_1581, min(_194.x, _1581), max(_194.y, _1581), 1.0);
}
