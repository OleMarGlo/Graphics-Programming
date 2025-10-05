add_library(Rendering VertexBuffer.cpp
        IndexBuffer.cpp
        VertexArray.cpp
        ShadersDataTypes.h
        BufferAttribute.h
        BufferLayout.h
)
add_library(Framework::Gjermund::Rendering ALIAS Rendering)
target_include_directories(Rendering PUBLIC .)
target_link_libraries(Rendering PUBLIC glad glfw OpenGL::GL)
