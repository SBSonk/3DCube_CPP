#pragma once

#include "mesh.h"
#include "glm/glm.hpp"
#include "../systems/renderersystem.h"

namespace Rendering::Procedural
{
    MeshDefinition PrimitiveBox(const glm::vec3 size);
    MeshDefinition PrimitivePyramid(const glm::vec3 size);
    MeshDefinition PrimitiveSphere(const unsigned int segments, const unsigned int rings, const float radius);
}