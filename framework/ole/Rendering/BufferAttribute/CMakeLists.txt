add_library(BufferAttribute BufferAttribute.h)
add_library(Framework::Rendering ALIAS BufferAttribute)
target_include_directories(BufferAttribute PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(BufferAttribute PUBLIC glad Framework::SharedDatatypes)