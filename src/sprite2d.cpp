#include "sprite2d.hpp"

#include <numeric>

//Sprite2D::Sprite2D(const Texture texture, const glm::mat4 transform, Anchor anchor, const Shader shader) : shader(SPRITE_SHADER_PATH) {}

/* Sprite2D::Sprite2D(const Texture texture, const glm::vec2 translation, float rotation, Anchor anchor, Shader&& shader) : translation(translation), rotation(rotation), shader(std::move(shader)) {
    int width = texture.get_width();
    int height = texture.get_height();
    glm::vec2 size(width, height);

    std::vector<Vertex2D> vertices(4);

    // Left up
    vertices.emplace_back(
        Vertex2D {
            (anchor == Anchor::Center) ? (size / -2.0f) : glm::vec2(0.0f),
            glm::vec2(0.0f)
        }
    );
    // Right up
    vertices.emplace_back(
        Vertex2D {
            (anchor == Anchor::Center) ? glm::vec2(size.x / 2.0f, size.y / -2.0f) : glm::vec2(0.0f),
            glm::vec2(1.0f, 0.0f)
        }
    );
    // Left down
    vertices.emplace_back(
        Vertex2D {
            (anchor == Anchor::Center) ? glm::vec2(size.x / -2.0f, size.y / 2.0f) : glm::vec2(0.0f),
            glm::vec2(1.0f, 0.0f)
        }
    );
    // Right down
    vertices.emplace_back(
        Vertex2D {
            (anchor == Anchor::Center) ? (size / 2.0f) : glm::vec2(0.0f),
            glm::vec2(1.0f)
        }
    );

    // Fill indices vector to form a rectangle
    std::vector<u32> indices = {
        0, 1, 2,
        0, 2, 3
    };

    mesh = Mesh2D(std::move(vertices), std::move(indices));
}

void Sprite2D::render(const Renderer& renderer) {
    mesh.bind();
    shader.bind();
}
 */