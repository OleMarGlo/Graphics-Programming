#include "GLFWApplication.h"
#include "GeometricTools.h"
#include "VertexBuffer/VertexBuffer.h"
#include "IndexBuffer/IndexBuffer.h"
#include "VertexArray/VertexArray.h"
#include "BufferAttribute/BufferAttribute.h"
#include "BufferLayout/BufferLayout.h"
#include "Shaders/Shader.h"
#include "RenderCommands.h"
#include "TextureManager/TextureManager.h"
#include "OrthographicCamera.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/common.hpp>
class Lab4 : public GLFWApplication {
public:
    Lab4(const std::string& name, const std::string& version)
        : GLFWApplication(name, version) {}

    unsigned Run() const override;

    GLuint LoadTexture(const std::string& filepath, GLuint slot) const;
    GLuint LoadCubemap(const std::string& filepath, GLuint slot) const;
};