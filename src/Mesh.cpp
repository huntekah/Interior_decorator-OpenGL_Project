#include "Mesh.h"

#include <cstddef>
#include <sstream>
#include <utility>

Mesh::Mesh(std::vector<Vertex> vertices_,
           std::vector<GLuint> indices_,
           std::vector<Texture> textures_)
    : vertices(std::move(vertices_)),
      indices(std::move(indices_)),
      textures(std::move(textures_)) {
    this->setupMesh();
}

void Mesh::Draw(const Shader& shader) const {
    if (indices.empty()) {
        return;
    }

    GLuint diffuseNr = 1;
    GLuint specularNr = 1;
    GLuint reflectionNr = 1;

    for (std::size_t i = 0; i < this->textures.size(); i++) {
        glActiveTexture(GL_TEXTURE0 + static_cast<GLenum>(i));
        std::string number;
        const std::string& name = this->textures[i].type;
        if (name == "texture_diffuse") {
            number = std::to_string(diffuseNr++);
        } else if (name == "texture_specular") {
            number = std::to_string(specularNr++);
        } else if (name == "texture_reflection") {
            number = std::to_string(reflectionNr++);
        }

        GLint loc = glGetUniformLocation(shader.Program, (name + number).c_str());
        if (loc >= 0) {
            glUniform1i(loc, static_cast<GLint>(i));
        }
        glBindTexture(GL_TEXTURE_2D, this->textures[i].id);
    }
    glActiveTexture(GL_TEXTURE0);

    glBindVertexArray(this->VAO);
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(this->indices.size()), GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}

void Mesh::setupMesh() {
    glGenVertexArrays(1, &this->VAO);
    glGenBuffers(1, &this->VBO);
    glGenBuffers(1, &this->EBO);

    glBindVertexArray(this->VAO);

    glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
    if (!this->vertices.empty()) {
        glBufferData(GL_ARRAY_BUFFER,
                     static_cast<GLsizeiptr>(this->vertices.size() * sizeof(Vertex)),
                     this->vertices.data(),
                     GL_STATIC_DRAW);
    }

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, this->EBO);
    if (!this->indices.empty()) {
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                     static_cast<GLsizeiptr>(this->indices.size() * sizeof(GLuint)),
                     this->indices.data(),
                     GL_STATIC_DRAW);
    }

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<GLvoid*>(0));

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          reinterpret_cast<GLvoid*>(offsetof(Vertex, Normal)));

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          reinterpret_cast<GLvoid*>(offsetof(Vertex, TexCoords)));

    glBindVertexArray(0);
}
