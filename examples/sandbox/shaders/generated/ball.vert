// Made from ball.vert.hlsl by tools/build_shaders.py; edit that file instead. 790f837b3dcff576
uniform mat4 mvp;

layout(location = 0) in vec3 vertexPosition;
layout(location = 2) in vec3 vertexNormal;
layout(location = 9) in vec4 instanceTransform;
layout(location = 10) in vec4 inputInstance1;
layout(location = 11) in vec4 inputInstance2;
layout(location = 12) in vec4 inputInstance3;
out vec3 pass_TEXCOORD0;
out float pass_TEXCOORD1;

void main()
{
    vec4 _42 = mat4(instanceTransform, inputInstance1, inputInstance2, inputInstance3) * vec4(vertexPosition, 1.0);
    pass_TEXCOORD0 = mat3(instanceTransform.xyz, inputInstance1.xyz, inputInstance2.xyz) * vertexNormal;
    pass_TEXCOORD1 = _42.y;
    gl_Position = mvp * _42;
}
