#version 400 core

layout (location = 0) in vec3 l_position;
layout (location = 1) in vec3 l_normal;

uniform mat4 u_model_matrix;
uniform mat4 u_mvp_matrix;

out vec3 v_position;
out vec3 v_normal;

void main()
{
    // Position Data
    v_position = (u_model_matrix * vec4(l_position, 1.0f)).xyz;
    gl_Position = u_mvp_matrix * vec4(l_position, 1.0f);

    // Normal Data
    mat3 normal_model_matrix = transpose(inverse(mat3(u_model_matrix)));
    v_normal = normalize(normal_model_matrix * l_normal);
}