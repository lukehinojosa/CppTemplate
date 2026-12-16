// Made from solid.frag.hlsl by tools/build_shaders.py; edit that file instead. 902d5fe6dc092aa8
uniform vec3 rayCorner;
uniform float depthScale;
uniform vec3 rayAcross;
uniform float depthEnd;
uniform vec3 rayAlong;
uniform float eyePad;
uniform vec3 eye;
uniform float eyePad2;
uniform vec2 texel;
uniform vec2 solidPad;

layout(location = 0) out vec4 finalColor;

void main()
{
    float _39 = depthScale / (depthEnd - gl_FragCoord.z);
    vec2 _43 = gl_FragCoord.xy * texel;
    vec3 _56 = ((rayCorner + (rayAcross * _43.x)) + (rayAlong * _43.y)) * _39;
    vec3 _57 = dFdx(_56);
    vec3 _58 = dFdy(_56);
    vec3 _59 = cross(_57, _58);
    vec3 _63 = _59 * inversesqrt(max(dot(_59, _59), 1.0000000031710768509710513471353e-30));
    vec3 _70;
    if (dot(_63, _56) > 0.0)
    {
        _70 = -_63;
    }
    else
    {
        _70 = _63;
    }
    finalColor = vec4(_70, _39);
}
