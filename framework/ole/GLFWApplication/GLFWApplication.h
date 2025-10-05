#pragma once
#include <iostream>
#include <string>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

class GLFWApplication
{
public:
    GLFWApplication(const std::string& name, const std::string& version);
    ~GLFWApplication() {
        glfwTerminate();
    }
    virtual unsigned Init();

    virtual unsigned Run() const = 0; // Pure virtual function that must be redefined.
protected:
    std::string name;
    std::string version;
    GLFWwindow* window = nullptr;
};