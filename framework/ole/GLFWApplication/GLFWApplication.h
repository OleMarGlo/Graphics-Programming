#pragma once
#include <iostream>
#include <string>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

class GLFWApplication
{
public:
    GLFWApplication(const std::string& name, const std::string& version);
    ~GLFWApplication();

    virtual unsigned Init();

    virtual unsigned Run();
private:
    std::string name;
    std::string version;
    GLFWwindow* window = nullptr;
};