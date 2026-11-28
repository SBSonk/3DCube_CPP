#pragma once

#include <glad/glad.h>

class Mesh
{
    public: 
        Mesh();
        void draw();
    private:
        GLuint vertex_array_id, vertex_buffer, element_buffer, vertex_size;
};