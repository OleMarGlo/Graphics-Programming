cmake_minimum_required(VERSION 3.10)
project(lab2_chess)

add_executable(${PROJECT_NAME} main.cpp Chess.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE Framework::GLFWApplication glfw glad OpenGL::GL Framework::GeometricTools)