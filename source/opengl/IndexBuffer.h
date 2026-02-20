#pragma once

#include "common.h"
#include "GLBuffer.h"

class IndexBuffer : public GLBuffer
{
public:
    IndexBuffer(const GLsizei data_count, const GLsizeiptr data_size, const void* data, const GLenum usage)
        : GLBuffer(GL_ELEMENT_ARRAY_BUFFER, data_count, data_size, data, usage) {}
};