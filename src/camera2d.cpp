#include "camera2d.hpp"

#include <glm/gtc/matrix_transform.hpp>

Camera2D::Camera2D(u32 width, u32 height, glm::vec2 position, glm::mat4 projection) : projection(projection), width(width), height(height), position(position) {}

glm::mat4 Camera2D::matrix() const {
    glm::mat4 view = glm::translate(glm::mat4(1.0f), glm::vec3(position, 0.0f));
    
    return projection * view;
}
