// Made from moved_mesh.vert.hlsl by tools/build_shaders.py; edit that file instead. 27eb5400b3034438
uniform mat4 mvp;
uniform mat4 mvpBefore;

layout(location = 0) in vec3 vertexPosition;
out vec3 pass_TEXCOORD0;
out vec3 pass_TEXCOORD1;

void main()
{
    vec4 _28 = vec4(vertexPosition, 1.0);
    vec4 _31 = mvp * _28;
    pass_TEXCOORD0 = _31.xyw;
    pass_TEXCOORD1 = (mvpBefore * _28).xyw;
    gl_Position = _31;
}
