// Made from screen_lens.frag.hlsl by tools/build_shaders.py; edit that file instead. 53af710d6278e298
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
uniform vec2 screenSize;
uniform float fringes;
uniform float bend;
uniform vec3 lineColor;
uniform float lineWidth;
uniform float pixelSize;
uniform float colorSteps;
uniform float tableSize;
uniform float tableAmount;

uniform sampler2D texture0;
uniform sampler2D solidMap;
uniform sampler2D cloudFarMap;
uniform sampler2D bloomMap;
uniform sampler2D exposureMap;
uniform sampler2D tableMap;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _205 = pass_TEXCOORD0 / whole;
    vec2 _211 = vec2(max(pixelSize, 1.0));
    vec2 _212 = screenSize / _211;
    bool _213 = pixelSize > 1.0;
    vec2 _221;
    if (_213)
    {
        _221 = (floor(_205 * _212) + vec2(0.5)) / _212;
    }
    else
    {
        _221 = _205;
    }
    vec2 _251;
    if (bend != 0.0)
    {
        vec2 _233 = vec2(screenSize.x / screenSize.y, 1.0);
        vec2 _235 = (_221 * 2.0) - vec2(1.0);
        vec2 _236 = _235 * _233;
        _251 = ((_235 * ((1.0 + ((bend * ((bend > 0.0) ? 1.0 : 0.3499999940395355224609375)) * (dot(_236, _236) / dot(_233, _233)))) / (1.0 + max(bend, 0.0)))) * 0.5) + vec2(0.5);
    }
    else
    {
        _251 = _221;
    }
    vec2 _252 = _251 * whole;
    vec3 _317;
    if (_213)
    {
        vec2 _258 = vec2(pixelSize * 0.25) / screenSize;
        vec2 _265 = texel * 0.5;
        float _281 = _258.x;
        float _282 = _258.y;
        _317 = (((texture(texture0, clamp((_251 + _258) * whole, _265, furthest)).xyz + texture(texture0, clamp((_251 - _258) * whole, _265, furthest)).xyz) + texture(texture0, clamp((_251 + vec2(_281, -_282)) * whole, _265, furthest)).xyz) + texture(texture0, clamp((_251 + vec2(-_281, _282)) * whole, _265, furthest)).xyz) * 0.25;
    }
    else
    {
        _317 = texture(texture0, clamp(_252, texel * 0.5, furthest)).xyz;
    }
    vec3 _647;
    if (blur > 0.0)
    {
        vec3 _584;
        do
        {
            vec3 _338 = (rayCorner + (rayAcross * _251.x)) + (rayAlong * _251.y);
            bool _341 = hasSolids != 0;
            float _350;
            if (_341)
            {
                _350 = textureLod(solidMap, _251, 0.0).x;
            }
            else
            {
                _350 = 1.0;
            }
            float _368;
            if (_350 < 1.0)
            {
                _368 = (depthScale / max(depthEnd - _350, 9.999999717180685365747194737196e-10)) / max(dot(normalize(_338), solidForward), 0.001000000047497451305389404296875);
            }
            else
            {
                _368 = 1000000.0;
            }
            if (_368 < blurNearest)
            {
                _584 = _317;
                break;
            }
            float _452;
            if (_368 < 1000000.0)
            {
                _452 = _368;
            }
            else
            {
                vec2 _380 = _251 * cloudSize;
                vec2 _382 = floor(_380) + vec2(0.5);
                vec2 _383 = _380 - _382;
                float _385;
                _385 = 0.0;
                float _386;
                int _388 = 0;
                for (;;)
                {
                    bool _398;
                    if (_388 < 9)
                    {
                        _398 = hasClouds != 0;
                    }
                    else
                    {
                        _398 = false;
                    }
                    if (_398)
                    {
                        float _402 = float((_388 - 3 * (_388 / 3)) - 1);
                        float _405 = float((_388 / 3) - 1);
                        vec2 _406 = vec2(_402, _405);
                        vec2 _408 = abs(_383 - _406);
                        float _420;
                        if (_402 == 0.0)
                        {
                            float _413 = _408.x;
                            _420 = 0.75 - (_413 * _413);
                        }
                        else
                        {
                            float _417 = 1.5 - _408.x;
                            _420 = (0.5 * _417) * _417;
                        }
                        float _432;
                        if (_405 == 0.0)
                        {
                            float _425 = _408.y;
                            _432 = 0.75 - (_425 * _425);
                        }
                        else
                        {
                            float _429 = 1.5 - _408.y;
                            _432 = (0.5 * _429) * _429;
                        }
                        float _440 = textureLod(cloudFarMap, (_382 + _406) / cloudSize, 0.0).x * 1000.0;
                        float _447;
                        if (_440 > 0.0)
                        {
                            _447 = (_420 * _432) / _440;
                        }
                        else
                        {
                            _447 = 0.0;
                        }
                        _386 = _385 + _447;
                        _385 = _386;
                        _388++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                _452 = max(min(1.0 / max(_385, 9.999999717180685365747194737196e-10), 1000000.0), blurNearest);
            }
            vec4 _464 = toBefore * vec4((normalize(_338) * _452) + moved, 0.0);
            float _466 = _464.w;
            vec2 _473 = (_251 - (((_464.xy / vec2(max(_466, 9.9999997473787516355514526367188e-06))) * 0.5) + vec2(0.5))) * blur;
            bool _483;
            if (_466 > 0.0)
            {
                _483 = length((_473 / texel) * whole) < 1.0;
            }
            else
            {
                _483 = true;
            }
            if (_483)
            {
                _584 = _317;
                break;
            }
            vec2 _489 = _473 * min(0.119999997317790985107421875 / length(_473), 1.0);
            float _498 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy + vec2(seed * 5.588237762451171875), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
            vec4 _504;
            _504 = vec4(_317, 1.0);
            vec4 _505;
            for (int _507 = 0; _507 < 20; _504 = _505, _507++)
            {
                vec2 _517 = _251 + (_489 * (((float(_507) + _498) * 0.0500000007450580596923828125) - 0.5));
                bool _530;
                if (all(greaterThan(_517, vec2(0.0))))
                {
                    _530 = all(lessThan(_517, vec2(1.0)));
                }
                else
                {
                    _530 = false;
                }
                bool _561;
                if (_530)
                {
                    float _541;
                    if (_341)
                    {
                        _541 = textureLod(solidMap, _517, 0.0).x;
                    }
                    else
                    {
                        _541 = 1.0;
                    }
                    float _559;
                    if (_541 < 1.0)
                    {
                        _559 = (depthScale / max(depthEnd - _541, 9.999999717180685365747194737196e-10)) / max(dot(normalize((rayCorner + (rayAcross * _517.x)) + (rayAlong * _517.y)), solidForward), 0.001000000047497451305389404296875);
                    }
                    else
                    {
                        _559 = 1000000.0;
                    }
                    _561 = _559 >= blurNearest;
                }
                else
                {
                    _561 = false;
                }
                if (_561)
                {
                    _505 = _504 + vec4(textureLod(texture0, clamp(_517 * whole, texel * 0.5, furthest), 0.0).xyz, 1.0);
                }
                else
                {
                    _505 = _504;
                }
            }
            _584 = _504.xyz / vec3(_504.w);
            break;
        } while(false);
        _647 = _584;
    }
    else
    {
        vec3 _646;
        if (sharpening > 0.0)
        {
            vec2 _593 = vec2(0.0, texel.y);
            vec2 _598 = texel * 0.5;
            vec3 _604 = texture(texture0, clamp(_252 + _593, _598, furthest)).xyz;
            vec3 _611 = texture(texture0, clamp(_252 - _593, _598, furthest)).xyz;
            vec2 _614 = vec2(texel.x, 0.0);
            vec3 _621 = texture(texture0, clamp(_252 - _614, _598, furthest)).xyz;
            vec3 _628 = texture(texture0, clamp(_252 + _614, _598, furthest)).xyz;
            _646 = clamp(_317 + (((((((_317 * 4.0) - _604) - _611) - _621) - _628) * 0.25) * sharpening), min(_317, min(min(_604, _611), min(_621, _628))), max(_317, max(max(_604, _611), max(_621, _628))));
        }
        else
        {
            _646 = _317;
        }
        _647 = _646;
    }
    vec3 _696;
    if (fringes > 0.0)
    {
        vec2 _653 = _251 - vec2(0.5);
        vec2 _657 = ((_653 * dot(_653, _653)) * fringes) * 0.07999999821186065673828125;
        vec2 _662 = texel * 0.5;
        vec4 _667 = texture(texture0, clamp(_252, _662, furthest));
        vec3 _681 = _647;
        _681.x = max((_647.x + texture(texture0, clamp((_251 + _657) * whole, _662, furthest)).x) - _667.x, 0.0);
        _681.z = max((_647.z + texture(texture0, clamp((_251 - _657) * whole, _662, furthest)).z) - _667.z, 0.0);
        _696 = _681;
    }
    else
    {
        _696 = _647;
    }
    vec3 _703 = mix(_696 * vec3(0.077399380505084991455078125), pow(max((_696 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _696));
    vec3 _964;
    if (lineWidth > 0.0)
    {
        vec2 _713 = ((vec2(1.0) / screenSize) * lineWidth) * 0.5;
        vec2 _715 = _251 + (vec2(0.25) / screenSize);
        float _723 = depthEnd - textureLod(solidMap, _715, 0.0).x;
        vec2 _727 = vec2(_713.x, 0.0);
        float _732 = depthEnd - textureLod(solidMap, _715 + _727, 0.0).x;
        float _739 = depthEnd - textureLod(solidMap, _715 - _727, 0.0).x;
        float _742 = _713.y;
        vec2 _743 = vec2(0.0, _742);
        float _748 = depthEnd - textureLod(solidMap, _715 + _743, 0.0).x;
        float _755 = depthEnd - textureLod(solidMap, _715 - _743, 0.0).x;
        float _760 = max(max(max(_732, _739), max(_748, _755)), max(_723, 9.999999717180685365747194737196e-10));
        float _762 = 2.0 * _723;
        float _769 = (abs((_732 + _739) - _762) + abs((_748 + _755) - _762)) / _760;
        float _776 = _742 * length(rayAlong);
        vec2 _785 = _251 + (vec2(-0.25, 0.25) / screenSize);
        float _791 = depthEnd - textureLod(solidMap, _785, 0.0).x;
        float _798 = depthEnd - textureLod(solidMap, _785 + _727, 0.0).x;
        float _805 = depthEnd - textureLod(solidMap, _785 - _727, 0.0).x;
        float _812 = depthEnd - textureLod(solidMap, _785 + _743, 0.0).x;
        float _819 = depthEnd - textureLod(solidMap, _785 - _743, 0.0).x;
        float _824 = max(max(max(_798, _805), max(_812, _819)), max(_791, 9.999999717180685365747194737196e-10));
        float _826 = 2.0 * _791;
        float _833 = (abs((_798 + _805) - _826) + abs((_812 + _819) - _826)) / _824;
        vec2 _844 = _251 + (vec2(0.25, -0.25) / screenSize);
        float _850 = depthEnd - textureLod(solidMap, _844, 0.0).x;
        float _857 = depthEnd - textureLod(solidMap, _844 + _727, 0.0).x;
        float _864 = depthEnd - textureLod(solidMap, _844 - _727, 0.0).x;
        float _871 = depthEnd - textureLod(solidMap, _844 + _743, 0.0).x;
        float _878 = depthEnd - textureLod(solidMap, _844 - _743, 0.0).x;
        float _883 = max(max(max(_857, _864), max(_871, _878)), max(_850, 9.999999717180685365747194737196e-10));
        float _885 = 2.0 * _850;
        float _892 = (abs((_857 + _864) - _885) + abs((_871 + _878) - _885)) / _883;
        vec2 _903 = _251 + (vec2(-0.25) / screenSize);
        float _909 = depthEnd - textureLod(solidMap, _903, 0.0).x;
        float _916 = depthEnd - textureLod(solidMap, _903 + _727, 0.0).x;
        float _923 = depthEnd - textureLod(solidMap, _903 - _727, 0.0).x;
        float _930 = depthEnd - textureLod(solidMap, _903 + _743, 0.0).x;
        float _937 = depthEnd - textureLod(solidMap, _903 - _743, 0.0).x;
        float _942 = max(max(max(_916, _923), max(_930, _937)), max(_909, 9.999999717180685365747194737196e-10));
        float _944 = 2.0 * _909;
        float _951 = (abs((_916 + _923) - _944) + abs((_930 + _937) - _944)) / _942;
        _964 = mix(_703, lineColor, vec3((((max(smoothstep(0.039999999105930328369140625, 0.119999997317790985107421875, _769), smoothstep(0.5, 1.0, _769 / _776) * (1.0 - smoothstep(15.0, 40.0, depthScale / _760))) + max(smoothstep(0.039999999105930328369140625, 0.119999997317790985107421875, _833), smoothstep(0.5, 1.0, _833 / _776) * (1.0 - smoothstep(15.0, 40.0, depthScale / _824)))) + max(smoothstep(0.039999999105930328369140625, 0.119999997317790985107421875, _892), smoothstep(0.5, 1.0, _892 / _776) * (1.0 - smoothstep(15.0, 40.0, depthScale / _883)))) + max(smoothstep(0.039999999105930328369140625, 0.119999997317790985107421875, _951), smoothstep(0.5, 1.0, _951 / _776) * (1.0 - smoothstep(15.0, 40.0, depthScale / _942)))) * 0.25));
    }
    else
    {
        _964 = _703;
    }
    vec3 _977;
    if (bloom > 0.0)
    {
        _977 = _964 + (texture(bloomMap, _251).xyz * bloom);
    }
    else
    {
        _977 = _964;
    }
    vec2 _979 = (_221 * 2.0) - vec2(1.0);
    float _996;
    if (adapts != 0)
    {
        _996 = exposure * textureLod(exposureMap, vec2(0.5), 0.0).x;
    }
    else
    {
        _996 = exposure;
    }
    vec3 _1007 = _977 * ((tint * _996) * (1.0 - (vignette * smoothstep(0.20000000298023223876953125, 2.0, dot(_979, _979)))));
    float _1008 = dot(_1007, vec3(0.2125999927520751953125, 0.715200006961822509765625, 0.072200000286102294921875));
    vec3 _1017 = max(mix(vec3(_1008), _1007, vec3(saturation)), vec3(0.0)) * wash;
    vec3 _1027;
    if (contrast != 1.0)
    {
        _1027 = pow(_1017 * vec3(5.5555553436279296875), vec3(contrast)) * 0.180000007152557373046875;
    }
    else
    {
        _1027 = _1017;
    }
    vec3 _1110;
    do
    {
        bool _1038;
        if (isExact == 0)
        {
            _1038 = tone == 3;
        }
        else
        {
            _1038 = true;
        }
        if (_1038)
        {
            _1110 = min(_1027, vec3(1.0));
            break;
        }
        if (tone == 1)
        {
            vec3 _1047 = _1027 * mat3(vec3(0.59719002246856689453125, 0.354579985141754150390625, 0.048229999840259552001953125), vec3(0.075999997556209564208984375, 0.908339977264404296875, 0.0156599991023540496826171875), vec3(0.0284000001847743988037109375, 0.13382999598979949951171875, 0.837769985198974609375));
            _1110 = clamp((((_1047 * (_1047 + vec3(0.02457859925925731658935546875))) - vec3(9.0537003416102379560470581054688e-05)) / ((_1047 * ((_1047 * 0.98372900485992431640625) + vec3(0.4329510033130645751953125))) + vec3(0.23808099329471588134765625))) * mat3(vec3(1.60475003719329833984375, -0.5310800075531005859375, -0.0736699998378753662109375), vec3(-0.10208000242710113525390625, 1.108129978179931640625, -0.00604999996721744537353515625), vec3(-0.00326999998651444911956787109375, -0.07276000082492828369140625, 1.0760200023651123046875)), vec3(0.0), vec3(1.0));
            break;
        }
        if (tone == 2)
        {
            float _1061 = dot(_1027, vec3(0.2125999927520751953125, 0.715200006961822509765625, 0.072200000286102294921875));
            vec3 _1071 = (_1027 * (vec3(1.0) + (_1027 * vec3(0.0625)))) / (vec3(1.0) + _1027);
            _1110 = min(mix((_1027 * ((_1061 * (1.0 + (_1061 * 0.0625))) / (1.0 + _1061))) / vec3(max(_1061, 9.9999997473787516355514526367188e-06)), _1071, clamp(_1071, vec3(0.0), vec3(1.0))), vec3(1.0));
            break;
        }
        vec3 _1109;
        do
        {
            float _1085 = max(_1027.x, max(_1027.y, _1027.z));
            if (_1085 < 0.7599999904632568359375)
            {
                _1109 = _1027;
                break;
            }
            float _1091 = 1.0 - (0.0576000027358531951904296875 / (_1085 + (-0.519999980926513671875)));
            _1109 = mix(mix(vec3(_1091), (_1027 * _1091) / vec3(_1085), vec3(1.0 / ((0.1500000059604644775390625 * (_1085 - _1091)) + 1.0))), mix(_1027, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1027, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1027)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1110 = _1109;
        break;
    } while(false);
    vec3 _1115 = max((pow(max(_1110, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0));
    vec3 _1160;
    if (tableSize > 1.0)
    {
        vec3 _1123 = clamp(_1115, vec3(0.0), vec3(1.0)) * (tableSize - 1.0);
        float _1124 = _1123.z;
        float _1127 = min(floor(_1124), tableSize - 2.0);
        vec2 _1135 = vec2((_1123.x + 0.5) / (tableSize * tableSize), (_1123.y + 0.5) / tableSize);
        _1160 = mix(_1115, mix(textureLod(tableMap, _1135 + vec2(_1127 / tableSize, 0.0), 0.0).xyz, textureLod(tableMap, _1135 + vec2((_1127 + 1.0) / tableSize, 0.0), 0.0).xyz, vec3(_1124 - _1127)), vec3(tableAmount));
    }
    else
    {
        _1160 = _1115;
    }
    vec3 _1174 = _1160 + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy + vec2(seed * 5.588237762451171875), vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125);
    vec3 _1227;
    if (grain > 0.0)
    {
        vec2 _1182 = gl_FragCoord.xy + vec2(seed * 13.36999988555908203125);
        vec3 _1187 = fract(vec3(_1182.xyx) * 0.103100001811981201171875);
        vec3 _1192 = _1187 + vec3(dot(_1187, _1187.yzx + vec3(33.3300018310546875)));
        vec3 _1204 = fract(vec3((_1182 + vec2(71.0)).xyx) * 0.103100001811981201171875);
        vec3 _1209 = _1204 + vec3(dot(_1204, _1204.yzx + vec3(33.3300018310546875)));
        _1227 = _1174 + vec3(((((fract((_1192.x + _1192.y) * _1192.z) + fract((_1209.x + _1209.y) * _1209.z)) - 1.0) * grain) * 0.119999997317790985107421875) * (1.0 - ((0.60000002384185791015625 * _1008) / (_1008 + 0.300000011920928955078125))));
    }
    else
    {
        _1227 = _1174;
    }
    vec3 _1263;
    if (colorSteps > 1.0)
    {
        vec2 _1234 = floor(gl_FragCoord.xy / _211);
        vec2 _1235 = _1234 - vec2(2.0) * trunc(_1234 / vec2(2.0));
        vec2 _1237 = floor(_1234 * 0.5);
        vec2 _1238 = _1237 - vec2(2.0) * trunc(_1237 / vec2(2.0));
        float _1240 = _1235.y;
        float _1241 = _1235.x + _1240;
        float _1247 = _1238.y;
        float _1248 = _1238.x + _1247;
        float _1253 = colorSteps - 1.0;
        _1263 = floor((clamp(_1227, vec3(0.0), vec3(1.0)) * _1253) + vec3((((((((_1241 - 2.0 * trunc(_1241 / 2.0)) * 2.0) + _1240) * 4.0) + ((_1248 - 2.0 * trunc(_1248 / 2.0)) * 2.0)) + _1247) + 0.5) * 0.0625)) / vec3(_1253);
    }
    else
    {
        _1263 = _1227;
    }
    finalColor = vec4(_1263, 1.0);
}
