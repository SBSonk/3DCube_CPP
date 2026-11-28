#include "mesh.h"

Mesh::Mesh()
{
    glGenVertexArrays(1, &vertex_array_id);
    glBindVertexArray(vertex_array_id);

    // generate square verts
    GLfloat vertices[] = {
        .5f, -.5f, .5f,     // bot right            0
        -.5f, -.5f, .5f,    // bot left             1
        .5f, .5f, .5f,      // top right            2
        -.5f, .5f, .5f,     // top left             3
        .5f, -.5f, -.5f,    // back bot right       4
        -.5f, -.5f, -.5f,   // back bot left        5
        .5f, .5f, -.5f,     // back top right       6
        -.5f, .5f, -.5f,    // back top left        7
        
    };

    // generate tris
    GLuint triangles[] = {
        0, 2, 1,
        1, 2, 3, // front

        2, 6, 7, // top
        2, 7, 3,

        0, 5, 4,
        0, 5, 1, // bottom

        0, 2, 4, // left side
        4, 2, 6, 

        1, 3, 5,
        5, 3, 7, // right side

        4, 6, 5, // back
        5, 6, 7
    };

    glGenBuffers(1, &vertex_buffer);
    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glGenBuffers(1, &element_buffer);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, element_buffer);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(triangles), triangles, GL_STATIC_DRAW);

    vertex_size = sizeof(triangles) / sizeof(GLint);
}

void Mesh::draw()
{
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, element_buffer);
    glDrawElements(GL_TRIANGLES, vertex_size, GL_UNSIGNED_INT, 0);

    glDisableVertexAttribArray(0);
}