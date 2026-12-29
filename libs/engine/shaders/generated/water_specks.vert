// Made from water_specks.vert.hlsl by tools/build_shaders.py; edit that file instead. 88ef6337175143e8
const vec2 _67[6] = vec2[](vec2(-1.0, 1.0), vec2(-1.0), vec2(1.0, -1.0), vec2(-1.0, 1.0), vec2(1.0, -1.0), vec2(1.0));

uniform mat4 mvp;
uniform vec3 eye;
uniform float wide;
uniform vec3 drifted;
uniform float level;
uniform vec3 takes;
uniform float pixel;
uniform vec3 right;
uniform float seconds;
uniform vec3 up;
uniform float spare;

layout(location = 0) in vec4 vertexPosition;
out vec2 pass_TEXCOORD0;
out vec4 pass_TEXCOORD1;

void main()
{
    vec3 _106 = (fract(vertexPosition.xyz + (((drifted + (vec3(sin((seconds * (0.300000011920928955078125 + vertexPosition.w)) + (vertexPosition.w * 40.0)), sin((seconds * (0.4000000059604644775390625 + (0.5 * vertexPosition.w))) + (vertexPosition.w * 90.0)), cos((seconds * (0.3499999940395355224609375 + vertexPosition.w)) + (vertexPosition.w * 60.0))) * 0.02999999932944774627685546875)) - eye) / vec3(wide))) - vec3(0.5)) * wide;
    float _107 = length(_106);
    float _110 = mix(0.0005000000237487256526947021484375, 0.00179999996908009052276611328125, (vertexPosition.w * vertexPosition.w) * vertexPosition.w);
    float _115 = max(_110, (0.699999988079071044921875 * pixel) * _107);
    float _135 = (clamp(((0.5 * wide) - _107) / (0.1500000059604644775390625 * wide), 0.0, 1.0) * clamp((_107 - 0.1500000059604644775390625) * 6.0, 0.0, 1.0)) * clamp(((level - eye.y) - _106.y) * 20.0, 0.0, 1.0);
    uint _136 = uint(gl_VertexID) % 6u;
    pass_TEXCOORD0 = _67[_136];
    pass_TEXCOORD1 = vec4(exp((-takes) * _107), ((_110 / _115) * _135) * (0.3499999940395355224609375 + (0.64999997615814208984375 * fract(vertexPosition.w * 17.0))));
    gl_Position = mvp * vec4((eye + _106) + (((right * _67[_136].x) + (up * _67[_136].y)) * ((_135 > 0.0) ? _115 : 0.0)), 1.0);
}
