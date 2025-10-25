//
// Created by gjermund on 10/15/25.
//

#ifndef PROG2002_SHADER_H
#define PROG2002_SHADER_H
#include "glad/glad.h"
#include <string>
#include <glm/glm.hpp>

class Shader
{
public:
    Shader(const std::string &vertexSrc, const std::string &fragmentSrc);
    ~Shader();

    void Bind() const;
    void Unbind() const;
    void UploadUniformFloat2(const std::string& name, const glm::vec2& vector);

private:
    GLuint VertexShader;
    GLuint FragmentShader;
    GLuint ShaderProgram;

    void CompileShader(GLenum shaderType, const std::string &shaderSrc);
};


#endif //PROG2002_SHADER_H