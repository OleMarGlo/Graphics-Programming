#include <array>
#include <vector>

namespace GeometricTools {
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
        static constexpr std::array<unsigned int, DivisionsX * DivisionsY * 2*3> indices = [](){
            std::array<unsigned int, (DivisionsX * DivisionsY) * 2*3> indices = {};
            size_t index = 0;

            for(int i = 0; i < DivisionsX; ++i){
                for(int j = 0; j < DivisionsY; ++j) {
                    unsigned int topLeft = i * (DivisionsX + 1) + j;
                    unsigned int topRight = topLeft + 1;
                    unsigned int bottomLeft = topLeft + (DivisionsX + 1);
                    unsigned int bottomRight = bottomLeft + 1;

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