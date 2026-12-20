// Made from cloud_puffs_shown.vert.hlsl by tools/build_shaders.py; edit that file instead. f09491e8d79d7592
uniform mat4 matView;
uniform mat4 matProjection;
uniform float puffsDepth;

layout(location = 0) in vec3 vertexPosition;
out vec3 pass_TEXCOORD0;

void main()
{
    vec4 _43 = matProjection * vec4(mat3(matView[0].xyz, matView[1].xyz, matView[2].xyz) * vertexPosition, 1.0);
    float _44 = _43.w;
    pass_TEXCOORD0 = vertexPosition;
    gl_Position = vec4(_43.xy, _44 * puffsDepth, _44);
}
