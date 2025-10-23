cmake_minimum_required(VERSION 3.10)
project(Lab4_ole)

add_executable(${PROJECT_NAME} main.cpp lab4.cpp)
target_link_libraries(${PROJECT_NAME} 
    PRIVATE Framework::GLFWApplication 
    glfw
    glad 
    OpenGL::GL 
    Framework::GeometricTools
    Framework::Rendering
)