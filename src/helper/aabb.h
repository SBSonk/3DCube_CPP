#pragma once

#include "../core/defs.h"
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

namespace Collision
{
    const inline bool SphereToSphere(v3 posA, float radiusA, v3 posB, float radiusB)
    {
        float dx = posA.x - posB.x;
        float dy = posA.y - posB.y;
        float dz = posA.z - posB.z;
        float radSum = radiusA + radiusB;
        
        return (dx * dx + dy * dy + dz * dz) < (radSum * radSum);
    }

    const inline bool BoxToBox(v3 posA, float radiusA, v3 posB, float radiusB)
    {
        return glm::abs(posA.x - posB.x) < (radiusA + radiusB) &&
                glm::abs(posA.y - posB.y) < (radiusA + radiusB) &&
                glm::abs(posA.z - posB.z) < (radiusA + radiusB);
    }

    const inline bool BoxToBox(v3 posA, v3 halfSizeA, v3 posB, v3 halfSizeB)
    {
        return glm::abs(posA.x - posB.x) < (halfSizeA.x + halfSizeB.x) &&
                glm::abs(posA.y - posB.y) < (halfSizeA.y + halfSizeB.y) &&
                glm::abs(posA.z - posB.z) < (halfSizeA.z + halfSizeB.z);
    }

    const inline bool BoxToSphere(v3 boxPos, float boxRadius, v3 spherePos, float sphereRadius)
    {
        float closestX = glm::clamp(spherePos.x, boxPos.x - boxRadius, boxPos.x + boxRadius);
        float closestY = glm::clamp(spherePos.y, boxPos.y - boxRadius, boxPos.y + boxRadius);
        float closestZ = glm::clamp(spherePos.z, boxPos.z - boxRadius, boxPos.z + boxRadius);

        float dx = spherePos.x - closestX;
        float dy = spherePos.y - closestY;
        float dz = spherePos.z - closestZ;

        return (dx * dx + dy * dy + dz * dz) < (sphereRadius * sphereRadius);
    }

    const inline bool BoxToSphere(v3 boxPos, v3 boxHalfSize, v3 spherePos, float sphereRadius)
    {
        float closestX = glm::clamp(spherePos.x, boxPos.x - boxHalfSize.x, boxPos.x + boxHalfSize.x);
        float closestY = glm::clamp(spherePos.y, boxPos.y - boxHalfSize.y, boxPos.y + boxHalfSize.y);
        float closestZ = glm::clamp(spherePos.z, boxPos.z - boxHalfSize.z, boxPos.z + boxHalfSize.z);

        float dx = spherePos.x - closestX;
        float dy = spherePos.y - closestY;
        float dz = spherePos.z - closestZ;

        return (dx * dx + dy * dy + dz * dz) < (sphereRadius * sphereRadius);
    }

    const inline bool SphereToBox(v3 spherePos, float sphereRadius, v3 boxPos, v3 boxHalfSize)
    {
        return BoxToSphere(boxPos, boxHalfSize, spherePos, sphereRadius);
    }
}