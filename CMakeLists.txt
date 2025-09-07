cmake_minimum_required(VERSION "3.19.2")

project(HayGL)
set(CMAKE_CXX_STANDARD 23)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(GLEW REQUIRED)

file(GLOB_RECURSE MY_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

file(GLOB_RECURSE STB_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/external/std_image/stb_image.cpp")

list(APPEND MY_SOURCES "${STB_SOURCES}")

add_library(HayGL STATIC ${MY_SOURCES}) 

target_include_directories(HayGL PRIVATE "src")
target_include_directories(HayGL PRIVATE "external/std_image")
target_include_directories(HayGL PRIVATE "external/glm")

target_link_libraries(HayGL PRIVATE OpenGL::GL GLEW::GLEW glfw)

if (UNIX)
    target_link_libraries(HayGL PRIVATE m pthread dl rt X11)
endif()
