// Made from lens_prepare.frag.hlsl by tools/build_shaders.py; edit that file instead. d1e28c5fb9cf4ced
uniform vec3 rayCorner;
uniform float depthScale;
uniform vec3 rayAcross;
uniform float depthEnd;
uniform vec3 rayAlong;
uniform float eyePad;
uniform vec3 eye;
uniform float eyePad2;
uniform vec2 whole;
uniform vec2 texel;
uniform vec2 furthest;
uniform float focusDistance;
uniform float focusRange;

uniform sampler2D solidMap;
uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _70 = textureLod(solidMap, pass_TEXCOORD0 / whole, 0.0);
    float _71 = _70.x;
    float _83;
    if (_71 < 1.0)
    {
        _83 = depthScale / max(depthEnd - _71, 9.999999717180685365747194737196e-10);
    }
    else
    {
        _83 = 1000000.0;
    }
    float _86 = _83 - focusDistance;
    vec2 _106 = texel * 0.5;
    vec3 _113 = min(textureLod(texture0, clamp(pass_TEXCOORD0 + (texel * vec2(0.5)), _106, furthest), 0.0).xyz, vec3(8.0));
    vec3 _129 = min(textureLod(texture0, clamp(pass_TEXCOORD0 + (texel * vec2(-0.5, 0.5)), _106, furthest), 0.0).xyz, vec3(8.0));
    vec3 _146 = min(textureLod(texture0, clamp(pass_TEXCOORD0 + (texel * vec2(0.5, -0.5)), _106, furthest), 0.0).xyz, vec3(8.0));
    vec3 _163 = min(textureLod(texture0, clamp(pass_TEXCOORD0 + (texel * vec2(-0.5)), _106, furthest), 0.0).xyz, vec3(8.0));
    finalColor = vec4((((mix(_113 * vec3(0.077399380505084991455078125), pow(max((_113 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _113)) + mix(_129 * vec3(0.077399380505084991455078125), pow(max((_129 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _129))) + mix(_146 * vec3(0.077399380505084991455078125), pow(max((_146 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _146))) + mix(_163 * vec3(0.077399380505084991455078125), pow(max((_163 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _163))) * 0.25, clamp((float(int(sign(_86))) * max(abs(_86) - (focusRange * 0.5), 0.0)) / max(_83, 0.0500000007450580596923828125), -1.0, 1.0));
}
