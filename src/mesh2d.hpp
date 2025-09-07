#pragma once
#include <vector>

#include <glm/glm.hpp>

#include <utils.hpp>
#include <texture.hpp>

struct Vertex2D {
    glm::vec2 position;
    glm::vec2 uv;
};

class VertexArray;
class VertexBuffer;
class VertexBufferLayout;

class Mesh2D {
private:
    VertexArray vertex_array;
    VertexBuffer vertex_buffer;
    IndexBuffer index_buffer;

    std::vector<Vertex2D> vertices;
    std::vector<u32> indices;
public:
    Mesh2D();

    Mesh2D(std::vector<Vertex2D>&& vertices, std::vector<u32>&& indices);

    static Mesh2D rectangle(const glm::vec2 size, bool centered = false);

    void bind() const;
    void unbind() const;

    void draw() const;

    VertexArray& get_vertex_array() { return vertex_array; }
    VertexBuffer& get_vertex_buffer() { return vertex_buffer; }
    IndexBuffer& get_index_buffer() { return index_buffer; }
};
