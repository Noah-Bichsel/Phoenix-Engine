#include <glm/glm.hpp>
#include <core/math/Vector.h>
#include <glm/ext/matrix_transform.hpp>

namespace Phoenix
{
    inline static glm::vec3 ToGlm(const Vector3& v) { return glm::vec3(v.x, v.y, v.z); }
    inline static Vector3 FromGlm(const glm::vec3& v) { return Vector3(v.x, v.y, v.z); }
    inline static void GlmTranslate(glm::mat4& matrix, const Vector3& translation)
    {
        matrix = glm::translate(matrix, ToGlm(translation));
    }
    inline static void GlmRotate(glm::mat4& matrix, const Vector3& rotation)
    {
        matrix = glm::rotate(matrix, glm::radians(rotation.x), glm::vec3(1, 0, 0));
        matrix = glm::rotate(matrix, glm::radians(rotation.y), glm::vec3(0, 1, 0));
        matrix = glm::rotate(matrix, glm::radians(rotation.z), glm::vec3(0, 0, 1));
    }
    inline static void GlmScale(glm::mat4& matrix, const Vector3& scale)
    {
        matrix = glm::scale(matrix, ToGlm(scale));
    }
}