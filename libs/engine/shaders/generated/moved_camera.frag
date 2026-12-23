// Made from moved_camera.frag.hlsl by tools/build_shaders.py; edit that file instead. 7801411551c36bf7
uniform mat4 toEyeBefore;
uniform vec4 toDepth;
uniform vec4 toPlace;
uniform vec4 lensBefore;
uniform vec2 shift;
uniform vec2 whole;

uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _48 = textureLod(texture0, pass_TEXCOORD0, 0.0);
    float _49 = _48.x;
    vec2 _61 = (pass_TEXCOORD0 / whole) - shift;
    vec3 _70 = vec3((_61 * toPlace.xy) + toPlace.zw, -1.0);
    bool _71 = _49 >= 1.0;
    vec3 _76;
    if (_71)
    {
        _76 = _70;
    }
    else
    {
        _76 = _70 * (toDepth.x / (toDepth.y - _49));
    }
    vec4 _84 = toEyeBefore * vec4(_76, _71 ? 0.0 : 1.0);
    float _91 = _84.z;
    finalColor = vec4((((((_84.xy * lensBefore.xy) + (lensBefore.zw * _91)) / vec2(max(-_91, 9.9999997473787516355514526367188e-05))) * 0.5) + vec2(0.5)) - _61, 0.0, 1.0);
}
