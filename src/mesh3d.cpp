#include "mesh3d.hpp"

#include <vertex_array.hpp>
#include <vertex_buffer.hpp>
#include <vertex_buffer_layout.hpp>

Mesh3D::Mesh3D(std::vector<Vertex3D>&& vertices, std::vector<u32>&& indices)
    : vertices(std::move(vertices)), indices(std::move(indices)) {
    vertex_buffer = VertexBuffer(&this->vertices[0], sizeof(Vertex3D) * this->vertices.size());

    VertexBufferLayout layout;
    layout.push(GL_FLOAT, 2);
    layout.push(GL_FLOAT, 2);
    vertex_array.add_buffer(vertex_buffer, layout);

    index_buffer = IndexBuffer(&this->indices[0], this->indices.size());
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
