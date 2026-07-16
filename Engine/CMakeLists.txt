cmake_minimum_required(VERSION 3.20)

project(CubeEngine)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

add_executable(
    CubeEngine
    src/main.cpp
    src/renderer.cpp
    src/controller.cpp
)

target_link_libraries(
    CubeEngine
    glfw
    OpenGL::GL
    glm::glm
)