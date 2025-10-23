#pragma once
#include <array>
#include <vector>

namespace GeometricTools {
    constexpr std::array<float, 8 * 3> UnitCube = {
        -1.0f, -1.0f, -1.0f, // 0: left-bottom-back
         1.0f, -1.0f, -1.0f, // 1: right-bottom-back
         1.0f,  1.0f, -1.0f, // 2: right-top-back
        -1.0f,  1.0f, -1.0f, // 3: left-top-back
        -1.0f, -1.0f,  1.0f, // 4: left-bottom-front
         1.0f, -1.0f,  1.0f, // 5: right-bottom-front
         1.0f,  1.0f,  1.0f, // 6: right-top-front
        -1.0f,  1.0f,  1.0f  // 7: left-top-front
    };

    constexpr std::array<GLuint, 36> UnitCubeIndices = {
        // Back face
        0, 1, 2, 2, 3, 0,
        // Front face
        4, 5, 6, 6, 7, 4,
        // Left face
        0, 3, 7, 7, 4, 0,
        // Right face
        1, 5, 6, 6, 2, 1,
        // Bottom face
        0, 1, 5, 5, 4, 0,
        // Top face
        3, 2, 6, 6, 7, 3
    };

    constexpr std::array<float, 3*2> UnitTriangle2D = {-0.5f, -0.5f, 0.5f, -0.5f, 0.0f, 0.5f};
    constexpr std::array<float, 2*6> UnitSquare2D = {
        -0.5f, -0.5f, // bottom left
         0.5f, -0.5f, // bottom right
         0.5f,  0.5f, // top right
        -0.5f, -0.5f, // bottom left
         0.5f,  0.5f, // top right
        -0.5f,  0.5f  // top left
  };
    template<int DivisionsX, int DivisionsY>
    struct UnitGridGeometry2D {
        static constexpr std::array<float, (DivisionsX + 1) * (DivisionsY + 1) * 2> Vertices = []() {
            std::array<float, (DivisionsX + 1) * (DivisionsY + 1) * 2> vertices = {};
            float dx = 2.0f / DivisionsX;
            float dy = 2.0f / DivisionsY;

            size_t index = 0;
            for (int i = 0; i <= DivisionsY; ++i) {
                for (int j = 0; j <= DivisionsX; ++j) {
                    vertices[index++] = -1.0f + j * dx;
                    vertices[index++] = -1.0f + i * dy;
                }
            }
            return vertices;
        }();
    };

    template<int DivisionsX, int DivisionsY>
    struct UnitGridTopologyTriangles {
        static constexpr std::array<GLuint, DivisionsX * DivisionsY * 2*3> indices = [](){
            std::array<GLuint, (DivisionsX * DivisionsY) * 2*3> indices = {};
            size_t index = 0;

            for(int i = 0; i < DivisionsX; ++i){
                for(int j = 0; j < DivisionsY; ++j) {
                    GLuint topLeft = i * (DivisionsX + 1) + j;
                    GLuint topRight = topLeft + 1;
                    GLuint bottomLeft = topLeft + (DivisionsX + 1);
                    GLuint bottomRight = bottomLeft + 1;

                    indices[index++] = topLeft;
                    indices[index++] = bottomLeft;
                    indices[index++] = bottomRight;

                    indices[index++] = topLeft;
                    indices[index++] = topRight;
                    indices[index++] = bottomRight;
                }
            }
            return indices;
        }();
    };
}