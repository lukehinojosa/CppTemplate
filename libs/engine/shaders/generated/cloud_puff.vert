// Made from cloud_puff.vert.hlsl by tools/build_shaders.py; edit that file instead. b7bea61379037d81
uniform mat4 puffToClip;
uniform vec4 cloudSpans[4];
uniform vec4 cloudMaps[4];
uniform vec4 cloudShapes[4];
uniform vec4 cloudSuns[32];
uniform vec4 cloudWays;
uniform vec4 cloudMoreWays;
uniform vec4 cloudWeather[6];
uniform vec3 cloudAbove;
uniform float cloudRadius;
uniform vec3 cloudBelow;
uniform float cloudHeight;
uniform vec3 cloudForward;
uniform int cloudCount;
uniform vec2 cloudToDepth;
uniform float cloudHaze;
uniform float cloudSeed;
uniform vec3 sunDirection;
uniform int puffLayer;
uniform vec3 fogColor;
uniform float fogThickness;
uniform vec3 fogSunColor;
uniform float fogThinning;
uniform vec3 fogGlow;
uniform float fogFloor;
uniform vec3 airHides;
uniform float airThinning;
uniform vec3 airEven;
uniform float airFloor;
uniform vec3 airForward;
uniform float airAhead;
uniform vec3 airAround;
uniform float airSpare;
uniform vec3 eye;
uniform float puffPad;

layout(location = 0) in vec3 vertexPosition;
layout(location = 1) in vec2 vertexTexCoord;
layout(location = 2) in vec3 vertexNormal;
out vec2 pass_TEXCOORD0;
out vec3 pass_TEXCOORD1;
out vec3 pass_TEXCOORD2;
out vec3 pass_TEXCOORD3;
out vec4 pass_TEXCOORD4;
out vec4 pass_TEXCOORD5;

void main()
{
    vec3 _102 = vertexPosition * 0.001000000047497451305389404296875;
    float _103 = length(_102);
    vec3 _106 = _102 / vec3(max(_103, 9.9999997473787516355514526367188e-05));
    float _109 = dot(_106, sunDirection);
    float _114 = _103 * 1000.0;
    float _119 = eye.y + (((cloudHeight + _102.y) - cloudHeight) * 1000.0);
    vec3 _163;
    if (airHides.y > 0.0)
    {
        float _135 = max((eye.y - airFloor) * airThinning, -4.0);
        float _138 = max((_119 - airFloor) * airThinning, -4.0);
        float _139 = _138 - _135;
        float _153;
        if (abs(_139) > 0.001000000047497451305389404296875)
        {
            _153 = (exp(-_135) - exp(-_138)) / _139;
        }
        else
        {
            _153 = exp(-_135);
        }
        _163 = exp((-airHides) * (_114 * _153));
    }
    else
    {
        _163 = vec3(exp((-cloudHaze) * _103));
    }
    vec3 _199;
    if (fogThickness > 0.0)
    {
        float _177 = max((eye.y - fogFloor) * fogThinning, -4.0);
        float _180 = max((_119 - fogFloor) * fogThinning, -4.0);
        float _181 = _180 - _177;
        float _195;
        if (abs(_181) > 0.001000000047497451305389404296875)
        {
            _195 = (exp(-_177) - exp(-_180)) / _181;
        }
        else
        {
            _195 = exp(-_177);
        }
        _199 = _163 * exp(((-fogThickness) * _114) * _195);
    }
    else
    {
        _199 = _163;
    }
    float _239 = cloudRadius + cloudHeight;
    float _246 = clamp(((_239 * sunDirection.y) + (_103 * _109)) / _239, -1.0, 1.0);
    float _255 = (((float(int(sign(_246))) * pow(abs(_246), 0.3333333432674407958984375)) * 0.5) + 0.5) * 7.0;
    int _257 = min(int(_255), 6);
    int _259 = (puffLayer * 8) + _257;
    vec4 _297 = puffToClip * vec4(vertexPosition, 1.0);
    float _298 = _297.w;
    pass_TEXCOORD0 = vertexTexCoord;
    pass_TEXCOORD1 = _102;
    pass_TEXCOORD2 = vertexNormal;
    pass_TEXCOORD3 = mix(vec3(0.074603877961635589599609375 / pow(max(1.0625 - ((-0.5) * _109), 9.9999997473787516355514526367188e-05), 1.5), 0.078431554138660430908203125 / pow(max(1.014400005340576171875 - ((-0.23999999463558197021484375) * _109), 9.9999997473787516355514526367188e-05), 1.5), 0.07929098606109619140625 / pow(max(1.00360000133514404296875 - ((-0.119999997317790985107421875) * _109), 9.9999997473787516355514526367188e-05), 1.5)), vec3(0.02864788472652435302734375 / pow(max(1.6400001049041748046875 - (1.60000002384185791015625 * _109), 9.9999997473787516355514526367188e-05), 1.5), 0.06684507429599761962890625 / pow(max(1.15999996662139892578125 - (0.800000011920928955078125 * _109), 9.9999997473787516355514526367188e-05), 1.5), 0.07639436423778533935546875 / pow(max(1.03999996185302734375 - (0.4000000059604644775390625 * _109), 9.9999997473787516355514526367188e-05), 1.5)), vec3(0.60000002384185791015625));
    pass_TEXCOORD4 = vec4(mix(cloudSuns[_259].xyz, cloudSuns[_259 + 1].xyz, vec3(_255 - float(_257))) * _199, mix(1.14999997615814208984375, 0.319999992847442626953125, clamp(0.5 + (dot(_106, sunDirection * vec3(0.4000000059604644775390625, 1.0, 0.4000000059604644775390625)) * (-2.5)), 0.0, 1.0)));
    pass_TEXCOORD5 = vec4(_199, (cloudSpans[puffLayer].w * clamp(2.0 - (_103 * 0.125), 0.0, 1.0)) * 0.699999988079071044921875);
    gl_Position = vec4(_297.xy, 0.5 * _298, _298);
}
