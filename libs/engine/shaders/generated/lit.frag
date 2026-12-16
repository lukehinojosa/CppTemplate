// Made from lit.frag.hlsl by tools/build_shaders.py; edit that file instead. 012f0fab46119a56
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
    vec4 _89 = texture(texture0, pass_TEXCOORD1);
    vec4 _93 = (_89 * colDiffuse) * pass_TEXCOORD2;
    vec3 _94 = normalize(pass_TEXCOORD3);
    vec3 _98 = normalize(viewPos - pass_TEXCOORD0);
    vec3 _101 = normalize(sunDirection);
    vec3 _259;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _110 = dot(_94, _101);
        float _255;
        do
        {
            vec3 _132 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _133 = dFdx(_132);
            vec3 _134 = dFdy(_132);
            if (shadowsEnabled == 0)
            {
                _255 = 0.0;
                break;
            }
            if (_110 <= 0.0)
            {
                _255 = 1.0;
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
                _255 = 0.0;
                break;
            }
            float _163 = _143 - max(0.0040000001899898052215576171875 * (1.0 - _110), 0.0007999999797903001308441162109375);
            float _166 = shadowTexel * 0.75;
            vec2 _174 = abs(_133.xy) + abs(_134.xy);
            float _178 = max(max(_174.x, _174.y), 1.0000000116860974230803549289703e-07);
            float _181 = min(1.0, (10.0 * shadowTexel) / _178);
            float _182 = 0.560000002384185791015625 * _181;
            vec3 _183 = _133 * _182;
            float _184 = 0.189999997615814208984375 * _181;
            vec3 _185 = _133 * _184;
            vec3 _186 = _134 * _182;
            vec3 _187 = _134 * _184;
            float _189 = shadowTexel * (-0.75);
            vec3 _191 = (_185 + _186) + vec3(_189, _189, 0.0);
            vec2 _194 = vec3(_132.xy, _163).xy;
            vec3 _204 = (_183 - _187) + vec3(_166, _189, 0.0);
            vec3 _217 = (_187 - _183) + vec3(_189, _166, 0.0);
            vec3 _230 = (vec3(_166, _166, 0.0) - _185) - _186;
            float _242 = 2.5 * shadowTexel;
            _255 = 1.0 - clamp(((((((texture(shadowMap, vec3(_194 + _191.xy, _163 + min(_191.z, 0.0))) + texture(shadowMap, vec3(_194 + _204.xy, _163 + min(_204.z, 0.0)))) + texture(shadowMap, vec3(_194 + _217.xy, _163 + min(_217.z, 0.0)))) + texture(shadowMap, vec3(_194 + _230.xy, _163 + min(_230.z, 0.0)))) * 0.25) - 0.5) * mix(1.0, _242 / clamp(1.5 * _178, shadowTexel * 0.3125, _242), shadowSharpness)) + 0.5, 0.0, 1.0);
            break;
        } while(false);
        _259 = ambientLight + ((sunColor * (max(_110, 0.0) + (pow(max(dot(_94, normalize(_101 + _98)), 0.0), shininess) * specularStrength))) * (1.0 - _255));
    }
    else
    {
        _259 = ambientLight;
    }
    vec3 _261;
    _261 = _259;
    vec3 _262;
    int _264 = 0;
    for (;;)
    {
        bool _274;
        if (_264 < 8)
        {
            _274 = _264 < pointLightCount;
        }
        else
        {
            _274 = false;
        }
        if (_274)
        {
            vec3 _278 = pointLightPosition[_264] - pass_TEXCOORD0;
            float _279 = length(_278);
            if (_279 < pointLightRange[_264])
            {
                float _287 = clamp(1.0 - (_279 / pointLightRange[_264]), 0.0, 1.0);
                vec3 _289 = _278 / vec3(_279);
                _262 = _261 + ((pointLightColor[_264] * (max(dot(_94, _289), 0.0) + (pow(max(dot(_94, normalize(_289 + _98)), 0.0), shininess) * specularStrength))) * (_287 * _287));
            }
            else
            {
                _262 = _261;
            }
            _261 = _262;
            _264++;
            continue;
        }
        else
        {
            break;
        }
    }
    finalColor = vec4(_93.xyz * _261, _93.w);
}
