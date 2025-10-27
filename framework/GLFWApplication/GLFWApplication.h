//
// Created by gjermund on 10/1/25.
//

#ifndef PROG2002_GLFWAPPLICATION_H
#define PROG2002_GLFWAPPLICATION_H
#include <string>

#include "glad/glad.h"
#include "GLFW/glfw3.h"

class GLFWApplication
{
public:
    GLFWApplication(const std::string& name,  const std::string& version);
    virtual ~GLFWApplication();

    // Initialization
    virtual unsigned Init(int width = 800, int height = 600); // Virtual function with default behavior.

    // Run function
    virtual unsigned Run() const = 0; // Pure virtual function that must be redefined.

protected:
    std::string m_name;
    std::string m_version;
    GLFWwindow* m_window{};
};


#endif //PROG2002_GLFWAPPLICATION_H