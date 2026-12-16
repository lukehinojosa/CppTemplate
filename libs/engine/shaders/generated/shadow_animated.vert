// Made from shadow_animated.vert.hlsl by tools/build_shaders.py; edit that file instead. 247e72bbd7b123b7
uniform mat4 mvp;
uniform vec4 boneRows[216];

layout(location = 0) in vec3 vertexPosition;
layout(location = 7) in vec4 vertexBoneIndices;
layout(location = 8) in vec4 vertexBoneWeights;

void main()
{
    mat3x4 _42 = mat3x4(vec4(1.0, 0.0, 0.0, 0.0), vec4(0.0, 1.0, 0.0, 0.0), vec4(0.0, 0.0, 1.0, 0.0)) * (1.0 - dot(vertexBoneWeights, vec4(1.0)));
    int _45 = int(vertexBoneIndices.x) * 3;
    mat3x4 _56 = mat3x4(boneRows[_45], boneRows[_45 + 1], boneRows[_45 + 2]) * vertexBoneWeights.x;
    int _68 = int(vertexBoneIndices.y) * 3;
    mat3x4 _79 = mat3x4(boneRows[_68], boneRows[_68 + 1], boneRows[_68 + 2]) * vertexBoneWeights.y;
    int _88 = int(vertexBoneIndices.z) * 3;
    mat3x4 _99 = mat3x4(boneRows[_88], boneRows[_88 + 1], boneRows[_88 + 2]) * vertexBoneWeights.z;
    int _108 = int(vertexBoneIndices.w) * 3;
    mat3x4 _119 = mat3x4(boneRows[_108], boneRows[_108 + 1], boneRows[_108 + 2]) * vertexBoneWeights.w;
    gl_Position = mvp * vec4(vec4(vertexPosition, 1.0) * mat3x4((((_42[0] + _56[0]) + _79[0]) + _99[0]) + _119[0], (((_42[1] + _56[1]) + _79[1]) + _99[1]) + _119[1], (((_42[2] + _56[2]) + _79[2]) + _99[2]) + _119[2]), 1.0);
}
