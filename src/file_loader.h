#pragma once

#include <fstream>
#include <string>
#include <vector>

#include "Raw_Obj_Data.h"

class FileLoader {
private:
    std::fstream file;
    std::string resolvedPath;
    int LoadNextObject();
    int SaveObject(std::size_t id);

public:
    std::string DefaultPath;
    std::vector<RawObjData> data;

    explicit FileLoader(std::string path = "");

    /* Load() return values:
        0 - success
       -1 - bad data format
       -2 - file does not exist */
    int Load(const std::string& path);
    int Load();
    int Save(const std::string& path);
    int Save();
    void SetPath(const std::string& path);
    void Clear();
    RawObjData& get(unsigned id);
    ~FileLoader();
};

std::ostream& operator<<(std::ostream& screen, const FileLoader& FileData);
std::istream& operator>>(std::istream& screen, glm::mat4& modelMatrix);
std::ostream& operator<<(std::ostream& screen, const glm::mat4& modelMatrix);
std::istream& operator>>(std::istream& screen, glm::vec3& lightPos);
std::ostream& operator<<(std::ostream& screen, const glm::vec3& lightPos);
