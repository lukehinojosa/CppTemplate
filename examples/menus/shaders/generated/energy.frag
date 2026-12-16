// Made from energy.frag.hlsl by tools/build_shaders.py; edit that file instead. 4738c17687dae882
uniform vec2 size;
uniform float time;
uniform float scale;

in vec2 pass_TEXCOORD0;
in vec3 pass_TEXCOORD1;
in float pass_TEXCOORD2;
in vec4 pass_TEXCOORD3;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _62 = ((pass_TEXCOORD0 * size) / vec2(scale)) * vec2(0.01666666753590106964111328125);
    float _63 = _62.x;
    float _69 = _62.y;
    float _95 = (length(max(pass_TEXCOORD1.xy, vec2(0.0))) + min(max(pass_TEXCOORD1.x, pass_TEXCOORD1.y), 0.0)) - pass_TEXCOORD1.z;
    float _99 = clamp(1.0 + (_95 / (14.0 * scale)), 0.0, 1.0);
    float _129;
    do
    {
        float _111 = 0.5 - _95;
        float _112 = clamp(_111, 0.0, 1.0);
        if (pass_TEXCOORD2 < 0.0)
        {
            _129 = 1.0 - smoothstep(pass_TEXCOORD2, -pass_TEXCOORD2, _95);
            break;
        }
        bool _123;
        if (pass_TEXCOORD2 > 0.0)
        {
            _123 = pass_TEXCOORD2 < 1000.0;
        }
        else
        {
            _123 = false;
        }
        if (_123)
        {
            _129 = _112 - clamp(_111 - pass_TEXCOORD2, 0.0, 1.0);
            break;
        }
        _129 = _112;
        break;
    } while(false);
    finalColor = vec4((pass_TEXCOORD3.xyz * (0.25 + ((0.75 * _99) * _99))) + vec3(pow(clamp(1.0 - (abs((sin((_63 * 3.0) + time) + sin((_69 * 4.0) - (time * 1.2999999523162841796875))) + sin(((_63 + _69) * 2.5) + (time * 0.699999988079071044921875))) * 0.800000011920928955078125), 0.0, 1.0), 6.0) * 0.449999988079071044921875), pass_TEXCOORD3.w * _129);
}
