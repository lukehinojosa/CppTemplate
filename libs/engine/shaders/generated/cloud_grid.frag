// Made from cloud_grid.frag.hlsl by tools/build_shaders.py; edit that file instead. 14ea94efd2072c11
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
uniform float gridPad;
uniform vec3 eye;
uniform float gridMorePad;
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
uniform vec4 gridPlace;

uniform sampler2D cloudMap;
uniform sampler2D towerShapes;
uniform sampler2D cloudNoise;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _145 = floor(pass_TEXCOORD0 * vec2(512.0, 4112.0));
    float _146 = _145.y;
    float _148 = floor(_146 * 0.001945525291375815868377685546875);
    vec2 _171 = ((roundEven((fract(((vec2(_145.x, (_146 - (_148 * 514.0)) - 1.0) - floor(gridPlace.xy)) + vec2(256.25)) * vec2(0.001953125)) * 512.0) - vec2(256.25)) + vec2(0.5)) - fract(gridPlace.xy)) / vec2(gridPlace.z);
    float _174 = _171.x;
    float _178 = _171.y;
    vec4 _184 = sin(((cloudWeather[0] * _174) + (cloudWeather[1] * _178)) + cloudWeather[2]);
    float _201 = dot(_184, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _174) + (cloudWeather[4] * _178)) + cloudWeather[5]) + (_184.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125));
    vec4 _210 = pow((vec4(_148 * 3.0) + vec4(0.0, 1.0, 2.0, 3.0)) * vec4(0.0416666679084300994873046875), vec4(1.0 / gridPlace.w));
    float _211 = _210.x;
    bool _217 = sunDirection.y > 0.0;
    float _222;
    if (_217)
    {
        _222 = 1.0 - _211;
    }
    else
    {
        _222 = _211;
    }
    float _224 = max(abs(sunDirection.y), 0.001000000047497451305389404296875);
    float _228 = min(_222 / _224, 1.7999999523162841796875) * cloudSpans[0].y;
    float _229 = _228 * 0.017937220633029937744140625;
    float _236;
    _236 = 0.0;
    float _232;
    float _235;
    float _237;
    float _231 = _229;
    float _234 = 0.0;
    int _238 = 0;
    for (; _238 < 18; _231 = _232, _234 = _235, _236 = _237, _238++)
    {
        float _244 = _234 + (_231 * 0.5);
        vec2 _248 = _171 + (sunDirection.xz * _244);
        vec2 _342;
        vec2 _343;
        float _344;
        float _345;
        float _346;
        vec2 _347;
        float _348;
        if (cloudTowers.z > 0.0)
        {
            vec2 _261 = floor(cloudTowersAt.xy + (_248 * cloudTowers.y));
            vec4 _272 = fract((roundEven(fract(_261 * vec2(0.015625)) * 64.0) + vec2(cloudTowers.w)).xyxy * vec4(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125, 0.109899997711181640625));
            vec4 _277 = _272 + vec4(dot(_272, _272.wzxy + vec4(33.3300018310546875)));
            vec4 _283 = fract((_277.xxyz + _277.yzzw) * _277.zywx);
            vec4 _285 = fract(_283 * vec4(61.700000762939453125, 83.3000030517578125, 47.90000152587890625, 71.09999847412109375));
            float _287 = mix(0.5, 0.7200000286102294921875, _283.x);
            vec2 _292 = vec2(0.5) + ((_283.yz - vec2(0.5)) * (1.0 - _287));
            float _299 = _285.z * 6.283185482025146484375;
            vec2 _306 = ((_261 + _292) - cloudTowersAt.xy) / vec2(cloudTowers.y);
            _342 = _261;
            _343 = _292;
            _344 = _287;
            _345 = mix(0.60000002384185791015625, 1.0, _285.x);
            _346 = floor(_285.y * 3.999000072479248046875);
            _347 = vec2(cos(_299), sin(_299));
            _348 = min((((cloudTowers.z * 1.2999999523162841796875) - _283.w) + ((clamp(textureLod(cloudMap, cloudMaps[0].xy + (vec2(dot(_306, cloudWays.xy) * cloudMaps[0].w, dot(_306, vec2(-cloudWays.y, cloudWays.x))) * cloudMaps[0].z), 0.0).x - 4.0, 0.0, 1.0) - 0.5) * 0.300000011920928955078125)) * 3.0, 1.0);
        }
        else
        {
            _342 = vec2(0.0);
            _343 = vec2(0.0);
            _344 = 1.0;
            _345 = 1.0;
            _346 = 0.0;
            _347 = vec2(0.0);
            _348 = -1.0;
        }
        vec3 _351 = vec3(_248.x, 0.0, _248.y);
        float _356 = (cloudSpans[0].x + (_211 * cloudSpans[0].y)) + (sunDirection.y * _244);
        float _662;
        do
        {
            float _359 = _356 - cloudSpans[0].x;
            float _365 = _359 / (cloudSpans[0].y * cloudTowers.x);
            bool _371;
            if (_365 > 0.0)
            {
                _371 = _356 >= (cloudSpans[0].x + cloudSpans[0].y);
            }
            else
            {
                _371 = true;
            }
            if (_371)
            {
                _662 = 0.0;
                break;
            }
            float _424;
            if (_365 < 1.0)
            {
                vec2 _377 = _351.xz;
                float _408 = clamp((textureLod(cloudMap, cloudMaps[0].xy + (vec2(dot(_377, cloudWays.xy) * cloudMaps[0].w, dot(_377, vec2(-cloudWays.y, cloudWays.x))) * cloudMaps[0].z), 0.0).x - 4.0) + (_201 * cloudSuns[1].w), 0.0, 1.0);
                float _409 = mix(0.25, 1.0, _408);
                _424 = (clamp(((_408 * 1.5) - 0.3499999940395355224609375) + cloudSuns[0].w, 0.0, 1.0) * clamp(_365 * 9.0, 0.0, 1.0)) * clamp((_409 - _365) / (_409 * 0.550000011920928955078125), 0.0, 1.0);
            }
            else
            {
                _424 = 0.0;
            }
            float _506;
            if (_348 > 0.0)
            {
                float _505;
                do
                {
                    vec2 _442 = (((cloudTowersAt.xy + (_351.xz * cloudTowers.y)) - _342) - _343) / vec2(_344);
                    float _443 = _442.x;
                    float _446 = _442.y;
                    vec3 _456 = vec3((_443 * _347.x) - (_446 * _347.y), (_443 * _347.y) + (_446 * _347.x), ((_359 / cloudSpans[0].y) / _345) - 0.5) + vec3(0.5);
                    bool _464;
                    if (!any(lessThan(_456, vec3(0.0))))
                    {
                        _464 = any(greaterThanEqual(_456, vec3(1.0)));
                    }
                    else
                    {
                        _464 = true;
                    }
                    if (_464)
                    {
                        _505 = -1.0;
                        break;
                    }
                    float _470 = max((_456.z * 64.0) - 0.5, 0.0);
                    float _475 = floor(_470) + (floor(_346 * 0.5) * 64.0);
                    vec4 _489 = textureLod(towerShapes, (((vec2(_475 - 16.0 * trunc(_475 / 16.0), floor(_475 * 0.0625)) * 66.0) + vec2(1.0)) + (_456.xy * 64.0)) * vec2(0.000946969725191593170166015625, 0.00189393945038318634033203125), 0.0);
                    vec2 _497;
                    if ((_346 - 2.0 * trunc(_346 / 2.0)) < 0.5)
                    {
                        _497 = _489.xy;
                    }
                    else
                    {
                        _497 = _489.zw;
                    }
                    _505 = (mix(_497.x, _497.y, fract(_470)) - 1.0) + (_348 * 0.5);
                    break;
                } while(false);
                _506 = _505;
            }
            else
            {
                _506 = -1.0;
            }
            bool _511;
            if (_424 <= 0.0199999995529651641845703125)
            {
                _511 = _506 <= (-0.1500000059604644775390625);
            }
            else
            {
                _511 = false;
            }
            if (_511)
            {
                _662 = 0.0;
                break;
            }
            vec2 _514 = _351.xz;
            vec3 _531 = vec3(dot(_514, cloudWays.xy) * cloudMaps[0].w, dot(_514, vec2(-cloudWays.y, cloudWays.x)), _359) * cloudShapes[0].w;
            vec3 _538 = cloudShapes[0].xyz + vec3(dot(_531, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_531, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_531, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
            vec3 _539 = fract(_538);
            float _541 = _539.z * 64.0;
            float _543 = min(floor(_541), 63.0);
            vec4 _557 = textureLod(cloudNoise, (((vec2(_543 - 8.0 * trunc(_543 / 8.0), floor(_543 * 0.125)) * 66.0) + vec2(1.0)) + (_539.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
            vec2 _562 = mix(_557.xy, _557.zw, vec2(_541 - _543));
            float _573;
            if (_424 > 0.0199999995529651641845703125)
            {
                _573 = clamp(((_562.x - 1.0) + _424) / max(_424, 0.0500000007450580596923828125), 0.0, 1.0);
            }
            else
            {
                _573 = 0.0;
            }
            float _583 = max(_573, clamp((_506 + ((_562.x - 0.5) * 0.300000011920928955078125)) * 4.0, 0.0, 1.0) * clamp(_365 * 9.0, 0.0, 1.0));
            float _661;
            if (_583 > 0.0)
            {
                vec3 _588 = _538 * 5.0;
                vec3 _589 = fract(_588);
                float _591 = _589.z * 64.0;
                float _593 = min(floor(_591), 63.0);
                vec4 _607 = textureLod(cloudNoise, (((vec2(_593 - 8.0 * trunc(_593 / 8.0), floor(_593 * 0.125)) * 66.0) + vec2(1.0)) + (_589.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec3 _616 = fract((_588 * 3.0) + vec3(0.37000000476837158203125));
                float _618 = _616.z * 64.0;
                float _620 = min(floor(_618), 63.0);
                vec4 _634 = textureLod(cloudNoise, (((vec2(_620 - 8.0 * trunc(_620 / 8.0), floor(_620 * 0.125)) * 66.0) + vec2(1.0)) + (_616.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec2 _641 = (mix(_607.xy, _607.zw, vec2(_591 - _593)) * 0.60000002384185791015625) + (mix(_634.xy, _634.zw, vec2(_618 - _620)) * 0.4000000059604644775390625);
                float _656 = (mix(abs((_641.x * 2.0) - 1.0), 1.0 - ((_562.y * 0.1500000059604644775390625) + (_641.y * 0.85000002384185791015625)), clamp(_365 * 4.0, 0.0, 1.0)) * cloudSpans[0].w) * 0.699999988079071044921875;
                _661 = clamp((_583 - _656) / (1.0 - _656), 0.0, 1.0);
            }
            else
            {
                _661 = _583;
            }
            _662 = _661;
            break;
        } while(false);
        _237 = _236 + ((_662 * _231) * clamp((_228 - _244) / (_228 * 0.4000000059604644775390625), 0.0, 1.0));
        _235 = _234 + _231;
        _232 = _231 * 1.12000000476837158203125;
    }
    float _671 = _210.y;
    float _676;
    if (_217)
    {
        _676 = 1.0 - _671;
    }
    else
    {
        _676 = _671;
    }
    float _679 = min(_676 / _224, 1.7999999523162841796875) * cloudSpans[0].y;
    float _680 = _679 * 0.017937220633029937744140625;
    float _687;
    _687 = 0.0;
    float _683;
    float _686;
    float _688;
    float _682 = _680;
    float _685 = 0.0;
    int _689 = 0;
    for (; _689 < 18; _682 = _683, _685 = _686, _687 = _688, _689++)
    {
        float _695 = _685 + (_682 * 0.5);
        vec2 _699 = _171 + (sunDirection.xz * _695);
        vec2 _793;
        vec2 _794;
        float _795;
        float _796;
        float _797;
        vec2 _798;
        float _799;
        if (cloudTowers.z > 0.0)
        {
            vec2 _712 = floor(cloudTowersAt.xy + (_699 * cloudTowers.y));
            vec4 _723 = fract((roundEven(fract(_712 * vec2(0.015625)) * 64.0) + vec2(cloudTowers.w)).xyxy * vec4(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125, 0.109899997711181640625));
            vec4 _728 = _723 + vec4(dot(_723, _723.wzxy + vec4(33.3300018310546875)));
            vec4 _734 = fract((_728.xxyz + _728.yzzw) * _728.zywx);
            vec4 _736 = fract(_734 * vec4(61.700000762939453125, 83.3000030517578125, 47.90000152587890625, 71.09999847412109375));
            float _738 = mix(0.5, 0.7200000286102294921875, _734.x);
            vec2 _743 = vec2(0.5) + ((_734.yz - vec2(0.5)) * (1.0 - _738));
            float _750 = _736.z * 6.283185482025146484375;
            vec2 _757 = ((_712 + _743) - cloudTowersAt.xy) / vec2(cloudTowers.y);
            _793 = _712;
            _794 = _743;
            _795 = _738;
            _796 = mix(0.60000002384185791015625, 1.0, _736.x);
            _797 = floor(_736.y * 3.999000072479248046875);
            _798 = vec2(cos(_750), sin(_750));
            _799 = min((((cloudTowers.z * 1.2999999523162841796875) - _734.w) + ((clamp(textureLod(cloudMap, cloudMaps[0].xy + (vec2(dot(_757, cloudWays.xy) * cloudMaps[0].w, dot(_757, vec2(-cloudWays.y, cloudWays.x))) * cloudMaps[0].z), 0.0).x - 4.0, 0.0, 1.0) - 0.5) * 0.300000011920928955078125)) * 3.0, 1.0);
        }
        else
        {
            _793 = vec2(0.0);
            _794 = vec2(0.0);
            _795 = 1.0;
            _796 = 1.0;
            _797 = 0.0;
            _798 = vec2(0.0);
            _799 = -1.0;
        }
        vec3 _802 = vec3(_699.x, 0.0, _699.y);
        float _807 = (cloudSpans[0].x + (_671 * cloudSpans[0].y)) + (sunDirection.y * _695);
        float _1113;
        do
        {
            float _810 = _807 - cloudSpans[0].x;
            float _816 = _810 / (cloudSpans[0].y * cloudTowers.x);
            bool _822;
            if (_816 > 0.0)
            {
                _822 = _807 >= (cloudSpans[0].x + cloudSpans[0].y);
            }
            else
            {
                _822 = true;
            }
            if (_822)
            {
                _1113 = 0.0;
                break;
            }
            float _875;
            if (_816 < 1.0)
            {
                vec2 _828 = _802.xz;
                float _859 = clamp((textureLod(cloudMap, cloudMaps[0].xy + (vec2(dot(_828, cloudWays.xy) * cloudMaps[0].w, dot(_828, vec2(-cloudWays.y, cloudWays.x))) * cloudMaps[0].z), 0.0).x - 4.0) + (_201 * cloudSuns[1].w), 0.0, 1.0);
                float _860 = mix(0.25, 1.0, _859);
                _875 = (clamp(((_859 * 1.5) - 0.3499999940395355224609375) + cloudSuns[0].w, 0.0, 1.0) * clamp(_816 * 9.0, 0.0, 1.0)) * clamp((_860 - _816) / (_860 * 0.550000011920928955078125), 0.0, 1.0);
            }
            else
            {
                _875 = 0.0;
            }
            float _957;
            if (_799 > 0.0)
            {
                float _956;
                do
                {
                    vec2 _893 = (((cloudTowersAt.xy + (_802.xz * cloudTowers.y)) - _793) - _794) / vec2(_795);
                    float _894 = _893.x;
                    float _897 = _893.y;
                    vec3 _907 = vec3((_894 * _798.x) - (_897 * _798.y), (_894 * _798.y) + (_897 * _798.x), ((_810 / cloudSpans[0].y) / _796) - 0.5) + vec3(0.5);
                    bool _915;
                    if (!any(lessThan(_907, vec3(0.0))))
                    {
                        _915 = any(greaterThanEqual(_907, vec3(1.0)));
                    }
                    else
                    {
                        _915 = true;
                    }
                    if (_915)
                    {
                        _956 = -1.0;
                        break;
                    }
                    float _921 = max((_907.z * 64.0) - 0.5, 0.0);
                    float _926 = floor(_921) + (floor(_797 * 0.5) * 64.0);
                    vec4 _940 = textureLod(towerShapes, (((vec2(_926 - 16.0 * trunc(_926 / 16.0), floor(_926 * 0.0625)) * 66.0) + vec2(1.0)) + (_907.xy * 64.0)) * vec2(0.000946969725191593170166015625, 0.00189393945038318634033203125), 0.0);
                    vec2 _948;
                    if ((_797 - 2.0 * trunc(_797 / 2.0)) < 0.5)
                    {
                        _948 = _940.xy;
                    }
                    else
                    {
                        _948 = _940.zw;
                    }
                    _956 = (mix(_948.x, _948.y, fract(_921)) - 1.0) + (_799 * 0.5);
                    break;
                } while(false);
                _957 = _956;
            }
            else
            {
                _957 = -1.0;
            }
            bool _962;
            if (_875 <= 0.0199999995529651641845703125)
            {
                _962 = _957 <= (-0.1500000059604644775390625);
            }
            else
            {
                _962 = false;
            }
            if (_962)
            {
                _1113 = 0.0;
                break;
            }
            vec2 _965 = _802.xz;
            vec3 _982 = vec3(dot(_965, cloudWays.xy) * cloudMaps[0].w, dot(_965, vec2(-cloudWays.y, cloudWays.x)), _810) * cloudShapes[0].w;
            vec3 _989 = cloudShapes[0].xyz + vec3(dot(_982, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_982, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_982, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
            vec3 _990 = fract(_989);
            float _992 = _990.z * 64.0;
            float _994 = min(floor(_992), 63.0);
            vec4 _1008 = textureLod(cloudNoise, (((vec2(_994 - 8.0 * trunc(_994 / 8.0), floor(_994 * 0.125)) * 66.0) + vec2(1.0)) + (_990.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
            vec2 _1013 = mix(_1008.xy, _1008.zw, vec2(_992 - _994));
            float _1024;
            if (_875 > 0.0199999995529651641845703125)
            {
                _1024 = clamp(((_1013.x - 1.0) + _875) / max(_875, 0.0500000007450580596923828125), 0.0, 1.0);
            }
            else
            {
                _1024 = 0.0;
            }
            float _1034 = max(_1024, clamp((_957 + ((_1013.x - 0.5) * 0.300000011920928955078125)) * 4.0, 0.0, 1.0) * clamp(_816 * 9.0, 0.0, 1.0));
            float _1112;
            if (_1034 > 0.0)
            {
                vec3 _1039 = _989 * 5.0;
                vec3 _1040 = fract(_1039);
                float _1042 = _1040.z * 64.0;
                float _1044 = min(floor(_1042), 63.0);
                vec4 _1058 = textureLod(cloudNoise, (((vec2(_1044 - 8.0 * trunc(_1044 / 8.0), floor(_1044 * 0.125)) * 66.0) + vec2(1.0)) + (_1040.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec3 _1067 = fract((_1039 * 3.0) + vec3(0.37000000476837158203125));
                float _1069 = _1067.z * 64.0;
                float _1071 = min(floor(_1069), 63.0);
                vec4 _1085 = textureLod(cloudNoise, (((vec2(_1071 - 8.0 * trunc(_1071 / 8.0), floor(_1071 * 0.125)) * 66.0) + vec2(1.0)) + (_1067.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec2 _1092 = (mix(_1058.xy, _1058.zw, vec2(_1042 - _1044)) * 0.60000002384185791015625) + (mix(_1085.xy, _1085.zw, vec2(_1069 - _1071)) * 0.4000000059604644775390625);
                float _1107 = (mix(abs((_1092.x * 2.0) - 1.0), 1.0 - ((_1013.y * 0.1500000059604644775390625) + (_1092.y * 0.85000002384185791015625)), clamp(_816 * 4.0, 0.0, 1.0)) * cloudSpans[0].w) * 0.699999988079071044921875;
                _1112 = clamp((_1034 - _1107) / (1.0 - _1107), 0.0, 1.0);
            }
            else
            {
                _1112 = _1034;
            }
            _1113 = _1112;
            break;
        } while(false);
        _688 = _687 + ((_1113 * _682) * clamp((_679 - _695) / (_679 * 0.4000000059604644775390625), 0.0, 1.0));
        _686 = _685 + _682;
        _683 = _682 * 1.12000000476837158203125;
    }
    float _1121 = _210.z;
    float _1126;
    if (_217)
    {
        _1126 = 1.0 - _1121;
    }
    else
    {
        _1126 = _1121;
    }
    float _1129 = min(_1126 / _224, 1.7999999523162841796875) * cloudSpans[0].y;
    float _1130 = _1129 * 0.017937220633029937744140625;
    float _1137;
    _1137 = 0.0;
    float _1133;
    float _1136;
    float _1138;
    float _1132 = _1130;
    float _1135 = 0.0;
    int _1139 = 0;
    for (; _1139 < 18; _1132 = _1133, _1135 = _1136, _1137 = _1138, _1139++)
    {
        float _1145 = _1135 + (_1132 * 0.5);
        vec2 _1149 = _171 + (sunDirection.xz * _1145);
        vec2 _1243;
        vec2 _1244;
        float _1245;
        float _1246;
        float _1247;
        vec2 _1248;
        float _1249;
        if (cloudTowers.z > 0.0)
        {
            vec2 _1162 = floor(cloudTowersAt.xy + (_1149 * cloudTowers.y));
            vec4 _1173 = fract((roundEven(fract(_1162 * vec2(0.015625)) * 64.0) + vec2(cloudTowers.w)).xyxy * vec4(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125, 0.109899997711181640625));
            vec4 _1178 = _1173 + vec4(dot(_1173, _1173.wzxy + vec4(33.3300018310546875)));
            vec4 _1184 = fract((_1178.xxyz + _1178.yzzw) * _1178.zywx);
            vec4 _1186 = fract(_1184 * vec4(61.700000762939453125, 83.3000030517578125, 47.90000152587890625, 71.09999847412109375));
            float _1188 = mix(0.5, 0.7200000286102294921875, _1184.x);
            vec2 _1193 = vec2(0.5) + ((_1184.yz - vec2(0.5)) * (1.0 - _1188));
            float _1200 = _1186.z * 6.283185482025146484375;
            vec2 _1207 = ((_1162 + _1193) - cloudTowersAt.xy) / vec2(cloudTowers.y);
            _1243 = _1162;
            _1244 = _1193;
            _1245 = _1188;
            _1246 = mix(0.60000002384185791015625, 1.0, _1186.x);
            _1247 = floor(_1186.y * 3.999000072479248046875);
            _1248 = vec2(cos(_1200), sin(_1200));
            _1249 = min((((cloudTowers.z * 1.2999999523162841796875) - _1184.w) + ((clamp(textureLod(cloudMap, cloudMaps[0].xy + (vec2(dot(_1207, cloudWays.xy) * cloudMaps[0].w, dot(_1207, vec2(-cloudWays.y, cloudWays.x))) * cloudMaps[0].z), 0.0).x - 4.0, 0.0, 1.0) - 0.5) * 0.300000011920928955078125)) * 3.0, 1.0);
        }
        else
        {
            _1243 = vec2(0.0);
            _1244 = vec2(0.0);
            _1245 = 1.0;
            _1246 = 1.0;
            _1247 = 0.0;
            _1248 = vec2(0.0);
            _1249 = -1.0;
        }
        vec3 _1252 = vec3(_1149.x, 0.0, _1149.y);
        float _1257 = (cloudSpans[0].x + (_1121 * cloudSpans[0].y)) + (sunDirection.y * _1145);
        float _1563;
        do
        {
            float _1260 = _1257 - cloudSpans[0].x;
            float _1266 = _1260 / (cloudSpans[0].y * cloudTowers.x);
            bool _1272;
            if (_1266 > 0.0)
            {
                _1272 = _1257 >= (cloudSpans[0].x + cloudSpans[0].y);
            }
            else
            {
                _1272 = true;
            }
            if (_1272)
            {
                _1563 = 0.0;
                break;
            }
            float _1325;
            if (_1266 < 1.0)
            {
                vec2 _1278 = _1252.xz;
                float _1309 = clamp((textureLod(cloudMap, cloudMaps[0].xy + (vec2(dot(_1278, cloudWays.xy) * cloudMaps[0].w, dot(_1278, vec2(-cloudWays.y, cloudWays.x))) * cloudMaps[0].z), 0.0).x - 4.0) + (_201 * cloudSuns[1].w), 0.0, 1.0);
                float _1310 = mix(0.25, 1.0, _1309);
                _1325 = (clamp(((_1309 * 1.5) - 0.3499999940395355224609375) + cloudSuns[0].w, 0.0, 1.0) * clamp(_1266 * 9.0, 0.0, 1.0)) * clamp((_1310 - _1266) / (_1310 * 0.550000011920928955078125), 0.0, 1.0);
            }
            else
            {
                _1325 = 0.0;
            }
            float _1407;
            if (_1249 > 0.0)
            {
                float _1406;
                do
                {
                    vec2 _1343 = (((cloudTowersAt.xy + (_1252.xz * cloudTowers.y)) - _1243) - _1244) / vec2(_1245);
                    float _1344 = _1343.x;
                    float _1347 = _1343.y;
                    vec3 _1357 = vec3((_1344 * _1248.x) - (_1347 * _1248.y), (_1344 * _1248.y) + (_1347 * _1248.x), ((_1260 / cloudSpans[0].y) / _1246) - 0.5) + vec3(0.5);
                    bool _1365;
                    if (!any(lessThan(_1357, vec3(0.0))))
                    {
                        _1365 = any(greaterThanEqual(_1357, vec3(1.0)));
                    }
                    else
                    {
                        _1365 = true;
                    }
                    if (_1365)
                    {
                        _1406 = -1.0;
                        break;
                    }
                    float _1371 = max((_1357.z * 64.0) - 0.5, 0.0);
                    float _1376 = floor(_1371) + (floor(_1247 * 0.5) * 64.0);
                    vec4 _1390 = textureLod(towerShapes, (((vec2(_1376 - 16.0 * trunc(_1376 / 16.0), floor(_1376 * 0.0625)) * 66.0) + vec2(1.0)) + (_1357.xy * 64.0)) * vec2(0.000946969725191593170166015625, 0.00189393945038318634033203125), 0.0);
                    vec2 _1398;
                    if ((_1247 - 2.0 * trunc(_1247 / 2.0)) < 0.5)
                    {
                        _1398 = _1390.xy;
                    }
                    else
                    {
                        _1398 = _1390.zw;
                    }
                    _1406 = (mix(_1398.x, _1398.y, fract(_1371)) - 1.0) + (_1249 * 0.5);
                    break;
                } while(false);
                _1407 = _1406;
            }
            else
            {
                _1407 = -1.0;
            }
            bool _1412;
            if (_1325 <= 0.0199999995529651641845703125)
            {
                _1412 = _1407 <= (-0.1500000059604644775390625);
            }
            else
            {
                _1412 = false;
            }
            if (_1412)
            {
                _1563 = 0.0;
                break;
            }
            vec2 _1415 = _1252.xz;
            vec3 _1432 = vec3(dot(_1415, cloudWays.xy) * cloudMaps[0].w, dot(_1415, vec2(-cloudWays.y, cloudWays.x)), _1260) * cloudShapes[0].w;
            vec3 _1439 = cloudShapes[0].xyz + vec3(dot(_1432, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_1432, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_1432, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
            vec3 _1440 = fract(_1439);
            float _1442 = _1440.z * 64.0;
            float _1444 = min(floor(_1442), 63.0);
            vec4 _1458 = textureLod(cloudNoise, (((vec2(_1444 - 8.0 * trunc(_1444 / 8.0), floor(_1444 * 0.125)) * 66.0) + vec2(1.0)) + (_1440.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
            vec2 _1463 = mix(_1458.xy, _1458.zw, vec2(_1442 - _1444));
            float _1474;
            if (_1325 > 0.0199999995529651641845703125)
            {
                _1474 = clamp(((_1463.x - 1.0) + _1325) / max(_1325, 0.0500000007450580596923828125), 0.0, 1.0);
            }
            else
            {
                _1474 = 0.0;
            }
            float _1484 = max(_1474, clamp((_1407 + ((_1463.x - 0.5) * 0.300000011920928955078125)) * 4.0, 0.0, 1.0) * clamp(_1266 * 9.0, 0.0, 1.0));
            float _1562;
            if (_1484 > 0.0)
            {
                vec3 _1489 = _1439 * 5.0;
                vec3 _1490 = fract(_1489);
                float _1492 = _1490.z * 64.0;
                float _1494 = min(floor(_1492), 63.0);
                vec4 _1508 = textureLod(cloudNoise, (((vec2(_1494 - 8.0 * trunc(_1494 / 8.0), floor(_1494 * 0.125)) * 66.0) + vec2(1.0)) + (_1490.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec3 _1517 = fract((_1489 * 3.0) + vec3(0.37000000476837158203125));
                float _1519 = _1517.z * 64.0;
                float _1521 = min(floor(_1519), 63.0);
                vec4 _1535 = textureLod(cloudNoise, (((vec2(_1521 - 8.0 * trunc(_1521 / 8.0), floor(_1521 * 0.125)) * 66.0) + vec2(1.0)) + (_1517.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec2 _1542 = (mix(_1508.xy, _1508.zw, vec2(_1492 - _1494)) * 0.60000002384185791015625) + (mix(_1535.xy, _1535.zw, vec2(_1519 - _1521)) * 0.4000000059604644775390625);
                float _1557 = (mix(abs((_1542.x * 2.0) - 1.0), 1.0 - ((_1463.y * 0.1500000059604644775390625) + (_1542.y * 0.85000002384185791015625)), clamp(_1266 * 4.0, 0.0, 1.0)) * cloudSpans[0].w) * 0.699999988079071044921875;
                _1562 = clamp((_1484 - _1557) / (1.0 - _1557), 0.0, 1.0);
            }
            else
            {
                _1562 = _1484;
            }
            _1563 = _1562;
            break;
        } while(false);
        _1138 = _1137 + ((_1563 * _1132) * clamp((_1129 - _1145) / (_1129 * 0.4000000059604644775390625), 0.0, 1.0));
        _1136 = _1135 + _1132;
        _1133 = _1132 * 1.12000000476837158203125;
    }
    float _1571 = _210.w;
    float _1576;
    if (_217)
    {
        _1576 = 1.0 - _1571;
    }
    else
    {
        _1576 = _1571;
    }
    float _1579 = min(_1576 / _224, 1.7999999523162841796875) * cloudSpans[0].y;
    float _1580 = _1579 * 0.017937220633029937744140625;
    float _1587;
    _1587 = 0.0;
    float _1583;
    float _1586;
    float _1588;
    float _1582 = _1580;
    float _1585 = 0.0;
    int _1589 = 0;
    for (; _1589 < 18; _1582 = _1583, _1585 = _1586, _1587 = _1588, _1589++)
    {
        float _1595 = _1585 + (_1582 * 0.5);
        vec2 _1599 = _171 + (sunDirection.xz * _1595);
        vec2 _1693;
        vec2 _1694;
        float _1695;
        float _1696;
        float _1697;
        vec2 _1698;
        float _1699;
        if (cloudTowers.z > 0.0)
        {
            vec2 _1612 = floor(cloudTowersAt.xy + (_1599 * cloudTowers.y));
            vec4 _1623 = fract((roundEven(fract(_1612 * vec2(0.015625)) * 64.0) + vec2(cloudTowers.w)).xyxy * vec4(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125, 0.109899997711181640625));
            vec4 _1628 = _1623 + vec4(dot(_1623, _1623.wzxy + vec4(33.3300018310546875)));
            vec4 _1634 = fract((_1628.xxyz + _1628.yzzw) * _1628.zywx);
            vec4 _1636 = fract(_1634 * vec4(61.700000762939453125, 83.3000030517578125, 47.90000152587890625, 71.09999847412109375));
            float _1638 = mix(0.5, 0.7200000286102294921875, _1634.x);
            vec2 _1643 = vec2(0.5) + ((_1634.yz - vec2(0.5)) * (1.0 - _1638));
            float _1650 = _1636.z * 6.283185482025146484375;
            vec2 _1657 = ((_1612 + _1643) - cloudTowersAt.xy) / vec2(cloudTowers.y);
            _1693 = _1612;
            _1694 = _1643;
            _1695 = _1638;
            _1696 = mix(0.60000002384185791015625, 1.0, _1636.x);
            _1697 = floor(_1636.y * 3.999000072479248046875);
            _1698 = vec2(cos(_1650), sin(_1650));
            _1699 = min((((cloudTowers.z * 1.2999999523162841796875) - _1634.w) + ((clamp(textureLod(cloudMap, cloudMaps[0].xy + (vec2(dot(_1657, cloudWays.xy) * cloudMaps[0].w, dot(_1657, vec2(-cloudWays.y, cloudWays.x))) * cloudMaps[0].z), 0.0).x - 4.0, 0.0, 1.0) - 0.5) * 0.300000011920928955078125)) * 3.0, 1.0);
        }
        else
        {
            _1693 = vec2(0.0);
            _1694 = vec2(0.0);
            _1695 = 1.0;
            _1696 = 1.0;
            _1697 = 0.0;
            _1698 = vec2(0.0);
            _1699 = -1.0;
        }
        vec3 _1702 = vec3(_1599.x, 0.0, _1599.y);
        float _1707 = (cloudSpans[0].x + (_1571 * cloudSpans[0].y)) + (sunDirection.y * _1595);
        float _2013;
        do
        {
            float _1710 = _1707 - cloudSpans[0].x;
            float _1716 = _1710 / (cloudSpans[0].y * cloudTowers.x);
            bool _1722;
            if (_1716 > 0.0)
            {
                _1722 = _1707 >= (cloudSpans[0].x + cloudSpans[0].y);
            }
            else
            {
                _1722 = true;
            }
            if (_1722)
            {
                _2013 = 0.0;
                break;
            }
            float _1775;
            if (_1716 < 1.0)
            {
                vec2 _1728 = _1702.xz;
                float _1759 = clamp((textureLod(cloudMap, cloudMaps[0].xy + (vec2(dot(_1728, cloudWays.xy) * cloudMaps[0].w, dot(_1728, vec2(-cloudWays.y, cloudWays.x))) * cloudMaps[0].z), 0.0).x - 4.0) + (_201 * cloudSuns[1].w), 0.0, 1.0);
                float _1760 = mix(0.25, 1.0, _1759);
                _1775 = (clamp(((_1759 * 1.5) - 0.3499999940395355224609375) + cloudSuns[0].w, 0.0, 1.0) * clamp(_1716 * 9.0, 0.0, 1.0)) * clamp((_1760 - _1716) / (_1760 * 0.550000011920928955078125), 0.0, 1.0);
            }
            else
            {
                _1775 = 0.0;
            }
            float _1857;
            if (_1699 > 0.0)
            {
                float _1856;
                do
                {
                    vec2 _1793 = (((cloudTowersAt.xy + (_1702.xz * cloudTowers.y)) - _1693) - _1694) / vec2(_1695);
                    float _1794 = _1793.x;
                    float _1797 = _1793.y;
                    vec3 _1807 = vec3((_1794 * _1698.x) - (_1797 * _1698.y), (_1794 * _1698.y) + (_1797 * _1698.x), ((_1710 / cloudSpans[0].y) / _1696) - 0.5) + vec3(0.5);
                    bool _1815;
                    if (!any(lessThan(_1807, vec3(0.0))))
                    {
                        _1815 = any(greaterThanEqual(_1807, vec3(1.0)));
                    }
                    else
                    {
                        _1815 = true;
                    }
                    if (_1815)
                    {
                        _1856 = -1.0;
                        break;
                    }
                    float _1821 = max((_1807.z * 64.0) - 0.5, 0.0);
                    float _1826 = floor(_1821) + (floor(_1697 * 0.5) * 64.0);
                    vec4 _1840 = textureLod(towerShapes, (((vec2(_1826 - 16.0 * trunc(_1826 / 16.0), floor(_1826 * 0.0625)) * 66.0) + vec2(1.0)) + (_1807.xy * 64.0)) * vec2(0.000946969725191593170166015625, 0.00189393945038318634033203125), 0.0);
                    vec2 _1848;
                    if ((_1697 - 2.0 * trunc(_1697 / 2.0)) < 0.5)
                    {
                        _1848 = _1840.xy;
                    }
                    else
                    {
                        _1848 = _1840.zw;
                    }
                    _1856 = (mix(_1848.x, _1848.y, fract(_1821)) - 1.0) + (_1699 * 0.5);
                    break;
                } while(false);
                _1857 = _1856;
            }
            else
            {
                _1857 = -1.0;
            }
            bool _1862;
            if (_1775 <= 0.0199999995529651641845703125)
            {
                _1862 = _1857 <= (-0.1500000059604644775390625);
            }
            else
            {
                _1862 = false;
            }
            if (_1862)
            {
                _2013 = 0.0;
                break;
            }
            vec2 _1865 = _1702.xz;
            vec3 _1882 = vec3(dot(_1865, cloudWays.xy) * cloudMaps[0].w, dot(_1865, vec2(-cloudWays.y, cloudWays.x)), _1710) * cloudShapes[0].w;
            vec3 _1889 = cloudShapes[0].xyz + vec3(dot(_1882, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_1882, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_1882, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
            vec3 _1890 = fract(_1889);
            float _1892 = _1890.z * 64.0;
            float _1894 = min(floor(_1892), 63.0);
            vec4 _1908 = textureLod(cloudNoise, (((vec2(_1894 - 8.0 * trunc(_1894 / 8.0), floor(_1894 * 0.125)) * 66.0) + vec2(1.0)) + (_1890.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
            vec2 _1913 = mix(_1908.xy, _1908.zw, vec2(_1892 - _1894));
            float _1924;
            if (_1775 > 0.0199999995529651641845703125)
            {
                _1924 = clamp(((_1913.x - 1.0) + _1775) / max(_1775, 0.0500000007450580596923828125), 0.0, 1.0);
            }
            else
            {
                _1924 = 0.0;
            }
            float _1934 = max(_1924, clamp((_1857 + ((_1913.x - 0.5) * 0.300000011920928955078125)) * 4.0, 0.0, 1.0) * clamp(_1716 * 9.0, 0.0, 1.0));
            float _2012;
            if (_1934 > 0.0)
            {
                vec3 _1939 = _1889 * 5.0;
                vec3 _1940 = fract(_1939);
                float _1942 = _1940.z * 64.0;
                float _1944 = min(floor(_1942), 63.0);
                vec4 _1958 = textureLod(cloudNoise, (((vec2(_1944 - 8.0 * trunc(_1944 / 8.0), floor(_1944 * 0.125)) * 66.0) + vec2(1.0)) + (_1940.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec3 _1967 = fract((_1939 * 3.0) + vec3(0.37000000476837158203125));
                float _1969 = _1967.z * 64.0;
                float _1971 = min(floor(_1969), 63.0);
                vec4 _1985 = textureLod(cloudNoise, (((vec2(_1971 - 8.0 * trunc(_1971 / 8.0), floor(_1971 * 0.125)) * 66.0) + vec2(1.0)) + (_1967.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec2 _1992 = (mix(_1958.xy, _1958.zw, vec2(_1942 - _1944)) * 0.60000002384185791015625) + (mix(_1985.xy, _1985.zw, vec2(_1969 - _1971)) * 0.4000000059604644775390625);
                float _2007 = (mix(abs((_1992.x * 2.0) - 1.0), 1.0 - ((_1913.y * 0.1500000059604644775390625) + (_1992.y * 0.85000002384185791015625)), clamp(_1716 * 4.0, 0.0, 1.0)) * cloudSpans[0].w) * 0.699999988079071044921875;
                _2012 = clamp((_1934 - _2007) / (1.0 - _2007), 0.0, 1.0);
            }
            else
            {
                _2012 = _1934;
            }
            _2013 = _2012;
            break;
        } while(false);
        _1588 = _1587 + ((_2013 * _1582) * clamp((_1579 - _1595) / (_1579 * 0.4000000059604644775390625), 0.0, 1.0));
        _1586 = _1585 + _1582;
        _1583 = _1582 * 1.12000000476837158203125;
    }
    finalColor = vec4(_236 * cloudSpans[0].z, _687 * cloudSpans[0].z, _1137 * cloudSpans[0].z, _1587 * cloudSpans[0].z);
}
