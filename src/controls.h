#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtx/quaternion.hpp>

#include "control_camera.h"
#include "control_objects.h"

class Controls : protected ControlObjects, protected ControlCamera, private virtual Time {
private:
    void ActionNone();
    void ActionEdit();
    GLFWwindow* const& window;
    unsigned int keyRepeatTempoID = 0;

public:
    enum ActionType { escape, edit, save, screenshot, none };
    ActionType Action = none;
    explicit Controls(GLFWwindow* const& window_);
    void ControlInput();
};
