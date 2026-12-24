// Made from page_marks_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 1fd8a4b0be59e60b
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
uniform int hasLampPages;
uniform vec2 pagePad;
uniform vec4 lampPageReach[4];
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
    vec4 _177;
    do
    {
        if (pageLast < 0)
        {
            _177 = vec4(0.0);
            break;
        }
        vec2 _100 = gl_FragCoord.xy * texel;
        vec3 _119 = (eye - pageEye) + (((rayCorner + (rayAcross * _100.x)) + (rayAlong * _100.y)) * (depthScale / (depthEnd - gl_FragCoord.z)));
        uvec2 _120 = uvec2(gl_FragCoord.xy);
        uint _122 = _120.x & 3u;
        bool _129;
        if (_122 == 0u)
        {
            _129 = (_120.y & 3u) == 0u;
        }
        else
        {
            _129 = false;
        }
        int _141;
        if (_129)
        {
            _141 = 2;
        }
        else
        {
            bool _139;
            if (_122 == 2u)
            {
                _139 = (_120.y & 3u) == 2u;
            }
            else
            {
                _139 = false;
            }
            _141 = int(_139);
        }
        float _153 = clamp(floor(log2(max(length(_119), 0.001000000047497451305389404296875) * pageFineness) + 0.5) + float(_141), 0.0, float(pageLast));
        vec4 _157 = vec4(_119, 1.0);
        int _159 = int(_153) * 3;
        vec2 _168 = floor(vec2(dot(_157, pageRows[_159]), dot(_157, pageRows[_159 + 1])));
        _177 = vec4(_168 - (floor(_168 * vec2(0.015625)) * 64.0), _153, 255.0) * vec4(0.0039215688593685626983642578125);
        break;
    } while(false);
    finalColor = _177;
}
