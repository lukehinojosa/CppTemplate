// Made from lit_shown.frag.hlsl by tools/build_shaders.py; edit that file instead. 7cdbd1024f6c5508
const vec3 _153[8] = vec3[](vec3(0.20000000298023223876953125, 0.4199999868869781494140625, 0.949999988079071044921875), vec3(0.1500000059604644775390625, 0.75, 0.89999997615814208984375), vec3(0.1500000059604644775390625, 0.7200000286102294921875, 0.4199999868869781494140625), vec3(0.62000000476837158203125, 0.800000011920928955078125, 0.20000000298023223876953125), vec3(0.959999978542327880859375, 0.819999992847442626953125, 0.180000007152557373046875), vec3(0.959999978542327880859375, 0.550000011920928955078125, 0.14000000059604644775390625), vec3(0.89999997615814208984375, 0.23999999463558197021484375, 0.20000000298023223876953125), vec3(0.800000011920928955078125, 0.25, 0.699999988079071044921875));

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
uniform vec2 shadowSpace;
uniform vec4 shadowAreas[4];
uniform int shadowCount;
uniform int softShadows;
uniform int roomCount;
uniform float reflectionSize;
uniform float reflectionRows;
uniform int skyRow;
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
uniform vec3 patchCentre;
uniform float patchCell;
uniform int shownPart;
uniform vec3 shownPad;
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

uniform sampler2D texture0;
uniform sampler2D texture1;
uniform sampler2D texture3;
uniform sampler2D texture2;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _166 = texture(texture0, pass_TEXCOORD1);
    vec4 _171 = (_166 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    if (_171.w < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _178 = _171.xyz;
    vec3 _183 = _178 * ((_178 * ((_178 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _188 = normalize(pass_TEXCOORD3);
    vec3 _192 = normalize(viewPos - pass_TEXCOORD0);
    float _205;
    if ((surfaceMaps & 1) != 0)
    {
        _205 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _205 = surfaceNumbers.x;
    }
    float _216;
    if ((surfaceMaps & 4) != 0)
    {
        _216 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _216 = surfaceNumbers.y;
    }
    vec3 _268;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _231 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _232 = dFdx(pass_TEXCOORD1);
        vec2 _233 = dFdy(pass_TEXCOORD1);
        vec3 _234 = dFdx(pass_TEXCOORD0);
        vec3 _236 = cross(dFdy(pass_TEXCOORD0), _188);
        vec3 _237 = cross(_188, _234);
        vec3 _242 = (_236 * _232.x) + (_237 * _233.x);
        vec3 _247 = (_236 * _232.y) + (_237 * _233.y);
        float _256 = inversesqrt(max(max(dot(_242, _242), dot(_247, _247)), 9.9999996826552253889678874634872e-21)) * ((dot(_234, _236) < 0.0) ? (-1.0) : 1.0);
        _268 = normalize((((_242 * _256) * _231.x) - ((_247 * _256) * _231.y)) + (_188 * _231.z));
    }
    else
    {
        _268 = _188;
    }
    float _269 = clamp(_216, 0.07999999821186065673828125, 1.0);
    vec3 _270 = dFdx(_268);
    vec3 _271 = dFdy(_268);
    float _276 = _269 * _269;
    float _282 = sqrt(sqrt(clamp((_276 * _276) + min(0.25 * (dot(_270, _270) + dot(_271, _271)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _284 = _183 * (1.0 - _205);
    vec3 _290 = vec3(_205);
    vec3 _291 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _183, _290);
    float _293 = max(dot(_268, _192), 0.001000000047497451305389404296875);
    float _295 = 0.550000011920928955078125 + (0.449999988079071044921875 * _293);
    vec3 _933;
    switch (shownPart)
    {
        case 1:
        {
            _933 = (_268 * 0.5) + vec3(0.5);
            break;
        }
        case 2:
        {
            _933 = _178;
            break;
        }
        case 3:
        {
            _933 = vec3(_282);
            break;
        }
        case 4:
        {
            _933 = _290;
            break;
        }
        case 5:
        {
            vec3 _927;
            do
            {
                bool _867;
                if (dot(_268, normalize(sunDirection)) > 0.0)
                {
                    _867 = !any(greaterThan(sunColor, vec3(0.0)));
                }
                else
                {
                    _867 = true;
                }
                if (_867)
                {
                    _927 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                if (shadowsEnabled == 0)
                {
                    _927 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                vec3 _881 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
                float _885 = 1.0 - (32.0 * shadowTexel);
                int _887;
                _887 = -1;
                int _888;
                for (int _890 = 3; _890 >= 0; _887 = _888, _890--)
                {
                    bool _914;
                    if (_890 < shadowCount)
                    {
                        vec2 _908 = abs(((_881.xy - vec2(0.5)) * shadowAreas[_890].x) + shadowAreas[_890].yz);
                        _914 = (max(_908.x, _908.y) * 2.0) < _885;
                    }
                    else
                    {
                        _914 = false;
                    }
                    _888 = _914 ? _890 : _887;
                }
                int _917 = (_881.z > 1.0) ? (-1) : _887;
                vec3 _926;
                if (_917 < 0)
                {
                    _926 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                }
                else
                {
                    _926 = _153[(_917 * 2) & 7];
                }
                _927 = _926;
                break;
            } while(false);
            _933 = _927 * _295;
            break;
        }
        case 6:
        {
            vec3 _851;
            do
            {
                int _312;
                _312 = -1;
                float _310;
                int _313;
                float _309 = 9.9999997473787516355514526367188e-05;
                int _314 = 0;
                for (;;)
                {
                    bool _324;
                    if (_314 < 32)
                    {
                        _324 = _314 < lightCount;
                    }
                    else
                    {
                        _324 = false;
                    }
                    if (_324)
                    {
                        int _336 = int(lightColor[_314].w);
                        int _337 = _336 & 3;
                        float _837;
                        if ((((_336 >> 2) & 15) - 1) >= 0)
                        {
                            vec3 _835;
                            do
                            {
                                if (_337 == 2)
                                {
                                    vec3 _610;
                                    do
                                    {
                                        vec3 _359 = lightPlace[_314].xyz - pass_TEXCOORD0;
                                        float _360 = dot(_359, lightAim[_314].xyz);
                                        float _362 = dot(_359, _359);
                                        bool _368;
                                        if ((-_360) > 0.0)
                                        {
                                            _368 = _362 > (lightPlace[_314].w * lightPlace[_314].w);
                                        }
                                        else
                                        {
                                            _368 = true;
                                        }
                                        if (_368)
                                        {
                                            _610 = vec3(0.0);
                                            break;
                                        }
                                        vec3 _375 = normalize(cross(lightAim[_314].xyz, lightSide[_314].xyz)) * lightSide[_314].w;
                                        vec3 _376 = lightPlace[_314].xyz - lightSide[_314].xyz;
                                        vec3 _379 = normalize((_376 - _375) - pass_TEXCOORD0);
                                        vec3 _380 = lightPlace[_314].xyz + lightSide[_314].xyz;
                                        vec3 _383 = normalize((_380 - _375) - pass_TEXCOORD0);
                                        vec3 _386 = normalize((_380 + _375) - pass_TEXCOORD0);
                                        vec3 _389 = normalize((_376 + _375) - pass_TEXCOORD0);
                                        float _391 = dot(_379, _383);
                                        float _392 = abs(_391);
                                        float _400 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _392)) * _392)) / (3.41759395599365234375 + ((4.1616725921630859375 + _392) * _392));
                                        float _411;
                                        if (_391 > 0.0)
                                        {
                                            _411 = _400;
                                        }
                                        else
                                        {
                                            _411 = (0.5 * inversesqrt(max(1.0 - (_391 * _391), 1.0000000116860974230803549289703e-07))) - _400;
                                        }
                                        float _414 = dot(_383, _386);
                                        float _415 = abs(_414);
                                        float _423 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _415)) * _415)) / (3.41759395599365234375 + ((4.1616725921630859375 + _415) * _415));
                                        float _434;
                                        if (_414 > 0.0)
                                        {
                                            _434 = _423;
                                        }
                                        else
                                        {
                                            _434 = (0.5 * inversesqrt(max(1.0 - (_414 * _414), 1.0000000116860974230803549289703e-07))) - _423;
                                        }
                                        float _438 = dot(_386, _389);
                                        float _439 = abs(_438);
                                        float _447 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _439)) * _439)) / (3.41759395599365234375 + ((4.1616725921630859375 + _439) * _439));
                                        float _458;
                                        if (_438 > 0.0)
                                        {
                                            _458 = _447;
                                        }
                                        else
                                        {
                                            _458 = (0.5 * inversesqrt(max(1.0 - (_438 * _438), 1.0000000116860974230803549289703e-07))) - _447;
                                        }
                                        float _462 = dot(_389, _379);
                                        float _463 = abs(_462);
                                        float _471 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _463)) * _463)) / (3.41759395599365234375 + ((4.1616725921630859375 + _463) * _463));
                                        float _482;
                                        if (_462 > 0.0)
                                        {
                                            _482 = _471;
                                        }
                                        else
                                        {
                                            _482 = (0.5 * inversesqrt(max(1.0 - (_462 * _462), 1.0000000116860974230803549289703e-07))) - _471;
                                        }
                                        vec3 _484 = (((cross(_379, _383) * _411) + (cross(_383, _386) * _434)) + (cross(_386, _389) * _458)) + (cross(_389, _379) * _482);
                                        vec3 _491;
                                        if (dot(_484, _359) < 0.0)
                                        {
                                            _491 = -_484;
                                        }
                                        else
                                        {
                                            _491 = _484;
                                        }
                                        float _492 = length(_491);
                                        float _500 = _362 / (lightPlace[_314].w * lightPlace[_314].w);
                                        float _503 = clamp(1.0 - (_500 * _500), 0.0, 1.0);
                                        float _506 = (4.0 * length(lightSide[_314].xyz)) * lightSide[_314].w;
                                        vec3 _514 = reflect(-_192, _268);
                                        float _515 = dot(_514, lightAim[_314].xyz);
                                        float _522;
                                        if (_515 < (-0.001000000047497451305389404296875))
                                        {
                                            _522 = _360 / _515;
                                        }
                                        else
                                        {
                                            _522 = sqrt(_362);
                                        }
                                        vec3 _525 = (pass_TEXCOORD0 + (_514 * _522)) - lightPlace[_314].xyz;
                                        vec3 _540 = ((lightPlace[_314].xyz + (lightSide[_314].xyz * clamp(dot(_525, lightSide[_314].xyz) / max(dot(lightSide[_314].xyz, lightSide[_314].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_375 * clamp(dot(_525, _375) / max(dot(_375, _375), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                                        float _542 = max(length(_540), 0.001000000047497451305389404296875);
                                        vec3 _544 = vec3(_542);
                                        vec3 _552 = _540 / _544;
                                        float _559 = clamp(dot(_268, _552), 0.0, 1.0);
                                        vec3 _561 = normalize(_552 + _192);
                                        float _563 = clamp(dot(_268, _561), 0.0, 1.0);
                                        float _566 = _282 * _282;
                                        float _567 = _566 * _566;
                                        float _571 = (((_563 * _567) - _563) * _563) + 1.0;
                                        float _574 = _566 / clamp(_566 + clamp((sqrt(_506) * 0.25) / _542, 0.0, 1.0), 0.0, 1.0);
                                        float _580 = 1.0 - _567;
                                        vec3 _608 = (((((_284 * lightColor[_314].xyz) * max(((_492 * _492) + dot(_268, _491)) / (_492 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_506, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_314].xyz * clamp(dot((-_540) / _544, lightAim[_314].xyz), 0.0, 1.0)) / vec3(max(_542 * _542, 0.00999999977648258209228515625))) * _559) * ((_291 + ((vec3(clamp(50.0 * _291.y, 0.0, 1.0)) - _291) * pow(1.0 - clamp(dot(_192, _561), 0.0, 1.0), 5.0))) * min((((_567 / (_571 * _571)) * _574) * _574) * (0.5 / max((_559 * sqrt(((_293 * _293) * _580) + _567)) + (_293 * sqrt(((_559 * _559) * _580) + _567)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _503;
                                        _610 = _608 * _503;
                                        break;
                                    } while(false);
                                    _835 = _610;
                                    break;
                                }
                                vec3 _611 = lightPlace[_314].xyz - pass_TEXCOORD0;
                                float _612 = dot(_611, _611);
                                bool _613 = _337 == 3;
                                float _620;
                                if (_613)
                                {
                                    _620 = max(length(lightSide[_314].xyz), 0.001000000047497451305389404296875);
                                }
                                else
                                {
                                    _620 = 0.0;
                                }
                                float _621 = lightPlace[_314].w + _620;
                                if (_612 > (_621 * _621))
                                {
                                    _835 = vec3(0.0);
                                    break;
                                }
                                vec3 _627 = reflect(-_192, _268);
                                vec3 _674;
                                float _675;
                                vec3 _676;
                                if (_613)
                                {
                                    vec3 _632 = lightSide[_314].xyz / vec3(_620);
                                    float _633 = dot(_611, _632);
                                    float _640 = max(sqrt(max(_612 - (_633 * _633), 0.0)), max(lightAim[_314].w, 0.0500000007450580596923828125));
                                    vec3 _644 = lightPlace[_314].xyz + (_632 * clamp(-_633, -_620, _620));
                                    vec3 _645 = _644 - pass_TEXCOORD0;
                                    float _661 = dot(lightSide[_314].xyz, _627);
                                    _674 = lightPlace[_314].xyz + (lightSide[_314].xyz * clamp(((dot(_627, _611) * _661) - dot(_611, lightSide[_314].xyz)) / max(dot(lightSide[_314].xyz, lightSide[_314].xyz) - (_661 * _661), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                                    _675 = ((atan((_620 + _633) / _640) + atan((_620 - _633) / _640)) / ((2.0 * _620) * _640)) * max(dot(_645, _645), max(lightAim[_314].w * lightAim[_314].w, 0.00999999977648258209228515625));
                                    _676 = _644;
                                }
                                else
                                {
                                    _674 = lightPlace[_314].xyz;
                                    _675 = 1.0;
                                    _676 = lightPlace[_314].xyz;
                                }
                                vec3 _677 = _676 - pass_TEXCOORD0;
                                float _678 = dot(_677, _677);
                                float _680 = _678 / (lightPlace[_314].w * lightPlace[_314].w);
                                float _683 = clamp(1.0 - (_680 * _680), 0.0, 1.0);
                                vec3 _690 = (lightColor[_314].xyz * ((_683 * _683) / max(_678, max(lightAim[_314].w * lightAim[_314].w, 0.00999999977648258209228515625)))) * _675;
                                vec3 _693 = _677 * inversesqrt(max(_678, 9.9999999747524270787835121154785e-07));
                                vec3 _706;
                                if (_337 == 1)
                                {
                                    float _703 = clamp((dot(-_693, lightAim[_314].xyz) - lightSide[_314].x) * lightSide[_314].y, 0.0, 1.0);
                                    _706 = _690 * (_703 * _703);
                                }
                                else
                                {
                                    _706 = _690;
                                }
                                bool _711;
                                if (lightAim[_314].w <= 0.0)
                                {
                                    _711 = _337 != 3;
                                }
                                else
                                {
                                    _711 = false;
                                }
                                if (_711)
                                {
                                    float _715 = clamp(dot(_268, _693), 0.0, 1.0);
                                    vec3 _717 = normalize(_693 + _192);
                                    float _719 = clamp(dot(_268, _717), 0.0, 1.0);
                                    float _722 = _282 * _282;
                                    float _723 = _722 * _722;
                                    float _727 = (((_719 * _723) - _719) * _719) + 1.0;
                                    float _729 = _722 / clamp(_722, 0.0, 1.0);
                                    float _735 = 1.0 - _723;
                                    _835 = (_706 * _715) * (_284 + ((_291 + ((vec3(clamp(50.0 * _291.y, 0.0, 1.0)) - _291) * pow(1.0 - clamp(dot(_192, _717), 0.0, 1.0), 5.0))) * min((((_723 / (_727 * _727)) * _729) * _729) * (0.5 / max((_715 * sqrt(((_293 * _293) * _735) + _723)) + (_293 * sqrt(((_715 * _715) * _735) + _723)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                    break;
                                }
                                vec3 _763 = _674 - pass_TEXCOORD0;
                                vec3 _766 = (_627 * dot(_763, _627)) - _763;
                                vec3 _773 = _763 + (_766 * clamp(lightAim[_314].w * inversesqrt(max(dot(_766, _766), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                                float _775 = max(length(_773), 0.001000000047497451305389404296875);
                                vec3 _781 = _773 / vec3(_775);
                                float _786 = clamp(dot(_268, _781), 0.0, 1.0);
                                vec3 _788 = normalize(_781 + _192);
                                float _790 = clamp(dot(_268, _788), 0.0, 1.0);
                                float _793 = _282 * _282;
                                float _794 = _793 * _793;
                                float _798 = (((_790 * _794) - _790) * _790) + 1.0;
                                float _801 = _793 / clamp(_793 + clamp((lightAim[_314].w * 0.5) / _775, 0.0, 1.0), 0.0, 1.0);
                                float _807 = 1.0 - _794;
                                _835 = ((_706 * clamp(dot(_268, _693), 0.0, 1.0)) * _284) + ((_706 * _786) * ((_291 + ((vec3(clamp(50.0 * _291.y, 0.0, 1.0)) - _291) * pow(1.0 - clamp(dot(_192, _788), 0.0, 1.0), 5.0))) * min((((_794 / (_798 * _798)) * _801) * _801) * (0.5 / max((_786 * sqrt(((_293 * _293) * _807) + _794)) + (_293 * sqrt(((_786 * _786) * _807) + _794)), 9.9999997473787516355514526367188e-05)), 64.0)));
                                break;
                            } while(false);
                            _837 = dot(_835, vec3(0.333000004291534423828125));
                        }
                        else
                        {
                            _837 = 0.0;
                        }
                        _313 = (_837 > _309) ? _314 : _312;
                        _310 = max(_309, _837);
                        _309 = _310;
                        _312 = _313;
                        _314++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                if (_312 < 0)
                {
                    _851 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875);
                    break;
                }
                _851 = _153[(((int(lightColor[_312].w) >> 2) & 15) - 1) & 7];
                break;
            } while(false);
            _933 = _851 * _295;
            break;
        }
        default:
        {
            _933 = vec3(0.1599999964237213134765625, 0.1599999964237213134765625, 0.17000000178813934326171875) * _295;
            break;
        }
    }
    finalColor = vec4(_933, 1.0);
}
