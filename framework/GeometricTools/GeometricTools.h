
#ifndef GEOMETRICTOOLS_H_
#define GEOMETRICTOOLS_H_

#include <array>
#include <vector>

namespace GeometricTools {
    template<unsigned int X, unsigned int Y>
    struct UnitGridGeometry2DWTCoords {
        static constexpr std::array<float, (X + 1) * (Y + 1) * 5> Vertices = []() {
            std::array<float, (X + 1) * (Y + 1) * 5> vertices = {};
            float dx = 2.0f / X;
            float dy = 2.0f / Y;
            float dtx = 1.0f / X;
            float dty = 1.0f / Y;

            size_t index = 0;
            for (unsigned int i = 0; i <= Y; ++i) {
                for (unsigned int j = 0; j <= X; ++j) {
                    vertices[index++] = -1.0f + j * dx; // position x
                    vertices[index++] = -1.0f + i * dy; // position y
                    vertices[index++] = -1.0f + i * dy; // position z
                    vertices[index++] = j * dtx;        // texCoord u
                    vertices[index++] = i * dty;        // texCoord v
                }
            }
            return vertices;
        }();
    };


    constexpr std::array<float, 6 * 4 * 5> UnitCubeWithTexture = {
        // Back face
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, // 0
         0.5f, -0.5f, -0.5f, 1.0f, 0.0f, // 1
         0.5f,  0.5f, -0.5f, 1.0f, 1.0f, // 2
        -0.5f,  0.5f, -0.5f, 0.0f, 1.0f, // 3
        // Front face
        -0.5f, -0.5f,  0.5f, 0.0f, 0.0f, // 4
         0.5f, -0.5f,  0.5f, 1.0f, 0.0f, // 5
         0.5f,  0.5f,  0.5f, 1.0f, 1.0f, // 6
        -0.5f,  0.5f,  0.5f, 0.0f, 1.0f, // 7
        // Left face
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, // 8
        -0.5f,  0.5f, -0.5f, 1.0f, 0.0f, // 9
        -0.5f,  0.5f,  0.5f, 1.0f, 1.0f, // 10
        -0.5f, -0.5f,  0.5f, 0.0f, 1.0f, // 11
        // Right face
        0.5f, -0.5f, -0.5f, 0.0f, 0.0f, // 12
        0.5f,  0.5f, -0.5f, 1.0f, 0.0f, // 13
        0.5f,  0.5f,  0.5f, 1.0f, 1.0f, // 14
        0.5f, -0.5f,  0.5f, 0.0f, 1.0f, // 15
        // Bottom face
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, // 16
        0.5f, -0.5f, -0.5f, 1.0f, 0.0f, // 17
        0.5f, -0.5f,  0.5f, 1.0f, 1.0f, // 18
        -0.5f, -0.5f,  0.5f, 0.0f, 1.0f, // 19
        // Top face
        -0.5f,  0.5f, -0.5f, 0.0f, 0.0f, // 20
        0.5f,  0.5f, -0.5f, 1.0f, 0.0f, // 21
        0.5f,  0.5f,  0.5f, 1.0f, 1.0f, // 22
        -0.5f,  0.5f,  0.5f, 0.0f, 1.0f  // 23
    };

    constexpr std::array<float, 3 * 24 * 2> UnitCube3D24WNormals = {
        // Back face
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
        // Front face
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
        // Left face
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.00f,  00.f,
        // Right face
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
        // Bottom face
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
         0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
        // Top face
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f
    };

    constexpr std::array<unsigned int, 6 * 3 * 2> UnitCube3DTopologyTriangles24 = {
        0, 1, 2, 2, 3, 0,       // back
        4, 5, 6, 6, 7, 4,       // front
        8, 9,10,10,11, 8,       // left
        12,13,14,14,15,12,      // right
        16,17,18,18,19,16,      // bottom
        20,21,22,22,23,20       // top
    };

    constexpr std::array<float, 6 * 4 * 3> UnitCube = {
        // Back face
        -0.5f, -0.5f, -0.5f, // 0
        0.5f, -0.5f, -0.5f, // 1
        0.5f,  0.5f, -0.5f, // 2
        -0.5f,  0.5f, -0.5f, // 3
        // Front face
        -0.5f, -0.5f,  0.5f, // 4
        0.5f, -0.5f,  0.5f, // 5
        0.5f,  0.5f,  0.5f, // 6
        -0.5f,  0.5f,  0.5f, // 7
        // Left face
        -0.5f, -0.5f, -0.5f, // 8
        -0.5f,  0.5f, -0.5f, // 9
        -0.5f,  0.5f,  0.5f, // 10
        -0.5f, -0.5f,  0.5f,  // 11
        // Right face
        0.5f, -0.5f, -0.5f, // 12
        0.5f,  0.5f, -0.5f, // 13
        0.5f,  0.5f,  0.5f, // 14
        0.5f, -0.5f,  0.5f,  // 15
        // Bottom face
        -0.5f, -0.5f, -0.5f, // 16
        0.5f, -0.5f, -0.5f, // 17
        0.5f, -0.5f,  0.5f, // 18
        -0.5f, -0.5f,  0.5f, // 19
        // Top face
        -0.5f,  0.5f, -0.5f, // 20
        0.5f,  0.5f, -0.5f, // 21
        0.5f,  0.5f,  0.5f, // 22
        -0.5f,  0.5f,  0.5f,  // 23
    };

    constexpr std::array<unsigned int, 36> UnitCubeIndices = {
        0, 1, 2, 2, 3, 0,       // back
        4, 5, 6, 6, 7, 4,       // front
        8, 9,10,10,11, 8,       // left
        12,13,14,14,15,12,       // right
        16,17,18,18,19,16,       // bottom
        20,21,22,22,23,20        // top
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

    template<int DivisionsX, int DivisionsY>
    struct UnitGridGeometry3D {
        static constexpr std::array<float, (DivisionsX + 1) * (DivisionsY + 1) * 3> Vertices = []() {
            std::array<float, (DivisionsX + 1) * (DivisionsY + 1) * 3> vertices = {};
            float dx = 2.0f / DivisionsX;
            float dy = 2.0f / DivisionsY;

            size_t index = 0;
            for (int i = 0; i <= DivisionsY; ++i) {
                for (int j = 0; j <= DivisionsX; ++j) {
                    vertices[index++] = -1.0f + j * dx;
                    vertices[index++] = 0.0f;
                    vertices[index++] = -1.0f + i * dy;
                }
            }
            return vertices;
        }();
    };
}

#endif // GEOMETRICTOOLS_H_