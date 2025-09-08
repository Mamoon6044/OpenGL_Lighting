#pragma once
#include "StaticShader.h"
#include "ShadowRenderer.h"
#include "Renderer.h"
#include "Camera.h"

class MasterRenderer {

    public:

    MasterRenderer(StaticShader& shader, ShadowShader& sShader, Loader& loader);

    void render(Camera& camera);

    void processEntity(Entity& entity);

    private:

        StaticShader& shader;
        ShadowShader& sShader;
        ShadowRenderer sRenderer;
        Renderer renderer;
        Loader& loader;

        std::unordered_map<TexturedModel*, std::vector<Entity*>> entities;

};