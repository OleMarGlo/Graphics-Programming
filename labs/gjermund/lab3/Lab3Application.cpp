//
// Created by gjermund on 10/5/25.
//

#include "Lab3Application.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>
#include "VertexBuffer.h"
#include "VertexArray.h"
#include "GeometricTools.h"
#include "IndexBuffer.h"

std::string ReadShaderFile(const std::string& filepath)
{
    std::ifstream file(filepath);
    if (!file.is_open())
    {
        std::cerr << "Failed to open shader file: " << filepath << std::endl;
        return "";
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

std::vector<float> interLeave(const std::vector<float>& pos, int posStride,
                              const std::vector<float>& color, int colorStride)
{
    // Number of vertices
    if (posStride <= 0 || colorStride <= 0) return {};
    if (pos.size() % posStride != 0 || color.size() % colorStride != 0) return {};

    size_t vertexCountPos = pos.size() / posStride;
    size_t vertexCountColor = color.size() / colorStride;

    if (vertexCountPos != vertexCountColor) {
        std::cerr << "Position/color vertex count mismatch\n";
        return {};
    }

    std::vector<float> result;
    result.reserve(pos.size() + color.size());

    for (size_t v = 0; v < vertexCountPos; ++v)
    {
        // Copy position components
        for (int j = 0; j < posStride; ++j)
            result.push_back(pos[v * posStride + j]);

        // Copy color components
        for (int j = 0; j < colorStride; ++j)
            result.push_back(color[v * colorStride + j]);
    }

    return result;
}


unsigned Lab3Application::Run() const
{
    const auto& square = GeometricTools::UnitSquare2D;

    constexpr std::array<GLuint, 6> indexData = {
        0, 1, 2,
        2, 3, 0
    };

    constexpr std::array<float, 4*4> colors = {
        1.0f, 1.0f, 0.0f, 1.0f, // yellow
        0.0f, 1.0f, 1.0f, 1.0f,  // cyan
        1.0f, 0.0f, 1.0f, 1.0f,   // magenta
        0.5f, 0.5f, 0.5f, 1.0f, // gray
    };

    auto interleavedSquare = interLeave(std::vector(square.begin(), square.end()), 2, std::vector(colors.begin(), colors.end()), 4);
    auto vao = std::make_shared<VertexArray>();
    auto squareBufferLayout = BufferLayout({
        {ShaderDataType::Float2, "position"},
        {ShaderDataType::Float4, "color"}
    });
    auto vbo = std::make_shared<VertexBuffer>(interleavedSquare.data(), interleavedSquare.size()*sizeof(float));
    vbo->SetLayout(squareBufferLayout);
    vao->AddVertexBuffer(vbo);
    auto ibo = std::make_shared<IndexBuffer>(indexData.data(), indexData.size()*sizeof(GLuint));
    vao->SetIndexBuffer(ibo);
    vao->Unbind();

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

    vao->Bind(); // We only use one vao so it is never rebound
    while (!glfwWindowShouldClose(m_window))
    {
        glfwPollEvents();
        // Keep the application running
        glClear(GL_COLOR_BUFFER_BIT);

        glDrawElements(GL_TRIANGLES, vao->GetIndexBuffer()->GetCount(), GL_UNSIGNED_INT, nullptr);

        glfwSwapBuffers(m_window);

        static float time = 0.0f;
        time += 0.01f;

        float newColor[4] = {
            (std::sinf(time) + 1.0f) / 2.0f, // R: animate between 0 and 1
            1.0f,                      // G
            0.0f,                      // B
            1.0f                       // A
        };

        // Update only the color part of the first vertex in the triangle VBO
        vbo->Bind();
        vbo->BufferSubData(vbo->GetLayout().GetAttributes()[1].Offset*sizeof(float), sizeof(newColor), newColor);
    }
    return EXIT_SUCCESS;
}
