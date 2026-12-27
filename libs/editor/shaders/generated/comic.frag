// Made from comic.frag.hlsl by tools/build_shaders.py; edit that file instead. bfb5d3ad4c2f234d
uniform vec2 pixel;
uniform vec2 size;
uniform float time;
uniform int hasDistances;
uniform float cameraBend;
uniform float valuePad;
uniform vec3 rayCorner;
uniform float depthScale;
uniform vec3 rayAcross;
uniform float depthEnd;
uniform vec3 rayAlong;
uniform float eyePad;
uniform vec3 eye;
uniform float eyePad2;
uniform float dots;
uniform float shades;
uniform float ink;
uniform float inkWidth;
uniform vec3 inkColor;

uniform sampler2D texture0;
uniform sampler2D distanceMap;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _73 = vec2(1.0) - abs(vec2(1.0) - abs(pass_TEXCOORD0));
    vec3 _76 = textureLod(texture0, _73, 0.0).xyz;
    float _77 = dot(_76, vec3(0.2125999927520751953125, 0.715200006961822509765625, 0.072200000286102294921875));
    vec2 _94 = (pass_TEXCOORD0 * size) / vec2(dots);
    float _95 = _94.x;
    float _96 = _94.y;
    float _106 = clamp(0.449999988079071044921875 - _77, 0.0, 1.0) * 1.10000002384185791015625;
    vec2 _118 = vec2(pixel.x * inkWidth, 0.0);
    vec2 _123 = vec2(1.0) - abs(vec2(1.0) - abs(pass_TEXCOORD0 - _118));
    bool _126 = cameraBend != 0.0;
    vec2 _153;
    if (_126)
    {
        vec2 _135 = vec2(size.x / size.y, 1.0);
        vec2 _137 = (_123 * 2.0) - vec2(1.0);
        vec2 _138 = _137 * _135;
        _153 = ((_137 * ((1.0 + ((cameraBend * ((cameraBend > 0.0) ? 1.0 : 0.3499999940395355224609375)) * (dot(_138, _138) / dot(_135, _135)))) / (1.0 + max(cameraBend, 0.0)))) * 0.5) + vec2(0.5);
    }
    else
    {
        _153 = _123;
    }
    vec4 _157 = textureLod(distanceMap, _153, 0.0);
    float _158 = _157.x;
    bool _161 = hasDistances != 0;
    bool _165;
    if (_161)
    {
        _165 = _158 < 1.0;
    }
    else
    {
        _165 = false;
    }
    float _176;
    if (_165)
    {
        _176 = depthScale / max(depthEnd - _158, 9.999999717180685365747194737196e-10);
    }
    else
    {
        _176 = 1000000.0;
    }
    vec2 _181 = vec2(1.0) - abs(vec2(1.0) - abs(pass_TEXCOORD0 + _118));
    vec2 _208;
    if (_126)
    {
        vec2 _190 = vec2(size.x / size.y, 1.0);
        vec2 _192 = (_181 * 2.0) - vec2(1.0);
        vec2 _193 = _192 * _190;
        _208 = ((_192 * ((1.0 + ((cameraBend * ((cameraBend > 0.0) ? 1.0 : 0.3499999940395355224609375)) * (dot(_193, _193) / dot(_190, _190)))) / (1.0 + max(cameraBend, 0.0)))) * 0.5) + vec2(0.5);
    }
    else
    {
        _208 = _181;
    }
    vec4 _212 = textureLod(distanceMap, _208, 0.0);
    float _213 = _212.x;
    bool _217;
    if (_161)
    {
        _217 = _213 < 1.0;
    }
    else
    {
        _217 = false;
    }
    float _228;
    if (_217)
    {
        _228 = depthScale / max(depthEnd - _213, 9.999999717180685365747194737196e-10);
    }
    else
    {
        _228 = 1000000.0;
    }
    vec2 _255;
    if (_126)
    {
        vec2 _237 = vec2(size.x / size.y, 1.0);
        vec2 _239 = (_73 * 2.0) - vec2(1.0);
        vec2 _240 = _239 * _237;
        _255 = ((_239 * ((1.0 + ((cameraBend * ((cameraBend > 0.0) ? 1.0 : 0.3499999940395355224609375)) * (dot(_240, _240) / dot(_237, _237)))) / (1.0 + max(cameraBend, 0.0)))) * 0.5) + vec2(0.5);
    }
    else
    {
        _255 = _73;
    }
    vec4 _259 = textureLod(distanceMap, _255, 0.0);
    float _260 = _259.x;
    bool _264;
    if (_161)
    {
        _264 = _260 < 1.0;
    }
    else
    {
        _264 = false;
    }
    float _275;
    if (_264)
    {
        _275 = depthScale / max(depthEnd - _260, 9.999999717180685365747194737196e-10);
    }
    else
    {
        _275 = 1000000.0;
    }
    vec2 _303 = vec2(0.0, pixel.y * inkWidth);
    vec2 _308 = vec2(1.0) - abs(vec2(1.0) - abs(pass_TEXCOORD0 - _303));
    vec2 _335;
    if (_126)
    {
        vec2 _317 = vec2(size.x / size.y, 1.0);
        vec2 _319 = (_308 * 2.0) - vec2(1.0);
        vec2 _320 = _319 * _317;
        _335 = ((_319 * ((1.0 + ((cameraBend * ((cameraBend > 0.0) ? 1.0 : 0.3499999940395355224609375)) * (dot(_320, _320) / dot(_317, _317)))) / (1.0 + max(cameraBend, 0.0)))) * 0.5) + vec2(0.5);
    }
    else
    {
        _335 = _308;
    }
    vec4 _339 = textureLod(distanceMap, _335, 0.0);
    float _340 = _339.x;
    bool _344;
    if (_161)
    {
        _344 = _340 < 1.0;
    }
    else
    {
        _344 = false;
    }
    float _355;
    if (_344)
    {
        _355 = depthScale / max(depthEnd - _340, 9.999999717180685365747194737196e-10);
    }
    else
    {
        _355 = 1000000.0;
    }
    vec2 _360 = vec2(1.0) - abs(vec2(1.0) - abs(pass_TEXCOORD0 + _303));
    vec2 _387;
    if (_126)
    {
        vec2 _369 = vec2(size.x / size.y, 1.0);
        vec2 _371 = (_360 * 2.0) - vec2(1.0);
        vec2 _372 = _371 * _369;
        _387 = ((_371 * ((1.0 + ((cameraBend * ((cameraBend > 0.0) ? 1.0 : 0.3499999940395355224609375)) * (dot(_372, _372) / dot(_369, _369)))) / (1.0 + max(cameraBend, 0.0)))) * 0.5) + vec2(0.5);
    }
    else
    {
        _387 = _360;
    }
    vec4 _391 = textureLod(distanceMap, _387, 0.0);
    float _392 = _391.x;
    bool _396;
    if (_161)
    {
        _396 = _392 < 1.0;
    }
    else
    {
        _396 = false;
    }
    float _407;
    if (_396)
    {
        _407 = depthScale / max(depthEnd - _392, 9.999999717180685365747194737196e-10);
    }
    else
    {
        _407 = 1000000.0;
    }
    vec2 _434;
    if (_126)
    {
        vec2 _416 = vec2(size.x / size.y, 1.0);
        vec2 _418 = (_73 * 2.0) - vec2(1.0);
        vec2 _419 = _418 * _416;
        _434 = ((_418 * ((1.0 + ((cameraBend * ((cameraBend > 0.0) ? 1.0 : 0.3499999940395355224609375)) * (dot(_419, _419) / dot(_416, _416)))) / (1.0 + max(cameraBend, 0.0)))) * 0.5) + vec2(0.5);
    }
    else
    {
        _434 = _73;
    }
    vec4 _438 = textureLod(distanceMap, _434, 0.0);
    float _439 = _438.x;
    bool _443;
    if (_161)
    {
        _443 = _439 < 1.0;
    }
    else
    {
        _443 = false;
    }
    float _454;
    if (_443)
    {
        _454 = depthScale / max(depthEnd - _439, 9.999999717180685365747194737196e-10);
    }
    else
    {
        _454 = 1000000.0;
    }
    vec3 _489 = mix(mix(clamp(_76 * (((floor(_77 * shades) + 0.5) / shades) / max(_77, 0.0199999995529651641845703125)), vec3(0.0), vec3(1.0)), inkColor, vec3((1.0 - smoothstep(_106 - (1.0 / dots), _106 + (0.5 / dots), length(fract(vec2(_95 + _96, _96 - _95) * 0.707106769084930419921875) - vec2(0.5)))) * 0.60000002384185791015625)), inkColor, vec3(max(max(smoothstep(0.039999999105930328369140625, 0.119999997317790985107421875, abs(((1.0 / _176) + (1.0 / _228)) - (2.0 / _275)) * _275), smoothstep(0.25, 0.5, abs(dot(textureLod(texture0, _123, 0.0).xyz, vec3(0.2125999927520751953125, 0.715200006961822509765625, 0.072200000286102294921875)) - dot(textureLod(texture0, _181, 0.0).xyz, vec3(0.2125999927520751953125, 0.715200006961822509765625, 0.072200000286102294921875))))), max(smoothstep(0.039999999105930328369140625, 0.119999997317790985107421875, abs(((1.0 / _355) + (1.0 / _407)) - (2.0 / _454)) * _454), smoothstep(0.25, 0.5, abs(dot(textureLod(texture0, _308, 0.0).xyz, vec3(0.2125999927520751953125, 0.715200006961822509765625, 0.072200000286102294921875)) - dot(textureLod(texture0, _360, 0.0).xyz, vec3(0.2125999927520751953125, 0.715200006961822509765625, 0.072200000286102294921875)))))) * ink));
    finalColor = vec4(_489, 1.0);
}
