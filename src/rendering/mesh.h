#pragma once

#include <glad/glad.h>

namespace Rendering // TODO: convert to ecs
{
    class Mesh
    {
        public: 
            Mesh(const GLfloat vertices[], const size_t vertices_size, const GLuint triangles[], const size_t triangles_size);
            void draw();
        private:
            GLuint vertex_array_id, vertex_buffer, element_buffer, vertex_size;
    };
}
