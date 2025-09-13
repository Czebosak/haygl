#include "mesh3d.hpp"

#include <vertex_array.hpp>
#include <vertex_buffer.hpp>
#include <vertex_buffer_layout.hpp>

Mesh3D::Mesh3D(std::vector<Vertex3D>&& vertices, std::vector<u32>&& indices)
    : vertices(std::move(vertices)), indices(std::move(indices)) {
    vertex_buffer = VertexBuffer(&this->vertices[0], sizeof(Vertex3D) * this->vertices.size());

    VertexBufferLayout layout;
    layout.push(GL_FLOAT, 3);
    layout.push(GL_FLOAT, 3);
    layout.push(GL_FLOAT, 2);
    vertex_array.add_buffer(vertex_buffer, layout);

    index_buffer = IndexBuffer(&this->indices[0], this->indices.size());
}

Mesh3D Mesh3D::cube(float size) {
    float half_size = size / 2.0f;
    
    std::vector<Vertex3D> vertices = {
        // Front face (normal +Z)
        {{-half_size, -half_size,  half_size}, { 0.0f,  0.0f,  1.0f}, {0.0f, 0.0f}}, // 0
        {{ half_size, -half_size,  half_size}, { 0.0f,  0.0f,  1.0f}, {1.0f, 0.0f}}, // 1
        {{ half_size,  half_size,  half_size}, { 0.0f,  0.0f,  1.0f}, {1.0f, 1.0f}}, // 2
        {{-half_size,  half_size,  half_size}, { 0.0f,  0.0f,  1.0f}, {0.0f, 1.0f}}, // 3

        // Back face (normal -Z)
        {{ half_size, -half_size, -half_size}, { 0.0f,  0.0f, -1.0f}, {0.0f, 0.0f}}, // 4
        {{-half_size, -half_size, -half_size}, { 0.0f,  0.0f, -1.0f}, {1.0f, 0.0f}}, // 5
        {{-half_size,  half_size, -half_size}, { 0.0f,  0.0f, -1.0f}, {1.0f, 1.0f}}, // 6
        {{ half_size,  half_size, -half_size}, { 0.0f,  0.0f, -1.0f}, {0.0f, 1.0f}}, // 7

        // Left face (normal -X)
        {{-half_size, -half_size, -half_size}, {-1.0f,  0.0f,  0.0f}, {0.0f, 0.0f}}, // 8
        {{-half_size, -half_size,  half_size}, {-1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}}, // 9
        {{-half_size,  half_size,  half_size}, {-1.0f,  0.0f,  0.0f}, {1.0f, 1.0f}}, // 10
        {{-half_size,  half_size, -half_size}, {-1.0f,  0.0f,  0.0f}, {0.0f, 1.0f}}, // 11

        // Right face (normal +X)
        {{ half_size, -half_size,  half_size}, { 1.0f,  0.0f,  0.0f}, {0.0f, 0.0f}}, // 12
        {{ half_size, -half_size, -half_size}, { 1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}}, // 13
        {{ half_size,  half_size, -half_size}, { 1.0f,  0.0f,  0.0f}, {1.0f, 1.0f}}, // 14
        {{ half_size,  half_size,  half_size}, { 1.0f,  0.0f,  0.0f}, {0.0f, 1.0f}}, // 15

        // Top face (normal +Y)
        {{-half_size,  half_size,  half_size}, { 0.0f,  1.0f,  0.0f}, {0.0f, 0.0f}}, // 16
        {{ half_size,  half_size,  half_size}, { 0.0f,  1.0f,  0.0f}, {1.0f, 0.0f}}, // 17
        {{ half_size,  half_size, -half_size}, { 0.0f,  1.0f,  0.0f}, {1.0f, 1.0f}}, // 18
        {{-half_size,  half_size, -half_size}, { 0.0f,  1.0f,  0.0f}, {0.0f, 1.0f}}, // 19

        // Bottom face (normal -Y)
        {{-half_size, -half_size, -half_size}, { 0.0f, -1.0f,  0.0f}, {0.0f, 0.0f}}, // 20
        {{ half_size, -half_size, -half_size}, { 0.0f, -1.0f,  0.0f}, {1.0f, 0.0f}}, // 21
        {{ half_size, -half_size,  half_size}, { 0.0f, -1.0f,  0.0f}, {1.0f, 1.0f}}, // 22
        {{-half_size, -half_size,  half_size}, { 0.0f, -1.0f,  0.0f}, {0.0f, 1.0f}}, // 23
    };

    std::vector<u32> indices = {
        // Front
        0, 1, 2,  2, 3, 0,
        // Back
        4, 5, 6,  6, 7, 4,
        // Left
        8, 9, 10, 10, 11, 8,
        // Right
        12, 13, 14, 14, 15, 12,
        // Top
        16, 17, 18, 18, 19, 16,
        // Bottom
        20, 21, 22, 22, 23, 20
    };

    return Mesh3D(std::move(vertices), std::move(indices));
}

Mesh3D Mesh3D::plane(glm::vec2 size, glm::ivec2 subdivide) {
    glm::vec2 triangle_size = size / glm::vec2(subdivide);

    int column_size = subdivide.x + 1;
    int row_size = subdivide.y + 1;
    int vertex_count = column_size * row_size;

    std::vector<Vertex3D> vertices;
    std::vector<u32> indices;

    vertices.reserve(vertex_count);
    indices.reserve(vertex_count);

    for (int x = 0; x < column_size; x++) {
        for (int y = 0; y < row_size; y++) {
            vertices.emplace_back(Vertex3D {
                {triangle_size.x * x, 0.0f, triangle_size.y * y},
                {0.0f, 1.0f, 0.0f},
                { x / float(subdivide.x), y / float(subdivide.y) }
            });
            
            /* int column_idx = x * row_size;
            int row_idx;
            if (x % 2 == 0)
                row_idx = row_size - y;
            else
                row_idx = y;
            
            indices.emplace_back(column_idx + row_idx);
            indices.emplace_back(column_idx + column_size + row_idx); */
        }
    }
    
    for (int x = 0; x < subdivide.x; x++) {
        if (x % 2 == 0) {
            // Even column: top to bottom
            for (int y = 0; y <= subdivide.y; y++) {
                indices.push_back((x + 1) * row_size + y);
                indices.push_back((x    ) * row_size + y);
            }
        } else {
            // Odd column: bottom to top — swap order to keep diagonal consistent
            for (int y = subdivide.y; y >= 0; y--) {
                indices.push_back((x    ) * row_size + y);
                indices.push_back((x + 1) * row_size + y);
            }
        }

        /* // Degenerate triangles between strips
        if (x != subdivide.x - 1) {
            indices.push_back(indices.back()); // repeat last vertex
            indices.push_back((x + 1) * row_size + (x % 2 == 0 ? subdivide.y : 0));
        } */
    }

    return Mesh3D(std::move(vertices), std::move(indices));
}

void Mesh3D::bind() const {
    vertex_array.bind();
    index_buffer.bind();
}

void Mesh3D::unbind() const {
    vertex_array.unbind();
    index_buffer.unbind();
}

void Mesh3D::draw() const {
    gl_call(glDrawElements(GL_TRIANGLES, index_buffer.get_count(), GL_UNSIGNED_INT, nullptr));
}
