// Made from screen.frag.hlsl by tools/build_shaders.py; edit that file instead. 481ec9597f86c260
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
uniform float blurPad;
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
    vec2 _134 = texel * 0.5;
    vec4 _139 = texture(texture0, clamp(pass_TEXCOORD0, _134, furthest));
    vec3 _140 = _139.xyz;
    vec3 _461;
    if (blur > 0.0)
    {
        vec3 _403;
        do
        {
            vec2 _152 = pass_TEXCOORD0 / whole;
            vec3 _164 = (rayCorner + (rayAcross * _152.x)) + (rayAlong * _152.y);
            bool _167 = hasSolids != 0;
            float _176;
            if (_167)
            {
                _176 = textureLod(solidMap, _152, 0.0).x;
            }
            else
            {
                _176 = 1.0;
            }
            float _194;
            if (_176 < 1.0)
            {
                _194 = (depthScale / max(depthEnd - _176, 9.999999717180685365747194737196e-10)) / max(dot(normalize(_164), solidForward), 0.001000000047497451305389404296875);
            }
            else
            {
                _194 = 1000000.0;
            }
            if (_194 < blurNearest)
            {
                _403 = _140;
                break;
            }
            float _278;
            if (_194 < 1000000.0)
            {
                _278 = _194;
            }
            else
            {
                vec2 _206 = _152 * cloudSize;
                vec2 _208 = floor(_206) + vec2(0.5);
                vec2 _209 = _206 - _208;
                float _211;
                _211 = 0.0;
                float _212;
                int _214 = 0;
                for (;;)
                {
                    bool _224;
                    if (_214 < 9)
                    {
                        _224 = hasClouds != 0;
                    }
                    else
                    {
                        _224 = false;
                    }
                    if (_224)
                    {
                        float _228 = float((_214 - 3 * (_214 / 3)) - 1);
                        float _231 = float((_214 / 3) - 1);
                        vec2 _232 = vec2(_228, _231);
                        vec2 _234 = abs(_209 - _232);
                        float _246;
                        if (_228 == 0.0)
                        {
                            float _239 = _234.x;
                            _246 = 0.75 - (_239 * _239);
                        }
                        else
                        {
                            float _243 = 1.5 - _234.x;
                            _246 = (0.5 * _243) * _243;
                        }
                        float _258;
                        if (_231 == 0.0)
                        {
                            float _251 = _234.y;
                            _258 = 0.75 - (_251 * _251);
                        }
                        else
                        {
                            float _255 = 1.5 - _234.y;
                            _258 = (0.5 * _255) * _255;
                        }
                        float _266 = textureLod(cloudFarMap, (_208 + _232) / cloudSize, 0.0).x * 1000.0;
                        float _273;
                        if (_266 > 0.0)
                        {
                            _273 = (_246 * _258) / _266;
                        }
                        else
                        {
                            _273 = 0.0;
                        }
                        _212 = _211 + _273;
                        _211 = _212;
                        _214++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                _278 = max(min(1.0 / max(_211, 9.999999717180685365747194737196e-10), 1000000.0), blurNearest);
            }
            vec4 _290 = toBefore * vec4((normalize(_164) * _278) + moved, 0.0);
            float _292 = _290.w;
            vec2 _299 = (_152 - (((_290.xy / vec2(max(_292, 9.9999997473787516355514526367188e-06))) * 0.5) + vec2(0.5))) * blur;
            bool _307;
            if (_292 > 0.0)
            {
                _307 = length((_299 / texel) * whole) < 1.0;
            }
            else
            {
                _307 = true;
            }
            if (_307)
            {
                _403 = _140;
                break;
            }
            vec2 _313 = _299 * min(0.119999997317790985107421875 / length(_299), 1.0);
            float _322 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy + vec2(seed * 5.588237762451171875), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
            vec4 _328;
            _328 = vec4(_139.xyz, 1.0);
            vec4 _329;
            for (int _331 = 0; _331 < 20; _328 = _329, _331++)
            {
                vec2 _341 = _152 + (_313 * (((float(_331) + _322) * 0.0500000007450580596923828125) - 0.5));
                bool _354;
                if (all(greaterThan(_341, vec2(0.0))))
                {
                    _354 = all(lessThan(_341, vec2(1.0)));
                }
                else
                {
                    _354 = false;
                }
                bool _385;
                if (_354)
                {
                    float _365;
                    if (_167)
                    {
                        _365 = textureLod(solidMap, _341, 0.0).x;
                    }
                    else
                    {
                        _365 = 1.0;
                    }
                    float _383;
                    if (_365 < 1.0)
                    {
                        _383 = (depthScale / max(depthEnd - _365, 9.999999717180685365747194737196e-10)) / max(dot(normalize((rayCorner + (rayAcross * _341.x)) + (rayAlong * _341.y)), solidForward), 0.001000000047497451305389404296875);
                    }
                    else
                    {
                        _383 = 1000000.0;
                    }
                    _385 = _383 >= blurNearest;
                }
                else
                {
                    _385 = false;
                }
                if (_385)
                {
                    _329 = _328 + vec4(textureLod(texture0, clamp(_341 * whole, _134, furthest), 0.0).xyz, 1.0);
                }
                else
                {
                    _329 = _328;
                }
            }
            _403 = _328.xyz / vec3(_328.w);
            break;
        } while(false);
        _461 = _403;
    }
    else
    {
        vec3 _460;
        if (sharpening > 0.0)
        {
            vec2 _411 = vec2(0.0, texel.y);
            vec3 _418 = texture(texture0, clamp(pass_TEXCOORD0 + _411, _134, furthest)).xyz;
            vec3 _425 = texture(texture0, clamp(pass_TEXCOORD0 - _411, _134, furthest)).xyz;
            vec2 _428 = vec2(texel.x, 0.0);
            vec3 _435 = texture(texture0, clamp(pass_TEXCOORD0 - _428, _134, furthest)).xyz;
            vec3 _442 = texture(texture0, clamp(pass_TEXCOORD0 + _428, _134, furthest)).xyz;
            _460 = clamp(_140 + (((((((_140 * 4.0) - _418) - _425) - _435) - _442) * 0.25) * sharpening), min(_140, min(min(_418, _425), min(_435, _442))), max(_140, max(max(_418, _425), max(_435, _442))));
        }
        else
        {
            _460 = _140;
        }
        _461 = _460;
    }
    vec3 _468 = mix(_461 * vec3(0.077399380505084991455078125), pow(max((_461 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _461));
    vec2 _471 = pass_TEXCOORD0 / whole;
    vec3 _484;
    if (bloom > 0.0)
    {
        _484 = _468 + (texture(bloomMap, _471).xyz * bloom);
    }
    else
    {
        _484 = _468;
    }
    vec2 _486 = (_471 * 2.0) - vec2(1.0);
    vec3 _499 = _484 * ((tint * exposure) * (1.0 - (vignette * smoothstep(0.20000000298023223876953125, 2.0, dot(_486, _486)))));
    float _500 = dot(_499, vec3(0.2125999927520751953125, 0.715200006961822509765625, 0.072200000286102294921875));
    vec3 _506 = max(mix(vec3(_500), _499, vec3(saturation)), vec3(0.0));
    vec3 _516;
    if (contrast != 1.0)
    {
        _516 = pow(_506 * vec3(5.5555553436279296875), vec3(contrast)) * 0.180000007152557373046875;
    }
    else
    {
        _516 = _506;
    }
    vec3 _547;
    do
    {
        float _523 = max(_516.x, max(_516.y, _516.z));
        if (_523 < 0.7599999904632568359375)
        {
            _547 = _516;
            break;
        }
        float _529 = 1.0 - (0.0576000027358531951904296875 / (_523 + (-0.519999980926513671875)));
        _547 = mix(mix(vec3(_529), (_516 * _529) / vec3(_523), vec3(1.0 / ((0.1500000059604644775390625 * (_523 - _529)) + 1.0))), mix(_516, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_516, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _516)), vec3(0.699999988079071044921875));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_547, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy + vec2(seed * 5.588237762451171875), vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * (0.0039215688593685626983642578125 + ((grain * 0.119999997317790985107421875) * (1.0 - ((0.60000002384185791015625 * _500) / (_500 + 0.300000011920928955078125)))))), 1.0);
}
