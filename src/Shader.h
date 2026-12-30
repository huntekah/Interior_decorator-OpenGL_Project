#pragma once

#include <string>

#include <glad/gl.h>

class Shader {
public:
    GLuint Program = 0;

    Shader() = default;
    Shader(const char* vertexPath, const char* fragmentPath);
    void Use() const;
    ~Shader() = default;
    void Delete();
};
