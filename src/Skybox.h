#pragma once

#include <array>
#include <string>
#include <vector>

#include <glad/gl.h>
#include <glm/glm.hpp>

#include "Shader.h"

class Skybox {
private:
    GLuint skyboxTextureID = 0;
    GLuint skyboxVAO = 0;
    GLuint skyboxVBO = 0;
    std::array<GLfloat, 108> skyboxVertices{};
    std::vector<std::string> faces;

    void setVAOandVBO();

public:
    Skybox() = default;
    explicit Skybox(std::vector<std::string> faces_);
    GLuint loadCubemap();
    void Draw(const Shader& shader, glm::mat4 viewMatrix, const glm::mat4& projectionMatrix) const;
};
