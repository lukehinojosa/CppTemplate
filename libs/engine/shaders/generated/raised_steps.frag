// Made from raised_steps.frag.hlsl by tools/build_shaders.py; edit that file instead. 5ce5ab566af45f00
uniform vec2 along;
uniform float across;
uniform float repeats;
uniform float level;
uniform int isFirst;

uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _73 = floor(pass_TEXCOORD0 * across) + vec2(0.5);
    vec2 _74 = vec2(across);
    vec2 _75 = _73 / _74;
    bool _80 = isFirst != 0;
    vec2 _140;
    if (_80)
    {
        vec2 _86 = _75 * repeats;
        vec2 _139;
        do
        {
            if (repeats <= 1.0)
            {
                _139 = _86;
                break;
            }
            vec2 _92 = floor(_86);
            vec4 _98 = vec4(_92, _92 + vec2(1.0));
            uvec4 _104 = uvec4(_98 - (floor(_98 / vec4(repeats)) * repeats));
            uvec4 _109 = (_104.xzxz * uvec4(2654435761u)) + (_104.yyww * uvec4(2246822519u));
            uvec4 _112 = (_109 ^ (_109 >> uvec4(15u))) * uvec4(739982445u);
            uint _128 = (2u * ((((_112.x >> 31u) + ((_112.y >> 31u) << 1u)) + ((_112.z >> 31u) << 2u)) + ((_112.w >> 31u) << 3u))) & 31u;
            _139 = ((vec2(float((825968358u >> _128) & 3u), float((259139418u >> _128) & 3u)) + _86) - _92) * 0.25;
            break;
        } while(false);
        _140 = _139;
    }
    else
    {
        _140 = _75;
    }
    vec3 _146;
    _146 = vec3(576.0);
    vec3 _147;
    for (int _149 = -24; _149 <= 24; _146 = _147, _149++)
    {
        vec2 _159 = (_73 + (along * float(_149))) / _74;
        vec2 _221;
        if (_80)
        {
            vec2 _167 = _159 * repeats;
            vec2 _220;
            do
            {
                if (repeats <= 1.0)
                {
                    _220 = _167;
                    break;
                }
                vec2 _173 = floor(_167);
                vec4 _179 = vec4(_173, _173 + vec2(1.0));
                uvec4 _185 = uvec4(_179 - (floor(_179 / vec4(repeats)) * repeats));
                uvec4 _190 = (_185.xzxz * uvec4(2654435761u)) + (_185.yyww * uvec4(2246822519u));
                uvec4 _193 = (_190 ^ (_190 >> uvec4(15u))) * uvec4(739982445u);
                uint _209 = (2u * ((((_193.x >> 31u) + ((_193.y >> 31u) << 1u)) + ((_193.z >> 31u) << 2u)) + ((_193.w >> 31u) << 3u))) & 31u;
                _220 = ((vec2(float((825968358u >> _209) & 3u), float((259139418u >> _209) & 3u)) + _167) - _173) * 0.25;
                break;
            } while(false);
            _221 = _220;
        }
        else
        {
            _221 = _159;
        }
        vec4 _223 = textureLod(texture0, _221, level);
        vec3 _225 = _223.xyz * 24.0;
        vec3 _236;
        if (_80)
        {
            _236 = ((vec3(1.0) - step(vec3(0.87999999523162841796875, 0.730000019073486328125, 0.58000004291534423828125), vec3(_223.w))) * 24.0) * 24.0;
        }
        else
        {
            _236 = _225 * _225;
        }
        _147 = min(_146, _236 + vec3(float(_149 * _149)));
    }
    finalColor = vec4(min(sqrt(_146) * vec3(0.0416666679084300994873046875), vec3(1.0)), textureLod(texture0, _140, level).w);
}
