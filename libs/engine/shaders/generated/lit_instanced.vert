// Made from lit_instanced.vert.hlsl by tools/build_shaders.py; edit that file instead. c2c31919b6b937d0
uniform mat4 mvp;
uniform mat4 matModel;
uniform mat4 lightViewProj;
uniform vec4 windWaves[8];
uniform vec4 windBlow;
uniform float sway;

layout(location = 0) in vec3 vertexPosition;
layout(location = 1) in vec2 vertexTexCoord;
layout(location = 2) in vec3 vertexNormal;
layout(location = 3) in vec4 vertexColor;
layout(location = 5) in vec2 vertexTexCoord2;
layout(location = 9) in vec4 instanceTransform;
layout(location = 10) in vec4 inputInstance1;
layout(location = 11) in vec4 inputInstance2;
layout(location = 12) in vec4 inputInstance3;
out vec3 pass_TEXCOORD0;
out vec2 pass_TEXCOORD1;
out vec4 pass_TEXCOORD2;
out vec3 pass_TEXCOORD3;
out vec4 pass_TEXCOORD4;
out vec2 pass_TEXCOORD5;

void main()
{
    mat3 _91 = mat3(instanceTransform.xyz, inputInstance1.xyz, inputInstance2.xyz);
    vec3 _98 = (_91 * vertexPosition) + inputInstance3.xyz;
    vec3 _217;
    do
    {
        float _105 = _98.y - inputInstance3.y;
        bool _110;
        if (sway > 0.0)
        {
            _110 = _105 <= 0.0;
        }
        else
        {
            _110 = true;
        }
        if (_110)
        {
            _217 = _98;
            break;
        }
        vec2 _115;
        _115 = vec2(0.0);
        vec2 _116;
        for (int _118 = 0; _118 < 8; _115 = _116, _118++)
        {
            float _129 = dot(windWaves[_118].xy, inputInstance3.xz) + windWaves[_118].z;
            float _131 = cos(_129);
            float _139;
            if (windWaves[_118].x > 0.0)
            {
                _139 = _131;
            }
            else
            {
                _139 = -_131;
            }
            _116 = _115 + (vec2(sin(_129), _139) * windWaves[_118].w);
        }
        vec2 _148 = clamp(_115, vec2(-1.0), vec2(1.0)) * windBlow.z;
        vec2 _163 = (windBlow.xy * (1.0 + _148.x)) + (vec2(-windBlow.y, windBlow.x) * (_148.y * 0.3499999940395355224609375));
        float _173 = ((windBlow.w * (1.2999999523162841796875 + (0.4000000059604644775390625 * min(sway, 5.0)))) - (0.20000000298023223876953125 * _105)) + dot(inputInstance3.xz, vec2(1.7000000476837158203125, 2.2999999523162841796875));
        vec2 _197 = ((_163 * ((1.0 + (0.300000011920928955078125 * sin(_173))) + (0.0599999986588954925537109375 * sin((windBlow.w * 8.0) + dot(_98, vec3(5.099999904632568359375, 3.7000000476837158203125, 4.30000019073486328125)))))) + (vec2(-_163.y, _163.x) * (0.20000000298023223876953125 * sin((_173 * 0.730000019073486328125) + 1.2999999523162841796875)))) * (((0.00999999977648258209228515625 * sway) * _105) * _105);
        float _199 = _105 * _105;
        vec2 _204 = _197 * inversesqrt(1.0 + ((dot(_197, _197) / _199) * 2.5));
        _217 = vec3(_98.x + _204.x, inputInstance3.y + sqrt(max(_199 - dot(_204, _204), 0.0)), _98.z + _204.y);
        break;
    } while(false);
    vec4 _221 = vec4(_217, 1.0);
    vec4 _224 = matModel * _221;
    pass_TEXCOORD0 = _224.xyz;
    pass_TEXCOORD1 = vertexTexCoord;
    pass_TEXCOORD2 = vec4(vertexColor.xyz * vec3(instanceTransform.w, inputInstance1.w, inputInstance2.w), vertexColor.w);
    pass_TEXCOORD3 = normalize(mat3(matModel[0].xyz, matModel[1].xyz, matModel[2].xyz) * (_91 * (vertexNormal / vec3(dot(instanceTransform.xyz, instanceTransform.xyz), dot(inputInstance1.xyz, inputInstance1.xyz), dot(inputInstance2.xyz, inputInstance2.xyz))))) * length(vertexNormal);
    pass_TEXCOORD4 = lightViewProj * _224;
    pass_TEXCOORD5 = vertexTexCoord2;
    gl_Position = mvp * _221;
}
