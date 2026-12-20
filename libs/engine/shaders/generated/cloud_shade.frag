// Made from cloud_shade.frag.hlsl by tools/build_shaders.py; edit that file instead. 6434fcb06929ea51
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
uniform float isFlat;
uniform vec3 eye;
uniform float shadePad;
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
uniform vec4 shadeArea;

uniform sampler2D cloudMap;
uniform sampler2D cloudNoise;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _106 = shadeArea.xy + (pass_TEXCOORD0 * shadeArea.z);
    float _112 = max(sunDirection.y, 0.0500000007450580596923828125);
    vec2 _114 = sunDirection.xz / vec2(_112);
    float _116 = min(1.0 / _112, 6.0);
    float _118;
    _118 = 0.0;
    float _119;
    int _121 = 0;
    for (;;)
    {
        bool _131;
        if (_121 < 4)
        {
            _131 = _121 < cloudCount;
        }
        else
        {
            _131 = false;
        }
        if (_131)
        {
            if (cloudSpans[_121].z <= 0.0)
            {
                _119 = _118;
                int _122 = _121 + 1;
                _118 = _119;
                _121 = _122;
                continue;
            }
            if (isFlat > 0.0)
            {
                vec2 _149 = _106 + (_114 * (cloudSpans[_121].x + (cloudSpans[_121].y * 0.4000000059604644775390625)));
                float _342;
                do
                {
                    float _154 = _149.x;
                    float _158 = _149.y;
                    vec4 _164 = sin(((cloudWeather[0] * _154) + (cloudWeather[1] * _158)) + cloudWeather[2]);
                    int _182 = _121 * 8;
                    bool _192 = _121 < 2;
                    vec4 _200;
                    if (_192)
                    {
                        _200 = cloudWays;
                    }
                    else
                    {
                        _200 = cloudMoreWays;
                    }
                    bool _202 = (_121 - 2 * (_121 / 2)) == 0;
                    vec2 _208;
                    if (_202)
                    {
                        _208 = _200.xy;
                    }
                    else
                    {
                        _208 = _200.zw;
                    }
                    vec4 _98 = textureLod(cloudMap, cloudMaps[_121].xy + (vec2(dot(_149, _208) * cloudMaps[_121].w, dot(_149, vec2(-_208.y, _208.x))) * cloudMaps[_121].z), 0.0);
                    float _236 = clamp(((clamp((_98[uint(_121)] - 4.0) + ((dot(_164, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _154) + (cloudWeather[4] * _158)) + cloudWeather[5]) + (_164.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_182 + 1].w), 0.0, 1.0) * 1.5) - 0.3499999940395355224609375) + cloudSuns[_182].w, 0.0, 1.0);
                    if (_236 <= 0.0)
                    {
                        _342 = 0.0;
                        break;
                    }
                    vec4 _247;
                    if (_192)
                    {
                        _247 = cloudWays;
                    }
                    else
                    {
                        _247 = cloudMoreWays;
                    }
                    vec2 _253;
                    if (_202)
                    {
                        _253 = _247.xy;
                    }
                    else
                    {
                        _253 = _247.zw;
                    }
                    vec3 _266 = vec3(dot(_149, _253) * cloudMaps[_121].w, dot(_149, vec2(-_253.y, _253.x)), cloudSpans[_121].y * 0.3499999940395355224609375) * cloudShapes[_121].w;
                    vec3 _273 = cloudShapes[_121].xyz + vec3(dot(_266, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_266, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_266, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
                    vec3 _274 = fract(_273);
                    float _276 = _274.z * 64.0;
                    float _278 = min(floor(_276), 63.0);
                    vec4 _292 = textureLod(cloudNoise, (((vec2(_278 - 8.0 * trunc(_278 / 8.0), floor(_278 * 0.125)) * 66.0) + vec2(1.0)) + (_274.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _331;
                    if (cloudSpans[_121].w > 0.0)
                    {
                        vec3 _305 = fract(_273 * 5.0);
                        float _307 = _305.z * 64.0;
                        float _309 = min(floor(_307), 63.0);
                        vec4 _323 = textureLod(cloudNoise, (((vec2(_309 - 8.0 * trunc(_309 / 8.0), floor(_309 * 0.125)) * 66.0) + vec2(1.0)) + (_305.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        _331 = 0.60000002384185791015625 - mix(_323.xy, _323.zw, vec2(_307 - _309)).y;
                    }
                    else
                    {
                        _331 = 0.0;
                    }
                    _342 = clamp((((mix(_292.xy, _292.zw, vec2(_276 - _278)).x - 1.0) + _236) * 1.5) - (((_331 * cloudSpans[_121].w) * 0.3499999940395355224609375) * (1.0 - (_236 * 0.60000002384185791015625))), 0.0, 1.0);
                    break;
                } while(false);
                _119 = _118 + ((min((cloudSpans[_121].z * cloudSpans[_121].y) * 0.60000002384185791015625, 20.0) * _342) * _342);
                int _122 = _121 + 1;
                _118 = _119;
                _121 = _122;
                continue;
            }
            float _354;
            _354 = _118;
            float _355;
            for (int _357 = 0; _357 < 10; _354 = _355, _357++)
            {
                float _368 = cloudSpans[_121].x + ((cloudSpans[_121].y * (float(_357) + 0.5)) * 0.100000001490116119384765625);
                vec2 _370 = _106 + (_114 * _368);
                float _371 = _370.x;
                float _372 = _370.y;
                float _544;
                do
                {
                    float _376 = _368 - cloudSpans[_121].x;
                    float _377 = _376 / cloudSpans[_121].y;
                    bool _382;
                    if (_377 > 0.0)
                    {
                        _382 = _377 >= 1.0;
                    }
                    else
                    {
                        _382 = true;
                    }
                    if (_382)
                    {
                        _544 = 0.0;
                        break;
                    }
                    vec2 _385 = vec3(_371, 0.0, _372).xz;
                    bool _386 = _121 < 2;
                    vec4 _394;
                    if (_386)
                    {
                        _394 = cloudWays;
                    }
                    else
                    {
                        _394 = cloudMoreWays;
                    }
                    bool _396 = (_121 - 2 * (_121 / 2)) == 0;
                    vec2 _402;
                    if (_396)
                    {
                        _402 = _394.xy;
                    }
                    else
                    {
                        _402 = _394.zw;
                    }
                    vec3 _417 = vec3(dot(_385, _402) * cloudMaps[_121].w, dot(_385, vec2(-_402.y, _402.x)), _376) * cloudShapes[_121].w;
                    vec4 _435 = sin(((cloudWeather[0] * _371) + (cloudWeather[1] * _372)) + cloudWeather[2]);
                    int _453 = _121 * 8;
                    vec4 _469;
                    if (_386)
                    {
                        _469 = cloudWays;
                    }
                    else
                    {
                        _469 = cloudMoreWays;
                    }
                    vec2 _475;
                    if (_396)
                    {
                        _475 = _469.xy;
                    }
                    else
                    {
                        _475 = _469.zw;
                    }
                    vec4 _97 = textureLod(cloudMap, cloudMaps[_121].xy + (vec2(dot(_385, _475) * cloudMaps[_121].w, dot(_385, vec2(-_475.y, _475.x))) * cloudMaps[_121].z), 0.0);
                    float _495 = clamp((_97[uint(_121)] - 4.0) + ((dot(_435, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _371) + (cloudWeather[4] * _372)) + cloudWeather[5]) + (_435.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_453 + 1].w), 0.0, 1.0);
                    float _496 = mix(0.25, 1.0, _495);
                    float _510 = (clamp(((_495 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_453].w, 0.0, 1.0) * clamp(_377 * 9.0, 0.0, 1.0)) * clamp((_496 - _377) / (_496 * 0.550000011920928955078125), 0.0, 1.0);
                    if (_510 <= 0.0199999995529651641845703125)
                    {
                        _544 = 0.0;
                        break;
                    }
                    vec3 _514 = fract(cloudShapes[_121].xyz + vec3(dot(_417, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_417, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_417, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375))));
                    float _516 = _514.z * 64.0;
                    float _518 = min(floor(_516), 63.0);
                    vec4 _532 = textureLod(cloudNoise, (((vec2(_518 - 8.0 * trunc(_518 / 8.0), floor(_518 * 0.125)) * 66.0) + vec2(1.0)) + (_514.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    _544 = clamp(((mix(_532.xy, _532.zw, vec2(_516 - _518)).x - 1.0) + _510) / max(_510, 0.0500000007450580596923828125), 0.0, 1.0);
                    break;
                } while(false);
                _355 = _354 + ((((_544 * cloudSpans[_121].z) * cloudSpans[_121].y) * _116) * 0.100000001490116119384765625);
            }
            _119 = _354;
            int _122 = _121 + 1;
            _118 = _119;
            _121 = _122;
            continue;
        }
        else
        {
            break;
        }
    }
    float _551 = mix(0.0599999986588954925537109375, 1.0, exp(-_118));
    finalColor = vec4(_551, _551, _551, 1.0);
}
