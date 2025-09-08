#include "ShadowShader.h"
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

ShadowShader::ShadowShader() 
    : ShaderProgram("res/ShadowVS.txt", "res/ShadowFS.txt", "res/ShadowGS.txt") {
        ShaderProgram::start();
        getAllUniformLocations();
        ShaderProgram::stop();
    };

void ShadowShader::getAllUniformLocations() {

    location_modelMatrix = getUniformLocation("modelMatrix");
    location_farPlane = getUniformLocation("farPlane");
    location_lightPosition = getUniformLocation("lightPos");
    for(int i=0; i<6; ++i){
        std::string idx = std::to_string(i);
        location_shadowMatrices[i] = getUniformLocation(("shadowMatrices[" + idx + "]").c_str());
    }
}

void ShadowShader::loadTransformationMatrix(glm::mat4 matrix) {
    ShaderProgram::loadMatrix(location_modelMatrix, matrix);
}

void ShadowShader::loadFarPlane(float far_plane){
    ShaderProgram::loadFloat(location_farPlane, far_plane);
}

void ShadowShader::loadLightPosition(glm::vec3 position){
    ShaderProgram::loadVector(location_lightPosition, position);
}

void ShadowShader::loadShadowMatrices(int index, glm::mat4 shadowMat){
    ShaderProgram::loadMatrix(location_shadowMatrices[index], shadowMat);
}