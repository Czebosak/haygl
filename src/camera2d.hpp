#pragma once
#include <glm/glm.hpp>

#include <utils.hpp>

#include <shader.hpp>

class Camera2D {
public:
    glm::mat4 projection;
    glm::vec2 position;
    glm::vec2 up = glm::vec2(0.0, 1.0);
    
    u32 width;
    u32 height;

    Camera2D(u32 width, u32 height, glm::vec2 position, glm::mat4 projection);
    
    glm::mat4 matrix() const;
};
