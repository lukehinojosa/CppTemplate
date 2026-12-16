// Made from ui.frag.hlsl by tools/build_shaders.py; edit that file instead. 8368190c521aa8ba
uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
in vec3 pass_TEXCOORD1;
in float pass_TEXCOORD2;
in vec4 pass_TEXCOORD3;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _121;
    do
    {
        vec4 _47 = texture(texture0, pass_TEXCOORD0);
        if (pass_TEXCOORD1.z < 0.0)
        {
            _121 = vec4(pass_TEXCOORD3.xyz, pass_TEXCOORD3.w * clamp((((_47.w - 0.5) * pass_TEXCOORD1.x) + 0.5) + pass_TEXCOORD1.y, 0.0, 1.0));
            break;
        }
        float _95;
        do
        {
            float _76 = (length(max(pass_TEXCOORD1.xy, vec2(0.0))) + min(max(pass_TEXCOORD1.x, pass_TEXCOORD1.y), 0.0)) - pass_TEXCOORD1.z;
            float _77 = 0.5 - _76;
            float _78 = clamp(_77, 0.0, 1.0);
            if (pass_TEXCOORD2 < 0.0)
            {
                _95 = 1.0 - smoothstep(pass_TEXCOORD2, -pass_TEXCOORD2, _76);
                break;
            }
            bool _89;
            if (pass_TEXCOORD2 > 0.0)
            {
                _89 = pass_TEXCOORD2 < 1000.0;
            }
            else
            {
                _89 = false;
            }
            if (_89)
            {
                _95 = _78 - clamp(_77 - pass_TEXCOORD2, 0.0, 1.0);
                break;
            }
            _95 = _78;
            break;
        } while(false);
        if (pass_TEXCOORD2 >= 1000.0)
        {
            float _102 = clamp(1.0 - abs(pass_TEXCOORD0.x), 0.0, 1.0);
            _121 = vec4(pass_TEXCOORD3.xyz, (((pass_TEXCOORD3.w * _95) * _102) * _102) * (3.0 - (2.0 * _102)));
            break;
        }
        _121 = vec4(_47.xyz, _47.w * _95) * pass_TEXCOORD3;
        break;
    } while(false);
    finalColor = _121;
}
