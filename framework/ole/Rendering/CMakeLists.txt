add_library(Rendering 
    VertexBuffer/VertexBuffer.cpp
    IndexBuffer/IndexBuffer.cpp
    BufferAttribute/BufferAttribute.h
    BufferLayout/BufferLayout.h
    VertexArray/VertexArray.cpp
    Shaders/Shader.cpp
    RenderCommands.h
    TextureManager/TextureManager.cpp
    Camera.h
    OrthographicCamera.cpp
    PerspectiveCamera.cpp
)
add_library(Framework::Rendering ALIAS Rendering)
target_include_directories(Rendering PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(Rendering PUBLIC glad glfw Framework::SharedDatatypes glm stb)