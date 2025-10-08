cmake_minimum_required(VERSION 3.10)
project(Lab2_a_ole)

add_executable(${PROJECT_NAME} main.cpp Chess.cpp)
target_link_libraries(${PROJECT_NAME} 
    PRIVATE Framework::GLFWApplication 
    glfw
    glad 
    OpenGL::GL 
    Framework::GeometricTools
    Framework::Rendering
)