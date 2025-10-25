#pragma once

#include <string>
#include <iostream>
#include <glad/glad.h>
#include <GL/gl.h>
#include <glm/glm.hpp>

class Shader
{
public:
  Shader(const std::string &vertexSrc, const std::string &fragmentSrc);
  ~Shader();

  void Bind() const;
  void Unbind() const;
  void UploadUniformFloat(const std::string& name, float value);
  void UploadUniformFloat2(const std::string& name, const glm::vec2& vector);
  void UploadUniformFloat3(const std::string& name, const glm::vec3& vector);
  void UploadUniformFloat4(const std::string& name, const glm::vec4& vector);
  void UploadUniformMat4(const std::string& name, const glm::mat4& matrix);
  void UploadUniformInt(const std::string& name, int value);

private:
  GLuint VertexShader;
  GLuint FragmentShader;
  GLuint ShaderProgram;

  void CompileShader(GLenum shaderType, const std::string &shaderSrc);
};
