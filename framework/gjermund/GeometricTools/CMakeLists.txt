add_library(GeometricTools
        GeometricTools.cpp)
add_library(Framework::Gjermund::GeometricTools ALIAS GeometricTools)
target_include_directories(GeometricTools INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
