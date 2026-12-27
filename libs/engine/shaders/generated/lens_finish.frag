// Made from lens_finish.frag.hlsl by tools/build_shaders.py; edit that file instead. f3d4732ffc2efb4b
uniform vec3 rayCorner;
uniform float depthScale;
uniform vec3 rayAcross;
uniform float depthEnd;
uniform vec3 rayAlong;
uniform float eyePad;
uniform vec3 eye;
uniform float eyePad2;
uniform vec2 whole;
uniform vec2 blurredTexel;
uniform float focusDistance;
uniform float focusRange;
uniform float reachPixels;

uniform sampler2D blurredMap;
uniform sampler2D texture0;
uniform sampler2D solidMap;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _67 = pass_TEXCOORD0 / whole;
    vec4 _69;
    float _72;
    _69 = vec4(0.0);
    _72 = 0.0;
    for (int _74 = 0; _74 < 9; )
    {
        float _80 = float((_74 - 3 * (_74 / 3)) - 1);
        float _83 = float((_74 / 3) - 1);
        float _89 = (2.0 - abs(_80)) * (2.0 - abs(_83));
        _69 += (textureLod(blurredMap, _67 + (vec2(_80, _83) * blurredTexel), 0.0) * _89);
        _72 += _89;
        _74++;
        continue;
    }
    vec4 _100 = _69 / vec4(_72);
    vec3 _105 = textureLod(texture0, pass_TEXCOORD0, 0.0).xyz;
    vec4 _109 = textureLod(solidMap, _67, 0.0);
    float _110 = _109.x;
    float _122;
    if (_110 < 1.0)
    {
        _122 = depthScale / max(depthEnd - _110, 9.999999717180685365747194737196e-10);
    }
    else
    {
        _122 = 1000000.0;
    }
    float _125 = _122 - focusDistance;
    float _145 = max(smoothstep(0.5, 2.5, abs(clamp((float(int(sign(_125))) * max(abs(_125) - (focusRange * 0.5), 0.0)) / max(_122, 0.0500000007450580596923828125), -1.0, 1.0)) * reachPixels), _100.w);
    vec3 _165;
    if (_145 > 0.0)
    {
        _165 = max((pow(max(mix(mix(_105 * vec3(0.077399380505084991455078125), pow(max((_105 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _105)), _100.xyz, vec3(_145)), vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0));
    }
    else
    {
        _165 = _105;
    }
    finalColor = vec4(_165, 1.0);
}
