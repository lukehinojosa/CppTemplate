// Made from cloud_kept_shown.frag.hlsl by tools/build_shaders.py; edit that file instead. 4166fe3e5d0cbcf8
float _104;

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
uniform sampler2D mistMap;

in vec3 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _115 = normalize(pass_TEXCOORD0);
    float _262;
    do
    {
        float _123;
        float _125;
        float _259;
        bool _260;
        int _119 = 0;
        float _122;
        float _124;
        for (;;)
        {
            if (_119 < 4)
            {
                float _129 = _115.y;
                int _150 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
                bool _151 = _129 < 0.0;
                bool _155;
                if (_151)
                {
                    _155 = _119 < _150;
                }
                else
                {
                    _155 = false;
                }
                int _161;
                if (_155)
                {
                    _161 = (_150 - 1) - _119;
                }
                else
                {
                    _161 = _119;
                }
                bool _170;
                if (_161 < cloudCount)
                {
                    _170 = cloudSpans[_161].z > 0.0;
                }
                else
                {
                    _170 = false;
                }
                bool _250;
                if (_170)
                {
                    float _177 = cloudSpans[_161].x + cloudSpans[_161].y;
                    float _247;
                    float _248;
                    bool _249;
                    do
                    {
                        float _183 = (cloudRadius + cloudHeight) * _129;
                        float _186 = 2.0 * cloudRadius;
                        float _188 = (cloudHeight - _177) * ((cloudHeight + _177) + _186);
                        float _192 = (cloudHeight - cloudSpans[_161].x) * ((cloudHeight + cloudSpans[_161].x) + _186);
                        float _193 = _183 * _183;
                        float _197 = _193 - _188;
                        float _198 = _193 - _192;
                        if (_197 <= 0.0)
                        {
                            _247 = 0.0;
                            _248 = 0.0;
                            _249 = false;
                            break;
                        }
                        if (cloudHeight < cloudSpans[_161].x)
                        {
                            bool _208;
                            if (_151)
                            {
                                _208 = (_193 - (cloudHeight * (cloudHeight + _186))) > 0.0;
                            }
                            else
                            {
                                _208 = false;
                            }
                            if (_208)
                            {
                                _247 = 0.0;
                                _248 = 0.0;
                                _249 = false;
                                break;
                            }
                            _247 = (-_188) / (sqrt(_197) + _183);
                            _248 = (-_192) / (sqrt(_198) + _183);
                            _249 = true;
                            break;
                        }
                        bool _219 = cloudHeight > _177;
                        bool _223;
                        if (_219)
                        {
                            _223 = _129 >= 0.0;
                        }
                        else
                        {
                            _223 = false;
                        }
                        if (_223)
                        {
                            _247 = 0.0;
                            _248 = 0.0;
                            _249 = false;
                            break;
                        }
                        float _232;
                        if (_219)
                        {
                            _232 = _188 / (sqrt(_197) - _183);
                        }
                        else
                        {
                            _232 = 0.0;
                        }
                        bool _236;
                        if (_151)
                        {
                            _236 = _198 > 0.0;
                        }
                        else
                        {
                            _236 = false;
                        }
                        float _245;
                        if (_236)
                        {
                            _245 = _192 / (sqrt(_198) - _183);
                        }
                        else
                        {
                            _245 = sqrt(_197) - _183;
                        }
                        _247 = _245;
                        _248 = _232;
                        _249 = _245 > _232;
                        break;
                    } while(false);
                    _123 = _247;
                    _125 = _248;
                    _250 = _249;
                }
                else
                {
                    _123 = _122;
                    _125 = _124;
                    _250 = false;
                }
                if (_250)
                {
                    _259 = _125 + min((_123 - _125) * 0.4000000059604644775390625, cloudSpans[_161].y);
                    _260 = true;
                    break;
                }
                _119++;
                _122 = _123;
                _124 = _125;
                continue;
            }
            else
            {
                _259 = _104;
                _260 = false;
                break;
            }
        }
        if (_260)
        {
            _262 = _259;
            break;
        }
        _262 = 0.0;
        break;
    } while(false);
    vec4 _493;
    do
    {
        if (_262 <= 0.0)
        {
            _493 = vec4(0.0);
            break;
        }
        vec3 _271 = _115 * max(_262, 1.0);
        vec3 _274 = _271 + shownMoved;
        bool _277 = areFaces > 0.0;
        vec2 _378;
        if (_277)
        {
            vec3 _281 = abs(_274);
            float _282 = _281.x;
            float _283 = _281.y;
            bool _289;
            if (_282 >= _283)
            {
                _289 = _282 >= _281.z;
            }
            else
            {
                _289 = false;
            }
            bool _295;
            if (!_289)
            {
                _295 = _283 >= _281.z;
            }
            else
            {
                _295 = false;
            }
            vec4 _315;
            if (_289)
            {
                _315 = vec4(_274.yzx, 0.0);
            }
            else
            {
                vec4 _314;
                if (_295)
                {
                    _314 = vec4(_274.zxy, 1.0);
                }
                else
                {
                    _314 = vec4(_274, 2.0);
                }
                _315 = _314;
            }
            _378 = ((((_315.xy / vec2(max(abs(_315.z), 9.9999997473787516355514526367188e-06))) * 0.4961240291595458984375) + vec2(0.5)) + vec2(_315.w, float(_315.z < 0.0))) * vec2(0.3333333432674407958984375, 0.5);
        }
        else
        {
            vec3 _330 = normalize(_274);
            float _331 = _330.y;
            float _337 = float(int(sign(_331))) * pow(abs(_331), 0.60000002384185791015625);
            float _345 = sqrt(max(1.0 - (_337 * _337), 0.0)) / max(length(_330.xz), 9.9999997473787516355514526367188e-06);
            float _347 = _330.x * _345;
            float _349 = _330.z * _345;
            vec3 _357 = vec3(_347, _337, _349) / vec3((abs(_347) + abs(_337)) + abs(_349));
            vec2 _375;
            if (_357.y >= 0.0)
            {
                _375 = _357.xz;
            }
            else
            {
                _375 = (vec2(1.0) - abs(_357.zx)) * vec2((_357.x < 0.0) ? (-1.0) : 1.0, (_357.z < 0.0) ? (-1.0) : 1.0);
            }
            _378 = (_375 * 0.5) + vec2(0.5);
        }
        vec3 _385 = _271 + nextMoved;
        vec2 _486;
        if (_277)
        {
            vec3 _389 = abs(_385);
            float _390 = _389.x;
            float _391 = _389.y;
            bool _397;
            if (_390 >= _391)
            {
                _397 = _390 >= _389.z;
            }
            else
            {
                _397 = false;
            }
            bool _403;
            if (!_397)
            {
                _403 = _391 >= _389.z;
            }
            else
            {
                _403 = false;
            }
            vec4 _423;
            if (_397)
            {
                _423 = vec4(_385.yzx, 0.0);
            }
            else
            {
                vec4 _422;
                if (_403)
                {
                    _422 = vec4(_385.zxy, 1.0);
                }
                else
                {
                    _422 = vec4(_385, 2.0);
                }
                _423 = _422;
            }
            _486 = ((((_423.xy / vec2(max(abs(_423.z), 9.9999997473787516355514526367188e-06))) * 0.4961240291595458984375) + vec2(0.5)) + vec2(_423.w, float(_423.z < 0.0))) * vec2(0.3333333432674407958984375, 0.5);
        }
        else
        {
            vec3 _438 = normalize(_385);
            float _439 = _438.y;
            float _445 = float(int(sign(_439))) * pow(abs(_439), 0.60000002384185791015625);
            float _453 = sqrt(max(1.0 - (_445 * _445), 0.0)) / max(length(_438.xz), 9.9999997473787516355514526367188e-06);
            float _455 = _438.x * _453;
            float _457 = _438.z * _453;
            vec3 _465 = vec3(_455, _445, _457) / vec3((abs(_455) + abs(_445)) + abs(_457));
            vec2 _483;
            if (_465.y >= 0.0)
            {
                _483 = _465.xz;
            }
            else
            {
                _483 = (vec2(1.0) - abs(_465.zx)) * vec2((_465.x < 0.0) ? (-1.0) : 1.0, (_465.z < 0.0) ? (-1.0) : 1.0);
            }
            _486 = (_483 * 0.5) + vec2(0.5);
        }
        _493 = mix(textureLod(texture2, _378, 0.0), textureLod(nextMap, _486, 0.0), vec4(shownPart));
        break;
    } while(false);
    if (_493.w < 0.00200000009499490261077880859375)
    {
        discard;
    }
    vec3 _500 = _493.xyz / vec3(_493.w);
    vec3 _538;
    if (isUnbounded != 0)
    {
        _538 = _500;
    }
    else
    {
        vec3 _537;
        do
        {
            float _513 = max(_500.x, max(_500.y, _500.z));
            if (_513 < 0.7599999904632568359375)
            {
                _537 = _500;
                break;
            }
            float _519 = 1.0 - (0.0576000027358531951904296875 / (_513 + (-0.519999980926513671875)));
            _537 = mix(mix(vec3(_519), (_500 * _519) / vec3(_513), vec3(1.0 / ((0.1500000059604644775390625 * (_513 - _519)) + 1.0))), mix(_500, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_500, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _500)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _538 = _537;
    }
    vec4 _543 = vec4(_538 * _493.w, _493.w);
    vec4 _734;
    do
    {
        if (mistAhead.w <= 0.0)
        {
            _734 = _543;
            break;
        }
        float _558 = max(dot(_115, mistAhead.xyz), 0.00999999977648258209228515625);
        float _564 = min(1.0 / mistAcross.w, (_262 * 1000.0) * _558);
        vec3 _566 = _115 * (_564 / _558);
        vec2 _579 = vec2(0.5) + ((vec2(dot(_566, mistAcross.xyz), dot(_566, mistUpward.xyz)) * 0.5) / vec2(max(_564, 9.9999997473787516355514526367188e-05)));
        float _585 = sqrt(clamp(_564 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _588 = floor(_585 + (-0.5));
        float _589 = (_585 - 1.0) - _588;
        float _590 = _588 - 1.0;
        vec4 _615;
        do
        {
            if (_590 < 0.0)
            {
                _615 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _605 = mistTile.xy * 0.5;
            _615 = textureLod(mistMap, (vec2(_590 - mistTile.z * trunc(_590 / mistTile.z), floor(_590 / mistTile.z)) + clamp(_579, _605, vec2(1.0) - _605)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _616 = 0.5 - _589;
        float _622 = min(_588 + 1.0, mistUpward.w - 1.0);
        vec4 _647;
        do
        {
            if (_622 < 0.0)
            {
                _647 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _637 = mistTile.xy * 0.5;
            _647 = textureLod(mistMap, (vec2(_622 - mistTile.z * trunc(_622 / mistTile.z), floor(_622 / mistTile.z)) + clamp(_579, _637, vec2(1.0) - _637)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _648 = 0.5 + _589;
        vec4 _676;
        do
        {
            if (_588 < 0.0)
            {
                _676 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _666 = mistTile.xy * 0.5;
            _676 = textureLod(mistMap, (vec2(_588 - mistTile.z * trunc(_588 / mistTile.z), floor(_588 / mistTile.z)) + clamp(_579, _666, vec2(1.0) - _666)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _681 = ((_615 * ((0.5 * _616) * _616)) + (_676 * (0.75 - (_589 * _589)))) + (_647 * ((0.5 * _648) * _648));
        vec3 _683 = eye + _566;
        float _698 = max((eye.y - fogFloor) * fogThinning, -4.0);
        float _701 = max((_683.y - fogFloor) * fogThinning, -4.0);
        float _702 = _701 - _698;
        float _716;
        if (abs(_702) > 0.001000000047497451305389404296875)
        {
            _716 = (exp(-_698) - exp(-_701)) / _702;
        }
        else
        {
            _716 = exp(-_698);
        }
        float _723 = min(_681.w / max(exp(((-fogThickness) * length(_683 - eye)) * _716), 0.00999999977648258209228515625), 1.0 / max(_493.w, 0.00999999977648258209228515625));
        float _727 = _493.w * _723;
        vec3 _729 = (_543.xyz * _723) + (_681.xyz * _727);
        _734 = vec4(_729, _727);
        break;
    } while(false);
    finalColor = vec4((max((pow(max(_734.xyz / vec3(max(_734.w, 9.9999997473787516355514526367188e-06)), vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125)) * _734.w, _734.w) * shownShare.x;
}
