// Made from lit_instanced.vert.hlsl by tools/build_shaders.py; edit that file instead. 15b9f6e81aa68be8
uniform mat4 mvp;
uniform mat4 matModel;
uniform mat4 lightViewProj;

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
    mat3 _55 = mat3(instanceTransform.xyz, inputInstance1.xyz, inputInstance2.xyz);
    vec4 _66 = vec4((_55 * vertexPosition) + inputInstance3.xyz, 1.0);
    vec4 _69 = matModel * _66;
    pass_TEXCOORD0 = _69.xyz;
    pass_TEXCOORD1 = vertexTexCoord;
    pass_TEXCOORD2 = vec4(vertexColor.xyz * vec3(instanceTransform.w, inputInstance1.w, inputInstance2.w), vertexColor.w);
    pass_TEXCOORD3 = normalize(mat3(matModel[0].xyz, matModel[1].xyz, matModel[2].xyz) * (_55 * (vertexNormal / vec3(dot(instanceTransform.xyz, instanceTransform.xyz), dot(inputInstance1.xyz, inputInstance1.xyz), dot(inputInstance2.xyz, inputInstance2.xyz))))) * length(vertexNormal);
    pass_TEXCOORD4 = lightViewProj * _69;
    pass_TEXCOORD5 = vertexTexCoord2;
    gl_Position = mvp * _66;
}
