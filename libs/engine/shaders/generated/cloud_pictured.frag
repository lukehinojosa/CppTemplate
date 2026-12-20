// Made from cloud_pictured.frag.hlsl by tools/build_shaders.py; edit that file instead. 818680a2f653c09e
float _106;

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
uniform float slicePad;
uniform vec2 farSize;
uniform vec2 farPad;

uniform sampler2D texture2;
uniform sampler2D nextMap;
uniform sampler2D solidMap;

in vec3 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _115 = normalize(pass_TEXCOORD0);
    vec3 _454;
    vec4 _455;
    do
    {
        if (isEveryWay > 0.0)
        {
            float _270;
            do
            {
                float _131;
                float _133;
                float _267;
                bool _268;
                int _127 = 0;
                float _130;
                float _132;
                for (;;)
                {
                    if (_127 < 4)
                    {
                        float _137 = _115.y;
                        int _158 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
                        bool _159 = _137 < 0.0;
                        bool _163;
                        if (_159)
                        {
                            _163 = _127 < _158;
                        }
                        else
                        {
                            _163 = false;
                        }
                        int _169;
                        if (_163)
                        {
                            _169 = (_158 - 1) - _127;
                        }
                        else
                        {
                            _169 = _127;
                        }
                        bool _178;
                        if (_169 < cloudCount)
                        {
                            _178 = cloudSpans[_169].z > 0.0;
                        }
                        else
                        {
                            _178 = false;
                        }
                        bool _258;
                        if (_178)
                        {
                            float _185 = cloudSpans[_169].x + cloudSpans[_169].y;
                            float _255;
                            float _256;
                            bool _257;
                            do
                            {
                                float _191 = (cloudRadius + cloudHeight) * _137;
                                float _194 = 2.0 * cloudRadius;
                                float _196 = (cloudHeight - _185) * ((cloudHeight + _185) + _194);
                                float _200 = (cloudHeight - cloudSpans[_169].x) * ((cloudHeight + cloudSpans[_169].x) + _194);
                                float _201 = _191 * _191;
                                float _205 = _201 - _196;
                                float _206 = _201 - _200;
                                if (_205 <= 0.0)
                                {
                                    _255 = 0.0;
                                    _256 = 0.0;
                                    _257 = false;
                                    break;
                                }
                                if (cloudHeight < cloudSpans[_169].x)
                                {
                                    bool _216;
                                    if (_159)
                                    {
                                        _216 = (_201 - (cloudHeight * (cloudHeight + _194))) > 0.0;
                                    }
                                    else
                                    {
                                        _216 = false;
                                    }
                                    if (_216)
                                    {
                                        _255 = 0.0;
                                        _256 = 0.0;
                                        _257 = false;
                                        break;
                                    }
                                    _255 = (-_196) / (sqrt(_205) + _191);
                                    _256 = (-_200) / (sqrt(_206) + _191);
                                    _257 = true;
                                    break;
                                }
                                bool _227 = cloudHeight > _185;
                                bool _231;
                                if (_227)
                                {
                                    _231 = _137 >= 0.0;
                                }
                                else
                                {
                                    _231 = false;
                                }
                                if (_231)
                                {
                                    _255 = 0.0;
                                    _256 = 0.0;
                                    _257 = false;
                                    break;
                                }
                                float _240;
                                if (_227)
                                {
                                    _240 = _196 / (sqrt(_205) - _191);
                                }
                                else
                                {
                                    _240 = 0.0;
                                }
                                bool _244;
                                if (_159)
                                {
                                    _244 = _206 > 0.0;
                                }
                                else
                                {
                                    _244 = false;
                                }
                                float _253;
                                if (_244)
                                {
                                    _253 = _200 / (sqrt(_206) - _191);
                                }
                                else
                                {
                                    _253 = sqrt(_205) - _191;
                                }
                                _255 = _253;
                                _256 = _240;
                                _257 = _253 > _240;
                                break;
                            } while(false);
                            _131 = _255;
                            _133 = _256;
                            _258 = _257;
                        }
                        else
                        {
                            _131 = _130;
                            _133 = _132;
                            _258 = false;
                        }
                        if (_258)
                        {
                            _267 = _133 + min((_131 - _133) * 0.4000000059604644775390625, cloudSpans[_169].y);
                            _268 = true;
                            break;
                        }
                        _127++;
                        _130 = _131;
                        _132 = _133;
                        continue;
                    }
                    else
                    {
                        _267 = _106;
                        _268 = false;
                        break;
                    }
                }
                if (_268)
                {
                    _270 = _267;
                    break;
                }
                _270 = 0.0;
                break;
            } while(false);
            vec4 _393;
            do
            {
                if (_270 <= 0.0)
                {
                    _393 = vec4(0.0);
                    break;
                }
                vec3 _280 = _115 * max(_270, 1.0);
                vec3 _284 = normalize(_280 + shownMoved);
                float _285 = _284.y;
                float _291 = float(int(sign(_285))) * pow(abs(_285), 0.60000002384185791015625);
                float _299 = sqrt(max(1.0 - (_291 * _291), 0.0)) / max(length(_284.xz), 9.9999997473787516355514526367188e-06);
                float _301 = _284.x * _299;
                float _303 = _284.z * _299;
                vec3 _311 = vec3(_301, _291, _303) / vec3((abs(_301) + abs(_291)) + abs(_303));
                vec2 _329;
                if (_311.y >= 0.0)
                {
                    _329 = _311.xz;
                }
                else
                {
                    _329 = (vec2(1.0) - abs(_311.zx)) * vec2((_311.x < 0.0) ? (-1.0) : 1.0, (_311.z < 0.0) ? (-1.0) : 1.0);
                }
                vec3 _339 = normalize(_280 + nextMoved);
                float _340 = _339.y;
                float _346 = float(int(sign(_340))) * pow(abs(_340), 0.60000002384185791015625);
                float _354 = sqrt(max(1.0 - (_346 * _346), 0.0)) / max(length(_339.xz), 9.9999997473787516355514526367188e-06);
                float _356 = _339.x * _354;
                float _358 = _339.z * _354;
                vec3 _366 = vec3(_356, _346, _358) / vec3((abs(_356) + abs(_346)) + abs(_358));
                vec2 _384;
                if (_366.y >= 0.0)
                {
                    _384 = _366.xz;
                }
                else
                {
                    _384 = (vec2(1.0) - abs(_366.zx)) * vec2((_366.x < 0.0) ? (-1.0) : 1.0, (_366.z < 0.0) ? (-1.0) : 1.0);
                }
                _393 = mix(textureLod(texture2, (_329 * 0.5) + vec2(0.5), 0.0), textureLod(nextMap, (_384 * 0.5) + vec2(0.5), 0.0), vec4(shownPart));
                break;
            } while(false);
            _454 = vec3(_270);
            _455 = _393;
            break;
        }
        vec2 _399 = (gl_FragCoord.xy - shownPlace.xy) * shownPlace.zw;
        vec2 _403 = (_399 * farSize) - vec2(0.5);
        vec2 _404 = floor(_403);
        vec2 _405 = _403 - _404;
        vec3 _407;
        float _410;
        _407 = vec3(0.0);
        _410 = 0.0;
        vec3 _408;
        float _411;
        for (int _412 = 0; _412 < 4; _407 = _408, _410 = _411, _412++)
        {
            vec2 _421 = vec2(float(_412 - 2 * (_412 / 2)), float(_412 / 2));
            vec4 _428 = textureLod(nextMap, ((_404 + _421) + vec2(0.5)) / farSize, 0.0);
            vec2 _431 = mix(vec2(1.0) - _405, _405, _421);
            float _441;
            if (_428.x > 0.0)
            {
                _441 = (_431.x * _431.y) + 0.001000000047497451305389404296875;
            }
            else
            {
                _441 = 0.0;
            }
            _408 = _407 + (_428.xyz * _441);
            _411 = _410 + _441;
        }
        vec3 _449;
        if (_410 > 0.0)
        {
            _449 = _407 / vec3(_410);
        }
        else
        {
            _449 = vec3(0.0);
        }
        _454 = _449;
        _455 = textureLod(texture2, _399, 0.0);
        break;
    } while(false);
    bool _464;
    if (shownSlice > 0)
    {
        _464 = _455.w >= 0.00200000009499490261077880859375;
    }
    else
    {
        _464 = false;
    }
    float _646;
    vec4 _647;
    if (_464)
    {
        float _644;
        vec4 _645;
        do
        {
            vec2 _474 = (gl_FragCoord.xy - shownPlace.xy) * shownPlace.zw;
            vec2 _476;
            float _479;
            _476 = vec2(0.0);
            _479 = 1.0;
            for (int _481 = 0; _481 < 9; )
            {
                vec4 _499 = textureLod(solidMap, _474 + (vec2(float((_481 - 3 * (_481 / 3)) - 1), float((_481 / 3) - 1)) * solidTexel), 0.0);
                float _500 = _499.x;
                _476 = max(_476, vec2(_500, (_500 < 1.0) ? _500 : 0.0));
                _479 = min(_479, _500);
                _481++;
                continue;
            }
            vec3 _521 = (vec3(cloudToDepth.x) / max(vec3(cloudToDepth.y) - vec3(_479, _476), vec3(9.999999717180685365747194737196e-10))) / vec3(max(dot(_115, cloudForward), 0.001000000047497451305389404296875));
            float _528;
            if (_479 < 1.0)
            {
                _528 = _521.x * 0.001000000047497451305389404296875;
            }
            else
            {
                _528 = 1000000.0;
            }
            float _535;
            if (_476.x < 1.0)
            {
                _535 = _521.y * 0.001000000047497451305389404296875;
            }
            else
            {
                _535 = 1000000.0;
            }
            bool _542;
            if (_528 >= 1000000.0)
            {
                _542 = _454.y < 1.0;
            }
            else
            {
                _542 = false;
            }
            if (_542)
            {
                bool _545 = shownSlice == 1;
                float _553;
                if (_545)
                {
                    _553 = 0.5;
                }
                else
                {
                    _553 = 0.5 / (1.0 - (0.5 * _455.w));
                }
                float _563;
                if (_545)
                {
                    _563 = (_454.x + _454.y) * 0.5;
                }
                else
                {
                    _563 = (_454.x + _454.z) * 0.5;
                }
                _644 = _563;
                _645 = _455 * _553;
                break;
            }
            bool _565 = _528 < 1000000.0;
            float _591;
            if (_565)
            {
                float _589;
                if (_528 < _454.x)
                {
                    _589 = 0.5 * clamp((_528 - _454.y) / max(_454.x - _454.y, 9.9999997473787516355514526367188e-05), 0.0, 1.0);
                }
                else
                {
                    _589 = 0.5 + (0.5 * clamp((_528 - _454.x) / max(_454.z - _454.x, 9.9999997473787516355514526367188e-05), 0.0, 1.0));
                }
                _591 = _455.w * _589;
            }
            else
            {
                _591 = 0.0;
            }
            if (shownSlice == 1)
            {
                _644 = min(_454.x, _528 * 0.9700000286102294921875);
                _645 = _455 * (_591 / _455.w);
                break;
            }
            bool _600 = _535 < 1000000.0;
            float _627;
            if (_600)
            {
                float _624;
                if (_535 < _454.x)
                {
                    _624 = 0.5 * clamp((_535 - _454.y) / max(_454.x - _454.y, 9.9999997473787516355514526367188e-05), 0.0, 1.0);
                }
                else
                {
                    _624 = 0.5 + (0.5 * clamp((_535 - _454.x) / max(_454.z - _454.x, 9.9999997473787516355514526367188e-05), 0.0, 1.0));
                }
                _627 = _455.w * _624;
            }
            else
            {
                _627 = _455.w;
            }
            float _639;
            if (_600)
            {
                _639 = _535 * 0.9700000286102294921875;
            }
            else
            {
                _639 = max(_454.x, _521.z * 0.001030000043101608753204345703125);
            }
            _644 = _565 ? _639 : _454.x;
            _645 = _455 * (clamp((_627 - _591) / max(1.0 - _591, 0.001000000047497451305389404296875), 0.0, 1.0) / _455.w);
            break;
        } while(false);
        _646 = _644;
        _647 = _645;
    }
    else
    {
        _646 = _454.x;
        _647 = _455;
    }
    if (_647.w < 0.00200000009499490261077880859375)
    {
        discard;
    }
    vec3 _654 = _647.xyz / vec3(_647.w);
    vec3 _697;
    if (isUnbounded != 0)
    {
        _697 = _654;
    }
    else
    {
        vec3 _696;
        do
        {
            float _672 = max(_654.x, max(_654.y, _654.z));
            if (_672 < 0.7599999904632568359375)
            {
                _696 = _654;
                break;
            }
            float _678 = 1.0 - (0.0576000027358531951904296875 / (_672 + (-0.519999980926513671875)));
            _696 = mix(mix(vec3(_678), (_654 * _678) / vec3(_672), vec3(1.0 / ((0.1500000059604644775390625 * (_672 - _678)) + 1.0))), mix(_654, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_654, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _654)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _697 = _696;
    }
    float _731;
    if (_646 > 0.0)
    {
        _731 = clamp(cloudToDepth.y - (cloudToDepth.x / ((_646 * 1000.0) * max(dot(_115, cloudForward), 0.001000000047497451305389404296875))), 0.0, 1.0);
    }
    else
    {
        _731 = 1.0;
    }
    finalColor = vec4((max((pow(max(_697, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125)) * _647.w, _647.w) * shownShare.x;
    gl_FragDepth = _731;
}
