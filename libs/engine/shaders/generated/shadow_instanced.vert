// Made from shadow_instanced.vert.hlsl by tools/build_shaders.py; edit that file instead. babb9ce46eacd228
uniform mat4 mvp;
uniform vec4 windWaves[8];
uniform vec4 windBlow;
uniform float sway;

layout(location = 0) in vec3 vertexPosition;
layout(location = 9) in vec4 instanceTransform;
layout(location = 10) in vec4 inputInstance1;
layout(location = 11) in vec4 inputInstance2;
layout(location = 12) in vec4 inputInstance3;

void main()
{
    vec3 _75 = (mat3(instanceTransform.xyz, inputInstance1.xyz, inputInstance2.xyz) * vertexPosition) + inputInstance3.xyz;
    vec3 _194;
    do
    {
        float _82 = _75.y - inputInstance3.y;
        bool _87;
        if (sway > 0.0)
        {
            _87 = _82 <= 0.0;
        }
        else
        {
            _87 = true;
        }
        if (_87)
        {
            _194 = _75;
            break;
        }
        vec2 _92;
        _92 = vec2(0.0);
        vec2 _93;
        for (int _95 = 0; _95 < 8; _92 = _93, _95++)
        {
            float _106 = dot(windWaves[_95].xy, inputInstance3.xz) + windWaves[_95].z;
            float _108 = cos(_106);
            float _116;
            if (windWaves[_95].x > 0.0)
            {
                _116 = _108;
            }
            else
            {
                _116 = -_108;
            }
            _93 = _92 + (vec2(sin(_106), _116) * windWaves[_95].w);
        }
        vec2 _125 = clamp(_92, vec2(-1.0), vec2(1.0)) * windBlow.z;
        vec2 _140 = (windBlow.xy * (1.0 + _125.x)) + (vec2(-windBlow.y, windBlow.x) * (_125.y * 0.3499999940395355224609375));
        float _150 = ((windBlow.w * (1.2999999523162841796875 + (0.4000000059604644775390625 * min(sway, 5.0)))) - (0.20000000298023223876953125 * _82)) + dot(inputInstance3.xz, vec2(1.7000000476837158203125, 2.2999999523162841796875));
        vec2 _174 = ((_140 * ((1.0 + (0.300000011920928955078125 * sin(_150))) + (0.0599999986588954925537109375 * sin((windBlow.w * 8.0) + dot(_75, vec3(5.099999904632568359375, 3.7000000476837158203125, 4.30000019073486328125)))))) + (vec2(-_140.y, _140.x) * (0.20000000298023223876953125 * sin((_150 * 0.730000019073486328125) + 1.2999999523162841796875)))) * (((0.00999999977648258209228515625 * sway) * _82) * _82);
        float _176 = _82 * _82;
        vec2 _181 = _174 * inversesqrt(1.0 + ((dot(_174, _174) / _176) * 2.5));
        _194 = vec3(_75.x + _181.x, inputInstance3.y + sqrt(max(_176 - dot(_181, _181), 0.0)), _75.z + _181.y);
        break;
    } while(false);
    gl_Position = mvp * vec4(_194, 1.0);
}
