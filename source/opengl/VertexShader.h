#pragma once

#include "common.h"
#include "Shader.h"

class VertexShader : public Shader
{
public:
    VertexShader(const char* file_path, const unsigned int num_chars_reserve)
        : Shader(GL_VERTEX_SHADER, file_path, num_chars_reserve) {}
};