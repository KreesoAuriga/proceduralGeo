#pragma once

#include "RenderableObject.h"
#include <vector>

class PhysicsObject final : public RenderableObject
{
protected:
    glm::vec3 m_position;
    glm::vec3 m_velocity;
    glm::vec3 m_acceleration;
    glm::vec3 m_forces;
    float m_mass;
    float m_restitution;
    float m_friction;
    bool m_affected_by_gravity;
    bool m_is_static;
    glm::vec3 m_collider_size;

public:
    static glm::vec3 s_gravity;
    static std::vector<PhysicsObject*> s_physics_objects;

    PhysicsObject();
    ~PhysicsObject() override;

    void initializePhysics(float mass, float restitution = 0.5f, float friction = 0.3f, bool affected_by_gravity = true, bool is_static = false);
    void setBoxCollider(const glm::vec3& half_extents);
    void translate(const glm::vec3 &translation) override;
    void scale(const glm::vec3& scale_vector) override;
    void applyForce(const glm::vec3& force);
    void applyImpulse(const glm::vec3& impulse);
    void update() override;
    bool checkCollision(const PhysicsObject* other, glm::vec3& collision_normal, float& penetration_depth) const;
    void resolveCollision(PhysicsObject* other, const glm::vec3& collision_normal, float penetration_depth);
    static void updateAllPhysics();
    static void checkAllCollisions();
};