// Made from lit_plain.frag.hlsl by tools/build_shaders.py; edit that file instead. c1bd42aa013dadb0
uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
uniform vec3 viewPos;
uniform int surfaceMaps;
uniform vec3 viewForward;
uniform float exposure;
uniform int isUnbounded;
uniform int shadowsEnabled;
uniform float shadowTexel;
uniform float shadowSharpness;
uniform vec4 nookPlace;
uniform vec2 nookTexel;
uniform float shadowTexelDepth;
uniform float lightShadowTexel;
uniform vec4 rayPlace;
uniform vec2 raySize;
uniform vec2 rayPad;
uniform int roomCount;
uniform float reflectionSize;
uniform vec2 roomPad;
uniform vec4 roomPlace[4];
uniform vec4 roomLow[4];
uniform vec4 roomHigh[4];
uniform vec4 lightShadowPlace[8];
uniform vec4 ambientCube[6];
uniform vec3 sunDirection;
uniform float sunSize;
uniform vec3 sunColor;
uniform float bakedRange;
uniform vec3 skyAbove;
uniform int lightCount;
uniform vec3 skyLevel;
uniform int rayParts;
uniform vec3 skyBelow;
uniform float raySeed;
uniform vec3 openAbove;
uniform float openPad0;
uniform vec3 openLevel;
uniform float openPad1;
uniform vec3 openBelow;
uniform float openPad2;
uniform vec4 lightPlace[32];
uniform vec4 lightColor[32];
uniform vec4 lightAim[32];
uniform vec4 lightSide[32];

uniform sampler2D texture0;
uniform sampler2D texture1;
uniform sampler2D texture3;
uniform sampler2D texture4;
uniform sampler2D texture2;
uniform sampler2D bakedMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D texture5;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
in vec4 pass_TEXCOORD2;
in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _177 = texture(texture0, pass_TEXCOORD1);
    vec4 _181 = (_177 * colDiffuse) * pass_TEXCOORD2;
    vec3 _182 = _181.xyz;
    vec3 _187 = _182 * ((_182 * ((_182 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _192 = normalize(pass_TEXCOORD3);
    vec3 _196 = normalize(viewPos - pass_TEXCOORD0);
    float _209;
    if ((surfaceMaps & 1) != 0)
    {
        _209 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _209 = surfaceNumbers.x;
    }
    float _220;
    if ((surfaceMaps & 4) != 0)
    {
        _220 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _220 = surfaceNumbers.y;
    }
    float _230;
    if ((surfaceMaps & 8) != 0)
    {
        _230 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _230 = 1.0;
    }
    vec3 _282;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _245 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _246 = dFdx(pass_TEXCOORD0);
        vec2 _248 = dFdx(pass_TEXCOORD1);
        vec2 _249 = dFdy(pass_TEXCOORD1);
        vec3 _250 = cross(dFdy(pass_TEXCOORD0), _192);
        vec3 _251 = cross(_192, _246);
        vec3 _256 = (_250 * _248.x) + (_251 * _249.x);
        vec3 _261 = (_250 * _248.y) + (_251 * _249.y);
        float _270 = inversesqrt(max(max(dot(_256, _256), dot(_261, _261)), 9.9999996826552253889678874634872e-21)) * ((dot(_246, _250) < 0.0) ? (-1.0) : 1.0);
        _282 = normalize((((_256 * _270) * _245.x) - ((_261 * _270) * _245.y)) + (_192 * _245.z));
    }
    else
    {
        _282 = _192;
    }
    float _283 = clamp(_220, 0.07999999821186065673828125, 1.0);
    vec3 _284 = dFdx(_282);
    vec3 _285 = dFdy(_282);
    float _290 = _283 * _283;
    float _296 = sqrt(sqrt(clamp((_290 * _290) + min(0.25 * (dot(_284, _284) + dot(_285, _285)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _298 = _187 * (1.0 - _209);
    vec3 _300 = mix(vec3(0.039999999105930328369140625), _187, vec3(_209));
    vec3 _305 = normalize(sunDirection);
    float _306 = _296 * _296;
    float _307 = max(_306, 0.02999999932944774627685546875);
    vec3 _308 = _282 * _282;
    vec3 _332 = (((ambientCube[int(_282.x < 0.0)] * _308.x) + (ambientCube[(_282.y < 0.0) ? 3 : 2] * _308.y)) + (ambientCube[(_282.z < 0.0) ? 5 : 4] * _308.z)).xyz;
    float _380;
    vec3 _381;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _341 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _346 = _192 * _192;
        vec3 _374 = ((_341 * _341) * bakedRange) * clamp(_332 / max((((ambientCube[int(_192.x < 0.0)] * _346.x) + (ambientCube[(_192.y < 0.0) ? 3 : 2] * _346.y)) + (ambientCube[(_192.z < 0.0) ? 5 : 4] * _346.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _380 = clamp(dot(_374, vec3(0.333000004291534423828125)) / max(dot(_332, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _381 = _374;
    }
    else
    {
        _380 = 1.0;
        _381 = _332;
    }
    vec3 _383 = reflect(-_196, _282);
    vec4 _385 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _296) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _386 = _385.x;
    vec2 _396 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_386 * _386, exp2((-9.27999973297119140625) * max(dot(_282, _196), 0.001000000047497451305389404296875))) * _386) + _385.y)) + _385.zw;
    vec3 _455;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _414 = _383 * _383;
            _455 = (((ambientCube[int(_383.x < 0.0)] * _414.x) + (ambientCube[(_383.y < 0.0) ? 3 : 2] * _414.y)) + (ambientCube[(_383.z < 0.0) ? 5 : 4] * _414.z)).xyz;
            break;
        }
        float _443 = _383.y;
        _455 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_443, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _306, 0.0199999995529651641845703125 + _306, _443)));
        break;
    } while(false);
    vec3 _459 = ((_381 * _298) + ((_455 * _380) * ((_300 * _396.x) + vec3(_396.y * clamp(50.0 * _300.y, 0.0, 1.0))))) * _230;
    vec3 _636;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _469 = normalize(_305 + _196);
        vec3 _470 = cross(_282, _469);
        float _472 = clamp(dot(_305, _469), 0.0, 1.0);
        float _475 = clamp(dot(_282, _469), 0.0, 1.0) * _307;
        float _479 = _307 / (dot(_470, _470) + (_475 * _475));
        float _632;
        do
        {
            vec3 _500 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _501 = dFdx(_500);
            vec3 _502 = dFdy(_500);
            if (shadowsEnabled == 0)
            {
                _632 = 0.0;
                break;
            }
            float _508 = dot(_192, _305);
            if (_508 <= 0.0)
            {
                _632 = 1.0;
                break;
            }
            float _512 = _500.z;
            bool _519;
            if (_512 <= 1.0)
            {
                _519 = any(lessThan(_500.xy, vec2(0.0)));
            }
            else
            {
                _519 = true;
            }
            bool _526;
            if (!_519)
            {
                _526 = any(greaterThan(_500.xy, vec2(1.0)));
            }
            else
            {
                _526 = true;
            }
            if (_526)
            {
                _632 = 0.0;
                break;
            }
            float _540 = _512 - (shadowTexelDepth * (1.0 + (2.5 * min(sqrt(1.0 - min(_508 * _508, 1.0)) / _508, 8.0))));
            float _543 = shadowTexel * 0.75;
            vec2 _551 = abs(_501.xy) + abs(_502.xy);
            float _555 = max(max(_551.x, _551.y), 1.0000000116860974230803549289703e-07);
            float _558 = min(1.0, (10.0 * shadowTexel) / _555);
            float _559 = 0.560000002384185791015625 * _558;
            vec3 _560 = _501 * _559;
            float _561 = 0.189999997615814208984375 * _558;
            vec3 _562 = _501 * _561;
            vec3 _563 = _502 * _559;
            vec3 _564 = _502 * _561;
            float _566 = shadowTexel * (-0.75);
            vec3 _568 = (_562 + _563) + vec3(_566, _566, 0.0);
            vec2 _571 = vec3(_500.xy, _540).xy;
            vec3 _581 = (_560 - _564) + vec3(_543, _566, 0.0);
            vec3 _594 = (_564 - _560) + vec3(_566, _543, 0.0);
            vec3 _607 = (vec3(_543, _543, 0.0) - _562) - _563;
            float _619 = 2.5 * shadowTexel;
            _632 = 1.0 - clamp(((((((texture(shadowMap, vec3(_571 + _568.xy, _540 + min(_568.z, 0.0))) + texture(shadowMap, vec3(_571 + _581.xy, _540 + min(_581.z, 0.0)))) + texture(shadowMap, vec3(_571 + _594.xy, _540 + min(_594.z, 0.0)))) + texture(shadowMap, vec3(_571 + _607.xy, _540 + min(_607.z, 0.0)))) * 0.25) - 0.5) * mix(1.0, _619 / clamp(1.5 * _555, shadowTexel * 0.3125, _619), shadowSharpness)) + 0.5, 0.0, 1.0);
            break;
        } while(false);
        _636 = _459 + (((sunColor * clamp(dot(_282, _305), 0.0, 1.0)) * (_298 + (_300 * min((_479 * _479) / (max(_472 * _472, 0.100000001490116119384765625) * ((_307 * 4.0) + 2.0)), 64.0)))) * (1.0 - _632));
    }
    else
    {
        _636 = _459;
    }
    vec3 _638;
    _638 = _636;
    vec3 _639;
    int _641 = 0;
    for (;;)
    {
        bool _651;
        if (_641 < 32)
        {
            _651 = _641 < lightCount;
        }
        else
        {
            _651 = false;
        }
        if (_651)
        {
            vec3 _656 = lightPlace[_641].xyz - pass_TEXCOORD0;
            float _657 = dot(_656, _656);
            float _660 = lightPlace[_641].w * lightPlace[_641].w;
            if (_657 < _660)
            {
                int _671 = int(lightColor[_641].w);
                int _672 = _671 & 3;
                vec3 _685;
                if (_672 >= 2)
                {
                    _685 = _656 + (lightSide[_641].xyz * clamp((-dot(_656, lightSide[_641].xyz)) / max(dot(lightSide[_641].xyz, lightSide[_641].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _685 = _656;
                }
                float _686 = dot(_685, _685);
                vec3 _689 = _685 * inversesqrt(max(_686, 9.9999999747524270787835121154785e-07));
                float _690 = _657 / _660;
                float _693 = clamp(1.0 - (_690 * _690), 0.0, 1.0);
                float _699 = (_693 * _693) / max(_686, max(lightAim[_641].w * lightAim[_641].w, 0.00999999977648258209228515625));
                float _723;
                if (_672 == 1)
                {
                    float _711 = clamp((dot(-_689, lightAim[_641].xyz) - lightSide[_641].x) * lightSide[_641].y, 0.0, 1.0);
                    _723 = _699 * (_711 * _711);
                }
                else
                {
                    float _722;
                    if (_672 == 2)
                    {
                        _722 = _699 * clamp(-dot(_689, lightAim[_641].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _722 = _699;
                    }
                    _723 = _722;
                }
                bvec3 _726 = bvec3((_671 & 64) != 0);
                vec3 _734 = normalize(_689 + _196);
                vec3 _735 = cross(_282, _734);
                float _737 = clamp(dot(_689, _734), 0.0, 1.0);
                float _740 = clamp(dot(_282, _734), 0.0, 1.0) * _307;
                float _744 = _307 / (dot(_735, _735) + (_740 * _740));
                _639 = _638 + ((min(lightColor[_641].xyz * _723, vec3(1000.0)) * clamp(dot(_282, _689), 0.0, 1.0)) * (vec3(_726.x ? vec3(0.0).x : _298.x, _726.y ? vec3(0.0).y : _298.y, _726.z ? vec3(0.0).z : _298.z) + (_300 * min((_744 * _744) / (max(_737 * _737, 0.100000001490116119384765625) * ((_307 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _639 = _638;
            }
            _638 = _639;
            _641++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _776;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _769 = texture(texture5, pass_TEXCOORD1).xyz;
        _776 = surfaceGlow.xyz * (_769 * ((_769 * ((_769 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _776 = surfaceGlow.xyz;
    }
    vec3 _780 = (_638 + _776) * exposure;
    vec3 _818;
    if (isUnbounded != 0)
    {
        _818 = _780;
    }
    else
    {
        vec3 _817;
        do
        {
            float _793 = max(_780.x, max(_780.y, _780.z));
            if (_793 < 0.7599999904632568359375)
            {
                _817 = _780;
                break;
            }
            float _799 = 1.0 - (0.0576000027358531951904296875 / (_793 + (-0.519999980926513671875)));
            _817 = mix(mix(vec3(_799), (_780 * _799) / vec3(_793), vec3(1.0 / ((0.1500000059604644775390625 * (_793 - _799)) + 1.0))), mix(_780, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_780, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _780)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _818 = _817;
    }
    finalColor = vec4(max((pow(max(_818, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _181.w);
}
