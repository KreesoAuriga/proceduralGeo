#pragma once

#include "common.h"

// -------------------- Helper Structs --------------------

struct VertexAttribute
{
    GLint count;
    GLenum GL_data_type;
    GLsizei offset;
};

// -------------------- Main Class --------------------

class VertexBufferLayout
{
protected:
    HeapBuffer<VertexAttribute> m_vertex_attributes;
    unsigned int m_vertex_attribute_count;
    GLsizei m_stride;

public:
    explicit VertexBufferLayout(unsigned int num_vertex_attributes);

    VertexAttribute operator[] (unsigned int index) const;

    [[nodiscard]] GLsizei stride() const;
    [[nodiscard]] unsigned int attributeCount() const;

    template <typename data_type>
    VertexBufferLayout& push(GLint count, GLenum GL_data_type);
};

// -------------------- General Methods --------------------

template <typename data_type>
VertexBufferLayout& VertexBufferLayout::push(const GLint count, const GLenum GL_data_type)
{
    m_vertex_attributes.push(VertexAttribute{ count, GL_data_type, m_stride });
    m_stride += sizeof(data_type) * count;
    m_vertex_attribute_count++;
    return *this;
}