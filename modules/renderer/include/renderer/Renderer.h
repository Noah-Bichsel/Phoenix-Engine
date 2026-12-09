#pragma once

#include <glm/glm.hpp>

#include <string>
#include <memory>

struct GLFWwindow;

namespace Phoenix
{
    class Renderer
    {
    public:
        enum Backend
        {
            Vulkan,
        };

        virtual ~Renderer() = default;

        static std::unique_ptr<Renderer> Create(GLFWwindow* window, Backend backend);

        virtual int CreateMeshModel(std::string modelFile) = 0;
        virtual void UpdateModel(int modelId, glm::mat4 newModel) = 0;

        virtual void UpdateCamera(const glm::mat4& view, float fov, float near, float far) = 0;

        virtual void Draw() = 0;
        virtual  void cleanup() = 0;
    };
}