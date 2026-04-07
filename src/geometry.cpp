#include <geometry.h>

// Initializes the geometry object with an identifier and zeroes out OpenGL buffer handles
Geometry::Geometry(std::string name) : name_(name), vao_(0), vbo_(0), numVertices_(0) {}

// Frees allocated OpenGL memory for vertex arrays and buffers to prevent memory leaks
Geometry::~Geometry() {
    if (vbo_) glDeleteBuffers(1, &vbo_);
    if (vao_) glDeleteVertexArrays(1, &vao_);
}

// Creates and populates the VAO and VBO with vertex data for rendering
void Geometry::BuildBuffers(const std::vector<Vertex>& vertices) {
    numVertices_ = (int)vertices.size();

    glGenVertexArrays(1, &vao_);
    glBindVertexArray(vao_);

    glGenBuffers(1, &vbo_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

    // Define memory layout for the position attribute (shader location = 0)
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, pos_));

    // Define memory layout for the color attribute (shader location = 1)
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color_));

    // Define memory layout for the normal attribute (shader location = 2)
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal_));

    // Unbind to prevent accidental modifications elsewhere
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

// Binds the vertex array and executes the draw call for the loaded geometry
void Geometry::Render() {
    glBindVertexArray(vao_);
    glDrawArrays(GL_TRIANGLES, 0, numVertices_);
    glBindVertexArray(0);
}

// Retrieves the identifier string for this specific geometry instance
std::string Geometry::GetName(void) {
    return name_;
}