// Made from cloud_puffs_shown.frag.hlsl by tools/build_shaders.py; edit that file instead. c859685051dcf08e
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
    vec4 _96 = textureLod(texture0, min((((_76.xy / vec2(max(_78, 9.9999997473787516355514526367188e-05))) * 0.5) + vec2(0.5)) * shownPart, vec2(shownPart) - (shownTexel * 0.5)), 0.0);
    float _97 = _96.w;
    bool _102;
    if (_97 >= 0.00200000009499490261077880859375)
    {
        _102 = _78 <= 0.0;
    }
    else
    {
        _102 = true;
    }
    if (_102)
    {
        discard;
    }
    vec3 _107 = _96.xyz / vec3(_97);
    vec3 _151;
    if (isUnbounded != 0)
    {
        _151 = _107;
    }
    else
    {
        vec3 _150;
        do
        {
            float _126 = max(_107.x, max(_107.y, _107.z));
            if (_126 < 0.7599999904632568359375)
            {
                _150 = _107;
                break;
            }
            float _132 = 1.0 - (0.0576000027358531951904296875 / (_126 + (-0.519999980926513671875)));
            _150 = mix(mix(vec3(_132), (_107 * _132) / vec3(_126), vec3(1.0 / ((0.1500000059604644775390625 * (_126 - _132)) + 1.0))), mix(_107, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_107, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _107)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _151 = _150;
    }
    finalColor = vec4((max((pow(max(_151, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125)) * _97, _97) * shownShare;
}
