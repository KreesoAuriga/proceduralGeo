#pragma once

#include "common.h"
#include "ShaderProgram.h"
#include "VertexArray.h"
#include "Material.h"

class RenderableObject
{
protected:
    struct Vertex {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec2 texCoords;
    };

    struct GeometryData {
        std::vector<GLfloat> vertices;
        std::vector<GLuint> indices;
        unsigned int vertex_buffer_count;
        unsigned int index_count;
        unsigned int vertex_attribute_count;
        std::vector<GLint> attribute_counts;
    };

    VertexArray m_vertex_array;
    ShaderProgram m_shader_program;
    Material* m_material;
    GLsizei m_index_count;
    bool m_is_bound;
    glm::vec3 m_scale_vector;
    glm::mat4 m_model_matrix;
    glm::mat4 m_mvp_matrix;

    void M_LoadObjectData(const char* object_file);
    void M_LoadProceduralGeometry(const std::vector<GLfloat>& vertices, const std::vector<GLuint>& indices);

    // Generate platonic solids
    static GeometryData generateTetrahedron(float size = 1.0f);
    static GeometryData generateCube(float size = 1.0f);
    static GeometryData generateOctahedron(float size = 1.0f);
    static GeometryData generateDodecahedron(float size = 1.0f);

    // Utility function to convert vertex array to flat float array
    static std::vector<GLfloat> verticesToFloats(const std::vector<Vertex>& vertices);

    // Calculate normals for faces
    static glm::vec3 calculateNormal(const glm::vec3& v1, const glm::vec3& v2, const glm::vec3& v3);

public:
    enum class PolyhedronType {
        TETRAHEDRON,
        CUBE,
        OCTAHEDRON,
        DODECAHEDRON
    };

    RenderableObject();
    virtual ~RenderableObject() = default;

    void initializeObject(const char* object_file, const VertexShader& vertex_shader, const FragmentShader& fragment_shader, Material& material);
    void initializeProceduralObject(const PolyhedronType polyhedronType, const float size, 
							        const std::vector<GLfloat>& vertices, const std::vector<GLuint>& indices, 
							        const VertexShader& vertex_shader, const FragmentShader& fragment_shader, 
							        Material& material);
    void unbind();
    void bind();
    void draw();
    virtual void update();

    virtual void translate(const glm::vec3& translation);
    void rotate(float radians, const glm::vec3& axis_of_rotation);
    virtual void scale(const glm::vec3& scale_vector);
    void resetPosition();




};

