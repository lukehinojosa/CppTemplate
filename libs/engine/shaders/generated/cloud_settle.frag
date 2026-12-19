// Made from cloud_settle.frag.hlsl by tools/build_shaders.py; edit that file instead. 830430f18dc16c43
uniform vec3 rayCorner;
uniform float depthScale;
uniform vec3 rayAcross;
uniform float depthEnd;
uniform vec3 rayAlong;
uniform float eyePad;
uniform vec3 eye;
uniform float eyePad2;
uniform mat4 toBefore;
uniform vec3 moved;
uniform float kept;
uniform vec2 texel;
uniform vec2 settlePad;

uniform sampler2D nowMap;
uniform sampler2D farMap;
uniform sampler2D beforeMap;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _209;
    do
    {
        vec4 _69 = textureLod(nowMap, pass_TEXCOORD0, 0.0);
        if (kept <= 0.0)
        {
            _209 = _69;
            break;
        }
        vec4 _76;
        vec4 _79;
        vec4 _81;
        vec2 _83;
        _76 = vec4(0.0);
        _79 = _69;
        _81 = _69;
        _83 = vec2(0.0);
        vec4 _77;
        vec4 _80;
        vec4 _82;
        vec2 _84;
        for (int _85 = 0; _85 < 9; _76 = _77, _79 = _80, _81 = _82, _83 = _84, _85++)
        {
            vec2 _99 = vec2(float((_85 - 3 * (_85 / 3)) - 1), float((_85 / 3) - 1)) * texel;
            vec4 _104 = textureLod(nowMap, pass_TEXCOORD0 + _99, 0.0);
            vec4 _110 = textureLod(farMap, pass_TEXCOORD0 + (_99 * 4.0), 0.0);
            float _111 = _110.x;
            vec2 _117;
            if (_111 > 0.0)
            {
                _117 = vec2(_111, 1.0);
            }
            else
            {
                _117 = vec2(0.0);
            }
            _84 = _83 + _117;
            _77 = _76 + (_104 * vec4(0.111111111938953399658203125));
            _80 = min(_79, _104);
            _82 = max(_81, _104);
        }
        float _139;
        if (_83.y > 0.0)
        {
            _139 = _83.x / _83.y;
        }
        else
        {
            _139 = 20.0;
        }
        vec3 _140 = normalize((rayCorner + (rayAcross * pass_TEXCOORD0.x)) + (rayAlong * pass_TEXCOORD0.y)) * _139;
        vec4 _150 = toBefore * vec4(_140 + moved, 0.0);
        float _152 = _150.w;
        vec2 _156 = (_150.xy / vec2(max(_152, 9.9999997473787516355514526367188e-06))) * 0.5;
        vec2 _157 = _156 + vec2(0.5);
        vec4 _162 = toBefore * vec4(_140, 0.0);
        bool _168;
        if (_152 > 0.0)
        {
            _168 = any(lessThan(_157, vec2(0.0)));
        }
        else
        {
            _168 = true;
        }
        bool _174;
        if (!_168)
        {
            _174 = any(greaterThan(_157, vec2(1.0)));
        }
        else
        {
            _174 = true;
        }
        if (_174)
        {
            _209 = _69;
            break;
        }
        float _189 = clamp(length((((_162.xy / vec2(max(_162.w, 9.9999997473787516355514526367188e-06))) * 0.5) - _156) / texel) * 0.5, 0.0, 1.0);
        vec4 _194 = (((_81 - _79) * 0.25) * (1.0 - _189)) + vec4(0.00200000009499490261077880859375);
        _209 = mix(mix(_69, _76, vec4(_189)), clamp(textureLod(beforeMap, _157, 0.0), _79 - _194, _81 + _194), vec4(kept * (1.0 - (0.5 * _189))));
        break;
    } while(false);
    finalColor = _209;
}
