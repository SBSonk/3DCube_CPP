#pragma once

#include "defs.h"
#include <array>
#include <cassert>
#include <unordered_map>

class IComponentArray
{
    public:
        virtual ~IComponentArray() = default;
        virtual void EntityDestroyed(Entity entity) = 0;
};

// so apparently you shouldnt separate template classes into a .cpp and .h file

template <typename T>
class ComponentArray : public IComponentArray
{
    public:
        void InsertData(Entity entity, T component)
        {
            assert(entityToIndexMap.find(entity) == entityToIndexMap.end() && "[ERROR] Component added to same entity more than once.");

            size_t newIndex = size;
            entityToIndexMap[entity] = newIndex;
            indexToEntityMap[newIndex] = entity;
            componentArray[newIndex] = component;
            size++;
        }

        void RemoveData(Entity entity)
        {
            assert(entityToIndexMap.find(entity) != entityToIndexMap.end() && "[ERROR] Removing non-existent component.");

            // move element to end of component array to maintain density
            size_t removedEntityIndex = entityToIndexMap[entity];
            size_t indexOfLastElement = size - 1;
            componentArray[removedEntityIndex] = componentArray[indexOfLastElement];

            Entity entityOfLastElement = indexToEntityMap[indexOfLastElement];
            entityToIndexMap[entityOfLastElement] = removedEntityIndex;
            indexToEntityMap[removedEntityIndex] = entityOfLastElement;

            // clear last element along with the entity
            entityToIndexMap.erase(entity);
            indexToEntityMap.erase(indexOfLastElement);

            size--;
        }

        T &GetData(Entity entity)
        {
            assert(entityToIndexMap.find(entity) != entityToIndexMap.end() && "[ERROR] Removing non-existent component.");

            return componentArray[entityToIndexMap[entity]];
        }

        bool HasData(Entity entity) 
        {
            return entityToIndexMap.find(entity) != entityToIndexMap.end();
        }

        void EntityDestroyed(Entity entity) override
        {
            if (entityToIndexMap.find(entity) != entityToIndexMap.end()) RemoveData(entity);
        }

    private:
        std::array<T, MAX_ENTITIES> componentArray;

        std::unordered_map<Entity, size_t> entityToIndexMap;
        std::unordered_map<size_t, Entity> indexToEntityMap;

        // Total size of valid entries in the array.
        size_t size;
};