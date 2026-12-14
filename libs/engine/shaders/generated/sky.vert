// Made from sky.vert.hlsl by tools/build_shaders.py; edit that file instead. 455e6aa380c747bc
uniform mat4 matView;
uniform mat4 matProjection;

layout(location = 0) in vec3 vertexPosition;
out vec3 pass_TEXCOORD0;

void main()
{
    pass_TEXCOORD0 = vertexPosition;
    gl_Position = (matProjection * vec4(mat3(matView[0].xyz, matView[1].xyz, matView[2].xyz) * vertexPosition, 1.0)).xyww;
}
