in vec3 vertexPosition;
in vec2 vertexTexCoord;
in vec3 vertexNormal;
in vec4 vertexColor;
in mat4 instanceTransform;

uniform mat4 mvp;
uniform mat4 matModel;
uniform mat4 lightViewProj;

out vec3 fragPosition;
out vec2 fragTexCoord;
out vec4 fragColor;
out vec3 fragNormal;
out vec4 fragPosLightSpace;

void main()
{
    // Each copy's colour comes in the last row of its transform
    mat4 place = instanceTransform;
    vec3 tint = vec3(place[0].w, place[1].w, place[2].w);
    place[0].w = 0.0;
    place[1].w = 0.0;
    place[2].w = 0.0;

    vec4 local = place * vec4(vertexPosition, 1.0);
    vec4 world = matModel * local;
    fragPosition = world.xyz;
    fragTexCoord = vertexTexCoord;
    fragColor = vec4(vertexColor.rgb * tint, vertexColor.a);

    // Undoes the scale, so stretched copies are still lit correctly
    mat3 turn = mat3(place);
    vec3 scale = vec3(dot(turn[0], turn[0]), dot(turn[1], turn[1]), dot(turn[2], turn[2]));
    fragNormal = normalize(mat3(matModel) * (turn * (vertexNormal / scale)));
    fragPosLightSpace = lightViewProj * world;
    gl_Position = mvp * local;
}
