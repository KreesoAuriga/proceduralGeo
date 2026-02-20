#pragma once

#include "common.h"
#include "VertexBuffer.h"
#include "VertexBufferLayout.h"
#include "IndexBuffer.h"

class VertexArray
{
protected:
    GLuint m_object_id;
    bool m_is_bound;

public:
    VertexArray();
    ~VertexArray();

    void loadArray(VertexBuffer& vertex_buffer, const VertexBufferLayout& buffer_layout, IndexBuffer& index_buffer);
    void unbind();
    void bind();
};