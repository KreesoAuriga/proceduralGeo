#pragma once

#include "common.h"
#include "VertexShader.h"
#include "FragmentShader.h"

class ShaderProgram
{
protected:
    GLuint m_object_id;
    bool m_is_bound;
    std::unordered_map<std::string, GLint> m_uniform_locations;

    void loadUniformLocations();

public:
    ShaderProgram();
    ~ShaderProgram();

    void loadShader(const VertexShader &vertex_shader, const FragmentShader &fragment_shader);
    void unbind();
    void bind();

    void fillUniform1i(const char* uniform_name, int uniform_int);
    void fillUniform1f(const char* uniform_name, float uniform_float);
    void fillUniformVec2f(const char* uniform_name, const glm::vec2& uniform_vector);
    void fillUniformVec3f(const char* uniform_name, const glm::vec3& uniform_vector);
    void fillUniformVec4f(const char* uniform_name, const glm::vec4& uniform_vector);
    void fillUniformMat4x4f(const char* uniform_name, const glm::mat4& uniform_matrix);
};