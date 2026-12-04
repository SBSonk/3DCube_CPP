#include "collisionsystem.h"

#include "../core/ecs.hpp"
#include "../core/defs.h"
#include "../core/components.h"
#include "../helper/aabb.h"

#include <glm/glm.hpp>

extern ECS ecs;

void CollisionHandlerSystem::Initialize()
{
    Signature signature;

    signature.set(ecs.GetComponentType<CO::Transform>());
    signature.set(ecs.GetComponentType<CO::Collider>());

    ecs.SetSystemSignature<CollisionHandlerSystem>(signature);
}

void CollisionHandlerSystem::FixedUpdate(const EngineCtx *eCtx)
{
    for (auto const entityA : entities)
    {
        auto &transformA = ecs.GetComponent<CO::Transform>(entityA);
        auto &colliderA = ecs.GetComponent<CO::Collider>(entityA);

        // reverse iterate to get next entity
        for (auto it = entities.rbegin(); it != entities.rend(); ++it) // til u should use ++it instead of it++ as it can create a temp copy
        {
            Entity entityB = *it;
            auto &transformB = ecs.GetComponent<CO::Transform>(entityB);
            auto &colliderB = ecs.GetComponent<CO::Collider>(entityB);

            // don't self coll
            if (entityB == entityA) break;

            bool aCollidesB = CanCollide(colliderA.layer, colliderB.layer);
            bool bCollidesA = CanCollide(colliderB.layer, colliderA.layer);

            if (!aCollidesB || !bCollidesA) break;

            // process collision
            if (EvaluateCollision(transformA, transformB, colliderA, colliderB))
            {
                // do collider shit
                printf("coolbeas");
            }
        }
    }
}

bool EvaluateCollision(const CO::Transform &ta, const CO::Transform &tb, const CO::Collider &ca, const CO::Collider &cb)
{
    const v3 posA = ta.position + ca.centerOffset;
    const v3 posB = tb.position + cb.centerOffset;

    if (ca.shape == ColliderShape::Box)
    {
        if (cb.shape == ColliderShape::Box)
            return Collision::BoxToBox(posA, ca.extents, posB, cb.extents);
        else if (cb.shape == ColliderShape::Sphere)
            return Collision::BoxToSphere(posA, ca.extents, posB, cb.radius);
    }

    if (ca.shape == ColliderShape::Sphere)
    {
        if (cb.shape == ColliderShape::Box)
            return Collision::SphereToBox(posA, ca.radius, posB, cb.extents);
        else if (cb.shape == ColliderShape::Sphere)
            return Collision::SphereToSphere(posA, ca.radius, posB, cb.radius);
    }

    return false;
}

void InitializeColliderToEntity(const Entity &entity, const v3 centerOffset, const v3 extents)
{
    auto collider = CO::Collider();
    collider.shape = ColliderShape::Box;
    collider.centerOffset = centerOffset;
    collider.extents = extents;

    ecs.AddComponent(entity, collider);
}

void InitializeColliderToEntity(const Entity &entity, const v3 centerOffset, const float radius)
{
    auto collider = CO::Collider();
    collider.shape = ColliderShape::Sphere;
    collider.centerOffset = centerOffset;
    collider.radius = radius;

    ecs.AddComponent(entity, collider);
}