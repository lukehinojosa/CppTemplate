// Made from cloud_puffs_shown.frag.hlsl by tools/build_shaders.py; edit that file instead. 7ed599c2d6b07c37
uniform mat4 puffToClip;
uniform float exposure;
uniform int isUnbounded;
uniform float shownShare;
uniform float shownPart;
uniform vec2 shownTexel;
uniform vec2 shownPad;
uniform vec3 sunDirection;
uniform float sunPad;
uniform vec3 eye;
uniform float eyePad;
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
uniform vec4 mistAcross;
uniform vec4 mistUpward;
uniform vec4 mistAhead;
uniform vec4 mistTile;
uniform vec3 mistEye;
uniform float mistSpare;

uniform sampler2D texture0;
uniform sampler2D mistMap;

in vec3 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _97 = puffToClip * vec4(pass_TEXCOORD0, 0.0);
    float _99 = _97.w;
    vec4 _116 = textureLod(texture0, min((((_97.xy / vec2(max(_99, 9.9999997473787516355514526367188e-05))) * 0.5) + vec2(0.5)) * shownPart, vec2(shownPart) - shownTexel), 0.0);
    float _117 = _116.w;
    bool _122;
    if (_117 >= 0.00200000009499490261077880859375)
    {
        _122 = _99 <= 0.0;
    }
    else
    {
        _122 = true;
    }
    if (_122)
    {
        discard;
    }
    vec3 _127 = _116.xyz / vec3(_117);
    vec3 _165;
    if (isUnbounded != 0)
    {
        _165 = _127;
    }
    else
    {
        vec3 _164;
        do
        {
            float _140 = max(_127.x, max(_127.y, _127.z));
            if (_140 < 0.7599999904632568359375)
            {
                _164 = _127;
                break;
            }
            float _146 = 1.0 - (0.0576000027358531951904296875 / (_140 + (-0.519999980926513671875)));
            _164 = mix(mix(vec3(_146), (_127 * _146) / vec3(_140), vec3(1.0 / ((0.1500000059604644775390625 * (_140 - _146)) + 1.0))), mix(_127, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_127, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _127)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _165 = _164;
    }
    vec4 _170 = vec4(_165 * _117, _117);
    vec3 _173 = normalize(pass_TEXCOORD0);
    vec4 _361;
    do
    {
        if (mistAhead.w <= 0.0)
        {
            _361 = _170;
            break;
        }
        float _185 = max(dot(_173, mistAhead.xyz), 0.00999999977648258209228515625);
        float _191 = min(1.0 / mistAcross.w, 100000.0 * _185);
        vec3 _193 = _173 * (_191 / _185);
        vec2 _206 = vec2(0.5) + ((vec2(dot(_193, mistAcross.xyz), dot(_193, mistUpward.xyz)) * 0.5) / vec2(max(_191, 9.9999997473787516355514526367188e-05)));
        float _212 = sqrt(clamp(_191 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _215 = floor(_212 + (-0.5));
        float _216 = (_212 - 1.0) - _215;
        float _217 = _215 - 1.0;
        vec4 _242;
        do
        {
            if (_217 < 0.0)
            {
                _242 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _232 = mistTile.xy * 0.5;
            _242 = textureLod(mistMap, (vec2(_217 - mistTile.z * trunc(_217 / mistTile.z), floor(_217 / mistTile.z)) + clamp(_206, _232, vec2(1.0) - _232)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _243 = 0.5 - _216;
        float _249 = min(_215 + 1.0, mistUpward.w - 1.0);
        vec4 _274;
        do
        {
            if (_249 < 0.0)
            {
                _274 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _264 = mistTile.xy * 0.5;
            _274 = textureLod(mistMap, (vec2(_249 - mistTile.z * trunc(_249 / mistTile.z), floor(_249 / mistTile.z)) + clamp(_206, _264, vec2(1.0) - _264)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _275 = 0.5 + _216;
        vec4 _303;
        do
        {
            if (_215 < 0.0)
            {
                _303 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _293 = mistTile.xy * 0.5;
            _303 = textureLod(mistMap, (vec2(_215 - mistTile.z * trunc(_215 / mistTile.z), floor(_215 / mistTile.z)) + clamp(_206, _293, vec2(1.0) - _293)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _308 = ((_242 * ((0.5 * _243) * _243)) + (_303 * (0.75 - (_216 * _216)))) + (_274 * ((0.5 * _275) * _275));
        vec3 _310 = eye + _193;
        float _325 = max((eye.y - fogFloor) * fogThinning, -4.0);
        float _328 = max((_310.y - fogFloor) * fogThinning, -4.0);
        float _329 = _328 - _325;
        float _343;
        if (abs(_329) > 0.001000000047497451305389404296875)
        {
            _343 = (exp(-_325) - exp(-_328)) / _329;
        }
        else
        {
            _343 = exp(-_325);
        }
        float _350 = min(_308.w / max(exp(((-fogThickness) * length(_310 - eye)) * _343), 0.00999999977648258209228515625), 1.0 / max(_117, 0.00999999977648258209228515625));
        float _354 = _117 * _350;
        _361 = vec4((_170.xyz * _350) + (_308.xyz * _354), _354);
        break;
    } while(false);
    finalColor = vec4((max((pow(max(_361.xyz / vec3(max(_361.w, 9.9999997473787516355514526367188e-06)), vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125)) * _361.w, _361.w) * shownShare;
}
