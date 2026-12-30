#pragma once

#include <string>
#include <vector>

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <assimp/scene.h>

#include "Mesh.h"

class Model {
public:
    explicit Model(const std::string& path);
    void Draw(const Shader& shader) const;

private:
    std::vector<Mesh> meshes;
    std::string directory;
    std::vector<Texture> textures_loaded;

    void loadModel(const std::string& path);
    void processNode(aiNode* node, const aiScene* scene);
    Mesh processMesh(aiMesh* mesh, const aiScene* scene);
    std::vector<Texture> loadMaterialTextures(aiMaterial* mat, aiTextureType type, const std::string& typeName);
};

GLuint TextureFromFile(const char* path, const std::string& directory);
GLuint TextureFromSolidColor(unsigned char r, unsigned char g, unsigned char b);
