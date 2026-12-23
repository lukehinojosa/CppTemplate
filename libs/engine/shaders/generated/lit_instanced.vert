// Made from lit_instanced.vert.hlsl by tools/build_shaders.py; edit that file instead. 81be7c90be829e90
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
centroid out vec4 pass_TEXCOORD2;
centroid out vec3 pass_TEXCOORD3;
out vec4 pass_TEXCOORD4;
out vec2 pass_TEXCOORD5;

void main()
{
    mat3 _96 = mat3(instanceTransform.xyz, inputInstance1.xyz, inputInstance2.xyz);
    vec3 _103 = (_96 * vertexPosition) + inputInstance3.xyz;
    vec3 _246;
    do
    {
        float _114 = _103.y - inputInstance3.y;
        bool _119;
        if (sway > 0.0)
        {
            _119 = _114 <= 0.0;
        }
        else
        {
            _119 = true;
        }
        if (_119)
        {
            _246 = _103;
            break;
        }
        vec3 _122 = inputInstance3.xyz + matModel[3u].xyz;
        vec2 _123 = _122.xz;
        vec2 _125;
        _125 = vec2(0.0);
        vec2 _126;
        for (int _128 = 0; _128 < 8; _125 = _126, _128++)
        {
            float _139 = dot(windWaves[_128].xy, _123) + windWaves[_128].z;
            float _141 = cos(_139);
            float _149;
            if (windWaves[_128].x > 0.0)
            {
                _149 = _141;
            }
            else
            {
                _149 = -_141;
            }
            _126 = _125 + (vec2(sin(_139), _149) * windWaves[_128].w);
        }
        vec3 _158;
        _158 = windBlow.xyz;
        for (int _161 = 0; _161 < 4; )
        {
            _158 = mix(_158, windHigher[_161].xyz, vec3(clamp((_122.y - windSpans[_161].x) * windSpans[_161].y, 0.0, 1.0)));
            _161++;
            continue;
        }
        vec2 _179 = clamp(_125, vec2(-1.0), vec2(1.0)) * _158.z;
        vec2 _191 = (_158.xy * (1.0 + _179.x)) + (vec2(-_158.y, _158.x) * (_179.y * 0.3499999940395355224609375));
        float _202 = ((windBlow.w * (1.2999999523162841796875 + (0.4000000059604644775390625 * min(sway, 5.0)))) - (0.20000000298023223876953125 * _114)) + dot(inputInstance3.xz, vec2(1.7000000476837158203125, 2.2999999523162841796875));
        vec2 _226 = ((_191 * ((1.0 + (0.300000011920928955078125 * sin(_202))) + (0.0599999986588954925537109375 * sin((windBlow.w * 8.0) + dot(_103, vec3(5.099999904632568359375, 3.7000000476837158203125, 4.30000019073486328125)))))) + (vec2(-_191.y, _191.x) * (0.20000000298023223876953125 * sin((_202 * 0.730000019073486328125) + 1.2999999523162841796875)))) * (((0.00999999977648258209228515625 * sway) * _114) * _114);
        float _228 = _114 * _114;
        vec2 _233 = _226 * inversesqrt(1.0 + ((dot(_226, _226) / _228) * 2.5));
        _246 = vec3(_103.x + _233.x, inputInstance3.y + sqrt(max(_228 - dot(_233, _233), 0.0)), _103.z + _233.y);
        break;
    } while(false);
    vec4 _250 = vec4(_246, 1.0);
    vec4 _252 = matModel * _250;
    pass_TEXCOORD0 = _252.xyz;
    pass_TEXCOORD1 = vertexTexCoord;
    pass_TEXCOORD2 = vec4(vertexColor.xyz * vec3(instanceTransform.w, inputInstance1.w, inputInstance2.w), vertexColor.w);
    pass_TEXCOORD3 = normalize(mat3(matModel[0].xyz, matModel[1].xyz, matModel[2].xyz) * (_96 * (vertexNormal / vec3(dot(instanceTransform.xyz, instanceTransform.xyz), dot(inputInstance1.xyz, inputInstance1.xyz), dot(inputInstance2.xyz, inputInstance2.xyz))))) * length(vertexNormal);
    pass_TEXCOORD4 = lightViewProj * _252;
    pass_TEXCOORD5 = vertexTexCoord2;
    gl_Position = mvp * _250;
}
