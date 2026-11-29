#pragma once

#include <glm/glm.hpp>

using v2 = glm::vec2;
using v3 = glm::vec3;
using mat4 = glm::mat4;

// Vector Helpers
inline const v3 V3_ZERO = v3(0.f);
inline const v3 V3_UP = v3(0.f, 1.f, 0.f);
inline const v3 V3_RIGHT = v3(1.f, 0.f, 0.f);

inline const v2 V2_ZERO = v2(0.f);
inline const v2 V2_UP = v2(0.f, 1.f);
inline const v2 V2_RIGHT = v2(1.f, 0.f);