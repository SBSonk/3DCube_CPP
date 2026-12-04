#pragma once

#include "defs.h"
#include "componentarray.hpp"
#include <unordered_map>
#include <memory>

class ComponentManager
{
    public:
        template <typename T>
        void RegisterComponent()
        {
            const char* typeName = typeid(T).name();

            assert(componentTypes.find(typeName) == componentTypes.end() && "[ERROR] Registering component type more than once.");

            componentTypes.insert({typeName, nextComponentType});
            componentArrays.insert({typeName, std::make_shared<ComponentArray<T>>()});

            nextComponentType++; // iterate for next time we register a component
        }

        template <typename T>
        ComponentType GetComponentType()
        {
            const char* typeName = typeid(T).name();

            assert(componentTypes.find(typeName) != componentTypes.end() && "[ERROR] Component not registered before use.");

            return componentTypes[typeName];
        }

        template <typename T>
        void AddComponent(Entity entity, T component)
        {
            GetComponentArray<T>()->InsertData(entity, component);
        }

        template <typename T>
        void RemoveComponent(Entity entity)
        {
            GetComponentArray<T>()->RemoveData(entity);
        }

        template <typename T>
        T &GetComponent(Entity entity)
        {
            return GetComponentArray<T>()->GetData(entity);     
        }

        template <typename T>
        bool HasComponent(Entity entity)
        {
            return GetComponentArray<T>()->HasData(entity);
        }

        void EntityDestroyed(Entity entity)
        {
            for (auto const &pair : componentArrays)
            {
                auto const &component = pair.second;

                component->EntityDestroyed(entity);
            }
        }
    private:
        std::unordered_map<const char*, ComponentType> componentTypes{};

        std::unordered_map<const char*, std::shared_ptr<IComponentArray>> componentArrays{};

        ComponentType nextComponentType{}; // index of next component type to add for the componentTypes

        template <typename T>
        std::shared_ptr<ComponentArray<T>> GetComponentArray()
        {
            const char* typeName = typeid(T).name();

            assert(componentTypes.find(typeName) != componentTypes.end() && "[ERROR] Component not registered before use.");

            return std::static_pointer_cast<ComponentArray<T>>(componentArrays[typeName]);
        }

};