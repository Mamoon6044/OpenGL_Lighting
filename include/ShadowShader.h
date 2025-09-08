#pragma once
#include "ShaderProgram.h"
#include <iostream>

class ShadowShader : public ShaderProgram {

    public:

        ShadowShader();

        void loadTransformationMatrix(glm::mat4 matrix);
        void loadLightPosition(glm::vec3 position);
        void loadFarPlane(float far_plane);
        void loadShadowMatrices(int index, glm::mat4 shadowMat);
        void getAllUniformLocations() override;
    private:

        int location_modelMatrix;
        int location_lightPosition;
        int location_farPlane;
        int location_shadowMatrices[6];

};