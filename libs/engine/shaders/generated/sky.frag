// Made from sky.frag.hlsl by tools/build_shaders.py; edit that file instead. f13697c22e309553
uniform vec3 sunDirection;
uniform vec2 sunHeading;
uniform vec3 zenith;
uniform vec3 horizon;
uniform vec3 below;
uniform vec3 sunsetColor;
uniform float sunsetAmount;
uniform vec3 sunGlow;
uniform float discAmount;
uniform float pictureAmount;
uniform float pictureTurn;
uniform vec3 eye;
uniform float skyPad;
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

uniform sampler2D texture0;

in vec3 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _369;
    do
    {
        vec3 _89 = normalize(pass_TEXCOORD0);
        if (pictureAmount > 0.0)
        {
            vec3 _113 = textureLod(texture0, vec2(((atan(_89.x, -_89.z) * 0.15915493667125701904296875) + 0.5) + pictureTurn, acos(clamp(_89.y, -1.0, 1.0)) * 0.3183098733425140380859375), 0.0).xyz;
            vec3 _121;
            if (discAmount > 0.0)
            {
                _121 = _113;
            }
            else
            {
                _121 = min(_113, vec3(8.0));
            }
            vec3 _122 = _121 * pictureAmount;
            vec3 _126 = eye + (_89 * 60000.0);
            vec3 _199;
            do
            {
                if (fogThickness <= 0.0)
                {
                    _199 = _122;
                    break;
                }
                vec3 _134 = _126 - eye;
                vec2 _135 = _134.xz;
                float _142 = sqrt(dot(_135, _135) * dot(sunDirection.xz, sunDirection.xz));
                float _150;
                if (_142 > 9.9999997473787516355514526367188e-05)
                {
                    _150 = clamp(dot(_135, sunDirection.xz) / _142, 0.0, 1.0);
                }
                else
                {
                    _150 = 0.0;
                }
                float _176 = max((eye.y - fogFloor) * fogThinning, -4.0);
                float _179 = max((_126.y - fogFloor) * fogThinning, -4.0);
                float _180 = _179 - _176;
                float _194;
                if (abs(_180) > 0.001000000047497451305389404296875)
                {
                    _194 = (exp(-_176) - exp(-_179)) / _180;
                }
                else
                {
                    _194 = exp(-_176);
                }
                _199 = mix(mix(fogColor, fogSunColor, vec3(_150)) + (fogGlow * pow(clamp(dot(normalize(_134), sunDirection), 0.0, 1.0), 12.0)), _122, vec3(exp(((-fogThickness) * length(_134)) * _194)));
                break;
            } while(false);
            _369 = vec4(max((pow(max(_199, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
            break;
        }
        vec3 _231;
        if (sunsetAmount > 0.0)
        {
            vec2 _216 = _89.xz;
            _231 = mix(horizon, sunsetColor, vec3(sunsetAmount * (0.3499999940395355224609375 + (0.64999997615814208984375 * (max(dot(_216, sunHeading), 0.0) / max(length(_216), 9.9999997473787516355514526367188e-05))))));
        }
        else
        {
            _231 = horizon;
        }
        float _232 = _89.y;
        vec3 _248;
        if (_232 < 0.0)
        {
            _248 = mix(_231, below, vec3(smoothstep(0.0, 0.07999999821186065673828125, -_232)));
        }
        else
        {
            _248 = mix(_231, zenith, vec3(pow(_232, 0.449999988079071044921875)));
        }
        float _251 = dot(_89, sunDirection);
        vec3 _272;
        if (_251 > 0.89999997615814208984375)
        {
            _272 = _248 + (sunGlow * ((((1.0 - smoothstep(0.0199999995529651641845703125, 0.02999999932944774627685546875, sqrt(2.0 * max(1.0 - _251, 0.0)))) * 2.0) * discAmount) + (pow(_251, 64.0) * 0.60000002384185791015625)));
        }
        else
        {
            _272 = _248;
        }
        vec3 _364;
        if (fogThickness > 0.0)
        {
            vec3 _285 = mix(_272 * vec3(0.077399380505084991455078125), pow(max((_272 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _272));
            vec3 _289 = eye + (_89 * 60000.0);
            vec3 _358;
            do
            {
                if (fogThickness <= 0.0)
                {
                    _358 = _285;
                    break;
                }
                vec3 _295 = _289 - eye;
                vec2 _296 = _295.xz;
                float _301 = sqrt(dot(_296, _296) * dot(sunDirection.xz, sunDirection.xz));
                float _309;
                if (_301 > 9.9999997473787516355514526367188e-05)
                {
                    _309 = clamp(dot(_296, sunDirection.xz) / _301, 0.0, 1.0);
                }
                else
                {
                    _309 = 0.0;
                }
                float _335 = max((eye.y - fogFloor) * fogThinning, -4.0);
                float _338 = max((_289.y - fogFloor) * fogThinning, -4.0);
                float _339 = _338 - _335;
                float _353;
                if (abs(_339) > 0.001000000047497451305389404296875)
                {
                    _353 = (exp(-_335) - exp(-_338)) / _339;
                }
                else
                {
                    _353 = exp(-_335);
                }
                _358 = mix(mix(fogColor, fogSunColor, vec3(_309)) + (fogGlow * pow(clamp(dot(normalize(_295), sunDirection), 0.0, 1.0), 12.0)), _285, vec3(exp(((-fogThickness) * length(_295)) * _353)));
                break;
            } while(false);
            _364 = max((pow(max(_358, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0));
        }
        else
        {
            _364 = _272;
        }
        _369 = vec4(_364, 1.0);
        break;
    } while(false);
    finalColor = _369;
}
