#include <geometry_manager.h>
#include <cmath>

// Searches the internal list to retrieve a stored geometry object by its name
Geometry* GeometryManager::GetGeometry(std::string name) {
    for (std::vector<Geometry*>::iterator it = geometryList_.begin(); it != geometryList_.end(); ++it) {
        if ((*it)->GetName().compare(name) == 0) {
            return (*it);
        }
    }
    return NULL;
}

// Constructs a fullscreen quad (two triangles) over Normalized Device Coordinates (-1 to 1)
// This serves as the flat 2D canvas that the raymarching fragment shader draws onto
void GeometryManager::CreateQuad(std::string name) {
    Geometry* geometry = new Geometry(name);
    std::vector<Vertex> vertices;

    Vertex v;
    // Initialize color and normal memory to prevent undefined GPU access violations
    // Even if unused by the custom shader, the buffer expects this data structure
    v.color_ = glm::vec3(1.0f, 1.0f, 1.0f);
    v.normal_ = glm::vec3(0.0f, 0.0f, 1.0f);

    // First triangle (bottom-left, bottom-right, top-right)
    v.pos_ = glm::vec3(-1.0f, -1.0f, 0.0f); vertices.push_back(v);
    v.pos_ = glm::vec3( 1.0f, -1.0f, 0.0f); vertices.push_back(v);
    v.pos_ = glm::vec3( 1.0f,  1.0f, 0.0f); vertices.push_back(v);

    // Second triangle (bottom-left, top-right, top-left)
    v.pos_ = glm::vec3(-1.0f, -1.0f, 0.0f); vertices.push_back(v);
    v.pos_ = glm::vec3( 1.0f,  1.0f, 0.0f); vertices.push_back(v);
    v.pos_ = glm::vec3(-1.0f,  1.0f, 0.0f); vertices.push_back(v);

    // Compile the vertex data into OpenGL buffers and store the geometry
    geometry->BuildBuffers(vertices);
    geometryList_.push_back(geometry);
}