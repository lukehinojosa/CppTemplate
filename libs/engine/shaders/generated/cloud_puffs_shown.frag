// Made from cloud_puffs_shown.frag.hlsl by tools/build_shaders.py; edit that file instead. 8ecf801dd9ab4249
uniform mat4 puffToClip;
uniform float exposure;
uniform int isUnbounded;
uniform float shownShare;
uniform float shownPart;
uniform vec2 shownTexel;
uniform vec2 shownPad;

uniform sampler2D texture0;

in vec3 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _76 = puffToClip * vec4(pass_TEXCOORD0, 0.0);
    float _78 = _76.w;
    vec4 _95 = textureLod(texture0, min((((_76.xy / vec2(max(_78, 9.9999997473787516355514526367188e-05))) * 0.5) + vec2(0.5)) * shownPart, vec2(shownPart) - shownTexel), 0.0);
    float _96 = _95.w;
    bool _101;
    if (_96 >= 0.00200000009499490261077880859375)
    {
        _101 = _78 <= 0.0;
    }
    else
    {
        _101 = true;
    }
    if (_101)
    {
        discard;
    }
    vec3 _106 = _95.xyz / vec3(_96);
    vec3 _150;
    if (isUnbounded != 0)
    {
        _150 = _106;
    }
    else
    {
        vec3 _149;
        do
        {
            float _125 = max(_106.x, max(_106.y, _106.z));
            if (_125 < 0.7599999904632568359375)
            {
                _149 = _106;
                break;
            }
            float _131 = 1.0 - (0.0576000027358531951904296875 / (_125 + (-0.519999980926513671875)));
            _149 = mix(mix(vec3(_131), (_106 * _131) / vec3(_125), vec3(1.0 / ((0.1500000059604644775390625 * (_125 - _131)) + 1.0))), mix(_106, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_106, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _106)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _150 = _149;
    }
    finalColor = vec4((max((pow(max(_150, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125)) * _96, _96) * shownShare;
}
