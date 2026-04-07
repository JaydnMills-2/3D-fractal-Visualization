#include <scene_node.h>
#include <glm/gtc/type_ptr.hpp>

// Initializes a new scene node with the given name and clears geometry and shader handles
SceneNode::SceneNode(std::string name) {
    name_ = name;
    geometry_ = NULL;
    shaderProgram_ = 0;
}

// Binds the shader program, uploads necessary uniforms (matrices, camera, fractal parameters), and issues the draw call
void SceneNode::Render(glm::mat4 viewMatrix, glm::mat4 projMatrix,
                       glm::vec3 cameraPos, glm::vec2 resolution,
                       int maxIters, float power, float spinAngle) {

    // Ensure both a shader and geometry are assigned before attempting to render
    if (!shaderProgram_ || !geometry_) return;

    glUseProgram(shaderProgram_);

    // Upload camera and viewport data
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram_, "view"), 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram_, "projection"), 1, GL_FALSE, glm::value_ptr(projMatrix));
    glUniform3fv(glGetUniformLocation(shaderProgram_, "viewPos"), 1, glm::value_ptr(cameraPos));
    glUniform2fv(glGetUniformLocation(shaderProgram_, "resolution"), 1, glm::value_ptr(resolution));

    // Upload Mandelbulb-specific rendering parameters
    glUniform1i(glGetUniformLocation(shaderProgram_, "maxIters"), maxIters);
    glUniform1f(glGetUniformLocation(shaderProgram_, "power"), power);

    // Upload the current rotation angle for the auto-spin or manual rotation
    glUniform1f(glGetUniformLocation(shaderProgram_, "spinAngle"), spinAngle);

    // Execute the draw call for the attached geometry
    geometry_->Render();

    // Unbind the shader program to prevent unintended modifications
    glUseProgram(0);
}

// Assigns the 3D geometry (e.g., fullscreen quad) this node will render
void SceneNode::SetGeometry(Geometry* geom) {
    geometry_ = geom;
}

// Assigns the compiled shader program to be used during rendering
void SceneNode::SetShaderProgram(GLuint program) {
    shaderProgram_ = program;
}

// Retrieves the node's identifier string
std::string SceneNode::GetName(void) {
    return name_;
}