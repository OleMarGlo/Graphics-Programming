namespace RenderCommands
{
  inline void Clear(GLuint mode = GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT)
  {
    glClear(mode);
  }

  inline void SetPolygonMode(GLenum face, GLenum mode)
  {
    glPolygonMode(face, mode);
  }

  inline void DrawIndex(const std::shared_ptr<VertexArray>& vao, GLenum primitive)
  {
    glDrawElements(primitive, vao->GetIndexBuffer()->GetCount(), GL_UNSIGNED_INT, nullptr);
  }

  inline void SetClearColor(const glm::vec4& color)
  {
    glClearColor(color.r, color.g, color.b, color.a);
  }

  inline void SetWireframeMode(GLenum face, GLenum mode)
  {
    glPolygonMode(face, mode);
  }

  inline void SetSolidMode(GLenum face, GLenum mode)
  {
    glPolygonMode(face, mode);
  }
}
