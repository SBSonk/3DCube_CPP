#include <iostream>
#include <glad/glad.h>
#include <SDL.h>

#include "rendering/procmesh.h"

#include "core/defs.h"
#include "core/input.h"
#include "core/ecs.hpp"
#include "core/components.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <functional>
#include <string>

#pragma region ECS System Includes

#include "systems/renderersystem.h"
#include "systems/collisionsystem.h"
#include "systems/physicssystem.h"

#pragma endregion

EngineCtx eCTX;
RenderCtx rCTX;

bool gameFinished = false;

ECS ecs;

void Update(const EngineCtx *ctx)
{
    // close game
    if (IsButtonPressed(InputButton::KEY_ESCAPE)) gameFinished = true;

    // basic movement
    v3 moveDistance = V3_ZERO;
    int xIn = (IsButtonHeld(InputButton::KEY_A) ? -1.f : 0.f) + (IsButtonHeld(InputButton::KEY_D) ? 1.f : 0.f);
    int yIn = (IsButtonHeld(InputButton::KEY_S) ? -1.f : 0.f) + (IsButtonHeld(InputButton::KEY_W) ? 1.f : 0.f);

    int hIn = (IsButtonHeld(InputButton::KEY_E) ? -1.f : 0.f) + (IsButtonHeld(InputButton::KEY_Q) ? 1.f : 0.f);

    v2 inputVector = v2(-xIn, yIn);

    if (glm::abs(xIn) > 0.1f || glm::abs(yIn) > 0.1f)
        inputVector = glm::normalize(inputVector);

    moveDistance += v3(inputVector.x, hIn, inputVector.y) * 4.f;

    rCTX.cameraPosition += moveDistance * ctx->dt;

    //printf("Position: [%f, %f, %f]\n", cameraPosition.x, cameraPosition.y, cameraPosition.z);
}

void FixedUpdate(const EngineCtx *ctx)
{
    
}

void LateUpdate(const EngineCtx *ctx)
{

}

int main(int argc, char* argv[])
{
    SDL_Window* window = nullptr;

    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        std::cout << "[ERROR] SDL Failed Initiatilization, " << SDL_GetError();
        return -1;
    } 

    // initialize opengl renderer
    {
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
        SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
        SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    }

    window = SDL_CreateWindow("spinning-cubes", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL);

    SDL_GLContext context;
    context = SDL_GL_CreateContext(window);
    SDL_GL_SetSwapInterval(1);

    gladLoadGLLoader(SDL_GL_GetProcAddress);

    printf("SDL Successfully Initialized.\n");

    // update render context
    rCTX.glContext = &context;
    rCTX.window = window;

    rCTX.cameraPosition = v3(0.f, 0.f, -10.f);

    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

    // register core systems

    // init ecs components / systems
    ecs.Initialize();
    eCTX.ecs = &ecs;

    ecs.RegisterComponent<CO::Transform>();
    ecs.RegisterComponent<CO::Mesh>();
    ecs.RegisterComponent<CO::Collider>();
    ecs.RegisterComponent<CO::Camera>();
    ecs.RegisterComponent<CO::PhysicsBody>();

    // register system
    auto renderer = ecs.RegisterSystem<RendererSystem>();
    if (!renderer->CompileShaders(&rCTX))
    {
        printf("[ERROR] Shader compilation failed.");
        return 1;
    }
    renderer->Initialize();

    auto collisionHandler = ecs.RegisterSystem<CollisionHandlerSystem>();
    collisionHandler->Initialize();

    auto physics = ecs.RegisterSystem<PhysicsSystem>();
    physics->Initialize();

    // sample 3 meshes
    Entity a = ecs.CreateEmptyEntity();
    Entity b = ecs.CreateEmptyEntity();
    Entity c = ecs.CreateEmptyEntity();

    ecs.AddComponent(a, CO::Transform{V3_ZERO, Q_IDENTITY, V3_ONE});
    ecs.AddComponent(b, CO::Transform{v3(0.f, 2.f, 0.f), Q_IDENTITY, V3_ONE});
    ecs.AddComponent(c, CO::Transform{v3(0.f, 20.f, 0.f), Q_IDENTITY, V3_ONE});

    InitializeColliderToEntity(a, V3_ZERO, V3_ONE);
    InitializeColliderToEntity(b, V3_ZERO, .5f);
    InitializeColliderToEntity(c, V3_ZERO, .5f);

    CO::PhysicsBody kine = CO::PhysicsBody();
    kine.isKinematic = true;
    ecs.AddComponent(a, kine);
    ecs.AddComponent(b, CO::PhysicsBody());
    ecs.AddComponent(c, CO::PhysicsBody());

    CO::Mesh mesh = {};
    CO::Mesh mesh2 = {};
    CO::Mesh mesh3 = {};
    mesh.active = true;
    mesh2.active = true;
    mesh3.active = true;
    renderer->RegisterMeshDefinitionToMesh(mesh, Rendering::Procedural::PrimitiveBox(V3_ONE));
    renderer->RegisterMeshDefinitionToMesh(mesh2, Rendering::Procedural::PrimitivePyramid(V3_ONE));
    renderer->RegisterMeshDefinitionToMesh(mesh3, Rendering::Procedural::PrimitiveSphere(8, 4, 0.5f));
    ecs.AddComponent(a, mesh);
    ecs.AddComponent(b, mesh2);
    ecs.AddComponent(c, mesh3);

    InitializeInputSystem();

    double currentTime = SDL_GetTicks64() / 1000.0;
    double frameAccumulator = 0.0;

    eCTX.runtime = 0.0;
    eCTX.physicsRuntime = 0.0;
    eCTX.fixed_dt = FIXED_TIME_STEP;

    while(!gameFinished)
    {
        // Get delta and handle fixed dt
        double newCurrentTime = SDL_GetTicks64() / 1000.f;
        eCTX.dt = newCurrentTime - currentTime;
        currentTime = newCurrentTime;

        frameAccumulator += eCTX.dt;

        //=UPDATE=========================================================
        Update(&eCTX);
        //================================================================

        eCTX.runtime += eCTX.dt;

        // accumulate time between frame and run x amount of physics updates until all accumulated time is out before moving on
        while (frameAccumulator >= FIXED_TIME_STEP)
        {
            // FIXED UPDATE     ==========================================
            FixedUpdate(&eCTX);
            collisionHandler->FixedUpdate(&eCTX);
            physics->FixedUpdate(&eCTX);
            //============================================================

            eCTX.physicsRuntime += FIXED_TIME_STEP;
            frameAccumulator -= FIXED_TIME_STEP;
        }

        //=LATE UPDATE====================================================
        LateUpdate(&eCTX);
        //================================================================

        HandleInputLifetime();

        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT) 
            {
                gameFinished = true;
            } 
            else 
            {
                // poll regular input
                HandleInputEvent(&event);
            }
        }

        renderer->Render(&eCTX, &rCTX);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}