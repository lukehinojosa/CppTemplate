// Made from water_deep.frag.hlsl by tools/build_shaders.py; edit that file instead. e42d14a97992df0c
uniform vec3 deepColor;
uniform int isUnbounded;

layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _81;
    if (isUnbounded != 0)
    {
        _81 = deepColor;
    }
    else
    {
        vec3 _80;
        do
        {
            float _56 = max(deepColor.x, max(deepColor.y, deepColor.z));
            if (_56 < 0.7599999904632568359375)
            {
                _80 = deepColor;
                break;
            }
            float _62 = 1.0 - (0.0576000027358531951904296875 / (_56 + (-0.519999980926513671875)));
            _80 = mix(mix(vec3(_62), (deepColor * _62) / vec3(_56), vec3(1.0 / ((0.1500000059604644775390625 * (_56 - _62)) + 1.0))), mix(deepColor, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(deepColor, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), deepColor)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _81 = _80;
    }
    finalColor = vec4(max((pow(max(_81, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
