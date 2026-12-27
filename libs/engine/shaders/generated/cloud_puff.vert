// Made from cloud_puff.vert.hlsl by tools/build_shaders.py; edit that file instead. a996f66f47ed927f
uniform mat4 puffToClip;
uniform vec4 cloudSpans[4];
uniform vec4 cloudMaps[4];
uniform vec4 cloudShapes[4];
uniform vec4 cloudSuns[32];
uniform vec4 cloudWays;
uniform vec4 cloudMoreWays;
uniform vec4 cloudWeather[6];
uniform vec4 cloudPainted[32];
uniform int cloudPaintedCount;
uniform vec4 cloudTowers;
uniform vec4 cloudTowersAt;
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
out vec4 pass_TEXCOORD6;
out vec3 pass_TEXCOORD7;

void main()
{
    vec3 _117 = vertexPosition * 0.001000000047497451305389404296875;
    float _118 = length(_117);
    float _119 = max(_118, 9.9999997473787516355514526367188e-05);
    vec3 _121 = _117 / vec3(_119);
    float _124 = dot(_121, sunDirection);
    float _127 = _117.y;
    float _128 = cloudHeight + _127;
    float _129 = _118 * 1000.0;
    float _134 = eye.y + ((_128 - cloudHeight) * 1000.0);
    vec3 _178;
    if (airHides.y > 0.0)
    {
        float _150 = max((eye.y - airFloor) * airThinning, -4.0);
        float _153 = max((_134 - airFloor) * airThinning, -4.0);
        float _154 = _153 - _150;
        float _168;
        if (abs(_154) > 0.001000000047497451305389404296875)
        {
            _168 = (exp(-_150) - exp(-_153)) / _154;
        }
        else
        {
            _168 = exp(-_150);
        }
        _178 = exp((-airHides) * (_129 * _168));
    }
    else
    {
        _178 = vec3(exp((-cloudHaze) * _118));
    }
    vec3 _214;
    if (fogThickness > 0.0)
    {
        float _192 = max((eye.y - fogFloor) * fogThinning, -4.0);
        float _195 = max((_134 - fogFloor) * fogThinning, -4.0);
        float _196 = _195 - _192;
        float _210;
        if (abs(_196) > 0.001000000047497451305389404296875)
        {
            _210 = (exp(-_192) - exp(-_195)) / _196;
        }
        else
        {
            _210 = exp(-_192);
        }
        _214 = _178 * exp(((-fogThickness) * _129) * _210);
    }
    else
    {
        _214 = _178;
    }
    float _215 = min(_124, 0.99940001964569091796875);
    float _254 = cloudRadius + cloudHeight;
    float _261 = clamp(((_254 * sunDirection.y) + (_118 * _124)) / _254, -1.0, 1.0);
    float _270 = (((float(int(sign(_261))) * pow(abs(_261), 0.3333333432674407958984375)) * 0.5) + 0.5) * 7.0;
    int _272 = min(int(_270), 6);
    int _274 = (puffLayer * 8) + _272;
    vec2 _309 = _117.xz;
    bool _310 = puffLayer < 2;
    vec4 _318;
    if (_310)
    {
        _318 = cloudWays;
    }
    else
    {
        _318 = cloudMoreWays;
    }
    bool _320 = (puffLayer - 2 * (puffLayer / 2)) == 0;
    vec2 _326;
    if (_320)
    {
        _326 = _318.xy;
    }
    else
    {
        _326 = _318.zw;
    }
    vec3 _342 = vec3(dot(_309, _326) * cloudMaps[puffLayer].w, dot(_309, vec2(-_326.y, _326.x)), _128 - cloudSpans[puffLayer].x) * cloudShapes[puffLayer].w;
    vec4 _361;
    if (_310)
    {
        _361 = cloudWays;
    }
    else
    {
        _361 = cloudMoreWays;
    }
    vec2 _367;
    if (_320)
    {
        _367 = _361.xy;
    }
    else
    {
        _367 = _361.zw;
    }
    vec3 _381 = vec3(vec2(dot(sunDirection.xz, _367) * cloudMaps[puffLayer].w, dot(sunDirection.xz, vec2(-_367.y, _367.x))) * 0.0900000035762786865234375, sunDirection.y * 0.0900000035762786865234375) * cloudShapes[puffLayer].w;
    vec4 _394 = puffToClip * vec4(vertexPosition, 1.0);
    float _395 = _394.w;
    pass_TEXCOORD0 = vertexTexCoord;
    pass_TEXCOORD1 = _117;
    pass_TEXCOORD2 = vertexNormal;
    pass_TEXCOORD3 = vec3((0.00043010161607526242733001708984375 / pow(max(1.9892292022705078125 - (1.98919999599456787109375 * _215), 9.9999997473787516355514526367188e-05), 1.5)) + ((0.02566655538976192474365234375 / pow(max(1.3525984287261962890625 - (1.18760001659393310546875 * _215), 9.9999997473787516355514526367188e-05), 1.5)) * (0.0608999989926815032958984375 + ((1.6521999835968017578125 * _215) * _215))), (0.102192811667919158935546875 / pow(max(1.31337606906890869140625 - (1.1196000576019287109375 * _215), 9.9999997473787516355514526367188e-05), 1.5)) + (0.01720956526696681976318359375 / pow(max(1.05973136425018310546875 - ((-0.488799989223480224609375) * _215), 9.9999997473787516355514526367188e-05), 1.5)), 0.0291106365621089935302734375 / pow(max(1.01157772541046142578125 - (0.215200006961822509765625 * _215), 9.9999997473787516355514526367188e-05), 1.5));
    pass_TEXCOORD4 = vec4(mix(cloudSuns[_274].xyz, cloudSuns[_274 + 1].xyz, vec3(_270 - float(_272))) * _214, mix(1.14999997615814208984375, 0.319999992847442626953125, clamp(0.5 + (dot(_121, sunDirection * vec3(0.4000000059604644775390625, 1.0, 0.4000000059604644775390625)) * (-2.5)), 0.0, 1.0)));
    pass_TEXCOORD5 = vec4(_214, (cloudSpans[puffLayer].w * clamp(2.0 - (_118 * 0.125), 0.0, 1.0)) * 0.699999988079071044921875);
    pass_TEXCOORD6 = vec4(cloudShapes[puffLayer].xyz + vec3(dot(_342, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_342, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_342, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375))), _127 / _119);
    pass_TEXCOORD7 = (cloudShapes[puffLayer].xyz + vec3(dot(_381, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_381, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_381, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)))) - cloudShapes[puffLayer].xyz;
    gl_Position = vec4(_394.xy, 0.5 * _395, _395);
}
