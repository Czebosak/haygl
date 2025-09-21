#pragma once

#include <renderer.hpp>

#include <cstddef>

#include <utils.hpp>

template<GLenum Target>
class Buffer {
private:
    u32 id;
public:
    Buffer() : id(0) {}

    Buffer(const void* data, size_t size) {
        gl_call(glGenBuffers(1, &id));
        gl_call(glBindBuffer(Target, id));
        gl_call(glBufferData(Target, size, data, GL_STATIC_DRAW));
    }

    ~Buffer() {
        gl_call(glDeleteBuffers(1, &id));
    }


    void bind() const {
        gl_call(glBindBuffer(Target, id));
    }

    void unbind() const {
        gl_call(glBindBuffer(Target, 0));
    }

    u32 get_id() const { return id; }


    void set_data(const void* data, size_t size) {
        gl_call(glBufferSubData(Target, 0, size, data));
    }

    void resize(size_t new_size) {
        gl_call(glBufferData(Target, new_size, nullptr, GL_DYNAMIC_DRAW));
    }


    Buffer(const Buffer&) = delete;
    Buffer& operator=(const Buffer&) = delete;

    Buffer(Buffer&& other) {
        id = other.id;
        other.id = 0;
    }

    Buffer& operator=(Buffer&& other) {
        if (this != &other) {
            id = other.id;
            other.id = 0;
        }
        return *this;
    }
};
