#define MAX_POINT_LIGHTS 8

in vec3 fragPosition;
in vec2 fragTexCoord;
in vec4 fragColor;
in vec3 fragNormal;
in vec4 fragPosLightSpace;

uniform sampler2D texture0;
uniform vec4 colDiffuse;
uniform vec3 viewPos;

uniform vec3 sunDirection;
uniform vec3 sunColor;
uniform vec3 ambientLight;
uniform float specularStrength;
uniform float shininess;

uniform int pointLightCount;
uniform vec3 pointLightPosition[MAX_POINT_LIGHTS];
uniform vec3 pointLightColor[MAX_POINT_LIGHTS];
uniform float pointLightRange[MAX_POINT_LIGHTS];

uniform sampler2DShadow shadowMap; // Compares for us, and blends the four nearest results
uniform int shadowsEnabled;
uniform float shadowTexel;

out vec4 finalColor;

float sunShadow(vec3 normal, vec3 lightDir)
{
    if (shadowsEnabled == 0)
    {
        return 0.0;
    }
    float facing = dot(normal, lightDir);
    if (facing <= 0.0)
    {
        return 1.0;
    }
    vec3 coords = fragPosLightSpace.xyz / fragPosLightSpace.w * 0.5 + 0.5;
    if (coords.z > 1.0 || coords.x < 0.0 || coords.x > 1.0 || coords.y < 0.0 || coords.y > 1.0)
    {
        return 0.0;
    }

    // Steeper light angles need more bias to avoid acne
    float bias = max(0.004 * (1.0 - facing), 0.0008);
    float depth = coords.z - bias;
    float reach = shadowTexel * 0.75;
    float lit = texture(shadowMap, vec3(coords.xy + vec2(-reach, -reach), depth));
    lit += texture(shadowMap, vec3(coords.xy + vec2(reach, -reach), depth));
    lit += texture(shadowMap, vec3(coords.xy + vec2(-reach, reach), depth));
    lit += texture(shadowMap, vec3(coords.xy + vec2(reach, reach), depth));
    return 1.0 - lit * 0.25;
}

vec3 blinnPhong(vec3 normal, vec3 lightDir, vec3 viewDir, vec3 color)
{
    float diffuse = max(dot(normal, lightDir), 0.0);
    vec3 halfway = normalize(lightDir + viewDir);
    float specular = pow(max(dot(normal, halfway), 0.0), shininess) * specularStrength;
    return color * (diffuse + specular);
}

void main()
{
    vec4 base = texture(texture0, fragTexCoord) * colDiffuse * fragColor;
    vec3 normal = normalize(fragNormal);
    vec3 viewDir = normalize(viewPos - fragPosition);

    vec3 sunDir = normalize(sunDirection);
    vec3 light = ambientLight;
    light += (1.0 - sunShadow(normal, sunDir)) * blinnPhong(normal, sunDir, viewDir, sunColor);

    for (int i = 0; i < MAX_POINT_LIGHTS; i++)
    {
        if (i >= pointLightCount)
        {
            break;
        }
        vec3 toLight = pointLightPosition[i] - fragPosition;
        float distance = length(toLight);
        if (distance >= pointLightRange[i])
        {
            continue;
        }
        // Smooth falloff that reaches zero at the light's range
        float falloff = clamp(1.0 - distance / pointLightRange[i], 0.0, 1.0);
        falloff *= falloff;
        light += falloff * blinnPhong(normal, toLight / distance, viewDir, pointLightColor[i]);
    }

    finalColor = vec4(base.rgb * light, base.a);
}
