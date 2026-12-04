#pragma once

#include "../core/defs.h"
#include "../core/systemmanager.hpp"

#define GRAVITY -9.8f

class PhysicsSystem : public System
{
    public:
        void FixedUpdate(const EngineCtx *eCtx);

        void Initialize() override;
};