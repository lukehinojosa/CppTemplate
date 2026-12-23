// Made from moved_mesh_animated.vert.hlsl by tools/build_shaders.py; edit that file instead. a4e1b0643dcaf44d
uniform mat4 mvp;
uniform mat4 mvpBefore;
uniform vec4 boneRows[216];
uniform vec4 boneRowsBefore[216];

layout(location = 0) in vec3 vertexPosition;
layout(location = 7) in vec4 vertexBoneIndices;
layout(location = 8) in vec4 vertexBoneWeights;
out vec3 pass_TEXCOORD0;
out vec3 pass_TEXCOORD1;

void main()
{
    mat3x4 _45 = mat3x4(vec4(1.0, 0.0, 0.0, 0.0), vec4(0.0, 1.0, 0.0, 0.0), vec4(0.0, 0.0, 1.0, 0.0)) * (1.0 - dot(vertexBoneWeights, vec4(1.0)));
    int _48 = int(vertexBoneIndices.x) * 3;
    int _51 = _48 + 1;
    int _54 = _48 + 2;
    mat3x4 _59 = mat3x4(boneRows[_48], boneRows[_51], boneRows[_54]) * vertexBoneWeights.x;
    vec4 _60 = _45[0];
    vec4 _63 = _45[1];
    vec4 _66 = _45[2];
    int _71 = int(vertexBoneIndices.y) * 3;
    int _74 = _71 + 1;
    int _77 = _71 + 2;
    mat3x4 _82 = mat3x4(boneRows[_71], boneRows[_74], boneRows[_77]) * vertexBoneWeights.y;
    int _91 = int(vertexBoneIndices.z) * 3;
    int _94 = _91 + 1;
    int _97 = _91 + 2;
    mat3x4 _102 = mat3x4(boneRows[_91], boneRows[_94], boneRows[_97]) * vertexBoneWeights.z;
    int _111 = int(vertexBoneIndices.w) * 3;
    int _114 = _111 + 1;
    int _117 = _111 + 2;
    mat3x4 _122 = mat3x4(boneRows[_111], boneRows[_114], boneRows[_117]) * vertexBoneWeights.w;
    mat3x4 _137 = mat3x4(boneRowsBefore[_48], boneRowsBefore[_51], boneRowsBefore[_54]) * vertexBoneWeights.x;
    mat3x4 _151 = mat3x4(boneRowsBefore[_71], boneRowsBefore[_74], boneRowsBefore[_77]) * vertexBoneWeights.y;
    mat3x4 _165 = mat3x4(boneRowsBefore[_91], boneRowsBefore[_94], boneRowsBefore[_97]) * vertexBoneWeights.z;
    mat3x4 _179 = mat3x4(boneRowsBefore[_111], boneRowsBefore[_114], boneRowsBefore[_117]) * vertexBoneWeights.w;
    vec4 _190 = vec4(vertexPosition, 1.0);
    vec4 _198 = mvp * vec4(_190 * mat3x4((((_60 + _59[0]) + _82[0]) + _102[0]) + _122[0], (((_63 + _59[1]) + _82[1]) + _102[1]) + _122[1], (((_66 + _59[2]) + _82[2]) + _102[2]) + _122[2]), 1.0);
    pass_TEXCOORD0 = _198.xyw;
    pass_TEXCOORD1 = (mvpBefore * vec4(_190 * mat3x4((((_60 + _137[0]) + _151[0]) + _165[0]) + _179[0], (((_63 + _137[1]) + _151[1]) + _165[1]) + _179[1], (((_66 + _137[2]) + _151[2]) + _165[2]) + _179[2]), 1.0)).xyw;
    gl_Position = _198;
}
