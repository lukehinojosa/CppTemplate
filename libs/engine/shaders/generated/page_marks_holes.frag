// Made from page_marks_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. e9224fc68b84a252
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
uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec2 texel;
uniform vec2 markPad;

uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    if (((texture(texture0, pass_TEXCOORD0).w * colDiffuse.w) - surfaceNumbers.w) < 0.0)
    {
        discard;
    }
    vec2 _90 = gl_FragCoord.xy * texel;
    vec3 _109 = (eye - pageEye) + (((rayCorner + (rayAcross * _90.x)) + (rayAlong * _90.y)) * (depthScale / (depthEnd - gl_FragCoord.z)));
    uvec2 _110 = uvec2(gl_FragCoord.xy);
    uint _112 = _110.x & 3u;
    bool _119;
    if (_112 == 0u)
    {
        _119 = (_110.y & 3u) == 0u;
    }
    else
    {
        _119 = false;
    }
    int _131;
    if (_119)
    {
        _131 = 2;
    }
    else
    {
        bool _129;
        if (_112 == 2u)
        {
            _129 = (_110.y & 3u) == 2u;
        }
        else
        {
            _129 = false;
        }
        _131 = int(_129);
    }
    float _145 = clamp(floor(log2(max(length(_109), 0.001000000047497451305389404296875) * pageFineness) + 0.5) + float(_131), 0.0, float(pageLast));
    vec4 _149 = vec4(_109, 1.0);
    int _151 = int(_145) * 3;
    vec2 _160 = floor(vec2(dot(_149, pageRows[_151]), dot(_149, pageRows[_151 + 1])));
    finalColor = vec4(_160 - (floor(_160 * vec2(0.015625)) * 64.0), _145, 255.0) * vec4(0.0039215688593685626983642578125);
}
