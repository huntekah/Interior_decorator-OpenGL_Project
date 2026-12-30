#include "Raw_Obj_Data.h"

#include <utility>

RawObjData::RawObjData(std::string objFilePath_,
                       std::string type_,
                       std::string fragmentShaderPath_,
                       std::string vertexShaderPath_,
                       int id_,
                       glm::mat4 modelMatrix_,
                       glm::vec3 lightPos_,
                       float lightPower_)
    : id(id_),
      modelMatrix(modelMatrix_),
      objFilePath(std::move(objFilePath_)),
      type(std::move(type_)),
      fragmentShaderPath(std::move(fragmentShaderPath_)),
      vertexShaderPath(std::move(vertexShaderPath_)),
      lightPos(lightPos_),
      lightPower(lightPower_) {}

std::ostream& operator<<(std::ostream& screen, const RawObjData& Obj) {
    screen << "Object: \t\t" << Obj.objFilePath << "\n";
    screen << "Model Matrix:\t\t" << Obj.modelMatrix[0][0] << "\t" << Obj.modelMatrix[0][1] << "\t"
           << Obj.modelMatrix[0][2] << "\t" << Obj.modelMatrix[0][3] << "\n";
    screen << "\t\t\t\t" << Obj.modelMatrix[1][0] << "\t" << Obj.modelMatrix[1][1] << "\t"
           << Obj.modelMatrix[1][2] << "\t" << Obj.modelMatrix[1][3] << "\n";
    screen << "\t\t\t\t" << Obj.modelMatrix[2][0] << "\t" << Obj.modelMatrix[2][1] << "\t"
           << Obj.modelMatrix[2][2] << "\t" << Obj.modelMatrix[2][3] << "\n";
    screen << "\t\t\t\t" << Obj.modelMatrix[3][0] << "\t" << Obj.modelMatrix[3][1] << "\t"
           << Obj.modelMatrix[3][2] << "\t" << Obj.modelMatrix[3][3] << "\n";
    screen << "type:\t\t" << Obj.type << "\n";
    screen << "fragmentShaderPath:\t" << Obj.fragmentShaderPath << "\n";
    screen << "vertexShaderPath:\t" << Obj.vertexShaderPath << "\n";
    screen << "LightPos.x:\t" << Obj.lightPos.x << "\n";
    screen << "LightPos.y:\t" << Obj.lightPos.y << "\n";
    screen << "LightPos.z:\t" << Obj.lightPos.z << "\n";
    screen << "LightPower:\t" << Obj.lightPower << "\n";
    return screen;
}
