#pragma once

#include "common.h"
#include "Shader.h"

class FragmentShader : public Shader
{
public:
    FragmentShader(const char* file_path, const unsigned int num_chars_reserve)
        : Shader(GL_FRAGMENT_SHADER, file_path, num_chars_reserve) {}
};