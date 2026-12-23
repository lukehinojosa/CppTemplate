// Made from lit_plain_raised.frag.hlsl by tools/build_shaders.py; edit that file instead. df7ac8aa9e744098
#if defined(GL_EXT_control_flow_attributes)
#extension GL_EXT_control_flow_attributes : require
#define SPIRV_CROSS_FLATTEN [[flatten]]
#define SPIRV_CROSS_BRANCH [[dont_flatten]]
#define SPIRV_CROSS_UNROLL [[unroll]]
#define SPIRV_CROSS_LOOP [[dont_unroll]]
#else
#define SPIRV_CROSS_FLATTEN
#define SPIRV_CROSS_BRANCH
#define SPIRV_CROSS_UNROLL
#define SPIRV_CROSS_LOOP
#endif

uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
uniform vec4 surfaceRaise;
uniform vec4 surfaceBend;
uniform vec4 surfaceDetail;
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
uniform sampler2D texture0;
uniform sampler2D texture3;
uniform sampler2D texture4;
uniform sampler2D bakedMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2D texture5;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
in vec3 pass_TEXCOORD6;
in vec3 pass_TEXCOORD7;
in vec2 pass_TEXCOORD8;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _295;
    vec3 _298;
    vec3 _299;
    float _300;
    vec2 _258 = dFdx(pass_TEXCOORD1);
    vec2 _259 = dFdy(pass_TEXCOORD1);
    float _262 = _258.x;
    float _263 = _259.y;
    float _265 = _258.y;
    float _266 = _259.x;
    float _271 = max(sqrt(abs((_262 * _263) - (_265 * _266))), 9.9999999392252902907785028219223e-09);
    float _276 = max(log2(_271 * surfaceRaise.w), 0.0);
    vec2 _283 = floor(pass_TEXCOORD1 / vec2(exp2(ceil(log2(_271 * 1.5)))));
    float _288 = fract(52.98291778564453125 * fract(dot(_283 - vec2(4096.0) * trunc(_283 / vec2(4096.0)), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _292 = floor(max(_276 - 0.5, 0.0) + _288);
    float _726;
    vec3 _727;
    float _728;
    float _729;
    vec2 _730;
    do
    {
        _295 = normalize(pass_TEXCOORD3);
        float _296 = length(pass_TEXCOORD6);
        _298 = sunDirection;
        _299 = normalize(_298);
        _300 = dot(_299, _295);
        float _306 = 1.0 - smoothstep(0.300000011920928955078125 * surfaceDetail.x, surfaceDetail.x, _296);
        vec3 _308 = pass_TEXCOORD6 / vec3(_296);
        float _309 = dot(_308, _295);
        float _310 = max(_309, 0.119999997317790985107421875);
        float _315 = _306 * mix(1.0, 0.4000000059604644775390625, smoothstep(3.0, 12.0, _296 / sqrt(_310)));
        float _386;
        SPIRV_CROSS_BRANCH
        if (_315 < 1.0)
        {
            vec2 _375;
            do
            {
                if (surfaceDetail.y <= 1.0)
                {
                    _375 = pass_TEXCOORD1;
                    break;
                }
                vec2 _328 = floor(pass_TEXCOORD1);
                vec4 _334 = vec4(_328, _328 + vec2(1.0));
                uvec4 _340 = uvec4(_334 - (floor(_334 / vec4(surfaceDetail.y)) * surfaceDetail.y));
                uvec4 _345 = (_340.xzxz * uvec4(2654435761u)) + (_340.yyww * uvec4(2246822519u));
                uvec4 _348 = (_345 ^ (_345 >> uvec4(15u))) * uvec4(739982445u);
                uint _364 = (2u * ((((_348.x >> 31u) + ((_348.y >> 31u) << 1u)) + ((_348.z >> 31u) << 2u)) + ((_348.w >> 31u) << 3u))) & 31u;
                _375 = ((vec2(float((825968358u >> _364) & 3u), float((259139418u >> _364) & 3u)) + pass_TEXCOORD1) - _328) * 0.25;
                break;
            } while(false);
            _386 = textureLod(texture2, _375, _292).w / max(textureLod(texture2, pass_TEXCOORD1, 20.0).w, 0.0500000007450580596923828125);
        }
        else
        {
            _386 = 1.0;
        }
        float _390 = clamp(1.0 + (1.5 * (_386 - 1.0)), 0.300000011920928955078125, 1.7000000476837158203125);
        float _391 = 1.39999997615814208984375 * _390;
        float _394 = (1.39999997615814208984375 * mix(0.75, 1.10000002384185791015625, clamp(_300, 0.0, 1.0))) * _390;
        if (_306 <= 0.0)
        {
            _726 = _394;
            _727 = vec3(0.0);
            _728 = _391;
            _729 = gl_FragCoord.z;
            _730 = pass_TEXCOORD1;
            break;
        }
        vec3 _398 = dFdx(pass_TEXCOORD0);
        vec3 _399 = dFdy(pass_TEXCOORD0);
        float _402 = surfaceRaise.x * _306;
        vec3 _406 = (_308 - (_295 * _309)) * (_402 / _310);
        float _407 = dot(_398, _398);
        float _408 = dot(_398, _399);
        float _409 = dot(_399, _399);
        float _413 = max((_407 * _409) - (_408 * _408), 1.0000000031710768509710513471353e-30);
        float _414 = dot(_406, _398);
        float _416 = dot(_406, _399);
        vec2 _426 = (_258 * (((_409 * _414) - (_408 * _416)) / _413)) + (_259 * (((_407 * _416) - (_408 * _414)) / _413));
        vec2 _433 = surfaceBend.xy / vec2(max(length(surfaceBend.xy), 9.9999999747524270787835121154785e-07));
        float _438 = dot(_433, pass_TEXCOORD0.xz) - surfaceRaise.z;
        float _443 = dot(vec2(-_433.y, _433.x), pass_TEXCOORD0.xz);
        vec3 _465 = vec3(surfaceBend.x, 0.0, surfaceBend.y) * (1.0 + (surfaceBend.z * ((0.60000002384185791015625 * sin((0.25 * _438) + (0.100000001490116119384765625 * _443))) + (0.4000000059604644775390625 * sin(((0.61000001430511474609375 * _438) - (0.23000000417232513427734375 * _443)) + 1.7000000476837158203125)))));
        vec3 _468 = _465 - (_295 * dot(_465, _295));
        float _469 = dot(_468, _398);
        float _471 = dot(_468, _399);
        vec2 _482 = ((_258 * (((_409 * _469) - (_408 * _471)) / _413)) + (_259 * (((_407 * _471) - (_408 * _469)) / _413))) * _306;
        float _499 = floor(max((0.5 * (max(log2(max(min(length(_258), length(_259)) * surfaceRaise.w, 9.9999999747524270787835121154785e-07)), 0.0) + _276)) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + _288);
        int _506 = int(max(surfaceBend.w * clamp(2.0 / _296, 0.0, 1.0), 3.0));
        float _511 = min((0.800000011920928955078125 * dot(pass_TEXCOORD6, _295)) / max(_402, 9.9999997473787516355514526367188e-06), 1.0);
        float _512 = length(_426);
        float _518 = 24.0 / max((_512 + (2.0 * length(_482))) * surfaceDetail.w, 0.001000000047497451305389404296875);
        float _522 = ((_512 * surfaceDetail.w) / exp2(_499)) * 1.39999997615814208984375;
        float _527 = 0.5 * float((_506 - 1) * (_506 + 2));
        float _532;
        _532 = _511;
        float _530;
        float _534;
        int _536;
        float _538;
        float _595;
        float _596;
        float _597;
        float _529 = _527;
        float _533 = _511;
        int _535 = 0;
        float _537 = 0.0;
        SPIRV_CROSS_LOOP
        for (;;)
        {
            if (_535 < _506)
            {
                vec4 _554 = textureLod(texture1, ((pass_TEXCOORD1 + (_426 * _533)) - ((_482 * _533) * _533)) / vec2(surfaceDetail.y), _499);
                _538 = clamp(sqrt((_532 - _533) * _522) - 1.0, 0.0, 1.0);
                if ((_554.w + ((_554.w * (1.0 - _554.w)) * _538)) >= _533)
                {
                    _595 = _538;
                    _596 = _554.w;
                    _597 = _533;
                    break;
                }
                vec3 _572 = min(max(vec3(_533) - vec3(0.89999997615814208984375, 0.75, 0.60000002384185791015625), vec3(0.0)), _554.xyz * _518);
                _536 = _535 + 1;
                float _591;
                if (_536 < _506)
                {
                    _591 = max(_533 - 0.300000011920928955078125, 0.0199999995529651641845703125) * min((float(_535 + 2) * (0.5 + _288)) / _529, 1.0);
                }
                else
                {
                    _591 = _533;
                }
                _534 = _533 - max(max(_572.x, max(_572.y, _572.z)), _591);
                _530 = _529 - float(_535 + 2);
                _529 = _530;
                _532 = _533;
                _533 = _534;
                _535 = _536;
                _537 = _538;
                continue;
            }
            else
            {
                _595 = _537;
                _596 = 0.0;
                _597 = 0.0;
                break;
            }
        }
        float _602;
        float _604;
        _602 = _596;
        _604 = _597;
        float _599 = _532;
        int _606 = 0;
        SPIRV_CROSS_LOOP
        for (; _606 < 2; )
        {
            float _610 = _599 + _604;
            float _611 = 0.5 * _610;
            vec4 _624 = textureLod(texture1, ((pass_TEXCOORD1 + (_426 * _611)) - ((_482 * _611) * _611)) / vec2(surfaceDetail.y), _499);
            float _625 = _624.w;
            bool _630 = (_625 + ((_625 * (1.0 - _625)) * _595)) >= _611;
            _599 = _630 ? _599 : _611;
            _602 = _630 ? _625 : _602;
            _604 = _630 ? _611 : _604;
            _606++;
            continue;
        }
        vec2 _632 = pass_TEXCOORD1 + (_426 * _604);
        float _633 = min(_602, _604);
        int _635 = max((_506 / 5), 1);
        float _699;
        do
        {
            bool _642;
            if (_300 > 0.0199999995529651641845703125)
            {
                _642 = _633 > 0.980000019073486328125;
            }
            else
            {
                _642 = true;
            }
            if (_642)
            {
                _699 = 1.0;
                break;
            }
            vec3 _646 = _299 - (_295 * _300);
            vec3 _648 = _646 * (surfaceRaise.x / _300);
            float _649 = dot(_648, _398);
            float _651 = dot(_648, _399);
            vec2 _661 = (_258 * (((_409 * _649) - (_408 * _651)) / _413)) + (_259 * (((_407 * _651) - (_408 * _649)) / _413));
            float _667 = min(1.0 - _633, (0.5 * _300) / max(length(_646), 0.00999999977648258209228515625));
            float _669;
            _669 = 0.0;
            SPIRV_CROSS_LOOP
            for (int _672 = 1; _672 <= _635; )
            {
                float _679 = (_667 * float(_672)) / float(_635);
                float _680 = _633 + _679;
                _669 = max(_669, clamp((textureLod(texture1, ((_632 + (_661 * _679)) - ((_482 * _680) * _680)) / vec2(surfaceDetail.y), _499).w - _680) * 3.0, 0.0, 1.0));
                _672++;
                continue;
            }
            _699 = 1.0 - _669;
            break;
        } while(false);
        float _711 = min(((0.5 * (_633 + _604)) * _402) / (_310 * _296), 0.89999997615814208984375);
        float _712 = 0.5 * _711;
        _726 = mix(_394, _699 * mix(surfaceRaise.y, 1.10000002384185791015625, _633), _315);
        _727 = pass_TEXCOORD7 * _712;
        _728 = mix(_391, _633, _315);
        _729 = gl_FragCoord.z + (((_712 / (1.0 - _711)) * pass_TEXCOORD8.y) / pass_TEXCOORD8.x);
        _730 = _632 - ((_482 * _604) * _604);
        break;
    } while(false);
    vec2 _785;
    do
    {
        if (surfaceDetail.y <= 1.0)
        {
            _785 = _730;
            break;
        }
        vec2 _738 = floor(_730);
        vec4 _744 = vec4(_738, _738 + vec2(1.0));
        uvec4 _750 = uvec4(_744 - (floor(_744 / vec4(surfaceDetail.y)) * surfaceDetail.y));
        uvec4 _755 = (_750.xzxz * uvec4(2654435761u)) + (_750.yyww * uvec4(2246822519u));
        uvec4 _758 = (_755 ^ (_755 >> uvec4(15u))) * uvec4(739982445u);
        uint _774 = (2u * ((((_758.x >> 31u) + ((_758.y >> 31u) << 1u)) + ((_758.z >> 31u) << 2u)) + ((_758.w >> 31u) << 3u))) & 31u;
        _785 = ((vec2(float((825968358u >> _774) & 3u), float((259139418u >> _774) & 3u)) + _730) - _738) * 0.25;
        break;
    } while(false);
    vec4 _789 = textureLod(texture0, _785, _292);
    vec3 _794 = textureLod(texture0, _785, 20.0).xyz;
    vec4 _814 = (vec4(max(_794 + ((_789.xyz - _794) * (1.0 + clamp((_276 - 1.5) * 0.25, 0.0, 1.0))), _794 * 0.300000011920928955078125), _789.w) * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _815 = _814.xyz;
    vec3 _820 = _815 * ((_815 * ((_815 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _825 = normalize(pass_TEXCOORD6);
    float _827 = clamp(5.0 - _276, 0.0, 1.0);
    float _840;
    if ((surfaceMaps & 1) != 0)
    {
        _840 = surfaceNumbers.x * textureLod(texture1, _785, _292).x;
    }
    else
    {
        _840 = surfaceNumbers.x;
    }
    bool _846;
    if ((surfaceMaps & 4) != 0)
    {
        _846 = _827 > 0.0;
    }
    else
    {
        _846 = false;
    }
    float _856;
    if (_846)
    {
        _856 = surfaceNumbers.y * mix(1.0, textureLod(texture3, _785, _292).x, _827);
    }
    else
    {
        _856 = surfaceNumbers.y;
    }
    float _866;
    if ((surfaceMaps & 8) != 0)
    {
        _866 = textureLod(texture4, _785, _292).x;
    }
    else
    {
        _866 = 1.0;
    }
    float _870 = _866 * mix(surfaceRaise.y, 1.0, _728);
    bool _876;
    if ((surfaceMaps & 2) != 0)
    {
        _876 = _827 > 0.0;
    }
    else
    {
        _876 = false;
    }
    vec3 _921;
    if (_876)
    {
        float _881 = surfaceNumbers.z * _827;
        vec3 _890 = ((textureLod(texture2, _785, _292).xyz * 2.0) - vec3(1.0)) * vec3(_881, _881, 1.0);
        vec3 _891 = dFdx(pass_TEXCOORD0);
        vec3 _893 = cross(dFdy(pass_TEXCOORD0), _295);
        vec3 _894 = cross(_295, _891);
        vec3 _897 = (_893 * _262) + (_894 * _266);
        vec3 _900 = (_893 * _265) + (_894 * _263);
        float _909 = inversesqrt(max(max(dot(_897, _897), dot(_900, _900)), 9.9999996826552253889678874634872e-21)) * ((dot(_891, _893) < 0.0) ? (-1.0) : 1.0);
        _921 = normalize((((_897 * _909) * _890.x) - ((_900 * _909) * _890.y)) + (_295 * _890.z));
    }
    else
    {
        _921 = _295;
    }
    float _922 = clamp(_856, 0.07999999821186065673828125, 1.0);
    vec3 _923 = dFdx(_921);
    vec3 _924 = dFdy(_921);
    float _929 = _922 * _922;
    float _935 = sqrt(sqrt(clamp((_929 * _929) + min(0.25 * (dot(_923, _923) + dot(_924, _924)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _937 = _820 * (1.0 - _840);
    vec3 _944 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _820, vec3(_840));
    float _947 = _935 * _935;
    float _948 = max(_947, 0.02999999932944774627685546875);
    vec3 _949 = _921 * _921;
    float _955 = _949.x;
    float _962 = _949.y;
    float _970 = _949.z;
    vec3 _973 = (((ambientCube[int(_921.x < 0.0)] * _955) + (ambientCube[(_921.y < 0.0) ? 3 : 2] * _962)) + (ambientCube[(_921.z < 0.0) ? 5 : 4] * _970)).xyz;
    float _1021;
    vec3 _1022;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _982 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _987 = _295 * _295;
        vec3 _1015 = ((_982 * _982) * bakedRange) * clamp(_973 / max((((ambientCube[int(_295.x < 0.0)] * _987.x) + (ambientCube[(_295.y < 0.0) ? 3 : 2] * _987.y)) + (ambientCube[(_295.z < 0.0) ? 5 : 4] * _987.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _1021 = clamp(dot(_1015, vec3(0.333000004291534423828125)) / max(dot(_973, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _1022 = _1015;
    }
    else
    {
        _1021 = 1.0;
        _1022 = _973;
    }
    vec3 _1028 = reflect(-_825, _921);
    vec4 _1030 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _935) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1031 = _1030.x;
    vec2 _1041 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1031 * _1031, exp2((-9.27999973297119140625) * max(dot(_921, _825), 0.001000000047497451305389404296875))) * _1031) + _1030.y)) + _1030.zw;
    vec3 _1100;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _1059 = _1028 * _1028;
            _1100 = (((ambientCube[int(_1028.x < 0.0)] * _1059.x) + (ambientCube[(_1028.y < 0.0) ? 3 : 2] * _1059.y)) + (ambientCube[(_1028.z < 0.0) ? 5 : 4] * _1059.z)).xyz;
            break;
        }
        float _1088 = _1028.y;
        _1100 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1088, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _947, 0.0199999995529651641845703125 + _947, _1088)));
        break;
    } while(false);
    vec3 _1104 = (((_1022 * (1.0 + surfaceMoreSky)) * _937) + ((_1100 * _1021) * ((_944 * _1041.x) + vec3(_1041.y * clamp(50.0 * _944.y, 0.0, 1.0))))) * _870;
    vec3 _1136;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1110 = -_921;
        _1136 = _1104 + ((((((ambientCube[int(_1110.x < 0.0)] * _955) + (ambientCube[(_1110.y < 0.0) ? 3 : 2] * _962)) + (ambientCube[(_1110.z < 0.0) ? 5 : 4] * _970)).xyz * surfaceGlow.w) * _937) * _870);
    }
    else
    {
        _1136 = _1104;
    }
    vec3 _1466;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1382;
        do
        {
            vec3 _1151 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1152 = dFdx(_1151);
            vec3 _1153 = dFdy(_1151);
            vec3 _1154 = _1151 + _727;
            if (shadowsEnabled == 0)
            {
                _1382 = 0.0;
                break;
            }
            if (_300 <= 0.0)
            {
                _1382 = 1.0;
                break;
            }
            float _1163 = _1154.z;
            if (_1163 > 1.0)
            {
                _1382 = 0.0;
                break;
            }
            float _1170 = 1.0 - (32.0 * shadowTexel);
            vec2 _1174 = _1154.xy - vec2(0.5);
            vec2 _1179 = abs((_1174 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1183 = max(_1179.x, _1179.y) * 2.0;
            bool _1190;
            if (_1183 >= _1170)
            {
                _1190 = shadowCount > 1;
            }
            else
            {
                _1190 = false;
            }
            int _1191 = int(_1190);
            bool _1192 = false;
            bool _1193 = true;
            float _1209;
            if (!_1190)
            {
                _1209 = _1183;
            }
            else
            {
                vec2 _1204 = abs((_1174 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1209 = max(_1204.x, _1204.y) * 2.0;
            }
            if (_1209 >= _1170)
            {
                _1382 = 0.0;
                break;
            }
            float _1218 = _1152.x;
            float _1219 = _1153.y;
            float _1221 = _1152.y;
            float _1222 = _1153.x;
            float _1225 = _1152.z;
            float _1227 = _1153.z;
            vec3 _1257 = vec3(_1152.xy * shadowAreas[_1191].x, _1225);
            vec3 _1262 = vec3(_1153.xy * shadowAreas[_1191].x, _1227);
            int _1265 = 0;
            int _1266 = 0;
            float _1272 = shadowTexel * 0.75;
            float _1273 = _1163 - ((shadowTexelDepth / shadowAreas[_1191].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_300 * _300, 1.0)) / _300, ((length(vec2((_1225 * _1219) - (_1221 * _1227), (_1218 * _1227) - (_1225 * _1222))) / max(abs((_1218 * _1219) - (_1221 * _1222)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1279 = abs(_1257.xy) + abs(_1262.xy);
            float _1283 = max(max(_1279.x, _1279.y), 1.0000000116860974230803549289703e-07);
            float _1286 = min(1.0, (10.0 * shadowTexel) / _1283);
            float _1287 = 0.560000002384185791015625 * _1286;
            vec3 _1288 = _1257 * _1287;
            float _1289 = 0.189999997615814208984375 * _1286;
            vec3 _1290 = _1257 * _1289;
            vec3 _1291 = _1262 * _1287;
            vec3 _1292 = _1262 * _1289;
            float _1294 = shadowTexel * (-0.75);
            vec3 _1296 = (_1290 + _1291) + vec3(_1294, _1294, 0.0);
            vec2 _1300 = vec2(float(_1191 - 2 * (_1191 / 2)), 0.0) + vec3(((_1174 * shadowAreas[_1191].x) + vec2(0.5)) + shadowAreas[_1191].yz, _1273).xy;
            vec3 _1313 = (_1288 - _1292) + vec3(_1272, _1294, 0.0);
            vec3 _1327 = (_1292 - _1288) + vec3(_1294, _1272, 0.0);
            vec3 _1341 = (vec3(_1272, _1272, 0.0) - _1290) - _1291;
            float _1354 = 2.5 * shadowTexel;
            float _1365 = clamp(((((((textureLod(shadowMap, vec3((_1300 + _1296.xy) * shadowSpace, _1273 + min(_1296.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1300 + _1313.xy) * shadowSpace, _1273 + min(_1313.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1300 + _1327.xy) * shadowSpace, _1273 + min(_1327.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1300 + _1341.xy) * shadowSpace, _1273 + min(_1341.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1354 / clamp(1.5 * _1283, shadowTexel * 0.3125, _1354), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1366 = 2;
            int _1367 = 1;
            float _1381;
            if ((_1190 ? 2 : 1) < shadowCount)
            {
                _1381 = 1.0 - _1365;
            }
            else
            {
                _1381 = (1.0 - _1365) * clamp((_1170 - _1209) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1382 = _1381;
            break;
        } while(false);
        float _1385 = dot(_921, _299);
        vec3 _1388 = normalize(_299 + _825);
        vec3 _1389 = cross(_921, _1388);
        float _1391 = clamp(dot(_299, _1388), 0.0, 1.0);
        float _1394 = clamp(dot(_921, _1388), 0.0, 1.0) * _948;
        float _1398 = _948 / (dot(_1389, _1389) + (_1394 * _1394));
        float _1462;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1462 = 1.0;
                break;
            }
            vec2 _1439 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1441 = abs(_1439 - vec2(0.5));
            _1462 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1439, 0.0).x, clamp((0.5 - max(_1441.x, _1441.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1466 = _1136 + ((((sunColor * clamp(_1385, 0.0, 1.0)) * (_937 + (_944 * min((_1398 * _1398) / (max(_1391 * _1391, 0.100000001490116119384765625) * ((_948 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _937) * (surfaceGlow.w * clamp(-_1385, 0.0, 1.0)))) * (((1.0 - _1382) * _726) * _1462));
    }
    else
    {
        _1466 = _1136;
    }
    vec3 _1468;
    _1468 = _1466;
    vec3 _1469;
    int _1471 = 0;
    for (;;)
    {
        bool _1481;
        if (_1471 < 32)
        {
            _1481 = _1471 < lightCount;
        }
        else
        {
            _1481 = false;
        }
        if (_1481)
        {
            vec3 _1486 = lightPlace[_1471].xyz - pass_TEXCOORD0;
            float _1487 = dot(_1486, _1486);
            float _1490 = lightPlace[_1471].w * lightPlace[_1471].w;
            if (_1487 < _1490)
            {
                int _1502 = int(lightColor[_1471].w) & 3;
                vec3 _1515;
                if (_1502 >= 2)
                {
                    _1515 = _1486 + (lightSide[_1471].xyz * clamp((-dot(_1486, lightSide[_1471].xyz)) / max(dot(lightSide[_1471].xyz, lightSide[_1471].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1515 = _1486;
                }
                float _1516 = dot(_1515, _1515);
                vec3 _1519 = _1515 * inversesqrt(max(_1516, 9.9999999747524270787835121154785e-07));
                float _1520 = _1487 / _1490;
                float _1523 = clamp(1.0 - (_1520 * _1520), 0.0, 1.0);
                float _1529 = (_1523 * _1523) / max(_1516, max(lightAim[_1471].w * lightAim[_1471].w, 0.00999999977648258209228515625));
                float _1553;
                if (_1502 == 1)
                {
                    float _1541 = clamp((dot(-_1519, lightAim[_1471].xyz) - lightSide[_1471].x) * lightSide[_1471].y, 0.0, 1.0);
                    _1553 = _1529 * (_1541 * _1541);
                }
                else
                {
                    float _1552;
                    if (_1502 == 2)
                    {
                        _1552 = _1529 * clamp(-dot(_1519, lightAim[_1471].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1552 = _1529;
                    }
                    _1553 = _1552;
                }
                bvec3 _1562 = bvec3((int(lightColor[_1471].w) & 64) != 0);
                vec3 _1567 = normalize(_1519 + _825);
                vec3 _1568 = cross(_921, _1567);
                float _1570 = clamp(dot(_1519, _1567), 0.0, 1.0);
                float _1573 = clamp(dot(_921, _1567), 0.0, 1.0) * _948;
                float _1577 = _948 / (dot(_1568, _1568) + (_1573 * _1573));
                _1469 = _1468 + ((min(lightColor[_1471].xyz * _1553, vec3(1000.0)) * clamp(dot(_921, _1519), 0.0, 1.0)) * (vec3(_1562.x ? vec3(0.0).x : _937.x, _1562.y ? vec3(0.0).y : _937.y, _1562.z ? vec3(0.0).z : _937.z) + (_944 * min((_1577 * _1577) / (max(_1570 * _1570, 0.100000001490116119384765625) * ((_948 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1469 = _1468;
            }
            _1468 = _1469;
            _1471++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1609;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1602 = textureLod(texture5, _785, _292).xyz;
        _1609 = surfaceGlow.xyz * (_1602 * ((_1602 * ((_1602 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1609 = surfaceGlow.xyz;
    }
    vec3 _1613 = (_1468 + _1609) * exposure;
    vec3 _1688;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1688 = _1613;
            break;
        }
        vec3 _1623 = pass_TEXCOORD0 - viewPos;
        float _1625 = max(length(_1623), 0.001000000047497451305389404296875);
        float _1627 = dot(_1623, _298) / _1625;
        float _1630 = airAhead * airAhead;
        float _1636 = inversesqrt(max((1.0 + _1630) - ((2.0 * airAhead) * _1627), 9.9999997473787516355514526367188e-05));
        float _1665 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1668 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1669 = _1668 - _1665;
        float _1683;
        if (abs(_1669) > 0.001000000047497451305389404296875)
        {
            _1683 = (exp(-_1665) - exp(-_1668)) / _1669;
        }
        else
        {
            _1683 = exp(-_1665);
        }
        _1688 = mix(((airEven * (1.0 + (_1627 * _1627))) + (airForward * ((((1.0 - _1630) * _1636) * _1636) * _1636))) + airAround, _1613, exp((-airHides) * (_1625 * _1683)));
        break;
    } while(false);
    vec3 _1726;
    if (isUnbounded != 0)
    {
        _1726 = _1688;
    }
    else
    {
        vec3 _1725;
        do
        {
            float _1701 = max(_1688.x, max(_1688.y, _1688.z));
            if (_1701 < 0.7599999904632568359375)
            {
                _1725 = _1688;
                break;
            }
            float _1707 = 1.0 - (0.0576000027358531951904296875 / (_1701 + (-0.519999980926513671875)));
            _1725 = mix(mix(vec3(_1707), (_1688 * _1707) / vec3(_1701), vec3(1.0 / ((0.1500000059604644775390625 * (_1701 - _1707)) + 1.0))), mix(_1688, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1688, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1688)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1726 = _1725;
    }
    vec3 _1798;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1798 = _1726;
            break;
        }
        vec3 _1734 = pass_TEXCOORD0 - viewPos;
        float _1739 = sqrt(dot(_1734, _1734) * dot(_298.xz, _298.xz));
        float _1748;
        if (_1739 > 9.9999997473787516355514526367188e-05)
        {
            _1748 = clamp(dot(_1734.xz, _298.xz) / _1739, 0.0, 1.0);
        }
        else
        {
            _1748 = 0.0;
        }
        float _1775 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1778 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1779 = _1778 - _1775;
        float _1793;
        if (abs(_1779) > 0.001000000047497451305389404296875)
        {
            _1793 = (exp(-_1775) - exp(-_1778)) / _1779;
        }
        else
        {
            _1793 = exp(-_1775);
        }
        _1798 = mix(mix(fogColor, fogSunColor, vec3(_1748)) + (fogGlow * pow(clamp(dot(normalize(_1734), _298), 0.0, 1.0), 12.0)), _1726, vec3(exp(((-fogThickness) * length(_1734)) * _1793)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1798, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _814.w);
    gl_FragDepth = _729;
}
