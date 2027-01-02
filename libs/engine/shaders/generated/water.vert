// Made from water.vert.hlsl by tools/build_shaders.py; edit that file instead. ee14d566e41219fa
uniform mat4 mvp;
uniform vec3 middle;
uniform float keepsOff;
uniform vec3 eye;
uniform float spare;

layout(location = 0) in vec4 vertexPosition;
layout(location = 1) in vec4 vertexTexCoord;
layout(location = 2) in vec3 vertexNormal;
layout(location = 3) in vec4 vertexColor;
out vec4 pass_TEXCOORD0;
out vec3 pass_TEXCOORD1;
out vec4 pass_TEXCOORD2;
out vec4 pass_TEXCOORD3;

void main()
{
    vec3 _47 = vertexPosition.xyz + middle;
    float _50 = _47.y;
    vec4 _52 = vec4(_47.x, _50, _47.z, vertexPosition.w);
    float _81;
    if (keepsOff > 0.0)
    {
        _81 = min((eye.y - keepsOff) - _50, 0.0);
    }
    else
    {
        float _80;
        if (keepsOff < 0.0)
        {
            _80 = max((eye.y - keepsOff) - _50, 0.0);
        }
        else
        {
            _80 = 0.0;
        }
        _81 = _80;
    }
    vec4 _90 = mvp * vec4(vertexPosition.x, vertexPosition.y + (_81 * (1.0 - smoothstep(0.60000002384185791015625, 1.39999997615814208984375, distance(_52.xz, eye.xz)))), vertexPosition.z, 1.0);
    _90.z = min(_90.z, _90.w);
    pass_TEXCOORD0 = _52;
    pass_TEXCOORD1 = vertexNormal;
    pass_TEXCOORD2 = vertexColor;
    pass_TEXCOORD3 = vertexTexCoord;
    gl_Position = _90;
}
