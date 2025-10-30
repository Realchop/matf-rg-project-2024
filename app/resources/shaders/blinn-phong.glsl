//#shader vertex
#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;
layout (location = 5) in vec3 aOffset;

out vec2 TexCoords;
out vec3 Normal;
out vec3 FragPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform bool is;

void main()
{
    if(is)
        FragPos = vec3(model * vec4(aPos+aOffset, 1.0));
    else
        FragPos = vec3(model * vec4(aPos, 1.0));

    Normal = mat3(transpose(inverse(model))) * aNormal;;
    TexCoords = aTexCoords;
    gl_Position = projection * view * vec4(FragPos, 1.0);
}

//#shader fragment
#version 330 core
layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 Bloomers;

in vec2 TexCoords;
in vec3 Normal;
in vec3 FragPos;

uniform sampler2D texture_diffuse1;
uniform sampler2D texture_emissive1;
uniform vec3 viewPos;
uniform bool invertNormals;

struct Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
    int illum;
    bool hasDiffuseMap;
    bool hasEmissiveMap;
};
uniform Material material;

struct PointLight {
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    float constant;
    float linear;
    float quadratic;
};
uniform PointLight point_light[5];
uniform int point_light_count;

struct DirectionalLight {
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};
uniform DirectionalLight dl;

uniform float gamma;
uniform float exposure;

vec3 calc_point_light(vec3 color, int index)
{
    PointLight pl = point_light[index];
    // ambient
    vec3 ambient = material.ambient * color * pl.ambient;

    // diffuse
    vec3 lightDir = normalize(pl.position - FragPos);
    vec3 normal = normalize(Normal);
    if(invertNormals)
        normal = -normal;
    float diff = max(dot(lightDir, normal), 0.0);
    vec3 diffuse = diff * color * pl.diffuse;

    // specular
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, normal);
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(viewDir, halfwayDir), 0.0), material.shininess);
    vec3 specular = material.specular * spec * pl.specular;

    float distance = length(pl.position - FragPos);
    float attenuation = 1.0 / (pl.constant + pl.linear * distance + pl.quadratic * (distance * distance));

    vec3 final = ambient;

    if (material.illum > 0)
        final += diffuse;

    if (material.illum > 2)
        final += specular;

    return final * attenuation;
}

vec3 calc_directional_light(vec3 color)
{
    // ambient
    vec3 ambient = material.ambient * color * dl.ambient;

    // diffuse
    vec3 lightDir = normalize(-dl.direction);
    vec3 normal = normalize(Normal);
    float diff = max(dot(lightDir, normal), 0.0);
    vec3 diffuse = material.diffuse * color * dl.diffuse;

    // specular
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, normal);
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 specular = material.specular * spec * dl.specular;

    vec3 final = ambient;

    if (material.illum > 0)
        final += diffuse;

    if (material.illum > 2)
        final += specular;

    return final;
}

void main()
{
    vec4 texColor = texture(texture_diffuse1, TexCoords).rgba;
    vec3 color;
    if (material.hasDiffuseMap)
        color = texColor.rgb;
    else
        color = material.diffuse;

    // color correction due to hdr usage
    color = vec3(1.0) - exp(-color * exposure);
    color = pow(color, vec3(1.0 / gamma));

    vec3 final = vec3(0, 0, 0);
    for(int i=0; i<point_light_count; ++i)
    {
        final += calc_point_light(color, i);
    }

    final += calc_directional_light(color);

    FragColor = vec4(final, texColor.a);

    if (material.hasEmissiveMap)
    {
        vec3 emissive_color = texture(texture_emissive1, TexCoords).rgb;
        float emissive_opacity = texture(texture_emissive1, TexCoords).a;
        FragColor += vec4(emissive_color, emissive_opacity);
    }

    float brightness = dot(FragColor.rgb, vec3(0.2126, 0.7152, 0.0722));

    if(brightness > 1.0)
        Bloomers = vec4(FragColor.rgb, 1.0);
    else
        Bloomers = vec4(0.0, 0.0, 0.0, 1.0);
}
