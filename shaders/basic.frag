#version 330 core

out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;

uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 viewPos;
uniform vec3 color;

uniform bool useLighting;

void main()
{
    if(!useLighting)
	{
		FragColor = vec4(color, 1.0);
		return;
	}
	
	// ----- ambient -----
    vec3 ambient = 0.15 * color;

    // ----- diffuse -----
    vec3 norm     = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff    = max(dot(norm, lightDir), 0.0);
    vec3 diffuse  = diff * color;

    // ----- specular -----
    vec3 viewDir    = normalize(viewPos - FragPos);
	vec3 reflectDir = reflect(-lightDir, norm);

	float spec = 0.0;
	float shininess = 4.0;       // много меко разсейване, не създава силни петна

	if(diff > 0.0)
	{
		spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
	}

	vec3 specular = 0.03 * spec * lightColor;

    vec3 result = ambient + diffuse + specular;
    FragColor = vec4(result, 1.0);
}
