cmake_minimum_required(VERSION 3.10)
project(Lab1_Ole)

add_executable(${PROJECT_NAME} main.cpp)

target_link_libraries(${PROJECT_NAME} glfw glad OpenGL::GL) #NOTE: Adapt ${PROJECT_NAME} to your executable target, if needed.
