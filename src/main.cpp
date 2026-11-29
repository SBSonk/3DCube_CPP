#include <iostream>
#include <glad/glad.h>
#include <SDL.h>

#include "rendering/loadshader.h"
#include "rendering/mesh.h"
#include "rendering/procmesh.h"

#include "core/input.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

int main(int argc, char* argv[])
 {
    SDL_Window* window = nullptr;

    int window_width = 1280;
    int window_height = 720;

    const float FOV_VERTICAL = glm::radians(60.f);
    const float ASPECT_RATIO = float(window_width) / float(window_height);
    const float NEAR_CLIP_PLANE = 0.1f;
    const float FAR_CLIP_PLANE = 100.f;

    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        std::cout << "SDL Failed Initiatilization, " << SDL_GetError();
        return -1;
    } 
    else 
    {
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
        SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
        SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

        window = SDL_CreateWindow("spinning-cubes", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, window_width, window_height, SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL);

        SDL_GLContext context;
        context = SDL_GL_CreateContext(window);

        gladLoadGLLoader(SDL_GL_GetProcAddress);

        printf("SDL Successfully Initialized.\n");

        // init mesh
        std::vector<Rendering::Mesh> activeMeshes = {
            Rendering::Procedural::PrimitiveBox(glm::vec3(1.f)),
            Rendering::Procedural::PrimitiveBox(glm::vec3(1.f)),
            Rendering::Procedural::PrimitiveBox(glm::vec3(1.f))
        };

        std::vector<glm::vec3> positions = {
            glm::vec3(0.f, 0.f, -3.f),
            glm::vec3(1.f, 0.f, -2.f),
            glm::vec3(-1.f, 0.f, -1.f),
        };

        // load mat
        GLuint programID = Rendering::LoadShaders("src/rendering/shaders/vertex.glsl", "src/rendering/shaders/frag.glsl");
        if (programID == 1) return 0;


        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

        // register core systems
        InitializeInputSystem();

        bool gameFinished = false;
        Uint32 lastUpdate = SDL_GetTicks();
        while(!gameFinished)
        {
            Uint32 current = SDL_GetTicks();

            glViewport(0, 0, window_width, window_height);

            HandleInputLifetime();

            SDL_Event event;
            while (SDL_PollEvent(&event))
            {
                if (event.type == SDL_QUIT) 
                {
                    gameFinished = true;
                } 
                else 
                {
                    // poll regular input
                    HandleInputEvent(&event);
                }
            }

            // close game
            if (IsButtonPressed(InputButton::KEY_ESCAPE)) gameFinished = true;

            // clear frame buff
            glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

            float dt = (current - lastUpdate) / 1000.0f;
            
            // prepare for next frame
            glUseProgram(programID); // use mat

            // camera matrix
            glm::mat4 projectionMatrix = glm::perspective(FOV_VERTICAL, ASPECT_RATIO, NEAR_CLIP_PLANE, FAR_CLIP_PLANE);

            // pass matrices that are the same for all
            int projectionLoc = glGetUniformLocation(programID, "projection");
            glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projectionMatrix));

            // loop through all meshes and push matrices into shader
            for (int i = 0; i < activeMeshes.size(); i++)
            {
                // model matrix
                glm::mat4 modelMatrix = glm::mat4(1.0f);
                modelMatrix = glm::rotate(modelMatrix, glm::radians(50.f) * dt * ((i+1) / 2.f), glm::vec3(0.5f, 1.f, 0.f));

                // transform matrix
                glm::mat4 viewMatrix = glm::mat4(1.f);
                viewMatrix = glm::translate(viewMatrix, positions[i]);

                // apply trs to vertex shader
                int modelLoc = glGetUniformLocation(programID, "model");
                glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelMatrix));

                int viewLoc = glGetUniformLocation(programID, "view");
                glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(viewMatrix));

                activeMeshes[i].draw();
            }

            SDL_GL_SwapWindow(window);
        }

        SDL_DestroyWindow(window);
        SDL_Quit();
    }

    return 0;
 }