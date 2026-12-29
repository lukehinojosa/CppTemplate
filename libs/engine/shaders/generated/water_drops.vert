// Made from water_drops.vert.hlsl by tools/build_shaders.py; edit that file instead. 044e77384f27e97d
const vec2 _57[6] = vec2[](vec2(-1.0, 1.0), vec2(-1.0), vec2(1.0, -1.0), vec2(-1.0, 1.0), vec2(1.0, -1.0), vec2(1.0));

uniform mat4 mvp;
uniform vec4 eye;
uniform vec3 middle;
uniform float pixel;

layout(location = 0) in vec4 vertexPosition;
layout(location = 1) in vec4 vertexTexCoord;
layout(location = 2) in vec3 vertexNormal;
out vec4 pass_TEXCOORD0;
out vec4 pass_TEXCOORD1;
out vec3 pass_TEXCOORD2;
out vec3 pass_TEXCOORD3;

void main()
{
    vec3 _73 = eye.xyz - (vertexPosition.xyz * eye.w);
    float _79;
    if (eye.w > 0.0)
    {
        _79 = length(_73);
    }
    else
    {
        _79 = 1.0;
    }
    vec3 _80 = normalize(_73);
    vec3 _84 = vertexTexCoord.xyz - (_80 * dot(vertexTexCoord.xyz, _80));
    float _85 = length(_84);
    vec3 _105;
    if (_85 > 0.0500000007450580596923828125)
    {
        _105 = _84 / vec3(_85);
    }
    else
    {
        vec3 _100;
        if (abs(_80.y) > 0.89999997615814208984375)
        {
            _100 = vec3(1.0, 0.0, 0.0);
        }
        else
        {
            _100 = vec3(_80.z, 0.0, -_80.x);
        }
        _105 = normalize(cross(_80, _100));
    }
    vec3 _106 = cross(_105, _80);
    bool _108 = vertexNormal.y > 0.5;
    float _114 = max(vertexPosition.w, (0.60000002384185791015625 * pixel) * _79);
    float _119;
    if (_108)
    {
        _119 = 0.0;
    }
    else
    {
        _119 = _85 * 0.0030000000260770320892333984375;
    }
    float _126 = clamp(1.0 - (vertexTexCoord.w / vertexNormal.x), 0.0, 1.0);
    float _143;
    if (_108)
    {
        _143 = _126 * sqrt(_126);
    }
    else
    {
        _143 = 1.0;
    }
    vec4 _152 = vec4(((vertexPosition.xyz + (_106 * (_57[uint(gl_VertexID)].x * _114))) + (_105 * (_57[uint(gl_VertexID)].y * (_114 + _119)))) + middle, ((vertexPosition.w / _114) * _143) * clamp((_79 - 0.119999997317790985107421875) * 5.0, 0.0, 1.0));
    pass_TEXCOORD0 = _152;
    pass_TEXCOORD1 = vec4(_57[uint(gl_VertexID)], vertexNormal.yz);
    pass_TEXCOORD2 = _106;
    pass_TEXCOORD3 = _105;
    gl_Position = mvp * vec4(_152.xyz - middle, 1.0);
}
