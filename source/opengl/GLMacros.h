#pragma once

#include "common.h"

#ifdef NDEBUG
    #define GLCall(x) x;
    #define GLCheckShaderCompileStatus(x);
    #define GLCheckProgramLinkStatus(x);

#else
    #define GLClear() do { \
        GLenum error; \
        while ((error = glGetError()) != GL_NO_ERROR) {} \
    } while(0)

    #define GLCheck() do { \
        GLenum error; \
        while ((error = glGetError()) != GL_NO_ERROR) { \
            std::cerr << "OpenGL Error: error code [" << error << "] in file [" << __FILE__ << "] at line [" << __LINE__ << ']' << std::endl; } \
    } while(0)

    #define GLCall(x) \
        GLClear(); \
        x; \
        GLCheck(); \

    #define GLCheckShaderCompileStatus(x) do { \
        GLint compile_status; \
        glGetShaderiv(x, GL_COMPILE_STATUS, &compile_status); \
        if (!compile_status) { \
            GLint info_log_length; \
            glGetShaderiv(x, GL_INFO_LOG_LENGTH, &info_log_length); \
            char* info_log{new char[info_log_length]}; \
            glGetShaderInfoLog(x, info_log_length, nullptr, info_log); \
            std::cerr << "OpenGL Error: failed to compile shader with error message [" << info_log << "] in file [" << __FILE__ << "] at line [" << __LINE__ << ']' << std::endl; }\
    } while (0);

    #define GLCheckProgramLinkStatus(x) do { \
        GLint link_status; \
        glGetProgramiv(x, GL_LINK_STATUS, &link_status); \
        if (!link_status) { \
            GLint info_log_length; \
            glGetProgramiv(x, GL_INFO_LOG_LENGTH, &info_log_length); \
            char* info_log{new char[info_log_length]}; \
            glGetProgramInfoLog(x, info_log_length, nullptr, info_log); \
            std::cerr << "OpenGL Error: failed to link shader program with error message [" << info_log << "] in file [" << __FILE__ << "] at line [" << __LINE__ << ']' << std::endl; }\
    } while (0);

#endif