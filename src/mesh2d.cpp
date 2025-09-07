#include "mesh2d.hpp"

#include <vertex_array.hpp>
#include <vertex_buffer.hpp>
#include <vertex_buffer_layout.hpp>

Mesh2D::Mesh2D(std::vector<Vertex2D>&& vertices, std::vector<u32>&& indices)
    : vertices(std::move(vertices)), indices(std::move(indices)) {
    vertex_buffer = VertexBuffer(&this->vertices[0], sizeof(Vertex2D) * this->vertices.size());

    VertexBufferLayout layout;
    layout.push(GL_FLOAT, 2);
    layout.push(GL_FLOAT, 2);
    vertex_array.add_buffer(vertex_buffer, layout);

    index_buffer = IndexBuffer(&this->indices[0], this->indices.size());
}

void Mesh2D::bind() const {
    vertex_array.bind();
    index_buffer.bind();
}

void Mesh2D::unbind() const {
    vertex_array.unbind();
    index_buffer.unbind();
}

void Mesh2D::draw() const {
    gl_call(glDrawElements(GL_TRIANGLES, index_buffer.get_count(), GL_UNSIGNED_INT, nullptr));
}

Mesh2D Mesh2D::rectangle(const glm::vec2 size, bool centered) {
    std::vector<Vertex2D> vertices = {
        { { 0.0f,   0.0f   }, { 0.0f, 0.0f } },
        { { size.x, 0.0f   }, { 1.0f, 0.0f } },
        { { size.x, size.y }, { 1.0f, 1.0f } },
        { { 0.0f,   size.y }, { 0.0f, 1.0f } }
    };

    std::vector<u32> indices = {
        0, 1, 2,
        0, 2, 3
    };

    return Mesh2D(std::move(vertices), std::move(indices));
}
