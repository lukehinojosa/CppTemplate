// Made from lit_instanced.vert.hlsl by tools/build_shaders.py; edit that file instead. 616ee7cec3002704
uniform mat4 mvp;
uniform mat4 matModel;
uniform mat4 lightViewProj;
uniform vec4 windWaves[8];
uniform vec4 windBlow;
uniform vec4 windHigher[4];
uniform vec4 windSpans[4];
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
    mat3 _95 = mat3(instanceTransform.xyz, inputInstance1.xyz, inputInstance2.xyz);
    vec3 _102 = (_95 * vertexPosition) + inputInstance3.xyz;
    vec3 _238;
    do
    {
        float _109 = _102.y - inputInstance3.y;
        bool _114;
        if (sway > 0.0)
        {
            _114 = _109 <= 0.0;
        }
        else
        {
            _114 = true;
        }
        if (_114)
        {
            _238 = _102;
            break;
        }
        vec2 _119;
        _119 = vec2(0.0);
        vec2 _120;
        for (int _122 = 0; _122 < 8; _119 = _120, _122++)
        {
            float _133 = dot(windWaves[_122].xy, inputInstance3.xz) + windWaves[_122].z;
            float _135 = cos(_133);
            float _143;
            if (windWaves[_122].x > 0.0)
            {
                _143 = _135;
            }
            else
            {
                _143 = -_135;
            }
            _120 = _119 + (vec2(sin(_133), _143) * windWaves[_122].w);
        }
        vec3 _152;
        _152 = windBlow.xyz;
        for (int _155 = 0; _155 < 4; )
        {
            _152 = mix(_152, windHigher[_155].xyz, vec3(clamp((inputInstance3.y - windSpans[_155].x) * windSpans[_155].y, 0.0, 1.0)));
            _155++;
            continue;
        }
        vec2 _172 = clamp(_119, vec2(-1.0), vec2(1.0)) * _152.z;
        vec2 _184 = (_152.xy * (1.0 + _172.x)) + (vec2(-_152.y, _152.x) * (_172.y * 0.3499999940395355224609375));
        float _194 = ((windBlow.w * (1.2999999523162841796875 + (0.4000000059604644775390625 * min(sway, 5.0)))) - (0.20000000298023223876953125 * _109)) + dot(inputInstance3.xz, vec2(1.7000000476837158203125, 2.2999999523162841796875));
        vec2 _218 = ((_184 * ((1.0 + (0.300000011920928955078125 * sin(_194))) + (0.0599999986588954925537109375 * sin((windBlow.w * 8.0) + dot(_102, vec3(5.099999904632568359375, 3.7000000476837158203125, 4.30000019073486328125)))))) + (vec2(-_184.y, _184.x) * (0.20000000298023223876953125 * sin((_194 * 0.730000019073486328125) + 1.2999999523162841796875)))) * (((0.00999999977648258209228515625 * sway) * _109) * _109);
        float _220 = _109 * _109;
        vec2 _225 = _218 * inversesqrt(1.0 + ((dot(_218, _218) / _220) * 2.5));
        _238 = vec3(_102.x + _225.x, inputInstance3.y + sqrt(max(_220 - dot(_225, _225), 0.0)), _102.z + _225.y);
        break;
    } while(false);
    vec4 _242 = vec4(_238, 1.0);
    vec4 _245 = matModel * _242;
    pass_TEXCOORD0 = _245.xyz;
    pass_TEXCOORD1 = vertexTexCoord;
    pass_TEXCOORD2 = vec4(vertexColor.xyz * vec3(instanceTransform.w, inputInstance1.w, inputInstance2.w), vertexColor.w);
    pass_TEXCOORD3 = normalize(mat3(matModel[0].xyz, matModel[1].xyz, matModel[2].xyz) * (_95 * (vertexNormal / vec3(dot(instanceTransform.xyz, instanceTransform.xyz), dot(inputInstance1.xyz, inputInstance1.xyz), dot(inputInstance2.xyz, inputInstance2.xyz))))) * length(vertexNormal);
    pass_TEXCOORD4 = lightViewProj * _245;
    pass_TEXCOORD5 = vertexTexCoord2;
    gl_Position = mvp * _242;
}
