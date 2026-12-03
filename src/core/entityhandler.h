#include "defs.h"
#include <array>
#include <queue>
#include <bitset>

using Signature = std::bitset<MAX_COMPONENTS>;

// ref: https://austinmorlan.com/posts/entity_component_system/

class EntityHandler
{
    public:
        EntityHandler();

        Entity CreateEmptyEntity();
        void DestroyEntity(Entity entity);
        
        void SetSignature(Entity entity, Signature signature);
        Signature GetSignature(Entity entity);

        template <typename T>
        bool Has();
    private:
        std::queue<Entity> availableEntities{};
        std::array<Signature, MAX_ENTITIES> signatures{};

        uint32_t activeEntityCount;
};