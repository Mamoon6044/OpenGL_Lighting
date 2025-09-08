#include "ShadowRenderer.h"

ShadowRenderer::ShadowRenderer(ShadowShader& shader):shader(shader){

    glm::vec3 pointLightPositions[] = {
        glm::vec3( 0.0f,  1.5f,  0.0f),
        glm::vec3( 0.0f, 1.5f, 10.0f),
        glm::vec3(0.0f,  1.5f, -10.0f),
        glm::vec3( 0.0f,  1.5f, -17.0f)
    };

    createShadowProjMat(1024, 1024);
    shader.start();
    shader.loadFarPlane(25.0);
    glm::vec3 lightPos = pointLightPositions[1];
    shader.loadLightPosition(lightPos);
    shadowTransforms.push_back(shadowProj * glm::lookAt(lightPos, lightPos + glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, -1.0f, 0.0f)));
    shadowTransforms.push_back(shadowProj * glm::lookAt(lightPos, lightPos + glm::vec3(-1.0f, 0.0f, 0.0f), glm::vec3(0.0f, -1.0f, 0.0f)));
    shadowTransforms.push_back(shadowProj * glm::lookAt(lightPos, lightPos + glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f)));
    shadowTransforms.push_back(shadowProj * glm::lookAt(lightPos, lightPos + glm::vec3(0.0f, -1.0f, 0.0f), glm::vec3(0.0f, 0.0f, -1.0f)));
    shadowTransforms.push_back(shadowProj * glm::lookAt(lightPos, lightPos + glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(0.0f, -1.0f, 0.0f)));
    shadowTransforms.push_back(shadowProj * glm::lookAt(lightPos, lightPos + glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.0f, -1.0f, 0.0f)));
    for(int j=0; j<6; ++j){
        shader.loadShadowMatrices(j, shadowTransforms[j]);
    }
        
    shader.stop();
}

void ShadowRenderer::prepare(Loader& loader){
    glViewport(0,0, SHADOW_WIDTH, SHADOW_HEIGHT);
    
    unsigned int depthMapFBO = loader.loadDepthFBO(SHADOW_WIDTH, SHADOW_HEIGHT);
    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
    glClear(GL_DEPTH_BUFFER_BIT);
}

void ShadowRenderer::render(std::unordered_map<TexturedModel*, std::vector<Entity*>>& entities){

    for(const auto& pair : entities) {
        TexturedModel* modelP = pair.first;
        TexturedModel& model = *modelP;
        RawModel rawModel = model.getRawModel();
        glBindVertexArray(rawModel.getVAOId());
        glEnableVertexAttribArray(0);
        const std::vector<Entity*>& batch = pair.second;
        for(Entity* entityP : batch) {
            Entity& entity = *entityP;
            glm::mat4 transformationMatrix = maths.createTransformationMatrix(entity.getPosition(), entity.getRotX(), entity.getRotY(), entity.getRotZ(), entity.getScale());
            shader.loadTransformationMatrix(transformationMatrix);
            glDrawElements(GL_TRIANGLES, model.getRawModel().getvertexCount(), GL_UNSIGNED_INT, 0);
        }
        glDisableVertexAttribArray(0);
        glBindVertexArray(0);
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void ShadowRenderer::createShadowProjMat(int SHADOW_WIDTH, int SHADOW_HEIGHT){
    glm::mat4 shadowProj = glm::perspective(glm::radians(90.0f), (float)SHADOW_WIDTH / (float)SHADOW_HEIGHT, near_plane, far_plane);
}