#include "renderersystem.h"
#include "../core/defs.h"
#include "../core/components.h"
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/glm.hpp>
#include <string>

extern ECS ecs;

void RenderMesh(CO::Mesh &mesh)
{
    glBindVertexArray(mesh.vertex_array_id);

    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vertex_buffer);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.element_buffer);
    glDrawElements(GL_TRIANGLES, mesh.vertex_size, GL_UNSIGNED_INT, 0);

    glDisableVertexAttribArray(0);
}

void RendererSystem::RegisterMeshDefinitionToMesh(CO::Mesh &mesh, const Rendering::MeshDefinition meshDefinition)
{
    glGenVertexArrays(1, &mesh.vertex_array_id);
    glBindVertexArray(mesh.vertex_array_id);

    glGenBuffers(1, &mesh.vertex_buffer);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vertex_buffer);
    glBufferData(GL_ARRAY_BUFFER, meshDefinition.vertices.size() * sizeof(GLfloat), meshDefinition.vertices.data(), GL_STATIC_DRAW);

    glGenBuffers(1, &mesh.element_buffer);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.element_buffer);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, meshDefinition.triangles.size() * sizeof(GLuint), meshDefinition.triangles.data(), GL_STATIC_DRAW);

    mesh.vertex_size = static_cast<GLuint>(meshDefinition.triangles.size());
}

void RendererSystem::Render(const EngineCtx *eCtx, const RenderCtx *rCtx)
{
    // clear frame buff
    glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

    // prepare for next frame
    GLuint programID = rCtx->loadedProgramIDs.at("BASE");
    glUseProgram(programID); // use mat

    // camera matrix
    glm::mat4 projectionMatrix = glm::perspective(FOV_VERTICAL, ASPECT_RATIO, NEAR_CLIP_PLANE, FAR_CLIP_PLANE);

    // transform matrix
    glm::mat4 viewMatrix = glm::mat4(1.f);
    viewMatrix = glm::translate(viewMatrix, rCtx->cameraPosition);

    int viewLoc = glGetUniformLocation(programID, "view");
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(viewMatrix));

    // pass matrices that are the same for all
    int projectionLoc = glGetUniformLocation(programID, "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projectionMatrix));

    // loop through all meshes and push matrices into shader
    for (auto const &entity : entities)
    {
        CO::Transform &t = ecs.GetComponent<CO::Transform>(entity);
        CO::Mesh &m = ecs.GetComponent<CO::Mesh>(entity);

        // model matrix
        mat4 rotation = mat4(1.0f);
        rotation = glm::rotate(rotation, glm::radians(50.f) * float(eCtx->physicsRuntime), v3(0.5f, 1.f, 0.f));

        mat4 translation = mat4(1.0f);
        translation = glm::translate(translation, t.position);

        mat4 modelMatrix = translation * rotation;

        // apply trs to vertex shader
        int modelLoc = glGetUniformLocation(programID, "model");
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelMatrix));

        RenderMesh(m);
    }

    SDL_GL_SwapWindow(rCtx->window);
}