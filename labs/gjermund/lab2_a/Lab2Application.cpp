//
// Created by gjermund on 10/1/25.
//

#ifdef NEVER


#include "Lab2Application.h"

#include <array>
#include <iostream>
#include <cmath>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <GeometricTools.h>
#include <VertexBuffer.h>

void GLFWErrorCallback(int code, const char *description)
{
    std::cerr << "GLFW Error (0x" << std::hex << code << "): " << description << "\n";
}

void Draw(GLuint* vao, VertexBuffer& position_vbo, VertexBuffer& color_vbo)
{
    glGenVertexArrays(1, vao);
    glBindVertexArray(*vao);

    position_vbo.Bind();
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
    glEnableVertexAttribArray(0);

    color_vbo.Bind();
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 0, nullptr);
    glEnableVertexAttribArray(1);
}


unsigned Lab2Application::Run() const
{
    const auto& positions = GeometricTools::UnitTriangle2D;

    constexpr std::array<float, 3*4> triangleColors = {
        1.0f, 0.0f, 0.0f, 1.0f, // red with full alpha
        0.0f, 1.0f, 0.0f, 1.0f, // green with full alpha
        0.0f, 0.0f, 1.0f, 1.0f  // blue with full alpha
    };

    VertexBuffer tPositionBuffer(&positions, positions.size() * sizeof(float));
    VertexBuffer tColorBuffer(&triangleColors, triangleColors.size() * sizeof(float));

    GLuint tVertexArrayId;

    Draw(&tVertexArrayId, tPositionBuffer,tColorBuffer);

    // -------------------- Square --------------------
    const auto& square = GeometricTools::BadUnitSquare2D;

    constexpr std::array<float, 6*4> squareColors = {
        1.0f, 1.0f, 0.0f, 1.0f, // yellow
        0.0f, 1.0f, 1.0f, 1.0f,  // cyan
        1.0f, 0.0f, 1.0f, 1.0f,   // magenta
        0.5f, 0.5f, 0.5f, 1.0f, // gray
        1.0f, 0.0f, 1.0f, 1.0f,  // magenta
        1.0f, 1.0f, 0.0f, 1.0f // yellow
    };

    GLuint sVertexArrayId;

    VertexBuffer sPositionBuffer(&square, square.size() * sizeof(float));
    VertexBuffer sColorBuffer(&squareColors, squareColors.size() * sizeof(float));

    Draw(&sVertexArrayId, sPositionBuffer, sColorBuffer);

    // -------------------- Pentagon --------------------
    const auto& pentagon = Shape2D(std::array<float, 10>{
    0.0f, 1.0f, -0.9511, 0.3090, -0.5878, -0.8090, 0.5878, -0.8090, 0.9511, 0.3090}, std::array<float, 20>{
        1.0f, 1.0f, 0.0f, 1.0f, // yellow
        0.0f, 1.0f, 1.0f, 1.0f,  // cyan
        1.0f, 0.0f, 1.0f, 1.0f,   // magenta
        1.1f, 1.1f, 1.1f, 1.0f,
        1.1f, 1.1f, 1.1f, 1.0f,
    });

    GLuint pVertexArrayId;

    auto pPoints = pentagon.pointsToTriangles();
    auto pColors = pentagon.colorsToTriangles();

    VertexBuffer pPositionBuffer(pPoints.data(), pPoints.size() * sizeof(float));
    VertexBuffer pColorBuffer(pColors.data(), pColors.size() * sizeof(float));

    Draw(&pVertexArrayId, pPositionBuffer, pColorBuffer);

    auto grid = UnitGridGeometryOld<7, 5>();
    auto points = grid.getAllTriangles();

    std::vector<float> colors;
    colors.reserve(points.size() / 2 * 4); // Each vertex needs 4 color components (RGBA)

    // Define two alternating colors for squares
    constexpr std::array<float, 4> color1 = {0.0f, 0.0f, 0.0f, 0.5f}; // Black
    constexpr std::array<float, 4> color2 = {1.0f, 1.0f, 1.0f, 0.5f}; // White
    constexpr std::array<float, 4> red = {1.0f, 0.0f, 0.0f, 1.0f};  // Red for borders

    // Get separate geometry for squares and borders
    auto squareTriangles = grid.getSquareTriangles();
    auto borderTriangles = grid.getBorderTriangles();

    // Color the squares with alternating colors
    int numSquareVertices = squareTriangles.size() / 2; // Divide by 2 because each vertex is (x, y)
    int squareIndex = 0;
    
    for (int i = 0; i < numSquareVertices; ++i)
    {
        // Each square has 6 vertices (2 triangles)
        // Determine which square we're on
        int currentSquare = i / 6;
        
        // Alternate colors in a checkerboard pattern
        // For a 5x5 grid: row = currentSquare / 5, col = currentSquare % 5
        int row = currentSquare / 5;
        int col = currentSquare % 5;
        bool useColor1 = (row + col) % 2 == 0;
        
        const auto& currentColor = useColor1 ? color1 : color2;
        
        // Add RGBA for this vertex
        colors.insert(colors.end(), currentColor.begin(), currentColor.end());
    }

    // Color all border vertices white
    int numBorderVertices = borderTriangles.size() / 2;
    for (int i = 0; i < numBorderVertices; ++i)
    {
        colors.insert(colors.end(), red.begin(), red.end());
    }

    GLuint gVertexArrayId;

    VertexBuffer gPositionBuffer(points.data(), points.size() * sizeof(float));
    VertexBuffer gColorBuffer(colors.data(), colors.size() * sizeof(float));

    Draw(&gVertexArrayId, gPositionBuffer, gColorBuffer);

    const std::string vertexShaderSrc = R"(
        #version 430 core

        layout(location = 0) in vec2 position;
        layout(location = 1) in vec4 color;

        out vec4 vertexColor; // Pass color to fragment shader

        void main()
        {
            gl_Position = vec4(position, 0.0, 1.0); // Homogeneous coordinates 3D+1
            vertexColor = color; // Pass the color through
        }
)";

    const std::string fragmentShaderSrc = R"(
#version 430 core

in vec4 vertexColor; // Receive color from vertex shader
out vec4 color;

void main()
{
    color = vertexColor; // Use the interpolated vertex color with alpha
}
)";

    // Compile the vertex shader
    auto vertexShader = glCreateShader(GL_VERTEX_SHADER);
    const GLchar *vss = vertexShaderSrc.c_str();
    glShaderSource(vertexShader, 1, &vss, nullptr);
    glCompileShader(vertexShader);

    // Compile the fragment shader
    auto fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    const GLchar *fss = fragmentShaderSrc.c_str();
    glShaderSource(fragmentShader, 1, &fss, nullptr);
    glCompileShader(fragmentShader);

    // Create a shader program
    auto shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);

    glLinkProgram(shaderProgram);

    // Shader objects can be deleted once they
    // have been linked in a shader program
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    glUseProgram(shaderProgram);

    glClearColor(0.5f, 0.0f, 0.2f, 1.0f);

    // Enable blending
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    while (!glfwWindowShouldClose(m_window))
    {
        glfwPollEvents();
        // Keep the application running
        glClear(GL_COLOR_BUFFER_BIT);

        // Draw square (2 triangles = 6 vertices)
        glBindVertexArray(sVertexArrayId);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        // Draw triangle
        glBindVertexArray(tVertexArrayId);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        // Draw pentagon
        glBindVertexArray(pVertexArrayId);
        glDrawArrays(GL_TRIANGLES, 0, 9);

        // Draw grid
        glBindVertexArray(gVertexArrayId);
        glDrawArrays(GL_TRIANGLES, 0, grid.getAllTriangles().size() / 2);

        glfwSwapBuffers(m_window);

        static float time = 0.0f;
        time += 0.01f;

        // Animate the triangle's first vertex color (red component)
        float newColor[4] = {
            (sin(time) + 1.0f) / 2.0f, // R: animate between 0 and 1
            0.0f,                      // G
            0.0f,                      // B
            1.0f                       // A
        };

        // Update only the color part of the first vertex in the triangle VBO
        tColorBuffer.Bind();
        tColorBuffer.BufferSubData(0, sizeof(newColor), newColor);
    }
    return EXIT_SUCCESS;
}

#endif