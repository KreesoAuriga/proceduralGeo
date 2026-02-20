#define STB_IMAGE_IMPLEMENTATION
#include "Texture.h"

// -------------------- Constructors/Destructor --------------------

Texture::Texture()

    : m_object_id()
    , m_is_bound(false)
    , m_texture_slot()
{
    GLCall( glGenTextures(1, &m_object_id); )
}
Texture::~Texture() { GLCall( glDeleteTextures(1, &m_object_id); ) }

// -------------------- General Methods --------------------

GLint Texture::textureSlot() const { return m_texture_slot; }
void Texture::unbind()
{
    if (m_is_bound) [[likely]] {
        GLCall( glBindTexture(GL_TEXTURE_2D, m_object_id); )
        m_is_bound = false; }
}
void Texture::bind()
{
    if (!m_is_bound) [[likely]] {
        GLCall( glBindTexture(GL_TEXTURE_2D, 0); )
        m_is_bound = true; }
}
void Texture::createTexture(const char* image_file_path, const GLint texture_slot, const GLenum wrapping_mode, const GLenum scaling_mode)
{
    this->bind();
    GLCall( glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapping_mode); )
    GLCall( glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapping_mode); )
    GLCall( glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, scaling_mode); )
    GLCall( glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, scaling_mode); )
    int image_width_px, image_height_px, color_channel_count;
    unsigned char* image_data{ stbi_load(image_file_path, &image_width_px, &image_height_px, &color_channel_count, 3) };
    GLCall( glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, image_width_px, image_height_px, 0, GL_RGB, GL_UNSIGNED_BYTE, image_data); )
    GLCall( glGenerateMipmap(GL_TEXTURE_2D); )
    this->unbind();
    stbi_image_free(image_data);
    m_texture_slot = texture_slot;
    GLCall( glActiveTexture(GL_TEXTURE0 + texture_slot); )
    this->bind();
}
