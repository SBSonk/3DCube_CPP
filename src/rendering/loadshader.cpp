#include "loadshader.h"
#include <SDL.h>
#include <glad/glad.h>

#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>

namespace Rendering
{

    GLuint LoadShaders(const char *vertexPath, const char *fragmentPath)
    {
        // create shaders
        GLuint vertexShaderID = glCreateShader(GL_VERTEX_SHADER);
        GLuint fragmentShaderID = glCreateShader(GL_FRAGMENT_SHADER);

        // load vertex
        std::string vertexShaderCode;
        std::ifstream vertexShaderStream(vertexPath);
        if (vertexShaderStream.is_open())
        {
            std::stringstream sstr;
            sstr << vertexShaderStream.rdbuf();
            
            // insert code str
            vertexShaderCode = sstr.str();

            vertexShaderStream.close();
        } 
        else 
        {
            std::printf("Unable to find vertex shader, [%s]", vertexPath);
            getchar();
            return 1;
        }

        // load fragment
        std::string fragmentShaderCode;
        std::ifstream fragmentShaderStream(fragmentPath);
        if (fragmentShaderStream.is_open())
        {
            std::stringstream sstr;
            sstr << fragmentShaderStream.rdbuf();

            fragmentShaderCode = sstr.str();
            fragmentShaderStream.close();
        } 
        else
        {
            std::printf("Unable to find fragment shader, [%s]", fragmentPath);
            getchar();
            return 1;
        }

        // compile vertex
        printf("Compiling vertex shader: %s\n", vertexPath);
        char const *vertexSourcePointer = vertexShaderCode.c_str();
        glShaderSource(vertexShaderID, 1, &vertexSourcePointer, NULL);
        glCompileShader(vertexShaderID);


        // check da vertex shader
        GLint result = GL_FALSE;
        int infoLogLength;  

        glGetShaderiv(vertexShaderID, GL_COMPILE_STATUS, &result);
        glGetShaderiv(vertexShaderID, GL_INFO_LOG_LENGTH, &infoLogLength);

        if (infoLogLength > 0)
        {
            std::vector<char> vertexShaderErrorBuf(infoLogLength + 1);
            glGetShaderInfoLog(vertexShaderID, infoLogLength, NULL, &vertexShaderErrorBuf[0]);
            printf("Vertex Compile Error: %s\n", &vertexShaderErrorBuf[0]);
        }

        // compile fragment
        printf("Compiling fragment shader: %s\n", fragmentPath);
        char const *fragmentSourcePointer = fragmentShaderCode.c_str();
        glShaderSource(fragmentShaderID, 1, &fragmentSourcePointer, NULL);
        glCompileShader(fragmentShaderID);

        // check frag
        result = GL_FALSE;
        
        glGetShaderiv(fragmentShaderID, GL_COMPILE_STATUS, &result);
        glGetShaderiv(fragmentShaderID, GL_INFO_LOG_LENGTH, &infoLogLength);

        if (infoLogLength > 0)
        {
            std::vector<char> fragmentShaderErrorBuf(infoLogLength + 1);
            glGetShaderInfoLog(fragmentShaderID, infoLogLength, NULL, &fragmentShaderErrorBuf[0]);
            printf("Fragment Compile Error: %s\n", &fragmentShaderErrorBuf[0]);
        }

        // link program and attach shaders
        GLuint programID = glCreateProgram();
        glAttachShader(programID, vertexShaderID);
        glAttachShader(programID, fragmentShaderID);
        
        glLinkProgram(programID);

        // check linking status
        glGetProgramiv(programID, GL_LINK_STATUS, &result);
        glGetProgramiv(programID, GL_INFO_LOG_LENGTH, &infoLogLength);

        if (infoLogLength > 0)
        {
            std::vector<char> programLinkErrorBuf(infoLogLength + 1);
            glGetProgramInfoLog(programID, infoLogLength, NULL, &programLinkErrorBuf[0]);
            printf("Program Link Error: %s\n", &programLinkErrorBuf[0]);
        }

        // cleanup
        glDetachShader(programID, vertexShaderID);
        glDetachShader(programID, fragmentShaderID);

        glDeleteShader(vertexShaderID);
        glDeleteShader(fragmentShaderID);

        return programID;
    }

}