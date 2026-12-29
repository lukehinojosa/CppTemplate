// Made from water_specks.frag.hlsl by tools/build_shaders.py; edit that file instead. d68206997665076f
uniform vec3 speckColor;
uniform int isUnbounded;

in vec2 pass_TEXCOORD0;
in vec4 pass_TEXCOORD1;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _55 = speckColor * pass_TEXCOORD1.xyz;
    vec3 _93;
    if (isUnbounded != 0)
    {
        _93 = _55;
    }
    else
    {
        vec3 _92;
        do
        {
            float _68 = max(_55.x, max(_55.y, _55.z));
            if (_68 < 0.7599999904632568359375)
            {
                _92 = _55;
                break;
            }
            float _74 = 1.0 - (0.0576000027358531951904296875 / (_68 + (-0.519999980926513671875)));
            _92 = mix(mix(vec3(_74), (_55 * _74) / vec3(_68), vec3(1.0 / ((0.1500000059604644775390625 * (_68 - _74)) + 1.0))), mix(_55, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_55, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _55)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _93 = _92;
    }
    finalColor = vec4(max((pow(max(_93, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), clamp((1.0 - dot(pass_TEXCOORD0, pass_TEXCOORD0)) * 1.5, 0.0, 1.0) * pass_TEXCOORD1.w);
}
