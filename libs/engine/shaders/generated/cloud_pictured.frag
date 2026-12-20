// Made from cloud_pictured.frag.hlsl by tools/build_shaders.py; edit that file instead. 9214c040ae020c19
float _108;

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
uniform sampler2D solidMap;

in vec3 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _119 = normalize(pass_TEXCOORD0);
    vec3 _567;
    vec4 _568;
    do
    {
        if (isEveryWay > 0.0)
        {
            float _274;
            do
            {
                float _135;
                float _137;
                float _271;
                bool _272;
                int _131 = 0;
                float _134;
                float _136;
                for (;;)
                {
                    if (_131 < 4)
                    {
                        float _141 = _119.y;
                        int _162 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
                        bool _163 = _141 < 0.0;
                        bool _167;
                        if (_163)
                        {
                            _167 = _131 < _162;
                        }
                        else
                        {
                            _167 = false;
                        }
                        int _173;
                        if (_167)
                        {
                            _173 = (_162 - 1) - _131;
                        }
                        else
                        {
                            _173 = _131;
                        }
                        bool _182;
                        if (_173 < cloudCount)
                        {
                            _182 = cloudSpans[_173].z > 0.0;
                        }
                        else
                        {
                            _182 = false;
                        }
                        bool _262;
                        if (_182)
                        {
                            float _189 = cloudSpans[_173].x + cloudSpans[_173].y;
                            float _259;
                            float _260;
                            bool _261;
                            do
                            {
                                float _195 = (cloudRadius + cloudHeight) * _141;
                                float _198 = 2.0 * cloudRadius;
                                float _200 = (cloudHeight - _189) * ((cloudHeight + _189) + _198);
                                float _204 = (cloudHeight - cloudSpans[_173].x) * ((cloudHeight + cloudSpans[_173].x) + _198);
                                float _205 = _195 * _195;
                                float _209 = _205 - _200;
                                float _210 = _205 - _204;
                                if (_209 <= 0.0)
                                {
                                    _259 = 0.0;
                                    _260 = 0.0;
                                    _261 = false;
                                    break;
                                }
                                if (cloudHeight < cloudSpans[_173].x)
                                {
                                    bool _220;
                                    if (_163)
                                    {
                                        _220 = (_205 - (cloudHeight * (cloudHeight + _198))) > 0.0;
                                    }
                                    else
                                    {
                                        _220 = false;
                                    }
                                    if (_220)
                                    {
                                        _259 = 0.0;
                                        _260 = 0.0;
                                        _261 = false;
                                        break;
                                    }
                                    _259 = (-_200) / (sqrt(_209) + _195);
                                    _260 = (-_204) / (sqrt(_210) + _195);
                                    _261 = true;
                                    break;
                                }
                                bool _231 = cloudHeight > _189;
                                bool _235;
                                if (_231)
                                {
                                    _235 = _141 >= 0.0;
                                }
                                else
                                {
                                    _235 = false;
                                }
                                if (_235)
                                {
                                    _259 = 0.0;
                                    _260 = 0.0;
                                    _261 = false;
                                    break;
                                }
                                float _244;
                                if (_231)
                                {
                                    _244 = _200 / (sqrt(_209) - _195);
                                }
                                else
                                {
                                    _244 = 0.0;
                                }
                                bool _248;
                                if (_163)
                                {
                                    _248 = _210 > 0.0;
                                }
                                else
                                {
                                    _248 = false;
                                }
                                float _257;
                                if (_248)
                                {
                                    _257 = _204 / (sqrt(_210) - _195);
                                }
                                else
                                {
                                    _257 = sqrt(_209) - _195;
                                }
                                _259 = _257;
                                _260 = _244;
                                _261 = _257 > _244;
                                break;
                            } while(false);
                            _135 = _259;
                            _137 = _260;
                            _262 = _261;
                        }
                        else
                        {
                            _135 = _134;
                            _137 = _136;
                            _262 = false;
                        }
                        if (_262)
                        {
                            _271 = _137 + min((_135 - _137) * 0.4000000059604644775390625, cloudSpans[_173].y);
                            _272 = true;
                            break;
                        }
                        _131++;
                        _134 = _135;
                        _136 = _137;
                        continue;
                    }
                    else
                    {
                        _271 = _108;
                        _272 = false;
                        break;
                    }
                }
                if (_272)
                {
                    _274 = _271;
                    break;
                }
                _274 = 0.0;
                break;
            } while(false);
            vec4 _506;
            do
            {
                if (_274 <= 0.0)
                {
                    _506 = vec4(0.0);
                    break;
                }
                vec3 _284 = _119 * max(_274, 1.0);
                vec3 _287 = _284 + shownMoved;
                bool _290 = areFaces > 0.0;
                vec2 _391;
                if (_290)
                {
                    vec3 _294 = abs(_287);
                    float _295 = _294.x;
                    float _296 = _294.y;
                    bool _302;
                    if (_295 >= _296)
                    {
                        _302 = _295 >= _294.z;
                    }
                    else
                    {
                        _302 = false;
                    }
                    bool _308;
                    if (!_302)
                    {
                        _308 = _296 >= _294.z;
                    }
                    else
                    {
                        _308 = false;
                    }
                    vec4 _328;
                    if (_302)
                    {
                        _328 = vec4(_287.yzx, 0.0);
                    }
                    else
                    {
                        vec4 _327;
                        if (_308)
                        {
                            _327 = vec4(_287.zxy, 1.0);
                        }
                        else
                        {
                            _327 = vec4(_287, 2.0);
                        }
                        _328 = _327;
                    }
                    _391 = ((((_328.xy / vec2(max(abs(_328.z), 9.9999997473787516355514526367188e-06))) * 0.4961240291595458984375) + vec2(0.5)) + vec2(_328.w, float(_328.z < 0.0))) * vec2(0.3333333432674407958984375, 0.5);
                }
                else
                {
                    vec3 _343 = normalize(_287);
                    float _344 = _343.y;
                    float _350 = float(int(sign(_344))) * pow(abs(_344), 0.60000002384185791015625);
                    float _358 = sqrt(max(1.0 - (_350 * _350), 0.0)) / max(length(_343.xz), 9.9999997473787516355514526367188e-06);
                    float _360 = _343.x * _358;
                    float _362 = _343.z * _358;
                    vec3 _370 = vec3(_360, _350, _362) / vec3((abs(_360) + abs(_350)) + abs(_362));
                    vec2 _388;
                    if (_370.y >= 0.0)
                    {
                        _388 = _370.xz;
                    }
                    else
                    {
                        _388 = (vec2(1.0) - abs(_370.zx)) * vec2((_370.x < 0.0) ? (-1.0) : 1.0, (_370.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _391 = (_388 * 0.5) + vec2(0.5);
                }
                vec3 _398 = _284 + nextMoved;
                vec2 _499;
                if (_290)
                {
                    vec3 _402 = abs(_398);
                    float _403 = _402.x;
                    float _404 = _402.y;
                    bool _410;
                    if (_403 >= _404)
                    {
                        _410 = _403 >= _402.z;
                    }
                    else
                    {
                        _410 = false;
                    }
                    bool _416;
                    if (!_410)
                    {
                        _416 = _404 >= _402.z;
                    }
                    else
                    {
                        _416 = false;
                    }
                    vec4 _436;
                    if (_410)
                    {
                        _436 = vec4(_398.yzx, 0.0);
                    }
                    else
                    {
                        vec4 _435;
                        if (_416)
                        {
                            _435 = vec4(_398.zxy, 1.0);
                        }
                        else
                        {
                            _435 = vec4(_398, 2.0);
                        }
                        _436 = _435;
                    }
                    _499 = ((((_436.xy / vec2(max(abs(_436.z), 9.9999997473787516355514526367188e-06))) * 0.4961240291595458984375) + vec2(0.5)) + vec2(_436.w, float(_436.z < 0.0))) * vec2(0.3333333432674407958984375, 0.5);
                }
                else
                {
                    vec3 _451 = normalize(_398);
                    float _452 = _451.y;
                    float _458 = float(int(sign(_452))) * pow(abs(_452), 0.60000002384185791015625);
                    float _466 = sqrt(max(1.0 - (_458 * _458), 0.0)) / max(length(_451.xz), 9.9999997473787516355514526367188e-06);
                    float _468 = _451.x * _466;
                    float _470 = _451.z * _466;
                    vec3 _478 = vec3(_468, _458, _470) / vec3((abs(_468) + abs(_458)) + abs(_470));
                    vec2 _496;
                    if (_478.y >= 0.0)
                    {
                        _496 = _478.xz;
                    }
                    else
                    {
                        _496 = (vec2(1.0) - abs(_478.zx)) * vec2((_478.x < 0.0) ? (-1.0) : 1.0, (_478.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _499 = (_496 * 0.5) + vec2(0.5);
                }
                _506 = mix(textureLod(texture2, _391, 0.0), textureLod(nextMap, _499, 0.0), vec4(shownPart));
                break;
            } while(false);
            _567 = vec3(_274);
            _568 = _506;
            break;
        }
        vec2 _512 = (gl_FragCoord.xy - shownPlace.xy) * shownPlace.zw;
        vec2 _516 = (_512 * farSize) - vec2(0.5);
        vec2 _517 = floor(_516);
        vec2 _518 = _516 - _517;
        vec3 _520;
        float _523;
        _520 = vec3(0.0);
        _523 = 0.0;
        vec3 _521;
        float _524;
        for (int _525 = 0; _525 < 4; _520 = _521, _523 = _524, _525++)
        {
            vec2 _534 = vec2(float(_525 - 2 * (_525 / 2)), float(_525 / 2));
            vec4 _541 = textureLod(nextMap, ((_517 + _534) + vec2(0.5)) / farSize, 0.0);
            vec2 _544 = mix(vec2(1.0) - _518, _518, _534);
            float _554;
            if (_541.x > 0.0)
            {
                _554 = (_544.x * _544.y) + 0.001000000047497451305389404296875;
            }
            else
            {
                _554 = 0.0;
            }
            _521 = _520 + (_541.xyz * _554);
            _524 = _523 + _554;
        }
        vec3 _562;
        if (_523 > 0.0)
        {
            _562 = _520 / vec3(_523);
        }
        else
        {
            _562 = vec3(0.0);
        }
        _567 = _562;
        _568 = textureLod(texture2, _512, 0.0);
        break;
    } while(false);
    bool _577;
    if (shownSlice > 0)
    {
        _577 = _568.w >= 0.00200000009499490261077880859375;
    }
    else
    {
        _577 = false;
    }
    float _759;
    vec4 _760;
    if (_577)
    {
        float _757;
        vec4 _758;
        do
        {
            vec2 _587 = (gl_FragCoord.xy - shownPlace.xy) * shownPlace.zw;
            vec2 _589;
            float _592;
            _589 = vec2(0.0);
            _592 = 1.0;
            for (int _594 = 0; _594 < 9; )
            {
                vec4 _612 = textureLod(solidMap, _587 + (vec2(float((_594 - 3 * (_594 / 3)) - 1), float((_594 / 3) - 1)) * solidTexel), 0.0);
                float _613 = _612.x;
                _589 = max(_589, vec2(_613, (_613 < 1.0) ? _613 : 0.0));
                _592 = min(_592, _613);
                _594++;
                continue;
            }
            vec3 _634 = (vec3(cloudToDepth.x) / max(vec3(cloudToDepth.y) - vec3(_592, _589), vec3(9.999999717180685365747194737196e-10))) / vec3(max(dot(_119, cloudForward), 0.001000000047497451305389404296875));
            float _641;
            if (_592 < 1.0)
            {
                _641 = _634.x * 0.001000000047497451305389404296875;
            }
            else
            {
                _641 = 1000000.0;
            }
            float _648;
            if (_589.x < 1.0)
            {
                _648 = _634.y * 0.001000000047497451305389404296875;
            }
            else
            {
                _648 = 1000000.0;
            }
            bool _655;
            if (_641 >= 1000000.0)
            {
                _655 = _567.y < 1.0;
            }
            else
            {
                _655 = false;
            }
            if (_655)
            {
                bool _658 = shownSlice == 1;
                float _666;
                if (_658)
                {
                    _666 = 0.5;
                }
                else
                {
                    _666 = 0.5 / (1.0 - (0.5 * _568.w));
                }
                float _676;
                if (_658)
                {
                    _676 = (_567.x + _567.y) * 0.5;
                }
                else
                {
                    _676 = (_567.x + _567.z) * 0.5;
                }
                _757 = _676;
                _758 = _568 * _666;
                break;
            }
            bool _678 = _641 < 1000000.0;
            float _704;
            if (_678)
            {
                float _702;
                if (_641 < _567.x)
                {
                    _702 = 0.5 * clamp((_641 - _567.y) / max(_567.x - _567.y, 9.9999997473787516355514526367188e-05), 0.0, 1.0);
                }
                else
                {
                    _702 = 0.5 + (0.5 * clamp((_641 - _567.x) / max(_567.z - _567.x, 9.9999997473787516355514526367188e-05), 0.0, 1.0));
                }
                _704 = _568.w * _702;
            }
            else
            {
                _704 = 0.0;
            }
            if (shownSlice == 1)
            {
                _757 = min(_567.x, _641 * 0.9700000286102294921875);
                _758 = _568 * (_704 / _568.w);
                break;
            }
            bool _713 = _648 < 1000000.0;
            float _740;
            if (_713)
            {
                float _737;
                if (_648 < _567.x)
                {
                    _737 = 0.5 * clamp((_648 - _567.y) / max(_567.x - _567.y, 9.9999997473787516355514526367188e-05), 0.0, 1.0);
                }
                else
                {
                    _737 = 0.5 + (0.5 * clamp((_648 - _567.x) / max(_567.z - _567.x, 9.9999997473787516355514526367188e-05), 0.0, 1.0));
                }
                _740 = _568.w * _737;
            }
            else
            {
                _740 = _568.w;
            }
            float _752;
            if (_713)
            {
                _752 = _648 * 0.9700000286102294921875;
            }
            else
            {
                _752 = max(_567.x, _634.z * 0.001030000043101608753204345703125);
            }
            _757 = _678 ? _752 : _567.x;
            _758 = _568 * (clamp((_740 - _704) / max(1.0 - _704, 0.001000000047497451305389404296875), 0.0, 1.0) / _568.w);
            break;
        } while(false);
        _759 = _757;
        _760 = _758;
    }
    else
    {
        _759 = _567.x;
        _760 = _568;
    }
    if (_760.w < 0.00200000009499490261077880859375)
    {
        discard;
    }
    vec3 _767 = _760.xyz / vec3(_760.w);
    vec3 _810;
    if (isUnbounded != 0)
    {
        _810 = _767;
    }
    else
    {
        vec3 _809;
        do
        {
            float _785 = max(_767.x, max(_767.y, _767.z));
            if (_785 < 0.7599999904632568359375)
            {
                _809 = _767;
                break;
            }
            float _791 = 1.0 - (0.0576000027358531951904296875 / (_785 + (-0.519999980926513671875)));
            _809 = mix(mix(vec3(_791), (_767 * _791) / vec3(_785), vec3(1.0 / ((0.1500000059604644775390625 * (_785 - _791)) + 1.0))), mix(_767, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_767, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _767)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _810 = _809;
    }
    float _844;
    if (_759 > 0.0)
    {
        _844 = clamp(cloudToDepth.y - (cloudToDepth.x / ((_759 * 1000.0) * max(dot(_119, cloudForward), 0.001000000047497451305389404296875))), 0.0, 1.0);
    }
    else
    {
        _844 = 1.0;
    }
    finalColor = vec4((max((pow(max(_810, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125)) * _760.w, _760.w) * shownShare.x;
    gl_FragDepth = _844;
}
