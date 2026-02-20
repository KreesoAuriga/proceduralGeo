#include "RenderableObject.h"

// -------------------- Constructors/Destructor --------------------

RenderableObject::RenderableObject()

    : m_material(nullptr)
    , m_index_count()
    , m_is_bound(false)
    , m_scale_vector(1.0f)
    , m_model_matrix(1.0f)
    , m_mvp_matrix()

{}

// -------------------- General Methods --------------------

void RenderableObject::M_LoadObjectData(const char* object_file)
{
    // Reads General Object Data
    std::ifstream object_data(object_file);
    CheckFileOpenStatus( object_data, object_file )
    unsigned int vertex_buffer_count, vertex_attribute_count, index_count;
    GLint current_attribute_count;
    object_data >> vertex_buffer_count >> vertex_attribute_count;
    VertexBufferLayout vertex_buffer_layout{vertex_attribute_count};
    for (unsigned int i{0}; i < vertex_attribute_count; ++i) {
        object_data >> current_attribute_count;
        vertex_buffer_layout.push<GLfloat>(current_attribute_count, GL_FLOAT); }
    object_data >> index_count;

    // Reads Vertex and Index Buffer Data
    const HeapBuffer<GLfloat> object_vertices{vertex_buffer_count};
    const HeapBuffer<GLuint> object_indices{index_count};
    for (unsigned int i{0}; i < vertex_buffer_count; ++i) { object_data >> object_vertices[i]; }
    for (unsigned int i{0}; i < index_count; ++i) { object_data >> object_indices[i]; }
    GLsizeiptr vertex_data_size{static_cast<GLsizeiptr>(vertex_buffer_count*sizeof(GLfloat))};
    GLsizeiptr index_data_size{static_cast<GLsizeiptr>(index_count*sizeof(GLuint))};

    // Saves Data to GPU and Object
    VertexBuffer vertex_buffer{static_cast<GLsizei>(vertex_buffer_count), vertex_data_size, object_vertices.data(), GL_STATIC_DRAW};
    IndexBuffer index_buffer{static_cast<GLsizei>(index_count), index_data_size, object_indices.data(), GL_STATIC_DRAW};
    m_vertex_array.loadArray(vertex_buffer, vertex_buffer_layout, index_buffer);
    m_index_count = index_buffer.dataCount();
}
void RenderableObject::initializeObject(const char* object_file, const VertexShader& vertex_shader, const FragmentShader& fragment_shader, Material& material)
{
    M_LoadObjectData(object_file);
    m_shader_program.loadShader(vertex_shader, fragment_shader);
    m_material = &material;

    this->update();
}
void RenderableObject::unbind()
{
    if (m_is_bound) [[likely]] {
        m_vertex_array.unbind();
        m_shader_program.unbind();
        m_is_bound = false; }
}
void RenderableObject::bind()
{
    if (!m_is_bound) [[likely]] {
        m_vertex_array.bind();
        m_shader_program.bind();
        m_is_bound = true; }
}
void RenderableObject::draw()
{
    this->bind();
    GLCall( glDrawElements(GL_TRIANGLES, m_index_count, GL_UNSIGNED_INT, nullptr); )
    this->unbind();
}
void RenderableObject::update()
{
    m_material->update(m_shader_program);
    m_mvp_matrix = g_projection_matrix * g_view_matrix * m_model_matrix;
    m_shader_program.fillUniformMat4x4f("u_model_matrix", m_model_matrix);
    m_shader_program.fillUniformMat4x4f("u_mvp_matrix", m_mvp_matrix);
}

// -------------------- Object Appearance Methods --------------------

void RenderableObject::translate(const glm::vec3& translation) {
    const glm::vec3 scaled_translation{translation.x/m_scale_vector.x, translation.y/m_scale_vector.y, translation.z/m_scale_vector.z};
    m_model_matrix = glm::translate(m_model_matrix, scaled_translation);
}
void RenderableObject::rotate(const float radians, const glm::vec3& axis_of_rotation) {
    m_model_matrix = glm::rotate(m_model_matrix, radians, axis_of_rotation);
}
void RenderableObject::scale(const glm::vec3& scale_vector) {
    m_scale_vector = scale_vector;
    m_model_matrix = glm::scale(m_model_matrix, scale_vector);
}
void RenderableObject::resetPosition() {
    m_scale_vector = glm::vec3{1.0f};
    m_model_matrix = glm::mat4{1.0f};
}

void RenderableObject::M_LoadProceduralGeometry(const std::vector<GLfloat>& vertices, const std::vector<GLuint>& indices)
{
    // Create vertex buffer layout (position: 3, normal: 3, texcoord: 2)
    VertexBufferLayout vertex_buffer_layout{3};
    vertex_buffer_layout.push<GLfloat>(3, GL_FLOAT); // Position
    vertex_buffer_layout.push<GLfloat>(3, GL_FLOAT); // Normal
    vertex_buffer_layout.push<GLfloat>(2, GL_FLOAT); // Texture coordinates

    GLsizeiptr vertex_data_size = static_cast<GLsizeiptr>(vertices.size() * sizeof(GLfloat));
    GLsizeiptr index_data_size = static_cast<GLsizeiptr>(indices.size() * sizeof(GLuint));

    // Create buffers and load to GPU
    VertexBuffer vertex_buffer{static_cast<GLsizei>(vertices.size()), vertex_data_size, vertices.data(), GL_STATIC_DRAW};
    IndexBuffer index_buffer{static_cast<GLsizei>(indices.size()), index_data_size, indices.data(), GL_STATIC_DRAW};
    m_vertex_array.loadArray(vertex_buffer, vertex_buffer_layout, index_buffer);
    m_index_count = index_buffer.dataCount();
}

void RenderableObject::initializeProceduralObject(const PolyhedronType polyhedronType, const float size, const std::vector<GLfloat>& vertices, const std::vector<GLuint>& indices, const VertexShader& vertex_shader, const FragmentShader& fragment_shader, Material& material)
{
    GeometryData geometryData;
	switch (polyhedronType) {
	case PolyhedronType::TETRAHEDRON:
        geometryData = generateTetrahedron(size);
		break;
	case PolyhedronType::CUBE:
        geometryData = generateCube(size);
		break;
	case PolyhedronType::OCTAHEDRON:
        geometryData = generateOctahedron(size);
		break;
	case PolyhedronType::DODECAHEDRON:
        geometryData = generateDodecahedron(size);
		break;
    default://default to cube 
        geometryData = generateCube(size);
        break;
	}
    
    M_LoadProceduralGeometry(geometryData.vertices, geometryData.indices);
    m_shader_program.loadShader(vertex_shader, fragment_shader);
    m_material = &material;
    this->update();
}

RenderableObject::GeometryData RenderableObject::generateCube(float size) {
    float halfSize = size * 0.5f;
    
    std::vector<Vertex> vertices = {
        // Front face
        {{-halfSize, -halfSize,  halfSize}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{ halfSize, -halfSize,  halfSize}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{ halfSize,  halfSize,  halfSize}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-halfSize,  halfSize,  halfSize}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
        
        // Back face
        {{-halfSize, -halfSize, -halfSize}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
        {{-halfSize,  halfSize, -halfSize}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},
        {{ halfSize,  halfSize, -halfSize}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}},
        {{ halfSize, -halfSize, -halfSize}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},
        
        // Top face
        {{-halfSize,  halfSize, -halfSize}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}},
        {{-halfSize,  halfSize,  halfSize}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},
        {{ halfSize,  halfSize,  halfSize}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},
        {{ halfSize,  halfSize, -halfSize}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},
        
        // Bottom face
        {{-halfSize, -halfSize, -halfSize}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f}},
        {{ halfSize, -halfSize, -halfSize}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f}},
        {{ halfSize, -halfSize,  halfSize}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}},
        {{-halfSize, -halfSize,  halfSize}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f}},
        
        // Right face
        {{ halfSize, -halfSize, -halfSize}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
        {{ halfSize,  halfSize, -halfSize}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
        {{ halfSize,  halfSize,  halfSize}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},
        {{ halfSize, -halfSize,  halfSize}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        
        // Left face
        {{-halfSize, -halfSize, -halfSize}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-halfSize, -halfSize,  halfSize}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
        {{-halfSize,  halfSize,  halfSize}, {-1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
        {{-halfSize,  halfSize, -halfSize}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}}
    };
    
    std::vector<GLuint> indices = {
        0,  1,  2,   0,  2,  3,   // front
        4,  5,  6,   4,  6,  7,   // back
        8,  9,  10,  8,  10, 11,  // top
        12, 13, 14,  12, 14, 15,  // bottom
        16, 17, 18,  16, 18, 19,  // right
        20, 21, 22,  20, 22, 23   // left
    };
    
    return {
        verticesToFloats(vertices),
        indices,
        static_cast<unsigned int>(vertices.size() * 8),
        static_cast<unsigned int>(indices.size()),
        3,
        {3, 3, 2}
    };
}

RenderableObject::GeometryData RenderableObject::generateTetrahedron(float size) {
    float scale = size / sqrt(3.0f);

    // Each unique vertex position
    std::vector<Vertex> baseVertices = {
        {{ scale,  scale,  scale}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-scale, -scale,  scale}, {0.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
        {{-scale,  scale, -scale}, {0.0f, 0.0f, 0.0f}, {0.5f, 1.0f}},
        {{ scale, -scale, -scale}, {0.0f, 0.0f, 0.0f}, {0.0f, 1.0f}}
    };

    // The face indexes out of baseVertices
    std::vector<GLuint> baseIndices = {
        0, 1, 2, 0, 2, 3, 0, 3, 1, 1, 3, 2
    };

    std::vector<Vertex> vertices;
    std::vector<GLuint> indices;

    // Each face needs its own set of vertices so that each face can have normals perpendicular to the face,
    // instead of smooth shading across the shared edges of each face.
    for (size_t i = 0; i < baseIndices.size(); i++) {
        GLuint baseIndex = baseIndices[i];
        vertices.emplace_back(baseVertices[baseIndex]);
        indices.push_back(i);
    }
        
    // Calculate normals for each face
    for (size_t i = 0; i < indices.size(); i += 3) {
        glm::vec3 normal = calculateNormal(
            vertices[indices[i]].position,
            vertices[indices[i+2]].position,
            vertices[indices[i+1]].position
        );
        vertices[indices[i]].normal = normal;
        vertices[indices[i+1]].normal = normal;
        vertices[indices[i+2]].normal = normal;
    }
    
    return {
        verticesToFloats(vertices),
        indices,
        static_cast<unsigned int>(vertices.size() * 8),
        static_cast<unsigned int>(indices.size()),
        3,
        {3, 3, 2}
    };
}

RenderableObject::GeometryData RenderableObject::generateOctahedron(float size) {
    std::vector<Vertex> baseVertices = {
        {{ 0.0f,  size,  0.0f}, {0.0f, 0.0f, 0.0f}, {0.5f, 1.0f}}, // top
        {{ size,  0.0f,  0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 0.5f}}, // right
        {{ 0.0f,  0.0f,  size}, {0.0f, 0.0f, 0.0f}, {0.5f, 0.5f}}, // front
        {{-size,  0.0f,  0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.5f}}, // left
        {{ 0.0f,  0.0f, -size}, {0.0f, 0.0f, 0.0f}, {0.5f, 0.0f}}, // back
        {{ 0.0f, -size,  0.0f}, {0.0f, 0.0f, 0.0f}, {0.5f, 0.0f}}  // bottom
    };
    
    std::vector<GLuint> baseIndices = {
        0, 2, 1,  0, 3, 2,  0, 4, 3,  0, 1, 4, // top faces
        5, 1, 2,  5, 2, 3,  5, 3, 4,  5, 4, 1  // bottom faces
    };

    std::vector<Vertex> vertices;
    std::vector<GLuint> indices;

    // Each face needs its own set of vertices so that each face can have normals perpendicular to the face,
    // instead of smooth shading across the shared edges of each face.
    for (size_t i = 0; i < baseIndices.size(); i++) {
        GLuint baseIndex = baseIndices[i];
        vertices.emplace_back(baseVertices[baseIndex]);
        indices.push_back(i);
    }

    // Calculate normals
    for (size_t i = 0; i < indices.size(); i += 3) {
        glm::vec3 normal = calculateNormal(
            vertices[indices[i]].position,
            vertices[indices[i+1]].position,
            vertices[indices[i+2]].position
        );
        vertices[indices[i]].normal = normal;
        vertices[indices[i+1]].normal = normal;
        vertices[indices[i+2]].normal = normal;
    }
    
    return {
        verticesToFloats(vertices),
        indices,
        static_cast<unsigned int>(vertices.size() * 8),
        static_cast<unsigned int>(indices.size()),
        3,
        {3, 3, 2}
    };
}

RenderableObject::GeometryData RenderableObject::generateDodecahedron(float size) {
    const float phi = (1.0f + sqrt(5.0f)) / 2.0f; // golden ratio
    const float a = 1.0f / sqrt(3.0f);
    const float b = a / phi;
    const float c = a * phi;
    
    std::vector<glm::vec3> positions = {
        {a, a, a}, {a, a, -a}, {a, -a, a}, {a, -a, -a},
        {-a, a, a}, {-a, a, -a}, {-a, -a, a}, {-a, -a, -a},
        {b, c, 0}, {-b, c, 0}, {b, -c, 0}, {-b, -c, 0},
        {c, 0, b}, {c, 0, -b}, {-c, 0, b}, {-c, 0, -b},
        {0, b, c}, {0, -b, c}, {0, b, -c}, {0, -b, -c}
    };
    
    std::vector<Vertex> baseVertices;
    for (const auto& pos : positions) {
        baseVertices.push_back({pos * size, glm::vec3(0.0f), glm::vec2(0.0f)});
    }
    
    // Simplified indices for basic dodecahedron (this is complex, showing partial implementation)
    std::vector<GLuint> baseIndices = {
        // Face 1: {0, 16, 4, 9, 8}
        0, 4, 16,    0, 9, 4,     0, 8, 9,
        // Face 2: {0, 8, 1, 13, 12}
        0, 1, 8,     0, 13, 1,    0, 12, 13,
        // Face 3: {0, 12, 2, 17, 16}
        0, 2, 12,    0, 17, 2,    0, 16, 17,
        // Face 4: {1, 8, 9, 5, 18}
        1, 9, 8,     1, 5, 9,     1, 18, 5,
        // Face 5: {1, 18, 19, 3, 13}
        1, 19, 18,   1, 3, 19,    1, 13, 3,
        // Face 6: {2, 12, 13, 3, 10}
        2, 13, 12,   2, 3, 13,    2, 10, 3,
        // Face 7: {2, 10, 11, 6, 17}
        2, 11, 10,   2, 6, 11,    2, 17, 6,
        // Face 8: {4, 16, 17, 6, 14}
        4, 17, 16,   4, 6, 17,    4, 14, 6,
        // Face 9: {4, 14, 15, 5, 9}
        4, 15, 14,   4, 5, 15,    4, 9, 5,
        // Face 10: {5, 15, 7, 19, 18}
        5, 7, 15,    5, 19, 7,    5, 18, 19,
        // Face 11: {6, 11, 7, 15, 14}
        6, 7, 11,    6, 15, 7,    6, 14, 15,
        // Face 12: {7, 11, 10, 3, 19}
        7, 10, 11,   7, 3, 10,    7, 19, 3
    };


    std::vector<Vertex> vertices;
    std::vector<GLuint> indices;

    // Each face needs its own set of vertices so that each face can have normals perpendicular to the face,
    // instead of smooth shading across the shared edges of each face.
    for (size_t i = 0; i < baseIndices.size(); i++) {
        GLuint baseIndex = baseIndices[i];
        vertices.emplace_back(baseVertices[baseIndex]);
        indices.push_back(i);
    }

    // Calculate normals
    for (size_t i = 0; i < indices.size(); i += 3) {
        glm::vec3 normal = calculateNormal(
            vertices[indices[i]].position,
            vertices[indices[i + 1]].position,
            vertices[indices[i + 2]].position
        );
        vertices[indices[i]].normal = normal;
        vertices[indices[i + 1]].normal = normal;
        vertices[indices[i + 2]].normal = normal;
    }

    return {
        verticesToFloats(vertices),
        indices,
        static_cast<unsigned int>(vertices.size() * 8),
        static_cast<unsigned int>(indices.size()),
        3,
        {3, 3, 2}
    };
}

std::vector<GLfloat> RenderableObject::verticesToFloats(const std::vector<Vertex>& vertices) {
    std::vector<GLfloat> floats;
    floats.reserve(vertices.size() * 8);
    
    for (const auto& vertex : vertices) {
        // Position
        floats.push_back(vertex.position.x);
        floats.push_back(vertex.position.y);
        floats.push_back(vertex.position.z);
        
        // Normal
        floats.push_back(vertex.normal.x);
        floats.push_back(vertex.normal.y);
        floats.push_back(vertex.normal.z);
        
        // Texture coordinates
        floats.push_back(vertex.texCoords.x);
        floats.push_back(vertex.texCoords.y);
    }
    
    return floats;
}

glm::vec3 RenderableObject::calculateNormal(const glm::vec3& v1, const glm::vec3& v2, const glm::vec3& v3) {
    glm::vec3 edge1 = v2 - v1;
    glm::vec3 edge2 = v3 - v1;
    return glm::normalize(glm::cross(edge1, edge2));
}