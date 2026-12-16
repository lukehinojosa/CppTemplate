// Made from nooks.frag.hlsl by tools/build_shaders.py; edit that file instead. 766557de3b822183
uniform vec4 toDepth;
uniform vec4 toPlace;
uniform vec2 texel;
uniform float radius;
uniform float pixelsPerUnit;
uniform float furthest;

uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _360;
    do
    {
        float _77 = toDepth.x / (toDepth.y - textureLod(texture0, pass_TEXCOORD0, 0.0).x);
        vec3 _88 = vec3(((pass_TEXCOORD0 * toPlace.xy) + toPlace.zw) * _77, -_77);
        if (_77 > furthest)
        {
            _360 = vec4(1.0, min(_77, 60000.0), 0.0, 1.0);
            break;
        }
        vec3 _97 = normalize(-_88);
        vec2 _101 = vec2(texel.x, 0.0);
        vec2 _102 = pass_TEXCOORD0 + _101;
        float _109 = toDepth.x / (toDepth.y - textureLod(texture0, _102, 0.0).x);
        vec3 _117 = vec3(((_102 * toPlace.xy) + toPlace.zw) * _109, -_109) - _88;
        vec2 _118 = pass_TEXCOORD0 - _101;
        float _125 = toDepth.x / (toDepth.y - textureLod(texture0, _118, 0.0).x);
        vec3 _133 = _88 - vec3(((_118 * toPlace.xy) + toPlace.zw) * _125, -_125);
        vec2 _136 = vec2(0.0, texel.y);
        vec2 _137 = pass_TEXCOORD0 + _136;
        float _144 = toDepth.x / (toDepth.y - textureLod(texture0, _137, 0.0).x);
        vec3 _152 = vec3(((_137 * toPlace.xy) + toPlace.zw) * _144, -_144) - _88;
        vec2 _153 = pass_TEXCOORD0 - _136;
        float _160 = toDepth.x / (toDepth.y - textureLod(texture0, _153, 0.0).x);
        vec3 _168 = _88 - vec3(((_153 * toPlace.xy) + toPlace.zw) * _160, -_160);
        bvec3 _174 = bvec3(abs(_117.z) < abs(_133.z));
        bvec3 _181 = bvec3(abs(_152.z) < abs(_168.z));
        vec3 _184 = normalize(cross(vec3(_174.x ? _117.x : _133.x, _174.y ? _117.y : _133.y, _174.z ? _117.z : _133.z), vec3(_181.x ? _152.x : _168.x, _181.y ? _152.y : _168.y, _181.z ? _152.z : _168.z)));
        vec2 _186 = floor(gl_FragCoord.xy);
        float _190 = fract(52.98291778564453125 * fract(dot(_186, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
        float _197 = 0.25 + (0.75 * fract(52.98291778564453125 * fract(dot(_186 + vec2(47.0), vec2(0.005837149918079376220703125, 0.067110560834407806396484375)))));
        float _204 = min((radius * pixelsPerUnit) / _77, 160.0);
        float _206;
        _206 = 0.0;
        float _207;
        for (int _209 = 0; _209 < 3; _206 = _207, _209++)
        {
            float _216 = (float(_209) + _190) * 1.0471975803375244140625;
            float _217 = cos(_216);
            float _218 = sin(_216);
            vec3 _220 = vec3(_217, _218, 0.0);
            vec3 _223 = _220 - (_97 * dot(_220, _97));
            vec3 _225 = normalize(cross(_223, _97));
            vec3 _228 = _184 - (_225 * dot(_184, _225));
            float _230 = max(length(_228), 9.9999997473787516355514526367188e-05);
            float _239 = float(int(sign(dot(_223, _228)))) * acos(clamp(dot(_228, _97) / _230, -1.0, 1.0));
            vec2 _242 = (vec2(_217, _218) * texel) * _204;
            vec2 _243 = -_242;
            float _245 = cos(_239 - 1.57079637050628662109375);
            float _247;
            _247 = _245;
            for (int _250 = 0; _250 < 4; )
            {
                float _256 = (float(_250) + _197) * 0.25;
                vec2 _259 = pass_TEXCOORD0 + ((_243 * _256) * _256);
                float _266 = toDepth.x / (toDepth.y - textureLod(texture0, _259, 0.0).x);
                vec3 _274 = vec3(((_259 * toPlace.xy) + toPlace.zw) * _266, -_266) - _88;
                float _275 = length(_274);
                _247 = max(_247, mix(_245, (dot(_274, _97) / max(_275, 9.9999997473787516355514526367188e-05)) - 0.0599999986588954925537109375, clamp(2.0 - ((2.0 * _275) / radius), 0.0, 1.0)));
                _250++;
                continue;
            }
            float _287 = cos(_239 + 1.57079637050628662109375);
            float _289;
            _289 = _287;
            for (int _292 = 0; _292 < 4; )
            {
                float _298 = (float(_292) + _197) * 0.25;
                vec2 _301 = pass_TEXCOORD0 + ((_242 * _298) * _298);
                float _308 = toDepth.x / (toDepth.y - textureLod(texture0, _301, 0.0).x);
                vec3 _316 = vec3(((_301 * toPlace.xy) + toPlace.zw) * _308, -_308) - _88;
                float _317 = length(_316);
                _289 = max(_289, mix(_287, (dot(_316, _97) / max(_317, 9.9999997473787516355514526367188e-05)) - 0.0599999986588954925537109375, clamp(2.0 - ((2.0 * _317) / radius), 0.0, 1.0)));
                _292++;
                continue;
            }
            float _335 = 2.0 * (_239 + max((-acos(_247)) - _239, -1.57079637050628662109375));
            float _338 = cos(_239);
            float _340 = sin(_239);
            float _343 = 2.0 * (_239 + min(acos(_289) - _239, 1.57079637050628662109375));
            _207 = _206 + ((_230 * 0.25) * (((_338 - cos(_335 - _239)) + (_335 * _340)) + ((_338 - cos(_343 - _239)) + (_343 * _340))));
        }
        _360 = vec4(mix(clamp(_206 * 0.3333333432674407958984375, 0.0, 1.0), 1.0, clamp(((_77 / furthest) * 4.0) - 3.0, 0.0, 1.0)), _77, 0.0, 1.0);
        break;
    } while(false);
    finalColor = _360;
}
