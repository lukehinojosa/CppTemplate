// Made from air_table.frag.hlsl by tools/build_shaders.py; edit that file instead. f04fd2737b7c2bdf
uniform float airRadius;
uniform float airTop;
uniform float airSunSize;
uniform float airForwards;
uniform float airHeight;
uniform float airSunUp;
uniform float airInside;
uniform float airShare;
uniform float airHorizon;
uniform float airPad0;
uniform float airPad6;
uniform float airPad7;

uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _82 = (pass_TEXCOORD0 * vec2(192.0, 128.0)) - vec2(0.5);
    float _83 = _82.y;
    bool _84 = _83 > 63.5;
    float _89;
    if (_84)
    {
        _89 = _83 - 64.0;
    }
    else
    {
        _89 = _83;
    }
    float _91 = clamp(_89 * 0.01587301678955554962158203125, 0.0, 1.0);
    float _107;
    if (_84)
    {
        _107 = airHorizon + ((_91 * _91) * (3.1415927410125732421875 - airHorizon));
    }
    else
    {
        float _97 = 1.0 - _91;
        _107 = airHorizon * (1.0 - (_97 * _97));
    }
    float _108 = cos(_107);
    float _111 = clamp(_82.x * 0.005235602147877216339111328125, 0.0, 1.0);
    float _127 = (_108 * airSunUp) + (sqrt(max(1.0 - (_108 * _108), 0.0) * max(1.0 - (airSunUp * airSunUp), 0.0)) * (1.0 - ((2.0 * _111) * _111)));
    float _132 = airRadius + airHeight;
    float _133 = _132 * _108;
    float _134 = 2.0 * airRadius;
    float _135 = airHeight + _134;
    float _136 = airHeight * _135;
    float _137 = _133 * _133;
    float _138 = _137 - _136;
    bool _143;
    if (_108 < 0.0)
    {
        _143 = _138 > 0.0;
    }
    else
    {
        _143 = false;
    }
    float _150;
    if (_143)
    {
        _150 = _136 / (sqrt(_138) - _133);
    }
    else
    {
        _150 = -1.0;
    }
    bool _154;
    if (_84)
    {
        _154 = _150 >= 0.0;
    }
    else
    {
        _154 = false;
    }
    float _167;
    if (_154)
    {
        _167 = _150;
    }
    else
    {
        _167 = sqrt(max(_137 - ((airHeight - airTop) * (_135 + airTop)), 0.0)) - _133;
    }
    float _170 = 0.0596831031143665313720703125 * (1.0 + (_127 * _127));
    float _173 = airForwards * airForwards;
    float _182 = (0.079577468335628509521484375 * (1.0 - _173)) / pow(max((1.0 + _173) - ((2.0 * airForwards) * _127), 9.9999997473787516355514526367188e-05), 1.5);
    vec3 _184;
    vec3 _189;
    _184 = vec3(1.0);
    _189 = vec3(0.0);
    float _187 = 0.0;
    int _191 = 0;
    for (; _191 < 32; )
    {
        float _196 = float(_191) + 1.0;
        float _188 = _167 * (0.0009765625 * (_196 * _196));
        float _199 = _187 + _188;
        float _200 = _199 * 0.5;
        float _204 = _200 * (((2.0 * _132) * _108) + _200);
        float _212 = max((_136 + _204) / (sqrt(max((_132 * _132) + _204, 0.0)) + airRadius), 0.0);
        float _216 = airRadius + _212;
        float _218 = clamp(((_132 * airSunUp) + (_200 * _127)) / _216, -1.0, 1.0);
        float _223 = sqrt(clamp(_212 / airTop, 0.0, 1.0));
        vec2 _228 = clamp(vec2(_223, 0.0), vec2(0.0), vec2(1.0)) * vec2(255.0, 0.0);
        vec3 _234 = textureLod(texture0, (vec2(0.5) + _228) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625;
        vec3 _242 = textureLod(texture0, (vec2(0.5, 1.5) + _228) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625;
        vec3 _250 = textureLod(texture0, (vec2(0.5, 2.5) + _228) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625;
        float _254 = _212 + _134;
        float _256 = sqrt(_212 * _254);
        float _258 = (-_256) / _216;
        float _261 = sqrt(airTop * (airTop + _134));
        float _262 = airTop - _212;
        float _264 = _216 * max(_218, _258);
        float _315 = _188 - _187;
        vec3 _317 = exp((-_250) * _315);
        vec3 _322 = ((((((_234 * _170) + (_242 * _182)) * ((textureLod(texture0, (vec2(0.5, 3.5) + (clamp(vec2(((sqrt(max((_264 * _264) - ((_212 - airTop) * (_254 + airTop)), 0.0)) - _264) - _262) / ((_256 + _261) - _262), _256 / _261), vec2(0.0), vec2(1.0)) * vec2(191.0, 47.0))) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625) * clamp(((_218 - _258) / (2.0 * airSunSize)) + 0.5, 0.0, 1.0))) + ((_234 + _242) * (textureLod(texture0, (vec2(192.5, 3.5) + (clamp(vec2((_218 * 0.5) + 0.5, _223), vec2(0.0), vec2(1.0)) * vec2(31.0, 15.0))) * vec2(0.00390625, 0.01960784383118152618408203125), 0.0).xyz * 0.015625))) * _184) * (vec3(1.0) - _317)) / max(_250, vec3(9.999999717180685365747194737196e-10));
        _184 *= _317;
        _187 = _188;
        _189 += _322;
        _191++;
        continue;
    }
    finalColor = vec4(_189, 1.0);
}
