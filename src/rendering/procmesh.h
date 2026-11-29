#pragma once

#include "mesh.h"
#include "glm/glm.hpp"

namespace Rendering::Procedural
{
    Mesh PrimitiveBox(const glm::vec3 size);
    Mesh PrimitivePyramid(const glm::vec3 size);
    Mesh PrimitiveSphere(const unsigned int segments, const unsigned int rings, const float radius);
}