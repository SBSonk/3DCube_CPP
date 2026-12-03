#pragma once

#include "defs.h"
#include <glad/glad.h>

namespace CO
{
    struct Transform
    {
        v3 position;
        quat rotation;
        v3 scale;
    };

    struct Mesh
    {
        bool active;
        GLuint vertex_array_id, vertex_buffer, element_buffer, vertex_size;
        
        std::string programID;
    };
}