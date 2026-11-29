#include "procmesh.h"

namespace Rendering::Procedural
{

    Rendering::Mesh PrimitiveBox(const glm::vec3 size)
    {
        // generate square verts
        printf("Generating Primitive Box [%f, %f, %f]\n", size.x, size.y, size.z);
        GLfloat vertices[] = {
            .5f     * size.x, -.5f  * size.y, .5f   * size.z,       // bot right            0
            -.5f    * size.x, -.5f  * size.y, .5f   * size.z,       // bot left             1
            .5f     * size.x, .5f   * size.y, .5f   * size.z,       // top right            2
            -.5f    * size.x, .5f   * size.y, .5f   * size.z,       // top left             3
            .5f     * size.x, -.5f  * size.y, -.5f  * size.z,       // back bot right       4
            -.5f    * size.x, -.5f  * size.y, -.5f  * size.z,       // back bot left        5
            .5f     * size.x, .5f   * size.y, -.5f  * size.z,       // back top right       6
            -.5f    * size.x, .5f   * size.y, -.5f  * size.z,       // back top left        7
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

        return Rendering::Mesh(vertices, sizeof(vertices), triangles, sizeof(triangles));
    }

    Rendering::Mesh PrimitivePyramid(const glm::vec3 size);
    Rendering::Mesh PrimitiveSphere(const unsigned int segments, const unsigned int rings, const float radius);

}
