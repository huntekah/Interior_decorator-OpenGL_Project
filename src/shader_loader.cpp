#include "shader_loader.h"

void ShaderLoader::LoadShaders(const std::vector<RawObjData>& data,
                               std::vector<int>& ObjToProgramID,
                               std::vector<Shader>& shader) {
    for (std::size_t i = 0; i < data.size(); i++) {
        if (IsNewShader(i, data)) {
            shader.emplace_back(data[i].vertexShaderPath.c_str(), data[i].fragmentShaderPath.c_str());
            ObjToProgramID.push_back(static_cast<int>(shader.size() - 1));
        } else {
            ObjToProgramID.push_back(GetSimilarShaders(i, data, ObjToProgramID));
        }
    }
}

bool ShaderLoader::IsNewShader(std::size_t objID, const std::vector<RawObjData>& data) const {
    for (std::size_t i = 0; i < objID; i++) {
        if (data[i].fragmentShaderPath == data[objID].fragmentShaderPath &&
            data[i].vertexShaderPath == data[objID].vertexShaderPath) {
            return false;
        }
    }
    return true;
}

int ShaderLoader::GetSimilarShaders(std::size_t objID,
                                    const std::vector<RawObjData>& data,
                                    const std::vector<int>& ObjToProgramID) const {
    for (std::size_t i = 0; i < objID; i++) {
        if (data[i].fragmentShaderPath == data[objID].fragmentShaderPath &&
            data[i].vertexShaderPath == data[objID].vertexShaderPath) {
            return ObjToProgramID[i];
        }
    }
    return -1;
}
