#pragma once

#include <vector>

#include <glad/gl.h>

#include "Raw_Obj_Data.h"
#include "Shader.h"

class ShaderLoader {
private:
    bool IsNewShader(std::size_t objID, const std::vector<RawObjData>& data) const;
    int GetSimilarShaders(std::size_t objID,
                          const std::vector<RawObjData>& data,
                          const std::vector<int>& ObjToProgramID) const;

protected:
    void LoadShaders(const std::vector<RawObjData>& data,
                     std::vector<int>& ObjToProgramID,
                     std::vector<Shader>& shader);
};
