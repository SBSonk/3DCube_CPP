#pragma once

#include "defs.h"
#include <glad/glad.h>

enum class CollisionLayer : uint8_t
{
    Player,
    Enemy,
    Interactable,
    Projectile,
    Environment
};

enum class ColliderShape : uint8_t
{
    Sphere,
    Box
};

namespace CO
{
    struct Transform
    {
        v3 position;
        quat rotation;
        v3 scale;
    };

    struct Mesh
    {
        bool active;
        GLuint vertex_array_id, vertex_buffer, element_buffer, vertex_size;
        
        std::string programID;
    };

    struct Camera
    {
        Entity targetEntity;

        float lerp_speed;
        v3 follow_offset;
    };

    struct Collider
    {
        CollisionLayer layer;
        ColliderShape shape;

        v3 centerOffset;

        // cube shit
        v3 extents;

        // sphere shit
        float radius;
    };

    struct PhysicsBody
    {
        bool isKinematic;
        v3 velocity;
    };
}