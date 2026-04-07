#ifndef SCENE_NODE_H_
#define SCENE_NODE_H_

#include "geometry.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

class SceneNode {
public:
    SceneNode(std::string name);
    void SetGeometry(Geometry* geom);
    void SetShaderProgram(GLuint program);

    // Updated Render definition
    void Render(glm::mat4 viewMatrix, glm::mat4 projMatrix,
                glm::vec3 cameraPos, glm::vec2 resolution,
                int maxIters, float power, float spinAngle);

    std::string GetName(void);

private:
    Geometry* geometry_;
    std::string name_;
    GLuint shaderProgram_;
};

#endif