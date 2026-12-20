// Made from cloud_kept_shown.frag.hlsl by tools/build_shaders.py; edit that file instead. 70bddce5397f9873
float _84;

uniform vec4 cloudSpans[4];
uniform vec4 cloudMaps[4];
uniform vec4 cloudShapes[4];
uniform vec4 cloudSuns[32];
uniform vec4 cloudWays;
uniform vec4 cloudMoreWays;
uniform vec4 cloudWeather[6];
uniform vec4 cloudTowers;
uniform vec4 cloudTowersAt;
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
uniform int isUnbounded;
uniform vec3 eye;
uniform float exposure;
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
uniform vec4 shownShare;
uniform vec4 shownPlace;
uniform vec3 shownMoved;
uniform float shownPart;
uniform vec3 nextMoved;
uniform float isEveryWay;
uniform vec2 solidTexel;
uniform int shownSlice;
uniform float slicePad;
uniform vec2 farSize;
uniform vec2 farPad;

uniform sampler2D texture2;
uniform sampler2D nextMap;

in vec3 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _92 = normalize(pass_TEXCOORD0);
    float _239;
    do
    {
        float _100;
        float _102;
        float _236;
        bool _237;
        int _96 = 0;
        float _99;
        float _101;
        for (;;)
        {
            if (_96 < 4)
            {
                float _106 = _92.y;
                int _127 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
                bool _128 = _106 < 0.0;
                bool _132;
                if (_128)
                {
                    _132 = _96 < _127;
                }
                else
                {
                    _132 = false;
                }
                int _138;
                if (_132)
                {
                    _138 = (_127 - 1) - _96;
                }
                else
                {
                    _138 = _96;
                }
                bool _147;
                if (_138 < cloudCount)
                {
                    _147 = cloudSpans[_138].z > 0.0;
                }
                else
                {
                    _147 = false;
                }
                bool _227;
                if (_147)
                {
                    float _154 = cloudSpans[_138].x + cloudSpans[_138].y;
                    float _224;
                    float _225;
                    bool _226;
                    do
                    {
                        float _160 = (cloudRadius + cloudHeight) * _106;
                        float _163 = 2.0 * cloudRadius;
                        float _165 = (cloudHeight - _154) * ((cloudHeight + _154) + _163);
                        float _169 = (cloudHeight - cloudSpans[_138].x) * ((cloudHeight + cloudSpans[_138].x) + _163);
                        float _170 = _160 * _160;
                        float _174 = _170 - _165;
                        float _175 = _170 - _169;
                        if (_174 <= 0.0)
                        {
                            _224 = 0.0;
                            _225 = 0.0;
                            _226 = false;
                            break;
                        }
                        if (cloudHeight < cloudSpans[_138].x)
                        {
                            bool _185;
                            if (_128)
                            {
                                _185 = (_170 - (cloudHeight * (cloudHeight + _163))) > 0.0;
                            }
                            else
                            {
                                _185 = false;
                            }
                            if (_185)
                            {
                                _224 = 0.0;
                                _225 = 0.0;
                                _226 = false;
                                break;
                            }
                            _224 = (-_165) / (sqrt(_174) + _160);
                            _225 = (-_169) / (sqrt(_175) + _160);
                            _226 = true;
                            break;
                        }
                        bool _196 = cloudHeight > _154;
                        bool _200;
                        if (_196)
                        {
                            _200 = _106 >= 0.0;
                        }
                        else
                        {
                            _200 = false;
                        }
                        if (_200)
                        {
                            _224 = 0.0;
                            _225 = 0.0;
                            _226 = false;
                            break;
                        }
                        float _209;
                        if (_196)
                        {
                            _209 = _165 / (sqrt(_174) - _160);
                        }
                        else
                        {
                            _209 = 0.0;
                        }
                        bool _213;
                        if (_128)
                        {
                            _213 = _175 > 0.0;
                        }
                        else
                        {
                            _213 = false;
                        }
                        float _222;
                        if (_213)
                        {
                            _222 = _169 / (sqrt(_175) - _160);
                        }
                        else
                        {
                            _222 = sqrt(_174) - _160;
                        }
                        _224 = _222;
                        _225 = _209;
                        _226 = _222 > _209;
                        break;
                    } while(false);
                    _100 = _224;
                    _102 = _225;
                    _227 = _226;
                }
                else
                {
                    _100 = _99;
                    _102 = _101;
                    _227 = false;
                }
                if (_227)
                {
                    _236 = _102 + min((_100 - _102) * 0.4000000059604644775390625, cloudSpans[_138].y);
                    _237 = true;
                    break;
                }
                _96++;
                _99 = _100;
                _101 = _102;
                continue;
            }
            else
            {
                _236 = _84;
                _237 = false;
                break;
            }
        }
        if (_237)
        {
            _239 = _236;
            break;
        }
        _239 = 0.0;
        break;
    } while(false);
    vec4 _361;
    do
    {
        if (_239 <= 0.0)
        {
            _361 = vec4(0.0);
            break;
        }
        vec3 _248 = _92 * max(_239, 1.0);
        vec3 _252 = normalize(_248 + shownMoved);
        float _253 = _252.y;
        float _259 = float(int(sign(_253))) * pow(abs(_253), 0.60000002384185791015625);
        float _267 = sqrt(max(1.0 - (_259 * _259), 0.0)) / max(length(_252.xz), 9.9999997473787516355514526367188e-06);
        float _269 = _252.x * _267;
        float _271 = _252.z * _267;
        vec3 _279 = vec3(_269, _259, _271) / vec3((abs(_269) + abs(_259)) + abs(_271));
        vec2 _297;
        if (_279.y >= 0.0)
        {
            _297 = _279.xz;
        }
        else
        {
            _297 = (vec2(1.0) - abs(_279.zx)) * vec2((_279.x < 0.0) ? (-1.0) : 1.0, (_279.z < 0.0) ? (-1.0) : 1.0);
        }
        vec3 _307 = normalize(_248 + nextMoved);
        float _308 = _307.y;
        float _314 = float(int(sign(_308))) * pow(abs(_308), 0.60000002384185791015625);
        float _322 = sqrt(max(1.0 - (_314 * _314), 0.0)) / max(length(_307.xz), 9.9999997473787516355514526367188e-06);
        float _324 = _307.x * _322;
        float _326 = _307.z * _322;
        vec3 _334 = vec3(_324, _314, _326) / vec3((abs(_324) + abs(_314)) + abs(_326));
        vec2 _352;
        if (_334.y >= 0.0)
        {
            _352 = _334.xz;
        }
        else
        {
            _352 = (vec2(1.0) - abs(_334.zx)) * vec2((_334.x < 0.0) ? (-1.0) : 1.0, (_334.z < 0.0) ? (-1.0) : 1.0);
        }
        _361 = mix(textureLod(texture2, (_297 * 0.5) + vec2(0.5), 0.0), textureLod(nextMap, (_352 * 0.5) + vec2(0.5), 0.0), vec4(shownPart));
        break;
    } while(false);
    if (_361.w < 0.00200000009499490261077880859375)
    {
        discard;
    }
    vec3 _368 = _361.xyz / vec3(_361.w);
    vec3 _412;
    if (isUnbounded != 0)
    {
        _412 = _368;
    }
    else
    {
        vec3 _411;
        do
        {
            float _387 = max(_368.x, max(_368.y, _368.z));
            if (_387 < 0.7599999904632568359375)
            {
                _411 = _368;
                break;
            }
            float _393 = 1.0 - (0.0576000027358531951904296875 / (_387 + (-0.519999980926513671875)));
            _411 = mix(mix(vec3(_393), (_368 * _393) / vec3(_387), vec3(1.0 / ((0.1500000059604644775390625 * (_387 - _393)) + 1.0))), mix(_368, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_368, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _368)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _412 = _411;
    }
    finalColor = vec4((max((pow(max(_412, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125)) * _361.w, _361.w) * shownShare.x;
}
