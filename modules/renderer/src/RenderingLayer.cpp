#include "../include/renderer/RenderingLayer.h"

#include <application/Application.h>
#include <ecs/Scene.h>
#include <ecs/Component.h>
#include <core/math/GlmInterop.h>

#include "ecs/SceneManager.h"

using namespace Phoenix;

void RenderingLayer::OnAttach()
{
    renderer = Renderer::Create(Application::Get().GetWindow()->Handle(), Application::Get().GetWindow()->GetDesc()->backend);

    if (Scene* scene = SceneManager::GetActiveScene())
    {
        auto view = scene->GetRegistry().view<TransformComponent, MeshComponent>();
        for (auto [name, transform, mesh] : view.each())
        {
            mesh.m_id = renderer->CreateMeshModel(mesh.m_path);
        }
    }
}

void RenderingLayer::OnDetach()
{
    renderer->cleanup();
}

void RenderingLayer::OnUpdate()
{
    if (Scene* scene = SceneManager::GetActiveScene())
    {
        auto camera = scene->GetRegistry().view<TransformComponent, CameraComponent>();
        for (auto [name, transform, camera] : camera.each())
        {
            glm::mat4 cam(1.0f);
            GlmTranslate(cam, transform.m_position);
            GlmRotate(cam, transform.m_rotation);
            renderer->UpdateCamera(glm::inverse(cam), camera.m_fov, camera.m_near, camera.m_far);
        }

        auto view = scene->GetRegistry().view<TransformComponent, MeshComponent>();
        for (auto [name, transform, mesh] : view.each())
        {
            glm::mat4 model(1.0f);
            GlmTranslate(model, transform.m_position);
            GlmRotate(model, transform.m_rotation);
            GlmScale(model, transform.m_scale);

            renderer->UpdateModel(mesh.m_id, model);
        }
    }

    renderer->Draw();
}
