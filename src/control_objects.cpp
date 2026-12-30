#include "control_objects.h"

#include <cmath>
#include <iostream>

ControlObjects::ControlObjects(GLFWwindow* const& window_,
                               glm::vec3 translation_,
                               glm::vec3 scale_,
                               glm::vec3 rotation_)
    : increasedID(true),
      window(window_),
      ObjectID(0),
      ObjectAmount(1),
      transformationSpeed(10.0),
      keyRepeatTempoID(SetMeasureTempo(0.3)),
      transformation_t(none_t),
      translation(translation_),
      scale(scale_),
      rotation(rotation_) {}

void ControlObjects::ComputeTranslations() {
    ControlSpeed();
    ChangeObject();
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) {
        transformation_t = translation_t;
    } else if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        transformation_t = scale_t;
    } else if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS) {
        transformation_t = rotation_t;
    }
    SetTransformationValues();
}

void ControlObjects::SetTransformationValues() {
    if (transformation_t == translation_t) {
        translation = glm::vec3(0.0f);
        const float step = static_cast<float>(transformationSpeed * deltaTime);
        if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) translation += glm::vec3(step, 0.0f, 0.0f);
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) translation += glm::vec3(-step, 0.0f, 0.0f);
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) translation += glm::vec3(0.0f, step, 0.0f);
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) translation += glm::vec3(0.0f, -step, 0.0f);
        if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS) translation += glm::vec3(0.0f, 0.0f, step);
        if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) translation += glm::vec3(0.0f, 0.0f, -step);
    } else if (transformation_t == scale_t) {
        scale = glm::vec3(1.0f);
        const float factor = static_cast<float>((transformationSpeed / 40.0) * deltaTime);
        if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) scale *= glm::vec3(1.0f + factor, 1.0f, 1.0f);
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) scale *= glm::vec3(1.0f - factor, 1.0f, 1.0f);
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) scale *= glm::vec3(1.0f, 1.0f + factor, 1.0f);
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) scale *= glm::vec3(1.0f, 1.0f - factor, 1.0f);
        if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS) scale *= glm::vec3(1.0f, 1.0f, 1.0f + factor);
        if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) scale *= glm::vec3(1.0f, 1.0f, 1.0f - factor);
    } else if (transformation_t == rotation_t) {
        rotation = glm::vec3(0.0f);
        const float angle = static_cast<float>((transformationSpeed / 20.0) * deltaTime);
        if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) rotation += glm::vec3(angle, 0.0f, 0.0f);
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) rotation += glm::vec3(-angle, 0.0f, 0.0f);
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) rotation += glm::vec3(0.0f, angle, 0.0f);
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) rotation += glm::vec3(0.0f, -angle, 0.0f);
        if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS) rotation += glm::vec3(0.0f, 0.0f, angle);
        if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) rotation += glm::vec3(0.0f, 0.0f, -angle);
    }
}

void ControlObjects::ControlSpeed() {
    if (glfwGetKey(window, GLFW_KEY_EQUAL) == GLFW_PRESS) {
        transformationSpeed *= std::pow(2.0, deltaTime);
        std::cout << "Transform speed: " << transformationSpeed << std::endl;
    } else if (glfwGetKey(window, GLFW_KEY_MINUS) == GLFW_PRESS) {
        transformationSpeed *= std::pow(0.5, deltaTime);
        if (transformationSpeed < 1e-6) transformationSpeed = 1e-6;
        std::cout << "Transform speed: " << transformationSpeed << std::endl;
    }
}

void ControlObjects::ChangeObject() {
    if (MeasureTempo(keyRepeatTempoID)) {
        if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) {
            ObjectID = (ObjectID + 1) % ObjectAmount;
            increasedID = true;
            ResetMeasureTempo(keyRepeatTempoID);
            std::cout << "Selected object: " << ObjectID << std::endl;
        }
        if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) {
            ObjectID = (ObjectAmount + ObjectID - 1) % ObjectAmount;
            increasedID = false;
            ResetMeasureTempo(keyRepeatTempoID);
            std::cout << "Selected object: " << ObjectID << std::endl;
        }
    }
}

void ControlObjects::SetObjectAmout(unsigned int ObjectAmount_) {
    ObjectAmount = (ObjectAmount_ == 0) ? 1 : ObjectAmount_;
}

unsigned int ControlObjects::GetObjectID() const {
    return ObjectID;
}

void ControlObjects::SetObjectID(unsigned int id) {
    ObjectID = id % ObjectAmount;
}

void ControlObjects::NextObject() {
    if (increasedID) {
        ObjectID = (ObjectID + 1) % ObjectAmount;
    } else {
        ObjectID = (ObjectAmount + ObjectID - 1) % ObjectAmount;
    }
}
