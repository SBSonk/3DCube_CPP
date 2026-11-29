#pragma once

#include <glad/glad.h>

namespace Rendering
{
    GLuint LoadShaders(const char *vertexPath, const char *fragmentPath);
}