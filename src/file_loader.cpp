#include "file_loader.h"

#include <iostream>
#include <utility>

#include "PathUtils.h"

/* LoadNextObject returns:
    0 = success
    1 = eof(), safely loaded whole file
   -1 = error occurred */
int FileLoader::LoadNextObject() {
    if (!file.is_open()) {
        return -1;
    }

    std::string ObjFilePath;
    std::string type;
    std::string FragmentShaderPath;
    std::string VertexShaderPath;
    glm::mat4 modelMatrix(1.0f);
    glm::vec3 lightPos(0.0f);
    float lightPower = 1.0f;

    if (!(file >> ObjFilePath)) {
        return file.eof() ? 1 : -1;
    }
    file >> type;
    file >> FragmentShaderPath;
    file >> VertexShaderPath;
    file >> modelMatrix;
    file >> lightPos;
    file >> lightPower;

    if (file.fail()) {
        return -1;
    }

    data.emplace_back(
        PathUtils::normalizePath(ObjFilePath),
        type,
        PathUtils::normalizePath(FragmentShaderPath),
        PathUtils::normalizePath(VertexShaderPath),
        static_cast<int>(data.size()),
        modelMatrix,
        lightPos,
        lightPower
    );

    return 0;
}

int FileLoader::SaveObject(std::size_t id) {
    if (!file.is_open() || !file.good()) {
        return -1;
    }

    file << data[id].objFilePath << "\t";
    file << data[id].type << "\t";
    file << data[id].fragmentShaderPath << "\t";
    file << data[id].vertexShaderPath << "\n";
    file << data[id].modelMatrix;
    file << data[id].lightPos;
    file << data[id].lightPower << "\n\n";

    if (!file.good() || file.fail()) {
        return -1;
    }
    return 0;
}

FileLoader::FileLoader(std::string path) : DefaultPath(std::move(path)) {}

int FileLoader::Load(const std::string& path) {
    resolvedPath = PathUtils::resolveResourcePath(path, "assets/scenes");

    std::ifstream DoesFileExist(resolvedPath);
    if (DoesFileExist.fail()) {
        std::cerr << "Scene file not found: " << path << " (tried: " << resolvedPath << ")\n";
        return -2;
    }
    DoesFileExist.close();

    if (this->file.is_open()) {
        this->file.close();
    }
    file.open(resolvedPath, std::fstream::in);

    while (true) {
        int result = LoadNextObject();
        if (result == 1) {
            break;
        }
        if (result == -1) {
            std::cerr << "Error parsing scene file: " << resolvedPath << "\n";
            this->file.close();
            this->file.clear();
            return -1;
        }
    }

    this->file.close();
    this->file.clear();
    return 0;
}

int FileLoader::Load() {
    return Load(DefaultPath);
}

int FileLoader::Save(const std::string& path) {
    const std::string targetPath =
        (path == DefaultPath && !resolvedPath.empty())
            ? resolvedPath
            : PathUtils::resolveResourcePath(path, "assets/scenes");

    if (this->file.is_open()) {
        this->file.close();
    }
    file.open(targetPath, std::fstream::trunc | std::fstream::out);
    if (!file.is_open()) {
        std::cerr << "Impossible to open " << targetPath << " for saving.\n";
        return -1;
    }

    for (std::size_t i = 0; i < data.size(); i++) {
        if (SaveObject(i) == -1) {
            std::cerr << "Error saving object " << i << " to " << targetPath << "\n";
            this->file.close();
            this->file.clear();
            return -1;
        }
    }

    this->file.close();
    this->file.clear();
    return 0;
}

int FileLoader::Save() {
    return Save(DefaultPath);
}

void FileLoader::SetPath(const std::string& path) {
    DefaultPath = path;
}

void FileLoader::Clear() {
    data.clear();
}

RawObjData& FileLoader::get(unsigned id) {
    return data[id];
}

FileLoader::~FileLoader() {
    if (this->file.is_open()) {
        this->file.close();
    }
    data.clear();
}

std::ostream& operator<<(std::ostream& screen, const FileLoader& File) {
    for (std::size_t i = 0; i < File.data.size(); i++) {
        screen << File.data[i] << std::endl;
    }
    return screen;
}

std::istream& operator>>(std::istream& screen, glm::mat4& modelMatrix) {
    screen >> modelMatrix[0][0] >> modelMatrix[0][1] >> modelMatrix[0][2] >> modelMatrix[0][3];
    screen >> modelMatrix[1][0] >> modelMatrix[1][1] >> modelMatrix[1][2] >> modelMatrix[1][3];
    screen >> modelMatrix[2][0] >> modelMatrix[2][1] >> modelMatrix[2][2] >> modelMatrix[2][3];
    screen >> modelMatrix[3][0] >> modelMatrix[3][1] >> modelMatrix[3][2] >> modelMatrix[3][3];
    return screen;
}

std::ostream& operator<<(std::ostream& screen, const glm::mat4& modelMatrix) {
    screen << modelMatrix[0][0] << "\t" << modelMatrix[0][1] << "\t" << modelMatrix[0][2] << "\t" << modelMatrix[0][3] << "\n";
    screen << modelMatrix[1][0] << "\t" << modelMatrix[1][1] << "\t" << modelMatrix[1][2] << "\t" << modelMatrix[1][3] << "\n";
    screen << modelMatrix[2][0] << "\t" << modelMatrix[2][1] << "\t" << modelMatrix[2][2] << "\t" << modelMatrix[2][3] << "\n";
    screen << modelMatrix[3][0] << "\t" << modelMatrix[3][1] << "\t" << modelMatrix[3][2] << "\t" << modelMatrix[3][3] << "\n";
    return screen;
}

std::istream& operator>>(std::istream& screen, glm::vec3& lightPos) {
    screen >> lightPos.x >> lightPos.y >> lightPos.z;
    return screen;
}

std::ostream& operator<<(std::ostream& screen, const glm::vec3& lightPos) {
    screen << lightPos.x << "\t" << lightPos.y << "\t" << lightPos.z << "\n";
    return screen;
}
