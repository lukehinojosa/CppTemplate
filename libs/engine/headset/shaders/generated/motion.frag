// Made from motion.frag.hlsl by tools/build_shaders.py; edit that file instead. 3ee51a913f9289b7
uniform highp vec4 part;
uniform highp vec4 edges[2];
uniform highp vec4 oldEdges[2];
uniform highp mat4 worldMoves[2];
uniform highp mat4 carriedMoves[6];
uniform highp mat4 intoCarried[6];
uniform highp vec4 hands[2];
uniform highp vec4 bar;
uniform highp vec3 nearness;
uniform highp float nearestSaid;
uniform highp vec3 button;
uniform highp vec2 panel;
uniform highp vec2 quarterPixel;

uniform highp sampler2DArray eyes;
uniform highp sampler2D panelPicture;

in highp vec2 pass_TEXCOORD0;
layout(location = 0) out highp vec4 finalColor;

void main()
{
    highp vec2 _97 = (pass_TEXCOORD0 - part.xy) / part.zw;
    highp vec2 _100 = mix(edges[gl_ViewID_OVR].xz, edges[gl_ViewID_OVR].yw, _97);
    highp float _101 = _100.x;
    highp vec3 _103 = vec3(_101, _100.y, -1.0);
    uvec3 _105 = uvec3(textureSize(eyes, 0));
    highp vec2 _112 = part.xy + quarterPixel;
    highp vec2 _114 = (part.xy + part.zw) - quarterPixel;
    int _121 = int(gl_ViewID_OVR);
    uvec3 _130 = uvec3(textureSize(eyes, 0));
    uvec3 _150 = uvec3(textureSize(eyes, 0));
    uvec3 _169 = uvec3(textureSize(eyes, 0));
    highp float _187 = max(max(texelFetch(eyes, ivec4(ivec2(clamp(pass_TEXCOORD0 + (vec2(-1.0) * quarterPixel), _112, _114) * vec2(float(_105.x), float(_105.y))), _121, 0).xyz, 0).w, texelFetch(eyes, ivec4(ivec2(clamp(pass_TEXCOORD0 + (vec2(1.0, -1.0) * quarterPixel), _112, _114) * vec2(float(_130.x), float(_130.y))), _121, 0).xyz, 0).w), max(texelFetch(eyes, ivec4(ivec2(clamp(pass_TEXCOORD0 + (vec2(-1.0, 1.0) * quarterPixel), _112, _114) * vec2(float(_150.x), float(_150.y))), _121, 0).xyz, 0).w, texelFetch(eyes, ivec4(ivec2(clamp(pass_TEXCOORD0 + quarterPixel, _112, _114) * vec2(float(_169.x), float(_169.y))), _121, 0).xyz, 0).w));
    highp float _194 = nearness.y * exp(_187 * nearness.z);
    bool _197 = _187 > 0.9900000095367431640625;
    highp mat4 _203;
    if (_197)
    {
        _203 = carriedMoves[4u + gl_ViewID_OVR];
    }
    else
    {
        _203 = worldMoves[gl_ViewID_OVR];
    }
    highp float _204 = _197 ? 1.0 : _194;
    highp mat4 _292;
    highp float _293;
    if (panel.x > 0.0)
    {
        uint _211 = 4u + gl_ViewID_OVR;
        highp vec3 _223 = mat3(intoCarried[_211][0].xyz, intoCarried[_211][1].xyz, intoCarried[_211][2].xyz) * _103;
        highp float _227 = (-intoCarried[_211][3u].z) / _223.z;
        highp vec2 _231 = intoCarried[_211][3u].xy + (_223.xy * _227);
        bool _284;
        if (_227 > 0.0500000007450580596923828125)
        {
            bool _283;
            do
            {
                highp float _237 = 0.004999999888241291046142578125 * _227;
                bool _264;
                if (bar.w > 0.0)
                {
                    _264 = (distance(_231, vec2(clamp(_231.x, bar.x, bar.y), bar.z)) >= (bar.w + _237)) ? (distance(_231, button.xy) < (button.z + _237)) : true;
                }
                else
                {
                    _264 = false;
                }
                if (_264)
                {
                    _283 = true;
                    break;
                }
                bool _282;
                if (all(lessThan(abs(_231), panel)))
                {
                    _282 = textureLod(panelPicture, vec2(0.5) + ((_231 * 0.5) / panel), 2.0).w > 0.0500000007450580596923828125;
                }
                else
                {
                    _282 = false;
                }
                _283 = _282;
                break;
            } while(false);
            _284 = _283;
        }
        else
        {
            _284 = false;
        }
        highp mat4 _290;
        highp float _291;
        if (_284)
        {
            _290 = carriedMoves[_211];
            _291 = 1.0 / _227;
        }
        else
        {
            _290 = _203;
            _291 = _204;
        }
        _292 = _290;
        _293 = _291;
    }
    else
    {
        _292 = _203;
        _293 = _204;
    }
    highp mat4 _295;
    highp float _298;
    _295 = _292;
    _298 = _293;
    highp mat4 _296;
    highp float _299;
    for (uint _300 = 0u; _300 < 2u; _295 = _296, _298 = _299, _300++)
    {
        if (hands[_300].w >= 0.0)
        {
            uint _312 = (_300 * 2u) + gl_ViewID_OVR;
            highp vec3 _324 = mat3(intoCarried[_312][0].xyz, intoCarried[_312][1].xyz, intoCarried[_312][2].xyz) * _103;
            highp vec2 _326 = _324.xy;
            highp float _331 = (-dot(intoCarried[_312][3].xy, _326)) / max(dot(_326, _326), 9.9999999747524270787835121154785e-07);
            highp vec3 _333 = intoCarried[_312][3].xyz + (_324 * _331);
            bool _342;
            if (_331 > 0.0500000007450580596923828125)
            {
                _342 = length(_333.xy) < (0.00150000001303851604461669921875 + (0.0030000000260770320892333984375 * _331));
            }
            else
            {
                _342 = false;
            }
            bool _347;
            if (_342)
            {
                _347 = _333.z < 0.0;
            }
            else
            {
                _347 = false;
            }
            bool _353;
            if (_347)
            {
                _353 = (-_333.z) < hands[_300].w;
            }
            else
            {
                _353 = false;
            }
            highp mat4 _359;
            highp float _360;
            if (_353)
            {
                _359 = carriedMoves[_312];
                _360 = 1.0 / _331;
            }
            else
            {
                _359 = _295;
                _360 = _298;
            }
            highp float _366 = dot(hands[_300].xyz - intoCarried[_312][3].xyz, _324) / dot(_324, _324);
            bool _370;
            if (_197)
            {
                _370 = _366 > 0.0500000007450580596923828125;
            }
            else
            {
                _370 = false;
            }
            bool _377;
            if (_370)
            {
                _377 = distance(intoCarried[_312][3].xyz + (_324 * _366), hands[_300].xyz) < 0.12999999523162841796875;
            }
            else
            {
                _377 = false;
            }
            highp mat4 _383;
            highp float _384;
            if (_377)
            {
                _383 = carriedMoves[_312];
                _384 = 1.0 / _366;
            }
            else
            {
                _383 = _359;
                _384 = _360;
            }
            bool _389 = distance(intoCarried[_312][3].xyz + (_324 / vec3(_194)), hands[_300].xyz) < 0.12999999523162841796875;
            highp mat4 _394;
            if (_389)
            {
                _394 = carriedMoves[_312];
            }
            else
            {
                _394 = _383;
            }
            _296 = _394;
            _299 = _389 ? _194 : _384;
        }
        else
        {
            _296 = _295;
            _299 = _298;
        }
    }
    highp vec4 _397 = _295 * vec4(_101, _100.y, -1.0, _298);
    highp float _400 = max(-_397.z, 9.9999997473787516355514526367188e-05);
    highp float _414 = nearestSaid - nearness.y;
    highp float _416 = clamp((nearestSaid - _298) / _414, 0.0, 1.0);
    finalColor = vec4((_97 - (((_397.xy / vec2(_400)) - oldEdges[gl_ViewID_OVR].xz) / (oldEdges[gl_ViewID_OVR].yw - oldEdges[gl_ViewID_OVR].xz))) * 2.0, (_416 - clamp((nearestSaid - (_298 / _400)) / _414, 0.0, 1.0)) * 2.0, 0.0);
    gl_FragDepth = _416;
}
