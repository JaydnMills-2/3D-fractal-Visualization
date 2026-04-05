#include "app.h"
#include <glm/gtc/type_ptr.hpp>
#include <cstring>

// Standard fullscreen quad vertex shader
static const char* fractalVertSrc = R"(
#version 330 core
layout(location = 0) in vec3 aPos;
void main() {
    gl_Position = vec4(aPos.xy, 0.0, 1.0);
}
)";

// Raymarching fragment shader for Mandelbulb rendering
static const char* fractalFragSrc = R"(
#version 330 core
out vec4 FragColor;

uniform mat4 view;
uniform mat4 projection;
uniform vec3 viewPos;
uniform vec2 resolution;

uniform int maxIters;
uniform float power;
uniform float spinAngle;

// Distance Estimator for the Mandelbulb fractal
vec2 DE(vec3 pos) {
    vec3 z = pos;

    // Apply Y-axis rotation to object space
    mat2 rotY = mat2(cos(spinAngle), -sin(spinAngle),
                     sin(spinAngle),  cos(spinAngle));
    z.xz = rotY * z.xz;

    float dr = 1.0;
    float r = 0.0;
    int i = 0;

    float pwr = max(power, 1.0);
    int iters = max(maxIters, 1);

    for (i = 0; i < iters; i++) {
        r = length(z);

        // Escape condition
        if (r > 4.0) break;
        if (r < 0.000001) break;

        // Convert to spherical coordinates
        float p = atan(z.y, z.x);
        float t = atan(length(z.xy), z.z);

        dr = pow(r, pwr - 1.0) * pwr * dr + 1.0;

        float zr = pow(r, pwr);
        t = t * pwr;
        p = p * pwr;

        // Convert back to cartesian coordinates and add the initial position
        z = zr * vec3(sin(t) * cos(p), sin(t) * sin(p), cos(t)) + pos;
    }

    float dist = 0.5 * log(max(r, 0.000001)) * r / dr;
    return vec2(dist, float(i));
}

// Calculate surface normal by sampling the distance field around the point
vec3 calcNormal(vec3 p) {
    vec2 e = vec2(0.001, 0.0);
    return normalize(vec3(
        DE(p + e.xyy).x - DE(p - e.xyy).x,
        DE(p + e.yxy).x - DE(p - e.yxy).x,
        DE(p + e.yyx).x - DE(p - e.yyx).x
    ));
}

void main() {
    // Normalize pixel coordinates (from -1 to 1)
    vec2 ndc = (gl_FragCoord.xy / resolution.xy) * 2.0 - 1.0;
    vec4 clip = vec4(ndc, -1.0, 1.0);

    // Setup camera rays
    vec4 eye = inverse(projection) * clip;
    vec3 rd = normalize((inverse(view) * vec4(eye.xy, -1.0, 0.0)).xyz);
    vec3 ro = viewPos;

    float totalDist = 0.0;
    vec3 p = ro;
    bool hit = false;

    // Main raymarching loop
    for (int steps = 0; steps < 250; steps++) {
        p = ro + totalDist * rd;
        vec2 distData = DE(p);
        float dist = distData.x;

        // Surface hit threshold
        if (dist < 0.0005) {
            hit = true;
            break;
        }

        // Step forward with a safety multiplier
        totalDist += dist * 0.4;

        // Max render distance
        if (totalDist > 300.0) break;
    }

    if (hit) {
        vec3 normal = calcNormal(p);

        // Prevent black pixel artifacts if normals evaluate to NaN
        if (isnan(normal.x)) normal = vec3(0.0, 1.0, 0.0);

        // Setup lighting
        vec3 lightPos = vec3(0.5, 0.6, 0.5);
        vec3 lightDir = normalize(p - lightPos);

        // Calculate diffuse lighting intensity
        float costheta = abs(dot(normal, lightDir));

        // Base fractal color
        vec3 pink = vec3(255.0 / 255.0, 153.0 / 255.0, 204.0 / 255.0);

        FragColor = vec4(pink * costheta, 1.0);
    } else {
        // Background color
        FragColor = vec4(0.0, 0.0, 0.0, 1.0);
    }
}
)";

// Compile and link shader program
GLuint OpenGLApp::CompileShader(const char* vertSrc, const char* fragSrc) {
    GLuint vertShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertShader, 1, &vertSrc, NULL);
    glCompileShader(vertShader);

    GLint success;
    char infoLog[512];
    glGetShaderiv(vertShader, GL_COMPILE_STATUS, &success);
    if (!success) {
       glGetShaderInfoLog(vertShader, 512, NULL, infoLog);
       std::cerr << "Vertex shader compilation failed:\n" << infoLog << std::endl;
    }

    GLuint fragShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragShader, 1, &fragSrc, NULL);
    glCompileShader(fragShader);

    glGetShaderiv(fragShader, GL_COMPILE_STATUS, &success);
    if (!success) {
       glGetShaderInfoLog(fragShader, 512, NULL, infoLog);
       std::cerr << "Fragment shader compilation failed:\n" << infoLog << std::endl;
    }

    GLuint program = glCreateProgram();
    glAttachShader(program, vertShader);
    glAttachShader(program, fragShader);
    glLinkProgram(program);

    glDeleteShader(vertShader);
    glDeleteShader(fragShader);

    return program;
}

void OpenGLApp::CreateShaders() {
    fractalProgram_ = CompileShader(fractalVertSrc, fractalFragSrc);
}

void OpenGLApp::CreateNodes(void) {
    SceneNode* screenQuad = new SceneNode("quad");
    screenQuad->SetGeometry(manager_->GetGeometry("quad"));
    screenQuad->SetShaderProgram(fractalProgram_);
    nodes.push_back(screenQuad);
}

void OpenGLApp::CreateGeometry() {
    manager_->CreateQuad("quad");
}

void RenderCallback() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::mat4 viewMat = instance_->camera_->GetViewMatrix(NULL);
    glm::mat4 projMat = instance_->camera_->GetProjectionMatrix(NULL);
    glm::vec3 cameraPos = instance_->camera_->GetPosition();

    // Prevent divide by zero on minimized windows
    float resX = instance_->window_width_ > 0 ? instance_->window_width_ : 1.0f;
    float resY = instance_->window_height_ > 0 ? instance_->window_height_ : 1.0f;
    glm::vec2 resolution = glm::vec2(resX, resY);

    for (std::vector<SceneNode*>::iterator it = instance_->nodes.begin(); it != instance_->nodes.end(); ++it) {
       (*it)->Render(viewMat, projMat, cameraPos, resolution, instance_->maxIterations_, instance_->fractalPower_, instance_->spinAngle_);
    }

    glutSwapBuffers();
}

void KeyboardInputCallback(unsigned char key, int x, int y) {
    switch (key) {
    case 'w': instance_->camera_->MoveForward(0.5f); break;
    case 's': instance_->camera_->MoveBackward(0.5f); break;
    case 'a': instance_->camera_->Roll(1.0f); break;
    case 'd': instance_->camera_->Roll(-1.0f); break;

    // Adjust fractal power
    case '+':
    case '=':
       instance_->fractalPower_ += 0.5f;
       std::cout << "Power: " << instance_->fractalPower_ << std::endl;
       break;
    case '-':
       instance_->fractalPower_ -= 0.5f;
       if (instance_->fractalPower_ < 1.0f) instance_->fractalPower_ = 1.0f;
       std::cout << "Power: " << instance_->fractalPower_ << std::endl;
       break;

    // Adjust iteration count limits
    case ']':
       instance_->maxIterations_ += 1;
       std::cout << "Iterations: " << instance_->maxIterations_ << std::endl;
       break;
    case '[':
       instance_->maxIterations_ -= 1;
       if (instance_->maxIterations_ < 1) instance_->maxIterations_ = 1;
       std::cout << "Iterations: " << instance_->maxIterations_ << std::endl;
       break;

    // Object spin controls
    case ' ':
          instance_->autoSpin_ = !instance_->autoSpin_;
          std::cout << "Auto-Spin: " << (instance_->autoSpin_ ? "ON" : "OFF") << std::endl;
          break;
    case 'q': instance_->spinAngle_ += 0.05f; break;
    case 'e': instance_->spinAngle_ -= 0.05f; break;
    }
    glutPostRedisplay();
}

void specialKeyboardInputCallback(int key, int x, int y) {
    float angle_turn = 1.0f;
    switch (key) {
    case GLUT_KEY_LEFT: instance_->camera_->Yaw(angle_turn); break;
    case GLUT_KEY_RIGHT: instance_->camera_->Yaw(-angle_turn); break;
    case GLUT_KEY_UP: instance_->camera_->Pitch(angle_turn); break;
    case GLUT_KEY_DOWN: instance_->camera_->Pitch(-angle_turn); break;
    }
    glutPostRedisplay();
}

void ResizeCallback(int width, int height) {
    if (height == 0) height = 1;
    if (width == 0) width = 1;
    instance_->window_width_ = width;
    instance_->window_height_ = height;
    glViewport(0, 0, width, height);
}

void timerCallback(int operation) {
    numFrames += 10;

    // Automatically increment rotation angle if toggled on
    if (instance_->autoSpin_) {
       instance_->spinAngle_ += 0.01f;
    }

    glutTimerFunc(10, timerCallback, 0);
    glutPostRedisplay();
}

SceneNode* OpenGLApp::GetSceneNode(std::string name) {
    for (int i = 0; i < (int)nodes.size(); i++) {
       if (nodes[i]->GetName() == name) return nodes[i];
    }
    return NULL;
}

void OpenGLApp::PrintOpenGLStats(void) {
    std::cout << "Renderer: " << glGetString(GL_RENDERER) << std::endl;
    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
}

int OpenGLApp::Init(int arg, char ** argv) {
    glutInit(&arg, argv);
    window_width_ = 800;
    window_height_ = 800;
    glutInitContextVersion(3, 3);
    glutInitContextProfile(GLUT_CORE_PROFILE);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowPosition(0, 0);
    glutInitWindowSize(window_width_, window_height_);
    window_id_ = glutCreateWindow("COSC3307: 3D Fractal Renderer with Mandelbulb");

    glEnable(GL_DEPTH_TEST);
    glViewport(0, 0, window_width_, window_height_);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) return (0);

    // Initialize camera position
    camera_ = new Camera();
    camera_->SetCamera(glm::vec3(0, 0, 130), glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));

    maxIterations_ = 20;
    fractalPower_ = 8.0f;

    autoSpin_ = false;
    spinAngle_ = 0.0f;

    CreateShaders();
    manager_ = new GeometryManager();
    CreateGeometry();
    CreateNodes();

    instance_ = this;

    // Print application controls to console
    std::cout << "\n=== Controls ===" << std::endl;
    std::cout << "w/s: Move forward/backward" << std::endl;
    std::cout << "Arrow Keys: Look around (Pitch/Yaw)" << std::endl;
    std::cout << "+/-: Increase/Decrease Fractal Power" << std::endl;
    std::cout << "[/]: Increase/Decrease Max Iterations" << std::endl;
    std::cout << "q/e: Rotate, Space: Auto-Spin" << std::endl;
    std::cout << "================\n" << std::endl;

    glutDisplayFunc(RenderCallback);
    glutReshapeFunc(ResizeCallback);
    glutKeyboardFunc(KeyboardInputCallback);
    glutSpecialFunc(specialKeyboardInputCallback);
    glutTimerFunc(10, timerCallback, 0);

    glutMainLoop();
    return 0;
}