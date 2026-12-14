// Made from video.frag.hlsl by tools/build_shaders.py; edit that file instead. c933ca0cd648f9e7
uniform sampler2D texture0;
uniform sampler2D texture1;
uniform sampler2D texture2;

in vec2 pass_TEXCOORD0;
in vec4 pass_TEXCOORD1;
layout(location = 0) out vec4 finalColor;

void main()
{
    float _46 = (texture(texture0, pass_TEXCOORD0).x - 0.062745101749897003173828125) * 1.16437995433807373046875;
    float _52 = texture(texture1, pass_TEXCOORD0).x - 0.5;
    float _58 = texture(texture2, pass_TEXCOORD0).x - 0.5;
    finalColor = vec4(clamp(vec3(_46 + (1.5960299968719482421875 * _58), (_46 - (0.39175999164581298828125 * _52)) - (0.812969982624053955078125 * _58), _46 + (2.01723003387451171875 * _52)), vec3(0.0), vec3(1.0)), 1.0) * pass_TEXCOORD1;
}
