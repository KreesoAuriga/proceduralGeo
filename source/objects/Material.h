#pragma once

#include "common.h"
#include "Texture.h"
#include "ShaderProgram.h"

class Material
{
protected:
    Texture* m_texture;
    glm::vec3 m_color;
    float m_ambient_weight;
    float m_diffuse_weight;
    float m_specular_weight;
    float m_object_shininess;

    glm::vec3 m_light_position;
    glm::vec3 m_light_color;
    glm::vec3 m_view_position;

public:
    Material();

    void update(ShaderProgram& shader_program);
    void setTexture(Texture& texture);
    void setColor(const glm::vec3& color_vector);
    void setLightingWeights(float ambient_weight, float diffuse_weight, float specular_weight, float object_shininess);
};