// Made from lit.frag.hlsl by tools/build_shaders.py; edit that file instead. a0f47446871fd57b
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
    vec4 _78 = texture(texture0, pass_TEXCOORD1);
    vec4 _82 = (_78 * colDiffuse) * pass_TEXCOORD2;
    vec3 _83 = normalize(pass_TEXCOORD3);
    vec3 _87 = normalize(viewPos - pass_TEXCOORD0);
    vec3 _90 = normalize(sunDirection);
    float _95 = dot(_83, _90);
    float _180;
    do
    {
        if (shadowsEnabled == 0)
        {
            _180 = 0.0;
            break;
        }
        if (_95 <= 0.0)
        {
            _180 = 1.0;
            break;
        }
        vec3 _124 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
        float _125 = _124.z;
        bool _132;
        if (_125 <= 1.0)
        {
            _132 = any(lessThan(_124.xy, vec2(0.0)));
        }
        else
        {
            _132 = true;
        }
        bool _139;
        if (!_132)
        {
            _139 = any(greaterThan(_124.xy, vec2(1.0)));
        }
        else
        {
            _139 = true;
        }
        if (_139)
        {
            _180 = 0.0;
            break;
        }
        float _145 = _125 - max(0.0040000001899898052215576171875 * (1.0 - _95), 0.0007999999797903001308441162109375);
        float _148 = shadowTexel * 0.75;
        vec2 _151 = _124.xy;
        float _152 = shadowTexel * (-0.75);
        _180 = 1.0 - ((((texture(shadowMap, vec3(_151 + vec2(_152), _145)) + texture(shadowMap, vec3(_151 + vec2(_148, _152), _145))) + texture(shadowMap, vec3(_151 + vec2(_152, _148), _145))) + texture(shadowMap, vec3(_151 + vec2(_148), _145))) * 0.25);
        break;
    } while(false);
    vec3 _185;
    _185 = ambientLight + ((sunColor * (max(_95, 0.0) + (pow(max(dot(_83, normalize(_90 + _87)), 0.0), shininess) * specularStrength))) * (1.0 - _180));
    vec3 _186;
    int _188 = 0;
    for (;;)
    {
        bool _198;
        if (_188 < 8)
        {
            _198 = _188 < pointLightCount;
        }
        else
        {
            _198 = false;
        }
        if (_198)
        {
            vec3 _202 = pointLightPosition[_188] - pass_TEXCOORD0;
            float _203 = length(_202);
            if (_203 < pointLightRange[_188])
            {
                float _211 = clamp(1.0 - (_203 / pointLightRange[_188]), 0.0, 1.0);
                vec3 _213 = _202 / vec3(_203);
                _186 = _185 + ((pointLightColor[_188] * (max(dot(_83, _213), 0.0) + (pow(max(dot(_83, normalize(_213 + _87)), 0.0), shininess) * specularStrength))) * (_211 * _211));
            }
            else
            {
                _186 = _185;
            }
            _185 = _186;
            _188++;
            continue;
        }
        else
        {
            break;
        }
    }
    finalColor = vec4(_82.xyz * _185, _82.w);
}
