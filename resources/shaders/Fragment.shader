#version 400 core

in vec3 v_position;
in vec3 v_normal;

uniform vec3 u_object_color;
uniform float u_ambient_weight;
uniform float u_diffuse_weight;
uniform float u_specular_weight;
uniform float u_object_shininess;
uniform vec3 u_light_position;
uniform vec3 u_light_color;

uniform vec3 u_view_position;

out vec4 o_final_color;

void main()
{
    // Direction Vectors
    vec3 light_direction = normalize(u_light_position - v_position);
    vec3 view_direction = normalize(u_view_position - v_position);
    vec3 halfway_direction = normalize(light_direction + view_direction);

    // Light Attenuation
    float distance = length(u_light_position - v_position);
    float attenuation = 1.0f / (1.0f + 0.001f * distance + 0.000001f * distance*distance);

    // Diffuse Lighting
    float diffuse_strength = max(dot(light_direction, v_normal), 0.0);
    float diffuse = diffuse_strength * u_diffuse_weight;

    // Specular Lighting
    float specular_strength = pow(max(dot(v_normal, halfway_direction), 0.0), u_object_shininess);
    float specular = specular_strength * u_specular_weight;

    // Final Lighting
    vec3 uncorrected_final_color = ((diffuse + specular) * attenuation + u_ambient_weight) * u_light_color * u_object_color;
    vec3 corrected_final_color = pow(clamp(uncorrected_final_color, 0.0f, 1.0f), vec3(1.0f/2.2f));
    o_final_color = vec4(corrected_final_color, 1.0f);
}