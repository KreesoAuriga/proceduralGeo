#pragma once

#include "common.h"
#include "GLBuffer.h"

class VertexBuffer : public GLBuffer
{
public:
    VertexBuffer(const GLsizei data_count, const GLsizeiptr data_size, const void* data, const GLenum usage)
        : GLBuffer(GL_ARRAY_BUFFER, data_count, data_size, data, usage) {}
};