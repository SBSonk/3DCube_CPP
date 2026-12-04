#pragma once

#include "componentmanager.hpp"
#include "entityhandler.h"
#include "systemmanager.hpp"

class ECS
{
    public:
        void Initialize()
        {
            // Create pointers to each manager
            componentManager = std::make_unique<ComponentManager>();
            entityHandler = std::make_unique<EntityHandler>();
            systemManager = std::make_unique<SystemManager>();
        } 

        // Entity methods
        Entity CreateEmptyEntity()
        {
            return entityHandler->CreateEmptyEntity();
        }

        void DestroyEntity(Entity entity)
        {
            entityHandler->DestroyEntity(entity);

            componentManager->EntityDestroyed(entity);

            systemManager->EntityDestroyed(entity);
        }


        // Component methods
        template<typename T>
        void RegisterComponent()
        {
            componentManager->RegisterComponent<T>();
        }

        template<typename T>
        void AddComponent(Entity entity, T component)
        {
            componentManager->AddComponent<T>(entity, component);

            auto signature = entityHandler->GetSignature(entity);
            signature.set(componentManager->GetComponentType<T>(), true);
            entityHandler->SetSignature(entity, signature);

            systemManager->EntitySignatureChanged(entity, signature);
        }

        template<typename T>
        void RemoveComponent(Entity entity)
        {
            componentManager->RemoveComponent<T>(entity);

            auto signature = entityHandler->GetSignature(entity);
            signature.set(componentManager->GetComponentType<T>(), false);
            entityHandler->SetSignature(entity, signature);

            systemManager->EntitySignatureChanged(entity, signature);
        }

        template<typename T>
        T& GetComponent(Entity entity)
        {
            return componentManager->GetComponent<T>(entity);
        }

        template<typename T>
        bool HasComponent(Entity entity)
        {
            return componentManager->HasComponent<T>(entity);
        }

        template<typename T>
        ComponentType GetComponentType()
        {
            return componentManager->GetComponentType<T>();
        }


        // System methods
        template<typename T>
        std::shared_ptr<T> RegisterSystem()
        {
            return systemManager->RegisterSystem<T>();
        }

        template<typename T>
        void SetSystemSignature(Signature signature)
        {
            systemManager->SetSignature<T>(signature);
        }

    private:
        std::unique_ptr<ComponentManager> componentManager;
        std::unique_ptr<EntityHandler> entityHandler;
        std::unique_ptr<SystemManager> systemManager;
};