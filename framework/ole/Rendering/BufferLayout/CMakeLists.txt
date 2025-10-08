add_library(BufferLayout BufferLayout.h)
add_library(Framework::Rendering ALIAS BufferLayout)
target_include_directories(BufferLayout PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(BufferLayout PUBLIC glad Framework::SharedDatatypes)