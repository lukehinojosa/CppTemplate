// Made from light_turned.frag.hlsl by tools/build_shaders.py; edit that file instead. f296c9c4073bc1a0
uniform int isShown;
uniform int isUnbounded;

uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _132;
    do
    {
        vec3 _66 = textureLod(texture0, pass_TEXCOORD0, 0.0).xyz;
        if (isShown == 0)
        {
            _132 = vec4(min(mix(_66 * vec3(0.077399380505084991455078125), pow(max((_66 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _66)), vec3(60000.0)), 1.0);
            break;
        }
        vec3 _84 = max(_66, vec3(0.0));
        vec3 _122;
        if (isUnbounded != 0)
        {
            _122 = _84;
        }
        else
        {
            vec3 _121;
            do
            {
                float _97 = max(_84.x, max(_84.y, _84.z));
                if (_97 < 0.7599999904632568359375)
                {
                    _121 = _84;
                    break;
                }
                float _103 = 1.0 - (0.0576000027358531951904296875 / (_97 + (-0.519999980926513671875)));
                _121 = mix(mix(vec3(_103), (_84 * _103) / vec3(_97), vec3(1.0 / ((0.1500000059604644775390625 * (_97 - _103)) + 1.0))), mix(_84, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_84, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _84)), vec3(0.699999988079071044921875));
                break;
            } while(false);
            _122 = _121;
        }
        _132 = vec4(max((pow(max(_122, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
        break;
    } while(false);
    finalColor = _132;
}
