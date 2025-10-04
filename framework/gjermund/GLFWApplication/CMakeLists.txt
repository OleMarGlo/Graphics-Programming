add_library(GLFWApplication GLFWApplication.cpp)
add_library(Framework::Gjermund::GLFWApplication ALIAS GLFWApplication)
target_include_directories(GLFWApplication PUBLIC .)
target_link_libraries(GLFWApplication PUBLIC glad glfw)
