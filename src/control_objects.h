#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtx/quaternion.hpp>

#include "Timer.h"

class ControlObjects : private virtual Time {
private:
    bool increasedID = true;
    GLFWwindow* const& window;
    unsigned int ObjectID = 0;
    unsigned int ObjectAmount = 1;
    double transformationSpeed = 10.0;
    unsigned int keyRepeatTempoID = 0;

    void SetTransformationValues();
    void ControlSpeed();
    void ChangeObject();

public:
    enum transformation_type { none_t, translation_t, scale_t, rotation_t };
    transformation_type transformation_t = none_t;
    glm::vec3 translation{0.0f};
    glm::vec3 scale{1.0f};
    glm::vec3 rotation{0.0f};

    explicit ControlObjects(GLFWwindow* const& window_,
                            glm::vec3 translation_ = glm::vec3(0.0f),
                            glm::vec3 scale_ = glm::vec3(1.0f),
                            glm::vec3 rotation_ = glm::vec3(0.0f));

    void SetObjectAmout(unsigned int ObjectAmount_);
    unsigned int GetObjectID() const;
    void SetObjectID(unsigned int id);
    void NextObject();

protected:
    void ComputeTranslations();
};
