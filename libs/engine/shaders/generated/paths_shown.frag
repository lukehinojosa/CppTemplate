// Made from paths_shown.frag.hlsl by tools/build_shaders.py; edit that file instead. 19c531edcd4a0713
uniform float exposure;
uniform int isUnbounded;
uniform float frames;

uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _56 = textureLod(texture0, pass_TEXCOORD0, 0.0);
    float _58 = _56.w;
    vec3 _64 = (_56.xyz / vec3(max(_58, 9.9999997473787516355514526367188e-05))) * exposure;
    vec3 _102;
    if (isUnbounded != 0)
    {
        _102 = _64;
    }
    else
    {
        vec3 _101;
        do
        {
            float _77 = max(_64.x, max(_64.y, _64.z));
            if (_77 < 0.7599999904632568359375)
            {
                _101 = _64;
                break;
            }
            float _83 = 1.0 - (0.0576000027358531951904296875 / (_77 + (-0.519999980926513671875)));
            _101 = mix(mix(vec3(_83), (_64 * _83) / vec3(_77), vec3(1.0 / ((0.1500000059604644775390625 * (_77 - _83)) + 1.0))), mix(_64, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_64, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _64)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _102 = _101;
    }
    finalColor = vec4(max((pow(max(_102, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), clamp(_58 / frames, 0.0, 1.0));
}
