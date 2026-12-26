// Made from ground_grid.frag.hlsl by tools/build_shaders.py; edit that file instead. fb1b3e45311039f3
uniform vec4 color;
uniform vec2 middle;
uniform float reach;
uniform float _step;
uniform float toNext;
uniform int isUpright;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _56 = fwidth(pass_TEXCOORD0);
    vec2 _59 = vec2(_step);
    vec2 _66 = max(_56, vec2(9.9999999747524270787835121154785e-07));
    vec2 _70 = _56 * 4.0;
    float _80 = _step * 10.0;
    vec2 _81 = vec2(_80);
    float _97 = _step * 100.0;
    vec2 _98 = vec2(_97);
    vec2 _113 = max(max(((clamp(vec2(1.0) - ((abs(fract((pass_TEXCOORD0 / _59) - vec2(0.5)) - vec2(0.5)) * _step) / _66), vec2(0.0), vec2(1.0)) * clamp(vec2(1.5) - (_70 / _59), vec2(0.0), vec2(1.0))) * (1.0 - toNext)) * 0.60000002384185791015625, (clamp(vec2(1.0) - ((abs(fract((pass_TEXCOORD0 / _81) - vec2(0.5)) - vec2(0.5)) * _80) / _66), vec2(0.0), vec2(1.0)) * clamp(vec2(1.5) - (_70 / _81), vec2(0.0), vec2(1.0))) * mix(1.0, 0.60000002384185791015625, toNext)), clamp(vec2(1.0) - ((abs(fract((pass_TEXCOORD0 / _98) - vec2(0.5)) - vec2(0.5)) * _97) / _66), vec2(0.0), vec2(1.0)) * clamp(vec2(1.5) - (_70 / _98), vec2(0.0), vec2(1.0)));
    float _122 = clamp(1.0 - (length(pass_TEXCOORD0 - middle) / reach), 0.0, 1.0);
    vec2 _141 = (clamp(vec2(1.5) - (abs(pass_TEXCOORD0) / _66), vec2(0.0), vec2(1.0)) * _122) * _122;
    bvec3 _148 = bvec3(isUpright != 0);
    finalColor = mix(mix(vec4(color.xyz, (max(_113.x, _113.y) * color.w) * _122), vec4(0.75, 0.100000001490116119384765625, 0.100000001490116119384765625, 0.89999997615814208984375), vec4(_141.y)), vec4(vec3(_148.x ? vec3(0.20000000298023223876953125, 0.550000011920928955078125, 0.07999999821186065673828125).x : vec3(0.100000001490116119384765625, 0.2199999988079071044921875, 0.800000011920928955078125).x, _148.y ? vec3(0.20000000298023223876953125, 0.550000011920928955078125, 0.07999999821186065673828125).y : vec3(0.100000001490116119384765625, 0.2199999988079071044921875, 0.800000011920928955078125).y, _148.z ? vec3(0.20000000298023223876953125, 0.550000011920928955078125, 0.07999999821186065673828125).z : vec3(0.100000001490116119384765625, 0.2199999988079071044921875, 0.800000011920928955078125).z), 0.89999997615814208984375), vec4(_141.x));
}
