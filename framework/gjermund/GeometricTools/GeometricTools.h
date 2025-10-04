//
// Created by gjermund on 10/4/25.
//

#ifndef PROG2002_GEOMETRICTOOLS_H
#define PROG2002_GEOMETRICTOOLS_H
#include <array>
#include <utility>
#include <vector>
#include <stdexcept>

namespace GeometricTools
{
    constexpr std::array<float, 3*2> UnitTriangle2D = {-0.5f, -0.5f, 0.5f, -0.5f, 0.0f, 0.5f};
    constexpr std::array<float, 6*2> UnitSquare2D = {-0.5f, -0.5f, 0.5f, -0.5f, 0.5f, 0.5f, -0.5f, 0.5f, 0.5f, 0.5f, -0.5f, -0.5f};
    /// @tparam X Number of lines in the x direction
    /// @tparam Y Number of lines in the y direction
    /// @tparam RATIO Size of the border in comparison to the squares. (1/RATIO), 0 = No border
    template <int X, int Y, int RATIO = 100>
    std::vector<float> UnitGridGeometry()
    {
        if (RATIO == 0)
        {

        };
    };

}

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