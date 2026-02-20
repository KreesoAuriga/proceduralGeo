#pragma once

#include "common.h"

class GLBuffer
{
protected:
    GLuint m_object_id;
    bool m_is_bound;
    GLsizei m_data_count;
    const GLenum m_buffer_type;

    GLBuffer(GLenum buffer_type, GLsizei data_count, GLsizeiptr data_size, const void* data, GLenum usage);
    ~GLBuffer();

    void M_FillBuffer(GLsizei data_count, GLsizeiptr data_size, const void* data, GLenum usage);

public:
    void unbind();
    void bind();
    [[nodiscard]] GLsizei dataCount() const;
};
