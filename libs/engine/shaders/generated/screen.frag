// Made from screen.frag.hlsl by tools/build_shaders.py; edit that file instead. 712f2b831148f816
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
uniform vec2 blurPads;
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

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _135 = texel * 0.5;
    vec4 _140 = texture(texture0, clamp(pass_TEXCOORD0, _135, furthest));
    vec3 _141 = _140.xyz;
    vec3 _462;
    if (blur > 0.0)
    {
        vec3 _404;
        do
        {
            vec2 _153 = pass_TEXCOORD0 / whole;
            vec3 _165 = (rayCorner + (rayAcross * _153.x)) + (rayAlong * _153.y);
            bool _168 = hasSolids != 0;
            float _177;
            if (_168)
            {
                _177 = textureLod(solidMap, _153, 0.0).x;
            }
            else
            {
                _177 = 1.0;
            }
            float _195;
            if (_177 < 1.0)
            {
                _195 = (depthScale / max(depthEnd - _177, 9.999999717180685365747194737196e-10)) / max(dot(normalize(_165), solidForward), 0.001000000047497451305389404296875);
            }
            else
            {
                _195 = 1000000.0;
            }
            if (_195 < blurNearest)
            {
                _404 = _141;
                break;
            }
            float _279;
            if (_195 < 1000000.0)
            {
                _279 = _195;
            }
            else
            {
                vec2 _207 = _153 * cloudSize;
                vec2 _209 = floor(_207) + vec2(0.5);
                vec2 _210 = _207 - _209;
                float _212;
                _212 = 0.0;
                float _213;
                int _215 = 0;
                for (;;)
                {
                    bool _225;
                    if (_215 < 9)
                    {
                        _225 = hasClouds != 0;
                    }
                    else
                    {
                        _225 = false;
                    }
                    if (_225)
                    {
                        float _229 = float((_215 - 3 * (_215 / 3)) - 1);
                        float _232 = float((_215 / 3) - 1);
                        vec2 _233 = vec2(_229, _232);
                        vec2 _235 = abs(_210 - _233);
                        float _247;
                        if (_229 == 0.0)
                        {
                            float _240 = _235.x;
                            _247 = 0.75 - (_240 * _240);
                        }
                        else
                        {
                            float _244 = 1.5 - _235.x;
                            _247 = (0.5 * _244) * _244;
                        }
                        float _259;
                        if (_232 == 0.0)
                        {
                            float _252 = _235.y;
                            _259 = 0.75 - (_252 * _252);
                        }
                        else
                        {
                            float _256 = 1.5 - _235.y;
                            _259 = (0.5 * _256) * _256;
                        }
                        float _267 = textureLod(cloudFarMap, (_209 + _233) / cloudSize, 0.0).x * 1000.0;
                        float _274;
                        if (_267 > 0.0)
                        {
                            _274 = (_247 * _259) / _267;
                        }
                        else
                        {
                            _274 = 0.0;
                        }
                        _213 = _212 + _274;
                        _212 = _213;
                        _215++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                _279 = max(min(1.0 / max(_212, 9.999999717180685365747194737196e-10), 1000000.0), blurNearest);
            }
            vec4 _291 = toBefore * vec4((normalize(_165) * _279) + moved, 0.0);
            float _293 = _291.w;
            vec2 _300 = (_153 - (((_291.xy / vec2(max(_293, 9.9999997473787516355514526367188e-06))) * 0.5) + vec2(0.5))) * blur;
            bool _308;
            if (_293 > 0.0)
            {
                _308 = length((_300 / texel) * whole) < 1.0;
            }
            else
            {
                _308 = true;
            }
            if (_308)
            {
                _404 = _141;
                break;
            }
            vec2 _314 = _300 * min(0.119999997317790985107421875 / length(_300), 1.0);
            float _323 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy + vec2(seed * 5.588237762451171875), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
            vec4 _329;
            _329 = vec4(_140.xyz, 1.0);
            vec4 _330;
            for (int _332 = 0; _332 < 20; _329 = _330, _332++)
            {
                vec2 _342 = _153 + (_314 * (((float(_332) + _323) * 0.0500000007450580596923828125) - 0.5));
                bool _355;
                if (all(greaterThan(_342, vec2(0.0))))
                {
                    _355 = all(lessThan(_342, vec2(1.0)));
                }
                else
                {
                    _355 = false;
                }
                bool _386;
                if (_355)
                {
                    float _366;
                    if (_168)
                    {
                        _366 = textureLod(solidMap, _342, 0.0).x;
                    }
                    else
                    {
                        _366 = 1.0;
                    }
                    float _384;
                    if (_366 < 1.0)
                    {
                        _384 = (depthScale / max(depthEnd - _366, 9.999999717180685365747194737196e-10)) / max(dot(normalize((rayCorner + (rayAcross * _342.x)) + (rayAlong * _342.y)), solidForward), 0.001000000047497451305389404296875);
                    }
                    else
                    {
                        _384 = 1000000.0;
                    }
                    _386 = _384 >= blurNearest;
                }
                else
                {
                    _386 = false;
                }
                if (_386)
                {
                    _330 = _329 + vec4(textureLod(texture0, clamp(_342 * whole, _135, furthest), 0.0).xyz, 1.0);
                }
                else
                {
                    _330 = _329;
                }
            }
            _404 = _329.xyz / vec3(_329.w);
            break;
        } while(false);
        _462 = _404;
    }
    else
    {
        vec3 _461;
        if (sharpening > 0.0)
        {
            vec2 _412 = vec2(0.0, texel.y);
            vec3 _419 = texture(texture0, clamp(pass_TEXCOORD0 + _412, _135, furthest)).xyz;
            vec3 _426 = texture(texture0, clamp(pass_TEXCOORD0 - _412, _135, furthest)).xyz;
            vec2 _429 = vec2(texel.x, 0.0);
            vec3 _436 = texture(texture0, clamp(pass_TEXCOORD0 - _429, _135, furthest)).xyz;
            vec3 _443 = texture(texture0, clamp(pass_TEXCOORD0 + _429, _135, furthest)).xyz;
            _461 = clamp(_141 + (((((((_141 * 4.0) - _419) - _426) - _436) - _443) * 0.25) * sharpening), min(_141, min(min(_419, _426), min(_436, _443))), max(_141, max(max(_419, _426), max(_436, _443))));
        }
        else
        {
            _461 = _141;
        }
        _462 = _461;
    }
    vec3 _469 = mix(_462 * vec3(0.077399380505084991455078125), pow(max((_462 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _462));
    vec2 _472 = pass_TEXCOORD0 / whole;
    vec3 _485;
    if (bloom > 0.0)
    {
        _485 = _469 + (texture(bloomMap, _472).xyz * bloom);
    }
    else
    {
        _485 = _469;
    }
    vec2 _487 = (_472 * 2.0) - vec2(1.0);
    vec3 _500 = _485 * ((tint * exposure) * (1.0 - (vignette * smoothstep(0.20000000298023223876953125, 2.0, dot(_487, _487)))));
    float _501 = dot(_500, vec3(0.2125999927520751953125, 0.715200006961822509765625, 0.072200000286102294921875));
    vec3 _507 = max(mix(vec3(_501), _500, vec3(saturation)), vec3(0.0));
    vec3 _517;
    if (contrast != 1.0)
    {
        _517 = pow(_507 * vec3(5.5555553436279296875), vec3(contrast)) * 0.180000007152557373046875;
    }
    else
    {
        _517 = _507;
    }
    vec3 _556;
    if (isExact != 0)
    {
        _556 = min(_517, vec3(1.0));
    }
    else
    {
        vec3 _555;
        do
        {
            float _531 = max(_517.x, max(_517.y, _517.z));
            if (_531 < 0.7599999904632568359375)
            {
                _555 = _517;
                break;
            }
            float _537 = 1.0 - (0.0576000027358531951904296875 / (_531 + (-0.519999980926513671875)));
            _555 = mix(mix(vec3(_537), (_517 * _537) / vec3(_531), vec3(1.0 / ((0.1500000059604644775390625 * (_531 - _537)) + 1.0))), mix(_517, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_517, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _517)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _556 = _555;
    }
    finalColor = vec4(max((pow(max(_556, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy + vec2(seed * 5.588237762451171875), vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * (0.0039215688593685626983642578125 + ((grain * 0.119999997317790985107421875) * (1.0 - ((0.60000002384185791015625 * _501) / (_501 + 0.300000011920928955078125)))))), 1.0);
}
