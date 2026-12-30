#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtx/quaternion.hpp>

#include "Timer.h"

class ControlCamera : private virtual Time {
private:
    GLFWwindow* const& window;
    glm::mat4 ViewMatrix{1.0f};
    glm::mat4 ProjectionMatrix{1.0f};

    glm::vec3 position{0.0f, 0.0f, 5.0f};
    float horizontalAngle = 3.14159265f;
    float verticalAngle = 0.0f;

    float FoV = 50.0f;
    float speed = 3.5f;
    float mouseSpeed = 0.003f;

    double lastX = 0.0;
    double lastY = 0.0;
    bool firstMouse = true;

    void updateMatrices();

public:
    explicit ControlCamera(GLFWwindow* const& window_);
    void computeMatricesFromInputs();
    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjectionMatrix() const;
};
