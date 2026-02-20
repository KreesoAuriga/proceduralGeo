#include "GLBuffer.h"

// -------------------- Constructors/Destructor --------------------

GLBuffer::GLBuffer(const GLenum buffer_type, const GLsizei data_count, const GLsizeiptr data_size, const void* data, const GLenum usage)

    : m_object_id(0)
    , m_is_bound(false)
    , m_data_count(0)
    , m_buffer_type(buffer_type)
{
    GLCall(glGenBuffers(1, &m_object_id);)
    this->M_FillBuffer(data_count, data_size, data, usage);
}
GLBuffer::~GLBuffer() { GLCall(glDeleteBuffers(1, &m_object_id);) }

// -------------------- General Methods --------------------

void GLBuffer::M_FillBuffer(const GLsizei data_count, const GLsizeiptr data_size, const void* data, const GLenum usage)
{
    this->bind();
    GLCall(glBufferData(m_buffer_type, data_size, data, usage);)
    m_data_count = data_count;
    this->unbind();
}
void GLBuffer::unbind()
{
    if (m_is_bound) [[likely]] {
        GLCall( glBindBuffer(m_buffer_type, 0); )
        m_is_bound = false; }
}
void GLBuffer::bind()
{
    if (!m_is_bound) [[likely]] {
        GLCall( glBindBuffer(m_buffer_type, m_object_id); )
        m_is_bound = true; }
}
GLsizei GLBuffer::dataCount() const { return m_data_count; }
