// Made from shadow_instanced.vert.hlsl by tools/build_shaders.py; edit that file instead. 1338349a03b917d8
uniform mat4 mvp;
uniform mat4 matModel;
uniform vec4 windWaves[8];
uniform vec4 windBlow;
uniform vec4 windHigher[4];
uniform vec4 windSpans[4];
uniform float sway;

layout(location = 0) in vec3 vertexPosition;
layout(location = 9) in vec4 instanceTransform;
layout(location = 10) in vec4 inputInstance1;
layout(location = 11) in vec4 inputInstance2;
layout(location = 12) in vec4 inputInstance3;

void main()
{
    vec3 _81 = (mat3(instanceTransform.xyz, inputInstance1.xyz, inputInstance2.xyz) * vertexPosition) + inputInstance3.xyz;
    vec3 _223;
    do
    {
        float _91 = _81.y - inputInstance3.y;
        bool _96;
        if (sway > 0.0)
        {
            _96 = _91 <= 0.0;
        }
        else
        {
            _96 = true;
        }
        if (_96)
        {
            _223 = _81;
            break;
        }
        vec3 _99 = inputInstance3.xyz + matModel[3u].xyz;
        vec2 _100 = _99.xz;
        vec2 _102;
        _102 = vec2(0.0);
        vec2 _103;
        for (int _105 = 0; _105 < 8; _102 = _103, _105++)
        {
            float _116 = dot(windWaves[_105].xy, _100) + windWaves[_105].z;
            float _118 = cos(_116);
            float _126;
            if (windWaves[_105].x > 0.0)
            {
                _126 = _118;
            }
            else
            {
                _126 = -_118;
            }
            _103 = _102 + (vec2(sin(_116), _126) * windWaves[_105].w);
        }
        vec3 _135;
        _135 = windBlow.xyz;
        for (int _138 = 0; _138 < 4; )
        {
            _135 = mix(_135, windHigher[_138].xyz, vec3(clamp((_99.y - windSpans[_138].x) * windSpans[_138].y, 0.0, 1.0)));
            _138++;
            continue;
        }
        vec2 _156 = clamp(_102, vec2(-1.0), vec2(1.0)) * _135.z;
        vec2 _168 = (_135.xy * (1.0 + _156.x)) + (vec2(-_135.y, _135.x) * (_156.y * 0.3499999940395355224609375));
        float _179 = ((windBlow.w * (1.2999999523162841796875 + (0.4000000059604644775390625 * min(sway, 5.0)))) - (0.20000000298023223876953125 * _91)) + dot(inputInstance3.xz, vec2(1.7000000476837158203125, 2.2999999523162841796875));
        vec2 _203 = ((_168 * ((1.0 + (0.300000011920928955078125 * sin(_179))) + (0.0599999986588954925537109375 * sin((windBlow.w * 8.0) + dot(_81, vec3(5.099999904632568359375, 3.7000000476837158203125, 4.30000019073486328125)))))) + (vec2(-_168.y, _168.x) * (0.20000000298023223876953125 * sin((_179 * 0.730000019073486328125) + 1.2999999523162841796875)))) * (((0.00999999977648258209228515625 * sway) * _91) * _91);
        float _205 = _91 * _91;
        vec2 _210 = _203 * inversesqrt(1.0 + ((dot(_203, _203) / _205) * 2.5));
        _223 = vec3(_81.x + _210.x, inputInstance3.y + sqrt(max(_205 - dot(_210, _210), 0.0)), _81.z + _210.y);
        break;
    } while(false);
    gl_Position = mvp * vec4(_223, 1.0);
}
