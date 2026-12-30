#pragma once

#include <string>
#include <vector>

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/quaternion.hpp>
#include <glm/gtx/transform.hpp>

#include "Model.h"
#include "Shader.h"
#include "Skybox.h"
#include "controls.h"
#include "file_loader.h"
#include "shader_loader.h"
#include "Timer.h"

class Display : protected FileLoader,
                protected ShaderLoader,
                public Controls,
                private virtual Time {
private:
    std::vector<GLint> matrixID;
    std::vector<GLint> viewMatrixID;
    std::vector<GLint> modelMatrixID;
    std::vector<GLint> lightID;
    std::vector<GLint> lightPowerID;
    std::vector<GLint> lightGlobalID;
    std::vector<GLint> shineID;

    glm::mat4 projectionMatrix{1.0f};
    glm::mat4 viewMatrix{1.0f};
    glm::vec3 lightGlobalPos{4.0f, 34.0f, 4.0f};

    std::vector<glm::mat4> MVP;
    std::vector<int> ObjToProgramID;
    GLFWwindow* const& window;

    std::vector<Shader> shader;
    std::vector<Model> model;

    Skybox skybox;
    Shader skyboxShader;
    int screenshotCounter = 1;

    void InitializeShaders();
    void GetUniformLocations();
    void LoadOpenGLObjects();
    void InitializeMVP();
    void InitializeSkybox();
    void RenderScene(bool editHighlight, unsigned int highlightedObject);

public:
    Display(const std::string& path, GLFWwindow* const& window_);
    ~Display();

    bool Draw();
    bool SaveScreenshot(const std::string& outPath) const;
    void Save();

    void Translate(int id, double x, double y, double z);
    void Translate(int id, glm::vec3 translation);
    void Scale(int id, double x, double y, double z);
    void Scale(int id, glm::vec3 scale);
    void Rotate(int id, glm::quat rotation);
    void Rotate(int id, double yaw, double pitch, double roll);
    void Rotate(int id, glm::vec3 rotation);
};
