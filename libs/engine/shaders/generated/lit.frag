// Made from lit.frag.hlsl by tools/build_shaders.py; edit that file instead. 83719f084dbee236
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
uniform float shadowTexelDepth;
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
    vec4 _89 = texture(texture0, pass_TEXCOORD1);
    vec4 _93 = (_89 * colDiffuse) * pass_TEXCOORD2;
    vec3 _94 = normalize(pass_TEXCOORD3);
    vec3 _98 = normalize(viewPos - pass_TEXCOORD0);
    vec3 _101 = normalize(sunDirection);
    vec3 _267;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _110 = dot(_94, _101);
        float _263;
        do
        {
            vec3 _132 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _133 = dFdx(_132);
            vec3 _134 = dFdy(_132);
            if (shadowsEnabled == 0)
            {
                _263 = 0.0;
                break;
            }
            if (_110 <= 0.0)
            {
                _263 = 1.0;
                break;
            }
            float _143 = _132.z;
            bool _150;
            if (_143 <= 1.0)
            {
                _150 = any(lessThan(_132.xy, vec2(0.0)));
            }
            else
            {
                _150 = true;
            }
            bool _157;
            if (!_150)
            {
                _157 = any(greaterThan(_132.xy, vec2(1.0)));
            }
            else
            {
                _157 = true;
            }
            if (_157)
            {
                _263 = 0.0;
                break;
            }
            float _171 = _143 - (shadowTexelDepth * (1.0 + (2.5 * min(sqrt(1.0 - min(_110 * _110, 1.0)) / _110, 8.0))));
            float _174 = shadowTexel * 0.75;
            vec2 _182 = abs(_133.xy) + abs(_134.xy);
            float _186 = max(max(_182.x, _182.y), 1.0000000116860974230803549289703e-07);
            float _189 = min(1.0, (10.0 * shadowTexel) / _186);
            float _190 = 0.560000002384185791015625 * _189;
            vec3 _191 = _133 * _190;
            float _192 = 0.189999997615814208984375 * _189;
            vec3 _193 = _133 * _192;
            vec3 _194 = _134 * _190;
            vec3 _195 = _134 * _192;
            float _197 = shadowTexel * (-0.75);
            vec3 _199 = (_193 + _194) + vec3(_197, _197, 0.0);
            vec2 _202 = vec3(_132.xy, _171).xy;
            vec3 _212 = (_191 - _195) + vec3(_174, _197, 0.0);
            vec3 _225 = (_195 - _191) + vec3(_197, _174, 0.0);
            vec3 _238 = (vec3(_174, _174, 0.0) - _193) - _194;
            float _250 = 2.5 * shadowTexel;
            _263 = 1.0 - clamp(((((((texture(shadowMap, vec3(_202 + _199.xy, _171 + min(_199.z, 0.0))) + texture(shadowMap, vec3(_202 + _212.xy, _171 + min(_212.z, 0.0)))) + texture(shadowMap, vec3(_202 + _225.xy, _171 + min(_225.z, 0.0)))) + texture(shadowMap, vec3(_202 + _238.xy, _171 + min(_238.z, 0.0)))) * 0.25) - 0.5) * mix(1.0, _250 / clamp(1.5 * _186, shadowTexel * 0.3125, _250), shadowSharpness)) + 0.5, 0.0, 1.0);
            break;
        } while(false);
        _267 = ambientLight + ((sunColor * (max(_110, 0.0) + (pow(max(dot(_94, normalize(_101 + _98)), 0.0), shininess) * specularStrength))) * (1.0 - _263));
    }
    else
    {
        _267 = ambientLight;
    }
    vec3 _269;
    _269 = _267;
    vec3 _270;
    int _272 = 0;
    for (;;)
    {
        bool _282;
        if (_272 < 8)
        {
            _282 = _272 < pointLightCount;
        }
        else
        {
            _282 = false;
        }
        if (_282)
        {
            vec3 _286 = pointLightPosition[_272] - pass_TEXCOORD0;
            float _287 = length(_286);
            if (_287 < pointLightRange[_272])
            {
                float _295 = clamp(1.0 - (_287 / pointLightRange[_272]), 0.0, 1.0);
                vec3 _297 = _286 / vec3(_287);
                _270 = _269 + ((pointLightColor[_272] * (max(dot(_94, _297), 0.0) + (pow(max(dot(_94, normalize(_297 + _98)), 0.0), shininess) * specularStrength))) * (_295 * _295));
            }
            else
            {
                _270 = _269;
            }
            _269 = _270;
            _272++;
            continue;
        }
        else
        {
            break;
        }
    }
    finalColor = vec4(_93.xyz * _269, _93.w);
}
