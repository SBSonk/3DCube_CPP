#include "renderersystem.h"

#include "../rendering/loadshader.h"
#include "../core/defs.h"
#include "../core/components.h"
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/glm.hpp>

#include <fstream>
#include <nlohmann/json.hpp>
#include <filesystem>
using nlohmann::json;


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

void RendererSystem::Initialize()
{
    Signature signature;
    signature.set(ecs.GetComponentType<CO::Transform>());
    signature.set(ecs.GetComponentType<CO::Mesh>());
    
    ecs.SetSystemSignature<RendererSystem>(signature);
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

        if (!m.active) continue;

        // model matrix
        mat4 rotation = mat4(1.0f);
        //rotation = glm::rotate(rotation, glm::radians(50.f) * float(eCtx->physicsRuntime), v3(0.5f, 1.f, 0.f));

        mat4 translation = mat4(1.0f);
        translation = glm::translate(translation, t.position);

        mat4 scale = mat4(1.0f);
        scale = glm::scale(scale, t.scale);

        mat4 modelMatrix = scale * translation * rotation;

        // apply trs to vertex shader
        int modelLoc = glGetUniformLocation(programID, "model");
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelMatrix));

        RenderMesh(m);
    }

    SDL_GL_SwapWindow(rCtx->window);
}

bool RendererSystem::CompileShaders(RenderCtx *rCtx)
{
    for (const auto &entry : std::filesystem::directory_iterator(MATERIALS_PATH))
    {
        auto path = entry.path();

        if (path.extension() != ".json") continue;

        json js;

        try 
        {
            std::fstream file(path.c_str());
            if (!file.is_open())
            {
                printf("[ERROR] Couldn't read material file [%s]\n", path.string().c_str());
                return false;
            }

            js = json::parse(file);
        } 
        catch (const json::parse_error &e)
        {
            printf("[ERROR] Failed json parse [%s]\n%s", path.string().c_str(), e.what());
            return false;
        }
        catch (const std::exception &e)
        {
            printf("[ERROR] Failed material read [%s]\n%s", path.string().c_str(), e.what());
            return false;
        }
        
        // check if json is valid
        if (!js["name"].is_string()) 
        {
            printf("[ERROR] Material name has to be a string! [%s]\n", path.string().c_str());
            return false;
        }

        if (!js["vertex_path"].is_string())
        {
            printf("[ERROR] Material vertex path has to be a string! [%s]\n", path.string().c_str());
            return false;
        }

        if (!js["fragment_path"].is_string())
        {
            printf("[ERROR] Material fragment path has to be a string! [%s]\n", path.string().c_str());
            return false;
        }

        // try loading material
        std::string vertPath = js["vertex_path"].get<std::string>();
        std::string fragPath = js["fragment_path"].get<std::string>();

        GLuint programID = Rendering::LoadShaders(vertPath.c_str(), fragPath.c_str());
        if (programID == 0) 
        {
            printf("[ERROR] Failed shader compile frag:[%s] vert:[%s]", fragPath.c_str(), vertPath.c_str());
            return false;
        }

        // register material
        std::string materialName = js["name"].get<std::string>();
        rCtx->loadedProgramIDs.insert({materialName, programID});
    }

    return true;
}