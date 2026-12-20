// Made from cloud_kept_shown.frag.hlsl by tools/build_shaders.py; edit that file instead. 66d22e512e421a92
float _86;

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
uniform vec4 shownShare;
uniform vec4 shownPlace;
uniform vec3 shownMoved;
uniform float shownPart;
uniform vec3 nextMoved;
uniform float isEveryWay;
uniform vec2 solidTexel;
uniform int shownSlice;
uniform float areFaces;
uniform vec2 farSize;
uniform vec2 farPad;

uniform sampler2D texture2;
uniform sampler2D nextMap;

in vec3 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _96 = normalize(pass_TEXCOORD0);
    float _243;
    do
    {
        float _104;
        float _106;
        float _240;
        bool _241;
        int _100 = 0;
        float _103;
        float _105;
        for (;;)
        {
            if (_100 < 4)
            {
                float _110 = _96.y;
                int _131 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
                bool _132 = _110 < 0.0;
                bool _136;
                if (_132)
                {
                    _136 = _100 < _131;
                }
                else
                {
                    _136 = false;
                }
                int _142;
                if (_136)
                {
                    _142 = (_131 - 1) - _100;
                }
                else
                {
                    _142 = _100;
                }
                bool _151;
                if (_142 < cloudCount)
                {
                    _151 = cloudSpans[_142].z > 0.0;
                }
                else
                {
                    _151 = false;
                }
                bool _231;
                if (_151)
                {
                    float _158 = cloudSpans[_142].x + cloudSpans[_142].y;
                    float _228;
                    float _229;
                    bool _230;
                    do
                    {
                        float _164 = (cloudRadius + cloudHeight) * _110;
                        float _167 = 2.0 * cloudRadius;
                        float _169 = (cloudHeight - _158) * ((cloudHeight + _158) + _167);
                        float _173 = (cloudHeight - cloudSpans[_142].x) * ((cloudHeight + cloudSpans[_142].x) + _167);
                        float _174 = _164 * _164;
                        float _178 = _174 - _169;
                        float _179 = _174 - _173;
                        if (_178 <= 0.0)
                        {
                            _228 = 0.0;
                            _229 = 0.0;
                            _230 = false;
                            break;
                        }
                        if (cloudHeight < cloudSpans[_142].x)
                        {
                            bool _189;
                            if (_132)
                            {
                                _189 = (_174 - (cloudHeight * (cloudHeight + _167))) > 0.0;
                            }
                            else
                            {
                                _189 = false;
                            }
                            if (_189)
                            {
                                _228 = 0.0;
                                _229 = 0.0;
                                _230 = false;
                                break;
                            }
                            _228 = (-_169) / (sqrt(_178) + _164);
                            _229 = (-_173) / (sqrt(_179) + _164);
                            _230 = true;
                            break;
                        }
                        bool _200 = cloudHeight > _158;
                        bool _204;
                        if (_200)
                        {
                            _204 = _110 >= 0.0;
                        }
                        else
                        {
                            _204 = false;
                        }
                        if (_204)
                        {
                            _228 = 0.0;
                            _229 = 0.0;
                            _230 = false;
                            break;
                        }
                        float _213;
                        if (_200)
                        {
                            _213 = _169 / (sqrt(_178) - _164);
                        }
                        else
                        {
                            _213 = 0.0;
                        }
                        bool _217;
                        if (_132)
                        {
                            _217 = _179 > 0.0;
                        }
                        else
                        {
                            _217 = false;
                        }
                        float _226;
                        if (_217)
                        {
                            _226 = _173 / (sqrt(_179) - _164);
                        }
                        else
                        {
                            _226 = sqrt(_178) - _164;
                        }
                        _228 = _226;
                        _229 = _213;
                        _230 = _226 > _213;
                        break;
                    } while(false);
                    _104 = _228;
                    _106 = _229;
                    _231 = _230;
                }
                else
                {
                    _104 = _103;
                    _106 = _105;
                    _231 = false;
                }
                if (_231)
                {
                    _240 = _106 + min((_104 - _106) * 0.4000000059604644775390625, cloudSpans[_142].y);
                    _241 = true;
                    break;
                }
                _100++;
                _103 = _104;
                _105 = _106;
                continue;
            }
            else
            {
                _240 = _86;
                _241 = false;
                break;
            }
        }
        if (_241)
        {
            _243 = _240;
            break;
        }
        _243 = 0.0;
        break;
    } while(false);
    vec4 _474;
    do
    {
        if (_243 <= 0.0)
        {
            _474 = vec4(0.0);
            break;
        }
        vec3 _252 = _96 * max(_243, 1.0);
        vec3 _255 = _252 + shownMoved;
        bool _258 = areFaces > 0.0;
        vec2 _359;
        if (_258)
        {
            vec3 _262 = abs(_255);
            float _263 = _262.x;
            float _264 = _262.y;
            bool _270;
            if (_263 >= _264)
            {
                _270 = _263 >= _262.z;
            }
            else
            {
                _270 = false;
            }
            bool _276;
            if (!_270)
            {
                _276 = _264 >= _262.z;
            }
            else
            {
                _276 = false;
            }
            vec4 _296;
            if (_270)
            {
                _296 = vec4(_255.yzx, 0.0);
            }
            else
            {
                vec4 _295;
                if (_276)
                {
                    _295 = vec4(_255.zxy, 1.0);
                }
                else
                {
                    _295 = vec4(_255, 2.0);
                }
                _296 = _295;
            }
            _359 = ((((_296.xy / vec2(max(abs(_296.z), 9.9999997473787516355514526367188e-06))) * 0.4961240291595458984375) + vec2(0.5)) + vec2(_296.w, float(_296.z < 0.0))) * vec2(0.3333333432674407958984375, 0.5);
        }
        else
        {
            vec3 _311 = normalize(_255);
            float _312 = _311.y;
            float _318 = float(int(sign(_312))) * pow(abs(_312), 0.60000002384185791015625);
            float _326 = sqrt(max(1.0 - (_318 * _318), 0.0)) / max(length(_311.xz), 9.9999997473787516355514526367188e-06);
            float _328 = _311.x * _326;
            float _330 = _311.z * _326;
            vec3 _338 = vec3(_328, _318, _330) / vec3((abs(_328) + abs(_318)) + abs(_330));
            vec2 _356;
            if (_338.y >= 0.0)
            {
                _356 = _338.xz;
            }
            else
            {
                _356 = (vec2(1.0) - abs(_338.zx)) * vec2((_338.x < 0.0) ? (-1.0) : 1.0, (_338.z < 0.0) ? (-1.0) : 1.0);
            }
            _359 = (_356 * 0.5) + vec2(0.5);
        }
        vec3 _366 = _252 + nextMoved;
        vec2 _467;
        if (_258)
        {
            vec3 _370 = abs(_366);
            float _371 = _370.x;
            float _372 = _370.y;
            bool _378;
            if (_371 >= _372)
            {
                _378 = _371 >= _370.z;
            }
            else
            {
                _378 = false;
            }
            bool _384;
            if (!_378)
            {
                _384 = _372 >= _370.z;
            }
            else
            {
                _384 = false;
            }
            vec4 _404;
            if (_378)
            {
                _404 = vec4(_366.yzx, 0.0);
            }
            else
            {
                vec4 _403;
                if (_384)
                {
                    _403 = vec4(_366.zxy, 1.0);
                }
                else
                {
                    _403 = vec4(_366, 2.0);
                }
                _404 = _403;
            }
            _467 = ((((_404.xy / vec2(max(abs(_404.z), 9.9999997473787516355514526367188e-06))) * 0.4961240291595458984375) + vec2(0.5)) + vec2(_404.w, float(_404.z < 0.0))) * vec2(0.3333333432674407958984375, 0.5);
        }
        else
        {
            vec3 _419 = normalize(_366);
            float _420 = _419.y;
            float _426 = float(int(sign(_420))) * pow(abs(_420), 0.60000002384185791015625);
            float _434 = sqrt(max(1.0 - (_426 * _426), 0.0)) / max(length(_419.xz), 9.9999997473787516355514526367188e-06);
            float _436 = _419.x * _434;
            float _438 = _419.z * _434;
            vec3 _446 = vec3(_436, _426, _438) / vec3((abs(_436) + abs(_426)) + abs(_438));
            vec2 _464;
            if (_446.y >= 0.0)
            {
                _464 = _446.xz;
            }
            else
            {
                _464 = (vec2(1.0) - abs(_446.zx)) * vec2((_446.x < 0.0) ? (-1.0) : 1.0, (_446.z < 0.0) ? (-1.0) : 1.0);
            }
            _467 = (_464 * 0.5) + vec2(0.5);
        }
        _474 = mix(textureLod(texture2, _359, 0.0), textureLod(nextMap, _467, 0.0), vec4(shownPart));
        break;
    } while(false);
    if (_474.w < 0.00200000009499490261077880859375)
    {
        discard;
    }
    vec3 _481 = _474.xyz / vec3(_474.w);
    vec3 _525;
    if (isUnbounded != 0)
    {
        _525 = _481;
    }
    else
    {
        vec3 _524;
        do
        {
            float _500 = max(_481.x, max(_481.y, _481.z));
            if (_500 < 0.7599999904632568359375)
            {
                _524 = _481;
                break;
            }
            float _506 = 1.0 - (0.0576000027358531951904296875 / (_500 + (-0.519999980926513671875)));
            _524 = mix(mix(vec3(_506), (_481 * _506) / vec3(_500), vec3(1.0 / ((0.1500000059604644775390625 * (_500 - _506)) + 1.0))), mix(_481, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_481, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _481)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _525 = _524;
    }
    finalColor = vec4((max((pow(max(_525, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125)) * _474.w, _474.w) * shownShare.x;
}
