#include <iostream>
#include <string>

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "Display.h"

namespace {

void framebufferSizeCallback(GLFWwindow*, int width, int height) {
    glViewport(0, 0, width, height);
}

void printControls() {
    std::cout << "\n=== Interior Decorator Controls ===\n"
              << "  Arrow keys + Mouse      : Move & look around\n"
              << "  E                       : Enter edit mode\n"
              << "  S                       : Save scene (outside edit mode)\n"
              << "  F12                     : Save screenshot PNG\n"
              << "  ESC                     : Exit edit mode / Exit app\n"
              << "  [Edit Mode] 1 / 2       : Select previous / next object\n"
              << "  [Edit Mode] E / D / C   : Translate / Scale / Rotate\n"
              << "  [Edit Mode] Q/W A/S Z/X : Transform along X / Y / Z\n"
              << "  [Edit Mode] - / =       : Slower / faster transform\n"
              << "===================================\n\n";
}

} // namespace

int main(int argc, char* argv[]) {
    const int width = 1280;
    const int height = 720;
    const std::string scenePath = (argc > 1) ? argv[1] : "tower_house_opt.txt";

    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_SAMPLES, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(width, height, "Interior Decorator", nullptr, nullptr);
    if (window == nullptr) {
        std::cerr << "Failed to open GLFW window (OpenGL 3.3 Core required).\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

    if (!gladLoadGL(glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    int fbWidth = 0;
    int fbHeight = 0;
    glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
    glViewport(0, 0, fbWidth, fbHeight);

    glfwSetInputMode(window, GLFW_STICKY_KEYS, GL_TRUE);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwPollEvents();
    glfwSetCursorPos(window, width / 2.0, height / 2.0);

    glClearColor(0.0f, 0.0f, 0.4f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_CULL_FACE);

    Display scene(scenePath, window);
    printControls();

    while (scene.Action != Controls::escape && glfwWindowShouldClose(window) == 0) {
        scene.Draw();
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
