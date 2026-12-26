// Made from sprite.frag.hlsl by tools/build_shaders.py; edit that file instead. c09b242a1f76454d
uniform vec4 tint;
uniform vec4 part;
uniform vec2 size;
uniform int isCrisp;
uniform int spritePad;

uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _51 = pass_TEXCOORD0 * size;
    vec4 _63 = texture(texture0, clamp(_51, part.xy + vec2(0.5), part.zw - vec2(0.5)) / size);
    vec4 _129;
    if (isCrisp != 0)
    {
        vec2 _70 = fwidth(_51);
        vec2 _71 = clamp(_70, vec2(0.001000000047497451305389404296875), vec2(3.0));
        vec2 _72 = _71 * 0.5;
        vec2 _73 = _51 - _72;
        vec2 _74 = _51 + _72;
        vec2 _75 = floor(_73);
        vec4 _77;
        _77 = vec4(0.0);
        vec4 _78;
        for (int _80 = 0; _80 < 16; _77 = _78, _80++)
        {
            vec2 _90 = _75 + vec2(float(_80 - 4 * (_80 / 4)), float(_80 / 4));
            vec2 _96 = clamp((min(_74, _90 + vec2(1.0)) - max(_73, _90)) / _71, vec2(0.0), vec2(1.0));
            float _99 = _96.x * _96.y;
            if (_99 > 0.0)
            {
                vec4 _110 = textureLod(texture0, (clamp(_90, part.xy, part.zw - vec2(1.0)) + vec2(0.5)) / size, 0.0);
                float _112 = _110.w;
                _78 = _77 + (vec4(_110.xyz * _112, _112) * _99);
            }
            else
            {
                _78 = _77;
            }
        }
        _129 = vec4(_77.xyz / vec3(max(_77.w, 9.9999997473787516355514526367188e-05)), _77.w);
    }
    else
    {
        _129 = _63;
    }
    vec4 _132 = _129 * tint;
    if (_132.w <= 0.00200000009499490261077880859375)
    {
        discard;
    }
    finalColor = _132;
}
