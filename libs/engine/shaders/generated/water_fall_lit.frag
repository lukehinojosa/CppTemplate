// Made from water_fall_lit.frag.hlsl by tools/build_shaders.py; edit that file instead. f3ef2d34e5db2e41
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

uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2D reflectionMap;
uniform sampler2D mistMap;

in vec4 pass_TEXCOORD0;
in vec4 pass_TEXCOORD1;
in vec4 pass_TEXCOORD2;
in vec2 pass_TEXCOORD3;
layout(location = 0) out vec4 finalColor;

void main()
{
    float _1088;
    float _1089;
    float _1090;
    do
    {
        if (pass_TEXCOORD1.z < 0.0)
        {
            float _254 = clamp(1.0 - dot(pass_TEXCOORD3, pass_TEXCOORD3), 0.0, 1.0);
            vec2 _263 = (pass_TEXCOORD3 * 1.7000000476837158203125) + vec2(pass_TEXCOORD1.w * 91.0, (pass_TEXCOORD1.w * 37.0) - (pass_TEXCOORD1.z * 0.5));
            vec2 _264 = floor(_263);
            vec2 _265 = _263 - _264;
            vec2 _269 = (_265 * _265) * (vec2(3.0) - (_265 * 2.0));
            uvec2 _271 = uvec2(ivec2(_264));
            uint _272 = _271.y;
            uint _274 = (_272 * 747796405u) + 2891336453u;
            uint _280 = ((_274 >> (((_274 >> 28u) + 4u) & 31u)) ^ _274) * 277803737u;
            uint _282 = (_280 >> 22u) ^ _280;
            uint _285 = ((_272 + 1u) * 747796405u) + 2891336453u;
            uint _291 = ((_285 >> (((_285 >> 28u) + 4u) & 31u)) ^ _285) * 277803737u;
            uint _293 = (_291 >> 22u) ^ _291;
            uint _294 = _271.x;
            uint _297 = ((_294 + _282) * 747796405u) + 2891336453u;
            uint _303 = ((_297 >> (((_297 >> 28u) + 4u) & 31u)) ^ _297) * 277803737u;
            uint _306 = _294 + 1u;
            uint _309 = ((_306 + _282) * 747796405u) + 2891336453u;
            uint _315 = ((_309 >> (((_309 >> 28u) + 4u) & 31u)) ^ _309) * 277803737u;
            uint _320 = ((_294 + _293) * 747796405u) + 2891336453u;
            uint _326 = ((_320 >> (((_320 >> 28u) + 4u) & 31u)) ^ _320) * 277803737u;
            uint _331 = ((_306 + _293) * 747796405u) + 2891336453u;
            uint _337 = ((_331 >> (((_331 >> 28u) + 4u) & 31u)) ^ _331) * 277803737u;
            vec4 _343 = vec4(uvec4((_303 >> 22u) ^ _303, (_315 >> 22u) ^ _315, (_326 >> 22u) ^ _326, (_337 >> 22u) ^ _337) >> uvec4(8u)) * vec4(5.9604644775390625e-08);
            vec2 _348 = mix(_343.xz, _343.yw, vec2(_269.x));
            vec2 _355 = (_263 * 2.900000095367431640625) + vec2(3.0);
            vec2 _356 = floor(_355);
            vec2 _357 = _355 - _356;
            vec2 _361 = (_357 * _357) * (vec2(3.0) - (_357 * 2.0));
            uvec2 _363 = uvec2(ivec2(_356));
            uint _364 = _363.y;
            uint _366 = (_364 * 747796405u) + 2891336453u;
            uint _372 = ((_366 >> (((_366 >> 28u) + 4u) & 31u)) ^ _366) * 277803737u;
            uint _374 = (_372 >> 22u) ^ _372;
            uint _377 = ((_364 + 1u) * 747796405u) + 2891336453u;
            uint _383 = ((_377 >> (((_377 >> 28u) + 4u) & 31u)) ^ _377) * 277803737u;
            uint _385 = (_383 >> 22u) ^ _383;
            uint _386 = _363.x;
            uint _389 = ((_386 + _374) * 747796405u) + 2891336453u;
            uint _395 = ((_389 >> (((_389 >> 28u) + 4u) & 31u)) ^ _389) * 277803737u;
            uint _398 = _386 + 1u;
            uint _401 = ((_398 + _374) * 747796405u) + 2891336453u;
            uint _407 = ((_401 >> (((_401 >> 28u) + 4u) & 31u)) ^ _401) * 277803737u;
            uint _412 = ((_386 + _385) * 747796405u) + 2891336453u;
            uint _418 = ((_412 >> (((_412 >> 28u) + 4u) & 31u)) ^ _412) * 277803737u;
            uint _423 = ((_398 + _385) * 747796405u) + 2891336453u;
            uint _429 = ((_423 >> (((_423 >> 28u) + 4u) & 31u)) ^ _423) * 277803737u;
            vec4 _435 = vec4(uvec4((_395 >> 22u) ^ _395, (_407 >> 22u) ^ _407, (_418 >> 22u) ^ _418, (_429 >> 22u) ^ _429) >> uvec4(8u)) * vec4(5.9604644775390625e-08);
            vec2 _440 = mix(_435.xz, _435.yw, vec2(_361.x));
            _1088 = ((pass_TEXCOORD0.w * _254) * _254) * smoothstep(0.1500000059604644775390625, 0.800000011920928955078125, (mix(_348.x, _348.y, _269.y) * 0.60000002384185791015625) + (mix(_440.x, _440.y, _361.y) * 0.4000000059604644775390625));
            _1089 = 1.0;
            _1090 = 1.0;
            break;
        }
        float _458 = pass_TEXCOORD1.x + (pass_TEXCOORD1.w * 7.30000019073486328125);
        float _461 = smoothstep(0.07999999821186065673828125, 0.75, pass_TEXCOORD1.z);
        vec2 _464 = vec2(_458 * 1.2999999523162841796875, pass_TEXCOORD1.y * 1.89999997615814208984375);
        vec2 _465 = fwidth(_464);
        vec2 _466 = floor(_464);
        vec2 _467 = _464 - _466;
        vec2 _471 = (_467 * _467) * (vec2(3.0) - (_467 * 2.0));
        uvec2 _473 = uvec2(ivec2(_466));
        uint _474 = _473.y;
        uint _476 = (_474 * 747796405u) + 2891336453u;
        uint _482 = ((_476 >> (((_476 >> 28u) + 4u) & 31u)) ^ _476) * 277803737u;
        uint _484 = (_482 >> 22u) ^ _482;
        uint _487 = ((_474 + 1u) * 747796405u) + 2891336453u;
        uint _493 = ((_487 >> (((_487 >> 28u) + 4u) & 31u)) ^ _487) * 277803737u;
        uint _495 = (_493 >> 22u) ^ _493;
        uint _496 = _473.x;
        uint _499 = ((_496 + _484) * 747796405u) + 2891336453u;
        uint _505 = ((_499 >> (((_499 >> 28u) + 4u) & 31u)) ^ _499) * 277803737u;
        uint _508 = _496 + 1u;
        uint _511 = ((_508 + _484) * 747796405u) + 2891336453u;
        uint _517 = ((_511 >> (((_511 >> 28u) + 4u) & 31u)) ^ _511) * 277803737u;
        uint _522 = ((_496 + _495) * 747796405u) + 2891336453u;
        uint _528 = ((_522 >> (((_522 >> 28u) + 4u) & 31u)) ^ _522) * 277803737u;
        uint _533 = ((_508 + _495) * 747796405u) + 2891336453u;
        uint _539 = ((_533 >> (((_533 >> 28u) + 4u) & 31u)) ^ _533) * 277803737u;
        vec4 _545 = vec4(uvec4((_505 >> 22u) ^ _505, (_517 >> 22u) ^ _517, (_528 >> 22u) ^ _528, (_539 >> 22u) ^ _539) >> uvec4(8u)) * vec4(5.9604644775390625e-08);
        vec2 _550 = mix(_545.xz, _545.yw, vec2(_471.x));
        vec2 _564 = vec2((_458 * 3.099999904632568359375) + 17.0, pass_TEXCOORD1.y * 4.599999904632568359375);
        vec2 _565 = fwidth(_564);
        vec2 _566 = floor(_564);
        vec2 _567 = _564 - _566;
        vec2 _571 = (_567 * _567) * (vec2(3.0) - (_567 * 2.0));
        uvec2 _573 = uvec2(ivec2(_566));
        uint _574 = _573.y;
        uint _576 = (_574 * 747796405u) + 2891336453u;
        uint _582 = ((_576 >> (((_576 >> 28u) + 4u) & 31u)) ^ _576) * 277803737u;
        uint _584 = (_582 >> 22u) ^ _582;
        uint _587 = ((_574 + 1u) * 747796405u) + 2891336453u;
        uint _593 = ((_587 >> (((_587 >> 28u) + 4u) & 31u)) ^ _587) * 277803737u;
        uint _595 = (_593 >> 22u) ^ _593;
        uint _596 = _573.x;
        uint _599 = ((_596 + _584) * 747796405u) + 2891336453u;
        uint _605 = ((_599 >> (((_599 >> 28u) + 4u) & 31u)) ^ _599) * 277803737u;
        uint _608 = _596 + 1u;
        uint _611 = ((_608 + _584) * 747796405u) + 2891336453u;
        uint _617 = ((_611 >> (((_611 >> 28u) + 4u) & 31u)) ^ _611) * 277803737u;
        uint _622 = ((_596 + _595) * 747796405u) + 2891336453u;
        uint _628 = ((_622 >> (((_622 >> 28u) + 4u) & 31u)) ^ _622) * 277803737u;
        uint _633 = ((_608 + _595) * 747796405u) + 2891336453u;
        uint _639 = ((_633 >> (((_633 >> 28u) + 4u) & 31u)) ^ _633) * 277803737u;
        vec4 _645 = vec4(uvec4((_605 >> 22u) ^ _605, (_617 >> 22u) ^ _617, (_628 >> 22u) ^ _628, (_639 >> 22u) ^ _639) >> uvec4(8u)) * vec4(5.9604644775390625e-08);
        vec2 _650 = mix(_645.xz, _645.yw, vec2(_571.x));
        vec2 _665 = vec2(_458 * 8.0, (pass_TEXCOORD1.y * 7.5) + 5.0);
        vec2 _666 = fwidth(_665);
        vec2 _667 = floor(_665);
        vec2 _668 = _665 - _667;
        vec2 _672 = (_668 * _668) * (vec2(3.0) - (_668 * 2.0));
        uvec2 _674 = uvec2(ivec2(_667));
        uint _675 = _674.y;
        uint _677 = (_675 * 747796405u) + 2891336453u;
        uint _683 = ((_677 >> (((_677 >> 28u) + 4u) & 31u)) ^ _677) * 277803737u;
        uint _685 = (_683 >> 22u) ^ _683;
        uint _688 = ((_675 + 1u) * 747796405u) + 2891336453u;
        uint _694 = ((_688 >> (((_688 >> 28u) + 4u) & 31u)) ^ _688) * 277803737u;
        uint _696 = (_694 >> 22u) ^ _694;
        uint _697 = _674.x;
        uint _700 = ((_697 + _685) * 747796405u) + 2891336453u;
        uint _706 = ((_700 >> (((_700 >> 28u) + 4u) & 31u)) ^ _700) * 277803737u;
        uint _709 = _697 + 1u;
        uint _712 = ((_709 + _685) * 747796405u) + 2891336453u;
        uint _718 = ((_712 >> (((_712 >> 28u) + 4u) & 31u)) ^ _712) * 277803737u;
        uint _723 = ((_697 + _696) * 747796405u) + 2891336453u;
        uint _729 = ((_723 >> (((_723 >> 28u) + 4u) & 31u)) ^ _723) * 277803737u;
        uint _734 = ((_709 + _696) * 747796405u) + 2891336453u;
        uint _740 = ((_734 >> (((_734 >> 28u) + 4u) & 31u)) ^ _734) * 277803737u;
        vec4 _746 = vec4(uvec4((_706 >> 22u) ^ _706, (_718 >> 22u) ^ _718, (_729 >> 22u) ^ _729, (_740 >> 22u) ^ _740) >> uvec4(8u)) * vec4(5.9604644775390625e-08);
        vec2 _751 = mix(_746.xz, _746.yw, vec2(_672.x));
        vec2 _764 = vec2(_458 * 21.0, pass_TEXCOORD1.y * 19.0);
        vec2 _765 = fwidth(_764);
        vec2 _766 = floor(_764);
        vec2 _767 = _764 - _766;
        vec2 _771 = (_767 * _767) * (vec2(3.0) - (_767 * 2.0));
        uvec2 _773 = uvec2(ivec2(_766));
        uint _774 = _773.y;
        uint _776 = (_774 * 747796405u) + 2891336453u;
        uint _782 = ((_776 >> (((_776 >> 28u) + 4u) & 31u)) ^ _776) * 277803737u;
        uint _784 = (_782 >> 22u) ^ _782;
        uint _787 = ((_774 + 1u) * 747796405u) + 2891336453u;
        uint _793 = ((_787 >> (((_787 >> 28u) + 4u) & 31u)) ^ _787) * 277803737u;
        uint _795 = (_793 >> 22u) ^ _793;
        uint _796 = _773.x;
        uint _799 = ((_796 + _784) * 747796405u) + 2891336453u;
        uint _805 = ((_799 >> (((_799 >> 28u) + 4u) & 31u)) ^ _799) * 277803737u;
        uint _808 = _796 + 1u;
        uint _811 = ((_808 + _784) * 747796405u) + 2891336453u;
        uint _817 = ((_811 >> (((_811 >> 28u) + 4u) & 31u)) ^ _811) * 277803737u;
        uint _822 = ((_796 + _795) * 747796405u) + 2891336453u;
        uint _828 = ((_822 >> (((_822 >> 28u) + 4u) & 31u)) ^ _822) * 277803737u;
        uint _833 = ((_808 + _795) * 747796405u) + 2891336453u;
        uint _839 = ((_833 >> (((_833 >> 28u) + 4u) & 31u)) ^ _833) * 277803737u;
        vec4 _845 = vec4(uvec4((_805 >> 22u) ^ _805, (_817 >> 22u) ^ _817, (_828 >> 22u) ^ _828, (_839 >> 22u) ^ _839) >> uvec4(8u)) * vec4(5.9604644775390625e-08);
        vec2 _850 = mix(_845.xz, _845.yw, vec2(_771.x));
        float _861 = (mix(mix(_751.x, _751.y, _672.y), 0.5, smoothstep(0.3499999940395355224609375, 1.0, max(_666.x, _666.y))) * 0.550000011920928955078125) + (mix(mix(_850.x, _850.y, _771.y), 0.5, smoothstep(0.3499999940395355224609375, 1.0, max(_765.x, _765.y))) * 0.449999988079071044921875);
        vec2 _864 = vec2(_458 * 46.0, pass_TEXCOORD1.y * 47.0);
        vec2 _865 = fwidth(_864);
        vec2 _866 = floor(_864);
        vec2 _867 = _864 - _866;
        vec2 _871 = (_867 * _867) * (vec2(3.0) - (_867 * 2.0));
        uvec2 _873 = uvec2(ivec2(_866));
        uint _874 = _873.y;
        uint _876 = (_874 * 747796405u) + 2891336453u;
        uint _882 = ((_876 >> (((_876 >> 28u) + 4u) & 31u)) ^ _876) * 277803737u;
        uint _884 = (_882 >> 22u) ^ _882;
        uint _887 = ((_874 + 1u) * 747796405u) + 2891336453u;
        uint _893 = ((_887 >> (((_887 >> 28u) + 4u) & 31u)) ^ _887) * 277803737u;
        uint _895 = (_893 >> 22u) ^ _893;
        uint _896 = _873.x;
        uint _899 = ((_896 + _884) * 747796405u) + 2891336453u;
        uint _905 = ((_899 >> (((_899 >> 28u) + 4u) & 31u)) ^ _899) * 277803737u;
        uint _908 = _896 + 1u;
        uint _911 = ((_908 + _884) * 747796405u) + 2891336453u;
        uint _917 = ((_911 >> (((_911 >> 28u) + 4u) & 31u)) ^ _911) * 277803737u;
        uint _922 = ((_896 + _895) * 747796405u) + 2891336453u;
        uint _928 = ((_922 >> (((_922 >> 28u) + 4u) & 31u)) ^ _922) * 277803737u;
        uint _933 = ((_908 + _895) * 747796405u) + 2891336453u;
        uint _939 = ((_933 >> (((_933 >> 28u) + 4u) & 31u)) ^ _933) * 277803737u;
        vec4 _945 = vec4(uvec4((_905 >> 22u) ^ _905, (_917 >> 22u) ^ _917, (_928 >> 22u) ^ _928, (_939 >> 22u) ^ _939) >> uvec4(8u)) * vec4(5.9604644775390625e-08);
        vec2 _950 = mix(_945.xz, _945.yw, vec2(_871.x));
        float _959 = mix(mix(_950.x, _950.y, _871.y), 0.5, smoothstep(0.3499999940395355224609375, 1.0, max(_865.x, _865.y)));
        float _960 = mix(-0.25, 0.4699999988079071044921875, _461);
        vec2 _976 = vec2(pass_TEXCOORD1.y * 2.2000000476837158203125, (pass_TEXCOORD1.w * 5.0) + ((pass_TEXCOORD1.x > 0.0) ? 9.0 : 0.0));
        vec2 _977 = floor(_976);
        vec2 _978 = _976 - _977;
        vec2 _982 = (_978 * _978) * (vec2(3.0) - (_978 * 2.0));
        uvec2 _984 = uvec2(ivec2(_977));
        uint _985 = _984.y;
        uint _987 = (_985 * 747796405u) + 2891336453u;
        uint _993 = ((_987 >> (((_987 >> 28u) + 4u) & 31u)) ^ _987) * 277803737u;
        uint _995 = (_993 >> 22u) ^ _993;
        uint _998 = ((_985 + 1u) * 747796405u) + 2891336453u;
        uint _1004 = ((_998 >> (((_998 >> 28u) + 4u) & 31u)) ^ _998) * 277803737u;
        uint _1006 = (_1004 >> 22u) ^ _1004;
        uint _1007 = _984.x;
        uint _1010 = ((_1007 + _995) * 747796405u) + 2891336453u;
        uint _1016 = ((_1010 >> (((_1010 >> 28u) + 4u) & 31u)) ^ _1010) * 277803737u;
        uint _1019 = _1007 + 1u;
        uint _1022 = ((_1019 + _995) * 747796405u) + 2891336453u;
        uint _1028 = ((_1022 >> (((_1022 >> 28u) + 4u) & 31u)) ^ _1022) * 277803737u;
        uint _1033 = ((_1007 + _1006) * 747796405u) + 2891336453u;
        uint _1039 = ((_1033 >> (((_1033 >> 28u) + 4u) & 31u)) ^ _1033) * 277803737u;
        uint _1044 = ((_1019 + _1006) * 747796405u) + 2891336453u;
        uint _1050 = ((_1044 >> (((_1044 >> 28u) + 4u) & 31u)) ^ _1044) * 277803737u;
        vec4 _1056 = vec4(uvec4((_1016 >> 22u) ^ _1016, (_1028 >> 22u) ^ _1028, (_1039 >> 22u) ^ _1039, (_1050 >> 22u) ^ _1050) >> uvec4(8u)) * vec4(5.9604644775390625e-08);
        vec2 _1061 = mix(_1056.xz, _1056.yw, vec2(_982.x));
        float _1076 = smoothstep(0.02999999932944774627685546875, 0.5, pass_TEXCOORD1.z) * (0.4000000059604644775390625 + (0.60000002384185791015625 * smoothstep(0.20000000298023223876953125, 0.699999988079071044921875, _861)));
        _1088 = ((pass_TEXCOORD0.w * (smoothstep(_960 - 0.100000001490116119384765625, _960 + 0.20000000298023223876953125, (mix(mix(_550.x, _550.y, _471.y), 0.5, smoothstep(0.3499999940395355224609375, 1.0, max(_465.x, _465.y))) * 0.550000011920928955078125) + (mix(mix(_650.x, _650.y, _571.y), 0.5, smoothstep(0.3499999940395355224609375, 1.0, max(_565.x, _565.y))) * 0.449999988079071044921875)) * mix(1.0, smoothstep(0.1599999964237213134765625, 0.62000000476837158203125, _861 + ((_959 - 0.5) * 0.3499999940395355224609375)), _461 * 0.89999997615814208984375))) * (1.0 - smoothstep(0.7200000286102294921875 + (0.23999999463558197021484375 * mix(_1061.x, _1061.y, _982.y)), 1.0, pass_TEXCOORD2.w))) * mix(0.300000011920928955078125, 0.86000001430511474609375, _1076);
        _1089 = _1076;
        _1090 = mix(1.0, (0.4000000059604644775390625 + (0.62000000476837158203125 * _861)) + (0.20000000298023223876953125 * _959), _461);
        break;
    } while(false);
    if ((_1088 - 0.0040000001899898052215576171875) < 0.0)
    {
        discard;
    }
    vec3 _1099 = normalize(viewPos - pass_TEXCOORD0.xyz);
    vec3 _1102 = normalize(sunDirection);
    vec3 _1104 = normalize(pass_TEXCOORD2.xyz);
    vec3 _1111;
    if (dot(_1104, _1099) < 0.0)
    {
        _1111 = -_1104;
    }
    else
    {
        _1111 = _1104;
    }
    float _1832;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec4 _1126 = lightViewProj * vec4(pass_TEXCOORD0.xyz, 1.0);
        float _1785;
        do
        {
            vec3 _1134 = ((_1126.xyz / vec3(_1126.w)) * 0.5) + vec3(0.5);
            vec3 _1135 = dFdx(_1134);
            vec3 _1136 = dFdy(_1134);
            if (shadowsEnabled == 0)
            {
                _1785 = 0.0;
                break;
            }
            float _1142 = dot(_1102, _1102);
            if (_1142 <= 0.0)
            {
                _1785 = 1.0;
                break;
            }
            float _1146 = _1134.z;
            if (_1146 > 1.0)
            {
                _1785 = 0.0;
                break;
            }
            float _1153 = 1.0 - (32.0 * shadowTexel);
            vec2 _1157 = _1134.xy - vec2(0.5);
            vec2 _1162 = abs((_1157 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1166 = max(_1162.x, _1162.y) * 2.0;
            bool _1173;
            if (_1166 >= _1153)
            {
                _1173 = shadowCount > 1;
            }
            else
            {
                _1173 = false;
            }
            float _1187;
            if (_1173)
            {
                vec2 _1182 = abs((_1157 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1187 = max(_1182.x, _1182.y) * 2.0;
            }
            else
            {
                _1187 = _1166;
            }
            bool _1195;
            if (_1187 >= _1153)
            {
                _1195 = shadowCount > 2;
            }
            else
            {
                _1195 = false;
            }
            float _1209;
            if (_1195)
            {
                vec2 _1204 = abs((_1157 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1209 = max(_1204.x, _1204.y) * 2.0;
            }
            else
            {
                _1209 = _1187;
            }
            bool _1217;
            if (_1209 >= _1153)
            {
                _1217 = shadowCount > 3;
            }
            else
            {
                _1217 = false;
            }
            float _1231;
            if (_1217)
            {
                vec2 _1226 = abs((_1157 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1231 = max(_1226.x, _1226.y) * 2.0;
            }
            else
            {
                _1231 = _1209;
            }
            int _1232 = _1217 ? 3 : (_1195 ? 2 : int(_1173));
            if (_1231 >= _1153)
            {
                _1785 = 0.0;
                break;
            }
            float _1241 = _1135.x;
            float _1242 = _1136.y;
            float _1244 = _1135.y;
            float _1245 = _1136.x;
            float _1248 = _1135.z;
            float _1250 = _1136.z;
            float _1266 = min(max(sqrt(1.0 - min(_1142 * _1142, 1.0)) / _1142, ((length(vec2((_1248 * _1242) - (_1244 * _1250), (_1241 * _1250) - (_1248 * _1245))) / max(abs((_1241 * _1242) - (_1244 * _1245)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1270 = bvec3(abs(_1102.y) > 0.9900000095367431640625);
            vec3 _1273 = normalize(cross(vec3(_1270.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1270.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1270.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _1102));
            vec2 _1281 = (vec2(dot(_1102, _1273), dot(_1102, cross(_1102, _1273))) * 1.5) * clamp(_1266 * 0.25, 0.0, 1.0);
            float _1638;
            if (softShadows != 0)
            {
                float _1637;
                do
                {
                    vec2 _1432 = vec2(float(_1232 - 2 * (_1232 / 2)), float(_1232 / 2));
                    float _1440 = _1146 - ((shadowTexelDepth / shadowAreas[_1232].x) * (1.0 + (2.5 * _1266)));
                    vec3 _1443 = vec3(vec3(((_1157 * shadowAreas[_1232].x) + vec2(0.5)) + shadowAreas[_1232].yz, _1146).xy + (_1281 * shadowTexel), _1440);
                    float _1446 = tan(sunSize);
                    float _1453 = max(min(9.5 / max(_1446 * shadowAreas[_1232].x, 9.9999999747524270787835121154785e-07), _1440 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _1456 = ((_1453 * _1446) * shadowAreas[_1232].x) * shadowTexel;
                    float _1460 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _1464 = (((_1266 * _1456) / shadowTexel) * shadowTexelDepth) / shadowAreas[_1232].x;
                    vec2 _1468 = _1432 + _1443.xy;
                    float _1476;
                    _1476 = 1.0 - textureLod(shadowMap, vec3(_1468 * shadowSpace, _1440), 0.0);
                    for (int _1479 = 0; _1479 < 8; )
                    {
                        float _1483 = float(_1479);
                        float _1486 = (_1483 * 2.3999631404876708984375) + (_1460 * 6.283185482025146484375);
                        vec2 _1493 = vec2(cos(_1486), sin(_1486)) * sqrt((_1483 + 0.5) * 0.125);
                        float _1497 = (-_1464) * length(_1493);
                        _1476 += (1.0 - textureLod(shadowMap, vec3((_1468 + vec3(_1493 * _1456, _1497).xy) * shadowSpace, _1440 + min(_1497, 0.0)), 0.0));
                        _1479++;
                        continue;
                    }
                    bool _1515;
                    if (_1476 >= 0.00999999977648258209228515625)
                    {
                        _1515 = _1476 > 8.9899997711181640625;
                    }
                    else
                    {
                        _1515 = true;
                    }
                    if (_1515)
                    {
                        _1637 = float(_1476 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _1520 = _1135.xy;
                    vec2 _1523 = _1136.xy;
                    vec2 _1526 = abs(_1520 * shadowAreas[_1232].x) + abs(_1523 * shadowAreas[_1232].x);
                    float _1533 = min(1.0, (10.0 * shadowTexel) / max(max(_1526.x, _1526.y), 1.0000000116860974230803549289703e-07));
                    float _1535;
                    _1535 = 0.0;
                    float _1536;
                    for (int _1538 = 0; _1538 < 8; _1535 = _1536, _1538++)
                    {
                        float _1544 = float(_1538);
                        float _1545 = _1544 * 2.3999631404876708984375;
                        float _1547 = _1545 + ((1.0 - _1460) * 6.283185482025146484375);
                        float _1553 = sqrt((_1544 + 0.5) * 0.125);
                        vec2 _1556 = ((vec2(cos(_1547), sin(_1547)) * _1553) * 0.5) * _1533;
                        float _1557 = _1556.x;
                        float _1560 = _1556.y;
                        vec2 _1563 = ((_1520 * _1557) * shadowAreas[_1232].x) + ((_1523 * _1560) * shadowAreas[_1232].x);
                        vec3 _1571 = _1443 + vec3(_1563, min((_1557 * _1248) + (_1560 * _1250), 0.0));
                        float _1573 = _1545 + (_1460 * 6.283185482025146484375);
                        vec2 _1580 = (((vec2(cos(_1573), sin(_1573)) * _1553) * _1446) * shadowAreas[_1232].x) * shadowTexel;
                        float _1585;
                        float _1587;
                        _1585 = 1.0;
                        _1587 = 1.0;
                        float _1582 = 0.0;
                        int _1589 = 0;
                        for (; _1589 < (4 + min(softShadows, 0)); )
                        {
                            float _1599 = ((float(_1589) + 0.5) + (0.5 * _1460)) * 0.25;
                            float _1602 = ((_1453 - 1.0) * _1599) * _1599;
                            float _1583 = 1.0 + _1602;
                            vec2 _1603 = _1580 * _1583;
                            float _1605 = ((-1.0) - _1602) * shadowTexelDepth;
                            float _1606 = _1603.x;
                            vec2 _1612 = _1432 + _1571.xy;
                            float _1616 = _1571.z;
                            float _1586 = textureLod(shadowMap, vec3((_1612 + vec3(_1606, _1603.y, _1605).xy) * shadowSpace, _1616 + min(_1605, 0.0)), 0.0);
                            float _1620 = -_1582;
                            float _1621 = _1620 * shadowTexelDepth;
                            _1582 = _1583;
                            _1585 = _1586;
                            _1587 *= (1.0 - clamp(_1586 - textureLod(shadowMap, vec3((_1612 + vec3(_1606, _1603.y, _1621).xy) * shadowSpace, _1616 + min(_1621, 0.0)), 0.0), 0.0, 1.0));
                            _1589++;
                            continue;
                        }
                        _1536 = _1535 + (_1587 * _1585);
                    }
                    _1637 = _1535 * 0.125;
                    break;
                } while(false);
                _1638 = _1637;
            }
            else
            {
                vec3 _1302 = vec3(_1135.xy * shadowAreas[_1232].x, _1248);
                vec3 _1307 = vec3(_1136.xy * shadowAreas[_1232].x, _1250);
                float _1317 = shadowTexel * 0.75;
                float _1321 = _1146 - ((shadowTexelDepth / shadowAreas[_1232].x) * (1.0 + (2.5 * _1266)));
                vec2 _1329 = abs(_1302.xy) + abs(_1307.xy);
                float _1333 = max(max(_1329.x, _1329.y), 1.0000000116860974230803549289703e-07);
                float _1336 = min(1.0, (10.0 * shadowTexel) / _1333);
                float _1337 = 0.560000002384185791015625 * _1336;
                vec3 _1338 = _1302 * _1337;
                float _1339 = 0.189999997615814208984375 * _1336;
                vec3 _1340 = _1302 * _1339;
                vec3 _1341 = _1307 * _1337;
                vec3 _1342 = _1307 * _1339;
                float _1344 = shadowTexel * (-0.75);
                vec3 _1346 = (_1340 + _1341) + vec3(_1344, _1344, 0.0);
                vec2 _1350 = vec2(float(_1232 - 2 * (_1232 / 2)), float(_1232 / 2)) + vec3(vec3(((_1157 * shadowAreas[_1232].x) + vec2(0.5)) + shadowAreas[_1232].yz, _1146).xy + (_1281 * shadowTexel), _1321).xy;
                vec3 _1363 = (_1338 - _1342) + vec3(_1317, _1344, 0.0);
                vec3 _1377 = (_1342 - _1338) + vec3(_1344, _1317, 0.0);
                vec3 _1391 = (vec3(_1317, _1317, 0.0) - _1340) - _1341;
                float _1404 = 2.5 * shadowTexel;
                _1638 = clamp(((((((textureLod(shadowMap, vec3((_1350 + _1346.xy) * shadowSpace, _1321 + min(_1346.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1350 + _1363.xy) * shadowSpace, _1321 + min(_1363.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1350 + _1377.xy) * shadowSpace, _1321 + min(_1377.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1350 + _1391.xy) * shadowSpace, _1321 + min(_1391.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1404 / clamp(1.5 * _1333, shadowTexel * 0.3125, _1404), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _1642 = clamp(((_1231 - _1153) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _1783;
            if (_1642 > 0.0)
            {
                int _1646 = _1232 + 1;
                float _1781;
                if (_1646 < shadowCount)
                {
                    vec3 _1667 = vec3(_1135.xy * shadowAreas[_1646].x, _1248);
                    vec3 _1672 = vec3(_1136.xy * shadowAreas[_1646].x, _1250);
                    float _1682 = shadowTexel * 0.75;
                    float _1686 = _1146 - ((shadowTexelDepth / shadowAreas[_1646].x) * (1.0 + (2.5 * _1266)));
                    vec2 _1694 = abs(_1667.xy) + abs(_1672.xy);
                    float _1698 = max(max(_1694.x, _1694.y), 1.0000000116860974230803549289703e-07);
                    float _1701 = min(1.0, (10.0 * shadowTexel) / _1698);
                    float _1702 = 0.560000002384185791015625 * _1701;
                    vec3 _1703 = _1667 * _1702;
                    float _1704 = 0.189999997615814208984375 * _1701;
                    vec3 _1705 = _1667 * _1704;
                    vec3 _1706 = _1672 * _1702;
                    vec3 _1707 = _1672 * _1704;
                    float _1709 = shadowTexel * (-0.75);
                    vec3 _1711 = (_1705 + _1706) + vec3(_1709, _1709, 0.0);
                    vec2 _1715 = vec2(float(_1646 - 2 * (_1646 / 2)), float(_1646 / 2)) + vec3(vec3(((_1157 * shadowAreas[_1646].x) + vec2(0.5)) + shadowAreas[_1646].yz, _1146).xy + (_1281 * shadowTexel), _1686).xy;
                    vec3 _1728 = (_1703 - _1707) + vec3(_1682, _1709, 0.0);
                    vec3 _1742 = (_1707 - _1703) + vec3(_1709, _1682, 0.0);
                    vec3 _1756 = (vec3(_1682, _1682, 0.0) - _1705) - _1706;
                    float _1769 = 2.5 * shadowTexel;
                    _1781 = clamp(((((((textureLod(shadowMap, vec3((_1715 + _1711.xy) * shadowSpace, _1686 + min(_1711.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1715 + _1728.xy) * shadowSpace, _1686 + min(_1728.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1715 + _1742.xy) * shadowSpace, _1686 + min(_1742.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1715 + _1756.xy) * shadowSpace, _1686 + min(_1756.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1769 / clamp(1.5 * _1698, shadowTexel * 0.3125, _1769), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _1781 = 1.0;
                }
                _1783 = mix(_1638, _1781, _1642);
            }
            else
            {
                _1783 = _1638;
            }
            _1785 = 1.0 - _1783;
            break;
        } while(false);
        float _1830;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1830 = 1.0;
                break;
            }
            vec2 _1807 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1809 = abs(_1807 - vec2(0.5));
            _1830 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1807, 0.0).x, clamp((0.5 - max(_1809.x, _1809.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1832 = (1.0 - _1785) * _1830;
    }
    else
    {
        _1832 = 0.0;
    }
    float _1835 = clamp(-dot(_1099, _1102), 0.0, 1.0);
    float _1836 = dot(_1111, _1102);
    vec3 _1842 = (ambientCube[2] * 1.0).xyz;
    vec3 _1844 = _1111 * _1111;
    float _1882 = max(dot(_1111, _1099), 0.001000000047497451305389404296875);
    vec3 _1888 = reflect(-_1099, _1111);
    float _1892 = _1832 * 0.3499999940395355224609375;
    float _1896 = _1888.x;
    float _1898 = abs(_1888.y);
    float _1899 = _1888.z;
    vec3 _1900 = vec3(_1896, _1898, _1899);
    bool _1909;
    if (skyRow >= 0)
    {
        _1909 = bakedRange <= 0.0;
    }
    else
    {
        _1909 = false;
    }
    vec3 _2030;
    if (_1909)
    {
        vec2 _1958 = vec2(2.0, reflectionRows);
        vec3 _1967 = _1900 / vec3((abs(_1896) + abs(_1898)) + abs(_1899));
        vec2 _1974 = vec2((_1967.x < 0.0) ? (-1.0) : 1.0, (_1967.z < 0.0) ? (-1.0) : 1.0);
        bool _1976 = _1967.y >= 0.0;
        vec2 _1985;
        if (_1976)
        {
            _1985 = _1967.xz;
        }
        else
        {
            _1985 = (vec2(1.0) - abs(_1967.zx)) * _1974;
        }
        float _1993 = float(skyRow);
        float _2003 = reflectionSize * 0.5;
        vec2 _2012;
        if (_1976)
        {
            _2012 = _1967.xz;
        }
        else
        {
            _2012 = (vec2(1.0) - abs(_1967.zx)) * _1974;
        }
        _2030 = mix(textureLod(reflectionMap, (vec2(0.0, _1993) + ((((((_1985 * 0.5) + vec2(0.5)) * (reflectionSize - 2.0)) + vec2(1.0)) / vec2(reflectionSize)) * 1.0)) / _1958, 0.0).xyz, textureLod(reflectionMap, (vec2(1.0, _1993) + ((((((_2012 * 0.5) + vec2(0.5)) * (_2003 - 2.0)) + vec2(1.0)) / vec2(_2003)) * 0.5)) / _1958, 0.0).xyz, vec3(0.380434811115264892578125));
    }
    else
    {
        vec3 _1955;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1920 = _1900 * _1900;
                _1955 = (((ambientCube[int(_1896 < 0.0)] * _1920.x) + (ambientCube[(_1898 < 0.0) ? 3 : 2] * _1920.y)) + (ambientCube[(_1899 < 0.0) ? 5 : 4] * _1920.z)).xyz;
                break;
            }
            _1955 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1898, 0.0, 1.0)))), vec3(smoothstep(-0.0425000004470348358154296875, 0.0425000004470348358154296875, _1898)));
            break;
        } while(false);
        _2030 = _1955;
    }
    float _2033 = clamp(_1836, 0.0, 1.0);
    vec3 _2035 = normalize(_1102 + _1099);
    float _2037 = clamp(dot(_1111, _2035), 0.0, 1.0);
    float _2043 = (((_2037 * 0.008100000210106372833251953125) - _2037) * _2037) + 1.0;
    vec3 _2073 = mix(mix(waterColor * ((_1842 * 0.89999997615814208984375) + (sunColor * _1892)), _2030, vec3(0.0199999995529651641845703125 + (0.980000019073486328125 * pow(1.0 - _1882, 5.0)))) + (((sunColor * _2033) * ((vec3(0.0199999995529651641845703125) + (vec3(0.980000019073486328125) * pow(1.0 - clamp(dot(_1099, _2035), 0.0, 1.0), 5.0))) * min(0.0040500001050531864166259765625 / ((_2043 * _2043) * max((_2033 * sqrt(((_1882 * _1882) * 0.991900026798248291015625) + 0.008100000210106372833251953125)) + (_1882 * sqrt(((_2033 * _2033) * 0.991900026798248291015625) + 0.008100000210106372833251953125)), 9.9999997473787516355514526367188e-05)), 64.0))) * _1892), (((_1842 * 0.449999988079071044921875) + ((((ambientCube[int(_1111.x < 0.0)] * _1844.x) + (ambientCube[(_1111.y < 0.0) ? 3 : 2] * _1844.y)) + (ambientCube[(_1111.z < 0.0) ? 5 : 4] * _1844.z)).xyz * 0.300000011920928955078125)) + (sunColor * (_1832 * ((0.14000000059604644775390625 + (0.1599999964237213134765625 * (0.5 + (0.5 * _1836)))) + (((0.3499999940395355224609375 * _1835) * _1835) * _1835))))) * _1090, vec3(_1089)) * exposure;
    vec3 _2145;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2145 = _2073;
            break;
        }
        vec3 _2081 = pass_TEXCOORD0.xyz - viewPos;
        float _2083 = max(length(_2081), 0.001000000047497451305389404296875);
        float _2085 = dot(_2081, sunDirection) / _2083;
        float _2088 = airAhead * airAhead;
        float _2094 = inversesqrt(max((1.0 + _2088) - ((2.0 * airAhead) * _2085), 9.9999997473787516355514526367188e-05));
        float _2122 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2125 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2126 = _2125 - _2122;
        float _2140;
        if (abs(_2126) > 0.001000000047497451305389404296875)
        {
            _2140 = (exp(-_2122) - exp(-_2125)) / _2126;
        }
        else
        {
            _2140 = exp(-_2122);
        }
        _2145 = mix(((airEven * (1.0 + (_2085 * _2085))) + (airForward * ((((1.0 - _2088) * _2094) * _2094) * _2094))) + airAround, _2073, exp((-airHides) * (_2083 * _2140)));
        break;
    } while(false);
    vec3 _2183;
    if (isUnbounded != 0)
    {
        _2183 = _2145;
    }
    else
    {
        vec3 _2182;
        do
        {
            float _2158 = max(_2145.x, max(_2145.y, _2145.z));
            if (_2158 < 0.7599999904632568359375)
            {
                _2182 = _2145;
                break;
            }
            float _2164 = 1.0 - (0.0576000027358531951904296875 / (_2158 + (-0.519999980926513671875)));
            _2182 = mix(mix(vec3(_2164), (_2145 * _2164) / vec3(_2158), vec3(1.0 / ((0.1500000059604644775390625 * (_2158 - _2164)) + 1.0))), mix(_2145, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2145, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2145)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2183 = _2182;
    }
    bool _2188;
    vec3 _2206;
    do
    {
        _2188 = mistAhead.w <= 0.0;
        if (_2188)
        {
            _2206 = viewPos;
            break;
        }
        vec3 _2193 = pass_TEXCOORD0.xyz - mistEye;
        _2206 = mistEye + (_2193 * min(1.0 / max(dot(_2193, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2277;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2277 = _2183;
            break;
        }
        vec3 _2214 = pass_TEXCOORD0.xyz - _2206;
        float _2219 = sqrt(dot(_2214, _2214) * dot(sunDirection.xz, sunDirection.xz));
        float _2228;
        if (_2219 > 9.9999997473787516355514526367188e-05)
        {
            _2228 = clamp(dot(_2214.xz, sunDirection.xz) / _2219, 0.0, 1.0);
        }
        else
        {
            _2228 = 0.0;
        }
        float _2254 = max((_2206.y - fogFloor) * fogThinning, -4.0);
        float _2257 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2258 = _2257 - _2254;
        float _2272;
        if (abs(_2258) > 0.001000000047497451305389404296875)
        {
            _2272 = (exp(-_2254) - exp(-_2257)) / _2258;
        }
        else
        {
            _2272 = exp(-_2254);
        }
        _2277 = mix(mix(fogColor, fogSunColor, vec3(_2228)) + (fogGlow * pow(clamp(dot(normalize(_2214), sunDirection), 0.0, 1.0), 12.0)), _2183, vec3(exp(((-fogThickness) * length(_2214)) * _2272)));
        break;
    } while(false);
    vec3 _2411;
    do
    {
        if (_2188)
        {
            _2411 = _2277;
            break;
        }
        vec3 _2284 = pass_TEXCOORD0.xyz - mistEye;
        float _2288 = dot(_2284, mistAhead.xyz);
        vec2 _2302 = vec2(0.5) + ((vec2(dot(_2284, mistAcross.xyz), dot(_2284, mistUpward.xyz)) * 0.5) / vec2(max(_2288, 9.9999997473787516355514526367188e-05)));
        float _2310 = sqrt(clamp(_2288 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2313 = floor(_2310 + (-0.5));
        float _2314 = (_2310 - 1.0) - _2313;
        float _2315 = _2313 - 1.0;
        vec4 _2340;
        do
        {
            if (_2315 < 0.0)
            {
                _2340 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2330 = mistTile.xy * 0.5;
            _2340 = textureLod(mistMap, (vec2(_2315 - mistTile.z * trunc(_2315 / mistTile.z), floor(_2315 / mistTile.z)) + clamp(_2302, _2330, vec2(1.0) - _2330)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2341 = 0.5 - _2314;
        float _2347 = min(_2313 + 1.0, mistUpward.w - 1.0);
        vec4 _2372;
        do
        {
            if (_2347 < 0.0)
            {
                _2372 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2362 = mistTile.xy * 0.5;
            _2372 = textureLod(mistMap, (vec2(_2347 - mistTile.z * trunc(_2347 / mistTile.z), floor(_2347 / mistTile.z)) + clamp(_2302, _2362, vec2(1.0) - _2362)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2373 = 0.5 + _2314;
        vec4 _2401;
        do
        {
            if (_2313 < 0.0)
            {
                _2401 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2391 = mistTile.xy * 0.5;
            _2401 = textureLod(mistMap, (vec2(_2313 - mistTile.z * trunc(_2313 / mistTile.z), floor(_2313 / mistTile.z)) + clamp(_2302, _2391, vec2(1.0) - _2391)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2406 = ((_2340 * ((0.5 * _2341) * _2341)) + (_2401 * (0.75 - (_2314 * _2314)))) + (_2372 * ((0.5 * _2373) * _2373));
        _2411 = (_2277 * _2406.w) + _2406.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2411, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _1088);
}
