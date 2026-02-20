#include "Material.h"

// -------------------- Constructors/Destructor --------------------

Material::Material()

    : m_texture(nullptr)
    , m_color(g_default_object_color)
    , m_ambient_weight(g_default_ambient_weight)
    , m_diffuse_weight(g_default_diffuse_weight)
    , m_specular_weight(g_default_specular_weight)
    , m_object_shininess(g_default_object_shininess)

    , m_light_position()
    , m_light_color(g_light_color)
    , m_view_position()
{}

void Material::update(ShaderProgram& shader_program)
{
    m_light_position = g_light_position;
    m_view_position = g_view_position;

    if (m_texture) { shader_program.fillUniform1i("u_texture", m_texture->textureSlot()); }
    shader_program.fillUniformVec3f("u_object_color", m_color);
    shader_program.fillUniform1f("u_ambient_weight", m_ambient_weight);
    shader_program.fillUniform1f("u_diffuse_weight", m_diffuse_weight);
    shader_program.fillUniform1f("u_specular_weight", m_specular_weight);
    shader_program.fillUniform1f("u_object_shininess", m_object_shininess);
    shader_program.fillUniformVec3f("u_light_position", m_light_position);
    shader_program.fillUniformVec3f("u_light_color", m_light_color);
    shader_program.fillUniformVec3f("u_view_position", m_view_position);
}

// -------------------- General Methods --------------------

void Material::setTexture(Texture& texture) { m_texture = &texture; }
void Material::setColor(const glm::vec3& color_vector) {
    m_color = color_vector;
}
void Material::setLightingWeights(const float ambient_weight, const float diffuse_weight, const float specular_weight, const float object_shininess) {
    m_ambient_weight = ambient_weight; m_diffuse_weight = diffuse_weight; m_specular_weight = specular_weight; m_object_shininess = object_shininess;
}