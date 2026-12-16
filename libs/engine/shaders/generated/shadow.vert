// Made from shadow.vert.hlsl by tools/build_shaders.py; edit that file instead. 756223feee215c55
uniform mat4 mvp;

layout(location = 0) in vec3 vertexPosition;

void main()
{
    gl_Position = mvp * vec4(vertexPosition, 1.0);
}
