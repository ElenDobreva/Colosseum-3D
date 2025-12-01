#version 330 core

layout (location = 0) in vec3 aPos;

out vec3 FragPos;
out vec3 Normal;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    vec4 worldPos = model * vec4(aPos, 1.0);
    FragPos = worldPos.xyz;

    float h = worldPos.y;
    vec2 xz = worldPos.xz;
    float r = length(xz);

    if (h < 0.4)
    {
        // подът (арената) и долните стъпала – нормала нагоре
        Normal = vec3(0.0, 1.0, 0.0);
    }
    else
    {
        // стена и горни трибуни – радиална нормала навън
        if (r < 0.0001)
            Normal = vec3(0.0, 1.0, 0.0);
        else
            Normal = normalize(vec3(xz.x, 0.0, xz.y));
    }

    gl_Position = projection * view * worldPos;
}
