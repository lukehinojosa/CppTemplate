// Made from page_marks.frag.hlsl by tools/build_shaders.py; edit that file instead. 9461426e6e17c3ae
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
uniform vec2 texel;
uniform vec2 markPad;

layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _151;
    do
    {
        if (pageLast < 0)
        {
            _151 = vec4(0.0);
            break;
        }
        vec2 _74 = gl_FragCoord.xy * texel;
        vec3 _93 = (eye - pageEye) + (((rayCorner + (rayAcross * _74.x)) + (rayAlong * _74.y)) * (depthScale / (depthEnd - gl_FragCoord.z)));
        uvec2 _94 = uvec2(gl_FragCoord.xy);
        uint _96 = _94.x & 3u;
        bool _103;
        if (_96 == 0u)
        {
            _103 = (_94.y & 3u) == 0u;
        }
        else
        {
            _103 = false;
        }
        int _115;
        if (_103)
        {
            _115 = 2;
        }
        else
        {
            bool _113;
            if (_96 == 2u)
            {
                _113 = (_94.y & 3u) == 2u;
            }
            else
            {
                _113 = false;
            }
            _115 = int(_113);
        }
        float _127 = clamp(floor(log2(max(length(_93), 0.001000000047497451305389404296875) * pageFineness) + 0.5) + float(_115), 0.0, float(pageLast));
        vec4 _131 = vec4(_93, 1.0);
        int _133 = int(_127) * 3;
        vec2 _142 = floor(vec2(dot(_131, pageRows[_133]), dot(_131, pageRows[_133 + 1])));
        _151 = vec4(_142 - (floor(_142 * vec2(0.015625)) * 64.0), _127, 255.0) * vec4(0.0039215688593685626983642578125);
        break;
    } while(false);
    finalColor = _151;
}
