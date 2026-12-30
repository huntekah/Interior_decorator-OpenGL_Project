#include "control_camera.h"

#include <algorithm>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>

ControlCamera::ControlCamera(GLFWwindow* const& window_) : window(window_) {
    // Initial view framing the full Tower House exterior
    position = glm::vec3(-14.0f, 6.5f, 19.0f);
    horizontalAngle = 2.5066f;
    verticalAngle = -0.0212f;
    FoV = 50.0f;

    speed = 3.5f;
    mouseSpeed = 0.003f;
    glfwGetCursorPos(window, &lastX, &lastY);
    firstMouse = true;
    updateMatrices();
}

void ControlCamera::updateMatrices() {
    glm::vec3 direction(
        std::cos(verticalAngle) * std::sin(horizontalAngle),
        std::sin(verticalAngle),
        std::cos(verticalAngle) * std::cos(horizontalAngle)
    );

    glm::vec3 right(
        std::sin(horizontalAngle - 1.57079633f),
        0.0f,
        std::cos(horizontalAngle - 1.57079633f)
    );

    glm::vec3 up = glm::cross(right, direction);

    int fbWidth = 1024;
    int fbHeight = 768;
    glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
    float aspect = (fbHeight > 0) ? (static_cast<float>(fbWidth) / static_cast<float>(fbHeight)) : (4.0f / 3.0f);

    ProjectionMatrix = glm::perspective(glm::radians(FoV), aspect, 0.1f, 150.0f);
    ViewMatrix = glm::lookAt(position, position + direction, up);
}

void ControlCamera::computeMatricesFromInputs() {
    double xpos = 0.0;
    double ypos = 0.0;
    glfwGetCursorPos(window, &xpos, &ypos);

    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    double dx = lastX - xpos;
    double dy = lastY - ypos;
    lastX = xpos;
    lastY = ypos;

    horizontalAngle += mouseSpeed * static_cast<float>(dx);
    verticalAngle = std::clamp(verticalAngle + mouseSpeed * static_cast<float>(dy), -1.55f, 1.55f);

    glm::vec3 direction(
        std::cos(verticalAngle) * std::sin(horizontalAngle),
        std::sin(verticalAngle),
        std::cos(verticalAngle) * std::cos(horizontalAngle)
    );

    glm::vec3 right(
        std::sin(horizontalAngle - 1.57079633f),
        0.0f,
        std::cos(horizontalAngle - 1.57079633f)
    );

    const float step = static_cast<float>(deltaTime) * speed;
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        position += direction * step;
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        position -= direction * step;
    }
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
        position += right * step;
    }
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
        position -= right * step;
    }

    updateMatrices();
}

glm::mat4 ControlCamera::getViewMatrix() const {
    return ViewMatrix;
}

glm::mat4 ControlCamera::getProjectionMatrix() const {
    return ProjectionMatrix;
}
