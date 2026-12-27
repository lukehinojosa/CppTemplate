// Made from cloud_far.frag.hlsl by tools/build_shaders.py; edit that file instead. fdd36b1f8cf5243f
float _154;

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
    vec3 _187 = normalize((rayCorner + (rayAcross * pass_TEXCOORD0.x)) + (rayAlong * pass_TEXCOORD0.y));
    vec2 _196;
    vec2 _198;
    _196 = vec2(0.0);
    _198 = vec2(0.0);
    float _190;
    float _193;
    float _195;
    vec2 _197;
    vec2 _199;
    float _189;
    float _192;
    float _194 = 1.0;
    int _200 = 0;
    for (; _200 < 4; _189 = _190, _192 = _193, _194 = _195, _196 = _197, _198 = _199, _200++)
    {
        float _205 = _187.y;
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
        bool _251;
        if (!_246)
        {
            _251 = _194 < 0.00999999977648258209228515625;
        }
        else
        {
            _251 = true;
        }
        bool _333;
        if (!_251)
        {
            float _259 = cloudSpans[_237].x + cloudSpans[_237].y;
            float _329;
            float _330;
            bool _331;
            do
            {
                float _265 = (cloudRadius + cloudHeight) * _205;
                float _268 = 2.0 * cloudRadius;
                float _270 = (cloudHeight - _259) * ((cloudHeight + _259) + _268);
                float _274 = (cloudHeight - cloudSpans[_237].x) * ((cloudHeight + cloudSpans[_237].x) + _268);
                float _275 = _265 * _265;
                float _279 = _275 - _270;
                float _280 = _275 - _274;
                if (_279 <= 0.0)
                {
                    _329 = 0.0;
                    _330 = 0.0;
                    _331 = false;
                    break;
                }
                if (cloudHeight < cloudSpans[_237].x)
                {
                    bool _290;
                    if (_227)
                    {
                        _290 = (_275 - (cloudHeight * (cloudHeight + _268))) > 0.0;
                    }
                    else
                    {
                        _290 = false;
                    }
                    if (_290)
                    {
                        _329 = 0.0;
                        _330 = 0.0;
                        _331 = false;
                        break;
                    }
                    _329 = (-_270) / (sqrt(_279) + _265);
                    _330 = (-_274) / (sqrt(_280) + _265);
                    _331 = true;
                    break;
                }
                bool _301 = cloudHeight > _259;
                bool _305;
                if (_301)
                {
                    _305 = _205 >= 0.0;
                }
                else
                {
                    _305 = false;
                }
                if (_305)
                {
                    _329 = 0.0;
                    _330 = 0.0;
                    _331 = false;
                    break;
                }
                float _314;
                if (_301)
                {
                    _314 = _270 / (sqrt(_279) - _265);
                }
                else
                {
                    _314 = 0.0;
                }
                bool _318;
                if (_227)
                {
                    _318 = _280 > 0.0;
                }
                else
                {
                    _318 = false;
                }
                float _327;
                if (_318)
                {
                    _327 = _274 / (sqrt(_280) - _265);
                }
                else
                {
                    _327 = sqrt(_279) - _265;
                }
                _329 = _327;
                _330 = _314;
                _331 = _327 > _314;
                break;
            } while(false);
            _190 = _329;
            _193 = _330;
            _333 = !_331;
        }
        else
        {
            _190 = _189;
            _193 = _192;
            _333 = true;
        }
        if (_333)
        {
            _195 = _194;
            _197 = _196;
            _199 = _198;
            continue;
        }
        float _339 = cloudSpans[_237].y * 0.071428574621677398681640625;
        float _351 = max(0.00999999977648258209228515625, min((1.0 + log(max(0.2799999713897705078125 * (_190 / cloudSpans[_237].y), 1.0))) * 0.00434027798473834991455078125, log(_190 / max(_193, 0.001000000047497451305389404296875)) * 0.00434027798473834991455078125));
        float _353 = (_190 - _193) * 0.16666667163372039794921875;
        float _361 = _193 + (min(min(max(_339, _193 * _351), max(_193 * 0.300000011920928955078125, 0.0059999995864927768707275390625)), _353) * 0.800000011920928955078125);
        vec2 _363;
        vec2 _366;
        float _378;
        _363 = _196;
        _366 = vec2(0.0);
        _378 = 1.0;
        vec2 _364;
        vec2 _367;
        float _369;
        float _371;
        float _373;
        float _375;
        float _377;
        float _379;
        float _381;
        float _368 = 0.0;
        float _370 = -1.0;
        float _372 = 0.0;
        float _374 = 0.0;
        float _376 = -1.0;
        float _380 = _361;
        int _382 = 0;
        for (; _382 < 180; _363 = _364, _366 = _367, _368 = _369, _370 = _371, _372 = _373, _374 = _375, _376 = _377, _378 = _379, _380 = _381, _382++)
        {
            bool _391;
            if (_380 < _190)
            {
                _391 = _378 < 0.00999999977648258209228515625;
            }
            else
            {
                _391 = true;
            }
            if (_391)
            {
                break;
            }
            float _399 = min(min(max(_339, _380 * _351), max(_380 * 0.300000011920928955078125, 0.0059999995864927768707275390625)), _353);
            vec2 _400 = _187.xz;
            vec2 _401 = _400 * _380;
            float _993;
            do
            {
                if (_380 <= 70.0)
                {
                    _993 = 0.0;
                    break;
                }
                float _410 = _380 * 0.00179999996908009052276611328125;
                float _414 = clamp(_380 / max(abs(cloudHeight - cloudSpans[_237].x), 0.00999999977648258209228515625), 1.0, 10.0);
                vec2 _418 = _401 / vec2(max(length(_401), 0.001000000047497451305389404296875));
                float _426 = smoothstep(2.0, 5.0, (_410 * sqrt(_414)) / (0.0078125 / cloudMaps[_237].z));
                float _429 = _401.x;
                float _433 = _401.y;
                vec4 _439 = sin(((cloudWeather[0] * _429) + (cloudWeather[1] * _433)) + cloudWeather[2]);
                float _455;
                _455 = 0.0;
                for (int _458 = 0; _458 < cloudPaintedCount; )
                {
                    vec2 _470 = (_401 - cloudPainted[_458].xy) * cloudPainted[_458].z;
                    float _473 = clamp(1.0 - dot(_470, _470), 0.0, 1.0);
                    _455 += ((cloudPainted[_458].w * _473) * _473);
                    _458++;
                    continue;
                }
                int _482 = _237 * 8;
                float _486 = ((dot(_439, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _429) + (cloudWeather[4] * _433)) + cloudWeather[5]) + (_439.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) + _455) * cloudSuns[_482 + 1].w;
                float _773;
                if (_426 < 1.0)
                {
                    vec2 _491 = _418 * (_410 * _414);
                    vec2 _496 = vec2(-_418.y, _418.x) * _410;
                    vec2 _497 = _491 * 0.375;
                    vec2 _499 = _496 * 0.125;
                    vec2 _500 = (_401 + _497) + _499;
                    bool _503 = _237 < 2;
                    vec4 _511;
                    if (_503)
                    {
                        _511 = cloudWays;
                    }
                    else
                    {
                        _511 = cloudMoreWays;
                    }
                    bool _513 = (_237 - 2 * (_237 / 2)) == 0;
                    vec2 _519;
                    if (_513)
                    {
                        _519 = _511.xy;
                    }
                    else
                    {
                        _519 = _511.zw;
                    }
                    float _546;
                    bool _547;
                    vec2 _531 = cloudMaps[_237].xy + (vec2(dot(_500, _519) * cloudMaps[_237].w, dot(_500, vec2(-_519.y, _519.x))) * cloudMaps[_237].z);
                    vec4 _173 = textureLod(cloudMap, _531, 0.0);
                    uint _536 = uint(_237);
                    float _573;
                    do
                    {
                        _546 = cloudSuns[_482 + 7].w;
                        _547 = _546 <= 0.0;
                        if (_547)
                        {
                            _573 = 1.0;
                            break;
                        }
                        float _550 = _531.x;
                        float _552 = _531.y;
                        _573 = 1.0 - ((_546 * 0.800000011920928955078125) * (0.5 - (0.5 * sin((295.309722900390625 * _552) + (1.7000000476837158203125 * (sin(6.283185482025146484375 * ((7.0 * _550) + (3.0 * _552))) + (0.60000002384185791015625 * sin(6.283185482025146484375 * ((17.0 * _550) - (5.0 * _552))))))))));
                        break;
                    } while(false);
                    vec2 _576 = (_401 - _497) - _499;
                    vec4 _584;
                    if (_503)
                    {
                        _584 = cloudWays;
                    }
                    else
                    {
                        _584 = cloudMoreWays;
                    }
                    vec2 _590;
                    if (_513)
                    {
                        _590 = _584.xy;
                    }
                    else
                    {
                        _590 = _584.zw;
                    }
                    vec2 _600 = cloudMaps[_237].xy + (vec2(dot(_576, _590) * cloudMaps[_237].w, dot(_576, vec2(-_590.y, _590.x))) * cloudMaps[_237].z);
                    vec4 _172 = textureLod(cloudMap, _600, 0.0);
                    float _637;
                    do
                    {
                        if (_547)
                        {
                            _637 = 1.0;
                            break;
                        }
                        float _614 = _600.x;
                        float _616 = _600.y;
                        _637 = 1.0 - ((_546 * 0.800000011920928955078125) * (0.5 - (0.5 * sin((295.309722900390625 * _616) + (1.7000000476837158203125 * (sin(6.283185482025146484375 * ((7.0 * _614) + (3.0 * _616))) + (0.60000002384185791015625 * sin(6.283185482025146484375 * ((17.0 * _614) - (5.0 * _616))))))))));
                        break;
                    } while(false);
                    vec2 _640 = _491 * 0.125;
                    vec2 _642 = _496 * 0.375;
                    vec2 _643 = (_401 + _640) - _642;
                    vec4 _651;
                    if (_503)
                    {
                        _651 = cloudWays;
                    }
                    else
                    {
                        _651 = cloudMoreWays;
                    }
                    vec2 _657;
                    if (_513)
                    {
                        _657 = _651.xy;
                    }
                    else
                    {
                        _657 = _651.zw;
                    }
                    vec2 _667 = cloudMaps[_237].xy + (vec2(dot(_643, _657) * cloudMaps[_237].w, dot(_643, vec2(-_657.y, _657.x))) * cloudMaps[_237].z);
                    vec4 _171 = textureLod(cloudMap, _667, 0.0);
                    float _704;
                    do
                    {
                        if (_547)
                        {
                            _704 = 1.0;
                            break;
                        }
                        float _681 = _667.x;
                        float _683 = _667.y;
                        _704 = 1.0 - ((_546 * 0.800000011920928955078125) * (0.5 - (0.5 * sin((295.309722900390625 * _683) + (1.7000000476837158203125 * (sin(6.283185482025146484375 * ((7.0 * _681) + (3.0 * _683))) + (0.60000002384185791015625 * sin(6.283185482025146484375 * ((17.0 * _681) - (5.0 * _683))))))))));
                        break;
                    } while(false);
                    vec2 _708 = (_401 - _640) + _642;
                    vec4 _716;
                    if (_503)
                    {
                        _716 = cloudWays;
                    }
                    else
                    {
                        _716 = cloudMoreWays;
                    }
                    vec2 _722;
                    if (_513)
                    {
                        _722 = _716.xy;
                    }
                    else
                    {
                        _722 = _716.zw;
                    }
                    vec2 _732 = cloudMaps[_237].xy + (vec2(dot(_708, _722) * cloudMaps[_237].w, dot(_708, vec2(-_722.y, _722.x))) * cloudMaps[_237].z);
                    vec4 _170 = textureLod(cloudMap, _732, 0.0);
                    float _769;
                    do
                    {
                        if (_547)
                        {
                            _769 = 1.0;
                            break;
                        }
                        float _746 = _732.x;
                        float _748 = _732.y;
                        _769 = 1.0 - ((_546 * 0.800000011920928955078125) * (0.5 - (0.5 * sin((295.309722900390625 * _748) + (1.7000000476837158203125 * (sin(6.283185482025146484375 * ((7.0 * _746) + (3.0 * _748))) + (0.60000002384185791015625 * sin(6.283185482025146484375 * ((17.0 * _746) - (5.0 * _748))))))))));
                        break;
                    } while(false);
                    _773 = ((((clamp((_173[_536] - 4.0) + _486, 0.0, 1.0) * _573) + (clamp((_172[_536] - 4.0) + _486, 0.0, 1.0) * _637)) + (clamp((_171[_536] - 4.0) + _486, 0.0, 1.0) * _704)) + (clamp((_170[_536] - 4.0) + _486, 0.0, 1.0) * _769)) * 0.25;
                }
                else
                {
                    _773 = 0.0;
                }
                float _918;
                if (_426 > 0.0)
                {
                    vec4 _792;
                    if (_237 < 2)
                    {
                        _792 = cloudWays;
                    }
                    else
                    {
                        _792 = cloudMoreWays;
                    }
                    vec2 _800;
                    if ((_237 - 2 * (_237 / 2)) == 0)
                    {
                        _800 = _792.xy;
                    }
                    else
                    {
                        _800 = _792.zw;
                    }
                    vec3 _816 = vec3(vec2(cloudSuns[_482 + 5].w, cloudSuns[_482 + 6].w) + (vec2(dot(_401, _800) * cloudMaps[_237].w, dot(_401, vec2(-_800.y, _800.x))) * (cloudMaps[_237].z * 0.125)), 0.0);
                    vec3 _819 = fract((_816 * 12.0) + vec3(0.4000000059604644775390625));
                    float _821 = _819.z * 64.0;
                    float _823 = min(floor(_821), 63.0);
                    vec4 _837 = textureLod(cloudNoise, (((vec2(_823 - 8.0 * trunc(_823 / 8.0), floor(_823 * 0.125)) * 66.0) + vec2(1.0)) + (_819.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _846 = fract((_816 * 3.0) + vec3(0.2700000107288360595703125));
                    float _848 = _846.z * 64.0;
                    float _850 = min(floor(_848), 63.0);
                    vec4 _864 = textureLod(cloudNoise, (((vec2(_850 - 8.0 * trunc(_850 / 8.0), floor(_850 * 0.125)) * 66.0) + vec2(1.0)) + (_846.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _874 = fract(_816 + vec3(0.61000001430511474609375));
                    float _876 = _874.z * 64.0;
                    float _878 = min(floor(_876), 63.0);
                    vec4 _892 = textureLod(cloudNoise, (((vec2(_878 - 8.0 * trunc(_878 / 8.0), floor(_878 * 0.125)) * 66.0) + vec2(1.0)) + (_874.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _906 = max(cloudSuns[_482 + 4].w, 0.00999999977648258209228515625);
                    _918 = mix(_773, smoothstep(-_906, _906, ((cloudSuns[_482 + 3].w + _486) - 0.5) + ((((((mix(_837.xy, _837.zw, vec2(_821 - _823)).x + (mix(_864.xy, _864.zw, vec2(_848 - _850)).x * 0.800000011920928955078125)) + (mix(_892.xy, _892.zw, vec2(_876 - _878)).x * 0.60000002384185791015625)) * 0.4166666567325592041015625) - 0.5) * _906) * 3.0)), _426);
                }
                else
                {
                    _918 = _773;
                }
                vec4 _934;
                if (_237 < 2)
                {
                    _934 = cloudWays;
                }
                else
                {
                    _934 = cloudMoreWays;
                }
                vec2 _942;
                if ((_237 - 2 * (_237 / 2)) == 0)
                {
                    _942 = _934.xy;
                }
                else
                {
                    _942 = _934.zw;
                }
                vec3 _961 = fract((vec3(vec2(cloudSuns[_482 + 5].w, cloudSuns[_482 + 6].w) + (vec2(dot(_401, _942) * cloudMaps[_237].w, dot(_401, vec2(-_942.y, _942.x))) * (cloudMaps[_237].z * 0.125)), 0.0) * 39.0) + vec3(0.310000002384185791015625));
                float _963 = _961.z * 64.0;
                float _965 = min(floor(_963), 63.0);
                vec4 _979 = textureLod(cloudNoise, (((vec2(_965 - 8.0 * trunc(_965 / 8.0), floor(_965 * 0.125)) * 66.0) + vec2(1.0)) + (_961.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _993 = clamp(_918 + ((((mix(_979.xy, _979.zw, vec2(_963 - _965)).x - 0.5) * 2.400000095367431640625) * _918) * (1.0 - _918)), 0.0, 1.0);
                break;
            } while(false);
            if (_380 > _376)
            {
                bool _998 = _380 > (_376 + _399);
                float _1057;
                if (_998)
                {
                    float _1004 = _401.x;
                    float _1008 = _401.y;
                    vec4 _1014 = sin(((cloudWeather[0] * _1004) + (cloudWeather[1] * _1008)) + cloudWeather[2]);
                    float _1030;
                    _1030 = 0.0;
                    for (int _1033 = 0; _1033 < cloudPaintedCount; )
                    {
                        vec2 _1045 = (_401 - cloudPainted[_1033].xy) * cloudPainted[_1033].z;
                        float _1048 = clamp(1.0 - dot(_1045, _1045), 0.0, 1.0);
                        _1030 += ((cloudPainted[_1033].w * _1048) * _1048);
                        _1033++;
                        continue;
                    }
                    _1057 = (dot(_1014, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _1004) + (cloudWeather[4] * _1008)) + cloudWeather[5]) + (_1014.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) + _1030;
                }
                else
                {
                    _1057 = _374;
                }
                float _1065 = _380 + max((cloudPaintedCount > 0) ? 0.5 : 4.0, _399 * 2.0);
                vec2 _1066 = _400 * _1065;
                float _1069 = _1066.x;
                float _1073 = _1066.y;
                vec4 _1079 = sin(((cloudWeather[0] * _1069) + (cloudWeather[1] * _1073)) + cloudWeather[2]);
                float _1095;
                _1095 = 0.0;
                for (int _1098 = 0; _1098 < cloudPaintedCount; )
                {
                    vec2 _1108 = (_1066 - cloudPainted[_1098].xy) * cloudPainted[_1098].z;
                    float _1111 = clamp(1.0 - dot(_1108, _1108), 0.0, 1.0);
                    _1095 += ((cloudPainted[_1098].w * _1111) * _1111);
                    _1098++;
                    continue;
                }
                _377 = _1065;
                _371 = _998 ? _380 : _376;
                _375 = (dot(_1079, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _1069) + (cloudWeather[4] * _1073)) + cloudWeather[5]) + (_1079.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) + _1095;
                _373 = _1057;
            }
            else
            {
                _377 = _376;
                _371 = _370;
                _375 = _374;
                _373 = _372;
            }
            bool _1124 = _237 == 0;
            bool _1130;
            if (_1124)
            {
                _1130 = cloudTowers.z > 0.0;
            }
            else
            {
                _1130 = false;
            }
            vec2 _1223;
            vec2 _1224;
            float _1225;
            float _1226;
            float _1227;
            vec2 _1228;
            float _1229;
            if (_1130)
            {
                vec2 _1140 = floor(cloudTowersAt.xy + (_401 * cloudTowers.y));
                vec4 _1151 = fract((roundEven(fract(_1140 * vec2(0.015625)) * 64.0) + vec2(cloudTowers.w)).xyxy * vec4(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125, 0.109899997711181640625));
                vec4 _1156 = _1151 + vec4(dot(_1151, _1151.wzxy + vec4(33.3300018310546875)));
                vec4 _1162 = fract((_1156.xxyz + _1156.yzzw) * _1156.zywx);
                vec4 _1164 = fract(_1162 * vec4(61.700000762939453125, 83.3000030517578125, 47.90000152587890625, 71.09999847412109375));
                float _1166 = mix(0.5, 0.7200000286102294921875, _1162.x);
                vec2 _1171 = vec2(0.5) + ((_1162.yz - vec2(0.5)) * (1.0 - _1166));
                float _1178 = _1164.z * 6.283185482025146484375;
                vec2 _1185 = ((_1140 + _1171) - cloudTowersAt.xy) / vec2(cloudTowers.y);
                _1223 = _1140;
                _1224 = _1171;
                _1225 = _1166;
                _1226 = mix(0.60000002384185791015625, 1.0, _1164.x);
                _1227 = floor(_1164.y * 3.999000072479248046875);
                _1228 = vec2(cos(_1178), sin(_1178));
                _1229 = min((((cloudTowers.z * 1.2999999523162841796875) - _1162.w) + ((clamp(textureLod(cloudMap, cloudMaps[0].xy + (vec2(dot(_1185, cloudWays.xy) * cloudMaps[0].w, dot(_1185, vec2(-cloudWays.y, cloudWays.x))) * cloudMaps[0].z), 0.0).x - 4.0, 0.0, 1.0) - 0.5) * 0.300000011920928955078125)) * 3.0, 1.0);
            }
            else
            {
                _1223 = vec2(0.0);
                _1224 = vec2(0.0);
                _1225 = 1.0;
                _1226 = 1.0;
                _1227 = 0.0;
                _1228 = vec2(0.0);
                _1229 = -1.0;
            }
            vec3 _1230 = _187 * _380;
            float _1233 = cloudRadius + cloudHeight;
            float _1237 = _380 * (((2.0 * _1233) * _205) + _380);
            float _1244 = cloudHeight + (_1237 / (sqrt(max((_1233 * _1233) + _1237, 0.0)) + _1233));
            float _1592;
            do
            {
                float _1249 = _1244 - cloudSpans[_237].x;
                float _1255;
                if (_1124)
                {
                    _1255 = cloudTowers.x;
                }
                else
                {
                    _1255 = 1.0;
                }
                float _1257 = _1249 / (cloudSpans[_237].y * _1255);
                bool _1264;
                if (_1257 > 0.0)
                {
                    _1264 = _1244 >= (cloudSpans[_237].x + cloudSpans[_237].y);
                }
                else
                {
                    _1264 = true;
                }
                if (_1264)
                {
                    _1592 = 0.0;
                    break;
                }
                float _1267 = smoothstep(70.0, 260.0, _380);
                bool _1272;
                if (_1267 > 0.0)
                {
                    _1272 = _1257 < 1.0;
                }
                else
                {
                    _1272 = false;
                }
                float _1300;
                if (_1272)
                {
                    float _1276 = mix(0.4000000059604644775390625, 1.0, _993);
                    float _1285 = ((_993 * 0.949999988079071044921875) * clamp(_1257 * 9.0, 0.0, 1.0)) * clamp((_1276 - _1257) / (_1276 * 0.550000011920928955078125), 0.0, 1.0);
                    float _1286 = _1285 * 0.5;
                    _1300 = mix(min((-log(1.0 - (0.9900000095367431640625 * _1285))) / max((cloudSpans[_237].y * cloudSpans[_237].z) * 0.5, 0.001000000047497451305389404296875), _1286), _1286, pow(_1285, 8.0));
                }
                else
                {
                    _1300 = 0.0;
                }
                if (_1267 >= 1.0)
                {
                    _1592 = _1300;
                    break;
                }
                float _1409;
                float _1410;
                if (_1257 < 1.0)
                {
                    vec2 _1307 = _1230.xz;
                    int _1308 = _237 * 8;
                    vec4 _1324;
                    if (_237 < 2)
                    {
                        _1324 = cloudWays;
                    }
                    else
                    {
                        _1324 = cloudMoreWays;
                    }
                    vec2 _1332;
                    if ((_237 - 2 * (_237 / 2)) == 0)
                    {
                        _1332 = _1324.xy;
                    }
                    else
                    {
                        _1332 = _1324.zw;
                    }
                    vec2 _1346 = cloudMaps[_237].xy + (vec2(dot(_1307, _1332) * cloudMaps[_237].w, dot(_1307, vec2(-_1332.y, _1332.x))) * cloudMaps[_237].z);
                    vec4 _169 = textureLod(cloudMap, _1346, 0.0);
                    float _1388;
                    do
                    {
                        int _1359 = _1308 + 7;
                        if (cloudSuns[_1359].w <= 0.0)
                        {
                            _1388 = 1.0;
                            break;
                        }
                        float _1365 = _1346.x;
                        float _1367 = _1346.y;
                        _1388 = 1.0 - ((cloudSuns[_1359].w * 0.800000011920928955078125) * (0.5 - (0.5 * sin((295.309722900390625 * _1367) + (1.7000000476837158203125 * (sin(6.283185482025146484375 * ((7.0 * _1365) + (3.0 * _1367))) + (0.60000002384185791015625 * sin(6.283185482025146484375 * ((17.0 * _1365) - (5.0 * _1367))))))))));
                        break;
                    } while(false);
                    float _1389 = clamp((_169[uint(_237)] - 4.0) + (mix(_373, _375, (_380 - _371) / (_377 - _371)) * cloudSuns[_1308 + 1].w), 0.0, 1.0) * _1388;
                    float _1390 = mix(0.25, 1.0, _1389);
                    float _1396 = clamp(((_1389 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_1308].w, 0.0, 1.0);
                    _1409 = smoothstep(0.0, 0.449999988079071044921875, _1396);
                    _1410 = (_1396 * clamp((_1257 - (0.100000001490116119384765625 * (1.0 - _1389))) * 9.0, 0.0, 1.0)) * clamp((_1390 - _1257) / (_1390 * 0.550000011920928955078125), 0.0, 1.0);
                }
                else
                {
                    _1409 = 1.0;
                    _1410 = 0.0;
                }
                float _1493;
                if (_1229 > 0.0)
                {
                    float _1492;
                    do
                    {
                        vec2 _1429 = (((cloudTowersAt.xy + (_1230.xz * cloudTowers.y)) - _1223) - _1224) / vec2(_1225);
                        float _1430 = _1429.x;
                        float _1433 = _1429.y;
                        vec3 _1443 = vec3((_1430 * _1228.x) - (_1433 * _1228.y), (_1430 * _1228.y) + (_1433 * _1228.x), ((_1249 / cloudSpans[_237].y) / _1226) - 0.5) + vec3(0.5);
                        bool _1451;
                        if (!any(lessThan(_1443, vec3(0.0))))
                        {
                            _1451 = any(greaterThanEqual(_1443, vec3(1.0)));
                        }
                        else
                        {
                            _1451 = true;
                        }
                        if (_1451)
                        {
                            _1492 = -1.0;
                            break;
                        }
                        float _1457 = max((_1443.z * 64.0) - 0.5, 0.0);
                        float _1462 = floor(_1457) + (floor(_1227 * 0.5) * 64.0);
                        vec4 _1476 = textureLod(towerShapes, (((vec2(_1462 - 16.0 * trunc(_1462 / 16.0), floor(_1462 * 0.0625)) * 66.0) + vec2(1.0)) + (_1443.xy * 64.0)) * vec2(0.000946969725191593170166015625, 0.00189393945038318634033203125), 0.0);
                        vec2 _1484;
                        if ((_1227 - 2.0 * trunc(_1227 / 2.0)) < 0.5)
                        {
                            _1484 = _1476.xy;
                        }
                        else
                        {
                            _1484 = _1476.zw;
                        }
                        _1492 = (mix(_1484.x, _1484.y, fract(_1457)) - 1.0) + (_1229 * 0.5);
                        break;
                    } while(false);
                    _1493 = _1492;
                }
                else
                {
                    _1493 = -1.0;
                }
                bool _1498;
                if (_1410 <= 0.0199999995529651641845703125)
                {
                    _1498 = _1493 <= (-0.119999997317790985107421875);
                }
                else
                {
                    _1498 = false;
                }
                if (_1498)
                {
                    _1592 = _1300 * _1267;
                    break;
                }
                vec2 _1502 = _1230.xz;
                vec4 _1511;
                if (_237 < 2)
                {
                    _1511 = cloudWays;
                }
                else
                {
                    _1511 = cloudMoreWays;
                }
                vec2 _1519;
                if ((_237 - 2 * (_237 / 2)) == 0)
                {
                    _1519 = _1511.xy;
                }
                else
                {
                    _1519 = _1511.zw;
                }
                vec3 _1533 = vec3(dot(_1502, _1519) * cloudMaps[_237].w, dot(_1502, vec2(-_1519.y, _1519.x)), _1249) * cloudShapes[_237].w;
                vec3 _1541 = fract(cloudShapes[_237].xyz + vec3(dot(_1533, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_1533, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_1533, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375))));
                float _1543 = _1541.z * 64.0;
                float _1545 = min(floor(_1543), 63.0);
                vec4 _1559 = textureLod(cloudNoise, (((vec2(_1545 - 8.0 * trunc(_1545 / 8.0), floor(_1545 * 0.125)) * 66.0) + vec2(1.0)) + (_1541.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec2 _1564 = mix(_1559.xy, _1559.zw, vec2(_1543 - _1545));
                float _1576;
                if (_1410 > 0.0199999995529651641845703125)
                {
                    _1576 = clamp(((_1564.x - 1.0) + _1410) / max(_1410, 0.3499999940395355224609375), 0.0, 1.0) * _1409;
                }
                else
                {
                    _1576 = 0.0;
                }
                _1592 = mix(max(_1576, clamp((_1493 + ((((_1564.y * 0.449999988079071044921875) + (_1564.x * 0.550000011920928955078125)) - 0.5) * 0.23999999463558197021484375)) * 4.0, 0.0, 1.0) * clamp(_1257 * 9.0, 0.0, 1.0)), _1300, _1267);
                break;
            } while(false);
            if (_1592 <= 0.0)
            {
                _364 = _363;
                _367 = _366;
                _369 = 0.0;
                _379 = _378;
                _381 = _380 + (_399 * 1.60000002384185791015625);
                continue;
            }
            float _1604 = (_368 > 0.0) ? _368 : 1.0;
            float _1607 = (_399 * _1604) * mix(1.0, 1.0, _378);
            float _1615 = exp(((-(_1592 * smoothstep(0.0, cloudSuns[2].w + 9.9999997473787516355514526367188e-06, _380))) * cloudSpans[_237].z) * _1607);
            float _1617 = _378 * (1.0 - _1615);
            float _1630;
            if (_363.x > 0.0)
            {
                _1630 = _363.x;
            }
            else
            {
                _1630 = max(_380, 9.9999997473787516355514526367188e-05);
            }
            float _1631 = _380 + _1607;
            float _1638;
            if ((_1617 * _194) > 0.00999999977648258209228515625)
            {
                _1638 = _1631;
            }
            else
            {
                _1638 = _363.y;
            }
            _364 = vec2(_1630, _1638);
            _367 = _366 + (vec2(_380 + (_1607 * 0.5), 1.0) * _1617);
            _369 = min(_1604 * 1.60000002384185791015625, 1.0);
            _379 = _378 * _1615;
            _381 = _1631;
        }
        float _1651;
        vec2 _1652;
        if (_366.y > 0.0)
        {
            _1651 = _194 * _378;
            _1652 = _198 + ((vec2(_366.x / _366.y, 1.0) * _366.y) * _194);
        }
        else
        {
            _1651 = _194;
            _1652 = _198;
        }
        _195 = _1651;
        _197 = _363;
        _199 = _1652;
    }
    float _1660;
    if (_198.y > 0.001000000047497451305389404296875)
    {
        _1660 = _198.x / _198.y;
    }
    else
    {
        _1660 = 0.0;
    }
    finalColor = vec4(_1660, min(_196.x, _1660), max(_196.y, _1660), 1.0);
}
