// Made from water_inside.vert.hlsl by tools/build_shaders.py; edit that file instead. 121636bb115a66dc
uniform vec3 insideCorner;
uniform float spare0;
uniform vec3 insideRight;
uniform float spare1;
uniform vec3 insideUp;
uniform float spare2;

layout(location = 0) in vec4 vertexPosition;
out vec3 pass_TEXCOORD0;

void main()
{
    pass_TEXCOORD0 = (insideCorner + (insideRight * ((vertexPosition.x * 0.5) + 0.5))) + (insideUp * ((vertexPosition.y * 0.5) + 0.5));
    gl_Position = vec4(vertexPosition.xy, 0.999989986419677734375, 1.0);
}
