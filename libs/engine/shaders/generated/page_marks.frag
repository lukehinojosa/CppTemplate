// Made from page_marks.frag.hlsl by tools/build_shaders.py; edit that file instead. 4e1994fb4be56d0d
uniform vec3 rayCorner;
uniform float depthScale;
uniform vec3 rayAcross;
uniform float depthEnd;
uniform vec3 rayAlong;
uniform float eyePad;
uniform vec3 eye;
uniform float eyePad2;
uniform vec4 pageRows[48];
uniform vec3 pageEye;
uniform float pageFineness;
uniform vec2 pageShare;
uniform float pageDepth;
uniform float pageReach;
uniform int pageLast;
uniform float pagePad;
uniform vec2 pagePad2;
uniform vec2 texel;
uniform vec2 markPad;

layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _64 = gl_FragCoord.xy * texel;
    vec3 _83 = (eye - pageEye) + (((rayCorner + (rayAcross * _64.x)) + (rayAlong * _64.y)) * (depthScale / (depthEnd - gl_FragCoord.z)));
    uvec2 _84 = uvec2(gl_FragCoord.xy);
    uint _86 = _84.x & 3u;
    bool _93;
    if (_86 == 0u)
    {
        _93 = (_84.y & 3u) == 0u;
    }
    else
    {
        _93 = false;
    }
    int _105;
    if (_93)
    {
        _105 = 2;
    }
    else
    {
        bool _103;
        if (_86 == 2u)
        {
            _103 = (_84.y & 3u) == 2u;
        }
        else
        {
            _103 = false;
        }
        _105 = int(_103);
    }
    float _119 = clamp(floor(log2(max(length(_83), 0.001000000047497451305389404296875) * pageFineness) + 0.5) + float(_105), 0.0, float(pageLast));
    vec4 _123 = vec4(_83, 1.0);
    int _125 = int(_119) * 3;
    vec2 _134 = floor(vec2(dot(_123, pageRows[_125]), dot(_123, pageRows[_125 + 1])));
    finalColor = vec4(_134 - (floor(_134 * vec2(0.015625)) * 64.0), _119, 255.0) * vec4(0.0039215688593685626983642578125);
}
