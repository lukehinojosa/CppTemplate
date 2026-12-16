// Made from screen.frag.hlsl by tools/build_shaders.py; edit that file instead. b75f5dde88bd878f
uniform vec2 texel;
uniform vec2 furthest;
uniform vec2 whole;
uniform float bloom;
uniform float exposure;
uniform vec3 tint;
uniform float contrast;
uniform float saturation;
uniform float vignette;
uniform float sharpening;
uniform float grain;
uniform float seed;

uniform sampler2D texture0;
uniform sampler2D bloomMap;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _101 = texel * 0.5;
    vec4 _106 = texture(texture0, clamp(pass_TEXCOORD0, _101, furthest));
    vec3 _107 = _106.xyz;
    vec3 _164;
    if (sharpening > 0.0)
    {
        vec2 _115 = vec2(0.0, texel.y);
        vec3 _122 = texture(texture0, clamp(pass_TEXCOORD0 + _115, _101, furthest)).xyz;
        vec3 _129 = texture(texture0, clamp(pass_TEXCOORD0 - _115, _101, furthest)).xyz;
        vec2 _132 = vec2(texel.x, 0.0);
        vec3 _139 = texture(texture0, clamp(pass_TEXCOORD0 - _132, _101, furthest)).xyz;
        vec3 _146 = texture(texture0, clamp(pass_TEXCOORD0 + _132, _101, furthest)).xyz;
        _164 = clamp(_107 + (((((((_107 * 4.0) - _122) - _129) - _139) - _146) * 0.25) * sharpening), min(_107, min(min(_122, _129), min(_139, _146))), max(_107, max(max(_122, _129), max(_139, _146))));
    }
    else
    {
        _164 = _107;
    }
    vec3 _171 = mix(_164 * vec3(0.077399380505084991455078125), pow(max((_164 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _164));
    vec2 _174 = pass_TEXCOORD0 / whole;
    vec3 _187;
    if (bloom > 0.0)
    {
        _187 = _171 + (texture(bloomMap, _174).xyz * bloom);
    }
    else
    {
        _187 = _171;
    }
    vec2 _189 = (_174 * 2.0) - vec2(1.0);
    vec3 _202 = _187 * ((tint * exposure) * (1.0 - (vignette * smoothstep(0.20000000298023223876953125, 2.0, dot(_189, _189)))));
    float _203 = dot(_202, vec3(0.2125999927520751953125, 0.715200006961822509765625, 0.072200000286102294921875));
    vec3 _209 = max(mix(vec3(_203), _202, vec3(saturation)), vec3(0.0));
    vec3 _219;
    if (contrast != 1.0)
    {
        _219 = pow(_209 * vec3(5.5555553436279296875), vec3(contrast)) * 0.180000007152557373046875;
    }
    else
    {
        _219 = _209;
    }
    vec3 _250;
    do
    {
        float _226 = max(_219.x, max(_219.y, _219.z));
        if (_226 < 0.7599999904632568359375)
        {
            _250 = _219;
            break;
        }
        float _232 = 1.0 - (0.0576000027358531951904296875 / (_226 + (-0.519999980926513671875)));
        _250 = mix(mix(vec3(_232), (_219 * _232) / vec3(_226), vec3(1.0 / ((0.1500000059604644775390625 * (_226 - _232)) + 1.0))), mix(_219, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_219, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _219)), vec3(0.699999988079071044921875));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_250, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy + vec2(seed * 5.588237762451171875), vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * (0.0039215688593685626983642578125 + ((grain * 0.119999997317790985107421875) * (1.0 - ((0.60000002384185791015625 * _203) / (_203 + 0.300000011920928955078125)))))), 1.0);
}
