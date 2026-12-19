// Made from cloud_kept.frag.hlsl by tools/build_shaders.py; edit that file instead. abeb946000347489
float _121;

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

uniform sampler2D cloudMap;
uniform sampler2D cloudNoise;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _152 = (pass_TEXCOORD0 * 2.0) - vec2(1.0);
    float _153 = _152.x;
    vec2 _164;
    if (abs(_153) > 1.0)
    {
        _164 = vec2(((_153 < 0.0) ? (-2.0) : 2.0) - _153, -_152.y);
    }
    else
    {
        _164 = _152;
    }
    vec2 _176;
    if (abs(_164.y) > 1.0)
    {
        _176 = vec2(-_164.x, ((_164.y < 0.0) ? (-2.0) : 2.0) - _164.y);
    }
    else
    {
        _176 = _164;
    }
    float _182 = (1.0 - abs(_176.x)) - abs(_176.y);
    vec3 _183 = vec3(_176.x, _182, _176.y);
    vec3 _197;
    if (_182 < 0.0)
    {
        vec2 _195 = (vec2(1.0) - abs(_176.yx)) * vec2((_176.x < 0.0) ? (-1.0) : 1.0, (_176.y < 0.0) ? (-1.0) : 1.0);
        _197 = vec3(_195.x, _183.y, _195.y);
    }
    else
    {
        _197 = _183;
    }
    vec3 _198 = normalize(_197);
    float _199 = _198.y;
    float _205 = float(int(sign(_199))) * pow(abs(_199), 1.66666662693023681640625);
    float _213 = sqrt(max(1.0 - (_205 * _205), 0.0)) / max(length(_198.xz), 9.9999997473787516355514526367188e-06);
    vec3 _218 = vec3(_198.x * _213, _205, _198.z * _213);
    float _221 = dot(_218, sunDirection);
    vec3 _254 = mix(vec3(0.074603877961635589599609375 / pow(max(1.0625 - ((-0.5) * _221), 9.9999997473787516355514526367188e-05), 1.5), 0.078431554138660430908203125 / pow(max(1.014400005340576171875 - ((-0.23999999463558197021484375) * _221), 9.9999997473787516355514526367188e-05), 1.5), 0.07929098606109619140625 / pow(max(1.00360000133514404296875 - ((-0.119999997317790985107421875) * _221), 9.9999997473787516355514526367188e-05), 1.5)), vec3(0.02864788472652435302734375 / pow(max(1.6400001049041748046875 - (1.60000002384185791015625 * _221), 9.9999997473787516355514526367188e-05), 1.5), 0.06684507429599761962890625 / pow(max(1.15999996662139892578125 - (0.800000011920928955078125 * _221), 9.9999997473787516355514526367188e-05), 1.5), 0.07639436423778533935546875 / pow(max(1.03999996185302734375 - (0.4000000059604644775390625 * _221), 9.9999997473787516355514526367188e-05), 1.5)), vec3(0.60000002384185791015625));
    vec4 _263;
    _263 = vec4(0.0);
    float _257;
    float _260;
    float _262;
    vec4 _264;
    float _256;
    float _259;
    float _261 = 1.0;
    int _265 = 0;
    for (; _265 < 4; _256 = _257, _259 = _260, _261 = _262, _263 = _264, _265++)
    {
        int _290 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
        bool _291 = _205 < 0.0;
        bool _295;
        if (_291)
        {
            _295 = _265 < _290;
        }
        else
        {
            _295 = false;
        }
        int _301;
        if (_295)
        {
            _301 = (_290 - 1) - _265;
        }
        else
        {
            _301 = _265;
        }
        bool _310;
        if (_301 < cloudCount)
        {
            _310 = cloudSpans[_301].z <= 0.0;
        }
        else
        {
            _310 = true;
        }
        bool _315;
        if (!_310)
        {
            _315 = _261 < 0.00999999977648258209228515625;
        }
        else
        {
            _315 = true;
        }
        bool _397;
        if (!_315)
        {
            float _323 = cloudSpans[_301].x + cloudSpans[_301].y;
            float _393;
            float _394;
            bool _395;
            do
            {
                float _329 = (cloudRadius + cloudHeight) * _205;
                float _332 = 2.0 * cloudRadius;
                float _334 = (cloudHeight - _323) * ((cloudHeight + _323) + _332);
                float _338 = (cloudHeight - cloudSpans[_301].x) * ((cloudHeight + cloudSpans[_301].x) + _332);
                float _339 = _329 * _329;
                float _343 = _339 - _334;
                float _344 = _339 - _338;
                if (_343 <= 0.0)
                {
                    _393 = 0.0;
                    _394 = 0.0;
                    _395 = false;
                    break;
                }
                if (cloudHeight < cloudSpans[_301].x)
                {
                    bool _354;
                    if (_291)
                    {
                        _354 = (_339 - (cloudHeight * (cloudHeight + _332))) > 0.0;
                    }
                    else
                    {
                        _354 = false;
                    }
                    if (_354)
                    {
                        _393 = 0.0;
                        _394 = 0.0;
                        _395 = false;
                        break;
                    }
                    _393 = (-_334) / (sqrt(_343) + _329);
                    _394 = (-_338) / (sqrt(_344) + _329);
                    _395 = true;
                    break;
                }
                bool _365 = cloudHeight > _323;
                bool _369;
                if (_365)
                {
                    _369 = _205 >= 0.0;
                }
                else
                {
                    _369 = false;
                }
                if (_369)
                {
                    _393 = 0.0;
                    _394 = 0.0;
                    _395 = false;
                    break;
                }
                float _378;
                if (_365)
                {
                    _378 = _334 / (sqrt(_343) - _329);
                }
                else
                {
                    _378 = 0.0;
                }
                bool _382;
                if (_291)
                {
                    _382 = _344 > 0.0;
                }
                else
                {
                    _382 = false;
                }
                float _391;
                if (_382)
                {
                    _391 = _338 / (sqrt(_344) - _329);
                }
                else
                {
                    _391 = sqrt(_343) - _329;
                }
                _393 = _391;
                _394 = _378;
                _395 = _391 > _378;
                break;
            } while(false);
            _257 = _393;
            _260 = _394;
            _397 = !_395;
        }
        else
        {
            _257 = _256;
            _260 = _259;
            _397 = true;
        }
        if (_397)
        {
            _262 = _261;
            _264 = _263;
            continue;
        }
        float _404 = min(cloudSpans[_301].y * 0.0333333350718021392822265625, 0.02500000037252902984619140625);
        float _416 = max(0.0041666668839752674102783203125, min((1.0 + log(max((_257 * 0.0199999995529651641845703125) / _404, 1.0))) * 0.00244140625, log(_257 / max(_260, 0.001000000047497451305389404296875)) * 0.00244140625));
        float _418 = (_257 - _260) * 0.100000001490116119384765625;
        float _426 = _260 + (min(min(max(_404, _260 * _416), max(_260 * 0.300000011920928955078125, 0.011999999172985553741455078125)), _418) * 0.800000011920928955078125);
        float _429 = cloudRadius + cloudHeight;
        float _436 = clamp(((_429 * sunDirection.y) + (_260 * _221)) / _429, -1.0, 1.0);
        float _445 = (((float(int(sign(_436))) * pow(abs(_436), 0.3333333432674407958984375)) * 0.5) + 0.5) * 7.0;
        int _447 = min(int(_445), 6);
        int _448 = _301 * 8;
        int _449 = _448 + _447;
        vec3 _460 = mix(cloudSuns[_449].xyz, cloudSuns[_449 + 1].xyz, vec3(_445 - float(_447)));
        vec2 _462;
        vec3 _465;
        float _471;
        _462 = vec2(0.0);
        _465 = vec3(0.0);
        _471 = 1.0;
        vec2 _463;
        vec3 _466;
        float _468;
        float _470;
        float _472;
        float _474;
        float _467 = _260;
        float _469 = 0.0;
        float _473 = _426;
        int _475 = 0;
        for (; _475 < 320; _462 = _463, _465 = _466, _467 = _468, _469 = _470, _471 = _472, _473 = _474, _475++)
        {
            bool _484;
            if (_473 < _257)
            {
                _484 = _471 < 0.00999999977648258209228515625;
            }
            else
            {
                _484 = true;
            }
            if (_484)
            {
                break;
            }
            vec4 _507;
            float _508;
            float _510;
            float _492 = min(min(max(_404, _473 * _416), max(_473 * 0.300000011920928955078125, 0.011999999172985553741455078125)), _418);
            vec3 _493 = _218 * _473;
            float _495 = (2.0 * _429) * _205;
            float _497 = _473 * (_495 + _473);
            float _498 = _429 * _429;
            float _752;
            do
            {
                _507 = cloudSpans[_301];
                _508 = _507.x;
                float _509 = (cloudHeight + (_497 / (sqrt(max(_498 + _497, 0.0)) + _429))) - _508;
                _510 = _507.y;
                float _511 = _509 / _510;
                bool _516;
                if (_511 > 0.0)
                {
                    _516 = _511 >= 1.0;
                }
                else
                {
                    _516 = true;
                }
                if (_516)
                {
                    _752 = 0.0;
                    break;
                }
                vec2 _519 = _493.xz;
                bool _525 = _301 < 2;
                vec4 _533;
                if (_525)
                {
                    _533 = cloudWays;
                }
                else
                {
                    _533 = cloudMoreWays;
                }
                bool _535 = (_301 - 2 * (_301 / 2)) == 0;
                vec2 _541;
                if (_535)
                {
                    _541 = _533.xy;
                }
                else
                {
                    _541 = _533.zw;
                }
                vec4 _149 = textureLod(cloudMap, cloudMaps[_301].xy + (vec2(dot(_519, _541) * cloudMaps[_301].w, dot(_519, vec2(-_541.y, _541.x))) * cloudMaps[_301].z), 0.0);
                float _564 = _493.x;
                float _568 = _493.z;
                vec4 _574 = sin(((cloudWeather[0] * _564) + (cloudWeather[1] * _568)) + cloudWeather[2]);
                float _597 = clamp((_149[uint(_301)] - 4.0) + ((dot(_574, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _564) + (cloudWeather[4] * _568)) + cloudWeather[5]) + (_574.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_448 + 1].w), 0.0, 1.0);
                float _598 = mix(0.25, 1.0, _597);
                float _612 = (clamp(((_597 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_448].w, 0.0, 1.0) * clamp(_511 * 9.0, 0.0, 1.0)) * clamp((_598 - _511) / (_598 * 0.550000011920928955078125), 0.0, 1.0);
                if (_612 <= 0.0199999995529651641845703125)
                {
                    _752 = 0.0;
                    break;
                }
                vec4 _625;
                if (_525)
                {
                    _625 = cloudWays;
                }
                else
                {
                    _625 = cloudMoreWays;
                }
                vec2 _631;
                if (_535)
                {
                    _631 = _625.xy;
                }
                else
                {
                    _631 = _625.zw;
                }
                vec3 _643 = cloudShapes[_301].xyz + (vec3(dot(_519, _631) * cloudMaps[_301].w, dot(_519, vec2(-_631.y, _631.x)), _509) * cloudShapes[_301].w);
                vec3 _646 = fract(_643);
                float _648 = _646.z * 64.0;
                float _650 = min(floor(_648), 63.0);
                vec4 _664 = textureLod(cloudNoise, (((vec2(_650 - 8.0 * trunc(_650 / 8.0), floor(_650 * 0.125)) * 66.0) + vec2(1.0)) + (_646.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                float _676 = clamp(((mix(mix(_664.xy, _664.zw, vec2(_648 - _650)).x, 0.5, clamp(_473 * 0.0041666668839752674102783203125, 0.0, 1.0)) - 1.0) + _612) / max(_612, 0.0500000007450580596923828125), 0.0, 1.0);
                float _751;
                if (_676 > 0.0)
                {
                    vec3 _685 = _643 * 5.0;
                    vec3 _686 = fract(_685);
                    float _688 = _686.z * 64.0;
                    float _690 = min(floor(_688), 63.0);
                    vec4 _704 = textureLod(cloudNoise, (((vec2(_690 - 8.0 * trunc(_690 / 8.0), floor(_690 * 0.125)) * 66.0) + vec2(1.0)) + (_686.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _714 = fract((_685 * 3.0) + vec3(0.37000000476837158203125));
                    float _716 = _714.z * 64.0;
                    float _718 = min(floor(_716), 63.0);
                    vec4 _732 = textureLod(cloudNoise, (((vec2(_718 - 8.0 * trunc(_718 / 8.0), floor(_718 * 0.125)) * 66.0) + vec2(1.0)) + (_714.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _740 = (mix(_704.xy, _704.zw, vec2(_688 - _690)).y * 0.699999988079071044921875) + (mix(_732.xy, _732.zw, vec2(_716 - _718)).y * 0.300000011920928955078125);
                    float _746 = (mix(1.0 - _740, _740, clamp(_511 * 5.0, 0.0, 1.0)) * (_507.w * clamp(2.0 - (_473 * 0.066666670143604278564453125), 0.0, 1.0))) * 0.699999988079071044921875;
                    _751 = clamp((_676 - _746) / (1.0 - _746), 0.0, 1.0);
                }
                else
                {
                    _751 = _676;
                }
                _752 = _751;
                break;
            } while(false);
            if (_752 <= 0.0)
            {
                _463 = _462;
                _466 = _465;
                _468 = _473;
                _470 = 0.0;
                _472 = _471;
                _474 = _473 + (_492 * 1.60000002384185791015625);
                continue;
            }
            float _764 = clamp(min(_492 / _404, cloudSpans[_301].z * _492) - 1.0, 0.0, 1.0);
            bool _769;
            if (_469 <= 0.0)
            {
                _769 = _764 > 0.0;
            }
            else
            {
                _769 = false;
            }
            float _1294;
            float _1295;
            if (_769)
            {
                float _776;
                _776 = _473;
                float _774;
                float _777;
                float _773 = _467;
                int _778 = 0;
                for (; _778 < 4; _773 = _774, _776 = _777, _778++)
                {
                    float _783 = _773 + _776;
                    float _784 = _783 * 0.5;
                    vec3 _785 = _218 * _784;
                    float _787 = _784 * (_495 + _784);
                    float _1038;
                    do
                    {
                        float _796 = (cloudHeight + (_787 / (sqrt(max(_498 + _787, 0.0)) + _429))) - _508;
                        float _797 = _796 / _510;
                        bool _802;
                        if (_797 > 0.0)
                        {
                            _802 = _797 >= 1.0;
                        }
                        else
                        {
                            _802 = true;
                        }
                        if (_802)
                        {
                            _1038 = 0.0;
                            break;
                        }
                        vec2 _805 = _785.xz;
                        bool _811 = _301 < 2;
                        vec4 _819;
                        if (_811)
                        {
                            _819 = cloudWays;
                        }
                        else
                        {
                            _819 = cloudMoreWays;
                        }
                        bool _821 = (_301 - 2 * (_301 / 2)) == 0;
                        vec2 _827;
                        if (_821)
                        {
                            _827 = _819.xy;
                        }
                        else
                        {
                            _827 = _819.zw;
                        }
                        vec4 _148 = textureLod(cloudMap, cloudMaps[_301].xy + (vec2(dot(_805, _827) * cloudMaps[_301].w, dot(_805, vec2(-_827.y, _827.x))) * cloudMaps[_301].z), 0.0);
                        float _850 = _785.x;
                        float _854 = _785.z;
                        vec4 _860 = sin(((cloudWeather[0] * _850) + (cloudWeather[1] * _854)) + cloudWeather[2]);
                        float _883 = clamp((_148[uint(_301)] - 4.0) + ((dot(_860, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _850) + (cloudWeather[4] * _854)) + cloudWeather[5]) + (_860.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_448 + 1].w), 0.0, 1.0);
                        float _884 = mix(0.25, 1.0, _883);
                        float _898 = (clamp(((_883 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_448].w, 0.0, 1.0) * clamp(_797 * 9.0, 0.0, 1.0)) * clamp((_884 - _797) / (_884 * 0.550000011920928955078125), 0.0, 1.0);
                        if (_898 <= 0.0199999995529651641845703125)
                        {
                            _1038 = 0.0;
                            break;
                        }
                        vec4 _911;
                        if (_811)
                        {
                            _911 = cloudWays;
                        }
                        else
                        {
                            _911 = cloudMoreWays;
                        }
                        vec2 _917;
                        if (_821)
                        {
                            _917 = _911.xy;
                        }
                        else
                        {
                            _917 = _911.zw;
                        }
                        vec3 _929 = cloudShapes[_301].xyz + (vec3(dot(_805, _917) * cloudMaps[_301].w, dot(_805, vec2(-_917.y, _917.x)), _796) * cloudShapes[_301].w);
                        vec3 _932 = fract(_929);
                        float _934 = _932.z * 64.0;
                        float _936 = min(floor(_934), 63.0);
                        vec4 _950 = textureLod(cloudNoise, (((vec2(_936 - 8.0 * trunc(_936 / 8.0), floor(_936 * 0.125)) * 66.0) + vec2(1.0)) + (_932.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        float _962 = clamp(((mix(mix(_950.xy, _950.zw, vec2(_934 - _936)).x, 0.5, clamp(_783 * 0.00208333344198763370513916015625, 0.0, 1.0)) - 1.0) + _898) / max(_898, 0.0500000007450580596923828125), 0.0, 1.0);
                        float _1037;
                        if (_962 > 0.0)
                        {
                            vec3 _971 = _929 * 5.0;
                            vec3 _972 = fract(_971);
                            float _974 = _972.z * 64.0;
                            float _976 = min(floor(_974), 63.0);
                            vec4 _990 = textureLod(cloudNoise, (((vec2(_976 - 8.0 * trunc(_976 / 8.0), floor(_976 * 0.125)) * 66.0) + vec2(1.0)) + (_972.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                            vec3 _1000 = fract((_971 * 3.0) + vec3(0.37000000476837158203125));
                            float _1002 = _1000.z * 64.0;
                            float _1004 = min(floor(_1002), 63.0);
                            vec4 _1018 = textureLod(cloudNoise, (((vec2(_1004 - 8.0 * trunc(_1004 / 8.0), floor(_1004 * 0.125)) * 66.0) + vec2(1.0)) + (_1000.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                            float _1026 = (mix(_990.xy, _990.zw, vec2(_974 - _976)).y * 0.699999988079071044921875) + (mix(_1018.xy, _1018.zw, vec2(_1002 - _1004)).y * 0.300000011920928955078125);
                            float _1032 = (mix(1.0 - _1026, _1026, clamp(_797 * 5.0, 0.0, 1.0)) * (_507.w * clamp(2.0 - (_783 * 0.0333333350718021392822265625), 0.0, 1.0))) * 0.699999988079071044921875;
                            _1037 = clamp((_962 - _1032) / (1.0 - _1032), 0.0, 1.0);
                        }
                        else
                        {
                            _1037 = _962;
                        }
                        _1038 = _1037;
                        break;
                    } while(false);
                    bool _1039 = _1038 > 0.0;
                    _774 = _1039 ? _773 : _784;
                    _777 = _1039 ? _784 : _776;
                }
                vec3 _1040 = _218 * _776;
                float _1042 = _776 * (_495 + _776);
                float _1293;
                do
                {
                    float _1051 = (cloudHeight + (_1042 / (sqrt(max(_498 + _1042, 0.0)) + _429))) - _508;
                    float _1052 = _1051 / _510;
                    bool _1057;
                    if (_1052 > 0.0)
                    {
                        _1057 = _1052 >= 1.0;
                    }
                    else
                    {
                        _1057 = true;
                    }
                    if (_1057)
                    {
                        _1293 = 0.0;
                        break;
                    }
                    vec2 _1060 = _1040.xz;
                    bool _1066 = _301 < 2;
                    vec4 _1074;
                    if (_1066)
                    {
                        _1074 = cloudWays;
                    }
                    else
                    {
                        _1074 = cloudMoreWays;
                    }
                    bool _1076 = (_301 - 2 * (_301 / 2)) == 0;
                    vec2 _1082;
                    if (_1076)
                    {
                        _1082 = _1074.xy;
                    }
                    else
                    {
                        _1082 = _1074.zw;
                    }
                    vec4 _147 = textureLod(cloudMap, cloudMaps[_301].xy + (vec2(dot(_1060, _1082) * cloudMaps[_301].w, dot(_1060, vec2(-_1082.y, _1082.x))) * cloudMaps[_301].z), 0.0);
                    float _1105 = _1040.x;
                    float _1109 = _1040.z;
                    vec4 _1115 = sin(((cloudWeather[0] * _1105) + (cloudWeather[1] * _1109)) + cloudWeather[2]);
                    float _1138 = clamp((_147[uint(_301)] - 4.0) + ((dot(_1115, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _1105) + (cloudWeather[4] * _1109)) + cloudWeather[5]) + (_1115.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_448 + 1].w), 0.0, 1.0);
                    float _1139 = mix(0.25, 1.0, _1138);
                    float _1153 = (clamp(((_1138 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_448].w, 0.0, 1.0) * clamp(_1052 * 9.0, 0.0, 1.0)) * clamp((_1139 - _1052) / (_1139 * 0.550000011920928955078125), 0.0, 1.0);
                    if (_1153 <= 0.0199999995529651641845703125)
                    {
                        _1293 = 0.0;
                        break;
                    }
                    vec4 _1166;
                    if (_1066)
                    {
                        _1166 = cloudWays;
                    }
                    else
                    {
                        _1166 = cloudMoreWays;
                    }
                    vec2 _1172;
                    if (_1076)
                    {
                        _1172 = _1166.xy;
                    }
                    else
                    {
                        _1172 = _1166.zw;
                    }
                    vec3 _1184 = cloudShapes[_301].xyz + (vec3(dot(_1060, _1172) * cloudMaps[_301].w, dot(_1060, vec2(-_1172.y, _1172.x)), _1051) * cloudShapes[_301].w);
                    vec3 _1187 = fract(_1184);
                    float _1189 = _1187.z * 64.0;
                    float _1191 = min(floor(_1189), 63.0);
                    vec4 _1205 = textureLod(cloudNoise, (((vec2(_1191 - 8.0 * trunc(_1191 / 8.0), floor(_1191 * 0.125)) * 66.0) + vec2(1.0)) + (_1187.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _1217 = clamp(((mix(mix(_1205.xy, _1205.zw, vec2(_1189 - _1191)).x, 0.5, clamp(_776 * 0.0041666668839752674102783203125, 0.0, 1.0)) - 1.0) + _1153) / max(_1153, 0.0500000007450580596923828125), 0.0, 1.0);
                    float _1292;
                    if (_1217 > 0.0)
                    {
                        vec3 _1226 = _1184 * 5.0;
                        vec3 _1227 = fract(_1226);
                        float _1229 = _1227.z * 64.0;
                        float _1231 = min(floor(_1229), 63.0);
                        vec4 _1245 = textureLod(cloudNoise, (((vec2(_1231 - 8.0 * trunc(_1231 / 8.0), floor(_1231 * 0.125)) * 66.0) + vec2(1.0)) + (_1227.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        vec3 _1255 = fract((_1226 * 3.0) + vec3(0.37000000476837158203125));
                        float _1257 = _1255.z * 64.0;
                        float _1259 = min(floor(_1257), 63.0);
                        vec4 _1273 = textureLod(cloudNoise, (((vec2(_1259 - 8.0 * trunc(_1259 / 8.0), floor(_1259 * 0.125)) * 66.0) + vec2(1.0)) + (_1255.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        float _1281 = (mix(_1245.xy, _1245.zw, vec2(_1229 - _1231)).y * 0.699999988079071044921875) + (mix(_1273.xy, _1273.zw, vec2(_1257 - _1259)).y * 0.300000011920928955078125);
                        float _1287 = (mix(1.0 - _1281, _1281, clamp(_1052 * 5.0, 0.0, 1.0)) * (_507.w * clamp(2.0 - (_776 * 0.066666670143604278564453125), 0.0, 1.0))) * 0.699999988079071044921875;
                        _1292 = clamp((_1217 - _1287) / (1.0 - _1287), 0.0, 1.0);
                    }
                    else
                    {
                        _1292 = _1217;
                    }
                    _1293 = _1292;
                    break;
                } while(false);
                _1294 = _1293;
                _1295 = _776;
            }
            else
            {
                _1294 = _752;
                _1295 = _473;
            }
            float _1301;
            if (_469 > 0.0)
            {
                _1301 = _469;
            }
            else
            {
                _1301 = mix(1.0, 0.20000000298023223876953125, _764);
            }
            vec3 _1302 = _218 * _1295;
            float _1304 = _1295 * (_495 + _1295);
            float _1310 = cloudHeight + (_1304 / (sqrt(max(_498 + _1304, 0.0)) + _429));
            float _1313 = (_492 * _1301) * mix(1.0, 1.0, _471);
            float _1319 = exp(((-_1294) * cloudSpans[_301].z) * _1313);
            float _1321 = _471 * (1.0 - _1319);
            float _1326 = _510 * 0.0350000001490116119384765625;
            float _1328_copy;
            float _1332;
            _1332 = 0.0;
            float _1329;
            float _1333;
            float _1328 = _1326;
            float _1331 = 0.0;
            int _1334 = 0;
            for (; _1334 < 5; _1328_copy = _1328, _1328 = _1329, _1331 = _1328_copy, _1332 = _1333, _1334++)
            {
                float _1340 = (_1331 + _1328) * 0.5;
                vec3 _1342 = _1302 + (sunDirection * _1340);
                float _1593;
                do
                {
                    float _1348 = (_1310 + (sunDirection.y * _1340)) - _508;
                    float _1349 = _1348 / _510;
                    bool _1354;
                    if (_1349 > 0.0)
                    {
                        _1354 = _1349 >= 1.0;
                    }
                    else
                    {
                        _1354 = true;
                    }
                    if (_1354)
                    {
                        _1593 = 0.0;
                        break;
                    }
                    vec2 _1357 = _1342.xz;
                    bool _1363 = _301 < 2;
                    vec4 _1371;
                    if (_1363)
                    {
                        _1371 = cloudWays;
                    }
                    else
                    {
                        _1371 = cloudMoreWays;
                    }
                    bool _1373 = (_301 - 2 * (_301 / 2)) == 0;
                    vec2 _1379;
                    if (_1373)
                    {
                        _1379 = _1371.xy;
                    }
                    else
                    {
                        _1379 = _1371.zw;
                    }
                    vec4 _146 = textureLod(cloudMap, cloudMaps[_301].xy + (vec2(dot(_1357, _1379) * cloudMaps[_301].w, dot(_1357, vec2(-_1379.y, _1379.x))) * cloudMaps[_301].z), 0.0);
                    float _1402 = _1342.x;
                    float _1406 = _1342.z;
                    vec4 _1412 = sin(((cloudWeather[0] * _1402) + (cloudWeather[1] * _1406)) + cloudWeather[2]);
                    float _1435 = clamp((_146[uint(_301)] - 4.0) + ((dot(_1412, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _1402) + (cloudWeather[4] * _1406)) + cloudWeather[5]) + (_1412.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_448 + 1].w), 0.0, 1.0);
                    float _1436 = mix(0.25, 1.0, _1435);
                    float _1450 = (clamp(((_1435 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_448].w, 0.0, 1.0) * clamp(_1349 * 9.0, 0.0, 1.0)) * clamp((_1436 - _1349) / (_1436 * 0.550000011920928955078125), 0.0, 1.0);
                    if (_1450 <= 0.0199999995529651641845703125)
                    {
                        _1593 = 0.0;
                        break;
                    }
                    vec4 _1463;
                    if (_1363)
                    {
                        _1463 = cloudWays;
                    }
                    else
                    {
                        _1463 = cloudMoreWays;
                    }
                    vec2 _1469;
                    if (_1373)
                    {
                        _1469 = _1463.xy;
                    }
                    else
                    {
                        _1469 = _1463.zw;
                    }
                    vec3 _1481 = cloudShapes[_301].xyz + (vec3(dot(_1357, _1469) * cloudMaps[_301].w, dot(_1357, vec2(-_1469.y, _1469.x)), _1348) * cloudShapes[_301].w);
                    vec3 _1484 = fract(_1481);
                    float _1486 = _1484.z * 64.0;
                    float _1488 = min(floor(_1486), 63.0);
                    vec4 _1502 = textureLod(cloudNoise, (((vec2(_1488 - 8.0 * trunc(_1488 / 8.0), floor(_1488 * 0.125)) * 66.0) + vec2(1.0)) + (_1484.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _1514 = clamp(((mix(mix(_1502.xy, _1502.zw, vec2(_1486 - _1488)).x, 0.5, clamp(_1295 * 0.0041666668839752674102783203125, 0.0, 1.0)) - 1.0) + _1450) / max(_1450, 0.0500000007450580596923828125), 0.0, 1.0);
                    bool _1518;
                    if (_1334 < 2)
                    {
                        _1518 = _1514 > 0.0;
                    }
                    else
                    {
                        _1518 = false;
                    }
                    float _1592;
                    if (_1518)
                    {
                        vec3 _1526 = _1481 * 5.0;
                        vec3 _1527 = fract(_1526);
                        float _1529 = _1527.z * 64.0;
                        float _1531 = min(floor(_1529), 63.0);
                        vec4 _1545 = textureLod(cloudNoise, (((vec2(_1531 - 8.0 * trunc(_1531 / 8.0), floor(_1531 * 0.125)) * 66.0) + vec2(1.0)) + (_1527.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        vec3 _1555 = fract((_1526 * 3.0) + vec3(0.37000000476837158203125));
                        float _1557 = _1555.z * 64.0;
                        float _1559 = min(floor(_1557), 63.0);
                        vec4 _1573 = textureLod(cloudNoise, (((vec2(_1559 - 8.0 * trunc(_1559 / 8.0), floor(_1559 * 0.125)) * 66.0) + vec2(1.0)) + (_1555.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        float _1581 = (mix(_1545.xy, _1545.zw, vec2(_1529 - _1531)).y * 0.699999988079071044921875) + (mix(_1573.xy, _1573.zw, vec2(_1557 - _1559)).y * 0.300000011920928955078125);
                        float _1587 = (mix(1.0 - _1581, _1581, clamp(_1349 * 5.0, 0.0, 1.0)) * (_507.w * clamp(2.0 - (_1295 * 0.066666670143604278564453125), 0.0, 1.0))) * 0.699999988079071044921875;
                        _1592 = clamp((_1514 - _1587) / (1.0 - _1587), 0.0, 1.0);
                    }
                    else
                    {
                        _1592 = _1514;
                    }
                    _1593 = _1592;
                    break;
                } while(false);
                _1333 = _1332 + (_1593 * (_1328 - _1331));
                _1329 = _1328 * 2.099999904632568359375;
            }
            float _1607 = clamp((_1310 - cloudSpans[_301].x) / cloudSpans[_301].y, 0.0, 1.0);
            _463 = _462 + (vec2(_1295 + (_1313 * 0.5), 1.0) * _1321);
            _466 = _465 + ((((_460 * dot(_254, vec3(1.0, 0.75, 0.60000002384185791015625) * exp(vec3(1.0, 0.300000011920928955078125, 0.07999999821186065673828125) * (-(_1332 * _507.z))))) * 0.89999997615814208984375) + (mix(cloudBelow, cloudAbove, vec3(0.25 + (0.75 * _1607))) * mix(0.550000011920928955078125, 1.0, _1607))) * _1321);
            _468 = _467;
            _470 = min(_1301 * 1.60000002384185791015625, 1.0);
            _472 = _471 * _1319;
            _474 = _1295 + _1313;
        }
        float _1742;
        vec4 _1743;
        if (_462.y > 0.0)
        {
            float _1631 = _462.x / _462.y;
            float _1636 = _1631 * (((2.0 * _429) * _205) + _1631);
            float _1644 = _1631 * 1000.0;
            float _1649 = eye.y + (((cloudHeight + (_1636 / (sqrt(max((_429 * _429) + _1636, 0.0)) + _429))) - cloudHeight) * 1000.0);
            vec3 _1693;
            if (airHides.y > 0.0)
            {
                float _1671 = max((eye.y - airFloor) * airThinning, -4.0);
                float _1674 = max((_1649 - airFloor) * airThinning, -4.0);
                float _1675 = _1674 - _1671;
                float _1689;
                if (abs(_1675) > 0.001000000047497451305389404296875)
                {
                    _1689 = (exp(-_1671) - exp(-_1674)) / _1675;
                }
                else
                {
                    _1689 = exp(-_1671);
                }
                _1693 = exp((-airHides) * (_1644 * _1689));
            }
            else
            {
                _1693 = vec3(exp((-cloudHaze) * _1631));
            }
            vec3 _1729;
            if (fogThickness > 0.0)
            {
                float _1707 = max((eye.y - fogFloor) * fogThinning, -4.0);
                float _1710 = max((_1649 - fogFloor) * fogThinning, -4.0);
                float _1711 = _1710 - _1707;
                float _1725;
                if (abs(_1711) > 0.001000000047497451305389404296875)
                {
                    _1725 = (exp(-_1707) - exp(-_1710)) / _1711;
                }
                else
                {
                    _1725 = exp(-_1707);
                }
                _1729 = _1693 * exp(((-fogThickness) * _1644) * _1725);
            }
            else
            {
                _1729 = _1693;
            }
            vec3 _1734 = _263.xyz + ((_465 * _261) * _1729);
            vec4 _1735 = vec4(_1734.x, _1734.y, _1734.z, _263.w);
            _1735.w = _263.w + ((_261 * (1.0 - _471)) * dot(_1729, vec3(0.3333333432674407958984375)));
            _1742 = _261 * _471;
            _1743 = _1735;
        }
        else
        {
            _1742 = _261;
            _1743 = _263;
        }
        _262 = _1742;
        _264 = _1743;
    }
    finalColor = _263;
}
