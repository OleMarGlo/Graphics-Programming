cmake_minimum_required(VERSION 3.10)
project(Lab2_a-Gjermund)

add_executable(${PROJECT_NAME} main.cpp
        Lab2Application.cpp)   # Generate an executable named HelloWorld from main.cpp [7]

# Opengl does not give an error when not present
target_link_libraries(${PROJECT_NAME} PRIVATE Framework::Gjermund::Rendering Framework::Gjermund::GeometricTools Framework::Gjermund::GLFWApplication glfw glad OpenGL::GL) #NOTE: Adapt ${PROJECT_NAME} to your executable target, if needed.
