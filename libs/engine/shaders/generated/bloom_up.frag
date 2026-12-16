// Made from bloom_up.frag.hlsl by tools/build_shaders.py; edit that file instead. bf60346f1dfb83b9
uniform vec2 texel;
uniform float strength;

uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _38;
    int _41;
    _38 = vec3(0.0);
    _41 = -1;
    vec3 _39;
    for (; _41 <= 1; _38 = _39, _41++)
    {
        _39 = _38;
        for (int _49 = -1; _49 <= 1; )
        {
            _39 += (texture(texture0, pass_TEXCOORD0 + (texel * vec2(float(_49), float(_41)))).xyz * (((_49 == 0) ? 2.0 : 1.0) * ((_41 == 0) ? 2.0 : 1.0)));
            _49++;
            continue;
        }
    }
    finalColor = vec4(_38 * vec3(0.0625), strength);
}
