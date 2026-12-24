// Made from lamp_marks.frag.hlsl by tools/build_shaders.py; edit that file instead. cd879f67da1b2a9f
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
uniform vec4 lampPlaces[15];
uniform vec4 lampAims[15];
uniform vec2 texel;
uniform vec2 aside;
uniform int turn;
uniform int markPad;
uniform vec2 markPad2;

uniform sampler2D texture0;

layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _327;
    do
    {
        ivec2 _85 = ivec2(gl_FragCoord.xy);
        ivec2 _90 = (_85 * ivec2(2)) + ivec2(aside);
        vec4 _96 = texelFetch(texture0, ivec3(_90, 0).xy, 0);
        float _97 = _96.x;
        vec4 _80 = vec4(0.0);
        if (_97 >= 1.0)
        {
            _327 = _80;
            break;
        }
        vec2 _106 = (vec2(_90) + vec2(0.5)) * texel;
        vec3 _128 = eye + (((rayCorner + (rayAcross * _106.x)) + (rayAlong * _106.y)) * (depthScale / (depthEnd - _97)));
        int _129 = _85.x;
        int _130 = _85.y;
        int _136 = ((_129 + (_130 * 2)) + turn) & 7;
        int _143;
        if (_136 == 0)
        {
            _143 = 2;
        }
        else
        {
            _143 = int(_136 == 4);
        }
        int _148 = ((_129 + (_130 * 3)) + (turn * 4)) - 15 * (((_129 + (_130 * 3)) + (turn * 4)) / 15);
        int _151;
        for (int _150 = 0, _153 = 0; _153 < 15; _150 = _151, _153++)
        {
            int _159 = (_148 + _153) - 15 * ((_148 + _153) / 15);
            float _315;
            do
            {
                vec3 _165 = _128 - lampPlaces[_159].xyz;
                if (length(_165) >= lampPlaces[_159].w)
                {
                    _315 = 0.0;
                    break;
                }
                int _249;
                vec3 _250;
                if (any(notEqual(lampAims[_159].xyz, vec3(0.0))))
                {
                    bvec3 _185 = bvec3(abs(lampAims[_159].y) > 0.9900000095367431640625);
                    vec3 _188 = normalize(cross(lampAims[_159].xyz, vec3(_185.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _185.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _185.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                    _249 = 0;
                    _250 = vec3(dot(_165, _188), dot(_165, cross(_188, lampAims[_159].xyz)), dot(_165, lampAims[_159].xyz));
                }
                else
                {
                    int _247;
                    vec3 _248;
                    do
                    {
                        vec3 _196 = abs(_165);
                        float _197 = _196.x;
                        float _198 = _196.y;
                        bool _204;
                        if (_197 >= _198)
                        {
                            _204 = _197 >= _196.z;
                        }
                        else
                        {
                            _204 = false;
                        }
                        if (_204)
                        {
                            bool _208 = _165.x > 0.0;
                            float _216;
                            if (_208)
                            {
                                _216 = _165.z;
                            }
                            else
                            {
                                _216 = -_165.z;
                            }
                            _247 = _208 ? 0 : 1;
                            _248 = vec3(_216, _165.y, _197);
                            break;
                        }
                        float _219 = _196.z;
                        if (_198 >= _219)
                        {
                            bool _224 = _165.y > 0.0;
                            float _232;
                            if (_224)
                            {
                                _232 = _165.x;
                            }
                            else
                            {
                                _232 = -_165.x;
                            }
                            _247 = _224 ? 2 : 3;
                            _248 = vec3(_232, _165.z, _198);
                            break;
                        }
                        bool _236 = _165.z > 0.0;
                        float _244;
                        if (_236)
                        {
                            _244 = -_165.x;
                        }
                        else
                        {
                            _244 = _165.x;
                        }
                        _247 = _236 ? 4 : 5;
                        _248 = vec3(_244, _165.y, _219);
                        break;
                    } while(false);
                    _249 = _247;
                    _250 = _248;
                }
                vec2 _258 = ((_250.xy / vec2(max(_250.z, 0.001000000047497451305389404296875) * lampAims[_159].w)) * 0.5) + vec2(0.5);
                bool _264;
                if (_250.z > 0.001000000047497451305389404296875)
                {
                    _264 = any(lessThan(_258, vec2(0.0)));
                }
                else
                {
                    _264 = true;
                }
                bool _270;
                if (!_264)
                {
                    _270 = any(greaterThanEqual(_258, vec2(1.0)));
                }
                else
                {
                    _270 = true;
                }
                if (_270)
                {
                    _315 = 0.0;
                    break;
                }
                int _291 = min((clamp(int(floor(log2(max(3.875 * ((length(_128 - pageEye) * pageFineness) / ((2.0 * lampAims[_159].w) * _250.z)), 9.9999999747524270787835121154785e-07)) + 0.5)), 0, 4) + _143), 4);
                ivec2 _298 = ivec2(_258 * float(int(32u >> (uint(_291) & 31u))));
                _315 = (1.0 + float(_159)) + (16.0 * (float(_249) + (8.0 * (float(_291) + (8.0 * (float(_298.x) + (32.0 * float(_298.y))))))));
                break;
            } while(false);
            bool _320;
            if (_315 > 0.0)
            {
                _320 = _150 < 4;
            }
            else
            {
                _320 = false;
            }
            if (_320)
            {
                _80[uint(_150)] = _315;
                _151 = _150 + 1;
            }
            else
            {
                _151 = _150;
            }
        }
        _327 = _80;
        break;
    } while(false);
    finalColor = _327;
}
