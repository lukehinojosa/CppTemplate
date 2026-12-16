// Made from lit.frag.hlsl by tools/build_shaders.py; edit that file instead. 355d8726de3974a0
uniform vec4 colDiffuse;
uniform vec3 viewPos;
uniform float specularStrength;
uniform vec3 sunDirection;
uniform float shininess;
uniform vec3 sunColor;
uniform int pointLightCount;
uniform vec3 ambientLight;
uniform int shadowsEnabled;
uniform float shadowTexel;
uniform float shadowSharpness;
uniform vec3 pointLightPosition[8];
uniform vec3 pointLightColor[8];
uniform float pointLightRange[8];

uniform sampler2D texture0;
uniform sampler2DShadow shadowMap;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
in vec4 pass_TEXCOORD2;
in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _87 = texture(texture0, pass_TEXCOORD1);
    vec4 _91 = (_87 * colDiffuse) * pass_TEXCOORD2;
    vec3 _92 = normalize(pass_TEXCOORD3);
    vec3 _96 = normalize(viewPos - pass_TEXCOORD0);
    vec3 _99 = normalize(sunDirection);
    float _104 = dot(_92, _99);
    float _249;
    do
    {
        vec3 _126 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
        vec3 _127 = dFdx(_126);
        vec3 _128 = dFdy(_126);
        if (shadowsEnabled == 0)
        {
            _249 = 0.0;
            break;
        }
        if (_104 <= 0.0)
        {
            _249 = 1.0;
            break;
        }
        float _137 = _126.z;
        bool _144;
        if (_137 <= 1.0)
        {
            _144 = any(lessThan(_126.xy, vec2(0.0)));
        }
        else
        {
            _144 = true;
        }
        bool _151;
        if (!_144)
        {
            _151 = any(greaterThan(_126.xy, vec2(1.0)));
        }
        else
        {
            _151 = true;
        }
        if (_151)
        {
            _249 = 0.0;
            break;
        }
        float _157 = _137 - max(0.0040000001899898052215576171875 * (1.0 - _104), 0.0007999999797903001308441162109375);
        float _160 = shadowTexel * 0.75;
        vec2 _168 = abs(_127.xy) + abs(_128.xy);
        float _172 = max(max(_168.x, _168.y), 1.0000000116860974230803549289703e-07);
        float _175 = min(1.0, (10.0 * shadowTexel) / _172);
        float _176 = 0.560000002384185791015625 * _175;
        vec3 _177 = _127 * _176;
        float _178 = 0.189999997615814208984375 * _175;
        vec3 _179 = _127 * _178;
        vec3 _180 = _128 * _176;
        vec3 _181 = _128 * _178;
        float _183 = shadowTexel * (-0.75);
        vec3 _185 = (_179 + _180) + vec3(_183, _183, 0.0);
        vec2 _188 = vec3(_126.xy, _157).xy;
        vec3 _198 = (_177 - _181) + vec3(_160, _183, 0.0);
        vec3 _211 = (_181 - _177) + vec3(_183, _160, 0.0);
        vec3 _224 = (vec3(_160, _160, 0.0) - _179) - _180;
        float _236 = 2.5 * shadowTexel;
        _249 = 1.0 - clamp(((((((texture(shadowMap, vec3(_188 + _185.xy, _157 + min(_185.z, 0.0))) + texture(shadowMap, vec3(_188 + _198.xy, _157 + min(_198.z, 0.0)))) + texture(shadowMap, vec3(_188 + _211.xy, _157 + min(_211.z, 0.0)))) + texture(shadowMap, vec3(_188 + _224.xy, _157 + min(_224.z, 0.0)))) * 0.25) - 0.5) * mix(1.0, _236 / clamp(1.5 * _172, shadowTexel * 0.3125, _236), shadowSharpness)) + 0.5, 0.0, 1.0);
        break;
    } while(false);
    vec3 _254;
    _254 = ambientLight + ((sunColor * (max(_104, 0.0) + (pow(max(dot(_92, normalize(_99 + _96)), 0.0), shininess) * specularStrength))) * (1.0 - _249));
    vec3 _255;
    int _257 = 0;
    for (;;)
    {
        bool _267;
        if (_257 < 8)
        {
            _267 = _257 < pointLightCount;
        }
        else
        {
            _267 = false;
        }
        if (_267)
        {
            vec3 _271 = pointLightPosition[_257] - pass_TEXCOORD0;
            float _272 = length(_271);
            if (_272 < pointLightRange[_257])
            {
                float _280 = clamp(1.0 - (_272 / pointLightRange[_257]), 0.0, 1.0);
                vec3 _282 = _271 / vec3(_272);
                _255 = _254 + ((pointLightColor[_257] * (max(dot(_92, _282), 0.0) + (pow(max(dot(_92, normalize(_282 + _96)), 0.0), shininess) * specularStrength))) * (_280 * _280));
            }
            else
            {
                _255 = _254;
            }
            _254 = _255;
            _257++;
            continue;
        }
        else
        {
            break;
        }
    }
    finalColor = vec4(_91.xyz * _254, _91.w);
}
