// Made from lit_animated.vert.hlsl by tools/build_shaders.py; edit that file instead. bb970d55fa32b846
uniform mat4 mvp;
uniform mat4 matModel;
uniform mat4 matNormal;
uniform mat4 lightViewProj;
uniform vec4 boneRows[216];

layout(location = 0) in vec3 vertexPosition;
layout(location = 1) in vec2 vertexTexCoord;
layout(location = 2) in vec3 vertexNormal;
layout(location = 3) in vec4 vertexColor;
layout(location = 7) in vec4 vertexBoneIndices;
layout(location = 8) in vec4 vertexBoneWeights;
out vec3 pass_TEXCOORD0;
out vec2 pass_TEXCOORD1;
out vec4 pass_TEXCOORD2;
out vec3 pass_TEXCOORD3;
out vec4 pass_TEXCOORD4;

void main()
{
    mat3x4 _60 = mat3x4(vec4(1.0, 0.0, 0.0, 0.0), vec4(0.0, 1.0, 0.0, 0.0), vec4(0.0, 0.0, 1.0, 0.0)) * (1.0 - dot(vertexBoneWeights, vec4(1.0)));
    int _63 = int(vertexBoneIndices.x) * 3;
    mat3x4 _74 = mat3x4(boneRows[_63], boneRows[_63 + 1], boneRows[_63 + 2]) * vertexBoneWeights.x;
    int _86 = int(vertexBoneIndices.y) * 3;
    mat3x4 _97 = mat3x4(boneRows[_86], boneRows[_86 + 1], boneRows[_86 + 2]) * vertexBoneWeights.y;
    int _106 = int(vertexBoneIndices.z) * 3;
    mat3x4 _117 = mat3x4(boneRows[_106], boneRows[_106 + 1], boneRows[_106 + 2]) * vertexBoneWeights.z;
    int _126 = int(vertexBoneIndices.w) * 3;
    mat3x4 _137 = mat3x4(boneRows[_126], boneRows[_126 + 1], boneRows[_126 + 2]) * vertexBoneWeights.w;
    vec4 _139 = (((_60[0] + _74[0]) + _97[0]) + _117[0]) + _137[0];
    vec4 _141 = (((_60[1] + _74[1]) + _97[1]) + _117[1]) + _137[1];
    vec4 _143 = (((_60[2] + _74[2]) + _97[2]) + _117[2]) + _137[2];
    vec4 _153 = vec4(vec4(vertexPosition, 1.0) * mat3x4(_139, _141, _143), 1.0);
    vec4 _156 = matModel * _153;
    pass_TEXCOORD0 = _156.xyz;
    pass_TEXCOORD1 = vertexTexCoord;
    pass_TEXCOORD2 = vertexColor;
    pass_TEXCOORD3 = normalize((matNormal * vec4(vertexNormal * mat3(_139.xyz, _141.xyz, _143.xyz), 0.0)).xyz) * length(vertexNormal);
    pass_TEXCOORD4 = lightViewProj * _156;
    gl_Position = mvp * _153;
}
