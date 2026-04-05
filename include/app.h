#ifndef APP_H_
#define APP_H_

#define GLEW_STATIC

#include <GL/glew.h>
#include <GL/freeglut.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <string>
#include <stdio.h>
#include <iostream>
#include <vector>

#include "geometry_manager.h"
#include "scene_node.h"
#include "camera.h"

class OpenGLApp {
private:
    void CreateNodes(void);
    void CreateGeometry();
    GeometryManager* manager_;
    void PrintOpenGLStats(void);

    GLuint CompileShader(const char* vertSrc, const char* fragSrc);
    GLuint fractalProgram_; // New shader for ray marching
    void CreateShaders();

public:
    int Init(int arg, char ** argv);

    std::vector<SceneNode*> nodes;

    glm::vec3 background_color;
    int window_width_, window_height_, window_id_;

    Camera* camera_;
    SceneNode* GetSceneNode(std::string name);

    // Fractal specific parameters
    int maxIterations_;
    float fractalPower_;

    // Spin parameters
    bool autoSpin_;
    float spinAngle_;
};

static int numFrames;
static OpenGLApp* instance_;

void RenderCallback();
void ResizeCallback(int width, int height);
void KeyboardInputCallback(unsigned char key, int x, int y);
void specialKeyboardInputCallback(int key, int x, int y);
void timerCallback(int operation);

#endif