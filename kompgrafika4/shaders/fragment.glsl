#version 330 core

in vec2 TexCoord;
in vec3 FragPos;
in vec3 Normal;

out vec4 FragColor;

uniform sampler2D uTexture;

uniform vec3 uLightPos;
uniform vec3 uViewPos;
uniform vec3 uLightColor;

void main()
{
    vec3 texColor =
        texture(uTexture,TexCoord).rgb;

    // AMBIENT

    float ambientStrength = 0.1;

    vec3 ambient =
        ambientStrength * uLightColor;

    // DIFFUSE

    vec3 norm =
        normalize(Normal);

    vec3 lightDir =
        normalize(uLightPos - FragPos);

    float diff =
        max(dot(norm,lightDir),0.0);

    vec3 diffuse =
        diff * uLightColor;

    // SPECULAR

    float specularStrength = 0.5;

    vec3 viewDir =
        normalize(uViewPos - FragPos);

    vec3 reflectDir =
        reflect(-lightDir,norm);

    float spec =
        pow(
            max(dot(viewDir,reflectDir),0.0),
            32);

    vec3 specular =
        specularStrength *
        spec *
        uLightColor;

    vec3 result =
        (ambient + diffuse + specular)
        * texColor;

    FragColor =
        vec4(result,1.0);
}