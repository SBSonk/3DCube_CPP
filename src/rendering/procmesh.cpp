#include "procmesh.h"

#include "../core/defs.h"
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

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

    Rendering::Mesh PrimitivePyramid(const glm::vec3 size)
    {
        printf("Generating Primitive Pyramid [%f, %f, %f]\n", size.x, size.y, size.z);

        GLfloat vertices[] = {
            0.f     * size.x, .5f   * size.y, 0.f   * size.z,          // 0 tippy top

            .5f     * size.x, -.5f  * size.y, .5f   * size.z,         // 1 front bottom right
            -.5f    * size.x, -.5   * size.y, .5f   * size.z,         // 2 front bot left
            .5f     * size.x, -.5   * size.y, -.5f  * size.z,         // 3 back bot right
            -.5f    * size.x, -.5   * size.y, -.5f  * size.z,        // 4 back bot left
        };

        GLuint triangles[] = {
            0, 1, 2,
            0, 1, 3,
            0, 3, 4,
            0, 4, 2,

            1, 4, 2,
            1, 4, 3
        };

        return Rendering::Mesh(vertices, sizeof(vertices), triangles, sizeof(triangles));
    }

    // ref: https://danielsieger.com/blog/2021/03/27/generating-spheres.html
    // TODO: this just doesnt work
    Rendering::Mesh PrimitiveSphere(const unsigned int segments, const unsigned int rings, const float radius)
    {
        printf("Generating Primitive Sphere [%i, %i, %f]\n", segments, rings, radius);

        std::vector<GLfloat> vertices;

        // top vert
        vertices.push_back(0.f);
        vertices.push_back(radius);
        vertices.push_back(0.f);

        float pi = glm::pi<float>();
        for (int i = 0; i < rings-1; i++)
        {
            float phi = pi * float(i+1) / float(rings); // phi is the position vertically along a sphere from 0-180
            for (int o = 0; o < segments; o++)
            {
                float theta = pi * 2.f * float(o) / float(segments); // theta is the pos along sphere horizontally from 0-360
                vertices.push_back(std::sin(phi) * std::cos(theta)  * radius);
                vertices.push_back(std::cos(phi)                    * radius);
                vertices.push_back(std::sin(phi) * std::sin(theta)  * radius);
            }
        }

        // bottom vert
        vertices.push_back(0.f);
        vertices.push_back(-radius);
        vertices.push_back(0.f);

        // generate tris
        std::vector<GLuint> triangles;

        // Triangles for the top cap
        for (int i = 1; i <= segments; ++i) {
            triangles.push_back(0); // Top vertex index
            triangles.push_back(i % segments + 1);
            triangles.push_back((i - 1) % segments + 1);
        }

        // Triangles for the bottom cap
        int numVertices = vertices.size() / 3;
        int base = numVertices - segments;
        for (int i = 0; i < segments; ++i) {
            triangles.push_back(numVertices - 1); // Bottom vertex index
            triangles.push_back(base + (i + 1) % segments);
            triangles.push_back(base + i);
        }

        // add quads per stack / slice
        for (int j = 0; j < rings - 2; ++j) {
            int base0 = j * segments;
            int base1 = (j + 1) * segments;
            for (int i = 0; i < segments; ++i) {
                int v0 = base0 + i;
                int v1 = base0 + (i + 1) % segments;
                int v2 = base1 + (i + 1) % segments;
                int v3 = base1 + i;

                // First triangle
                triangles.push_back(v0);
                triangles.push_back(v1);
                triangles.push_back(v2);

                // Second triangle
                triangles.push_back(v0);
                triangles.push_back(v2);
                triangles.push_back(v3);
            }
        }

        return Rendering::Mesh(vertices.data(), vertices.size() * sizeof(GLfloat), triangles.data(), triangles.size() * sizeof(GLuint));
    }
}