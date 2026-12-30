#include "Timer.h"

#include <algorithm>
#include <GLFW/glfw3.h>

void Time::InitializeTime() {
    lastTime = glfwGetTime();
    deltaTime = 0.0;
}

double Time::SetDeltaTime() {
    double now = glfwGetTime();
    deltaTime = std::clamp(now - lastTime, 0.0, 0.1);
    lastTime = now;
    return deltaTime;
}

Time::Time() {
    InitializeTime();
}

unsigned int Time::SetMeasureTempo(double tempo_) {
    tempo.emplace_back(tempo_, glfwGetTime());
    return static_cast<unsigned int>(tempo.size() - 1);
}

bool Time::MeasureTempo(unsigned int id) {
    return (glfwGetTime() - tempo[id].second) > tempo[id].first;
}

void Time::ResetMeasureTempo(unsigned int id) {
    tempo[id].second = glfwGetTime();
}

bool Time::Tempometer(unsigned int id) {
    if ((glfwGetTime() - tempo[id].second) > tempo[id].first) {
        tempo[id].second = glfwGetTime();
        return true;
    }
    return false;
}

double Time::getDeltaTime() {
    return deltaTime;
}
