#include "GLFWApplication.h"
#include "GeometricTools.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

class Application : public GLFWApplication {
public:
    Application(const std::string& name, const std::string& version)
        : GLFWApplication(name, version) {};
    unsigned Run() const override;
};
