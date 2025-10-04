#include "GLFWApplication.h"

GLFWApplication::GLFWApplication(const std::string& name, const std::string& version)
{
    this->name = name;
    this->version = version;
}

unsigned GLFWApplication::Init()
{
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        glfwTerminate();
        return EXIT_FAILURE;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    this->window = glfwCreateWindow(640, 480, name.c_str(), NULL, NULL);
    if (window == nullptr) {
        std::cerr << "Failed to initialize window" << std::endl;
        glfwTerminate();
        return EXIT_FAILURE;
    }

    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize glad" << std::endl;
        glfwTerminate();
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

unsigned GLFWApplication::Run()
{
    return 1;
}