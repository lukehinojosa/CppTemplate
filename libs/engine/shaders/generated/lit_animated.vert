// Made from lit_animated.vert.hlsl by tools/build_shaders.py; edit that file instead. 13e11aefe2fcb2dc
uniform mat4 mvp;
uniform mat4 matModel;
uniform mat4 matNormal;
uniform mat4 lightViewProj;
uniform vec4 boneRows[216];

layout(location = 0) in vec3 vertexPosition;
layout(location = 1) in vec2 vertexTexCoord;
layout(location = 2) in vec3 vertexNormal;
layout(location = 3) in vec4 vertexColor;
layout(location = 5) in vec2 vertexTexCoord2;
layout(location = 7) in vec4 vertexBoneIndices;
layout(location = 8) in vec4 vertexBoneWeights;
out vec3 pass_TEXCOORD0;
out vec2 pass_TEXCOORD1;
centroid out vec4 pass_TEXCOORD2;
centroid out vec3 pass_TEXCOORD3;
out vec4 pass_TEXCOORD4;
out vec2 pass_TEXCOORD5;

void main()
{
    mat3x4 _63 = mat3x4(vec4(1.0, 0.0, 0.0, 0.0), vec4(0.0, 1.0, 0.0, 0.0), vec4(0.0, 0.0, 1.0, 0.0)) * (1.0 - dot(vertexBoneWeights, vec4(1.0)));
    int _66 = int(vertexBoneIndices.x) * 3;
    mat3x4 _77 = mat3x4(boneRows[_66], boneRows[_66 + 1], boneRows[_66 + 2]) * vertexBoneWeights.x;
    int _89 = int(vertexBoneIndices.y) * 3;
    mat3x4 _100 = mat3x4(boneRows[_89], boneRows[_89 + 1], boneRows[_89 + 2]) * vertexBoneWeights.y;
    int _109 = int(vertexBoneIndices.z) * 3;
    mat3x4 _120 = mat3x4(boneRows[_109], boneRows[_109 + 1], boneRows[_109 + 2]) * vertexBoneWeights.z;
    int _129 = int(vertexBoneIndices.w) * 3;
    mat3x4 _140 = mat3x4(boneRows[_129], boneRows[_129 + 1], boneRows[_129 + 2]) * vertexBoneWeights.w;
    vec4 _142 = (((_63[0] + _77[0]) + _100[0]) + _120[0]) + _140[0];
    vec4 _144 = (((_63[1] + _77[1]) + _100[1]) + _120[1]) + _140[1];
    vec4 _146 = (((_63[2] + _77[2]) + _100[2]) + _120[2]) + _140[2];
    vec4 _156 = vec4(vec4(vertexPosition, 1.0) * mat3x4(_142, _144, _146), 1.0);
    vec4 _159 = matModel * _156;
    pass_TEXCOORD0 = _159.xyz;
    pass_TEXCOORD1 = vertexTexCoord;
    pass_TEXCOORD2 = vertexColor;
    pass_TEXCOORD3 = normalize((matNormal * vec4(vertexNormal * mat3(_142.xyz, _144.xyz, _146.xyz), 0.0)).xyz) * length(vertexNormal);
    pass_TEXCOORD4 = lightViewProj * _159;
    pass_TEXCOORD5 = vertexTexCoord2;
    gl_Position = mvp * _156;
}
