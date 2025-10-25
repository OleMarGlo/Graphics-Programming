//
// Created by gjermund on 10/4/25.
//

#ifndef PROG2002_GEOMETRICTOOLS_H
#define PROG2002_GEOMETRICTOOLS_H
#include <array>
#include <utility>
#include <vector>
#include <stdexcept>

#include "../../../external/glad/include/glad/glad.h"

namespace GeometricTools
{
    constexpr std::array<float, 3*2> UnitTriangle2D = {-0.5f, -0.5f, 0.5f, -0.5f, 0.0f, 0.5f};
    constexpr std::array<float, 4*2> UnitSquare2D = {-0.5f, -0.5f, 0.5f, -0.5f, 0.5f, 0.5f, -0.5f, 0.5f};
    constexpr std::array<float, 6*2> BadUnitSquare2D = {-0.5f, -0.5f, 0.5f, -0.5f, 0.5f, 0.5f, -0.5f, 0.5f, 0.5f, 0.5f, -0.5f, -0.5f};
    void Draw(GLuint* vao, GLuint* vbo, const std::vector<float>& points, const std::vector<float>& colors);
}

template <int X, int Y>
void UnitGridGeometry(std::array<float, (X + 1) * (Y + 1) * 2>& verts,
            std::array<unsigned int, X * Y * 6>& indices)
{
  static_assert(X > 0 && Y > 0, "Grid dimensions must be positive");

  constexpr std::size_t VertCount = (X + 1) * (Y + 1) * 2;
  constexpr std::size_t IdxCount = X * Y * 6;

  verts.fill(0.0f);
  indices.fill(0u);

  const float stepX = 2.0f / static_cast<float>(X); // span [-1,1]
  const float stepY = 2.0f / static_cast<float>(Y);

  // Fill vertex positions (x,y) row-major, row 0 = bottom
  std::size_t vi = 0;
  for (int row = 0; row <= Y; ++row)
  {
    for (int col = 0; col <= X; ++col)
    {
      verts[vi++] = -1.0f + col * stepX; // x
      verts[vi++] = -1.0f + row * stepY; // y
    }
  }

  // Fill indices for two triangles per square:
  // vertex index at (row, col) => row*(X+1) + col
  // triangles: (v0,v1,v3) and (v3,v2,v0) where
  // v0 = bottom-left, v1 = bottom-right, v2 = top-left, v3 = top-right
  std::size_t ii = 0;
  for (int row = 0; row < Y; ++row)
  {
    for (int col = 0; col < X; ++col)
    {
      const unsigned int v0 = static_cast<unsigned int>(row * (X + 1) + col);
      const unsigned int v1 = v0 + 1;
      const unsigned int v2 = v0 + (X + 1);
      const unsigned int v3 = v2 + 1;

      indices[ii++] = v0; indices[ii++] = v1; indices[ii++] = v3;
      indices[ii++] = v3; indices[ii++] = v2; indices[ii++] = v0;
    }
  }

  // sanity check in debug builds (optional)
  (void)VertCount; (void)IdxCount;
}

/// @tparam X Number of squares in the x direction
/// @tparam Y Number of squares in the y direction
/// @tparam RATIO Size of the border in comparison to the squares. (1/RATIO), 0 = No border
template <int X, int Y, int RATIO = 100>
class UnitGridGeometryOld
{
public:
    UnitGridGeometryOld()
    {
        if (RATIO == 0)
        {
            m_square_size_x = 2.0f / X;  // Changed from 1.0f to 2.0f
            m_square_size_y = 2.0f / Y;  // Changed from 1.0f to 2.0f
            m_border_size_x = 0.0f;
            m_border_size_y = 0.0f;
        }
        else
        {
            // Total space = X squares + (X-1) borders
            // If square = S and border = S/RATIO, then:
            // 2 = X*S + (X-1)*S/RATIO = S*(X + (X-1)/RATIO)  // Changed from 1 to 2
            m_square_size_x = 2.0f / (X + (X - 1.0f) / RATIO);  // Changed from 1.0f to 2.0f
            m_square_size_y = 2.0f / (Y + (Y - 1.0f) / RATIO);  // Changed from 1.0f to 2.0f
            m_border_size_x = m_square_size_x / RATIO;
            m_border_size_y = m_square_size_y / RATIO;
        }
    }
    ~UnitGridGeometryOld() {}

    /// @brief Generate triangle vertices for all squares in the grid
    /// @return Flat vector of (x, y) coordinates for triangles (6 vertices per square, 2 triangles)
    std::vector<float> getSquareTriangles() const
    {
        std::vector<float> triangles;
        triangles.reserve(X * Y * 6 * 2); // 6 vertices * 2 coordinates per square

        for (int row = 0; row < Y; ++row)
        {
            for (int col = 0; col < X; ++col)
            {
                // Calculate position of this square (starting from -1, -1)
                float x = -1.0f + col * (m_square_size_x + m_border_size_x);  // Start at -1
                float y = -1.0f + row * (m_square_size_y + m_border_size_y);  // Start at -1

                // Square corners
                float x0 = x;
                float y0 = y;
                float x1 = x + m_square_size_x;
                float y1 = y + m_square_size_y;

                // First triangle: bottom-left, bottom-right, top-right
                triangles.push_back(x0); triangles.push_back(y0); // bottom-left
                triangles.push_back(x1); triangles.push_back(y0); // bottom-right
                triangles.push_back(x1); triangles.push_back(y1); // top-right

                // Second triangle: top-right, top-left, bottom-left
                triangles.push_back(x1); triangles.push_back(y1); // top-right
                triangles.push_back(x0); triangles.push_back(y1); // top-left
                triangles.push_back(x0); triangles.push_back(y0); // bottom-left
            }
        }

        return triangles;
    }

    /// @brief Generate triangle vertices for all borders (horizontal and vertical lines)
    /// @return Flat vector of (x, y) coordinates for triangles
    std::vector<float> getBorderTriangles() const
    {
        if (RATIO == 0 || m_border_size_x == 0.0f || m_border_size_y == 0.0f)
        {
            return {}; // No borders
        }

        std::vector<float> triangles;

        // Horizontal borders (between rows)
        for (int row = 0; row < Y - 1; ++row)
        {
            for (int col = 0; col < X; ++col)
            {
                float x = -1.0f + col * (m_square_size_x + m_border_size_x);  // Start at -1
                float y = -1.0f + (row + 1) * m_square_size_y + row * m_border_size_y;  // Start at -1

                float x0 = x;
                float y0 = y;
                float x1 = x + m_square_size_x;
                float y1 = y + m_border_size_y;

                // First triangle
                triangles.push_back(x0); triangles.push_back(y0);
                triangles.push_back(x1); triangles.push_back(y0);
                triangles.push_back(x1); triangles.push_back(y1);

                // Second triangle
                triangles.push_back(x1); triangles.push_back(y1);
                triangles.push_back(x0); triangles.push_back(y1);
                triangles.push_back(x0); triangles.push_back(y0);
            }
        }

        // Vertical borders (between columns)
        for (int row = 0; row < Y; ++row)
        {
            for (int col = 0; col < X - 1; ++col)
            {
                float x = -1.0f + (col + 1) * m_square_size_x + col * m_border_size_x;  // Start at -1
                float y = -1.0f + row * (m_square_size_y + m_border_size_y);  // Start at -1

                float x0 = x;
                float y0 = y;
                float x1 = x + m_border_size_x;
                float y1 = y + m_square_size_y;

                // First triangle
                triangles.push_back(x0); triangles.push_back(y0);
                triangles.push_back(x1); triangles.push_back(y0);
                triangles.push_back(x1); triangles.push_back(y1);

                // Second triangle
                triangles.push_back(x1); triangles.push_back(y1);
                triangles.push_back(x0); triangles.push_back(y1);
                triangles.push_back(x0); triangles.push_back(y0);
            }
        }

        // Border intersections (grid crossing points)
        for (int row = 0; row < Y - 1; ++row)
        {
            for (int col = 0; col < X - 1; ++col)
            {
                float x = -1.0f + (col + 1) * m_square_size_x + col * m_border_size_x;  // Start at -1
                float y = -1.0f + (row + 1) * m_square_size_y + row * m_border_size_y;  // Start at -1

                float x0 = x;
                float y0 = y;
                float x1 = x + m_border_size_x;
                float y1 = y + m_border_size_y;

                // First triangle
                triangles.push_back(x0); triangles.push_back(y0);
                triangles.push_back(x1); triangles.push_back(y0);
                triangles.push_back(x1); triangles.push_back(y1);

                // Second triangle
                triangles.push_back(x1); triangles.push_back(y1);
                triangles.push_back(x0); triangles.push_back(y1);
                triangles.push_back(x0); triangles.push_back(y0);
            }
        }

        return triangles;
    }

    /// @brief Generate all triangles (squares + borders combined)
    /// @return Flat vector of (x, y) coordinates for all triangles
    std::vector<float> getAllTriangles() const
    {
        auto squares = getSquareTriangles();
        auto borders = getBorderTriangles();
        
        squares.insert(squares.end(), borders.begin(), borders.end());
        return squares;
    }

private:
    float m_square_size_x;
    float m_square_size_y;
    float m_border_size_x;
    float m_border_size_y;
};

template <std::size_t N, std::size_t M>
class Shape2D
{
public:
    Shape2D(std::array<float, N> points, std::array<float, M> colors)
        :m_points(std::move(points)), m_colors(std::move(colors))
    {
        static_assert(N*2 == M, "Points and colors must have the same size");
    };
    ~Shape2D(){};

    auto pointsToTriangles() const
    {
        return fanTriangulate<2>(m_points);
    }

    auto colorsToTriangles() const
    {
        return fanTriangulate<4>(m_colors);
    }

    auto pointsFanedSize() const
    {
        return 3*(N-2);
    }

private:
    std::array<float, N> m_points;
    std::array<float, M> m_colors;

    // Works for convex shapes
    template <int stride, auto size> static  std::vector<float> fanTriangulate(const std::array<float, size>& pts)
    {
        if (pts.size() < stride*3) return {}; // less than 3 points (x,y pairs)
        if (pts.size() % stride != 0)
            throw std::runtime_error("Invalid point list: must be even-sized");

        std::vector<float> result;
        const size_t numPoints = pts.size() / stride;

        for (size_t i = 1; i + 1 < numPoints; ++i) {
            // p0
            result.insert(result.end(), pts.begin(), pts.begin() + stride);

            // p(i+1)
            result.insert(result.end(),
                          pts.begin() + (i + 1) * stride,
                          pts.begin() + (i + 2) * stride);

            // p(i)
            result.insert(result.end(),
                          pts.begin() + i * stride,
                          pts.begin() + (i + 1) * stride);
        }

        return result;
    }

};
#endif //PROG2002_GEOMETRICTOOLS_H