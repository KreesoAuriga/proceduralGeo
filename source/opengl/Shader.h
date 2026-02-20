#pragma once

#include "common.h"

class Shader
{
protected:
    GLuint m_object_id;

    Shader(GLenum shader_type, const char* file_path, unsigned int num_chars_reserve);
    ~Shader();

public:
    [[nodiscard]] GLuint objectID() const;
};