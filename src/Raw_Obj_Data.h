#pragma once

#include <cmath>
#include <iostream>
#include <string>

#include <glm/glm.hpp>
#include <glm/gtx/quaternion.hpp>

class RawObjData {
public:
    RawObjData(std::string objFilePath_,
               std::string type_,
               std::string fragmentShaderPath_,
               std::string vertexShaderPath_,
               int id_ = 0,
               glm::mat4 modelMatrix_ = glm::mat4(1.0f),
               glm::vec3 lightPos_ = glm::vec3(0.0f),
               float lightPower_ = 1.0f);

    RawObjData(const RawObjData& example) = default;

    int id;
    glm::mat4 modelMatrix;
    const std::string objFilePath;
    const std::string type;
    const std::string fragmentShaderPath;
    const std::string vertexShaderPath;
    glm::vec3 lightPos;
    float lightPower;
};

std::ostream& operator<<(std::ostream& screen, const RawObjData& Obj);
