add_library(Shader Shader.cpp)
add_library(Framework::Rendering ALIAS Shader)
target_include_directories(Shader PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(Shader PUBLIC glad Framework::SharedDatatypes glm stb)