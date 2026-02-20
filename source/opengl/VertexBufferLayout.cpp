#include "VertexBufferLayout.h"

// -------------------- Constructors/Destructor --------------------

VertexBufferLayout::VertexBufferLayout(const unsigned int num_vertex_attributes)

    : m_vertex_attributes(num_vertex_attributes)
    , m_vertex_attribute_count(0)
    , m_stride(0)
{}

// -------------------- Operators --------------------

VertexAttribute VertexBufferLayout::operator[] (const unsigned int index) const { return m_vertex_attributes[index]; }

// -------------------- General Methods --------------------

GLsizei VertexBufferLayout::stride() const { return m_stride; }
unsigned int VertexBufferLayout::attributeCount() const { return m_vertex_attribute_count; }