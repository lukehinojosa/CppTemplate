// Made from lit_plain.frag.hlsl by tools/build_shaders.py; edit that file instead. 43e44a81188af6eb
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
uniform float reflectionRows;
uniform int skyRow;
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
uniform float openAmount;
uniform vec3 openLevel;
uniform float openPad1;
uniform vec3 openBelow;
uniform float openPad2;
uniform vec3 fogColor;
uniform float fogThickness;
uniform vec3 fogSunColor;
uniform float fogThinning;
uniform vec3 fogGlow;
uniform float fogFloor;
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
    vec4 _185 = texture(texture0, pass_TEXCOORD1);
    vec4 _189 = (_185 * colDiffuse) * pass_TEXCOORD2;
    vec3 _190 = _189.xyz;
    vec3 _195 = _190 * ((_190 * ((_190 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _200 = normalize(pass_TEXCOORD3);
    vec3 _204 = normalize(viewPos - pass_TEXCOORD0);
    float _217;
    if ((surfaceMaps & 1) != 0)
    {
        _217 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _217 = surfaceNumbers.x;
    }
    float _228;
    if ((surfaceMaps & 4) != 0)
    {
        _228 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _228 = surfaceNumbers.y;
    }
    float _238;
    if ((surfaceMaps & 8) != 0)
    {
        _238 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _238 = 1.0;
    }
    vec3 _290;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _253 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _254 = dFdx(pass_TEXCOORD0);
        vec2 _256 = dFdx(pass_TEXCOORD1);
        vec2 _257 = dFdy(pass_TEXCOORD1);
        vec3 _258 = cross(dFdy(pass_TEXCOORD0), _200);
        vec3 _259 = cross(_200, _254);
        vec3 _264 = (_258 * _256.x) + (_259 * _257.x);
        vec3 _269 = (_258 * _256.y) + (_259 * _257.y);
        float _278 = inversesqrt(max(max(dot(_264, _264), dot(_269, _269)), 9.9999996826552253889678874634872e-21)) * ((dot(_254, _258) < 0.0) ? (-1.0) : 1.0);
        _290 = normalize((((_264 * _278) * _253.x) - ((_269 * _278) * _253.y)) + (_200 * _253.z));
    }
    else
    {
        _290 = _200;
    }
    float _291 = clamp(_228, 0.07999999821186065673828125, 1.0);
    vec3 _292 = dFdx(_290);
    vec3 _293 = dFdy(_290);
    float _298 = _291 * _291;
    float _304 = sqrt(sqrt(clamp((_298 * _298) + min(0.25 * (dot(_292, _292) + dot(_293, _293)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _306 = _195 * (1.0 - _217);
    vec3 _308 = mix(vec3(0.039999999105930328369140625), _195, vec3(_217));
    vec3 _313 = normalize(sunDirection);
    float _314 = _304 * _304;
    float _315 = max(_314, 0.02999999932944774627685546875);
    vec3 _316 = _290 * _290;
    vec3 _340 = (((ambientCube[int(_290.x < 0.0)] * _316.x) + (ambientCube[(_290.y < 0.0) ? 3 : 2] * _316.y)) + (ambientCube[(_290.z < 0.0) ? 5 : 4] * _316.z)).xyz;
    float _388;
    vec3 _389;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _349 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _354 = _200 * _200;
        vec3 _382 = ((_349 * _349) * bakedRange) * clamp(_340 / max((((ambientCube[int(_200.x < 0.0)] * _354.x) + (ambientCube[(_200.y < 0.0) ? 3 : 2] * _354.y)) + (ambientCube[(_200.z < 0.0) ? 5 : 4] * _354.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _388 = clamp(dot(_382, vec3(0.333000004291534423828125)) / max(dot(_340, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _389 = _382;
    }
    else
    {
        _388 = 1.0;
        _389 = _340;
    }
    vec3 _391 = reflect(-_204, _290);
    vec4 _393 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _304) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _394 = _393.x;
    vec2 _404 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_394 * _394, exp2((-9.27999973297119140625) * max(dot(_290, _204), 0.001000000047497451305389404296875))) * _394) + _393.y)) + _393.zw;
    vec3 _463;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _422 = _391 * _391;
            _463 = (((ambientCube[int(_391.x < 0.0)] * _422.x) + (ambientCube[(_391.y < 0.0) ? 3 : 2] * _422.y)) + (ambientCube[(_391.z < 0.0) ? 5 : 4] * _422.z)).xyz;
            break;
        }
        float _451 = _391.y;
        _463 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_451, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _314, 0.0199999995529651641845703125 + _314, _451)));
        break;
    } while(false);
    vec3 _467 = ((_389 * _306) + ((_463 * _388) * ((_308 * _404.x) + vec3(_404.y * clamp(50.0 * _308.y, 0.0, 1.0))))) * _238;
    vec3 _644;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _477 = normalize(_313 + _204);
        vec3 _478 = cross(_290, _477);
        float _480 = clamp(dot(_313, _477), 0.0, 1.0);
        float _483 = clamp(dot(_290, _477), 0.0, 1.0) * _315;
        float _487 = _315 / (dot(_478, _478) + (_483 * _483));
        float _640;
        do
        {
            vec3 _508 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _509 = dFdx(_508);
            vec3 _510 = dFdy(_508);
            if (shadowsEnabled == 0)
            {
                _640 = 0.0;
                break;
            }
            float _516 = dot(_200, _313);
            if (_516 <= 0.0)
            {
                _640 = 1.0;
                break;
            }
            float _520 = _508.z;
            bool _527;
            if (_520 <= 1.0)
            {
                _527 = any(lessThan(_508.xy, vec2(0.0)));
            }
            else
            {
                _527 = true;
            }
            bool _534;
            if (!_527)
            {
                _534 = any(greaterThan(_508.xy, vec2(1.0)));
            }
            else
            {
                _534 = true;
            }
            if (_534)
            {
                _640 = 0.0;
                break;
            }
            float _548 = _520 - (shadowTexelDepth * (1.0 + (2.5 * min(sqrt(1.0 - min(_516 * _516, 1.0)) / _516, 8.0))));
            float _551 = shadowTexel * 0.75;
            vec2 _559 = abs(_509.xy) + abs(_510.xy);
            float _563 = max(max(_559.x, _559.y), 1.0000000116860974230803549289703e-07);
            float _566 = min(1.0, (10.0 * shadowTexel) / _563);
            float _567 = 0.560000002384185791015625 * _566;
            vec3 _568 = _509 * _567;
            float _569 = 0.189999997615814208984375 * _566;
            vec3 _570 = _509 * _569;
            vec3 _571 = _510 * _567;
            vec3 _572 = _510 * _569;
            float _574 = shadowTexel * (-0.75);
            vec3 _576 = (_570 + _571) + vec3(_574, _574, 0.0);
            vec2 _579 = vec3(_508.xy, _548).xy;
            vec3 _589 = (_568 - _572) + vec3(_551, _574, 0.0);
            vec3 _602 = (_572 - _568) + vec3(_574, _551, 0.0);
            vec3 _615 = (vec3(_551, _551, 0.0) - _570) - _571;
            float _627 = 2.5 * shadowTexel;
            _640 = 1.0 - clamp(((((((texture(shadowMap, vec3(_579 + _576.xy, _548 + min(_576.z, 0.0))) + texture(shadowMap, vec3(_579 + _589.xy, _548 + min(_589.z, 0.0)))) + texture(shadowMap, vec3(_579 + _602.xy, _548 + min(_602.z, 0.0)))) + texture(shadowMap, vec3(_579 + _615.xy, _548 + min(_615.z, 0.0)))) * 0.25) - 0.5) * mix(1.0, _627 / clamp(1.5 * _563, shadowTexel * 0.3125, _627), shadowSharpness)) + 0.5, 0.0, 1.0);
            break;
        } while(false);
        _644 = _467 + (((sunColor * clamp(dot(_290, _313), 0.0, 1.0)) * (_306 + (_308 * min((_487 * _487) / (max(_480 * _480, 0.100000001490116119384765625) * ((_315 * 4.0) + 2.0)), 64.0)))) * (1.0 - _640));
    }
    else
    {
        _644 = _467;
    }
    vec3 _646;
    _646 = _644;
    vec3 _647;
    int _649 = 0;
    for (;;)
    {
        bool _659;
        if (_649 < 32)
        {
            _659 = _649 < lightCount;
        }
        else
        {
            _659 = false;
        }
        if (_659)
        {
            vec3 _664 = lightPlace[_649].xyz - pass_TEXCOORD0;
            float _665 = dot(_664, _664);
            float _668 = lightPlace[_649].w * lightPlace[_649].w;
            if (_665 < _668)
            {
                int _679 = int(lightColor[_649].w);
                int _680 = _679 & 3;
                vec3 _693;
                if (_680 >= 2)
                {
                    _693 = _664 + (lightSide[_649].xyz * clamp((-dot(_664, lightSide[_649].xyz)) / max(dot(lightSide[_649].xyz, lightSide[_649].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _693 = _664;
                }
                float _694 = dot(_693, _693);
                vec3 _697 = _693 * inversesqrt(max(_694, 9.9999999747524270787835121154785e-07));
                float _698 = _665 / _668;
                float _701 = clamp(1.0 - (_698 * _698), 0.0, 1.0);
                float _707 = (_701 * _701) / max(_694, max(lightAim[_649].w * lightAim[_649].w, 0.00999999977648258209228515625));
                float _731;
                if (_680 == 1)
                {
                    float _719 = clamp((dot(-_697, lightAim[_649].xyz) - lightSide[_649].x) * lightSide[_649].y, 0.0, 1.0);
                    _731 = _707 * (_719 * _719);
                }
                else
                {
                    float _730;
                    if (_680 == 2)
                    {
                        _730 = _707 * clamp(-dot(_697, lightAim[_649].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _730 = _707;
                    }
                    _731 = _730;
                }
                bvec3 _734 = bvec3((_679 & 64) != 0);
                vec3 _742 = normalize(_697 + _204);
                vec3 _743 = cross(_290, _742);
                float _745 = clamp(dot(_697, _742), 0.0, 1.0);
                float _748 = clamp(dot(_290, _742), 0.0, 1.0) * _315;
                float _752 = _315 / (dot(_743, _743) + (_748 * _748));
                _647 = _646 + ((min(lightColor[_649].xyz * _731, vec3(1000.0)) * clamp(dot(_290, _697), 0.0, 1.0)) * (vec3(_734.x ? vec3(0.0).x : _306.x, _734.y ? vec3(0.0).y : _306.y, _734.z ? vec3(0.0).z : _306.z) + (_308 * min((_752 * _752) / (max(_745 * _745, 0.100000001490116119384765625) * ((_315 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _647 = _646;
            }
            _646 = _647;
            _649++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _784;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _777 = texture(texture5, pass_TEXCOORD1).xyz;
        _784 = surfaceGlow.xyz * (_777 * ((_777 * ((_777 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _784 = surfaceGlow.xyz;
    }
    vec3 _788 = (_646 + _784) * exposure;
    vec3 _826;
    if (isUnbounded != 0)
    {
        _826 = _788;
    }
    else
    {
        vec3 _825;
        do
        {
            float _801 = max(_788.x, max(_788.y, _788.z));
            if (_801 < 0.7599999904632568359375)
            {
                _825 = _788;
                break;
            }
            float _807 = 1.0 - (0.0576000027358531951904296875 / (_801 + (-0.519999980926513671875)));
            _825 = mix(mix(vec3(_807), (_788 * _807) / vec3(_801), vec3(1.0 / ((0.1500000059604644775390625 * (_801 - _807)) + 1.0))), mix(_788, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_788, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _788)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _826 = _825;
    }
    vec3 _898;
    do
    {
        if (fogThickness <= 0.0)
        {
            _898 = _826;
            break;
        }
        vec3 _834 = pass_TEXCOORD0 - viewPos;
        vec2 _835 = _834.xz;
        float _840 = sqrt(dot(_835, _835) * dot(sunDirection.xz, sunDirection.xz));
        float _848;
        if (_840 > 9.9999997473787516355514526367188e-05)
        {
            _848 = clamp(dot(_835, sunDirection.xz) / _840, 0.0, 1.0);
        }
        else
        {
            _848 = 0.0;
        }
        float _870 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _875 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _876 = _875 - _870;
        float _890;
        if (abs(_876) > 0.001000000047497451305389404296875)
        {
            _890 = (exp(-_870) - exp(-_875)) / _876;
        }
        else
        {
            _890 = exp(-_870);
        }
        _898 = mix(mix(fogColor, fogSunColor, vec3(_848)) + (fogGlow * pow(clamp(dot(normalize(_834), sunDirection), 0.0, 1.0), 12.0)), _826, vec3(exp(((-fogThickness) * length(_834)) * _890)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_898, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _189.w);
}
