// Made from lit_plain_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 3dbe591c4e55dea8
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
    float _182 = _181.w;
    if (_182 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _188 = _181.xyz;
    vec3 _193 = _188 * ((_188 * ((_188 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _198 = normalize(pass_TEXCOORD3);
    vec3 _202 = normalize(viewPos - pass_TEXCOORD0);
    float _215;
    if ((surfaceMaps & 1) != 0)
    {
        _215 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _215 = surfaceNumbers.x;
    }
    float _226;
    if ((surfaceMaps & 4) != 0)
    {
        _226 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _226 = surfaceNumbers.y;
    }
    float _236;
    if ((surfaceMaps & 8) != 0)
    {
        _236 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _236 = 1.0;
    }
    vec3 _288;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _251 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _252 = dFdx(pass_TEXCOORD0);
        vec2 _254 = dFdx(pass_TEXCOORD1);
        vec2 _255 = dFdy(pass_TEXCOORD1);
        vec3 _256 = cross(dFdy(pass_TEXCOORD0), _198);
        vec3 _257 = cross(_198, _252);
        vec3 _262 = (_256 * _254.x) + (_257 * _255.x);
        vec3 _267 = (_256 * _254.y) + (_257 * _255.y);
        float _276 = inversesqrt(max(max(dot(_262, _262), dot(_267, _267)), 9.9999996826552253889678874634872e-21)) * ((dot(_252, _256) < 0.0) ? (-1.0) : 1.0);
        _288 = normalize((((_262 * _276) * _251.x) - ((_267 * _276) * _251.y)) + (_198 * _251.z));
    }
    else
    {
        _288 = _198;
    }
    float _289 = clamp(_226, 0.07999999821186065673828125, 1.0);
    vec3 _290 = dFdx(_288);
    vec3 _291 = dFdy(_288);
    float _296 = _289 * _289;
    float _302 = sqrt(sqrt(clamp((_296 * _296) + min(0.25 * (dot(_290, _290) + dot(_291, _291)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _304 = _193 * (1.0 - _215);
    vec3 _306 = mix(vec3(0.039999999105930328369140625), _193, vec3(_215));
    vec3 _311 = normalize(sunDirection);
    float _312 = _302 * _302;
    float _313 = max(_312, 0.02999999932944774627685546875);
    vec3 _314 = _288 * _288;
    vec3 _338 = (((ambientCube[int(_288.x < 0.0)] * _314.x) + (ambientCube[(_288.y < 0.0) ? 3 : 2] * _314.y)) + (ambientCube[(_288.z < 0.0) ? 5 : 4] * _314.z)).xyz;
    float _386;
    vec3 _387;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _347 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _352 = _198 * _198;
        vec3 _380 = ((_347 * _347) * bakedRange) * clamp(_338 / max((((ambientCube[int(_198.x < 0.0)] * _352.x) + (ambientCube[(_198.y < 0.0) ? 3 : 2] * _352.y)) + (ambientCube[(_198.z < 0.0) ? 5 : 4] * _352.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _386 = clamp(dot(_380, vec3(0.333000004291534423828125)) / max(dot(_338, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _387 = _380;
    }
    else
    {
        _386 = 1.0;
        _387 = _338;
    }
    vec3 _389 = reflect(-_202, _288);
    vec4 _391 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _302) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _392 = _391.x;
    vec2 _402 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_392 * _392, exp2((-9.27999973297119140625) * max(dot(_288, _202), 0.001000000047497451305389404296875))) * _392) + _391.y)) + _391.zw;
    vec3 _461;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _420 = _389 * _389;
            _461 = (((ambientCube[int(_389.x < 0.0)] * _420.x) + (ambientCube[(_389.y < 0.0) ? 3 : 2] * _420.y)) + (ambientCube[(_389.z < 0.0) ? 5 : 4] * _420.z)).xyz;
            break;
        }
        float _449 = _389.y;
        _461 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_449, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _312, 0.0199999995529651641845703125 + _312, _449)));
        break;
    } while(false);
    vec3 _465 = ((_387 * _304) + ((_461 * _386) * ((_306 * _402.x) + vec3(_402.y * clamp(50.0 * _306.y, 0.0, 1.0))))) * _236;
    vec3 _642;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _475 = normalize(_311 + _202);
        vec3 _476 = cross(_288, _475);
        float _478 = clamp(dot(_311, _475), 0.0, 1.0);
        float _481 = clamp(dot(_288, _475), 0.0, 1.0) * _313;
        float _485 = _313 / (dot(_476, _476) + (_481 * _481));
        float _638;
        do
        {
            vec3 _506 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _507 = dFdx(_506);
            vec3 _508 = dFdy(_506);
            if (shadowsEnabled == 0)
            {
                _638 = 0.0;
                break;
            }
            float _514 = dot(_198, _311);
            if (_514 <= 0.0)
            {
                _638 = 1.0;
                break;
            }
            float _518 = _506.z;
            bool _525;
            if (_518 <= 1.0)
            {
                _525 = any(lessThan(_506.xy, vec2(0.0)));
            }
            else
            {
                _525 = true;
            }
            bool _532;
            if (!_525)
            {
                _532 = any(greaterThan(_506.xy, vec2(1.0)));
            }
            else
            {
                _532 = true;
            }
            if (_532)
            {
                _638 = 0.0;
                break;
            }
            float _546 = _518 - (shadowTexelDepth * (1.0 + (2.5 * min(sqrt(1.0 - min(_514 * _514, 1.0)) / _514, 8.0))));
            float _549 = shadowTexel * 0.75;
            vec2 _557 = abs(_507.xy) + abs(_508.xy);
            float _561 = max(max(_557.x, _557.y), 1.0000000116860974230803549289703e-07);
            float _564 = min(1.0, (10.0 * shadowTexel) / _561);
            float _565 = 0.560000002384185791015625 * _564;
            vec3 _566 = _507 * _565;
            float _567 = 0.189999997615814208984375 * _564;
            vec3 _568 = _507 * _567;
            vec3 _569 = _508 * _565;
            vec3 _570 = _508 * _567;
            float _572 = shadowTexel * (-0.75);
            vec3 _574 = (_568 + _569) + vec3(_572, _572, 0.0);
            vec2 _577 = vec3(_506.xy, _546).xy;
            vec3 _587 = (_566 - _570) + vec3(_549, _572, 0.0);
            vec3 _600 = (_570 - _566) + vec3(_572, _549, 0.0);
            vec3 _613 = (vec3(_549, _549, 0.0) - _568) - _569;
            float _625 = 2.5 * shadowTexel;
            _638 = 1.0 - clamp(((((((texture(shadowMap, vec3(_577 + _574.xy, _546 + min(_574.z, 0.0))) + texture(shadowMap, vec3(_577 + _587.xy, _546 + min(_587.z, 0.0)))) + texture(shadowMap, vec3(_577 + _600.xy, _546 + min(_600.z, 0.0)))) + texture(shadowMap, vec3(_577 + _613.xy, _546 + min(_613.z, 0.0)))) * 0.25) - 0.5) * mix(1.0, _625 / clamp(1.5 * _561, shadowTexel * 0.3125, _625), shadowSharpness)) + 0.5, 0.0, 1.0);
            break;
        } while(false);
        _642 = _465 + (((sunColor * clamp(dot(_288, _311), 0.0, 1.0)) * (_304 + (_306 * min((_485 * _485) / (max(_478 * _478, 0.100000001490116119384765625) * ((_313 * 4.0) + 2.0)), 64.0)))) * (1.0 - _638));
    }
    else
    {
        _642 = _465;
    }
    vec3 _644;
    _644 = _642;
    vec3 _645;
    int _647 = 0;
    for (;;)
    {
        bool _657;
        if (_647 < 32)
        {
            _657 = _647 < lightCount;
        }
        else
        {
            _657 = false;
        }
        if (_657)
        {
            vec3 _662 = lightPlace[_647].xyz - pass_TEXCOORD0;
            float _663 = dot(_662, _662);
            float _666 = lightPlace[_647].w * lightPlace[_647].w;
            if (_663 < _666)
            {
                int _677 = int(lightColor[_647].w);
                int _678 = _677 & 3;
                vec3 _691;
                if (_678 >= 2)
                {
                    _691 = _662 + (lightSide[_647].xyz * clamp((-dot(_662, lightSide[_647].xyz)) / max(dot(lightSide[_647].xyz, lightSide[_647].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _691 = _662;
                }
                float _692 = dot(_691, _691);
                vec3 _695 = _691 * inversesqrt(max(_692, 9.9999999747524270787835121154785e-07));
                float _696 = _663 / _666;
                float _699 = clamp(1.0 - (_696 * _696), 0.0, 1.0);
                float _705 = (_699 * _699) / max(_692, max(lightAim[_647].w * lightAim[_647].w, 0.00999999977648258209228515625));
                float _729;
                if (_678 == 1)
                {
                    float _717 = clamp((dot(-_695, lightAim[_647].xyz) - lightSide[_647].x) * lightSide[_647].y, 0.0, 1.0);
                    _729 = _705 * (_717 * _717);
                }
                else
                {
                    float _728;
                    if (_678 == 2)
                    {
                        _728 = _705 * clamp(-dot(_695, lightAim[_647].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _728 = _705;
                    }
                    _729 = _728;
                }
                bvec3 _732 = bvec3((_677 & 64) != 0);
                vec3 _740 = normalize(_695 + _202);
                vec3 _741 = cross(_288, _740);
                float _743 = clamp(dot(_695, _740), 0.0, 1.0);
                float _746 = clamp(dot(_288, _740), 0.0, 1.0) * _313;
                float _750 = _313 / (dot(_741, _741) + (_746 * _746));
                _645 = _644 + ((min(lightColor[_647].xyz * _729, vec3(1000.0)) * clamp(dot(_288, _695), 0.0, 1.0)) * (vec3(_732.x ? vec3(0.0).x : _304.x, _732.y ? vec3(0.0).y : _304.y, _732.z ? vec3(0.0).z : _304.z) + (_306 * min((_750 * _750) / (max(_743 * _743, 0.100000001490116119384765625) * ((_313 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _645 = _644;
            }
            _644 = _645;
            _647++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _782;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _775 = texture(texture5, pass_TEXCOORD1).xyz;
        _782 = surfaceGlow.xyz * (_775 * ((_775 * ((_775 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _782 = surfaceGlow.xyz;
    }
    vec3 _786 = (_644 + _782) * exposure;
    vec3 _824;
    if (isUnbounded != 0)
    {
        _824 = _786;
    }
    else
    {
        vec3 _823;
        do
        {
            float _799 = max(_786.x, max(_786.y, _786.z));
            if (_799 < 0.7599999904632568359375)
            {
                _823 = _786;
                break;
            }
            float _805 = 1.0 - (0.0576000027358531951904296875 / (_799 + (-0.519999980926513671875)));
            _823 = mix(mix(vec3(_805), (_786 * _805) / vec3(_799), vec3(1.0 / ((0.1500000059604644775390625 * (_799 - _805)) + 1.0))), mix(_786, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_786, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _786)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _824 = _823;
    }
    finalColor = vec4(max((pow(max(_824, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _182);
}
