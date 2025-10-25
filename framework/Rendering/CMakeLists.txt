add_library(Rendering 
    VertexBuffer/VertexBuffer.cpp
    IndexBuffer/IndexBuffer.cpp
    BufferAttribute/BufferAttribute.h
    BufferLayout/BufferLayout.h
    VertexArray/VertexArray.cpp
    Shaders/Shader.cpp
    RenderCommands.h
    TextureManager/TextureManager.cpp
    Camera/Camera.h
    Camera/OrthographicCamera.cpp
    Camera/PerspectiveCamera.cpp
)
add_library(Framework::Rendering ALIAS Rendering)

# Expanded include paths so includes like "VertexBuffer.h" work
target_include_directories(Rendering PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/BufferAttribute
    ${CMAKE_CURRENT_SOURCE_DIR}/BufferLayout
    ${CMAKE_CURRENT_SOURCE_DIR}/VertexBuffer
    ${CMAKE_CURRENT_SOURCE_DIR}/IndexBuffer
    ${CMAKE_CURRENT_SOURCE_DIR}/VertexArray
    ${CMAKE_CURRENT_SOURCE_DIR}/Shaders
    ${CMAKE_CURRENT_SOURCE_DIR}/TextureManager
    ${CMAKE_CURRENT_SOURCE_DIR}/Camera
)

target_link_libraries(Rendering PUBLIC glad glfw Framework::SharedDatatypes glm stb)