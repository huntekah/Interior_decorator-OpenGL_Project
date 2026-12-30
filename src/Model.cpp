#include "Model.h"

#include <algorithm>
#include <filesystem>
#include <iostream>

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>

#include "PathUtils.h"
#include "img_load.h"

Model::Model(const std::string& path) {
    this->loadModel(path);
}

void Model::Draw(const Shader& shader) const {
    for (std::size_t i = 0; i < this->meshes.size(); i++) {
        this->meshes[i].Draw(shader);
    }
}

void Model::loadModel(const std::string& path) {
    const std::string resolvedPath = PathUtils::resolveResourcePath(path, "assets");

    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(
        resolvedPath,
        aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenSmoothNormals
    );

    if (!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode) {
        std::cerr << "ERROR::ASSIMP:: " << importer.GetErrorString()
                  << " (path: " << resolvedPath << ")" << std::endl;
        return;
    }

    this->directory = std::filesystem::path(resolvedPath).parent_path().string();
    this->processNode(scene->mRootNode, scene);
}

void Model::processNode(aiNode* node, const aiScene* scene) {
    for (unsigned int i = 0; i < node->mNumMeshes; i++) {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        this->meshes.push_back(this->processMesh(mesh, scene));
    }
    for (unsigned int i = 0; i < node->mNumChildren; i++) {
        this->processNode(node->mChildren[i], scene);
    }
}

Mesh Model::processMesh(aiMesh* mesh, const aiScene* scene) {
    std::vector<Vertex> vertices;
    std::vector<GLuint> indices;
    std::vector<Texture> textures;

    vertices.reserve(mesh->mNumVertices);
    for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
        Vertex vertex;
        vertex.Position = glm::vec3(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z);
        if (mesh->HasNormals()) {
            vertex.Normal = glm::vec3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);
        } else {
            vertex.Normal = glm::vec3(0.0f, 1.0f, 0.0f);
        }
        if (mesh->mTextureCoords[0]) {
            vertex.TexCoords = glm::vec2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);
        } else {
            vertex.TexCoords = glm::vec2(0.0f, 0.0f);
        }
        vertices.push_back(vertex);
    }

    for (unsigned int i = 0; i < mesh->mNumFaces; i++) {
        const aiFace& face = mesh->mFaces[i];
        for (unsigned int j = 0; j < face.mNumIndices; j++) {
            indices.push_back(face.mIndices[j]);
        }
    }

    if (mesh->mMaterialIndex < scene->mNumMaterials) {
        aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];

        std::vector<Texture> diffuseMaps =
            this->loadMaterialTextures(material, aiTextureType_DIFFUSE, "texture_diffuse");
        if (diffuseMaps.empty()) {
            aiColor3D kd(0.75f, 0.75f, 0.75f);
            material->Get(AI_MATKEY_COLOR_DIFFUSE, kd);
            auto toByte = [](float v) {
                return static_cast<unsigned char>(std::clamp(v, 0.0f, 1.0f) * 255.0f);
            };
            Texture fallback;
            fallback.id = TextureFromSolidColor(toByte(kd.r), toByte(kd.g), toByte(kd.b));
            fallback.type = "texture_diffuse";
            diffuseMaps.push_back(fallback);
        }
        textures.insert(textures.end(), diffuseMaps.begin(), diffuseMaps.end());

        std::vector<Texture> specularMaps =
            this->loadMaterialTextures(material, aiTextureType_SPECULAR, "texture_specular");
        textures.insert(textures.end(), specularMaps.begin(), specularMaps.end());

        std::vector<Texture> reflectionMaps =
            this->loadMaterialTextures(material, aiTextureType_AMBIENT, "texture_reflection");
        textures.insert(textures.end(), reflectionMaps.begin(), reflectionMaps.end());
    }

    return Mesh(std::move(vertices), std::move(indices), std::move(textures));
}

std::vector<Texture> Model::loadMaterialTextures(aiMaterial* mat,
                                                 aiTextureType type,
                                                 const std::string& typeName) {
    std::vector<Texture> textures;
    for (unsigned int i = 0; i < mat->GetTextureCount(type); i++) {
        aiString str;
        mat->GetTexture(type, i, &str);
        bool skip = false;
        for (std::size_t j = 0; j < textures_loaded.size(); j++) {
            if (textures_loaded[j].path == str) {
                textures.push_back(textures_loaded[j]);
                skip = true;
                break;
            }
        }
        if (!skip) {
            GLuint texId = TextureFromFile(str.C_Str(), this->directory);
            if (texId != 0) {
                Texture texture;
                texture.id = texId;
                texture.type = typeName;
                texture.path = str;
                textures.push_back(texture);
                this->textures_loaded.push_back(texture);
            }
        }
    }
    return textures;
}

GLuint TextureFromSolidColor(unsigned char r, unsigned char g, unsigned char b) {
    GLuint textureID = 0;
    glGenTextures(1, &textureID);
    unsigned char pixel[3] = {r, g, b};
    glBindTexture(GL_TEXTURE_2D, textureID);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 1, 1, 0, GL_RGB, GL_UNSIGNED_BYTE, pixel);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glBindTexture(GL_TEXTURE_2D, 0);
    return textureID;
}

GLuint TextureFromFile(const char* path, const std::string& directory) {
    const std::string normalizedRel = PathUtils::normalizePath(path);
    const std::string candidate = directory.empty() ? normalizedRel : (directory + "/" + normalizedRel);
    const std::string filename = PathUtils::resolveCaseInsensitive(candidate);

    int width = 0;
    int height = 0;
    unsigned char* image = load_img(filename.c_str(), &width, &height, nullptr, 3);
    if (!image) {
        std::cerr << "WARNING::TEXTURE::FAILED_TO_LOAD: " << filename << std::endl;
        return 0;
    }

    GLuint textureID = 0;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, image);
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);
    free_img(image);
    return textureID;
}
