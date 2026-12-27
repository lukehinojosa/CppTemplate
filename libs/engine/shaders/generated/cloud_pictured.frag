// Made from cloud_pictured.frag.hlsl by tools/build_shaders.py; edit that file instead. d5b99921f931f68c
float _122;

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
uniform vec4 mistAcross;
uniform vec4 mistUpward;
uniform vec4 mistAhead;
uniform vec4 mistTile;
uniform vec3 mistEye;
uniform float mistSpare;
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
uniform sampler2D mistMap;

in vec3 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _134 = normalize(pass_TEXCOORD0);
    vec3 _582;
    vec4 _583;
    do
    {
        if (isEveryWay > 0.0)
        {
            float _289;
            do
            {
                float _150;
                float _152;
                float _286;
                bool _287;
                int _146 = 0;
                float _149;
                float _151;
                for (;;)
                {
                    if (_146 < 4)
                    {
                        float _156 = _134.y;
                        int _177 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
                        bool _178 = _156 < 0.0;
                        bool _182;
                        if (_178)
                        {
                            _182 = _146 < _177;
                        }
                        else
                        {
                            _182 = false;
                        }
                        int _188;
                        if (_182)
                        {
                            _188 = (_177 - 1) - _146;
                        }
                        else
                        {
                            _188 = _146;
                        }
                        bool _197;
                        if (_188 < cloudCount)
                        {
                            _197 = cloudSpans[_188].z > 0.0;
                        }
                        else
                        {
                            _197 = false;
                        }
                        bool _277;
                        if (_197)
                        {
                            float _204 = cloudSpans[_188].x + cloudSpans[_188].y;
                            float _274;
                            float _275;
                            bool _276;
                            do
                            {
                                float _210 = (cloudRadius + cloudHeight) * _156;
                                float _213 = 2.0 * cloudRadius;
                                float _215 = (cloudHeight - _204) * ((cloudHeight + _204) + _213);
                                float _219 = (cloudHeight - cloudSpans[_188].x) * ((cloudHeight + cloudSpans[_188].x) + _213);
                                float _220 = _210 * _210;
                                float _224 = _220 - _215;
                                float _225 = _220 - _219;
                                if (_224 <= 0.0)
                                {
                                    _274 = 0.0;
                                    _275 = 0.0;
                                    _276 = false;
                                    break;
                                }
                                if (cloudHeight < cloudSpans[_188].x)
                                {
                                    bool _235;
                                    if (_178)
                                    {
                                        _235 = (_220 - (cloudHeight * (cloudHeight + _213))) > 0.0;
                                    }
                                    else
                                    {
                                        _235 = false;
                                    }
                                    if (_235)
                                    {
                                        _274 = 0.0;
                                        _275 = 0.0;
                                        _276 = false;
                                        break;
                                    }
                                    _274 = (-_215) / (sqrt(_224) + _210);
                                    _275 = (-_219) / (sqrt(_225) + _210);
                                    _276 = true;
                                    break;
                                }
                                bool _246 = cloudHeight > _204;
                                bool _250;
                                if (_246)
                                {
                                    _250 = _156 >= 0.0;
                                }
                                else
                                {
                                    _250 = false;
                                }
                                if (_250)
                                {
                                    _274 = 0.0;
                                    _275 = 0.0;
                                    _276 = false;
                                    break;
                                }
                                float _259;
                                if (_246)
                                {
                                    _259 = _215 / (sqrt(_224) - _210);
                                }
                                else
                                {
                                    _259 = 0.0;
                                }
                                bool _263;
                                if (_178)
                                {
                                    _263 = _225 > 0.0;
                                }
                                else
                                {
                                    _263 = false;
                                }
                                float _272;
                                if (_263)
                                {
                                    _272 = _219 / (sqrt(_225) - _210);
                                }
                                else
                                {
                                    _272 = sqrt(_224) - _210;
                                }
                                _274 = _272;
                                _275 = _259;
                                _276 = _272 > _259;
                                break;
                            } while(false);
                            _150 = _274;
                            _152 = _275;
                            _277 = _276;
                        }
                        else
                        {
                            _150 = _149;
                            _152 = _151;
                            _277 = false;
                        }
                        if (_277)
                        {
                            _286 = _152 + min((_150 - _152) * 0.4000000059604644775390625, cloudSpans[_188].y);
                            _287 = true;
                            break;
                        }
                        _146++;
                        _149 = _150;
                        _151 = _152;
                        continue;
                    }
                    else
                    {
                        _286 = _122;
                        _287 = false;
                        break;
                    }
                }
                if (_287)
                {
                    _289 = _286;
                    break;
                }
                _289 = 0.0;
                break;
            } while(false);
            vec4 _521;
            do
            {
                if (_289 <= 0.0)
                {
                    _521 = vec4(0.0);
                    break;
                }
                vec3 _299 = _134 * max(_289, 1.0);
                vec3 _302 = _299 + shownMoved;
                bool _305 = areFaces > 0.0;
                vec2 _406;
                if (_305)
                {
                    vec3 _309 = abs(_302);
                    float _310 = _309.x;
                    float _311 = _309.y;
                    bool _317;
                    if (_310 >= _311)
                    {
                        _317 = _310 >= _309.z;
                    }
                    else
                    {
                        _317 = false;
                    }
                    bool _323;
                    if (!_317)
                    {
                        _323 = _311 >= _309.z;
                    }
                    else
                    {
                        _323 = false;
                    }
                    vec4 _343;
                    if (_317)
                    {
                        _343 = vec4(_302.yzx, 0.0);
                    }
                    else
                    {
                        vec4 _342;
                        if (_323)
                        {
                            _342 = vec4(_302.zxy, 1.0);
                        }
                        else
                        {
                            _342 = vec4(_302, 2.0);
                        }
                        _343 = _342;
                    }
                    _406 = ((((_343.xy / vec2(max(abs(_343.z), 9.9999997473787516355514526367188e-06))) * 0.4961240291595458984375) + vec2(0.5)) + vec2(_343.w, float(_343.z < 0.0))) * vec2(0.3333333432674407958984375, 0.5);
                }
                else
                {
                    vec3 _358 = normalize(_302);
                    float _359 = _358.y;
                    float _365 = float(int(sign(_359))) * pow(abs(_359), 0.60000002384185791015625);
                    float _373 = sqrt(max(1.0 - (_365 * _365), 0.0)) / max(length(_358.xz), 9.9999997473787516355514526367188e-06);
                    float _375 = _358.x * _373;
                    float _377 = _358.z * _373;
                    vec3 _385 = vec3(_375, _365, _377) / vec3((abs(_375) + abs(_365)) + abs(_377));
                    vec2 _403;
                    if (_385.y >= 0.0)
                    {
                        _403 = _385.xz;
                    }
                    else
                    {
                        _403 = (vec2(1.0) - abs(_385.zx)) * vec2((_385.x < 0.0) ? (-1.0) : 1.0, (_385.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _406 = (_403 * 0.5) + vec2(0.5);
                }
                vec3 _413 = _299 + nextMoved;
                vec2 _514;
                if (_305)
                {
                    vec3 _417 = abs(_413);
                    float _418 = _417.x;
                    float _419 = _417.y;
                    bool _425;
                    if (_418 >= _419)
                    {
                        _425 = _418 >= _417.z;
                    }
                    else
                    {
                        _425 = false;
                    }
                    bool _431;
                    if (!_425)
                    {
                        _431 = _419 >= _417.z;
                    }
                    else
                    {
                        _431 = false;
                    }
                    vec4 _451;
                    if (_425)
                    {
                        _451 = vec4(_413.yzx, 0.0);
                    }
                    else
                    {
                        vec4 _450;
                        if (_431)
                        {
                            _450 = vec4(_413.zxy, 1.0);
                        }
                        else
                        {
                            _450 = vec4(_413, 2.0);
                        }
                        _451 = _450;
                    }
                    _514 = ((((_451.xy / vec2(max(abs(_451.z), 9.9999997473787516355514526367188e-06))) * 0.4961240291595458984375) + vec2(0.5)) + vec2(_451.w, float(_451.z < 0.0))) * vec2(0.3333333432674407958984375, 0.5);
                }
                else
                {
                    vec3 _466 = normalize(_413);
                    float _467 = _466.y;
                    float _473 = float(int(sign(_467))) * pow(abs(_467), 0.60000002384185791015625);
                    float _481 = sqrt(max(1.0 - (_473 * _473), 0.0)) / max(length(_466.xz), 9.9999997473787516355514526367188e-06);
                    float _483 = _466.x * _481;
                    float _485 = _466.z * _481;
                    vec3 _493 = vec3(_483, _473, _485) / vec3((abs(_483) + abs(_473)) + abs(_485));
                    vec2 _511;
                    if (_493.y >= 0.0)
                    {
                        _511 = _493.xz;
                    }
                    else
                    {
                        _511 = (vec2(1.0) - abs(_493.zx)) * vec2((_493.x < 0.0) ? (-1.0) : 1.0, (_493.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _514 = (_511 * 0.5) + vec2(0.5);
                }
                _521 = mix(textureLod(texture2, _406, 0.0), textureLod(nextMap, _514, 0.0), vec4(shownPart));
                break;
            } while(false);
            _582 = vec3(_289);
            _583 = _521;
            break;
        }
        vec2 _527 = (gl_FragCoord.xy - shownPlace.xy) * shownPlace.zw;
        vec2 _531 = (_527 * farSize) - vec2(0.5);
        vec2 _532 = floor(_531);
        vec2 _533 = _531 - _532;
        vec3 _535;
        float _538;
        _535 = vec3(0.0);
        _538 = 0.0;
        vec3 _536;
        float _539;
        for (int _540 = 0; _540 < 4; _535 = _536, _538 = _539, _540++)
        {
            vec2 _549 = vec2(float(_540 - 2 * (_540 / 2)), float(_540 / 2));
            vec4 _556 = textureLod(nextMap, ((_532 + _549) + vec2(0.5)) / farSize, 0.0);
            vec2 _559 = mix(vec2(1.0) - _533, _533, _549);
            float _569;
            if (_556.x > 0.0)
            {
                _569 = (_559.x * _559.y) + 0.001000000047497451305389404296875;
            }
            else
            {
                _569 = 0.0;
            }
            _536 = _535 + (_556.xyz * _569);
            _539 = _538 + _569;
        }
        vec3 _577;
        if (_538 > 0.0)
        {
            _577 = _535 / vec3(_538);
        }
        else
        {
            _577 = vec3(0.0);
        }
        _582 = _577;
        _583 = textureLod(texture2, _527, 0.0);
        break;
    } while(false);
    bool _592;
    if (shownSlice > 0)
    {
        _592 = _583.w >= 0.00200000009499490261077880859375;
    }
    else
    {
        _592 = false;
    }
    float _774;
    vec4 _775;
    if (_592)
    {
        float _772;
        vec4 _773;
        do
        {
            vec2 _602 = (gl_FragCoord.xy - shownPlace.xy) * shownPlace.zw;
            vec2 _604;
            float _607;
            _604 = vec2(0.0);
            _607 = 1.0;
            for (int _609 = 0; _609 < 9; )
            {
                vec4 _627 = textureLod(solidMap, _602 + (vec2(float((_609 - 3 * (_609 / 3)) - 1), float((_609 / 3) - 1)) * solidTexel), 0.0);
                float _628 = _627.x;
                _604 = max(_604, vec2(_628, (_628 < 1.0) ? _628 : 0.0));
                _607 = min(_607, _628);
                _609++;
                continue;
            }
            vec3 _649 = (vec3(cloudToDepth.x) / max(vec3(cloudToDepth.y) - vec3(_607, _604), vec3(9.999999717180685365747194737196e-10))) / vec3(max(dot(_134, cloudForward), 0.001000000047497451305389404296875));
            float _656;
            if (_607 < 1.0)
            {
                _656 = _649.x * 0.001000000047497451305389404296875;
            }
            else
            {
                _656 = 1000000.0;
            }
            float _663;
            if (_604.x < 1.0)
            {
                _663 = _649.y * 0.001000000047497451305389404296875;
            }
            else
            {
                _663 = 1000000.0;
            }
            bool _670;
            if (_656 >= 1000000.0)
            {
                _670 = _582.y < 1.0;
            }
            else
            {
                _670 = false;
            }
            if (_670)
            {
                bool _673 = shownSlice == 1;
                float _681;
                if (_673)
                {
                    _681 = 0.5;
                }
                else
                {
                    _681 = 0.5 / (1.0 - (0.5 * _583.w));
                }
                float _691;
                if (_673)
                {
                    _691 = (_582.x + _582.y) * 0.5;
                }
                else
                {
                    _691 = (_582.x + _582.z) * 0.5;
                }
                _772 = _691;
                _773 = _583 * _681;
                break;
            }
            bool _693 = _656 < 1000000.0;
            float _719;
            if (_693)
            {
                float _717;
                if (_656 < _582.x)
                {
                    _717 = 0.5 * clamp((_656 - _582.y) / max(_582.x - _582.y, 9.9999997473787516355514526367188e-05), 0.0, 1.0);
                }
                else
                {
                    _717 = 0.5 + (0.5 * clamp((_656 - _582.x) / max(_582.z - _582.x, 9.9999997473787516355514526367188e-05), 0.0, 1.0));
                }
                _719 = _583.w * _717;
            }
            else
            {
                _719 = 0.0;
            }
            if (shownSlice == 1)
            {
                _772 = min(_582.x, _656 * 0.9700000286102294921875);
                _773 = _583 * (_719 / _583.w);
                break;
            }
            bool _728 = _663 < 1000000.0;
            float _755;
            if (_728)
            {
                float _752;
                if (_663 < _582.x)
                {
                    _752 = 0.5 * clamp((_663 - _582.y) / max(_582.x - _582.y, 9.9999997473787516355514526367188e-05), 0.0, 1.0);
                }
                else
                {
                    _752 = 0.5 + (0.5 * clamp((_663 - _582.x) / max(_582.z - _582.x, 9.9999997473787516355514526367188e-05), 0.0, 1.0));
                }
                _755 = _583.w * _752;
            }
            else
            {
                _755 = _583.w;
            }
            float _767;
            if (_728)
            {
                _767 = _663 * 0.9700000286102294921875;
            }
            else
            {
                _767 = max(_582.x, _649.z * 0.001030000043101608753204345703125);
            }
            _772 = _693 ? _767 : _582.x;
            _773 = _583 * (clamp((_755 - _719) / max(1.0 - _719, 0.001000000047497451305389404296875), 0.0, 1.0) / _583.w);
            break;
        } while(false);
        _774 = _772;
        _775 = _773;
    }
    else
    {
        _774 = _582.x;
        _775 = _583;
    }
    if (_775.w < 0.00200000009499490261077880859375)
    {
        discard;
    }
    vec3 _782 = _775.xyz / vec3(_775.w);
    vec3 _820;
    if (isUnbounded != 0)
    {
        _820 = _782;
    }
    else
    {
        vec3 _819;
        do
        {
            float _795 = max(_782.x, max(_782.y, _782.z));
            if (_795 < 0.7599999904632568359375)
            {
                _819 = _782;
                break;
            }
            float _801 = 1.0 - (0.0576000027358531951904296875 / (_795 + (-0.519999980926513671875)));
            _819 = mix(mix(vec3(_801), (_782 * _801) / vec3(_795), vec3(1.0 / ((0.1500000059604644775390625 * (_795 - _801)) + 1.0))), mix(_782, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_782, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _782)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _820 = _819;
    }
    vec4 _825 = vec4(_820 * _775.w, _775.w);
    float _828 = _774 * 1000.0;
    vec4 _1016;
    do
    {
        if (mistAhead.w <= 0.0)
        {
            _1016 = _825;
            break;
        }
        float _840 = max(dot(_134, mistAhead.xyz), 0.00999999977648258209228515625);
        float _846 = min(1.0 / mistAcross.w, _828 * _840);
        vec3 _848 = _134 * (_846 / _840);
        vec2 _861 = vec2(0.5) + ((vec2(dot(_848, mistAcross.xyz), dot(_848, mistUpward.xyz)) * 0.5) / vec2(max(_846, 9.9999997473787516355514526367188e-05)));
        float _867 = sqrt(clamp(_846 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _870 = floor(_867 + (-0.5));
        float _871 = (_867 - 1.0) - _870;
        float _872 = _870 - 1.0;
        vec4 _897;
        do
        {
            if (_872 < 0.0)
            {
                _897 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _887 = mistTile.xy * 0.5;
            _897 = textureLod(mistMap, (vec2(_872 - mistTile.z * trunc(_872 / mistTile.z), floor(_872 / mistTile.z)) + clamp(_861, _887, vec2(1.0) - _887)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _898 = 0.5 - _871;
        float _904 = min(_870 + 1.0, mistUpward.w - 1.0);
        vec4 _929;
        do
        {
            if (_904 < 0.0)
            {
                _929 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _919 = mistTile.xy * 0.5;
            _929 = textureLod(mistMap, (vec2(_904 - mistTile.z * trunc(_904 / mistTile.z), floor(_904 / mistTile.z)) + clamp(_861, _919, vec2(1.0) - _919)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _930 = 0.5 + _871;
        vec4 _958;
        do
        {
            if (_870 < 0.0)
            {
                _958 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _948 = mistTile.xy * 0.5;
            _958 = textureLod(mistMap, (vec2(_870 - mistTile.z * trunc(_870 / mistTile.z), floor(_870 / mistTile.z)) + clamp(_861, _948, vec2(1.0) - _948)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _963 = ((_897 * ((0.5 * _898) * _898)) + (_958 * (0.75 - (_871 * _871)))) + (_929 * ((0.5 * _930) * _930));
        vec3 _965 = eye + _848;
        float _980 = max((eye.y - fogFloor) * fogThinning, -4.0);
        float _983 = max((_965.y - fogFloor) * fogThinning, -4.0);
        float _984 = _983 - _980;
        float _998;
        if (abs(_984) > 0.001000000047497451305389404296875)
        {
            _998 = (exp(-_980) - exp(-_983)) / _984;
        }
        else
        {
            _998 = exp(-_980);
        }
        float _1005 = min(_963.w / max(exp(((-fogThickness) * length(_965 - eye)) * _998), 0.00999999977648258209228515625), 1.0 / max(_775.w, 0.00999999977648258209228515625));
        float _1009 = _775.w * _1005;
        vec3 _1011 = (_825.xyz * _1005) + (_963.xyz * _1009);
        _1016 = vec4(_1011, _1009);
        break;
    } while(false);
    float _1059;
    if (_774 > 0.0)
    {
        _1059 = clamp(cloudToDepth.y - (cloudToDepth.x / (_828 * max(dot(_134, cloudForward), 0.001000000047497451305389404296875))), 0.0, 1.0);
    }
    else
    {
        _1059 = 1.0;
    }
    finalColor = vec4((max((pow(max(_1016.xyz / vec3(max(_1016.w, 9.9999997473787516355514526367188e-06)), vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125)) * _1016.w, _1016.w) * shownShare.x;
    gl_FragDepth = _1059;
}
