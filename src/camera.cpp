#include <camera.h>

// Initializes default camera parameters including position, orientation, and viewing frustum
Camera::Camera(void) : position(0, 0, 0), forwardVector(0.0, 0.0, 100.0), upVector(0.0, 1.0, 0.0)
, nearPlane(1), farPlane(10000), fieldOfView(60), aspectRatio(1.0)
{
    // Calculate initial view matrix
    viewMat = glm::lookAt(position, forwardVector, upVector);

    // Calculate initial projection matrix
    float top = tan((fieldOfView / 2.0)*(glm::pi<float>() / 180.0))*nearPlane;
    float right = top * aspectRatio;
    projMat = glm::perspective(glm::radians(fieldOfView), aspectRatio, nearPlane, farPlane);

    // Initialize rotation to identity
    orientation_ = glm::quat();
}

Camera::~Camera(void) {
}

// Rotates the camera around its local Z-axis (forward vector)
int Camera::Roll(float angleDeg) {
    glm::vec3 forward = GetForward();
    glm::quat rotation = glm::angleAxis(glm::radians(angleDeg), glm::normalize(forward));
    orientation_ = rotation * orientation_;
    orientation_ = glm::normalize(orientation_);

    viewMat = glm::lookAt(position, position + forwardVector, upVector);
    return 0;
}

// Rotates the camera around its local X-axis (side vector)
int Camera::Pitch(float angleDeg) {
    glm::vec3 side = GetSide();
    glm::quat rotation = glm::angleAxis(glm::radians(angleDeg), glm::normalize(side));
    orientation_ = rotation * orientation_;
    orientation_ = glm::normalize(orientation_);

    viewMat = glm::lookAt(position, position + forwardVector, upVector);
    return 0;
}

// Rotates the camera around its local Y-axis (up vector)
int Camera::Yaw(float angleDeg) {
    glm::vec3 up = GetUp();
    glm::quat rotation = glm::angleAxis(glm::radians(angleDeg), glm::normalize(up));
    orientation_ = rotation * orientation_;
    orientation_ = glm::normalize(orientation_);

    viewMat = glm::lookAt(position, position + forwardVector, upVector);
    return 0;
}

// Translates the camera along its local Z-axis
glm::vec3 Camera::MoveForward(float numUnits) {
    position += GetForward() * numUnits;
    viewMat = glm::lookAt(position, position + forwardVector, upVector);
    return (position);
}

glm::vec3 Camera::MoveBackward(float numUnits) {
    position -= GetForward() * numUnits;
    viewMat = glm::lookAt(position, position + forwardVector, upVector);
    return position;
}

// Translates the camera along its local Y-axis
glm::vec3 Camera::MoveUp(float numUnits) {
    position += GetUp() * numUnits;
    viewMat = glm::lookAt(position, position + forwardVector, upVector);
    return (position);
}

glm::vec3 Camera::MoveDown(float numUnits) {
    position -= GetUp() * numUnits;
    viewMat = glm::lookAt(position, position + forwardVector, upVector);
    return position;
}

// Translates the camera along its local X-axis
glm::vec3 Camera::MoveRight(float numUnits) {
    position += GetSide() * numUnits;
    viewMat = glm::lookAt(position, position + forwardVector, upVector);
    return (position);
}

glm::vec3 Camera::moveLeft(float numUnits) {
    position -= GetSide() * numUnits;
    viewMat = glm::lookAt(position, position + forwardVector, upVector);
    return position;
}

// Decreases the field of view to simulate zooming in, clamping at 5 degrees
void Camera::ZoomIn(float zoom) {
    fieldOfView -= zoom;
    if (fieldOfView < 5.0f) fieldOfView = 5.0f;
    projMat = glm::perspective(glm::radians(fieldOfView), aspectRatio, nearPlane, farPlane);
}

// Increases the field of view to simulate zooming out, clamping at 170 degrees
void Camera::ZoomOut(float zoom) {
    fieldOfView += zoom;
    if (fieldOfView > 170.0f) fieldOfView = 170.0f;
    projMat = glm::perspective(glm::radians(fieldOfView), aspectRatio, nearPlane, farPlane);
}

// Returns the current world position of the camera
glm::vec3 Camera::GetPosition(void) {
    return position;
}

// Returns the world coordinate the camera is currently looking at
glm::vec3 Camera::GetLookAtPoint(void) {
    return (position + GetForward());
}

// Calculates the current forward direction based on orientation
glm::vec3 Camera::GetForward(void) const {
    return forwardVector * orientation_;
}

// Calculates the current right-pointing direction
glm::vec3 Camera::GetSide(void) const {
    glm::vec3 current_side = glm::cross(GetForward(), GetUp());
    current_side = glm::normalize(current_side);
    return current_side;
}

// Calculates the current upward direction based on orientation
glm::vec3 Camera::GetUp(void) const {
    return upVector * orientation_;
}

// Retrieves the view matrix, optionally copying it to a provided pointer
glm::mat4 Camera::GetViewMatrix(glm::mat4 *viewMatrix) {
    glm::mat4 m = glm::lookAt(position, GetLookAtPoint(), GetUp());
    if (viewMatrix != NULL) *viewMatrix = m;
    return(m);
}

// Manually overrides the camera's position, target, and up vector
void Camera::SetCamera(glm::vec3 position, glm::vec3 lookAtPoint, glm::vec3 upVector) {
    this->position = position;
    this->forwardVector = lookAtPoint - position;
    this->upVector = upVector;

    // Ensure directional vectors are normalized
    this->upVector = glm::normalize(this->upVector);
    this->forwardVector = glm::normalize(this->forwardVector);

    viewMat = glm::lookAt(position, position + forwardVector, upVector);
}

// Directly modifies the base forward direction
int Camera::ChangeForwardVector(float x, float y, float z) {
    forwardVector.x = x;
    forwardVector.y = y;
    forwardVector.z = z;
    viewMat = glm::lookAt(position, position + forwardVector, upVector);
    return 0;
}

// Updates the projection matrix parameters
int Camera::SetPerspectiveView(float fieldOfView, float aspectRatio, float nearPlane, float farPlane) {
    this->fieldOfView = fieldOfView;
    this->aspectRatio = aspectRatio;
    this->nearPlane = nearPlane;
    this->farPlane = farPlane;
    projMat = glm::perspective(glm::radians(fieldOfView), aspectRatio, nearPlane, farPlane);
    return 0;
}

// Retrieves the projection matrix, optionally copying it to a provided pointer
glm::mat4 Camera::GetProjectionMatrix(glm::mat4 *projMatrix) {
    glm::mat4 m = glm::perspective(glm::radians(fieldOfView), aspectRatio, nearPlane, farPlane);
    if (projMatrix != NULL) *projMatrix = m;
    return(m);
}