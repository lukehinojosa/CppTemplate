// Made from cloud_far.frag.hlsl by tools/build_shaders.py; edit that file instead. 5765cb78bee90d7e
float _84;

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
uniform float followPad;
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
uniform vec3 rayCorner;
uniform float depthScale;
uniform vec3 rayAcross;
uniform float depthEnd;
uniform vec3 rayAlong;
uniform float eyePad;
uniform vec3 eye;
uniform float eyePad2;

uniform sampler2D cloudMap;
uniform sampler2D cloudNoise;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _109 = normalize((rayCorner + (rayAcross * pass_TEXCOORD0.x)) + (rayAlong * pass_TEXCOORD0.y));
    vec2 _118;
    vec2 _120;
    _118 = vec2(0.0);
    _120 = vec2(0.0);
    float _112;
    float _115;
    float _117;
    vec2 _119;
    vec2 _121;
    float _111;
    float _114;
    float _116 = 1.0;
    int _122 = 0;
    for (; _122 < 4; _111 = _112, _114 = _115, _116 = _117, _118 = _119, _120 = _121, _122++)
    {
        float _127 = _109.y;
        int _148 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
        bool _149 = _127 < 0.0;
        bool _153;
        if (_149)
        {
            _153 = _122 < _148;
        }
        else
        {
            _153 = false;
        }
        int _159;
        if (_153)
        {
            _159 = (_148 - 1) - _122;
        }
        else
        {
            _159 = _122;
        }
        bool _168;
        if (_159 < cloudCount)
        {
            _168 = cloudSpans[_159].z <= 0.0;
        }
        else
        {
            _168 = true;
        }
        bool _173;
        if (!_168)
        {
            _173 = _116 < 0.00999999977648258209228515625;
        }
        else
        {
            _173 = true;
        }
        bool _255;
        if (!_173)
        {
            float _181 = cloudSpans[_159].x + cloudSpans[_159].y;
            float _251;
            float _252;
            bool _253;
            do
            {
                float _187 = (cloudRadius + cloudHeight) * _127;
                float _190 = 2.0 * cloudRadius;
                float _192 = (cloudHeight - _181) * ((cloudHeight + _181) + _190);
                float _196 = (cloudHeight - cloudSpans[_159].x) * ((cloudHeight + cloudSpans[_159].x) + _190);
                float _197 = _187 * _187;
                float _201 = _197 - _192;
                float _202 = _197 - _196;
                if (_201 <= 0.0)
                {
                    _251 = 0.0;
                    _252 = 0.0;
                    _253 = false;
                    break;
                }
                if (cloudHeight < cloudSpans[_159].x)
                {
                    bool _212;
                    if (_149)
                    {
                        _212 = (_197 - (cloudHeight * (cloudHeight + _190))) > 0.0;
                    }
                    else
                    {
                        _212 = false;
                    }
                    if (_212)
                    {
                        _251 = 0.0;
                        _252 = 0.0;
                        _253 = false;
                        break;
                    }
                    _251 = (-_192) / (sqrt(_201) + _187);
                    _252 = (-_196) / (sqrt(_202) + _187);
                    _253 = true;
                    break;
                }
                bool _223 = cloudHeight > _181;
                bool _227;
                if (_223)
                {
                    _227 = _127 >= 0.0;
                }
                else
                {
                    _227 = false;
                }
                if (_227)
                {
                    _251 = 0.0;
                    _252 = 0.0;
                    _253 = false;
                    break;
                }
                float _236;
                if (_223)
                {
                    _236 = _192 / (sqrt(_201) - _187);
                }
                else
                {
                    _236 = 0.0;
                }
                bool _240;
                if (_149)
                {
                    _240 = _202 > 0.0;
                }
                else
                {
                    _240 = false;
                }
                float _249;
                if (_240)
                {
                    _249 = _196 / (sqrt(_202) - _187);
                }
                else
                {
                    _249 = sqrt(_201) - _187;
                }
                _251 = _249;
                _252 = _236;
                _253 = _249 > _236;
                break;
            } while(false);
            _112 = _251;
            _115 = _252;
            _255 = !_253;
        }
        else
        {
            _112 = _111;
            _115 = _114;
            _255 = true;
        }
        if (_255)
        {
            _117 = _116;
            _119 = _118;
            _121 = _120;
            continue;
        }
        float _261 = cloudSpans[_159].y * 0.071428574621677398681640625;
        float _273 = max(0.00999999977648258209228515625, min((1.0 + log(max(0.2799999713897705078125 * (_112 / cloudSpans[_159].y), 1.0))) * 0.00434027798473834991455078125, log(_112 / max(_115, 0.001000000047497451305389404296875)) * 0.00434027798473834991455078125));
        float _275 = (_112 - _115) * 0.16666667163372039794921875;
        float _283 = _115 + (min(min(max(_261, _115 * _273), max(_115 * 0.300000011920928955078125, 0.0059999995864927768707275390625)), _275) * 0.800000011920928955078125);
        vec2 _285;
        vec2 _288;
        float _292;
        _285 = _118;
        _288 = vec2(0.0);
        _292 = 1.0;
        vec2 _286;
        vec2 _289;
        float _291;
        float _293;
        float _295;
        float _290 = 0.0;
        float _294 = _283;
        int _296 = 0;
        for (; _296 < 180; _285 = _286, _288 = _289, _290 = _291, _292 = _293, _294 = _295, _296++)
        {
            bool _305;
            if (_294 < _112)
            {
                _305 = _292 < 0.00999999977648258209228515625;
            }
            else
            {
                _305 = true;
            }
            if (_305)
            {
                break;
            }
            float _313 = min(min(max(_261, _294 * _273), max(_294 * 0.300000011920928955078125, 0.0059999995864927768707275390625)), _275);
            vec3 _314 = _109 * _294;
            float _317 = cloudRadius + cloudHeight;
            float _321 = _294 * (((2.0 * _317) * _127) + _294);
            float _502;
            do
            {
                float _333 = (cloudHeight + (_321 / (sqrt(max((_317 * _317) + _321, 0.0)) + _317))) - cloudSpans[_159].x;
                float _335 = _333 / cloudSpans[_159].y;
                bool _340;
                if (_335 > 0.0)
                {
                    _340 = _335 >= 1.0;
                }
                else
                {
                    _340 = true;
                }
                if (_340)
                {
                    _502 = 0.0;
                    break;
                }
                vec2 _343 = _314.xz;
                bool _349 = _159 < 2;
                vec4 _357;
                if (_349)
                {
                    _357 = cloudWays;
                }
                else
                {
                    _357 = cloudMoreWays;
                }
                bool _359 = (_159 - 2 * (_159 / 2)) == 0;
                vec2 _365;
                if (_359)
                {
                    _365 = _357.xy;
                }
                else
                {
                    _365 = _357.zw;
                }
                vec4 _95 = textureLod(cloudMap, cloudMaps[_159].xy + (vec2(dot(_343, _365) * cloudMaps[_159].w, dot(_343, vec2(-_365.y, _365.x))) * cloudMaps[_159].z), 0.0);
                float _388 = _314.x;
                float _392 = _314.z;
                vec4 _398 = sin(((cloudWeather[0] * _388) + (cloudWeather[1] * _392)) + cloudWeather[2]);
                int _416 = _159 * 8;
                float _422 = clamp((_95[uint(_159)] - 4.0) + ((dot(_398, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _388) + (cloudWeather[4] * _392)) + cloudWeather[5]) + (_398.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_416 + 1].w), 0.0, 1.0);
                float _423 = mix(0.25, 1.0, _422);
                float _437 = (clamp(((_422 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_416].w, 0.0, 1.0) * clamp(_335 * 9.0, 0.0, 1.0)) * clamp((_423 - _335) / (_423 * 0.550000011920928955078125), 0.0, 1.0);
                if (_437 <= 0.0199999995529651641845703125)
                {
                    _502 = 0.0;
                    break;
                }
                vec4 _450;
                if (_349)
                {
                    _450 = cloudWays;
                }
                else
                {
                    _450 = cloudMoreWays;
                }
                vec2 _456;
                if (_359)
                {
                    _456 = _450.xy;
                }
                else
                {
                    _456 = _450.zw;
                }
                vec3 _471 = fract(cloudShapes[_159].xyz + (vec3(dot(_343, _456) * cloudMaps[_159].w, dot(_343, vec2(-_456.y, _456.x)), _333) * cloudShapes[_159].w));
                float _473 = _471.z * 64.0;
                float _475 = min(floor(_473), 63.0);
                vec4 _489 = textureLod(cloudNoise, (((vec2(_475 - 8.0 * trunc(_475 / 8.0), floor(_475 * 0.125)) * 66.0) + vec2(1.0)) + (_471.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _502 = clamp(((mix(mix(_489.xy, _489.zw, vec2(_473 - _475)).x, 0.5, clamp(_294 * 0.0041666668839752674102783203125, 0.0, 1.0)) - 1.0) + _437) / max(_437, 0.0500000007450580596923828125), 0.0, 1.0);
                break;
            } while(false);
            if (_502 <= 0.0)
            {
                _286 = _285;
                _289 = _288;
                _291 = 0.0;
                _293 = _292;
                _295 = _294 + (_313 * 1.60000002384185791015625);
                continue;
            }
            float _514 = (_290 > 0.0) ? _290 : 1.0;
            float _517 = (_313 * _514) * mix(1.0, 1.0, _292);
            float _525 = exp(((-(_502 * smoothstep(0.0, cloudSuns[2].w + 9.9999997473787516355514526367188e-06, _294))) * cloudSpans[_159].z) * _517);
            float _527 = _292 * (1.0 - _525);
            float _540;
            if (_285.x > 0.0)
            {
                _540 = _285.x;
            }
            else
            {
                _540 = max(_294, 9.9999997473787516355514526367188e-05);
            }
            float _541 = _294 + _517;
            float _548;
            if ((_527 * _116) > 0.00999999977648258209228515625)
            {
                _548 = _541;
            }
            else
            {
                _548 = _285.y;
            }
            _286 = vec2(_540, _548);
            _289 = _288 + (vec2(_294 + (_517 * 0.5), 1.0) * _527);
            _291 = min(_514 * 1.60000002384185791015625, 1.0);
            _293 = _292 * _525;
            _295 = _541;
        }
        float _561;
        vec2 _562;
        if (_288.y > 0.0)
        {
            _561 = _116 * _292;
            _562 = _120 + ((vec2(_288.x / _288.y, 1.0) * _288.y) * _116);
        }
        else
        {
            _561 = _116;
            _562 = _120;
        }
        _117 = _561;
        _119 = _285;
        _121 = _562;
    }
    float _570;
    if (_120.y > 0.001000000047497451305389404296875)
    {
        _570 = _120.x / _120.y;
    }
    else
    {
        _570 = 0.0;
    }
    finalColor = vec4(_570, min(_118.x, _570), max(_118.y, _570), 1.0);
}
