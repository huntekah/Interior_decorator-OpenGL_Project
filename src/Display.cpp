#include "Display.h"

#include <cmath>
#include <cstdlib>
#include <cstring>
#include <iostream>

#include "img_load.h"

void Display::InitializeShaders() {
    LoadShaders(data, ObjToProgramID, shader);
}

void Display::GetUniformLocations() {
    for (std::size_t i = 0; i < shader.size(); i++) {
        GLuint prog = shader[i].Program;
        matrixID.push_back(glGetUniformLocation(prog, "MVP"));
        viewMatrixID.push_back(glGetUniformLocation(prog, "V"));
        modelMatrixID.push_back(glGetUniformLocation(prog, "M"));
        lightGlobalID.push_back(glGetUniformLocation(prog, "LightPosition_worldspace"));
        lightPowerID.push_back(glGetUniformLocation(prog, "LightPower_obj"));
        lightID.push_back(glGetUniformLocation(prog, "LightPosition_obj"));
        shineID.push_back(glGetUniformLocation(prog, "shine"));
    }
}

void Display::LoadOpenGLObjects() {
    model.reserve(data.size());
    for (std::size_t i = 0; i < data.size(); i++) {
        std::cout << "Loading [" << (i + 1) << "/" << data.size() << "]: "
                  << data[i].objFilePath << std::endl;
        model.emplace_back(data[i].objFilePath);
    }
}

void Display::InitializeMVP() {
    MVP.assign(data.size(), glm::mat4(1.0f));
}

void Display::InitializeSkybox() {
    std::vector<std::string> faces = {
        "skybox/right.jpg",
        "skybox/left.jpg",
        "skybox/top.jpg",
        "skybox/bottom.jpg",
        "skybox/back.jpg",
        "skybox/front.jpg"
    };
    skybox = Skybox(faces);
    skybox.loadCubemap();
    skyboxShader = Shader("skyboxV.vert", "skyboxF.frag");
}

Display::Display(const std::string& path, GLFWwindow* const& _window)
    : FileLoader(path),
      Controls(_window),
      window(_window) {
    if (FileLoader::Load() != 0) {
        std::cerr << "Failed to load scene file: " << path << std::endl;
        std::exit(EXIT_FAILURE);
    }

    InitializeShaders();
    GetUniformLocations();
    LoadOpenGLObjects();
    InitializeMVP();
    InitializeSkybox();
    SetObjectAmout(static_cast<unsigned int>(data.size()));
}

Display::~Display() {
    for (std::size_t i = 0; i < shader.size(); i++) {
        shader[i].Delete();
    }
    skyboxShader.Delete();
}

void Display::RenderScene(bool editHighlight, unsigned int highlightedObject) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    const glm::mat4 viewProjection = projectionMatrix * viewMatrix;

    for (std::size_t j = 0; j < shader.size(); j++) {
        shader[j].Use();
        for (std::size_t i = 0; i < data.size(); i++) {
            if (ObjToProgramID[i] != static_cast<int>(j)) {
                continue;
            }

            if (shineID[j] >= 0) {
                if (editHighlight && highlightedObject == i) {
                    glUniform3f(shineID[j], 0.5f, 0.5f, 0.5f);
                } else {
                    glUniform3f(shineID[j], 0.0f, 0.0f, 0.0f);
                }
            }

            if (lightGlobalID[j] >= 0) {
                glUniform3f(lightGlobalID[j], lightGlobalPos.x, lightGlobalPos.y, lightGlobalPos.z);
            }
            if (lightID[j] >= 0) {
                glUniform3f(lightID[j], data[i].lightPos.x, data[i].lightPos.y, data[i].lightPos.z);
            }
            if (lightPowerID[j] >= 0) {
                glUniform1f(lightPowerID[j], data[i].lightPower);
            }
            if (viewMatrixID[j] >= 0) {
                glUniformMatrix4fv(viewMatrixID[j], 1, GL_FALSE, &viewMatrix[0][0]);
            }

            MVP[i] = viewProjection * data[i].modelMatrix;

            if (matrixID[j] >= 0) {
                glUniformMatrix4fv(matrixID[j], 1, GL_FALSE, &(MVP[i])[0][0]);
            }
            if (modelMatrixID[j] >= 0) {
                glUniformMatrix4fv(modelMatrixID[j], 1, GL_FALSE, &(data[i].modelMatrix)[0][0]);
            }

            model[i].Draw(shader[j]);
        }
    }

    skybox.Draw(skyboxShader, viewMatrix, projectionMatrix);
}

bool Display::Draw() {
    SetDeltaTime();
    ControlInput();

    if (Action == Controls::edit) {
        if (ControlObjects::transformation_t == translation_t) {
            Translate(static_cast<int>(ControlObjects::GetObjectID()), ControlObjects::translation);
        }
        if (ControlObjects::transformation_t == scale_t) {
            Scale(static_cast<int>(ControlObjects::GetObjectID()), ControlObjects::scale);
        }
        if (ControlObjects::transformation_t == rotation_t) {
            Rotate(static_cast<int>(ControlObjects::GetObjectID()), ControlObjects::rotation);
        }
    }

    if (Action == Controls::save) {
        std::cout << "Saved scene\n";
        Save();
    }

    // Skip non-movable ("const") objects when selecting in edit mode
    if (!data.empty()) {
        std::size_t attempts = 0;
        while (data[ControlObjects::GetObjectID()].type == "const" && attempts < data.size()) {
            ControlObjects::NextObject();
            attempts++;
        }
    }

    projectionMatrix = Controls::getProjectionMatrix();
    viewMatrix = Controls::getViewMatrix();

    RenderScene(Action == Controls::edit, ControlObjects::GetObjectID());

    if (Action == Controls::screenshot) {
        std::string filename = "screenshot_" + std::to_string(screenshotCounter++) + ".png";
        if (SaveScreenshot(filename)) {
            std::cout << "Saved screenshot: " << filename << std::endl;
        }
    }

    glfwSwapBuffers(window);
    return false;
}

bool Display::SaveScreenshot(const std::string& outPath) const {
    int fbWidth = 0;
    int fbHeight = 0;
    glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
    if (fbWidth <= 0 || fbHeight <= 0) {
        return false;
    }

    std::vector<unsigned char> pixels(static_cast<std::size_t>(fbWidth) * fbHeight * 3);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadBuffer(GL_BACK);
    glReadPixels(0, 0, fbWidth, fbHeight, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());

    // Flip vertically (OpenGL origin is bottom-left, PNG origin is top-left)
    const std::size_t rowBytes = static_cast<std::size_t>(fbWidth) * 3;
    std::vector<unsigned char> flipped(pixels.size());
    for (int y = 0; y < fbHeight; y++) {
        std::memcpy(flipped.data() + static_cast<std::size_t>(fbHeight - 1 - y) * rowBytes,
                    pixels.data() + static_cast<std::size_t>(y) * rowBytes,
                    rowBytes);
    }

    return save_png(outPath.c_str(), fbWidth, fbHeight, 3, flipped.data(), static_cast<int>(rowBytes));
}

void Display::Save() {
    this->FileLoader::Save();
}

void Display::Translate(int id, double x, double y, double z) {
    data[id].modelMatrix = glm::translate(data[id].modelMatrix, glm::vec3(x, y, z));
}

void Display::Translate(int id, glm::vec3 translation) {
    data[id].modelMatrix = glm::translate(data[id].modelMatrix, translation);
}

void Display::Scale(int id, double x, double y, double z) {
    data[id].modelMatrix = glm::scale(data[id].modelMatrix, glm::vec3(x, y, z));
}

void Display::Scale(int id, glm::vec3 scale) {
    data[id].modelMatrix = glm::scale(data[id].modelMatrix, scale);
}

void Display::Rotate(int id, glm::quat rotation) {
    rotation = glm::normalize(rotation);
    data[id].modelMatrix = data[id].modelMatrix * glm::toMat4(rotation);
}

void Display::Rotate(int id, double yaw, double pitch, double roll) {
    double c1 = std::cos(yaw / 2.0);
    double c2 = std::cos(pitch / 2.0);
    double c3 = std::cos(roll / 2.0);
    double s1 = std::sin(yaw / 2.0);
    double s2 = std::sin(pitch / 2.0);
    double s3 = std::sin(roll / 2.0);

    glm::quat rotation;
    rotation.w = static_cast<float>(c1 * c2 * c3 - s1 * s2 * s3);
    rotation.x = static_cast<float>(s1 * s2 * c3 + c1 * c2 * s3);
    rotation.y = static_cast<float>(s1 * c2 * c3 + c1 * s2 * s3);
    rotation.z = static_cast<float>(c1 * s2 * c3 - s1 * c2 * s3);
    Rotate(id, rotation);
}

void Display::Rotate(int id, glm::vec3 rotation) {
    Rotate(id, rotation.x, rotation.y, rotation.z);
}
