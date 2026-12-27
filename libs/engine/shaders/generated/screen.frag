// Made from screen.frag.hlsl by tools/build_shaders.py; edit that file instead. cd1abf932cf72d94
uniform vec2 texel;
uniform vec2 furthest;
uniform vec2 whole;
uniform float bloom;
uniform float exposure;
uniform vec3 tint;
uniform float contrast;
uniform float saturation;
uniform float vignette;
uniform float sharpening;
uniform float grain;
uniform float seed;
uniform float blur;
uniform int hasSolids;
uniform int hasClouds;
uniform float blurNearest;
uniform int isExact;
uniform int tone;
uniform int adapts;
uniform vec3 wash;
uniform float washPad;
uniform vec3 rayCorner;
uniform float depthScale;
uniform vec3 rayAcross;
uniform float depthEnd;
uniform vec3 rayAlong;
uniform float eyePad;
uniform vec3 eye;
uniform float eyePad2;
uniform mat4 toBefore;
uniform vec3 moved;
uniform float movedPad;
uniform vec3 solidForward;
uniform float solidPad;
uniform vec2 cloudSize;
uniform vec2 cloudPad;

uniform sampler2D texture0;
uniform sampler2D solidMap;
uniform sampler2D cloudFarMap;
uniform sampler2D bloomMap;
uniform sampler2D exposureMap;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _183 = pass_TEXCOORD0 / whole;
    vec2 _188 = texel * 0.5;
    vec4 _193 = texture(texture0, clamp(pass_TEXCOORD0, _188, furthest));
    vec3 _194 = _193.xyz;
    vec3 _512;
    if (blur > 0.0)
    {
        vec3 _454;
        do
        {
            vec3 _215 = (rayCorner + (rayAcross * _183.x)) + (rayAlong * _183.y);
            bool _218 = hasSolids != 0;
            float _227;
            if (_218)
            {
                _227 = textureLod(solidMap, _183, 0.0).x;
            }
            else
            {
                _227 = 1.0;
            }
            float _245;
            if (_227 < 1.0)
            {
                _245 = (depthScale / max(depthEnd - _227, 9.999999717180685365747194737196e-10)) / max(dot(normalize(_215), solidForward), 0.001000000047497451305389404296875);
            }
            else
            {
                _245 = 1000000.0;
            }
            if (_245 < blurNearest)
            {
                _454 = _194;
                break;
            }
            float _329;
            if (_245 < 1000000.0)
            {
                _329 = _245;
            }
            else
            {
                vec2 _257 = _183 * cloudSize;
                vec2 _259 = floor(_257) + vec2(0.5);
                vec2 _260 = _257 - _259;
                float _262;
                _262 = 0.0;
                float _263;
                int _265 = 0;
                for (;;)
                {
                    bool _275;
                    if (_265 < 9)
                    {
                        _275 = hasClouds != 0;
                    }
                    else
                    {
                        _275 = false;
                    }
                    if (_275)
                    {
                        float _279 = float((_265 - 3 * (_265 / 3)) - 1);
                        float _282 = float((_265 / 3) - 1);
                        vec2 _283 = vec2(_279, _282);
                        vec2 _285 = abs(_260 - _283);
                        float _297;
                        if (_279 == 0.0)
                        {
                            float _290 = _285.x;
                            _297 = 0.75 - (_290 * _290);
                        }
                        else
                        {
                            float _294 = 1.5 - _285.x;
                            _297 = (0.5 * _294) * _294;
                        }
                        float _309;
                        if (_282 == 0.0)
                        {
                            float _302 = _285.y;
                            _309 = 0.75 - (_302 * _302);
                        }
                        else
                        {
                            float _306 = 1.5 - _285.y;
                            _309 = (0.5 * _306) * _306;
                        }
                        float _317 = textureLod(cloudFarMap, (_259 + _283) / cloudSize, 0.0).x * 1000.0;
                        float _324;
                        if (_317 > 0.0)
                        {
                            _324 = (_297 * _309) / _317;
                        }
                        else
                        {
                            _324 = 0.0;
                        }
                        _263 = _262 + _324;
                        _262 = _263;
                        _265++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                _329 = max(min(1.0 / max(_262, 9.999999717180685365747194737196e-10), 1000000.0), blurNearest);
            }
            vec4 _341 = toBefore * vec4((normalize(_215) * _329) + moved, 0.0);
            float _343 = _341.w;
            vec2 _350 = (_183 - (((_341.xy / vec2(max(_343, 9.9999997473787516355514526367188e-06))) * 0.5) + vec2(0.5))) * blur;
            bool _358;
            if (_343 > 0.0)
            {
                _358 = length((_350 / texel) * whole) < 1.0;
            }
            else
            {
                _358 = true;
            }
            if (_358)
            {
                _454 = _194;
                break;
            }
            vec2 _364 = _350 * min(0.119999997317790985107421875 / length(_350), 1.0);
            float _373 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy + vec2(seed * 5.588237762451171875), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
            vec4 _379;
            _379 = vec4(_193.xyz, 1.0);
            vec4 _380;
            for (int _382 = 0; _382 < 20; _379 = _380, _382++)
            {
                vec2 _392 = _183 + (_364 * (((float(_382) + _373) * 0.0500000007450580596923828125) - 0.5));
                bool _405;
                if (all(greaterThan(_392, vec2(0.0))))
                {
                    _405 = all(lessThan(_392, vec2(1.0)));
                }
                else
                {
                    _405 = false;
                }
                bool _436;
                if (_405)
                {
                    float _416;
                    if (_218)
                    {
                        _416 = textureLod(solidMap, _392, 0.0).x;
                    }
                    else
                    {
                        _416 = 1.0;
                    }
                    float _434;
                    if (_416 < 1.0)
                    {
                        _434 = (depthScale / max(depthEnd - _416, 9.999999717180685365747194737196e-10)) / max(dot(normalize((rayCorner + (rayAcross * _392.x)) + (rayAlong * _392.y)), solidForward), 0.001000000047497451305389404296875);
                    }
                    else
                    {
                        _434 = 1000000.0;
                    }
                    _436 = _434 >= blurNearest;
                }
                else
                {
                    _436 = false;
                }
                if (_436)
                {
                    _380 = _379 + vec4(textureLod(texture0, clamp(_392 * whole, _188, furthest), 0.0).xyz, 1.0);
                }
                else
                {
                    _380 = _379;
                }
            }
            _454 = _379.xyz / vec3(_379.w);
            break;
        } while(false);
        _512 = _454;
    }
    else
    {
        vec3 _511;
        if (sharpening > 0.0)
        {
            vec2 _462 = vec2(0.0, texel.y);
            vec3 _469 = texture(texture0, clamp(pass_TEXCOORD0 + _462, _188, furthest)).xyz;
            vec3 _476 = texture(texture0, clamp(pass_TEXCOORD0 - _462, _188, furthest)).xyz;
            vec2 _479 = vec2(texel.x, 0.0);
            vec3 _486 = texture(texture0, clamp(pass_TEXCOORD0 - _479, _188, furthest)).xyz;
            vec3 _493 = texture(texture0, clamp(pass_TEXCOORD0 + _479, _188, furthest)).xyz;
            _511 = clamp(_194 + (((((((_194 * 4.0) - _469) - _476) - _486) - _493) * 0.25) * sharpening), min(_194, min(min(_469, _476), min(_486, _493))), max(_194, max(max(_469, _476), max(_486, _493))));
        }
        else
        {
            _511 = _194;
        }
        _512 = _511;
    }
    vec3 _519 = mix(_512 * vec3(0.077399380505084991455078125), pow(max((_512 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _512));
    vec3 _532;
    if (bloom > 0.0)
    {
        _532 = _519 + (texture(bloomMap, _183).xyz * bloom);
    }
    else
    {
        _532 = _519;
    }
    vec2 _534 = (_183 * 2.0) - vec2(1.0);
    float _551;
    if (adapts != 0)
    {
        _551 = exposure * textureLod(exposureMap, vec2(0.5), 0.0).x;
    }
    else
    {
        _551 = exposure;
    }
    vec3 _562 = _532 * ((tint * _551) * (1.0 - (vignette * smoothstep(0.20000000298023223876953125, 2.0, dot(_534, _534)))));
    float _563 = dot(_562, vec3(0.2125999927520751953125, 0.715200006961822509765625, 0.072200000286102294921875));
    vec3 _572 = max(mix(vec3(_563), _562, vec3(saturation)), vec3(0.0)) * wash;
    vec3 _582;
    if (contrast != 1.0)
    {
        _582 = pow(_572 * vec3(5.5555553436279296875), vec3(contrast)) * 0.180000007152557373046875;
    }
    else
    {
        _582 = _572;
    }
    vec3 _665;
    do
    {
        bool _593;
        if (isExact == 0)
        {
            _593 = tone == 3;
        }
        else
        {
            _593 = true;
        }
        if (_593)
        {
            _665 = min(_582, vec3(1.0));
            break;
        }
        if (tone == 1)
        {
            vec3 _602 = _582 * mat3(vec3(0.59719002246856689453125, 0.354579985141754150390625, 0.048229999840259552001953125), vec3(0.075999997556209564208984375, 0.908339977264404296875, 0.0156599991023540496826171875), vec3(0.0284000001847743988037109375, 0.13382999598979949951171875, 0.837769985198974609375));
            _665 = clamp((((_602 * (_602 + vec3(0.02457859925925731658935546875))) - vec3(9.0537003416102379560470581054688e-05)) / ((_602 * ((_602 * 0.98372900485992431640625) + vec3(0.4329510033130645751953125))) + vec3(0.23808099329471588134765625))) * mat3(vec3(1.60475003719329833984375, -0.5310800075531005859375, -0.0736699998378753662109375), vec3(-0.10208000242710113525390625, 1.108129978179931640625, -0.00604999996721744537353515625), vec3(-0.00326999998651444911956787109375, -0.07276000082492828369140625, 1.0760200023651123046875)), vec3(0.0), vec3(1.0));
            break;
        }
        if (tone == 2)
        {
            float _616 = dot(_582, vec3(0.2125999927520751953125, 0.715200006961822509765625, 0.072200000286102294921875));
            vec3 _626 = (_582 * (vec3(1.0) + (_582 * vec3(0.0625)))) / (vec3(1.0) + _582);
            _665 = min(mix((_582 * ((_616 * (1.0 + (_616 * 0.0625))) / (1.0 + _616))) / vec3(max(_616, 9.9999997473787516355514526367188e-06)), _626, clamp(_626, vec3(0.0), vec3(1.0))), vec3(1.0));
            break;
        }
        vec3 _664;
        do
        {
            float _640 = max(_582.x, max(_582.y, _582.z));
            if (_640 < 0.7599999904632568359375)
            {
                _664 = _582;
                break;
            }
            float _646 = 1.0 - (0.0576000027358531951904296875 / (_640 + (-0.519999980926513671875)));
            _664 = mix(mix(vec3(_646), (_582 * _646) / vec3(_640), vec3(1.0 / ((0.1500000059604644775390625 * (_640 - _646)) + 1.0))), mix(_582, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_582, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _582)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _665 = _664;
        break;
    } while(false);
    vec3 _684 = max((pow(max(_665, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy + vec2(seed * 5.588237762451171875), vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125);
    vec3 _737;
    if (grain > 0.0)
    {
        vec2 _692 = gl_FragCoord.xy + vec2(seed * 13.36999988555908203125);
        vec3 _697 = fract(vec3(_692.xyx) * 0.103100001811981201171875);
        vec3 _702 = _697 + vec3(dot(_697, _697.yzx + vec3(33.3300018310546875)));
        vec3 _714 = fract(vec3((_692 + vec2(71.0)).xyx) * 0.103100001811981201171875);
        vec3 _719 = _714 + vec3(dot(_714, _714.yzx + vec3(33.3300018310546875)));
        _737 = _684 + vec3(((((fract((_702.x + _702.y) * _702.z) + fract((_719.x + _719.y) * _719.z)) - 1.0) * grain) * 0.119999997317790985107421875) * (1.0 - ((0.60000002384185791015625 * _563) / (_563 + 0.300000011920928955078125))));
    }
    else
    {
        _737 = _684;
    }
    finalColor = vec4(_737, 1.0);
}
