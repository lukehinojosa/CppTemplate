// Made from shadow_instanced.vert.hlsl by tools/build_shaders.py; edit that file instead. 63273e3c7082ea49
uniform mat4 mvp;

layout(location = 0) in vec3 vertexPosition;
layout(location = 9) in vec4 instanceTransform;
layout(location = 10) in vec4 inputInstance1;
layout(location = 11) in vec4 inputInstance2;
layout(location = 12) in vec4 inputInstance3;

void main()
{
    gl_Position = mvp * vec4((mat3(instanceTransform.xyz, inputInstance1.xyz, inputInstance2.xyz) * vertexPosition) + inputInstance3.xyz, 1.0);
}
