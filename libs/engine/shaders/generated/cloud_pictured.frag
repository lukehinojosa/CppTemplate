// Made from cloud_pictured.frag.hlsl by tools/build_shaders.py; edit that file instead. 9811db6242d7fc07
float _89;

uniform vec4 cloudSpans[4];
uniform vec4 cloudMaps[4];
uniform vec4 cloudShapes[4];
uniform vec4 cloudSuns[32];
uniform vec4 cloudWays;
uniform vec4 cloudMoreWays;
uniform vec4 cloudFronts;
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
uniform vec4 shownPlace;
uniform vec3 shownMoved;
uniform float shownPart;
uniform vec3 nextMoved;
uniform float isEveryWay;

uniform sampler2D texture2;
uniform sampler2D nextMap;

in vec3 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _97 = normalize(pass_TEXCOORD0);
    float _384;
    vec4 _385;
    do
    {
        if (isEveryWay > 0.0)
        {
            float _252;
            do
            {
                float _113;
                float _115;
                float _249;
                bool _250;
                int _109 = 0;
                float _112;
                float _114;
                for (;;)
                {
                    if (_109 < 4)
                    {
                        float _119 = _97.y;
                        int _140 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
                        bool _141 = _119 < 0.0;
                        bool _145;
                        if (_141)
                        {
                            _145 = _109 < _140;
                        }
                        else
                        {
                            _145 = false;
                        }
                        int _151;
                        if (_145)
                        {
                            _151 = (_140 - 1) - _109;
                        }
                        else
                        {
                            _151 = _109;
                        }
                        bool _160;
                        if (_151 < cloudCount)
                        {
                            _160 = cloudSpans[_151].z > 0.0;
                        }
                        else
                        {
                            _160 = false;
                        }
                        bool _240;
                        if (_160)
                        {
                            float _167 = cloudSpans[_151].x + cloudSpans[_151].y;
                            float _237;
                            float _238;
                            bool _239;
                            do
                            {
                                float _173 = (cloudRadius + cloudHeight) * _119;
                                float _176 = 2.0 * cloudRadius;
                                float _178 = (cloudHeight - _167) * ((cloudHeight + _167) + _176);
                                float _182 = (cloudHeight - cloudSpans[_151].x) * ((cloudHeight + cloudSpans[_151].x) + _176);
                                float _183 = _173 * _173;
                                float _187 = _183 - _178;
                                float _188 = _183 - _182;
                                if (_187 <= 0.0)
                                {
                                    _237 = 0.0;
                                    _238 = 0.0;
                                    _239 = false;
                                    break;
                                }
                                if (cloudHeight < cloudSpans[_151].x)
                                {
                                    bool _198;
                                    if (_141)
                                    {
                                        _198 = (_183 - (cloudHeight * (cloudHeight + _176))) > 0.0;
                                    }
                                    else
                                    {
                                        _198 = false;
                                    }
                                    if (_198)
                                    {
                                        _237 = 0.0;
                                        _238 = 0.0;
                                        _239 = false;
                                        break;
                                    }
                                    _237 = (-_178) / (sqrt(_187) + _173);
                                    _238 = (-_182) / (sqrt(_188) + _173);
                                    _239 = true;
                                    break;
                                }
                                bool _209 = cloudHeight > _167;
                                bool _213;
                                if (_209)
                                {
                                    _213 = _119 >= 0.0;
                                }
                                else
                                {
                                    _213 = false;
                                }
                                if (_213)
                                {
                                    _237 = 0.0;
                                    _238 = 0.0;
                                    _239 = false;
                                    break;
                                }
                                float _222;
                                if (_209)
                                {
                                    _222 = _178 / (sqrt(_187) - _173);
                                }
                                else
                                {
                                    _222 = 0.0;
                                }
                                bool _226;
                                if (_141)
                                {
                                    _226 = _188 > 0.0;
                                }
                                else
                                {
                                    _226 = false;
                                }
                                float _235;
                                if (_226)
                                {
                                    _235 = _182 / (sqrt(_188) - _173);
                                }
                                else
                                {
                                    _235 = sqrt(_187) - _173;
                                }
                                _237 = _235;
                                _238 = _222;
                                _239 = _235 > _222;
                                break;
                            } while(false);
                            _113 = _237;
                            _115 = _238;
                            _240 = _239;
                        }
                        else
                        {
                            _113 = _112;
                            _115 = _114;
                            _240 = false;
                        }
                        if (_240)
                        {
                            _249 = _115 + min((_113 - _115) * 0.4000000059604644775390625, cloudSpans[_151].y);
                            _250 = true;
                            break;
                        }
                        _109++;
                        _112 = _113;
                        _114 = _115;
                        continue;
                    }
                    else
                    {
                        _249 = _89;
                        _250 = false;
                        break;
                    }
                }
                if (_250)
                {
                    _252 = _249;
                    break;
                }
                _252 = 0.0;
                break;
            } while(false);
            vec3 _256 = _97 * max(_252, 1.0);
            vec3 _260 = normalize(_256 + shownMoved);
            float _261 = _260.y;
            float _267 = float(int(sign(_261))) * pow(abs(_261), 0.60000002384185791015625);
            float _275 = sqrt(max(1.0 - (_267 * _267), 0.0)) / max(length(_260.xz), 9.9999997473787516355514526367188e-06);
            float _277 = _260.x * _275;
            float _279 = _260.z * _275;
            vec3 _287 = vec3(_277, _267, _279) / vec3((abs(_277) + abs(_267)) + abs(_279));
            vec2 _305;
            if (_287.y >= 0.0)
            {
                _305 = _287.xz;
            }
            else
            {
                _305 = (vec2(1.0) - abs(_287.zx)) * vec2((_287.x < 0.0) ? (-1.0) : 1.0, (_287.z < 0.0) ? (-1.0) : 1.0);
            }
            vec3 _315 = normalize(_256 + nextMoved);
            float _316 = _315.y;
            float _322 = float(int(sign(_316))) * pow(abs(_316), 0.60000002384185791015625);
            float _330 = sqrt(max(1.0 - (_322 * _322), 0.0)) / max(length(_315.xz), 9.9999997473787516355514526367188e-06);
            float _332 = _315.x * _330;
            float _334 = _315.z * _330;
            vec3 _342 = vec3(_332, _322, _334) / vec3((abs(_332) + abs(_322)) + abs(_334));
            vec2 _360;
            if (_342.y >= 0.0)
            {
                _360 = _342.xz;
            }
            else
            {
                _360 = (vec2(1.0) - abs(_342.zx)) * vec2((_342.x < 0.0) ? (-1.0) : 1.0, (_342.z < 0.0) ? (-1.0) : 1.0);
            }
            _384 = _252;
            _385 = mix(textureLod(texture2, (_305 * 0.5) + vec2(0.5), 0.0), textureLod(nextMap, (_360 * 0.5) + vec2(0.5), 0.0), vec4(shownPart));
            break;
        }
        vec2 _374 = (gl_FragCoord.xy - shownPlace.xy) * shownPlace.zw;
        _384 = textureLod(nextMap, _374, 0.0).x;
        _385 = textureLod(texture2, _374, 0.0);
        break;
    } while(false);
    if (_385.w < 0.00200000009499490261077880859375)
    {
        discard;
    }
    vec3 _392 = _385.xyz / vec3(_385.w);
    vec3 _435;
    if (isUnbounded != 0)
    {
        _435 = _392;
    }
    else
    {
        vec3 _434;
        do
        {
            float _410 = max(_392.x, max(_392.y, _392.z));
            if (_410 < 0.7599999904632568359375)
            {
                _434 = _392;
                break;
            }
            float _416 = 1.0 - (0.0576000027358531951904296875 / (_410 + (-0.519999980926513671875)));
            _434 = mix(mix(vec3(_416), (_392 * _416) / vec3(_410), vec3(1.0 / ((0.1500000059604644775390625 * (_410 - _416)) + 1.0))), mix(_392, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_392, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _392)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _435 = _434;
    }
    float _466;
    if (_384 > 0.0)
    {
        _466 = clamp(cloudToDepth.y - (cloudToDepth.x / ((_384 * 1000.0) * max(dot(_97, cloudForward), 0.001000000047497451305389404296875))), 0.0, 1.0);
    }
    else
    {
        _466 = 1.0;
    }
    finalColor = vec4((max((pow(max(_435, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125)) * _385.w, _385.w);
    gl_FragDepth = _466;
}
