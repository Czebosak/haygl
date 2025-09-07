#include "camera3d.hpp"

#include <glm/gtc/matrix_transform.hpp>

Camera3D::Camera3D(u32 width, u32 height, glm::vec3 position, glm::mat4 projection) : projection(projection), width(width), height(height), position(position) {}

glm::mat4 Camera3D::matrix() const {
    glm::vec3 direction;
    direction.x = cos(yaw) * cos(pitch);
    direction.y = sin(pitch);
    direction.z = sin(yaw) * cos(pitch);
    direction = glm::normalize(direction);

    glm::mat4 view = glm::lookAt(position, position + direction, up);

    return projection * view;
}
