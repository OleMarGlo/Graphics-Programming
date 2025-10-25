#ifdef NEVER

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <cstdlib>
#include <cmath>
#include <ios>
#include <iostream>
void GLFWErrorCallback(int code, const char *description)
{
    std::cerr << "GLFW Error (0x" << std::hex << code << "): " << description << "\n";
}

int main(int argc, char **argv)
{

    glfwSetErrorCallback(GLFWErrorCallback);
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW." << std::endl;
        std::cin.get();
        return EXIT_FAILURE;
    }

    glfwWindowHint(GLFW_RESIZABLE, false);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    auto window = glfwCreateWindow(800, 600, "Hello world", nullptr, nullptr);
    if (window == nullptr)
    {
        std::cerr << "Failed to create GLFW window." << std::endl;
        glfwTerminate();
        std::cin.get();
        return EXIT_FAILURE;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return EXIT_FAILURE;
    }

    float triangle[3 * 6] = {
        // 3 vertices x (2 position + 4 color components)
        // positions    // colors (RGBA)
        -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 1.0f, // red with full alpha
        0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 1.0f,  // green with 80% alpha
        0.0f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f    // blue with 60% alpha
    };

    // Create a vertex array
    GLuint tVertexArrayId;
    glGenVertexArrays(1, &tVertexArrayId);
    glBindVertexArray(tVertexArrayId);

    // Create a vertex buffer
    GLuint tVertexBufferId;
    glGenBuffers(1, &tVertexBufferId);
    glBindBuffer(GL_ARRAY_BUFFER, tVertexBufferId);

    // Populate the vertex buffer
    glBufferData(GL_ARRAY_BUFFER, sizeof(triangle), triangle, GL_STATIC_DRAW);

    // Set the layout of the bound buffer
    // Position attribute (location = 0)
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 6, (void *)0);
    glEnableVertexAttribArray(0);

    // Color attribute (location = 1)
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(float) * 6, (void *)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Create VAO and VBO for the square
    GLuint sVertexArrayId, sVertexBufferId;

    float square[6 * 6] = {
        // 6 vertices x (2 position + 4 color components)
        // First triangle: bottom-left, bottom-right, top-right
        -0.5f, -0.5f, 1.0f, 1.0f, 0.0f, 1.0f, // yellow
        0.5f, -0.5f, 0.0f, 1.0f, 1.0f, 1.0f,  // cyan
        0.5f, 0.5f, 1.0f, 0.0f, 1.0f, 1.0f,   // magenta

        // Second triangle: top-right, top-left, bottom-left
        0.5f, 0.5f, 1.0f, 0.0f, 1.0f, 1.0f,  // magenta
        -0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 1.0f, // gray
        -0.5f, -0.5f, 1.0f, 1.0f, 0.0f, 1.0f // yellow
    };

    // Set up square VAO
    glGenVertexArrays(1, &sVertexArrayId);
    glBindVertexArray(sVertexArrayId);

    // Create and bind square VBO
    glGenBuffers(1, &sVertexBufferId);
    glBindBuffer(GL_ARRAY_BUFFER, sVertexBufferId);
    glBufferData(GL_ARRAY_BUFFER, sizeof(square), square, GL_STATIC_DRAW);

    // Set up square vertex attributes
    // Position attribute (location = 0)
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 6, (void *)0);
    glEnableVertexAttribArray(0);

    // Color attribute (location = 1)
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(float) * 6, (void *)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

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
    glAttachShader(shalocationderProgram, vertexShader);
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

    while (!glfwWindowShouldClose(window))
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

        glfwSwapBuffers(window);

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
        glBindBuffer(GL_ARRAY_BUFFER, tVertexBufferId);
        glBufferSubData(GL_ARRAY_BUFFER, 2 * sizeof(float), sizeof(newColor), newColor);
    }

    // Terminate if
    glfwDestroyWindow(window);
    glfwTerminate();
    return EXIT_SUCCESS;
}

#endif