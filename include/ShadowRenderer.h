#pragma once
#include "ShadowShader.h"
#include "Loader.h"
#include "Maths.h"
//#include "Entity.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class ShadowRenderer{

    public:

        ShadowRenderer(ShadowShader& shader);

        void prepare( Loader& loader);
        void render(std::unordered_map<TexturedModel*, std::vector<Entity*>>& entities);

    private:

        float near_plane = 1.0f;
        float far_plane = 25.0f;
        int SHADOW_WIDTH = 1024;
        int SHADOW_HEIGHT = 1024;
        Maths maths;
        ShadowShader& shader;
        glm::mat4 shadowProj;
        std::vector<glm::mat4> shadowTransforms;
        void createShadowProjMat(int shadowWidth, int shadowHeight);
};