#include "physicssystem.h"

#include "../core/components.h"
#include "../core/ecs.hpp"
#include "../core/defs.h"

extern ECS ecs;

void PhysicsSystem::Initialize()
{
    Signature signature;

    signature.set(ecs.GetComponentType<CO::Transform>());
    signature.set(ecs.GetComponentType<CO::PhysicsBody>());

    ecs.SetSystemSignature<PhysicsSystem>(signature);
}

void PhysicsSystem::FixedUpdate(const EngineCtx *eCtx)
{
    for (auto const entity : entities)
    {
        auto &transform = ecs.GetComponent<CO::Transform>(entity);
        auto &body = ecs.GetComponent<CO::PhysicsBody>(entity);

        if (true) // TODO: ground check
        {
            body.velocity += V3_UP * GRAVITY * eCtx->fixed_dt;
        }

        if (ecs.HasComponent<CO::Collider>(entity))
        {
            printf("do physics");
        }

        // displace
        transform.position += body.velocity * eCtx->fixed_dt;
    }
}