// Made from shadow_instanced.vert.hlsl by tools/build_shaders.py; edit that file instead. 6e8910e03a4e4426
uniform mat4 mvp;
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
    vec3 _79 = (mat3(instanceTransform.xyz, inputInstance1.xyz, inputInstance2.xyz) * vertexPosition) + inputInstance3.xyz;
    vec3 _215;
    do
    {
        float _86 = _79.y - inputInstance3.y;
        bool _91;
        if (sway > 0.0)
        {
            _91 = _86 <= 0.0;
        }
        else
        {
            _91 = true;
        }
        if (_91)
        {
            _215 = _79;
            break;
        }
        vec2 _96;
        _96 = vec2(0.0);
        vec2 _97;
        for (int _99 = 0; _99 < 8; _96 = _97, _99++)
        {
            float _110 = dot(windWaves[_99].xy, inputInstance3.xz) + windWaves[_99].z;
            float _112 = cos(_110);
            float _120;
            if (windWaves[_99].x > 0.0)
            {
                _120 = _112;
            }
            else
            {
                _120 = -_112;
            }
            _97 = _96 + (vec2(sin(_110), _120) * windWaves[_99].w);
        }
        vec3 _129;
        _129 = windBlow.xyz;
        for (int _132 = 0; _132 < 4; )
        {
            _129 = mix(_129, windHigher[_132].xyz, vec3(clamp((inputInstance3.y - windSpans[_132].x) * windSpans[_132].y, 0.0, 1.0)));
            _132++;
            continue;
        }
        vec2 _149 = clamp(_96, vec2(-1.0), vec2(1.0)) * _129.z;
        vec2 _161 = (_129.xy * (1.0 + _149.x)) + (vec2(-_129.y, _129.x) * (_149.y * 0.3499999940395355224609375));
        float _171 = ((windBlow.w * (1.2999999523162841796875 + (0.4000000059604644775390625 * min(sway, 5.0)))) - (0.20000000298023223876953125 * _86)) + dot(inputInstance3.xz, vec2(1.7000000476837158203125, 2.2999999523162841796875));
        vec2 _195 = ((_161 * ((1.0 + (0.300000011920928955078125 * sin(_171))) + (0.0599999986588954925537109375 * sin((windBlow.w * 8.0) + dot(_79, vec3(5.099999904632568359375, 3.7000000476837158203125, 4.30000019073486328125)))))) + (vec2(-_161.y, _161.x) * (0.20000000298023223876953125 * sin((_171 * 0.730000019073486328125) + 1.2999999523162841796875)))) * (((0.00999999977648258209228515625 * sway) * _86) * _86);
        float _197 = _86 * _86;
        vec2 _202 = _195 * inversesqrt(1.0 + ((dot(_195, _195) / _197) * 2.5));
        _215 = vec3(_79.x + _202.x, inputInstance3.y + sqrt(max(_197 - dot(_202, _202), 0.0)), _79.z + _202.y);
        break;
    } while(false);
    gl_Position = mvp * vec4(_215, 1.0);
}
