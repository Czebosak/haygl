#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <renderer.hpp>
#include <shader.hpp>
#include <texture.hpp>
#include <sprite.hpp>

#include <vertex_buffer_layout.hpp>
#include <vertex_buffer.hpp>
#include <index_buffer.hpp>
#include <vertex_array.hpp>

#include <functional>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

GLFWwindow* setup_window_and_context(u32 width, u32 height, const char* title) {
    /* Initialize the library */
    if (!glfwInit()) {
        fprintf(stderr, "glfw failed to initialize ヾ(ﾟдﾟ)ﾉ゛");
        return nullptr;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    /* Create a windowed mode window and its OpenGL context */
    GLFWwindow* window = glfwCreateWindow(width, height, title, NULL, NULL);
    if (!window) {
        fprintf(stderr, "Window failed to initialize ヾ(ﾟдﾟ)ﾉ゛");
        glfwTerminate();
        return nullptr;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(window);
    glfwSwapInterval(0);

    GLenum err = glewInit();
    if (GLEW_OK != err) {
        fprintf(stderr, "Error: %s\n", glewGetErrorString(err));
    }
    fprintf(stdout, "GLEW %s\nOPENGL %s\n", glewGetString(GLEW_VERSION), glGetString(GL_VERSION));
    
    // Setup blending
    gl_call(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));
    gl_call(glEnable(GL_BLEND));

    return window;
}

int main(void) {
    GLFWwindow* window = setup_window_and_context(1280, 720, "Example");
    if (!window) {
        return -1;
    }

    int window_width, window_height;
    glfwGetWindowSize(window, &window_width, &window_height);
    
    glm::mat4 projection_matrix = glm::ortho(0.0f, float(window_width), 0.0f, float(window_height));

    double delta_time, last_frame = 0.0f;
    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window)) {
        /* Render here */
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

        double current_frame = glfwGetTime();
        delta_time = current_frame - last_frame;
        last_frame = current_frame;

        /* Swap front and back buffers */
        glfwSwapBuffers(window);

        /* Poll for and process events */
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
