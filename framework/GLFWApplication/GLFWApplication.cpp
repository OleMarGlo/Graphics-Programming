//
// Created by gjermund on 10/1/25.
//

#include "GLFWApplication.h"

#include <iostream>

#include "glad/glad.h"
#include "GLFW/glfw3.h"

GLFWApplication::GLFWApplication(const std::string& name, const std::string& version)
    : m_name(name), m_version(version)
{

}

GLFWApplication::~GLFWApplication()
{
    glfwDestroyWindow(m_window);
    glfwTerminate();
};

void GLFWErrorCallback(int code, const char *description)
{
    std::cerr << "GLFW Error (0x" << std::hex << code << "): " << description << "\n";
}


/*
 * Initializes and creates a window
 */
unsigned GLFWApplication::Init(int width, int height)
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

    m_window = glfwCreateWindow(width, height, m_name.c_str(), nullptr, nullptr);
    if (m_window == nullptr)
    {
        std::cerr << "Failed to create GLFW window." << std::endl;
        glfwTerminate();
        std::cin.get();
        return EXIT_FAILURE;
    }

    glfwMakeContextCurrent(m_window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        glfwDestroyWindow(m_window);
        glfwTerminate();
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

