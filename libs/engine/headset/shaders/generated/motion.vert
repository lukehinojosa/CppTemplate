// Made from motion.vert.hlsl by tools/build_shaders.py; edit that file instead. 46a3e8ddd6bf1197
out vec2 pass_TEXCOORD0;

void main()
{
    vec2 _27 = vec2(float((uint(gl_VertexID) << 1u) & 2u), float(uint(gl_VertexID) & 2u));
    pass_TEXCOORD0 = _27;
    gl_Position = vec4((_27 * 2.0) - vec2(1.0), 0.0, 1.0);
}
