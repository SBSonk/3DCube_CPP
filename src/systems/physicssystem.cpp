#include "physicssystem.h"

#include "../core/components.h"
#include "../core/ecs.hpp"
#include "../core/defs.h"

#include "../helper/overlap.hpp"

extern ECS ecs;

void PhysicsSystem::Initialize()
{
    Signature signature;

    signature.set(ecs.GetComponentType<CO::Transform>());
    signature.set(ecs.GetComponentType<CO::Collider>());
    signature.set(ecs.GetComponentType<CO::PhysicsBody>());

    ecs.SetSystemSignature<PhysicsSystem>(signature);
}
void PhysicsSystem::FixedUpdate(const EngineCtx *eCtx)
{
    EngineCtx *ctx = const_cast<EngineCtx *>(eCtx);

    for (auto const entity : entities)
    {
        auto &transform = ecs.GetComponent<CO::Transform>(entity);
        auto &collider = ecs.GetComponent<CO::Collider>(entity);
        auto &body = ecs.GetComponent<CO::PhysicsBody>(entity);

        if (!body.isKinematic)
        {
            body.velocity += V3_UP * GRAVITY * eCtx->fixed_dt;
            v3 delta = body.velocity * eCtx->fixed_dt;

            for (int axis = 0; axis < 3; ++axis)
            {
                v3 testPos = transform.position;
                testPos[axis] += delta[axis];

                v3 center = testPos + collider.centerOffset;
                int hitCount = (collider.shape == ColliderShape::Box)
                    ? OverlapBox(ctx, entities, entity, center, collider.extents)
                    : OverlapSphere(ctx, entities, entity, center, collider.radius);

                if (hitCount == 0)
                {
                    transform.position[axis] = testPos[axis];
                }
                else
                {
                    body.velocity[axis] = 0.0f;
                }
            }
        }
    }
}