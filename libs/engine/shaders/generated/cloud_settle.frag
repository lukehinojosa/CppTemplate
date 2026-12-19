// Made from cloud_settle.frag.hlsl by tools/build_shaders.py; edit that file instead. 36a165c0034eb7c2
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
    vec4 _310;
    do
    {
        vec4 _80 = textureLod(nowMap, pass_TEXCOORD0, 0.0);
        if (kept <= 0.0)
        {
            _310 = _80;
            break;
        }
        vec4 _87;
        vec4 _90;
        vec4 _92;
        vec2 _94;
        _87 = vec4(0.0);
        _90 = _80;
        _92 = _80;
        _94 = vec2(0.0);
        vec4 _88;
        vec4 _91;
        vec4 _93;
        vec2 _95;
        for (int _96 = 0; _96 < 9; _87 = _88, _90 = _91, _92 = _93, _94 = _95, _96++)
        {
            vec2 _110 = vec2(float((_96 - 3 * (_96 / 3)) - 1), float((_96 / 3) - 1)) * texel;
            vec4 _115 = textureLod(nowMap, pass_TEXCOORD0 + _110, 0.0);
            vec4 _121 = textureLod(farMap, pass_TEXCOORD0 + (_110 * 4.0), 0.0);
            float _122 = _121.x;
            vec2 _128;
            if (_122 > 0.0)
            {
                _128 = vec2(_122, 1.0);
            }
            else
            {
                _128 = vec2(0.0);
            }
            _95 = _94 + _128;
            _88 = _87 + (_115 * vec4(0.111111111938953399658203125));
            _91 = min(_90, _115);
            _93 = max(_92, _115);
        }
        float _150;
        if (_94.y > 0.0)
        {
            _150 = _94.x / _94.y;
        }
        else
        {
            _150 = 20.0;
        }
        vec3 _151 = normalize((rayCorner + (rayAcross * pass_TEXCOORD0.x)) + (rayAlong * pass_TEXCOORD0.y)) * _150;
        vec4 _161 = toBefore * vec4(_151 + moved, 0.0);
        float _163 = _161.w;
        vec2 _167 = (_161.xy / vec2(max(_163, 9.9999997473787516355514526367188e-06))) * 0.5;
        vec2 _168 = _167 + vec2(0.5);
        vec4 _173 = toBefore * vec4(_151, 0.0);
        bool _179;
        if (_163 > 0.0)
        {
            _179 = any(lessThan(_168, vec2(0.0)));
        }
        else
        {
            _179 = true;
        }
        bool _185;
        if (!_179)
        {
            _185 = any(greaterThan(_168, vec2(1.0)));
        }
        else
        {
            _185 = true;
        }
        if (_185)
        {
            _310 = _80;
            break;
        }
        float _209 = max(clamp(length((((_173.xy / vec2(max(_173.w, 9.9999997473787516355514526367188e-06))) * 0.5) - _167) / texel) * 0.5, 0.0, 1.0), clamp((length(moved) * 8.0) / max(length(_151), 9.9999997473787516355514526367188e-05), 0.0, 1.0));
        vec4 _212 = (((_92 - _90) * 0.25) * (1.0 - _209)) + vec4(0.00200000009499490261077880859375);
        vec2 _213 = _168 / texel;
        vec2 _215 = floor(_213 - vec2(0.5));
        vec2 _216 = _215 + vec2(0.5);
        vec2 _217 = _213 - _216;
        vec2 _218 = _217 * 0.5;
        vec2 _222 = _217 * (vec2(-0.5) + (_217 * (vec2(1.0) - _218)));
        vec2 _223 = _217 * _217;
        vec2 _224 = _217 * 1.5;
        vec2 _231 = _217 * (vec2(0.5) + (_217 * (vec2(2.0) - _224)));
        vec2 _233 = _223 * (vec2(-0.5) + _218);
        vec2 _234 = (vec2(1.0) + (_223 * (vec2(-2.5) + _224))) + _231;
        vec2 _236 = (_215 + vec2(-0.5)) * texel;
        vec2 _239 = (_216 + (_231 / _234)) * texel;
        vec2 _241 = (_215 + vec2(2.5)) * texel;
        float _246 = _234.x;
        float _248 = _234.y;
        float _253 = _239.y;
        float _257 = _222.x;
        float _267 = _233.x;
        float _273 = _239.x;
        float _279 = _222.y;
        float _289 = _233.y;
        _310 = mix(mix(_80, _87, vec4(_209)), clamp(((((((textureLod(beforeMap, _239, 0.0) * _246) * _248) + ((textureLod(beforeMap, vec2(_236.x, _253), 0.0) * _257) * _248)) + ((textureLod(beforeMap, vec2(_241.x, _253), 0.0) * _267) * _248)) + ((textureLod(beforeMap, vec2(_273, _236.y), 0.0) * _246) * _279)) + ((textureLod(beforeMap, vec2(_273, _241.y), 0.0) * _246) * _289)) / vec4((_248 * (_246 + (_257 + _267))) + (_246 * (_279 + _289))), _90 - _212, _92 + _212), vec4(kept * (1.0 - (0.5 * _209))));
        break;
    } while(false);
    finalColor = _310;
}
