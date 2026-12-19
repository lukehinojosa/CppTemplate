// Made from cloud_far.frag.hlsl by tools/build_shaders.py; edit that file instead. 47d3336d47aab7dc
float _93;
vec4 _102;

uniform vec4 cloudSpans[4];
uniform vec4 cloudMaps[4];
uniform vec4 cloudShapes[4];
uniform vec4 cloudSuns[32];
uniform vec4 cloudWays;
uniform vec4 cloudMoreWays;
uniform vec4 cloudFronts;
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
    vec3 _119 = normalize((rayCorner + (rayAcross * pass_TEXCOORD0.x)) + (rayAlong * pass_TEXCOORD0.y));
    vec4 _128;
    vec2 _130;
    _128 = vec4(0.0);
    _130 = vec2(0.0);
    float _122;
    float _125;
    float _127;
    vec4 _129;
    vec2 _131;
    float _121;
    float _124;
    float _126 = 1.0;
    int _132 = 0;
    for (; _132 < 4; _121 = _122, _124 = _125, _126 = _127, _128 = _129, _130 = _131, _132++)
    {
        float _137 = _119.y;
        int _158 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
        bool _159 = _137 < 0.0;
        bool _163;
        if (_159)
        {
            _163 = _132 < _158;
        }
        else
        {
            _163 = false;
        }
        int _169;
        if (_163)
        {
            _169 = (_158 - 1) - _132;
        }
        else
        {
            _169 = _132;
        }
        bool _178;
        if (_169 < cloudCount)
        {
            _178 = cloudSpans[_169].z <= 0.0;
        }
        else
        {
            _178 = true;
        }
        bool _183;
        if (!_178)
        {
            _183 = _126 < 0.00999999977648258209228515625;
        }
        else
        {
            _183 = true;
        }
        bool _265;
        if (!_183)
        {
            float _191 = cloudSpans[_169].x + cloudSpans[_169].y;
            float _261;
            float _262;
            bool _263;
            do
            {
                float _197 = (cloudRadius + cloudHeight) * _137;
                float _200 = 2.0 * cloudRadius;
                float _202 = (cloudHeight - _191) * ((cloudHeight + _191) + _200);
                float _206 = (cloudHeight - cloudSpans[_169].x) * ((cloudHeight + cloudSpans[_169].x) + _200);
                float _207 = _197 * _197;
                float _211 = _207 - _202;
                float _212 = _207 - _206;
                if (_211 <= 0.0)
                {
                    _261 = 0.0;
                    _262 = 0.0;
                    _263 = false;
                    break;
                }
                if (cloudHeight < cloudSpans[_169].x)
                {
                    bool _222;
                    if (_159)
                    {
                        _222 = (_207 - (cloudHeight * (cloudHeight + _200))) > 0.0;
                    }
                    else
                    {
                        _222 = false;
                    }
                    if (_222)
                    {
                        _261 = 0.0;
                        _262 = 0.0;
                        _263 = false;
                        break;
                    }
                    _261 = (-_202) / (sqrt(_211) + _197);
                    _262 = (-_206) / (sqrt(_212) + _197);
                    _263 = true;
                    break;
                }
                bool _233 = cloudHeight > _191;
                bool _237;
                if (_233)
                {
                    _237 = _137 >= 0.0;
                }
                else
                {
                    _237 = false;
                }
                if (_237)
                {
                    _261 = 0.0;
                    _262 = 0.0;
                    _263 = false;
                    break;
                }
                float _246;
                if (_233)
                {
                    _246 = _202 / (sqrt(_211) - _197);
                }
                else
                {
                    _246 = 0.0;
                }
                bool _250;
                if (_159)
                {
                    _250 = _212 > 0.0;
                }
                else
                {
                    _250 = false;
                }
                float _259;
                if (_250)
                {
                    _259 = _206 / (sqrt(_212) - _197);
                }
                else
                {
                    _259 = sqrt(_211) - _197;
                }
                _261 = _259;
                _262 = _246;
                _263 = _259 > _246;
                break;
            } while(false);
            _122 = _261;
            _125 = _262;
            _265 = !_263;
        }
        else
        {
            _122 = _121;
            _125 = _124;
            _265 = true;
        }
        if (_265)
        {
            _127 = _126;
            _129 = _128;
            _131 = _130;
            continue;
        }
        float _271 = cloudSpans[_169].y * 0.071428574621677398681640625;
        float _283 = max(0.00999999977648258209228515625, min((1.0 + log(max(0.2799999713897705078125 * (_122 / cloudSpans[_169].y), 1.0))) * 0.00434027798473834991455078125, log(_122 / max(_125, 0.001000000047497451305389404296875)) * 0.00434027798473834991455078125));
        float _285 = (_122 - _125) * 0.16666667163372039794921875;
        float _290 = _125 + (min(max(_271, _125 * _283), _285) * 0.800000011920928955078125);
        vec2 _292;
        float _297;
        _292 = vec2(0.0);
        _297 = 1.0;
        vec2 _293;
        float _296;
        float _298;
        float _300;
        float _295 = 0.0;
        float _299 = _290;
        int _301 = 0;
        for (; _301 < 180; _292 = _293, _295 = _296, _297 = _298, _299 = _300, _301++)
        {
            bool _310;
            if (_299 < _122)
            {
                _310 = _297 < 0.00999999977648258209228515625;
            }
            else
            {
                _310 = true;
            }
            if (_310)
            {
                break;
            }
            float _315 = min(max(_271, _299 * _283), _285);
            vec3 _316 = _119 * _299;
            float _319 = cloudRadius + cloudHeight;
            float _323 = _299 * (((2.0 * _319) * _137) + _299);
            float _502;
            do
            {
                float _335 = (cloudHeight + (_323 / (sqrt(max((_319 * _319) + _323, 0.0)) + _319))) - cloudSpans[_169].x;
                float _337 = _335 / cloudSpans[_169].y;
                bool _342;
                if (_337 > 0.0)
                {
                    _342 = _337 >= 1.0;
                }
                else
                {
                    _342 = true;
                }
                if (_342)
                {
                    _502 = 0.0;
                    break;
                }
                vec2 _345 = _316.xz;
                bool _351 = _169 < 2;
                vec4 _359;
                if (_351)
                {
                    _359 = cloudWays;
                }
                else
                {
                    _359 = cloudMoreWays;
                }
                bool _361 = (_169 - 2 * (_169 / 2)) == 0;
                vec2 _367;
                if (_361)
                {
                    _367 = _359.xy;
                }
                else
                {
                    _367 = _359.zw;
                }
                vec4 _104 = textureLod(cloudMap, cloudMaps[_169].xy + (vec2(dot(_345, _367) * cloudMaps[_169].w, dot(_345, vec2(-_367.y, _367.x))) * cloudMaps[_169].z), 0.0);
                uint _384 = uint(_169);
                float _389 = clamp((_299 - 25.0) * 0.00999999977648258209228515625, 0.0, 1.0);
                float _421;
                if (_389 > 0.0)
                {
                    float _393 = _316.x;
                    float _395 = _316.z;
                    vec4 _105 = textureLod(cloudMap, cloudFronts.xy + (vec2((_393 * 0.800000011920928955078125) - (_395 * 0.60000002384185791015625), (_393 * 0.60000002384185791015625) + (_395 * 0.800000011920928955078125)) * cloudFronts.z), 0.0);
                    _421 = _104[_384] * mix(1.0, smoothstep(0.0500000007450580596923828125, 0.60000002384185791015625, _105[_384] + (_104[_384] * 0.300000011920928955078125)) * 1.25, _389);
                }
                else
                {
                    _421 = _104[_384];
                }
                float _422 = mix(0.25, 1.0, _421);
                float _437 = (clamp(((_421 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_169 * 8].w, 0.0, 1.0) * clamp(_337 * 9.0, 0.0, 1.0)) * clamp((_422 - _337) / (_422 * 0.550000011920928955078125), 0.0, 1.0);
                if (_437 <= 0.0199999995529651641845703125)
                {
                    _502 = 0.0;
                    break;
                }
                vec4 _450;
                if (_351)
                {
                    _450 = cloudWays;
                }
                else
                {
                    _450 = cloudMoreWays;
                }
                vec2 _456;
                if (_361)
                {
                    _456 = _450.xy;
                }
                else
                {
                    _456 = _450.zw;
                }
                vec3 _471 = fract(cloudShapes[_169].xyz + (vec3(dot(_345, _456) * cloudMaps[_169].w, dot(_345, vec2(-_456.y, _456.x)), _335) * cloudShapes[_169].w));
                float _473 = _471.z * 64.0;
                float _475 = min(floor(_473), 63.0);
                vec4 _489 = textureLod(cloudNoise, (((vec2(_475 - 8.0 * trunc(_475 / 8.0), floor(_475 * 0.125)) * 66.0) + vec2(1.0)) + (_471.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _502 = clamp(((mix(mix(_489.xy, _489.zw, vec2(_473 - _475)).x, 0.5, clamp(_299 * 0.0041666668839752674102783203125, 0.0, 1.0)) - 1.0) + _437) / max(_437, 0.0500000007450580596923828125), 0.0, 1.0);
                break;
            } while(false);
            if (_502 <= 0.0)
            {
                _293 = _292;
                _296 = 0.0;
                _298 = _297;
                _300 = _299 + (_315 * 1.60000002384185791015625);
                continue;
            }
            float _509 = (_295 > 0.0) ? _295 : 1.0;
            float _510 = _315 * _509;
            float _518 = exp(((-_502) * cloudSpans[_169].z) * _510);
            _293 = _292 + (vec2(_299, 1.0) * (_297 * (1.0 - _518)));
            _296 = min(_509 * 1.60000002384185791015625, 1.0);
            _298 = _297 * _518;
            _300 = _299 + _510;
        }
        float _644;
        vec4 _645;
        vec2 _646;
        if (_292.y > 0.0)
        {
            float _531 = _292.x / _292.y;
            float _539 = cloudRadius + cloudHeight;
            float _543 = _531 * (((2.0 * _539) * _137) + _531);
            float _551 = _531 * 1000.0;
            float _556 = eye.y + (((cloudHeight + (_543 / (sqrt(max((_539 * _539) + _543, 0.0)) + _539))) - cloudHeight) * 1000.0);
            vec3 _600;
            if (airHides.y > 0.0)
            {
                float _578 = max((eye.y - airFloor) * airThinning, -4.0);
                float _581 = max((_556 - airFloor) * airThinning, -4.0);
                float _582 = _581 - _578;
                float _596;
                if (abs(_582) > 0.001000000047497451305389404296875)
                {
                    _596 = (exp(-_578) - exp(-_581)) / _582;
                }
                else
                {
                    _596 = exp(-_578);
                }
                _600 = exp((-airHides) * (_551 * _596));
            }
            else
            {
                _600 = vec3(exp((-cloudHaze) * _531));
            }
            vec3 _636;
            if (fogThickness > 0.0)
            {
                float _614 = max((eye.y - fogFloor) * fogThinning, -4.0);
                float _617 = max((_556 - fogFloor) * fogThinning, -4.0);
                float _618 = _617 - _614;
                float _632;
                if (abs(_618) > 0.001000000047497451305389404296875)
                {
                    _632 = (exp(-_614) - exp(-_617)) / _618;
                }
                else
                {
                    _632 = exp(-_614);
                }
                _636 = _600 * exp(((-fogThickness) * _551) * _632);
            }
            else
            {
                _636 = _600;
            }
            vec4 _642;
            _642.w = _128.w + ((_126 * (1.0 - _297)) * dot(_636, vec3(0.3333333432674407958984375)));
            _644 = _126 * _297;
            _645 = _642;
            _646 = _130 + ((vec2(_531, 1.0) * _292.y) * _126);
        }
        else
        {
            _644 = _126;
            _645 = _128;
            _646 = _130;
        }
        _127 = _644;
        _129 = _645;
        _131 = _646;
    }
    float _654;
    if (_130.y > 0.001000000047497451305389404296875)
    {
        _654 = _130.x / _130.y;
    }
    else
    {
        _654 = 0.0;
    }
    finalColor = vec4(_654, _128.w, 0.0, 1.0);
}
