#include "Shader.h"
#include <glm/gtc/type_ptr.hpp>

Shader::Shader(const std::string &vertexSrc, const std::string &fragmentSrc)
{
    CompileShader(GL_VERTEX_SHADER, vertexSrc);
    CompileShader(GL_FRAGMENT_SHADER, fragmentSrc);

    ShaderProgram = glCreateProgram();
    glAttachShader(ShaderProgram, VertexShader);
    glAttachShader(ShaderProgram, FragmentShader);
    glLinkProgram(ShaderProgram);

    GLint success;
    glGetProgramiv(ShaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(ShaderProgram, 512, nullptr, infoLog);
        std::cerr << "Shader program linking failed:\n" << infoLog << std::endl;
    }

    glDeleteShader(VertexShader);
    glDeleteShader(FragmentShader);
}

Shader::~Shader()
{
    glDeleteProgram(ShaderProgram);
}

void Shader::Bind() const
{
    glUseProgram(ShaderProgram);
}

void Shader::Unbind() const
{
    glUseProgram(0);
}

void Shader::UploadUniformFloat(const std::string& name, float value)
{
    GLint location = glGetUniformLocation(ShaderProgram, name.c_str());
    glUniform1f(location, value);
}

void Shader::UploadUniformFloat2(const std::string& name, const glm::vec2& vector)
{
    GLint location = glGetUniformLocation(ShaderProgram, name.c_str());
    glUniform2f(location, vector.x, vector.y);
}

void Shader::UploadUniformFloat3(const std::string& name, const glm::vec3& vector)
{
    GLint location = glGetUniformLocation(ShaderProgram, name.c_str());
    glUniform3f(location, vector.x, vector.y, vector.z);
}

void Shader::UploadUniformMat4(const std::string& name, const glm::mat4& matrix)
{
    GLint location = glGetUniformLocation(ShaderProgram, name.c_str());
    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(matrix));
}

void Shader::UploadUniformFloat4(const std::string& name, const glm::vec4& vector)
{
    GLint location = glGetUniformLocation(ShaderProgram, name.c_str());
    glUniform4f(location, vector.r, vector.g, vector.b, vector.a);
}

void Shader::CompileShader(GLenum shaderType, const std::string &compileSrc)
{
    GLuint shader = glCreateShader(shaderType);
    const GLchar* src = compileSrc.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::cerr << "Vertex shader compilation failed:\n" << infoLog << std::endl;
    }

    if(shaderType == GL_VERTEX_SHADER) VertexShader = shader;
    else if (shaderType == GL_FRAGMENT_SHADER) FragmentShader = shader;
}

void Shader::UploadUniformInt(const std::string& name, int value)
{
    GLint location = glGetUniformLocation(ShaderProgram, name.c_str());
    glUniform1i(location, value);
}