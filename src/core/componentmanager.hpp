#pragma once

#include "defs.h"
#include "componentarray.hpp"
#include <map>
#include <memory>

class ComponentManager
{
    public:
        template <typename T>
        void RegisterComponent()
        {
            const char* typename = typeid(T).name;

            assert(componentTypes.find(typename) == componentTypes.end() && "[ERROR] Registering component type more than once.");

            componentTypes.insert({typename, nextComponentType});
            componentArrays.insert({typename, std::make_shared<ComponentArray<T>>()});

            nextComponentType++; // iterate for next time we register a component
        }

        template <typename T>
        ComponentType GetComponentType()
        {
            const char* typename = typeid(T).name;

            assert(componentTypes.find(typename) == componentTypes.end() && "[ERROR] Component not registered before use.");

            return componentTypes[typename];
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
            const char* typename = typeid(T).name;

            assert(componentTypes.find(typename) != componentTypes.end() && "[ERROR] Component not registered before use.");

            return std::static_pointer_cast<ComponentArray<T>>(componentArray[typename]);
        }

};