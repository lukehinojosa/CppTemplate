// Made from water_lit.frag.hlsl by tools/build_shaders.py; edit that file instead. 0f5b12e32e232d08
float _338;
bool _339;
vec2 _340;
vec3 _341;
const float _344[5] = float[](0.0, 0.0500000007450580596923828125, -0.0500000007450580596923828125, 0.14000000059604644775390625, -0.14000000059604644775390625);

uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
uniform mat4 toClip;
uniform mat4 lightViewProj;
uniform vec4 sceneSpan;
uniform vec4 sceneEnds;
uniform vec4 distancePlace;
uniform vec2 distanceScale;
uniform float ripplesSteep;
uniform float waterTurn;
uniform vec3 waterColor;
uniform float insideNearest;
uniform vec3 lookTakes;
uniform float insideAcross;
uniform vec3 insideLevel;
uniform float insidePlain;
uniform vec4 deepens;
uniform vec2 foamLeans;
uniform vec4 windWaves[8];
uniform vec4 windBlow;
uniform vec4 windHigher[4];
uniform vec4 windSpans[4];
uniform vec4 capMoves;
uniform vec2 capLines;
uniform float capWind;
uniform float capCover;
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
uniform vec2 shadowSpace;
uniform vec4 shadowAreas[4];
uniform int shadowCount;
uniform int softShadows;
uniform int roomCount;
uniform float reflectionSize;
uniform float reflectionRows;
uniform int skyRow;
uniform vec4 surfaceWet;
uniform float surfaceWetness;
uniform float surfaceDullness;
uniform float surfaceMoreSky;
uniform vec4 roomPlace[4];
uniform vec4 roomLow[4];
uniform vec4 roomHigh[4];
uniform vec4 lightShadowPlace[8];
uniform vec4 cloudShadePlace;
uniform vec4 cloudShadeLook;
uniform vec4 capsuleFrom[96];
uniform vec4 capsuleTo[96];
uniform vec4 capsuleBodies[16];
uniform vec4 capsuleParts[16];
uniform int capsuleCount;
uniform vec4 waterLightPlaces[4];
uniform vec4 waterTiles[4];
uniform vec4 waterTakes[4];
uniform vec3 patchCentre;
uniform float patchCell;
uniform vec4 mistAcross;
uniform vec4 mistUpward;
uniform vec4 mistAhead;
uniform vec4 mistTile;
uniform vec3 mistEye;
uniform float mistSpare;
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
uniform vec3 airHides;
uniform float airThinning;
uniform vec3 airEven;
uniform float airFloor;
uniform vec3 airForward;
uniform float airAhead;
uniform vec3 airAround;
uniform float airSpare;
uniform vec4 lightPlace[32];
uniform vec4 lightColor[32];
uniform vec4 lightAim[32];
uniform vec4 lightSide[32];

uniform sampler2D texture2;
uniform sampler2D texture1;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2D texture3;
uniform sampler2D reflectionMap;
uniform sampler2D texture0;
uniform sampler2DShadow lightShadowMap;
uniform sampler2D mistMap;

in vec4 pass_TEXCOORD0;
in vec3 pass_TEXCOORD1;
in vec4 pass_TEXCOORD2;
in vec4 pass_TEXCOORD3;
layout(location = 0) out vec4 finalColor;

void main()
{
    if ((pass_TEXCOORD0.w - 9.9999997473787516355514526367188e-05) < 0.0)
    {
        discard;
    }
    vec3 _418 = viewPos - pass_TEXCOORD0.xyz;
    float _419 = length(_418);
    vec3 _421 = _418 / vec3(_419);
    vec3 _422 = normalize(pass_TEXCOORD1);
    bool _429;
    if (insideNearest > 0.0)
    {
        _429 = !gl_FrontFacing;
    }
    else
    {
        _429 = false;
    }
    bool _431 = true;
    bool _432 = false;
    if (_429)
    {
        discard;
    }
    bool _441 = capWind > 0.0;
    vec2 _514;
    if (_441)
    {
        vec2 _447;
        _447 = vec2(0.0);
        vec2 _448;
        for (int _450 = 0; _450 < 8; _447 = _448, _450++)
        {
            float _461 = dot(windWaves[_450].xy, pass_TEXCOORD0.xz) + windWaves[_450].z;
            float _463 = cos(_461);
            float _471;
            if (windWaves[_450].x > 0.0)
            {
                _471 = _463;
            }
            else
            {
                _471 = -_463;
            }
            _448 = _447 + (vec2(sin(_461), _471) * windWaves[_450].w);
        }
        vec3 _480;
        _480 = windBlow.xyz;
        for (int _483 = 0; _483 < 4; )
        {
            _480 = mix(_480, windHigher[_483].xyz, vec3(clamp((pass_TEXCOORD0.y - windSpans[_483].x) * windSpans[_483].y, 0.0, 1.0)));
            _483++;
            continue;
        }
        vec2 _501 = clamp(_447, vec2(-1.0), vec2(1.0)) * _480.z;
        _514 = (_480.xy * (1.0 + _501.x)) + (vec2(-_480.y, _480.x) * (_501.y * 0.3499999940395355224609375));
    }
    else
    {
        _514 = vec2(0.0);
    }
    float _526;
    if (_441)
    {
        _526 = sqrt((0.000600000028498470783233642578125 + (0.00511999987065792083740234375 * length(_514))) * 47.438327789306640625) * capWind;
    }
    else
    {
        _526 = 1.0;
    }
    float _536 = ((ripplesSteep * _526) * clamp((pass_TEXCOORD0.w - 0.004999999888241291046142578125) * 16.666667938232421875, 0.0, 1.0)) * (1.0 + clamp(length(((pass_TEXCOORD2.yz * 2.0) - vec2(1.0)) * 4.0) * 0.5, 0.0, 1.0));
    float _543 = abs((fract(waterTurn) * 2.0) - 1.0);
    float _546 = floor(waterTurn);
    vec2 _548 = (pass_TEXCOORD0.xz - pass_TEXCOORD3.xy) + (vec2(0.730000019073486328125, 1.309999942779541015625) * _546);
    float _552 = floor(waterTurn + 0.5);
    vec2 _555 = ((pass_TEXCOORD0.xz - pass_TEXCOORD3.zw) + (vec2(0.730000019073486328125, 1.309999942779541015625) * _552)) + vec2(1.10000002384185791015625, 0.4000000059604644775390625);
    float _556 = _548.x;
    float _558 = _548.y;
    vec4 _569 = texture(texture2, _548 * vec2(0.4000000059604644775390625));
    vec4 _575 = texture(texture2, (vec2((_556 * 0.790000021457672119140625) - (_558 * 0.612999975681304931640625), (_556 * 0.612999975681304931640625) + (_558 * 0.790000021457672119140625)) * vec2(0.108108110725879669189453125)) + vec2(0.37000000476837158203125));
    float _576 = _575.x;
    float _578 = _575.y;
    vec4 _598 = texture(texture2, ((vec2((_556 * 0.36000001430511474609375) + (_558 * 0.933000028133392333984375), (_558 * 0.36000001430511474609375) - (_556 * 0.933000028133392333984375)) * 3.099999904632568359375) * vec2(0.4000000059604644775390625)) + vec2(0.61000001430511474609375));
    float _599 = _598.x;
    float _601 = _598.y;
    float _625 = 1.0 - _543;
    vec2 _626 = dFdx(pass_TEXCOORD0.xz);
    vec2 _627 = dFdy(pass_TEXCOORD0.xz);
    float _628 = _626.x;
    float _629 = _627.y;
    float _631 = _626.y;
    float _632 = _627.x;
    float _634 = (_628 * _629) - (_631 * _632);
    vec2 _643 = vec2((abs(_634) > 9.9999999600419720025001879548654e-13) ? _634 : 9.9999999600419720025001879548654e-13);
    vec2 _644 = ((dFdx(_548) * _629) - (dFdy(_548) * _631)) / _643;
    vec2 _650 = ((dFdy(_548) * _628) - (dFdx(_548) * _632)) / _643;
    float _670 = _555.x;
    float _672 = _555.y;
    vec4 _683 = texture(texture2, _555 * vec2(0.4000000059604644775390625));
    vec4 _689 = texture(texture2, (vec2((_670 * 0.790000021457672119140625) - (_672 * 0.612999975681304931640625), (_670 * 0.612999975681304931640625) + (_672 * 0.790000021457672119140625)) * vec2(0.108108110725879669189453125)) + vec2(0.37000000476837158203125));
    float _690 = _689.x;
    float _692 = _689.y;
    vec4 _712 = texture(texture2, ((vec2((_670 * 0.36000001430511474609375) + (_672 * 0.933000028133392333984375), (_672 * 0.36000001430511474609375) - (_670 * 0.933000028133392333984375)) * 3.099999904632568359375) * vec2(0.4000000059604644775390625)) + vec2(0.61000001430511474609375));
    float _713 = _712.x;
    float _715 = _712.y;
    vec2 _739 = dFdx(pass_TEXCOORD0.xz);
    vec2 _740 = dFdy(pass_TEXCOORD0.xz);
    float _741 = _739.x;
    float _742 = _740.y;
    float _744 = _739.y;
    float _745 = _740.x;
    float _747 = (_741 * _742) - (_744 * _745);
    vec2 _756 = vec2((abs(_747) > 9.9999999600419720025001879548654e-13) ? _747 : 9.9999999600419720025001879548654e-13);
    vec2 _757 = ((dFdx(_555) * _742) - (dFdy(_555) * _744)) / _756;
    vec2 _763 = ((dFdy(_555) * _741) - (dFdx(_555) * _745)) / _756;
    vec4 _783 = (vec4((_569.xy + (vec2((_576 * 0.790000021457672119140625) + (_578 * 0.612999975681304931640625), (_578 * 0.790000021457672119140625) - (_576 * 0.612999975681304931640625)) * 0.800000011920928955078125)) + (vec2((_599 * 0.36000001430511474609375) - (_601 * 0.933000028133392333984375), (_601 * 0.36000001430511474609375) + (_599 * 0.933000028133392333984375)) * 0.60000002384185791015625), (_569.zw + (_575.zw * 0.63999998569488525390625)) + (_598.zw * 0.36000001430511474609375)) * (_625 * (0.20000000298023223876953125 + (0.800000011920928955078125 * smoothstep(0.25, 0.75, (2.0 * abs((_644.x * _650.y) - (_644.y * _650.x))) / max(dot(_644, _644) + dot(_650, _650), 9.9999999747524270787835121154785e-07)))))) + (vec4((_683.xy + (vec2((_690 * 0.790000021457672119140625) + (_692 * 0.612999975681304931640625), (_692 * 0.790000021457672119140625) - (_690 * 0.612999975681304931640625)) * 0.800000011920928955078125)) + (vec2((_713 * 0.36000001430511474609375) - (_715 * 0.933000028133392333984375), (_715 * 0.36000001430511474609375) + (_713 * 0.933000028133392333984375)) * 0.60000002384185791015625), (_683.zw + (_689.zw * 0.63999998569488525390625)) + (_712.zw * 0.36000001430511474609375)) * (_543 * (0.20000000298023223876953125 + (0.800000011920928955078125 * smoothstep(0.25, 0.75, (2.0 * abs((_757.x * _763.y) - (_757.y * _763.x))) / max(dot(_757, _757) + dot(_763, _763), 9.9999999747524270787835121154785e-07))))));
    float _786 = _422.y;
    vec2 _790 = _783.xy;
    vec2 _792 = ((-_422.xz) / vec2(max(_786, 0.100000001490116119384765625))) + (_790 * _536);
    vec2 _798 = max(_783.zw - (_790 * _790), vec2(0.0)) * (_536 * _536);
    vec3 _804 = normalize(vec3(-_792.x, 1.0, -_792.y));
    vec3 _810 = normalize(_804 + (_421 * max(0.02999999932944774627685546875 - dot(_804, _421), 0.0)));
    float _815 = sqrt((6.2499998421117197722196578979492e-06 + _798.x) + _798.y);
    float _816 = sqrt(_815);
    vec3 _817 = dFdx(_810);
    vec3 _818 = dFdy(_810);
    float _823 = _816 * _816;
    float _830 = clamp(sqrt(sqrt(clamp((_823 * _823) + min(0.25 * (dot(_817, _817) + dot(_818, _818)), 0.180000007152557373046875), 0.0, 1.0))), 0.0500000007450580596923828125, 0.3499999940395355224609375);
    float _832 = max(dot(_810, _421), 0.001000000047497451305389404296875);
    vec4 _836 = vec4(pass_TEXCOORD0.xyz, 1.0);
    vec4 _839 = toClip * _836;
    float _842 = _839.w;
    vec2 _844 = _839.xy / vec2(_842);
    vec3 _845 = -_421;
    vec3 _846 = refract(_845, _810, 0.750187575817108154296875);
    vec2 _851 = abs(pass_TEXCOORD0.xz - deepens.xy);
    float _866;
    if (deepens.w > 0.0)
    {
        _866 = 1.0 - smoothstep(0.0, deepens.w, deepens.z - max(_851.x, _851.y));
    }
    else
    {
        _866 = 0.0;
    }
    float _868 = (_866 * _866) * _866;
    float _879;
    if (_868 > 0.9900000095367431640625)
    {
        _879 = pass_TEXCOORD0.w;
    }
    else
    {
        _879 = clamp(pass_TEXCOORD0.w - ((pass_TEXCOORD0.w - (20.0 * _868)) / (1.0 - _868)), 0.0, pass_TEXCOORD0.w);
    }
    bool _882 = distanceScale.x != 0.0;
    float _916;
    if (_882)
    {
        float _902 = ((distanceScale.x / max(distanceScale.y - textureLod(texture1, (gl_FragCoord.xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07)) / _842) - 1.0;
        float _915;
        if (_902 > (-0.0500000007450580596923828125))
        {
            _915 = min(pass_TEXCOORD0.w, (((max(_902, 0.0) * _419) * max(_421.y, 0.0)) + 0.0199999995529651641845703125) + _879);
        }
        else
        {
            _915 = pass_TEXCOORD0.w;
        }
        _916 = _915;
    }
    else
    {
        _916 = pass_TEXCOORD0.w;
    }
    float _919 = max(-_846.y, 0.20000000298023223876953125);
    float _920 = _916 / _919;
    vec4 _928 = toClip * vec4(pass_TEXCOORD0.xyz + (_846 * min(_920, 30.0)), 1.0);
    float _930 = max(_928.w, 0.00999999977648258209228515625);
    vec2 _943 = vec3(gl_FragCoord.xy + (((_928.xy / vec2(_930)) - _844) * sceneSpan.zw), _930).xy;
    bool _951;
    if (all(lessThan(abs(_943 - gl_FragCoord.xy), vec2(1.5))))
    {
        _951 = _920 < 0.25;
    }
    else
    {
        _951 = false;
    }
    bool _958 = all(lessThan(exp((-lookTakes) * _920), vec3(0.0030000000260770320892333984375)));
    bool _962;
    if (_882)
    {
        _962 = !_951;
    }
    else
    {
        _962 = false;
    }
    bool _966;
    if (_962)
    {
        _966 = !_958;
    }
    else
    {
        _966 = false;
    }
    float _1123;
    vec2 _1124;
    if (_966)
    {
        float _971 = min((_920 * 1.60000002384185791015625) + 0.100000001490116119384765625, 30.0);
        vec2 _1112;
        float _1113;
        bool _1114;
        do
        {
            vec4 _977 = toClip * vec4(_846, 0.0);
            float _980;
            float _985;
            vec2 _1105;
            float _1106;
            bool _1107;
            vec2 _1108;
            float _1109;
            bool _1110;
            float _979 = _842;
            int _982 = 1;
            float _984 = 0.0;
            for (;;)
            {
                if (_982 <= 8)
                {
                    float _990 = float(_982) * 0.125;
                    _985 = (_971 * _990) * sqrt(_990);
                    vec4 _994 = _839 + (_977 * _985);
                    _980 = max(_994.w, 0.00999999977648258209228515625);
                    vec2 _1005 = vec3(gl_FragCoord.xy + (((_994.xy / vec2(_980)) - _844) * sceneSpan.zw), _980).xy;
                    bool _1016;
                    if (all(greaterThan(_1005, sceneEnds.xy)))
                    {
                        _1016 = all(lessThan(_1005, sceneEnds.zw));
                    }
                    else
                    {
                        _1016 = false;
                    }
                    if (!_1016)
                    {
                        _1105 = _340;
                        _1106 = _338;
                        _1107 = _339;
                        _1108 = gl_FragCoord.xy;
                        _1109 = _971;
                        _1110 = false;
                        break;
                    }
                    float _1035 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_1005 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                    bool _1040;
                    if (_1035 < _980)
                    {
                        _1040 = _1035 > _842;
                    }
                    else
                    {
                        _1040 = false;
                    }
                    bool _1046;
                    if (_1040)
                    {
                        _1046 = _1035 > (min(_980, _979) - 1000000.0);
                    }
                    else
                    {
                        _1046 = false;
                    }
                    if (_1046)
                    {
                        float _1053;
                        _1053 = _985;
                        float _1051;
                        float _1054;
                        float _1050 = _984;
                        int _1055 = 0;
                        for (; _1055 < 4; _1050 = _1051, _1053 = _1054, _1055++)
                        {
                            float _1061 = 0.5 * (_1050 + _1053);
                            vec4 _1063 = _839 + (_977 * _1061);
                            float _1065 = max(_1063.w, 0.00999999977648258209228515625);
                            float _1085 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_1063.xy / vec2(_1065)) - _844) * sceneSpan.zw), _1065).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                            bool _1090;
                            if (_1085 < _1065)
                            {
                                _1090 = _1085 > _842;
                            }
                            else
                            {
                                _1090 = false;
                            }
                            _1054 = _1090 ? _1061 : _1053;
                            _1051 = _1090 ? _1050 : _1061;
                        }
                        vec4 _1092 = _839 + (_977 * _1053);
                        float _1094 = max(_1092.w, 0.00999999977648258209228515625);
                        vec2 _1104 = vec3(gl_FragCoord.xy + (((_1092.xy / vec2(_1094)) - _844) * sceneSpan.zw), _1094).xy;
                        _1105 = _1104;
                        _1106 = _1053;
                        _1107 = true;
                        _1108 = _1104;
                        _1109 = _1053;
                        _1110 = true;
                        break;
                    }
                    _979 = _980;
                    _982++;
                    _984 = _985;
                    continue;
                }
                else
                {
                    _1105 = _340;
                    _1106 = _338;
                    _1107 = _339;
                    _1108 = gl_FragCoord.xy;
                    _1109 = _971;
                    _1110 = false;
                    break;
                }
            }
            if (_1110)
            {
                _1112 = _1105;
                _1113 = _1106;
                _1114 = _1107;
                break;
            }
            _1112 = _1108;
            _1113 = _1109;
            _1114 = _1110;
            break;
        } while(false);
        float _1120;
        if (_1114)
        {
            _1120 = _1113 + (_879 / _919);
        }
        else
        {
            _1120 = _920;
        }
        bvec2 _1121 = bvec2(_1114);
        _1123 = _1120;
        _1124 = vec2(_1121.x ? _1112.x : _943.x, _1121.y ? _1112.y : _943.y);
    }
    else
    {
        _1123 = _920;
        _1124 = _943;
    }
    vec2 _1125 = _1124 - gl_FragCoord.xy;
    float _1139;
    if (_1125.x < 0.0)
    {
        _1139 = gl_FragCoord.x - sceneEnds.x;
    }
    else
    {
        _1139 = sceneEnds.z - gl_FragCoord.x;
    }
    float _1153;
    if (_1125.y < 0.0)
    {
        _1153 = gl_FragCoord.y - sceneEnds.y;
    }
    else
    {
        _1153 = sceneEnds.w - gl_FragCoord.y;
    }
    vec2 _1161 = gl_FragCoord.xy + (_1125 * clamp(vec2(_1139, _1153) / max(abs(_1125) * 3.0, vec2(0.001000000047497451305389404296875)), vec2(0.0), vec2(1.0)));
    bool _1218;
    if (_882)
    {
        _1218 = min(min(distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1161 + vec2(-1.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07), distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1161 + vec2(1.0, -1.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07)), min(distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1161 + vec2(-1.0, 1.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07), distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1161 + vec2(1.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07))) < _842;
    }
    else
    {
        _1218 = false;
    }
    bvec2 _1219 = bvec2(_1218);
    vec2 _1220 = vec2(_1219.x ? gl_FragCoord.xy.x : _1161.x, _1219.y ? gl_FragCoord.xy.y : _1161.y);
    bool _1224;
    if (_882)
    {
        _1224 = !_958;
    }
    else
    {
        _1224 = false;
    }
    bool _1283;
    if (_1224)
    {
        _1283 = max(max(distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1220 + vec2(-2.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07), distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1220 + vec2(2.0, -2.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07)), max(distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1220 + vec2(-2.0, 2.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07), distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1220 + vec2(2.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07))) > ((_842 * 4.0) + 20.0);
    }
    else
    {
        _1283 = false;
    }
    vec3 _1632;
    if (_1283)
    {
        vec3 _1631;
        do
        {
            vec4 _1303 = toClip * vec4(mix(pass_TEXCOORD0.xyz, vec3(viewPos.x, pass_TEXCOORD0.y - 0.100000001490116119384765625, viewPos.z), vec3(0.980000019073486328125)), 1.0);
            float _1305 = max(_1303.w, 0.00999999977648258209228515625);
            vec2 _1316 = vec3(gl_FragCoord.xy + (((_1303.xy / vec2(_1305)) - _844) * sceneSpan.zw), _1305).xy - gl_FragCoord.xy;
            float _1317 = _1316.x;
            float _1330;
            if (_1317 < 0.0)
            {
                _1330 = gl_FragCoord.x - sceneEnds.x;
            }
            else
            {
                _1330 = sceneEnds.z - gl_FragCoord.x;
            }
            float _1331 = _1316.y;
            float _1344;
            if (_1331 < 0.0)
            {
                _1344 = gl_FragCoord.y - sceneEnds.y;
            }
            else
            {
                _1344 = sceneEnds.w - gl_FragCoord.y;
            }
            float _1352 = min(min(_1330 / max(abs(_1317), 0.00999999977648258209228515625), _1344 / max(abs(_1331), 0.00999999977648258209228515625)), 1.0);
            float _1353 = 1.0 / _842;
            float _1354 = 1.0 / _1305;
            vec2 _1366 = (vec2(-_1331, _1317) / vec2(max(length(_1316), 0.00999999977648258209228515625))) * (sceneEnds.w - sceneEnds.y);
            vec3 _1625;
            bool _1626;
            int _1368 = 0;
            for (;;)
            {
                if (_1368 < 50)
                {
                    vec2 _1378 = gl_FragCoord.xy + (_1366 * _344[_1368 / 10]);
                    float _1383 = (_1352 * float((_1368 - 10 * (_1368 / 10)) + 1)) * 0.100000001490116119384765625;
                    bool _1394;
                    if (all(greaterThan(_1378, sceneEnds.xy)))
                    {
                        _1394 = all(lessThan(_1378, sceneEnds.zw));
                    }
                    else
                    {
                        _1394 = false;
                    }
                    bool _1464;
                    if (_1394)
                    {
                        vec2 _1398 = _1378 + (_1316 * _1383);
                        float _1416 = distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1398 + vec2(-2.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                        float _1427 = distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1398 + vec2(2.0, -2.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                        float _1438 = distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1398 + vec2(-2.0, 2.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                        float _1449 = distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1398 + vec2(2.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                        bool _1463;
                        if (max(max(_1416, _1427), max(_1438, _1449)) <= ((_842 * 4.0) + 20.0))
                        {
                            _1463 = min(min(_1416, _1427), min(_1438, _1449)) > (0.9900000095367431640625 / mix(_1353, _1354, _1383));
                        }
                        else
                        {
                            _1463 = false;
                        }
                        _1464 = _1463;
                    }
                    else
                    {
                        _1464 = false;
                    }
                    if (_1464)
                    {
                        float _1468 = _1383 - (_1352 * 0.100000001490116119384765625);
                        float _1473;
                        _1473 = _1383;
                        float _1471;
                        float _1474;
                        float _1470 = _1468;
                        int _1475 = 0;
                        for (; _1475 < 6; _1470 = _1471, _1473 = _1474, _1475++)
                        {
                            float _1481 = 0.5 * (_1470 + _1473);
                            vec2 _1483 = _1378 + (_1316 * _1481);
                            float _1501 = distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1483 + vec2(-2.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                            float _1512 = distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1483 + vec2(2.0, -2.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                            float _1523 = distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1483 + vec2(-2.0, 2.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                            float _1534 = distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1483 + vec2(2.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                            bool _1548;
                            if (max(max(_1501, _1512), max(_1523, _1534)) <= ((_842 * 4.0) + 20.0))
                            {
                                _1548 = min(min(_1501, _1512), min(_1523, _1534)) > (0.9900000095367431640625 / mix(_1353, _1354, _1481));
                            }
                            else
                            {
                                _1548 = false;
                            }
                            bool _1549 = !_1548;
                            _1471 = _1549 ? _1481 : _1470;
                            _1474 = _1549 ? _1473 : _1481;
                        }
                        float _1551 = min(_1473 * 1.5, _1352);
                        vec2 _1553 = _1378 + (_1316 * _1551);
                        float _1571 = distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1553 + vec2(-2.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                        float _1582 = distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1553 + vec2(2.0, -2.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                        float _1593 = distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1553 + vec2(-2.0, 2.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                        float _1604 = distanceScale.x / max(distanceScale.y - textureLod(texture1, ((_1553 + vec2(2.0)) - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                        bool _1618;
                        if (max(max(_1571, _1582), max(_1593, _1604)) <= ((_842 * 4.0) + 20.0))
                        {
                            _1618 = min(min(_1571, _1582), min(_1593, _1604)) > (0.9900000095367431640625 / mix(_1353, _1354, _1551));
                        }
                        else
                        {
                            _1618 = false;
                        }
                        vec2 _1621 = _1378 + (_1316 * (_1618 ? _1551 : _1473));
                        _1625 = vec3(_1621, 1.0);
                        _1626 = true;
                        break;
                    }
                    _1368++;
                    continue;
                }
                else
                {
                    _1625 = _341;
                    _1626 = false;
                    break;
                }
            }
            if (_1626)
            {
                _1631 = _1625;
                break;
            }
            _1631 = vec3(gl_FragCoord.xy, 0.0);
            break;
        } while(false);
        _1632 = _1631;
    }
    else
    {
        _1632 = vec3(_1220, 1.0);
    }
    float _1642 = 0.980000019073486328125 * (pow(1.0 - _832, 5.0 * exp((-1.89999997615814208984375) * _815)) / (1.0 + ((13.5 * _815) * _816)));
    vec3 _1646 = normalize(sunDirection);
    float _2405;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec4 _1656 = lightViewProj * _836;
        float _2314;
        do
        {
            vec3 _1664 = ((_1656.xyz / vec3(_1656.w)) * 0.5) + vec3(0.5);
            vec3 _1665 = dFdx(_1664);
            vec3 _1666 = dFdy(_1664);
            if (shadowsEnabled == 0)
            {
                _2314 = 0.0;
                break;
            }
            float _1672 = _1646.y;
            if (_1672 <= 0.0)
            {
                _2314 = 1.0;
                break;
            }
            float _1676 = _1664.z;
            if (_1676 > 1.0)
            {
                _2314 = 0.0;
                break;
            }
            float _1683 = 1.0 - (32.0 * shadowTexel);
            vec2 _1687 = _1664.xy - vec2(0.5);
            vec2 _1692 = abs((_1687 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1696 = max(_1692.x, _1692.y) * 2.0;
            bool _1703;
            if (_1696 >= _1683)
            {
                _1703 = shadowCount > 1;
            }
            else
            {
                _1703 = false;
            }
            float _1717;
            if (_1703)
            {
                vec2 _1712 = abs((_1687 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1717 = max(_1712.x, _1712.y) * 2.0;
            }
            else
            {
                _1717 = _1696;
            }
            bool _1725;
            if (_1717 >= _1683)
            {
                _1725 = shadowCount > 2;
            }
            else
            {
                _1725 = false;
            }
            float _1739;
            if (_1725)
            {
                vec2 _1734 = abs((_1687 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1739 = max(_1734.x, _1734.y) * 2.0;
            }
            else
            {
                _1739 = _1717;
            }
            bool _1747;
            if (_1739 >= _1683)
            {
                _1747 = shadowCount > 3;
            }
            else
            {
                _1747 = false;
            }
            float _1761;
            if (_1747)
            {
                vec2 _1756 = abs((_1687 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1761 = max(_1756.x, _1756.y) * 2.0;
            }
            else
            {
                _1761 = _1739;
            }
            int _1762 = _1747 ? 3 : (_1725 ? 2 : int(_1703));
            if (_1761 >= _1683)
            {
                _2314 = 0.0;
                break;
            }
            float _1771 = _1665.x;
            float _1772 = _1666.y;
            float _1774 = _1665.y;
            float _1775 = _1666.x;
            float _1778 = _1665.z;
            float _1780 = _1666.z;
            float _1796 = min(max(sqrt(1.0 - min(_1672 * _1672, 1.0)) / _1672, ((length(vec2((_1778 * _1772) - (_1774 * _1780), (_1771 * _1780) - (_1778 * _1775))) / max(abs((_1771 * _1772) - (_1774 * _1775)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1799 = bvec3(abs(_1672) > 0.9900000095367431640625);
            vec3 _1802 = normalize(cross(vec3(_1799.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1799.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1799.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _1646));
            vec2 _1810 = (vec2(_1802.y, cross(_1646, _1802).y) * 1.5) * clamp(_1796 * 0.25, 0.0, 1.0);
            float _2167;
            if (softShadows != 0)
            {
                float _2166;
                do
                {
                    vec2 _1961 = vec2(float(_1762 - 2 * (_1762 / 2)), float(_1762 / 2));
                    float _1969 = _1676 - ((shadowTexelDepth / shadowAreas[_1762].x) * (1.0 + (2.5 * _1796)));
                    vec3 _1972 = vec3(vec3(((_1687 * shadowAreas[_1762].x) + vec2(0.5)) + shadowAreas[_1762].yz, _1676).xy + (_1810 * shadowTexel), _1969);
                    float _1975 = tan(sunSize);
                    float _1982 = max(min(9.5 / max(_1975 * shadowAreas[_1762].x, 9.9999999747524270787835121154785e-07), _1969 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _1985 = ((_1982 * _1975) * shadowAreas[_1762].x) * shadowTexel;
                    float _1989 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _1993 = (((_1796 * _1985) / shadowTexel) * shadowTexelDepth) / shadowAreas[_1762].x;
                    vec2 _1997 = _1961 + _1972.xy;
                    float _2005;
                    _2005 = 1.0 - textureLod(shadowMap, vec3(_1997 * shadowSpace, _1969), 0.0);
                    for (int _2008 = 0; _2008 < 8; )
                    {
                        float _2012 = float(_2008);
                        float _2015 = (_2012 * 2.3999631404876708984375) + (_1989 * 6.283185482025146484375);
                        vec2 _2022 = vec2(cos(_2015), sin(_2015)) * sqrt((_2012 + 0.5) * 0.125);
                        float _2026 = (-_1993) * length(_2022);
                        _2005 += (1.0 - textureLod(shadowMap, vec3((_1997 + vec3(_2022 * _1985, _2026).xy) * shadowSpace, _1969 + min(_2026, 0.0)), 0.0));
                        _2008++;
                        continue;
                    }
                    bool _2044;
                    if (_2005 >= 0.00999999977648258209228515625)
                    {
                        _2044 = _2005 > 8.9899997711181640625;
                    }
                    else
                    {
                        _2044 = true;
                    }
                    if (_2044)
                    {
                        _2166 = float(_2005 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _2049 = _1665.xy;
                    vec2 _2052 = _1666.xy;
                    vec2 _2055 = abs(_2049 * shadowAreas[_1762].x) + abs(_2052 * shadowAreas[_1762].x);
                    float _2062 = min(1.0, (10.0 * shadowTexel) / max(max(_2055.x, _2055.y), 1.0000000116860974230803549289703e-07));
                    float _2064;
                    _2064 = 0.0;
                    float _2065;
                    for (int _2067 = 0; _2067 < 8; _2064 = _2065, _2067++)
                    {
                        float _2073 = float(_2067);
                        float _2074 = _2073 * 2.3999631404876708984375;
                        float _2076 = _2074 + ((1.0 - _1989) * 6.283185482025146484375);
                        float _2082 = sqrt((_2073 + 0.5) * 0.125);
                        vec2 _2085 = ((vec2(cos(_2076), sin(_2076)) * _2082) * 0.5) * _2062;
                        float _2086 = _2085.x;
                        float _2089 = _2085.y;
                        vec2 _2092 = ((_2049 * _2086) * shadowAreas[_1762].x) + ((_2052 * _2089) * shadowAreas[_1762].x);
                        vec3 _2100 = _1972 + vec3(_2092, min((_2086 * _1778) + (_2089 * _1780), 0.0));
                        float _2102 = _2074 + (_1989 * 6.283185482025146484375);
                        vec2 _2109 = (((vec2(cos(_2102), sin(_2102)) * _2082) * _1975) * shadowAreas[_1762].x) * shadowTexel;
                        float _2114;
                        float _2116;
                        _2114 = 1.0;
                        _2116 = 1.0;
                        float _2111 = 0.0;
                        int _2118 = 0;
                        for (; _2118 < (4 + min(softShadows, 0)); )
                        {
                            float _2128 = ((float(_2118) + 0.5) + (0.5 * _1989)) * 0.25;
                            float _2131 = ((_1982 - 1.0) * _2128) * _2128;
                            float _2112 = 1.0 + _2131;
                            vec2 _2132 = _2109 * _2112;
                            float _2134 = ((-1.0) - _2131) * shadowTexelDepth;
                            float _2135 = _2132.x;
                            vec2 _2141 = _1961 + _2100.xy;
                            float _2145 = _2100.z;
                            float _2115 = textureLod(shadowMap, vec3((_2141 + vec3(_2135, _2132.y, _2134).xy) * shadowSpace, _2145 + min(_2134, 0.0)), 0.0);
                            float _2149 = -_2111;
                            float _2150 = _2149 * shadowTexelDepth;
                            _2111 = _2112;
                            _2114 = _2115;
                            _2116 *= (1.0 - clamp(_2115 - textureLod(shadowMap, vec3((_2141 + vec3(_2135, _2132.y, _2150).xy) * shadowSpace, _2145 + min(_2150, 0.0)), 0.0), 0.0, 1.0));
                            _2118++;
                            continue;
                        }
                        _2065 = _2064 + (_2116 * _2114);
                    }
                    _2166 = _2064 * 0.125;
                    break;
                } while(false);
                _2167 = _2166;
            }
            else
            {
                vec3 _1831 = vec3(_1665.xy * shadowAreas[_1762].x, _1778);
                vec3 _1836 = vec3(_1666.xy * shadowAreas[_1762].x, _1780);
                float _1846 = shadowTexel * 0.75;
                float _1850 = _1676 - ((shadowTexelDepth / shadowAreas[_1762].x) * (1.0 + (2.5 * _1796)));
                vec2 _1858 = abs(_1831.xy) + abs(_1836.xy);
                float _1862 = max(max(_1858.x, _1858.y), 1.0000000116860974230803549289703e-07);
                float _1865 = min(1.0, (10.0 * shadowTexel) / _1862);
                float _1866 = 0.560000002384185791015625 * _1865;
                vec3 _1867 = _1831 * _1866;
                float _1868 = 0.189999997615814208984375 * _1865;
                vec3 _1869 = _1831 * _1868;
                vec3 _1870 = _1836 * _1866;
                vec3 _1871 = _1836 * _1868;
                float _1873 = shadowTexel * (-0.75);
                vec3 _1875 = (_1869 + _1870) + vec3(_1873, _1873, 0.0);
                vec2 _1879 = vec2(float(_1762 - 2 * (_1762 / 2)), float(_1762 / 2)) + vec3(vec3(((_1687 * shadowAreas[_1762].x) + vec2(0.5)) + shadowAreas[_1762].yz, _1676).xy + (_1810 * shadowTexel), _1850).xy;
                vec3 _1892 = (_1867 - _1871) + vec3(_1846, _1873, 0.0);
                vec3 _1906 = (_1871 - _1867) + vec3(_1873, _1846, 0.0);
                vec3 _1920 = (vec3(_1846, _1846, 0.0) - _1869) - _1870;
                float _1933 = 2.5 * shadowTexel;
                _2167 = clamp(((((((textureLod(shadowMap, vec3((_1879 + _1875.xy) * shadowSpace, _1850 + min(_1875.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1879 + _1892.xy) * shadowSpace, _1850 + min(_1892.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1879 + _1906.xy) * shadowSpace, _1850 + min(_1906.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1879 + _1920.xy) * shadowSpace, _1850 + min(_1920.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1933 / clamp(1.5 * _1862, shadowTexel * 0.3125, _1933), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _2171 = clamp(((_1761 - _1683) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _2312;
            if (_2171 > 0.0)
            {
                int _2175 = _1762 + 1;
                float _2310;
                if (_2175 < shadowCount)
                {
                    vec3 _2196 = vec3(_1665.xy * shadowAreas[_2175].x, _1778);
                    vec3 _2201 = vec3(_1666.xy * shadowAreas[_2175].x, _1780);
                    float _2211 = shadowTexel * 0.75;
                    float _2215 = _1676 - ((shadowTexelDepth / shadowAreas[_2175].x) * (1.0 + (2.5 * _1796)));
                    vec2 _2223 = abs(_2196.xy) + abs(_2201.xy);
                    float _2227 = max(max(_2223.x, _2223.y), 1.0000000116860974230803549289703e-07);
                    float _2230 = min(1.0, (10.0 * shadowTexel) / _2227);
                    float _2231 = 0.560000002384185791015625 * _2230;
                    vec3 _2232 = _2196 * _2231;
                    float _2233 = 0.189999997615814208984375 * _2230;
                    vec3 _2234 = _2196 * _2233;
                    vec3 _2235 = _2201 * _2231;
                    vec3 _2236 = _2201 * _2233;
                    float _2238 = shadowTexel * (-0.75);
                    vec3 _2240 = (_2234 + _2235) + vec3(_2238, _2238, 0.0);
                    vec2 _2244 = vec2(float(_2175 - 2 * (_2175 / 2)), float(_2175 / 2)) + vec3(vec3(((_1687 * shadowAreas[_2175].x) + vec2(0.5)) + shadowAreas[_2175].yz, _1676).xy + (_1810 * shadowTexel), _2215).xy;
                    vec3 _2257 = (_2232 - _2236) + vec3(_2211, _2238, 0.0);
                    vec3 _2271 = (_2236 - _2232) + vec3(_2238, _2211, 0.0);
                    vec3 _2285 = (vec3(_2211, _2211, 0.0) - _2234) - _2235;
                    float _2298 = 2.5 * shadowTexel;
                    _2310 = clamp(((((((textureLod(shadowMap, vec3((_2244 + _2240.xy) * shadowSpace, _2215 + min(_2240.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2244 + _2257.xy) * shadowSpace, _2215 + min(_2257.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2244 + _2271.xy) * shadowSpace, _2215 + min(_2271.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2244 + _2285.xy) * shadowSpace, _2215 + min(_2285.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2298 / clamp(1.5 * _2227, shadowTexel * 0.3125, _2298), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _2310 = 1.0;
                }
                _2312 = mix(_2167, _2310, _2171);
            }
            else
            {
                _2312 = _2167;
            }
            _2314 = 1.0 - _2312;
            break;
        } while(false);
        float _2315 = 1.0 - _2314;
        bool _2322;
        if (softShadows != 0)
        {
            _2322 = _842 > 0.0;
        }
        else
        {
            _2322 = false;
        }
        float _2360;
        if (_2322)
        {
            float _2336 = (0.02999999932944774627685546875 * _842) + 0.0199999995529651641845703125;
            bool _2339 = abs(dFdx(_842)) < _2336;
            float _2344 = float(abs(dFdy(_842)) < _2336);
            float _2355 = 2.0;
            float _2356 = 1.0;
            _2360 = ((_2315 + (float(_2339) * (_2315 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_2315))))) + (_2344 * (_2315 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_2315))))) / ((_2339 ? 2.0 : 1.0) + _2344);
        }
        else
        {
            _2360 = _2315;
        }
        float _2403;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2403 = 1.0;
                break;
            }
            vec2 _2380 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2382 = abs(_2380 - vec2(0.5));
            _2403 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2380, 0.0).x, clamp((0.5 - max(_2382.x, _2382.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _2405 = _2360 * _2403;
    }
    else
    {
        _2405 = 0.0;
    }
    vec2 _2408 = dFdx(pass_TEXCOORD0.xz);
    vec2 _2409 = dFdy(pass_TEXCOORD0.xz);
    float _2411 = max(length(_514), 0.00999999977648258209228515625);
    float _2419 = (min(3.8399998629756737500429153442383e-06 * pow(_2411, 3.4100000858306884765625), 0.2199999988079071044921875) * capMoves.w) * smoothstep(0.300000011920928955078125, 1.5, pass_TEXCOORD0.w);
    vec2 _2421 = _514 / vec2(_2411);
    vec2 _2425 = pass_TEXCOORD0.xz - capMoves.xy;
    float _2427 = clamp(_2419 * 14.28571414947509765625, 0.0, 1.0);
    float _2434 = clamp((sqrt(length(_2408) * length(_2409)) * 1.60000002384185791015625) - 0.4000000059604644775390625, 0.0, 1.0);
    bool _2438;
    if (_441)
    {
        _2438 = _2419 >= 0.0003000000142492353916168212890625;
    }
    else
    {
        _2438 = false;
    }
    bool _2442;
    if (_2438)
    {
        _2442 = _2434 < 1.0;
    }
    else
    {
        _2442 = false;
    }
    float _2930;
    if (_2442)
    {
        vec4 _2449 = textureGrad(texture3, _2425 * 0.12999999523162841796875, _2408 * 0.12999999523162841796875, _2409 * 0.12999999523162841796875);
        vec4 _2458 = textureGrad(texture3, (_2425.yx * 0.4099999964237213134765625) + vec2(0.300000011920928955078125), _2408.yx * 0.4099999964237213134765625, _2409.yx * 0.4099999964237213134765625);
        float _2459 = _2449.x;
        float _2460 = _2458.x;
        vec2 _2467 = ((vec2(_2459, _2460) - vec2(0.4199999868869781494140625)) * 0.60000002384185791015625) + ((vec2(_2460, _2459) - vec2(0.4199999868869781494140625)) * vec2(0.300000011920928955078125, -0.300000011920928955078125));
        float _2468 = _2425.x;
        float _2470 = _2425.y;
        float _2477 = _2421.x;
        float _2479 = _2421.y;
        float _2481 = (_2477 * 0.800000011920928955078125) - (_2479 * 0.60000002384185791015625);
        float _2484 = (_2477 * 0.60000002384185791015625) + (_2479 * 0.800000011920928955078125);
        vec2 _2487 = (_2425 + _2467) * vec2(0.25);
        vec2 _2488 = floor(_2487);
        vec2 _2492 = _2488 - (floor(_2488 * vec2(0.00390625)) * 256.0);
        float _2496 = _2492.x;
        vec3 _2500 = fract(vec3(_2496, _2492.y, 1.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2505 = _2500 + vec3(dot(_2500, _2500.yxz + vec3(33.3300018310546875)));
        float _2513 = (capMoves.z * 0.25) + fract((_2505.xxy + _2505.yxx) * _2505.zyx).x;
        float _2514 = fract(_2513);
        float _2515 = floor(_2513);
        vec3 _2520 = fract(vec3(_2496, _2492.y, 8.0 + (_2515 - 256.0 * trunc(_2515 / 256.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2525 = _2520 + vec3(dot(_2520, _2520.yxz + vec3(33.3300018310546875)));
        vec3 _2531 = fract((_2525.xxy + _2525.yxx) * _2525.zyx);
        vec3 _2535 = fract(((_2531 * 91.0) + vec3(1.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2540 = _2535 + vec3(dot(_2535, _2535.yxz + vec3(33.3300018310546875)));
        vec3 _2546 = fract((_2540.xxy + _2540.yxx) * _2540.zyx);
        float _2550 = (0.300000011920928955078125 * _2427) + 0.0199999995529651641845703125;
        float _2557 = mix(0.449999988079071044921875, 1.0, _2546.x);
        float _2559 = _2546.y - 0.5;
        vec2 _2561 = vec2(-_2479, _2477);
        vec2 _2564 = normalize(_2421 + (_2561 * _2559));
        vec2 _2571 = (((_2487 - _2488) - vec2(0.5)) - ((_2531.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 4.0;
        float _2578 = dot(_2571, vec2(-_2564.y, _2564.x)) / (1.2799999713897705078125 * _2557);
        float _2583 = (1.440000057220458984375 * _2557) * (1.0 - exp(_2514 * (-6.0)));
        float _2593 = dot(_2571, _2564) + ((4.0 * _2557) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2578) * _2559)) + ((0.0500000007450580596923828125 * _2578) * _2578)));
        vec2 _2622 = (vec2((_2468 * 0.800000011920928955078125) - (_2470 * 0.60000002384185791015625), (_2468 * 0.60000002384185791015625) + (_2470 * 0.800000011920928955078125)) + (_2467 * 0.800000011920928955078125)) * vec2(0.3125);
        vec2 _2623 = floor(_2622);
        vec2 _2627 = _2623 - (floor(_2623 * vec2(0.00312500004656612873077392578125)) * 320.0);
        float _2629 = _2627.x;
        vec3 _2633 = fract(vec3(_2629, _2627.y, 2.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2638 = _2633 + vec3(dot(_2633, _2633.yxz + vec3(33.3300018310546875)));
        float _2646 = (capMoves.z * 0.3125) + fract((_2638.xxy + _2638.yxx) * _2638.zyx).x;
        float _2647 = fract(_2646);
        float _2648 = floor(_2646);
        vec3 _2653 = fract(vec3(_2629, _2627.y, 9.0 + (_2648 - 320.0 * trunc(_2648 / 320.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2658 = _2653 + vec3(dot(_2653, _2653.yxz + vec3(33.3300018310546875)));
        vec3 _2664 = fract((_2658.xxy + _2658.yxx) * _2658.zyx);
        vec3 _2668 = fract(((_2664 * 91.0) + vec3(2.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2673 = _2668 + vec3(dot(_2668, _2668.yxz + vec3(33.3300018310546875)));
        vec3 _2679 = fract((_2673.xxy + _2673.yxx) * _2673.zyx);
        float _2688 = mix(0.449999988079071044921875, 1.0, _2679.x);
        float _2690 = _2679.y - 0.5;
        vec2 _2695 = normalize(vec2(_2481, _2484) + (vec2(-_2484, _2481) * _2690));
        vec2 _2702 = (((_2622 - _2623) - vec2(0.5)) - ((_2664.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 3.2000000476837158203125;
        float _2709 = dot(_2702, vec2(-_2695.y, _2695.x)) / (1.02400004863739013671875 * _2688);
        float _2714 = (1.15200006961822509765625 * _2688) * (1.0 - exp(_2647 * (-6.0)));
        float _2724 = dot(_2702, _2695) + ((3.2000000476837158203125 * _2688) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2709) * _2690)) + ((0.0500000007450580596923828125 * _2709) * _2709)));
        float _2755 = _2427 * _2427;
        vec2 _2756 = ((_2425 + vec2(1.7000000476837158203125)) + (_2467 * 1.60000002384185791015625)) * vec2(0.125);
        vec2 _2757 = floor(_2756);
        vec2 _2761 = _2757 - (floor(_2757 * vec2(0.0078125)) * 128.0);
        float _2763 = _2761.x;
        vec3 _2767 = fract(vec3(_2763, _2761.y, 3.0) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2772 = _2767 + vec3(dot(_2767, _2767.yxz + vec3(33.3300018310546875)));
        float _2780 = (capMoves.z * 0.15625) + fract((_2772.xxy + _2772.yxx) * _2772.zyx).x;
        float _2781 = fract(_2780);
        float _2782 = floor(_2780);
        vec3 _2787 = fract(vec3(_2763, _2761.y, 10.0 + (_2782 - 160.0 * trunc(_2782 / 160.0))) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2792 = _2787 + vec3(dot(_2787, _2787.yxz + vec3(33.3300018310546875)));
        vec3 _2798 = fract((_2792.xxy + _2792.yxx) * _2792.zyx);
        vec3 _2802 = fract(((_2798 * 91.0) + vec3(3.0)) * vec3(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125));
        vec3 _2807 = _2802 + vec3(dot(_2802, _2802.yxz + vec3(33.3300018310546875)));
        vec3 _2813 = fract((_2807.xxy + _2807.yxx) * _2807.zyx);
        float _2824 = mix(0.449999988079071044921875, 1.0, _2813.x);
        float _2826 = _2813.y - 0.5;
        vec2 _2829 = normalize(_2421 + (_2561 * _2826));
        vec2 _2836 = (((_2756 - _2757) - vec2(0.5)) - ((_2798.xy - vec2(0.5)) * 0.3499999940395355224609375)) * 8.0;
        float _2843 = dot(_2836, vec2(-_2829.y, _2829.x)) / (2.559999942779541015625 * _2824);
        float _2848 = (2.88000011444091796875 * _2824) * (1.0 - exp(_2781 * (-6.0)));
        float _2858 = dot(_2836, _2829) + ((8.0 * _2824) * ((0.1599999964237213134765625 + ((0.100000001490116119384765625 * _2843) * _2826)) + ((0.0500000007450580596923828125 * _2843) * _2843)));
        float _2885 = max(max((((((clamp((_2427 - _2531.z) / _2550, 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2546.z)) * ((clamp((_2583 - _2593) / (_2557 * 0.16000001132488250732421875), 0.0, 1.0) * clamp((_2593 / (0.4000000059604644775390625 * _2557)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2593 / max(_2583, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2578)), 0.0, 1.0)) * clamp(_2514 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2514), (((((clamp((_2427 - _2664.z) / _2550, 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2679.z)) * ((clamp((_2714 - _2724) / (_2688 * 0.12800000607967376708984375), 0.0, 1.0) * clamp((_2724 / (0.3200000226497650146484375 * _2688)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2724 / max(_2714, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2709)), 0.0, 1.0)) * clamp(_2647 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2647)), (((((clamp((_2755 - _2798.z) / ((0.300000011920928955078125 * _2755) + 0.0199999995529651641845703125), 0.0, 1.0) * mix(0.800000011920928955078125, 1.0, _2813.z)) * ((clamp((_2848 - _2858) / (_2824 * 0.3200000226497650146484375), 0.0, 1.0) * clamp((_2858 / (0.800000011920928955078125 * _2824)) + 0.5, 0.0, 1.0)) * mix(0.5, 1.0, clamp(_2858 / max(_2848, 0.00999999977648258209228515625), 0.0, 1.0)))) * clamp(2.5 * (1.0 - abs(_2843)), 0.0, 1.0)) * clamp(_2781 * 14.0, 0.0, 1.0)) * 1.5) * (1.0 - _2781));
        vec2 _2895 = vec2(-capLines.y, capLines.x);
        _2930 = max(_2885, (clamp((((capCover * capMoves.w) * clamp(_2419 * 100.0, 0.0, 1.0)) - 0.0199999995529651641845703125) * 12.0, 0.0, 1.0) * clamp((textureGrad(texture3, vec2(dot(_2425, capLines) * 0.039999999105930328369140625, (dot(_2425, _2895) * 0.3300000131130218505859375) + ((_2459 - 0.4199999868869781494140625) * 0.25)), vec2(dot(_2408, capLines) * 0.039999999105930328369140625, dot(_2408, _2895) * 0.3300000131130218505859375), vec2(dot(_2409, capLines) * 0.039999999105930328369140625, dot(_2409, _2895) * 0.3300000131130218505859375)).x * 2.2000000476837158203125) - 0.75, 0.0, 1.0)) * 0.800000011920928955078125);
    }
    else
    {
        _2930 = 0.0;
    }
    float _2932 = _2930 * (1.0 - _2434);
    float _2938;
    if (_2438)
    {
        _2938 = (_2419 * _2434) * 1.5;
    }
    else
    {
        _2938 = 0.0;
    }
    float _2941 = 1.0 - pass_TEXCOORD2.x;
    float _2947;
    if (_2941 > 0.01200000010430812835693359375)
    {
        _2947 = _2941 * 1.14999997615814208984375;
    }
    else
    {
        _2947 = 0.0;
    }
    float _2948 = max(_2947, _2932);
    float _2951 = max(_2947, (_2932 * _2932) * 0.60000002384185791015625);
    bool _2956;
    if (_2948 <= 0.0)
    {
        _2956 = _2938 > 0.0;
    }
    else
    {
        _2956 = true;
    }
    float _3209;
    vec3 _3210;
    if (_2956)
    {
        vec2 _2964 = pass_TEXCOORD0.xz - (foamLeans * pass_TEXCOORD0.y);
        vec2 _2968 = ((_2964 - pass_TEXCOORD3.xy) + (vec2(0.37000000476837158203125, 0.709999978542327880859375) * _546)) * vec2(0.58823525905609130859375);
        vec2 _2973 = (((_2964 - pass_TEXCOORD3.zw) + (vec2(0.589999973773956298828125, 0.23000000417232513427734375) * _552)) + vec2(0.800000011920928955078125)) * vec2(0.58823525905609130859375);
        vec4 _2975 = texture(texture3, _2968);
        vec4 _2977 = texture(texture3, _2973);
        float _2987 = 0.4199999868869781494140625 + ((mix(_2975.x, _2977.x, _543) - 0.4199999868869781494140625) * inversesqrt((_543 * _543) + (_625 * _625)));
        bool _2988 = _543 > 0.5;
        float _3075;
        if (_2988)
        {
            vec2 _3035 = dFdx(_2964);
            vec2 _3036 = dFdy(_2964);
            float _3037 = _3035.x;
            float _3038 = _3036.y;
            float _3040 = _3035.y;
            float _3041 = _3036.x;
            float _3043 = (_3037 * _3038) - (_3040 * _3041);
            vec2 _3052 = vec2((abs(_3043) > 9.9999999600419720025001879548654e-13) ? _3043 : 9.9999999600419720025001879548654e-13);
            vec2 _3053 = ((dFdx(_2973) * _3038) - (dFdy(_2973) * _3040)) / _3052;
            vec2 _3059 = ((dFdy(_2973) * _3037) - (dFdx(_2973) * _3041)) / _3052;
            _3075 = smoothstep(0.25, 0.75, (2.0 * abs((_3053.x * _3059.y) - (_3053.y * _3059.x))) / max(dot(_3053, _3053) + dot(_3059, _3059), 9.9999999747524270787835121154785e-07));
        }
        else
        {
            vec2 _2995 = dFdx(_2964);
            vec2 _2996 = dFdy(_2964);
            float _2997 = _2995.x;
            float _2998 = _2996.y;
            float _3000 = _2995.y;
            float _3001 = _2996.x;
            float _3003 = (_2997 * _2998) - (_3000 * _3001);
            vec2 _3012 = vec2((abs(_3003) > 9.9999999600419720025001879548654e-13) ? _3003 : 9.9999999600419720025001879548654e-13);
            vec2 _3013 = ((dFdx(_2968) * _2998) - (dFdy(_2968) * _3000)) / _3012;
            vec2 _3019 = ((dFdy(_2968) * _2997) - (dFdx(_2968) * _3001)) / _3012;
            _3075 = smoothstep(0.25, 0.75, (2.0 * abs((_3013.x * _3019.y) - (_3013.y * _3019.x))) / max(dot(_3013, _3013) + dot(_3019, _3019), 9.9999999747524270787835121154785e-07));
        }
        vec4 _3077 = mix(vec4(0.0, 0.60000002384185791015625, 0.5, 0.5), mix(_2975, _2977, vec4(float(_2988))), vec4(_3075));
        float _3078 = _2964.x;
        float _3080 = _2964.y;
        float _3100 = (_2948 * mix(1.0, 0.449999988079071044921875 + (1.2999999523162841796875 * texture(texture3, vec2((_3078 * 0.800000011920928955078125) - (_3080 * 0.60000002384185791015625), (_3078 * 0.60000002384185791015625) + (_3080 * 0.800000011920928955078125)) * 0.1369999945163726806640625).x), clamp(1.60000002384185791015625 - _2948, 0.0, 1.0))) + (0.0599999986588954925537109375 * clamp(_2948 * 2.0, 0.0, 1.0));
        float _3105 = max(length(dFdx(_2964)), length(dFdy(_2964)));
        float _3122 = _3077.y;
        float _3124 = clamp((_3100 - _2987) + 0.20000000298023223876953125, 0.0, 1.0) * mix(0.699999988079071044921875, 1.0, _3122);
        vec2 _3130 = ((_3077.zw * 2.0) - vec2(1.0)) * (1.0 - (_3124 * 0.4000000059604644775390625));
        vec3 _3145 = normalize(_422 + (vec3(_3130.x, 0.0, _3130.y) * 0.60000002384185791015625));
        vec3 _3150 = _3145 * _3145;
        vec3 _3181 = (((((ambientCube[int(_3145.x < 0.0)] * _3150.x) + (ambientCube[(_3145.y < 0.0) ? 3 : 2] * _3150.y)) + (ambientCube[(_3145.z < 0.0) ? 5 : 4] * _3150.z)).xyz * mix(0.550000011920928955078125, 1.0, _3124)) + (sunColor * (_2405 * clamp((dot(_3145, _1646) + 0.1500000059604644775390625) * 0.8695652484893798828125, 0.0, 1.0)))) * mix(0.4199999868869781494140625, 0.7200000286102294921875, _3124);
        float _3184 = clamp((0.949999988079071044921875 - _786) * 4.0, 0.0, 1.0);
        vec3 _3208;
        if (_3184 > 0.0)
        {
            vec2 _3189 = (_2964 * 0.20000000298023223876953125) * vec2(0.58823525905609130859375);
            _3208 = _3181 * (1.0 + (_3184 * clamp((texture(texture3, _3189).x - texture(texture3, _3189 + (foamLeans * 0.02500000037252902984619140625)).x) * 1.2000000476837158203125, -0.3499999940395355224609375, 0.449999988079071044921875)));
        }
        else
        {
            _3208 = _3181;
        }
        _3209 = mix((smoothstep(_2987, _2987 + ((mix(0.2199999988079071044921875, 0.119999997317790985107421875, clamp(_2948, 0.0, 1.0)) + (0.4000000059604644775390625 * clamp(_3105 * 12.0, 0.0, 1.0))) * 2.0), _3100) * clamp((_2948 * 6.0) - 0.20000000298023223876953125, 0.0, 1.0)) * mix((_3122 > 0.1500000059604644775390625) ? 1.0 : 0.3499999940395355224609375, 1.0, clamp((_3124 * 2.0) + (_3105 * 300.0), 0.0, 1.0)), 1.0, _2938);
        _3210 = _3208;
    }
    else
    {
        _3209 = 0.0;
        _3210 = vec3(0.0);
    }
    vec3 _3224 = exp((-(lookTakes + vec3(_2951 * 2.5))) * _1123) * _1632.z;
    float _3239 = 0.980000019073486328125 - _1642;
    vec3 _3241 = reflect(_845, _810);
    vec3 _3248 = _3241;
    _3248.y = (abs(_3241.y) + 0.004999999888241291046142578125) + ((2.5 * _830) * _830);
    vec3 _3249 = normalize(_3248);
    float _3253 = clamp((_830 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _3255 = min(floor(_3253), 4.0);
    vec4 _3257;
    _3257 = vec4(0.0);
    vec4 _3258;
    int _3260 = 0;
    for (;;)
    {
        bool _3270;
        if (_3260 < 4)
        {
            _3270 = _3260 < roomCount;
        }
        else
        {
            _3270 = false;
        }
        if (_3270)
        {
            vec3 _3279 = roomHigh[_3260].xyz - pass_TEXCOORD0.xyz;
            vec3 _3280 = min(pass_TEXCOORD0.xyz - roomLow[_3260].xyz, _3279);
            float _3286 = min(_3280.x, min(_3280.y, _3280.z)) + 0.0500000007450580596923828125;
            float _3291 = clamp(_3286 * 2.857142925262451171875, 0.0, 1.0) + ((_3286 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_3291 <= 0.0)
            {
                _3258 = _3257;
                int _3261 = _3260 + 1;
                _3257 = _3258;
                _3260 = _3261;
                continue;
            }
            float _3295 = _3249.x;
            float _3302;
            if (_3295 < 0.0)
            {
                _3302 = min(_3295, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _3302 = max(_3295, 9.9999997473787516355514526367188e-06);
            }
            float _3303 = _3249.y;
            float _3310;
            if (_3303 < 0.0)
            {
                _3310 = min(_3303, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _3310 = max(_3303, 9.9999997473787516355514526367188e-06);
            }
            float _3311 = _3249.z;
            float _3318;
            if (_3311 < 0.0)
            {
                _3318 = min(_3311, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _3318 = max(_3311, 9.9999997473787516355514526367188e-06);
            }
            vec3 _3319 = vec3(_3302, _3310, _3318);
            vec3 _3323 = max((roomLow[_3260].xyz - pass_TEXCOORD0.xyz) / _3319, _3279 / _3319);
            vec3 _3336 = normalize((pass_TEXCOORD0.xyz + (_3319 * max(min(_3323.x, min(_3323.y, _3323.z)), 0.0))) - roomPlace[_3260].xyz);
            float _3338 = exp2(-_3255);
            vec2 _3341 = vec2(2.0, reflectionRows);
            float _3344 = reflectionSize * _3338;
            vec3 _3354 = _3336 / vec3((abs(_3336.x) + abs(_3336.y)) + abs(_3336.z));
            vec2 _3361 = vec2((_3354.x < 0.0) ? (-1.0) : 1.0, (_3354.z < 0.0) ? (-1.0) : 1.0);
            bool _3363 = _3354.y >= 0.0;
            vec2 _3372;
            if (_3363)
            {
                _3372 = _3354.xz;
            }
            else
            {
                _3372 = (vec2(1.0) - abs(_3354.zx)) * _3361;
            }
            float _3382 = float(_3260);
            float _3393 = exp2((-1.0) - _3255);
            float _3394 = reflectionSize * _3393;
            vec2 _3403;
            if (_3363)
            {
                _3403 = _3354.xz;
            }
            else
            {
                _3403 = (vec2(1.0) - abs(_3354.zx)) * _3361;
            }
            _3258 = _3257 + (vec4(mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _3338), _3382) + ((((((_3372 * 0.5) + vec2(0.5)) * (_3344 - 2.0)) + vec2(1.0)) / vec2(_3344)) * _3338)) / _3341, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _3393), _3382) + ((((((_3403 * 0.5) + vec2(0.5)) * (_3394 - 2.0)) + vec2(1.0)) / vec2(_3394)) * _3393)) / _3341, 0.0).xyz, vec3(_3253 - _3255)), 1.0) * _3291);
            int _3261 = _3260 + 1;
            _3257 = _3258;
            _3260 = _3261;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _3445;
    if (_3257.w > 0.0)
    {
        _3445 = vec4(_3257.xyz / vec3(_3257.w), clamp(_3257.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _3445 = vec4(0.0);
    }
    float _3446 = _830 * _830;
    vec3 _3449 = normalize(_3249 + vec3(0.0, _3446, 0.0));
    bool _3459;
    if (skyRow >= 0)
    {
        _3459 = bakedRange <= 0.0;
    }
    else
    {
        _3459 = false;
    }
    vec3 _3607;
    if (_3459)
    {
        float _3516 = clamp(((_830 * 0.5) - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
        float _3518 = min(floor(_3516), 4.0);
        float _3520 = exp2(-_3518);
        vec2 _3523 = vec2(2.0, reflectionRows);
        float _3526 = reflectionSize * _3520;
        vec3 _3536 = _3449 / vec3((abs(_3449.x) + abs(_3449.y)) + abs(_3449.z));
        vec2 _3543 = vec2((_3536.x < 0.0) ? (-1.0) : 1.0, (_3536.z < 0.0) ? (-1.0) : 1.0);
        bool _3545 = _3536.y >= 0.0;
        vec2 _3554;
        if (_3545)
        {
            _3554 = _3536.xz;
        }
        else
        {
            _3554 = (vec2(1.0) - abs(_3536.zx)) * _3543;
        }
        float _3564 = float(skyRow);
        float _3575 = exp2((-1.0) - _3518);
        float _3576 = reflectionSize * _3575;
        vec2 _3585;
        if (_3545)
        {
            _3585 = _3536.xz;
        }
        else
        {
            _3585 = (vec2(1.0) - abs(_3536.zx)) * _3543;
        }
        _3607 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _3520), _3564) + ((((((_3554 * 0.5) + vec2(0.5)) * (_3526 - 2.0)) + vec2(1.0)) / vec2(_3526)) * _3520)) / _3523, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _3575), _3564) + ((((((_3585 * 0.5) + vec2(0.5)) * (_3576 - 2.0)) + vec2(1.0)) / vec2(_3576)) * _3575)) / _3523, 0.0).xyz, vec3(_3516 - _3518));
    }
    else
    {
        vec3 _3512;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _3470 = _3449 * _3449;
                _3512 = (((ambientCube[int(_3449.x < 0.0)] * _3470.x) + (ambientCube[(_3449.y < 0.0) ? 3 : 2] * _3470.y)) + (ambientCube[(_3449.z < 0.0) ? 5 : 4] * _3470.z)).xyz;
                break;
            }
            float _3499 = _3449.y;
            float _3504 = 0.25 * _3446;
            _3512 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_3499, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _3504, 0.0199999995529651641845703125 + _3504, _3499)));
            break;
        } while(false);
        _3607 = _3512;
    }
    vec3 _3611 = mix(_3607, _3445.xyz, vec3(_3445.w));
    vec3 _3804;
    if (_882)
    {
        float _3616 = (0.60000002384185791015625 * _842) + 4.0;
        float _3618 = 0.1500000059604644775390625 + (0.0199999995529651641845703125 * _842);
        vec2 _3763;
        bool _3764;
        do
        {
            vec4 _3625 = toClip * vec4(pass_TEXCOORD0.xyz + vec3(0.0, 0.00999999977648258209228515625, 0.0), 1.0);
            vec4 _3630 = toClip * vec4(_3249, 0.0);
            float _3633;
            float _3638;
            vec2 _3758;
            bool _3759;
            vec2 _3760;
            bool _3761;
            float _3632 = _842;
            int _3635 = 1;
            float _3637 = 0.0;
            for (;;)
            {
                if (_3635 <= 14)
                {
                    float _3643 = float(_3635) * 0.071428574621677398681640625;
                    _3638 = (_3616 * _3643) * sqrt(_3643);
                    vec4 _3647 = _3625 + (_3630 * _3638);
                    _3633 = max(_3647.w, 0.00999999977648258209228515625);
                    vec2 _3658 = vec3(gl_FragCoord.xy + (((_3647.xy / vec2(_3633)) - _844) * sceneSpan.zw), _3633).xy;
                    bool _3669;
                    if (all(greaterThan(_3658, sceneEnds.xy)))
                    {
                        _3669 = all(lessThan(_3658, sceneEnds.zw));
                    }
                    else
                    {
                        _3669 = false;
                    }
                    if (!_3669)
                    {
                        _3758 = _340;
                        _3759 = _339;
                        _3760 = gl_FragCoord.xy;
                        _3761 = false;
                        break;
                    }
                    float _3688 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (_3658 - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                    bool _3693;
                    if (_3688 < _3633)
                    {
                        _3693 = _3688 > 0.0;
                    }
                    else
                    {
                        _3693 = false;
                    }
                    bool _3699;
                    if (_3693)
                    {
                        _3699 = _3688 > (min(_3633, _3632) - _3618);
                    }
                    else
                    {
                        _3699 = false;
                    }
                    if (_3699)
                    {
                        float _3706;
                        _3706 = _3638;
                        float _3704;
                        float _3707;
                        float _3703 = _3637;
                        int _3708 = 0;
                        for (; _3708 < 4; _3703 = _3704, _3706 = _3707, _3708++)
                        {
                            float _3714 = 0.5 * (_3703 + _3706);
                            vec4 _3716 = _3625 + (_3630 * _3714);
                            float _3718 = max(_3716.w, 0.00999999977648258209228515625);
                            float _3738 = distanceScale.x / max(distanceScale.y - textureLod(texture1, (vec3(gl_FragCoord.xy + (((_3716.xy / vec2(_3718)) - _844) * sceneSpan.zw), _3718).xy - distancePlace.xy) * distancePlace.zw, 0.0).x, 1.0000000116860974230803549289703e-07);
                            bool _3743;
                            if (_3738 < _3718)
                            {
                                _3743 = _3738 > 0.0;
                            }
                            else
                            {
                                _3743 = false;
                            }
                            _3707 = _3743 ? _3714 : _3706;
                            _3704 = _3743 ? _3703 : _3714;
                        }
                        vec4 _3745 = _3625 + (_3630 * _3706);
                        float _3747 = max(_3745.w, 0.00999999977648258209228515625);
                        vec2 _3757 = vec3(gl_FragCoord.xy + (((_3745.xy / vec2(_3747)) - _844) * sceneSpan.zw), _3747).xy;
                        _3758 = _3757;
                        _3759 = true;
                        _3760 = _3757;
                        _3761 = true;
                        break;
                    }
                    _3632 = _3633;
                    _3635++;
                    _3637 = _3638;
                    continue;
                }
                else
                {
                    _3758 = _340;
                    _3759 = _339;
                    _3760 = gl_FragCoord.xy;
                    _3761 = false;
                    break;
                }
            }
            if (_3761)
            {
                _3763 = _3758;
                _3764 = _3759;
                break;
            }
            _3763 = _3760;
            _3764 = _3761;
            break;
        } while(false);
        vec3 _3803;
        if (_3764)
        {
            vec2 _3775 = min(_3763 - sceneEnds.xy, sceneEnds.zw - _3763) / abs(sceneSpan.zw);
            vec3 _3783 = textureLod(texture0, clamp(_3763, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
            _3803 = mix(_3611, mix(_3783 * vec3(0.077399380505084991455078125), pow(max((_3783 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _3783)) / vec3(max(exposure, 9.9999997473787516355514526367188e-05)), vec3(clamp(min(_3775.x, _3775.y) * 8.0, 0.0, 1.0)));
        }
        else
        {
            _3803 = _3611;
        }
        _3804 = _3803;
    }
    else
    {
        _3804 = _3611;
    }
    float _3808 = clamp(dot(_810, _1646), 0.0, 1.0);
    vec3 _3810 = normalize(_1646 + _421);
    float _3812 = clamp(dot(_810, _3810), 0.0, 1.0);
    float _3815 = _3446 * _3446;
    float _3819 = (((_3812 * _3815) - _3812) * _3812) + 1.0;
    float _3821 = _3446 / clamp(_3446, 0.0, 1.0);
    float _3827 = 1.0 - _3815;
    float _3830 = sqrt(((_832 * _832) * _3827) + _3815);
    vec3 _3851;
    _3851 = vec3(0.0);
    vec3 _3852;
    int _3854 = 0;
    for (;;)
    {
        bool _3864;
        if (_3854 < 32)
        {
            _3864 = _3854 < lightCount;
        }
        else
        {
            _3864 = false;
        }
        if (_3864)
        {
            int _3876 = int(lightColor[_3854].w);
            int _3877 = _3876 & 3;
            int _3880 = ((_3876 >> 2) & 15) - 1;
            vec3 _4193;
            do
            {
                if (_3877 == 2)
                {
                    vec3 _4002;
                    do
                    {
                        vec3 _3895 = lightPlace[_3854].xyz - pass_TEXCOORD0.xyz;
                        float _3896 = dot(_3895, lightAim[_3854].xyz);
                        float _3898 = dot(_3895, _3895);
                        bool _3904;
                        if ((-_3896) > 0.0)
                        {
                            _3904 = _3898 > (lightPlace[_3854].w * lightPlace[_3854].w);
                        }
                        else
                        {
                            _3904 = true;
                        }
                        if (_3904)
                        {
                            _4002 = vec3(0.0);
                            break;
                        }
                        vec3 _3911 = normalize(cross(lightAim[_3854].xyz, lightSide[_3854].xyz)) * lightSide[_3854].w;
                        float _3913 = _3898 / (lightPlace[_3854].w * lightPlace[_3854].w);
                        float _3916 = clamp(1.0 - (_3913 * _3913), 0.0, 1.0);
                        float _3920 = dot(_3241, lightAim[_3854].xyz);
                        float _3927;
                        if (_3920 < (-0.001000000047497451305389404296875))
                        {
                            _3927 = _3896 / _3920;
                        }
                        else
                        {
                            _3927 = sqrt(_3898);
                        }
                        vec3 _3930 = (pass_TEXCOORD0.xyz + (_3241 * _3927)) - lightPlace[_3854].xyz;
                        vec3 _3945 = ((lightPlace[_3854].xyz + (lightSide[_3854].xyz * clamp(dot(_3930, lightSide[_3854].xyz) / max(dot(lightSide[_3854].xyz, lightSide[_3854].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_3911 * clamp(dot(_3930, _3911) / max(dot(_3911, _3911), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0.xyz;
                        float _3947 = max(length(_3945), 0.001000000047497451305389404296875);
                        vec3 _3949 = vec3(_3947);
                        vec3 _3957 = _3945 / _3949;
                        float _3964 = clamp(dot(_810, _3957), 0.0, 1.0);
                        vec3 _3966 = normalize(_3957 + _421);
                        float _3968 = clamp(dot(_810, _3966), 0.0, 1.0);
                        float _3974 = (((_3968 * _3815) - _3968) * _3968) + 1.0;
                        float _3977 = _3446 / clamp(_3446 + clamp((sqrt((4.0 * length(lightSide[_3854].xyz)) * lightSide[_3854].w) * 0.25) / _3947, 0.0, 1.0), 0.0, 1.0);
                        _4002 = (((((lightColor[_3854].xyz * clamp(dot((-_3945) / _3949, lightAim[_3854].xyz), 0.0, 1.0)) / vec3(max(_3947 * _3947, 0.00999999977648258209228515625))) * _3964) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_421, _3966), 0.0, 1.0), 5.0))) * min((((_3815 / (_3974 * _3974)) * _3977) * _3977) * (0.5 / max((_3964 * _3830) + (_832 * sqrt(((_3964 * _3964) * _3827) + _3815)), 9.9999997473787516355514526367188e-05)), 64.0))) * _3916) * _3916;
                        break;
                    } while(false);
                    _4193 = _4002;
                    break;
                }
                vec3 _4003 = lightPlace[_3854].xyz - pass_TEXCOORD0.xyz;
                float _4004 = dot(_4003, _4003);
                bool _4005 = _3877 == 3;
                float _4012;
                if (_4005)
                {
                    _4012 = max(length(lightSide[_3854].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _4012 = 0.0;
                }
                float _4013 = lightPlace[_3854].w + _4012;
                if (_4004 > (_4013 * _4013))
                {
                    _4193 = vec3(0.0);
                    break;
                }
                vec3 _4064;
                float _4065;
                vec3 _4066;
                if (_4005)
                {
                    vec3 _4022 = lightSide[_3854].xyz / vec3(_4012);
                    float _4023 = dot(_4003, _4022);
                    float _4030 = max(sqrt(max(_4004 - (_4023 * _4023), 0.0)), max(lightAim[_3854].w, 0.0500000007450580596923828125));
                    vec3 _4034 = lightPlace[_3854].xyz + (_4022 * clamp(-_4023, -_4012, _4012));
                    vec3 _4035 = _4034 - pass_TEXCOORD0.xyz;
                    float _4051 = dot(lightSide[_3854].xyz, _3241);
                    _4064 = lightPlace[_3854].xyz + (lightSide[_3854].xyz * clamp(((dot(_3241, _4003) * _4051) - dot(_4003, lightSide[_3854].xyz)) / max(dot(lightSide[_3854].xyz, lightSide[_3854].xyz) - (_4051 * _4051), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _4065 = ((atan((_4012 + _4023) / _4030) + atan((_4012 - _4023) / _4030)) / ((2.0 * _4012) * _4030)) * max(dot(_4035, _4035), max(lightAim[_3854].w * lightAim[_3854].w, 0.00999999977648258209228515625));
                    _4066 = _4034;
                }
                else
                {
                    _4064 = lightPlace[_3854].xyz;
                    _4065 = 1.0;
                    _4066 = lightPlace[_3854].xyz;
                }
                vec3 _4067 = _4066 - pass_TEXCOORD0.xyz;
                float _4068 = dot(_4067, _4067);
                float _4070 = _4068 / (lightPlace[_3854].w * lightPlace[_3854].w);
                float _4073 = clamp(1.0 - (_4070 * _4070), 0.0, 1.0);
                vec3 _4080 = (lightColor[_3854].xyz * ((_4073 * _4073) / max(_4068, max(lightAim[_3854].w * lightAim[_3854].w, 0.00999999977648258209228515625)))) * _4065;
                vec3 _4083 = _4067 * inversesqrt(max(_4068, 9.9999999747524270787835121154785e-07));
                vec3 _4096;
                if (_3877 == 1)
                {
                    float _4093 = clamp((dot(-_4083, lightAim[_3854].xyz) - lightSide[_3854].x) * lightSide[_3854].y, 0.0, 1.0);
                    _4096 = _4080 * (_4093 * _4093);
                }
                else
                {
                    _4096 = _4080;
                }
                bool _4101;
                if (lightAim[_3854].w <= 0.0)
                {
                    _4101 = _3877 != 3;
                }
                else
                {
                    _4101 = false;
                }
                if (_4101)
                {
                    float _4105 = clamp(dot(_810, _4083), 0.0, 1.0);
                    vec3 _4107 = normalize(_4083 + _421);
                    float _4109 = clamp(dot(_810, _4107), 0.0, 1.0);
                    float _4115 = (((_4109 * _3815) - _4109) * _4109) + 1.0;
                    _4193 = (_4096 * _4105) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_421, _4107), 0.0, 1.0), 5.0))) * min((((_3815 / (_4115 * _4115)) * _3821) * _3821) * (0.5 / max((_4105 * _3830) + (_832 * sqrt(((_4105 * _4105) * _3827) + _3815)), 9.9999997473787516355514526367188e-05)), 64.0));
                    break;
                }
                vec3 _4138 = _4064 - pass_TEXCOORD0.xyz;
                vec3 _4141 = (_3241 * dot(_4138, _3241)) - _4138;
                vec3 _4148 = _4138 + (_4141 * clamp(lightAim[_3854].w * inversesqrt(max(dot(_4141, _4141), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _4150 = max(length(_4148), 0.001000000047497451305389404296875);
                vec3 _4152 = _4148 / vec3(_4150);
                float _4157 = clamp(dot(_810, _4152), 0.0, 1.0);
                vec3 _4159 = normalize(_4152 + _421);
                float _4161 = clamp(dot(_810, _4159), 0.0, 1.0);
                float _4167 = (((_4161 * _3815) - _4161) * _4161) + 1.0;
                float _4170 = _3446 / clamp(_3446 + clamp((lightAim[_3854].w * 0.5) / _4150, 0.0, 1.0), 0.0, 1.0);
                _4193 = (_4096 * _4157) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_421, _4159), 0.0, 1.0), 5.0))) * min((((_3815 / (_4167 * _4167)) * _4170) * _4170) * (0.5 / max((_4157 * _3830) + (_832 * sqrt(((_4157 * _4157) * _3827) + _3815)), 9.9999997473787516355514526367188e-05)), 64.0));
                break;
            } while(false);
            bool _4199;
            if (_3880 >= 0)
            {
                _4199 = any(greaterThan(_4193, vec3(0.00200000009499490261077880859375)));
            }
            else
            {
                _4199 = false;
            }
            vec3 _4381;
            if (_4199)
            {
                float _4379;
                do
                {
                    vec3 _4206 = pass_TEXCOORD0.xyz - lightPlace[_3854].xyz;
                    float _4215 = ((2.0 * lightShadowPlace[_3880].w) * length(_4206)) / (lightShadowPlace[_3880].z / lightShadowTexel);
                    vec3 _4225 = _4206 + ((_810 * _4215) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_810, -normalize(_4206)), 0.0, 1.0)))));
                    bool _4231;
                    if (_3877 != 0)
                    {
                        _4231 = _3877 == 3;
                    }
                    else
                    {
                        _4231 = true;
                    }
                    vec3 _4309;
                    vec2 _4310;
                    if (_4231)
                    {
                        int _4300;
                        vec3 _4301;
                        do
                        {
                            vec3 _4249 = abs(_4225);
                            float _4250 = _4249.x;
                            float _4251 = _4249.y;
                            bool _4257;
                            if (_4250 >= _4251)
                            {
                                _4257 = _4250 >= _4249.z;
                            }
                            else
                            {
                                _4257 = false;
                            }
                            if (_4257)
                            {
                                bool _4261 = _4225.x > 0.0;
                                float _4269;
                                if (_4261)
                                {
                                    _4269 = _4225.z;
                                }
                                else
                                {
                                    _4269 = -_4225.z;
                                }
                                _4300 = _4261 ? 0 : 1;
                                _4301 = vec3(_4269, _4225.y, _4250);
                                break;
                            }
                            float _4272 = _4249.z;
                            if (_4251 >= _4272)
                            {
                                bool _4277 = _4225.y > 0.0;
                                float _4285;
                                if (_4277)
                                {
                                    _4285 = _4225.x;
                                }
                                else
                                {
                                    _4285 = -_4225.x;
                                }
                                _4300 = _4277 ? 2 : 3;
                                _4301 = vec3(_4285, _4225.z, _4251);
                                break;
                            }
                            bool _4289 = _4225.z > 0.0;
                            float _4297;
                            if (_4289)
                            {
                                _4297 = -_4225.x;
                            }
                            else
                            {
                                _4297 = _4225.x;
                            }
                            _4300 = _4289 ? 4 : 5;
                            _4301 = vec3(_4297, _4225.y, _4272);
                            break;
                        } while(false);
                        _4309 = _4301;
                        _4310 = lightShadowPlace[_3880].xy + (vec2(float(_4300 - 3 * (_4300 / 3)), float(_4300 / 3)) * lightShadowPlace[_3880].z);
                    }
                    else
                    {
                        bvec3 _4238 = bvec3(abs(lightAim[_3854].y) > 0.9900000095367431640625);
                        vec3 _4241 = normalize(cross(lightAim[_3854].xyz, vec3(_4238.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _4238.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _4238.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _4309 = vec3(dot(_4225, _4241), dot(_4225, cross(_4241, lightAim[_3854].xyz)), dot(_4225, lightAim[_3854].xyz));
                        _4310 = lightShadowPlace[_3880].xy;
                    }
                    if (_4309.z <= 0.0500000007450580596923828125)
                    {
                        _4379 = 1.0;
                        break;
                    }
                    vec2 _4320 = ((_4309.xy / vec2(_4309.z * lightShadowPlace[_3880].w)) * 0.5) + vec2(0.5);
                    bool _4328;
                    if (!any(lessThan(_4320, vec2(0.0))))
                    {
                        _4328 = any(greaterThan(_4320, vec2(1.0)));
                    }
                    else
                    {
                        _4328 = true;
                    }
                    if (_4328)
                    {
                        _4379 = 1.0;
                        break;
                    }
                    float _4338 = (lightPlace[_3854].w / (lightPlace[_3854].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_4309.z - (_4215 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _4339 = vec2(lightShadowTexel);
                    vec2 _4340 = _4310 + _4339;
                    vec2 _4343 = (_4310 + vec2(lightShadowPlace[_3880].z)) - _4339;
                    vec2 _4345 = _4310 + (_4320 * lightShadowPlace[_3880].z);
                    float _4346 = lightShadowTexel * 1.7000000476837158203125;
                    float _4354;
                    _4354 = textureLod(lightShadowMap, vec3(clamp(_4345, _4340, _4343), _4338), 0.0) * 1.5;
                    for (int _4357 = 0; _4357 < 8; )
                    {
                        float _4363 = (float(_4357) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _4354 += textureLod(lightShadowMap, vec3(clamp(_4345 + ((vec2(cos(_4363), sin(_4363)) * (((_4357 - 2 * (_4357 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _4346), _4340, _4343), _4338), 0.0);
                        _4357++;
                        continue;
                    }
                    _4379 = _4354 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _4381 = _4193 * _4379;
            }
            else
            {
                _4381 = _4193;
            }
            _3852 = _3851 + _4381;
            _3851 = _3852;
            _3854++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _4385 = mix(((((mix(waterColor, vec3(0.36000001430511474609375, 0.439999997615814208984375, 0.4199999868869781494140625), vec3(clamp(_2951, 0.0, 1.0) * 0.449999988079071044921875)) * (((ambientCube[2] * 1.0).xyz * 0.89999997615814208984375) + (sunColor * ((_2405 * clamp(_1646.y, 0.0, 1.0)) * 0.5)))) * (vec3(1.0) - _3224)) * _3239) + (_3804 * (0.0199999995529651641845703125 + _1642))) + ((((sunColor * _3808) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_421, _3810), 0.0, 1.0), 5.0))) * min((((_3815 / (_3819 * _3819)) * _3821) * _3821) * (0.5 / max((_3808 * _3830) + (_832 * sqrt(((_3808 * _3808) * _3827) + _3815)), 9.9999997473787516355514526367188e-05)), 64.0))) * _2405) + _3851), _3210, vec3(_3209));
    vec3 _4388 = (_3224 * _3239) * (1.0 - _3209);
    vec3 _4390 = max(vec3(1.0) - _4388, vec3(0.001000000047497451305389404296875));
    vec3 _4394 = (_4385 / _4390) * exposure;
    vec3 _4465;
    do
    {
        if (airHides.y <= 0.0)
        {
            _4465 = _4394;
            break;
        }
        vec3 _4402 = pass_TEXCOORD0.xyz - viewPos;
        float _4404 = max(length(_4402), 0.001000000047497451305389404296875);
        float _4406 = dot(_4402, sunDirection) / _4404;
        float _4409 = airAhead * airAhead;
        float _4415 = inversesqrt(max((1.0 + _4409) - ((2.0 * airAhead) * _4406), 9.9999997473787516355514526367188e-05));
        float _4442 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _4445 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _4446 = _4445 - _4442;
        float _4460;
        if (abs(_4446) > 0.001000000047497451305389404296875)
        {
            _4460 = (exp(-_4442) - exp(-_4445)) / _4446;
        }
        else
        {
            _4460 = exp(-_4442);
        }
        _4465 = mix(((airEven * (1.0 + (_4406 * _4406))) + (airForward * ((((1.0 - _4409) * _4415) * _4415) * _4415))) + airAround, _4394, exp((-airHides) * (_4404 * _4460)));
        break;
    } while(false);
    vec3 _4503;
    if (isUnbounded != 0)
    {
        _4503 = _4465;
    }
    else
    {
        vec3 _4502;
        do
        {
            float _4478 = max(_4465.x, max(_4465.y, _4465.z));
            if (_4478 < 0.7599999904632568359375)
            {
                _4502 = _4465;
                break;
            }
            float _4484 = 1.0 - (0.0576000027358531951904296875 / (_4478 + (-0.519999980926513671875)));
            _4502 = mix(mix(vec3(_4484), (_4465 * _4484) / vec3(_4478), vec3(1.0 / ((0.1500000059604644775390625 * (_4478 - _4484)) + 1.0))), mix(_4465, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_4465, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _4465)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _4503 = _4502;
    }
    bool _4508;
    vec3 _4526;
    do
    {
        _4508 = mistAhead.w <= 0.0;
        if (_4508)
        {
            _4526 = viewPos;
            break;
        }
        vec3 _4513 = pass_TEXCOORD0.xyz - mistEye;
        _4526 = mistEye + (_4513 * min(1.0 / max(dot(_4513, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _4596;
    do
    {
        if (fogThickness <= 0.0)
        {
            _4596 = _4503;
            break;
        }
        vec3 _4534 = pass_TEXCOORD0.xyz - _4526;
        float _4539 = sqrt(dot(_4534, _4534) * dot(sunDirection.xz, sunDirection.xz));
        float _4548;
        if (_4539 > 9.9999997473787516355514526367188e-05)
        {
            _4548 = clamp(dot(_4534.xz, sunDirection.xz) / _4539, 0.0, 1.0);
        }
        else
        {
            _4548 = 0.0;
        }
        float _4573 = max((_4526.y - fogFloor) * fogThinning, -4.0);
        float _4576 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _4577 = _4576 - _4573;
        float _4591;
        if (abs(_4577) > 0.001000000047497451305389404296875)
        {
            _4591 = (exp(-_4573) - exp(-_4576)) / _4577;
        }
        else
        {
            _4591 = exp(-_4573);
        }
        _4596 = mix(mix(fogColor, fogSunColor, vec3(_4548)) + (fogGlow * pow(clamp(dot(normalize(_4534), sunDirection), 0.0, 1.0), 12.0)), _4503, vec3(exp(((-fogThickness) * length(_4534)) * _4591)));
        break;
    } while(false);
    vec3 _4730;
    do
    {
        if (_4508)
        {
            _4730 = _4596;
            break;
        }
        vec3 _4603 = pass_TEXCOORD0.xyz - mistEye;
        float _4607 = dot(_4603, mistAhead.xyz);
        vec2 _4621 = vec2(0.5) + ((vec2(dot(_4603, mistAcross.xyz), dot(_4603, mistUpward.xyz)) * 0.5) / vec2(max(_4607, 9.9999997473787516355514526367188e-05)));
        float _4629 = sqrt(clamp(_4607 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _4632 = floor(_4629 + (-0.5));
        float _4633 = (_4629 - 1.0) - _4632;
        float _4634 = _4632 - 1.0;
        vec4 _4659;
        do
        {
            if (_4634 < 0.0)
            {
                _4659 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4649 = mistTile.xy * 0.5;
            _4659 = textureLod(mistMap, (vec2(_4634 - mistTile.z * trunc(_4634 / mistTile.z), floor(_4634 / mistTile.z)) + clamp(_4621, _4649, vec2(1.0) - _4649)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _4660 = 0.5 - _4633;
        float _4666 = min(_4632 + 1.0, mistUpward.w - 1.0);
        vec4 _4691;
        do
        {
            if (_4666 < 0.0)
            {
                _4691 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4681 = mistTile.xy * 0.5;
            _4691 = textureLod(mistMap, (vec2(_4666 - mistTile.z * trunc(_4666 / mistTile.z), floor(_4666 / mistTile.z)) + clamp(_4621, _4681, vec2(1.0) - _4681)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _4692 = 0.5 + _4633;
        vec4 _4720;
        do
        {
            if (_4632 < 0.0)
            {
                _4720 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _4710 = mistTile.xy * 0.5;
            _4720 = textureLod(mistMap, (vec2(_4632 - mistTile.z * trunc(_4632 / mistTile.z), floor(_4632 / mistTile.z)) + clamp(_4621, _4710, vec2(1.0) - _4710)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _4725 = ((_4659 * ((0.5 * _4660) * _4660)) + (_4720 * (0.75 - (_4633 * _4633)))) + (_4691 * ((0.5 * _4692) * _4692));
        _4730 = (_4596 * _4725.w) + _4725.xyz;
        break;
    } while(false);
    vec3 _4744 = textureLod(texture0, clamp(_1632.xy, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).xyz;
    finalColor = vec4(max((pow(max((_4730 * _4390) + (mix(_4744 * vec3(0.077399380505084991455078125), pow(max((_4744 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(0.0)), vec3(2.400000095367431640625)), step(vec3(0.040449999272823333740234375), _4744)) * (_4388 * _1632.z)), vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), clamp(pass_TEXCOORD0.w * 249.9999847412109375, 0.0, 1.0) * pass_TEXCOORD2.w);
}
