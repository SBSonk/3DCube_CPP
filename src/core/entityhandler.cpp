#include "entityhandler.h"
#include <cassert>

// Initialize entity queue
EntityHandler::EntityHandler()
{
    for (Entity e = 0; e < MAX_ENTITIES; e++)
    {
        availableEntities.push(e);
    }
}

Entity EntityHandler::CreateEmptyEntity()
{
    assert(activeEntityCount >= MAX_ENTITIES && "[ERROR] Max entities reached.");

    Entity id = availableEntities.front();
    availableEntities.pop();

    activeEntityCount++;

    return id;
}

void EntityHandler::DestroyEntity(Entity entity)
{
    assert(entity < MAX_ENTITIES && "[ERROR] Invalid entity ID.");

    signatures[entity].reset();

    // return entity id to available entities
    availableEntities.push(entity);

    activeEntityCount--;
}

void EntityHandler::SetSignature(Entity entity, Signature signature)
{
    assert(entity < MAX_ENTITIES && "[ERROR] Invalid entity ID.");

    signatures[entity] = signature;
}

Signature EntityHandler::GetSignature(Entity entity)
{
    assert(entity < MAX_ENTITIES && "[ERROR] Invalid entity ID.");

    return signatures[entity];
}