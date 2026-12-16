// Made from solid_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. b75433947e9e1c12
uniform vec3 rayCorner;
uniform float depthScale;
uniform vec3 rayAcross;
uniform float depthEnd;
uniform vec3 rayAlong;
uniform float eyePad;
uniform vec3 eye;
uniform float eyePad2;
uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec2 texel;
uniform vec2 solidPad;

uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    float _51 = depthScale / (depthEnd - gl_FragCoord.z);
    vec2 _55 = gl_FragCoord.xy * texel;
    vec3 _68 = ((rayCorner + (rayAcross * _55.x)) + (rayAlong * _55.y)) * _51;
    vec3 _69 = dFdx(_68);
    vec3 _70 = dFdy(_68);
    vec3 _71 = cross(_69, _70);
    vec3 _75 = _71 * inversesqrt(max(dot(_71, _71), 1.0000000031710768509710513471353e-30));
    vec3 _82;
    if (dot(_75, _68) > 0.0)
    {
        _82 = -_75;
    }
    else
    {
        _82 = _75;
    }
    if (((texture(texture0, pass_TEXCOORD0).w * colDiffuse.w) - surfaceNumbers.w) < 0.0)
    {
        discard;
    }
    finalColor = vec4(_82, _51);
}
