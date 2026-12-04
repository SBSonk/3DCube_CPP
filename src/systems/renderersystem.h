#pragma once

#include "../core/ecs.hpp"
#include "../core/defs.h"
#include "../core/components.h"
#include "../core/systemmanager.hpp"
#include <vector>

#define MATERIALS_PATH "assets/materials/"

const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;

#pragma region Camera Settings

const float FOV_VERTICAL = glm::radians(60.f);
const float ASPECT_RATIO = float(WINDOW_WIDTH) / float(WINDOW_HEIGHT);
const float NEAR_CLIP_PLANE = 0.1f;
const float FAR_CLIP_PLANE = 100.f;

#pragma endregion

namespace Rendering
{
    struct MeshDefinition
    {
        std::vector<GLfloat> vertices;
        std::vector<GLuint> triangles;
    };
}

class RendererSystem : public System
{
    public:
        bool CompileShaders(RenderCtx *rCtx);
        void Render(const EngineCtx *eCtx, const RenderCtx *rCtx);

        static void RegisterMeshDefinitionToMesh(CO::Mesh &mesh, const Rendering::MeshDefinition meshDefinition);

        void Initialize() override;
};