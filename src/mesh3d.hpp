#pragma once
#include <vector>

#include <glm/glm.hpp>

#include <utils.hpp>
#include <texture.hpp>

struct Vertex3D {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 uv;
};

class VertexArray;
class VertexBuffer;
class VertexBufferLayout;

class Mesh3D {
private:
    VertexArray vertex_array;
    VertexBuffer vertex_buffer;
    IndexBuffer index_buffer;

    std::vector<Vertex3D> vertices;
    std::vector<u32> indices;
public:
    Mesh3D();

    Mesh3D(std::vector<Vertex3D>&& vertices, std::vector<u32>&& indices);

    static Mesh3D cube(float size = 1.0f);
    static Mesh3D plane(glm::vec2 size, glm::ivec2 subdivide = glm::ivec2(0, 0));

    void bind() const;
    void unbind() const;

    void draw() const;

    VertexArray& get_vertex_array() { return vertex_array; }
    VertexBuffer& get_vertex_buffer() { return vertex_buffer; }
    IndexBuffer& get_index_buffer() { return index_buffer; }
};
