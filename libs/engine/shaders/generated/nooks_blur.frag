// Made from nooks_blur.frag.hlsl by tools/build_shaders.py; edit that file instead. 59d0e8da434f399c
uniform vec2 texel;

uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _42 = textureLod(texture0, pass_TEXCOORD0, 0.0);
    float _59 = _42.y;
    float _62 = clamp((textureLod(texture0, pass_TEXCOORD0 + texel, 0.0).y - textureLod(texture0, pass_TEXCOORD0 - texel, 0.0).y) * 0.5, (-0.100000001490116119384765625) * _59, 0.100000001490116119384765625 * _59);
    float _65;
    float _68;
    _65 = 1.0;
    _68 = _42.x;
    float _66;
    float _69;
    for (int _70 = -3; _70 <= 3; _65 = _66, _68 = _69, _70++)
    {
        float _77 = float(_70);
        vec4 _81 = textureLod(texture0, pass_TEXCOORD0 + (texel * _77), 0.0);
        float _102;
        if (_70 == 0)
        {
            _102 = 0.0;
        }
        else
        {
            _102 = exp(float((-_70) * _70) * 0.119999997317790985107421875) * clamp(1.0 - (abs((_81.y - _59) - (_62 * _77)) / ((0.0199999995529651641845703125 * _59) + 0.00999999977648258209228515625)), 0.0, 1.0);
        }
        _69 = _68 + (_81.x * _102);
        _66 = _65 + _102;
    }
    finalColor = vec4(_68 / _65, _59, 0.0, 1.0);
}
