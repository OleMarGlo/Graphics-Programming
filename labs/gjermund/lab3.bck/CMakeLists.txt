cmake_minimum_required(VERSION 3.10)
project(Lab3.bck-Gjermund)

add_executable(${PROJECT_NAME} main.cpp
        Lab3Application.cpp)   # Generate an executable named HelloWorld from main.cpp [7]

# Opengl does not give an error when not present
target_link_libraries(${PROJECT_NAME} 
        PRIVATE Framework::Rendering 
        Framework::GLFWApplication 
        Framework::GeometricTools 
        glfw 
        glad 
        OpenGL::GL
) #NOTE: Adapt ${PROJECT_NAME} to your executable target, if needed.

add_custom_command(
        TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/shaders $<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders
        COMMENT "Copying shaders" VERBATIM
)