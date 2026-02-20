#include "Shader.h"

// -------------------- Constructors/Destructor --------------------

Shader::Shader(const GLenum shader_type, const char* file_path, const unsigned int num_chars_reserve)
{
    GLCall( m_object_id = glCreateShader(shader_type); )
    const GLchar* shader_source = fileToHeap(file_path, num_chars_reserve, true);
    GLCall( glShaderSource(m_object_id, 1, &shader_source, GL_FALSE); )
    GLCall( glCompileShader(m_object_id); )
    GLCheckShaderCompileStatus( m_object_id )
    delete[] shader_source;
}
Shader::~Shader() { GLCall( glDeleteShader(m_object_id); ) }

// -------------------- General Methods --------------------

GLuint Shader::objectID() const { return m_object_id; }