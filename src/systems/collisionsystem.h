#pragma once

#include "../core/defs.h"
#include "../core/systemmanager.hpp"
#include "../core/components.h"
#include <array>
#include <cstddef>

// port of my unity collision handler
class CollisionHandlerSystem : public System
{
    public:
        void FixedUpdate(const EngineCtx *eCtx);

        void Initialize() override;

        template <std::size_t N>
        inline int OverlapBoxNonAlloc(std::array<Entity, N> &results, v3 position, v3 extents)
        {
            for (auto &e : entities)
            {
                
            }
        }
};

inline constexpr bool CanCollide(CollisionLayer a, CollisionLayer b)
{
    // Normalize order so (Player, Enemy) and (Enemy, Player) hit the same branch
    if (static_cast<uint8_t>(a) > static_cast<uint8_t>(b))
    {
        const CollisionLayer tmp = a;
        a = b;
        b = tmp;
    }

    switch (a)
    {
        case CollisionLayer::Player:
            return  b == CollisionLayer::Enemy ||
                    b == CollisionLayer::Interactable ||
                    b == CollisionLayer::Environment;

        case CollisionLayer::Enemy:
            return  b == CollisionLayer::Player ||
                    b == CollisionLayer::Environment ||
                    b == CollisionLayer::Projectile;

        case CollisionLayer::Interactable:
            return  b == CollisionLayer::Player;

        case CollisionLayer::Projectile:
            return  b == CollisionLayer::Enemy ||
                    b == CollisionLayer::Environment;

        case CollisionLayer::Environment:
            return  b != CollisionLayer::Environment;
    }

    return false;
}

// Helper func that picks collision type based on colliders
bool EvaluateCollision(const CO::Transform &ta, const CO::Transform &tb, const CO::Collider &ca, const CO::Collider &cb);

void InitializeColliderToEntity(const Entity &entity, const v3 centerOffset, const v3 extents);
void InitializeColliderToEntity(const Entity &entity, const v3 centerOffset, const float radius);