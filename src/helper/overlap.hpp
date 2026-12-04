#pragma once

#include "../core/defs.h"
#include "../core/components.h"
#include "../core/ecs.hpp"
#include "../helper/aabb.h"
#include <array>
#include <cstddef>
#include <set>

template <std::size_t N>
inline int OverlapBoxNonAlloc(EngineCtx *eCtx, std::set<Entity> &entities, std::array<Entity, N> &results, Entity source, v3 position, v3 extents)
{
    int count = 0;
    for (auto &e : entities)
    {
        if (e == source) continue;
        if (count >= static_cast<int>(N)) break;

        const auto &et = eCtx->ecs->GetComponent<CO::Transform>(e);
        const auto &ec = eCtx->ecs->GetComponent<CO::Collider>(e);

        v3 colPos = et.position + ec.centerOffset;

        if (ec.shape == ColliderShape::Box)
        {
            if (Collision::BoxToBox(position, extents, colPos, ec.extents)) 
            {
                results[count] = e;
                count++;
            }
        }
        else if (ec.shape == ColliderShape::Sphere)
        {
            if (Collision::BoxToSphere(position, extents, colPos, ec.radius))
            {
                results[count] = e;
                count++;
            }
        }
    }

    return count;
}

template <std::size_t N>
inline int OverlapSphereNonAlloc(EngineCtx *eCtx, std::set<Entity> &entities, std::array<Entity, N> &results, Entity source, v3 position, float radius)
{
    int count = 0;
    for (auto &e : entities)
    {
        if (e == source) continue;
        if (count >= static_cast<int>(N)) break;

        const auto &et = eCtx->ecs->GetComponent<CO::Transform>(e);
        const auto &ec = eCtx->ecs->GetComponent<CO::Collider>(e);

        v3 colPos = et.position + ec.centerOffset;

        if (ec.shape == ColliderShape::Box)
        {
            if (Collision::SphereToBox(position, radius, colPos, ec.extents))
            {
                results[count] = e;
                count++;
            }
        }
        else if (ec.shape == ColliderShape::Sphere)
        {
            if (Collision::SphereToSphere(position, radius, colPos, ec.radius))
            {
                results[count] = e;
                count++;
            }
        }
    }

    return count;
}

inline int OverlapBox(EngineCtx *eCtx, std::set<Entity> &entities, Entity source, v3 position, v3 extents)
{
    int count = 0;
    for (auto &e : entities)
    {
        if (e == source) continue;

        const auto &et = eCtx->ecs->GetComponent<CO::Transform>(e);
        const auto &ec = eCtx->ecs->GetComponent<CO::Collider>(e);

        v3 colPos = et.position + ec.centerOffset;

        if (ec.shape == ColliderShape::Box)
        {
            if (Collision::BoxToBox(position, extents, colPos, ec.extents))
                count++;
        }
        else if (ec.shape == ColliderShape::Sphere)
        {
            if (Collision::BoxToSphere(position, extents, colPos, ec.radius))
                count++;
        }
    }

    return count;
}

inline int OverlapSphere(EngineCtx *eCtx, std::set<Entity> &entities, Entity source, v3 position, float radius)
{
    int count = 0;
    for (auto &e : entities)
    {
        if (e == source) continue;

        const auto &et = eCtx->ecs->GetComponent<CO::Transform>(e);
        const auto &ec = eCtx->ecs->GetComponent<CO::Collider>(e);

        v3 colPos = et.position + ec.centerOffset;

        if (ec.shape == ColliderShape::Box)
        {
            if (Collision::SphereToBox(position, radius, colPos, ec.extents))
                count++;
        }
        else if (ec.shape == ColliderShape::Sphere)
        {
            if (Collision::SphereToSphere(position, radius, colPos, ec.radius))
                count++;
        }
    }

    return count;
}