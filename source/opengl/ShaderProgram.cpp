#include "ShaderProgram.h"

// -------------------- Constructors/Destructor --------------------

ShaderProgram::ShaderProgram() : m_is_bound(false) { GLCall( m_object_id = glCreateProgram(); ) }
ShaderProgram::~ShaderProgram() { GLCall( glDeleteProgram(m_object_id) ) }

// -------------------- General Methods --------------------

void ShaderProgram::loadUniformLocations()
{
    // Initializes Uniform Cache
    GLint num_uniforms, max_name_length, name_length, uniform_location;
    GLCall( glGetProgramiv(m_object_id, GL_ACTIVE_UNIFORMS, &num_uniforms); )
    GLCall( glGetProgramiv(m_object_id, GL_ACTIVE_UNIFORM_MAX_LENGTH, &max_name_length); )
    m_uniform_locations.reserve(num_uniforms);
    for (GLuint i{0}; i < num_uniforms; i++)
    {
        // Caches Each Active Uniform
        std::string uniform_name{};
        uniform_name.resize(max_name_length);

        char* uniform_namePtr = uniform_name.data();
        GLint size;
        GLenum type;
        GLCall( glGetActiveUniform(m_object_id, i, max_name_length, &name_length, &size, &type, uniform_namePtr); )
        GLCall( uniform_location = glGetUniformLocation(m_object_id, uniform_namePtr); )
        uniform_name.resize(name_length);
        m_uniform_locations[uniform_name] = uniform_location; }
}
void ShaderProgram::loadShader(const VertexShader& vertex_shader, const FragmentShader& fragment_shader)
{
    GLCall( glAttachShader(m_object_id, vertex_shader.objectID()) )
    GLCall( glAttachShader(m_object_id, fragment_shader.objectID()) )
    GLCall( glLinkProgram(m_object_id) )
    GLCheckProgramLinkStatus( m_object_id )
    GLCall( glDetachShader(m_object_id, vertex_shader.objectID()) )
    GLCall( glDetachShader(m_object_id, fragment_shader.objectID()) )
    this->loadUniformLocations();
}
void ShaderProgram::unbind()
{
    if (m_is_bound) [[likely]] {
        GLCall( glUseProgram(0); )
        m_is_bound = false; }
}
void ShaderProgram::bind()
{
    if (!m_is_bound) [[likely]] {
        GLCall( glUseProgram(m_object_id); )
        m_is_bound = true; }
}

// -------------------- Uniform Methods --------------------
void ShaderProgram::fillUniform1i(const char* uniform_name, const int uniform_int)
{
    this->bind();
    GLCall( glUniform1i(m_uniform_locations[uniform_name], uniform_int) )
    this->unbind();
}
void ShaderProgram::fillUniform1f(const char* uniform_name, const float uniform_float)
{
    this->bind();
    GLCall( glUniform1f(m_uniform_locations[uniform_name], uniform_float) )
    this->unbind();
}

void ShaderProgram::fillUniformVec2f(const char* uniform_name, const glm::vec2& uniform_vector)
{
    this->bind();
    GLCall( glUniform2f(m_uniform_locations[uniform_name], uniform_vector[0], uniform_vector[1]); )
    this->unbind();
}
void ShaderProgram::fillUniformVec3f(const char* uniform_name, const glm::vec3& uniform_vector)
{
    this->bind();
    GLCall( glUniform3f(m_uniform_locations[uniform_name], uniform_vector[0], uniform_vector[1], uniform_vector[2]); )
    this->unbind();
}
void ShaderProgram::fillUniformVec4f(const char* uniform_name, const glm::vec4& uniform_vector)
{
    this->bind();
    GLCall( glUniform4f(m_uniform_locations[uniform_name], uniform_vector[0], uniform_vector[1], uniform_vector[2], uniform_vector[3]); )
    this->unbind();
}
void ShaderProgram::fillUniformMat4x4f(const char* uniform_name, const glm::mat4& uniform_matrix)
{
    this->bind();
    GLCall( glUniformMatrix4fv(m_uniform_locations[uniform_name], 1, GL_FALSE, &uniform_matrix[0][0]); )
    this->unbind();
}