#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glad/glad.h>
#include <SDL2/SDL.h>
#include <vector>
#include <map>
#include <bitset>
#include <string>

using v2 = glm::vec2;
using v3 = glm::vec3;
using mat4 = glm::mat4;

using quat = glm::quat;

// ECS
#define MAX_ENTITIES 1000
#define MAX_COMPONENTS 32

using Entity = std::uint32_t;
using ComponentType = std::uint8_t;
using Signature = std::bitset<MAX_COMPONENTS>;

// Vector Helpers
inline const v3 V3_ONE = v3(1.f);
inline const v3 V3_ZERO = v3(0.f);
inline const v3 V3_UP = v3(0.f, 1.f, 0.f);
inline const v3 V3_RIGHT = v3(1.f, 0.f, 0.f);

inline const v2 V2_ONE = v2(1.f);
inline const v2 V2_ZERO = v2(0.f);
inline const v2 V2_UP = v2(0.f, 1.f);
inline const v2 V2_RIGHT = v2(1.f, 0.f);

inline const quat Q_IDENTITY = quat(0.f, 0.f, 0.f, 1.f);

const double FIXED_TIME_STEP = 0.02;

struct ECS; // forward dec

struct EngineCtx
{
    double runtime;
    double physicsRuntime;

    float dt;
    float fixed_dt;

    ECS *ecs;
};

struct RenderCtx
{
    SDL_Window *window;
    SDL_GLContext *glContext;

    std::unordered_map<std::string, GLuint> loadedProgramIDs{};

    v3 cameraPosition;
};