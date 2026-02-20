#pragma once

#include "stb/stb_image.h"
#include "common.h"

class Texture
{
protected:
    GLuint m_object_id;
    bool m_is_bound;
    GLint m_texture_slot;

public:
    Texture();
    ~Texture();

    [[nodiscard]] GLint textureSlot() const;
    void unbind();
    void bind();
    void createTexture(const char* image_file_path, GLint texture_slot, GLenum wrapping_mode = GL_REPEAT, GLenum scaling_mode = GL_NEAREST_MIPMAP_NEAREST);
};