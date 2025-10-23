#include "GLFWApplication.h"
#include "GeometricTools.h"
#include "VertexBuffer/VertexBuffer.h"
#include "IndexBuffer/IndexBuffer.h"
#include "VertexArray/VertexArray.h"
#include "BufferAttribute/BufferAttribute.h"
#include "BufferLayout/BufferLayout.h"
#include "Shaders/Shader.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/common.hpp>

class Chess : public GLFWApplication {
public:
    Chess(const std::string& name, const std::string& version)
        : GLFWApplication(name, version) {}

    unsigned Run() const override;
};