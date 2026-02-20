#include "VertexArray.h"

// -------------------- Constructors/Destructor --------------------

VertexArray::VertexArray()

    : m_object_id(0)
    , m_is_bound(false)
{
    GLCall( glGenVertexArrays(1, &m_object_id); )
}
VertexArray::~VertexArray() { GLCall( glDeleteVertexArrays(1, &m_object_id); ) }

// -------------------- General Methods --------------------

void VertexArray::loadArray(VertexBuffer& vertex_buffer, const VertexBufferLayout& buffer_layout, IndexBuffer& index_buffer)
{
    this->bind(); vertex_buffer.bind(); index_buffer.bind();
    const GLsizei stride{buffer_layout.stride()};
    for (unsigned int i{ 0 }; i < buffer_layout.attributeCount(); i++) {
        GLCall( glEnableVertexAttribArray(i); )
        GLCall( glVertexAttribPointer(i, buffer_layout[i].count, buffer_layout[i].GL_data_type, GL_FALSE, stride, reinterpret_cast<void*>(buffer_layout[i].offset)); ) }
    this->unbind(); vertex_buffer.unbind(); index_buffer.unbind();
}
void VertexArray::unbind()
{
    if (m_is_bound) [[likely]] {
        GLCall( glBindVertexArray(0); )
        m_is_bound = false; }
}
void VertexArray::bind()
{
    if (!m_is_bound) [[likely]] {
        GLCall( glBindVertexArray(m_object_id); )
        m_is_bound = true; }
}