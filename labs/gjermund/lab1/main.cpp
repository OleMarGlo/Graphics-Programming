#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <cstdlib>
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

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();
        // Keep the application running
        std::cout << "Hello OpenGL";
    }

    // Terminate if
    glfwDestroyWindow(window);
    glfwTerminate();
    return EXIT_SUCCESS;
}
