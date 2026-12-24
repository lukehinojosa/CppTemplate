// Made from ground_grid.frag.hlsl by tools/build_shaders.py; edit that file instead. e0a9526ce023faaa
uniform vec4 color;
uniform vec2 middle;
uniform float reach;
uniform float _step;
uniform float toNext;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _47 = fwidth(pass_TEXCOORD0);
    vec2 _50 = vec2(_step);
    vec2 _57 = max(_47, vec2(9.9999999747524270787835121154785e-07));
    vec2 _61 = _47 * 4.0;
    float _71 = _step * 10.0;
    vec2 _72 = vec2(_71);
    float _88 = _step * 100.0;
    vec2 _89 = vec2(_88);
    vec2 _104 = max(max(((clamp(vec2(1.0) - ((abs(fract((pass_TEXCOORD0 / _50) - vec2(0.5)) - vec2(0.5)) * _step) / _57), vec2(0.0), vec2(1.0)) * clamp(vec2(1.5) - (_61 / _50), vec2(0.0), vec2(1.0))) * (1.0 - toNext)) * 0.60000002384185791015625, (clamp(vec2(1.0) - ((abs(fract((pass_TEXCOORD0 / _72) - vec2(0.5)) - vec2(0.5)) * _71) / _57), vec2(0.0), vec2(1.0)) * clamp(vec2(1.5) - (_61 / _72), vec2(0.0), vec2(1.0))) * mix(1.0, 0.60000002384185791015625, toNext)), clamp(vec2(1.0) - ((abs(fract((pass_TEXCOORD0 / _89) - vec2(0.5)) - vec2(0.5)) * _88) / _57), vec2(0.0), vec2(1.0)) * clamp(vec2(1.5) - (_61 / _89), vec2(0.0), vec2(1.0)));
    float _113 = clamp(1.0 - (length(pass_TEXCOORD0 - middle) / reach), 0.0, 1.0);
    vec2 _132 = (clamp(vec2(1.5) - (abs(pass_TEXCOORD0) / _57), vec2(0.0), vec2(1.0)) * _113) * _113;
    finalColor = mix(mix(vec4(color.xyz, (max(_104.x, _104.y) * color.w) * _113), vec4(0.75, 0.100000001490116119384765625, 0.100000001490116119384765625, 0.89999997615814208984375), vec4(_132.y)), vec4(0.100000001490116119384765625, 0.2199999988079071044921875, 0.800000011920928955078125, 0.89999997615814208984375), vec4(_132.x));
}
