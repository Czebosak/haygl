#pragma once
#include <glm/glm.hpp>

#include <utils.hpp>

#include <shader.hpp>

class Camera3D {
public:
    glm::mat4 projection;
    glm::vec3 position;
    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
    float yaw;
    float pitch;
    
    u32 width;
    u32 height;

    Camera3D(u32 width, u32 height, glm::vec3 position, glm::mat4 projection);
    
    glm::mat4 matrix() const;

    glm::vec3 forward() const;
};
