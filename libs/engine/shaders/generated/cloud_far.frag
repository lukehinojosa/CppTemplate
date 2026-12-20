// Made from cloud_far.frag.hlsl by tools/build_shaders.py; edit that file instead. 57f29bb2463434e8
float _146;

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
    vec3 _179 = normalize((rayCorner + (rayAcross * pass_TEXCOORD0.x)) + (rayAlong * pass_TEXCOORD0.y));
    vec2 _188;
    vec2 _190;
    _188 = vec2(0.0);
    _190 = vec2(0.0);
    float _182;
    float _185;
    float _187;
    vec2 _189;
    vec2 _191;
    float _181;
    float _184;
    float _186 = 1.0;
    int _192 = 0;
    for (; _192 < 4; _181 = _182, _184 = _185, _186 = _187, _188 = _189, _190 = _191, _192++)
    {
        float _197 = _179.y;
        int _218 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
        bool _219 = _197 < 0.0;
        bool _223;
        if (_219)
        {
            _223 = _192 < _218;
        }
        else
        {
            _223 = false;
        }
        int _229;
        if (_223)
        {
            _229 = (_218 - 1) - _192;
        }
        else
        {
            _229 = _192;
        }
        bool _238;
        if (_229 < cloudCount)
        {
            _238 = cloudSpans[_229].z <= 0.0;
        }
        else
        {
            _238 = true;
        }
        bool _243;
        if (!_238)
        {
            _243 = _186 < 0.00999999977648258209228515625;
        }
        else
        {
            _243 = true;
        }
        bool _325;
        if (!_243)
        {
            float _251 = cloudSpans[_229].x + cloudSpans[_229].y;
            float _321;
            float _322;
            bool _323;
            do
            {
                float _257 = (cloudRadius + cloudHeight) * _197;
                float _260 = 2.0 * cloudRadius;
                float _262 = (cloudHeight - _251) * ((cloudHeight + _251) + _260);
                float _266 = (cloudHeight - cloudSpans[_229].x) * ((cloudHeight + cloudSpans[_229].x) + _260);
                float _267 = _257 * _257;
                float _271 = _267 - _262;
                float _272 = _267 - _266;
                if (_271 <= 0.0)
                {
                    _321 = 0.0;
                    _322 = 0.0;
                    _323 = false;
                    break;
                }
                if (cloudHeight < cloudSpans[_229].x)
                {
                    bool _282;
                    if (_219)
                    {
                        _282 = (_267 - (cloudHeight * (cloudHeight + _260))) > 0.0;
                    }
                    else
                    {
                        _282 = false;
                    }
                    if (_282)
                    {
                        _321 = 0.0;
                        _322 = 0.0;
                        _323 = false;
                        break;
                    }
                    _321 = (-_262) / (sqrt(_271) + _257);
                    _322 = (-_266) / (sqrt(_272) + _257);
                    _323 = true;
                    break;
                }
                bool _293 = cloudHeight > _251;
                bool _297;
                if (_293)
                {
                    _297 = _197 >= 0.0;
                }
                else
                {
                    _297 = false;
                }
                if (_297)
                {
                    _321 = 0.0;
                    _322 = 0.0;
                    _323 = false;
                    break;
                }
                float _306;
                if (_293)
                {
                    _306 = _262 / (sqrt(_271) - _257);
                }
                else
                {
                    _306 = 0.0;
                }
                bool _310;
                if (_219)
                {
                    _310 = _272 > 0.0;
                }
                else
                {
                    _310 = false;
                }
                float _319;
                if (_310)
                {
                    _319 = _266 / (sqrt(_272) - _257);
                }
                else
                {
                    _319 = sqrt(_271) - _257;
                }
                _321 = _319;
                _322 = _306;
                _323 = _319 > _306;
                break;
            } while(false);
            _182 = _321;
            _185 = _322;
            _325 = !_323;
        }
        else
        {
            _182 = _181;
            _185 = _184;
            _325 = true;
        }
        if (_325)
        {
            _187 = _186;
            _189 = _188;
            _191 = _190;
            continue;
        }
        float _331 = cloudSpans[_229].y * 0.071428574621677398681640625;
        float _343 = max(0.00999999977648258209228515625, min((1.0 + log(max(0.2799999713897705078125 * (_182 / cloudSpans[_229].y), 1.0))) * 0.00434027798473834991455078125, log(_182 / max(_185, 0.001000000047497451305389404296875)) * 0.00434027798473834991455078125));
        float _345 = (_182 - _185) * 0.16666667163372039794921875;
        float _353 = _185 + (min(min(max(_331, _185 * _343), max(_185 * 0.300000011920928955078125, 0.0059999995864927768707275390625)), _345) * 0.800000011920928955078125);
        vec2 _355;
        vec2 _358;
        float _370;
        _355 = _188;
        _358 = vec2(0.0);
        _370 = 1.0;
        vec2 _356;
        vec2 _359;
        float _361;
        float _363;
        float _365;
        float _367;
        float _369;
        float _371;
        float _373;
        float _360 = 0.0;
        float _362 = -1.0;
        float _364 = 0.0;
        float _366 = 0.0;
        float _368 = -1.0;
        float _372 = _353;
        int _374 = 0;
        for (; _374 < 180; _355 = _356, _358 = _359, _360 = _361, _362 = _363, _364 = _365, _366 = _367, _368 = _369, _370 = _371, _372 = _373, _374++)
        {
            bool _383;
            if (_372 < _182)
            {
                _383 = _370 < 0.00999999977648258209228515625;
            }
            else
            {
                _383 = true;
            }
            if (_383)
            {
                break;
            }
            float _391 = min(min(max(_331, _372 * _343), max(_372 * 0.300000011920928955078125, 0.0059999995864927768707275390625)), _345);
            vec2 _392 = _179.xz;
            vec2 _393 = _392 * _372;
            float _840;
            do
            {
                if (_372 <= 70.0)
                {
                    _840 = 0.0;
                    break;
                }
                float _402 = _372 * 0.00179999996908009052276611328125;
                float _406 = clamp(_372 / max(abs(cloudHeight - cloudSpans[_229].x), 0.00999999977648258209228515625), 1.0, 10.0);
                vec2 _410 = _393 / vec2(max(length(_393), 0.001000000047497451305389404296875));
                float _418 = smoothstep(2.0, 5.0, (_402 * sqrt(_406)) / (0.0078125 / cloudMaps[_229].z));
                float _421 = _393.x;
                float _425 = _393.y;
                vec4 _431 = sin(((cloudWeather[0] * _421) + (cloudWeather[1] * _425)) + cloudWeather[2]);
                int _449 = _229 * 8;
                float _453 = (dot(_431, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _421) + (cloudWeather[4] * _425)) + cloudWeather[5]) + (_431.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_449 + 1].w;
                float _620;
                if (_418 < 1.0)
                {
                    vec2 _458 = _410 * (_402 * _406);
                    vec2 _463 = vec2(-_410.y, _410.x) * _402;
                    vec2 _464 = _458 * 0.375;
                    vec2 _466 = _463 * 0.125;
                    vec2 _467 = (_393 + _464) + _466;
                    bool _472 = _229 < 2;
                    vec4 _480;
                    if (_472)
                    {
                        _480 = cloudWays;
                    }
                    else
                    {
                        _480 = cloudMoreWays;
                    }
                    bool _482 = (_229 - 2 * (_229 / 2)) == 0;
                    vec2 _488;
                    if (_482)
                    {
                        _488 = _480.xy;
                    }
                    else
                    {
                        _488 = _480.zw;
                    }
                    vec4 _165 = textureLod(cloudMap, cloudMaps[_229].xy + (vec2(dot(_467, _488) * cloudMaps[_229].w, dot(_467, vec2(-_488.y, _488.x))) * cloudMaps[_229].z), 0.0);
                    uint _503 = uint(_229);
                    vec2 _510 = (_393 - _464) - _466;
                    vec4 _520;
                    if (_472)
                    {
                        _520 = cloudWays;
                    }
                    else
                    {
                        _520 = cloudMoreWays;
                    }
                    vec2 _526;
                    if (_482)
                    {
                        _526 = _520.xy;
                    }
                    else
                    {
                        _526 = _520.zw;
                    }
                    vec4 _164 = textureLod(cloudMap, cloudMaps[_229].xy + (vec2(dot(_510, _526) * cloudMaps[_229].w, dot(_510, vec2(-_526.y, _526.x))) * cloudMaps[_229].z), 0.0);
                    vec2 _545 = _458 * 0.125;
                    vec2 _547 = _463 * 0.375;
                    vec2 _548 = (_393 + _545) - _547;
                    vec4 _558;
                    if (_472)
                    {
                        _558 = cloudWays;
                    }
                    else
                    {
                        _558 = cloudMoreWays;
                    }
                    vec2 _564;
                    if (_482)
                    {
                        _564 = _558.xy;
                    }
                    else
                    {
                        _564 = _558.zw;
                    }
                    vec4 _163 = textureLod(cloudMap, cloudMaps[_229].xy + (vec2(dot(_548, _564) * cloudMaps[_229].w, dot(_548, vec2(-_564.y, _564.x))) * cloudMaps[_229].z), 0.0);
                    vec2 _584 = (_393 - _545) + _547;
                    vec4 _594;
                    if (_472)
                    {
                        _594 = cloudWays;
                    }
                    else
                    {
                        _594 = cloudMoreWays;
                    }
                    vec2 _600;
                    if (_482)
                    {
                        _600 = _594.xy;
                    }
                    else
                    {
                        _600 = _594.zw;
                    }
                    vec4 _162 = textureLod(cloudMap, cloudMaps[_229].xy + (vec2(dot(_584, _600) * cloudMaps[_229].w, dot(_584, vec2(-_600.y, _600.x))) * cloudMaps[_229].z), 0.0);
                    _620 = (((clamp((_165[_503] - 4.0) + _453, 0.0, 1.0) + clamp((_164[_503] - 4.0) + _453, 0.0, 1.0)) + clamp((_163[_503] - 4.0) + _453, 0.0, 1.0)) + clamp((_162[_503] - 4.0) + _453, 0.0, 1.0)) * 0.25;
                }
                else
                {
                    _620 = 0.0;
                }
                float _765;
                if (_418 > 0.0)
                {
                    vec4 _639;
                    if (_229 < 2)
                    {
                        _639 = cloudWays;
                    }
                    else
                    {
                        _639 = cloudMoreWays;
                    }
                    vec2 _647;
                    if ((_229 - 2 * (_229 / 2)) == 0)
                    {
                        _647 = _639.xy;
                    }
                    else
                    {
                        _647 = _639.zw;
                    }
                    vec3 _663 = vec3(vec2(cloudSuns[_449 + 5].w, cloudSuns[_449 + 6].w) + (vec2(dot(_393, _647) * cloudMaps[_229].w, dot(_393, vec2(-_647.y, _647.x))) * (cloudMaps[_229].z * 0.125)), 0.0);
                    vec3 _666 = fract((_663 * 12.0) + vec3(0.4000000059604644775390625));
                    float _668 = _666.z * 64.0;
                    float _670 = min(floor(_668), 63.0);
                    vec4 _684 = textureLod(cloudNoise, (((vec2(_670 - 8.0 * trunc(_670 / 8.0), floor(_670 * 0.125)) * 66.0) + vec2(1.0)) + (_666.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _693 = fract((_663 * 3.0) + vec3(0.2700000107288360595703125));
                    float _695 = _693.z * 64.0;
                    float _697 = min(floor(_695), 63.0);
                    vec4 _711 = textureLod(cloudNoise, (((vec2(_697 - 8.0 * trunc(_697 / 8.0), floor(_697 * 0.125)) * 66.0) + vec2(1.0)) + (_693.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _721 = fract(_663 + vec3(0.61000001430511474609375));
                    float _723 = _721.z * 64.0;
                    float _725 = min(floor(_723), 63.0);
                    vec4 _739 = textureLod(cloudNoise, (((vec2(_725 - 8.0 * trunc(_725 / 8.0), floor(_725 * 0.125)) * 66.0) + vec2(1.0)) + (_721.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _753 = max(cloudSuns[_449 + 4].w, 0.00999999977648258209228515625);
                    _765 = mix(_620, smoothstep(-_753, _753, ((cloudSuns[_449 + 3].w + _453) - 0.5) + ((((((mix(_684.xy, _684.zw, vec2(_668 - _670)).x + (mix(_711.xy, _711.zw, vec2(_695 - _697)).x * 0.800000011920928955078125)) + (mix(_739.xy, _739.zw, vec2(_723 - _725)).x * 0.60000002384185791015625)) * 0.4166666567325592041015625) - 0.5) * _753) * 3.0)), _418);
                }
                else
                {
                    _765 = _620;
                }
                vec4 _781;
                if (_229 < 2)
                {
                    _781 = cloudWays;
                }
                else
                {
                    _781 = cloudMoreWays;
                }
                vec2 _789;
                if ((_229 - 2 * (_229 / 2)) == 0)
                {
                    _789 = _781.xy;
                }
                else
                {
                    _789 = _781.zw;
                }
                vec3 _808 = fract((vec3(vec2(cloudSuns[_449 + 5].w, cloudSuns[_449 + 6].w) + (vec2(dot(_393, _789) * cloudMaps[_229].w, dot(_393, vec2(-_789.y, _789.x))) * (cloudMaps[_229].z * 0.125)), 0.0) * 39.0) + vec3(0.310000002384185791015625));
                float _810 = _808.z * 64.0;
                float _812 = min(floor(_810), 63.0);
                vec4 _826 = textureLod(cloudNoise, (((vec2(_812 - 8.0 * trunc(_812 / 8.0), floor(_812 * 0.125)) * 66.0) + vec2(1.0)) + (_808.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _840 = clamp(_765 + ((((mix(_826.xy, _826.zw, vec2(_810 - _812)).x - 0.5) * 2.400000095367431640625) * _765) * (1.0 - _765)), 0.0, 1.0);
                break;
            } while(false);
            if (_372 > _368)
            {
                bool _845 = _372 > (_368 + _391);
                float _879;
                if (_845)
                {
                    float _851 = _393.x;
                    float _855 = _393.y;
                    vec4 _861 = sin(((cloudWeather[0] * _851) + (cloudWeather[1] * _855)) + cloudWeather[2]);
                    _879 = dot(_861, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _851) + (cloudWeather[4] * _855)) + cloudWeather[5]) + (_861.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125));
                }
                else
                {
                    _879 = _366;
                }
                float _883 = _372 + max(4.0, _391 * 2.0);
                vec2 _884 = _392 * _883;
                float _887 = _884.x;
                float _891 = _884.y;
                vec4 _897 = sin(((cloudWeather[0] * _887) + (cloudWeather[1] * _891)) + cloudWeather[2]);
                _369 = _883;
                _363 = _845 ? _372 : _368;
                _367 = dot(_897, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _887) + (cloudWeather[4] * _891)) + cloudWeather[5]) + (_897.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125));
                _365 = _879;
            }
            else
            {
                _369 = _368;
                _363 = _362;
                _367 = _366;
                _365 = _364;
            }
            bool _919 = _229 == 0;
            bool _925;
            if (_919)
            {
                _925 = cloudTowers.z > 0.0;
            }
            else
            {
                _925 = false;
            }
            vec2 _1018;
            vec2 _1019;
            float _1020;
            float _1021;
            float _1022;
            vec2 _1023;
            float _1024;
            if (_925)
            {
                vec2 _935 = floor(cloudTowersAt.xy + (_393 * cloudTowers.y));
                vec4 _946 = fract((roundEven(fract(_935 * vec2(0.015625)) * 64.0) + vec2(cloudTowers.w)).xyxy * vec4(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125, 0.109899997711181640625));
                vec4 _951 = _946 + vec4(dot(_946, _946.wzxy + vec4(33.3300018310546875)));
                vec4 _957 = fract((_951.xxyz + _951.yzzw) * _951.zywx);
                vec4 _959 = fract(_957 * vec4(61.700000762939453125, 83.3000030517578125, 47.90000152587890625, 71.09999847412109375));
                float _961 = mix(0.5, 0.7200000286102294921875, _957.x);
                vec2 _966 = vec2(0.5) + ((_957.yz - vec2(0.5)) * (1.0 - _961));
                float _973 = _959.z * 6.283185482025146484375;
                vec2 _980 = ((_935 + _966) - cloudTowersAt.xy) / vec2(cloudTowers.y);
                _1018 = _935;
                _1019 = _966;
                _1020 = _961;
                _1021 = mix(0.60000002384185791015625, 1.0, _959.x);
                _1022 = floor(_959.y * 3.999000072479248046875);
                _1023 = vec2(cos(_973), sin(_973));
                _1024 = min((((cloudTowers.z * 1.2999999523162841796875) - _957.w) + ((clamp(textureLod(cloudMap, cloudMaps[0].xy + (vec2(dot(_980, cloudWays.xy) * cloudMaps[0].w, dot(_980, vec2(-cloudWays.y, cloudWays.x))) * cloudMaps[0].z), 0.0).x - 4.0, 0.0, 1.0) - 0.5) * 0.300000011920928955078125)) * 3.0, 1.0);
            }
            else
            {
                _1018 = vec2(0.0);
                _1019 = vec2(0.0);
                _1020 = 1.0;
                _1021 = 1.0;
                _1022 = 0.0;
                _1023 = vec2(0.0);
                _1024 = -1.0;
            }
            vec3 _1025 = _179 * _372;
            float _1028 = cloudRadius + cloudHeight;
            float _1032 = _372 * (((2.0 * _1028) * _197) + _372);
            float _1039 = cloudHeight + (_1032 / (sqrt(max((_1028 * _1028) + _1032, 0.0)) + _1028));
            float _1344;
            do
            {
                float _1044 = _1039 - cloudSpans[_229].x;
                float _1050;
                if (_919)
                {
                    _1050 = cloudTowers.x;
                }
                else
                {
                    _1050 = 1.0;
                }
                float _1052 = _1044 / (cloudSpans[_229].y * _1050);
                bool _1059;
                if (_1052 > 0.0)
                {
                    _1059 = _1039 >= (cloudSpans[_229].x + cloudSpans[_229].y);
                }
                else
                {
                    _1059 = true;
                }
                if (_1059)
                {
                    _1344 = 0.0;
                    break;
                }
                float _1062 = smoothstep(70.0, 260.0, _372);
                bool _1067;
                if (_1062 > 0.0)
                {
                    _1067 = _1052 < 1.0;
                }
                else
                {
                    _1067 = false;
                }
                float _1095;
                if (_1067)
                {
                    float _1071 = mix(0.4000000059604644775390625, 1.0, _840);
                    float _1080 = ((_840 * 0.949999988079071044921875) * clamp(_1052 * 9.0, 0.0, 1.0)) * clamp((_1071 - _1052) / (_1071 * 0.550000011920928955078125), 0.0, 1.0);
                    float _1081 = _1080 * 0.5;
                    _1095 = mix(min((-log(1.0 - (0.9900000095367431640625 * _1080))) / max((cloudSpans[_229].y * cloudSpans[_229].z) * 0.5, 0.001000000047497451305389404296875), _1081), _1081, pow(_1080, 8.0));
                }
                else
                {
                    _1095 = 0.0;
                }
                if (_1062 >= 1.0)
                {
                    _1344 = _1095;
                    break;
                }
                float _1167;
                if (_1052 < 1.0)
                {
                    vec2 _1102 = _1025.xz;
                    int _1103 = _229 * 8;
                    vec4 _1121;
                    if (_229 < 2)
                    {
                        _1121 = cloudWays;
                    }
                    else
                    {
                        _1121 = cloudMoreWays;
                    }
                    vec2 _1129;
                    if ((_229 - 2 * (_229 / 2)) == 0)
                    {
                        _1129 = _1121.xy;
                    }
                    else
                    {
                        _1129 = _1121.zw;
                    }
                    vec4 _161 = textureLod(cloudMap, cloudMaps[_229].xy + (vec2(dot(_1102, _1129) * cloudMaps[_229].w, dot(_1102, vec2(-_1129.y, _1129.x))) * cloudMaps[_229].z), 0.0);
                    float _1151 = clamp((_161[uint(_229)] - 4.0) + (mix(_365, _367, (_372 - _363) / (_369 - _363)) * cloudSuns[_1103 + 1].w), 0.0, 1.0);
                    float _1152 = mix(0.25, 1.0, _1151);
                    _1167 = (clamp(((_1151 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_1103].w, 0.0, 1.0) * clamp(_1052 * 9.0, 0.0, 1.0)) * clamp((_1152 - _1052) / (_1152 * 0.550000011920928955078125), 0.0, 1.0);
                }
                else
                {
                    _1167 = 0.0;
                }
                float _1250;
                if (_1024 > 0.0)
                {
                    float _1249;
                    do
                    {
                        vec2 _1186 = (((cloudTowersAt.xy + (_1025.xz * cloudTowers.y)) - _1018) - _1019) / vec2(_1020);
                        float _1187 = _1186.x;
                        float _1190 = _1186.y;
                        vec3 _1200 = vec3((_1187 * _1023.x) - (_1190 * _1023.y), (_1187 * _1023.y) + (_1190 * _1023.x), ((_1044 / cloudSpans[_229].y) / _1021) - 0.5) + vec3(0.5);
                        bool _1208;
                        if (!any(lessThan(_1200, vec3(0.0))))
                        {
                            _1208 = any(greaterThanEqual(_1200, vec3(1.0)));
                        }
                        else
                        {
                            _1208 = true;
                        }
                        if (_1208)
                        {
                            _1249 = -1.0;
                            break;
                        }
                        float _1214 = max((_1200.z * 64.0) - 0.5, 0.0);
                        float _1219 = floor(_1214) + (floor(_1022 * 0.5) * 64.0);
                        vec4 _1233 = textureLod(towerShapes, (((vec2(_1219 - 16.0 * trunc(_1219 / 16.0), floor(_1219 * 0.0625)) * 66.0) + vec2(1.0)) + (_1200.xy * 64.0)) * vec2(0.000946969725191593170166015625, 0.00189393945038318634033203125), 0.0);
                        vec2 _1241;
                        if ((_1022 - 2.0 * trunc(_1022 / 2.0)) < 0.5)
                        {
                            _1241 = _1233.xy;
                        }
                        else
                        {
                            _1241 = _1233.zw;
                        }
                        _1249 = (mix(_1241.x, _1241.y, fract(_1214)) - 1.0) + (_1024 * 0.5);
                        break;
                    } while(false);
                    _1250 = _1249;
                }
                else
                {
                    _1250 = -1.0;
                }
                bool _1255;
                if (_1167 <= 0.0199999995529651641845703125)
                {
                    _1255 = _1250 <= (-0.1500000059604644775390625);
                }
                else
                {
                    _1255 = false;
                }
                if (_1255)
                {
                    _1344 = _1095 * _1062;
                    break;
                }
                vec2 _1259 = _1025.xz;
                vec4 _1268;
                if (_229 < 2)
                {
                    _1268 = cloudWays;
                }
                else
                {
                    _1268 = cloudMoreWays;
                }
                vec2 _1276;
                if ((_229 - 2 * (_229 / 2)) == 0)
                {
                    _1276 = _1268.xy;
                }
                else
                {
                    _1276 = _1268.zw;
                }
                vec3 _1290 = vec3(dot(_1259, _1276) * cloudMaps[_229].w, dot(_1259, vec2(-_1276.y, _1276.x)), _1044) * cloudShapes[_229].w;
                vec3 _1298 = fract(cloudShapes[_229].xyz + vec3(dot(_1290, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_1290, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_1290, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375))));
                float _1300 = _1298.z * 64.0;
                float _1302 = min(floor(_1300), 63.0);
                vec4 _1316 = textureLod(cloudNoise, (((vec2(_1302 - 8.0 * trunc(_1302 / 8.0), floor(_1302 * 0.125)) * 66.0) + vec2(1.0)) + (_1298.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec2 _1321 = mix(_1316.xy, _1316.zw, vec2(_1300 - _1302));
                float _1332;
                if (_1167 > 0.0199999995529651641845703125)
                {
                    _1332 = clamp(((_1321.x - 1.0) + _1167) / max(_1167, 0.0500000007450580596923828125), 0.0, 1.0);
                }
                else
                {
                    _1332 = 0.0;
                }
                _1344 = mix(max(_1332, clamp((_1250 + ((_1321.x - 0.5) * 0.300000011920928955078125)) * 4.0, 0.0, 1.0) * clamp(_1052 * 9.0, 0.0, 1.0)), _1095, _1062);
                break;
            } while(false);
            if (_1344 <= 0.0)
            {
                _356 = _355;
                _359 = _358;
                _361 = 0.0;
                _371 = _370;
                _373 = _372 + (_391 * 1.60000002384185791015625);
                continue;
            }
            float _1356 = (_360 > 0.0) ? _360 : 1.0;
            float _1359 = (_391 * _1356) * mix(1.0, 1.0, _370);
            float _1367 = exp(((-(_1344 * smoothstep(0.0, cloudSuns[2].w + 9.9999997473787516355514526367188e-06, _372))) * cloudSpans[_229].z) * _1359);
            float _1369 = _370 * (1.0 - _1367);
            float _1382;
            if (_355.x > 0.0)
            {
                _1382 = _355.x;
            }
            else
            {
                _1382 = max(_372, 9.9999997473787516355514526367188e-05);
            }
            float _1383 = _372 + _1359;
            float _1390;
            if ((_1369 * _186) > 0.00999999977648258209228515625)
            {
                _1390 = _1383;
            }
            else
            {
                _1390 = _355.y;
            }
            _356 = vec2(_1382, _1390);
            _359 = _358 + (vec2(_372 + (_1359 * 0.5), 1.0) * _1369);
            _361 = min(_1356 * 1.60000002384185791015625, 1.0);
            _371 = _370 * _1367;
            _373 = _1383;
        }
        float _1403;
        vec2 _1404;
        if (_358.y > 0.0)
        {
            _1403 = _186 * _370;
            _1404 = _190 + ((vec2(_358.x / _358.y, 1.0) * _358.y) * _186);
        }
        else
        {
            _1403 = _186;
            _1404 = _190;
        }
        _187 = _1403;
        _189 = _355;
        _191 = _1404;
    }
    float _1412;
    if (_190.y > 0.001000000047497451305389404296875)
    {
        _1412 = _190.x / _190.y;
    }
    else
    {
        _1412 = 0.0;
    }
    finalColor = vec4(_1412, min(_188.x, _1412), max(_188.y, _1412), 1.0);
}
