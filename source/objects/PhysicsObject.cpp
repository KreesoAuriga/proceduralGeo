#include "PhysicsObject.h"

glm::vec3 PhysicsObject::s_gravity = glm::vec3(0.0f, -1000.0f, 0.0f);
std::vector<PhysicsObject*> PhysicsObject::s_physics_objects;

// -------------------- Constructors/Destructor --------------------

PhysicsObject::PhysicsObject()

    : m_position(0.0f)
    , m_velocity(0.0f)
    , m_acceleration(0.0f)
    , m_forces(0.0f)
    , m_mass(1.0f)
    , m_restitution(0.5f)
    , m_friction(0.3f)
    , m_affected_by_gravity(true)
    , m_is_static(false)
    , m_collider_size(1.0f)
{
    s_physics_objects.push_back(this);
}
PhysicsObject::~PhysicsObject()
{
    if (const auto it = std::ranges::find(s_physics_objects.begin(), s_physics_objects.end(), this);
    it != s_physics_objects.end()) { s_physics_objects.erase(it); }
}

// -------------------- General Methods --------------------

void PhysicsObject::initializePhysics(const float mass, const float restitution, const float friction, const bool affected_by_gravity, const bool is_static)
{
    m_mass = mass;
    m_restitution = glm::clamp(restitution, 0.0f, 1.0f);
    m_friction = glm::clamp(friction, 0.0f, 1.0f);
    m_affected_by_gravity = affected_by_gravity;
    m_is_static = is_static;
    if (m_is_static) { m_mass = std::numeric_limits<float>::infinity(); }
}
void PhysicsObject::translate(const glm::vec3 &translation)
{
    const glm::vec3 scaled_translation{translation.x/m_scale_vector.x, translation.y/m_scale_vector.y, translation.z/m_scale_vector.z};
    m_model_matrix = glm::translate(m_model_matrix, scaled_translation);
    m_position += translation;
}
void PhysicsObject::scale(const glm::vec3& scale_vector)
{
    m_scale_vector = scale_vector;
    m_model_matrix = glm::scale(m_model_matrix, scale_vector);
    m_collider_size.x *= scale_vector.x/2.0f;
    m_collider_size.y *= scale_vector.y/2.0f;
    m_collider_size.z *= scale_vector.z/2.0f;
}
void PhysicsObject::applyForce(const glm::vec3& force) { if (!m_is_static) { m_forces += force; } }
void PhysicsObject::applyImpulse(const glm::vec3& impulse) { if (!m_is_static) { m_velocity += impulse / m_mass; } }
void PhysicsObject::update()
{
    if (m_is_static) { RenderableObject::update(); return; }
    if (m_affected_by_gravity) { m_forces += s_gravity * m_mass; }
    m_acceleration = m_forces / m_mass;
    m_velocity += m_acceleration * g_delta_time;
    this->translate(m_velocity * g_delta_time);
    m_forces = glm::vec3(0.0f);
    RenderableObject::update();
}
bool PhysicsObject::checkCollision(const PhysicsObject* other, glm::vec3& collision_normal, float& penetration_depth) const
{
    const glm::vec3 delta = other->m_position - m_position;
    const glm::vec3 overlap = m_collider_size + other->m_collider_size - glm::abs(delta);
    if (overlap.x > 0 && overlap.y > 0 && overlap.z > 0)
    {
        if (overlap.x < overlap.y && overlap.x < overlap.z) {
            collision_normal = glm::vec3(delta.x > 0 ? 1.0f : -1.0f, 0.0f, 0.0f);
            penetration_depth = overlap.x;
        } else if (overlap.y < overlap.z) {
            collision_normal = glm::vec3(0.0f, delta.y > 0 ? 1.0f : -1.0f, 0.0f);
            penetration_depth = overlap.y;
        } else {
            collision_normal = glm::vec3(0.0f, 0.0f, delta.z > 0 ? 1.0f : -1.0f);
            penetration_depth = overlap.z;
        }
        return true;
    }
    return false;
}
void PhysicsObject::resolveCollision(PhysicsObject* other, const glm::vec3& collision_normal, const float penetration_depth)
{
    const glm::vec3 relative_velocity = other->m_velocity - m_velocity;
    const float velocity_along_normal = glm::dot(relative_velocity, collision_normal);
    if (velocity_along_normal > 0.0f) { return; }
    const float restitution = glm::max(glm::min(m_restitution, other->m_restitution), 0.05f);
    float impulse_scalar = -(1.0f + restitution) * velocity_along_normal;
    float inv_mass_a = m_is_static ? 0.0f : 1.0f / m_mass;
    float inv_mass_b = other->m_is_static ? 0.0f : 1.0f / other->m_mass;
    impulse_scalar /= (inv_mass_a + inv_mass_b);
    const glm::vec3 impulse = impulse_scalar * collision_normal;
    if (!m_is_static) {
        m_velocity -= impulse * inv_mass_a;
    }
    if (!other->m_is_static) {
        other->m_velocity += impulse * inv_mass_b;
    }
    constexpr float percent = 0.2f;
    constexpr float slop = 0.01f;
    const float corrected_penetration = glm::max(penetration_depth - slop, 0.0f);
    const glm::vec3 correction = corrected_penetration / (inv_mass_a + inv_mass_b) * percent * collision_normal;
    if (!m_is_static) {
        this->translate(-correction * inv_mass_a);
    }
    if (!other->m_is_static) {
        other->translate(correction * inv_mass_b);
    }
    RenderableObject::update();
}
void PhysicsObject::updateAllPhysics()
{
    for (const auto obj : s_physics_objects) { obj->update(); }
    checkAllCollisions();
}
void PhysicsObject::checkAllCollisions()
{
    for (size_t i = 0; i < s_physics_objects.size(); i++) {
        for (size_t j = i + 1; j < s_physics_objects.size(); j++) {
            glm::vec3 collision_normal;
            float penetration_depth;
            if (PhysicsObject* obj1 = s_physics_objects[i],
                             * obj2 = s_physics_objects[j];
                             obj1->checkCollision(obj2, collision_normal, penetration_depth)) {
                obj1->resolveCollision(obj2, collision_normal, penetration_depth); } } }
}