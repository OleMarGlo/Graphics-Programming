#include "VertexArray.h"

VertexArray::VertexArray()
{
    glGenVertexArrays(1, &m_vertexArrayID);
    glBindVertexArray(m_vertexArrayID);
}

VertexArray::~VertexArray()
{
    glDeleteVertexArrays(1, &m_vertexArrayID);
}

void VertexArray::Bind() const 
{
    glBindVertexArray(m_vertexArrayID);
}

void VertexArray::Unbind() const 
{
    glBindVertexArray(0);
}

void VertexArray::AddVertexBuffer(const std::shared_ptr<VertexBuffer> &vertexBuffer) {
    glBindVertexArray(m_vertexArrayID);
    vertexBuffer->Bind();

    const auto &layout = vertexBuffer->GetLayout();
    const auto &attributes = layout.GetAttributes();
    GLuint offset = 0;

    for (unsigned int i = 0; i < attributes.size(); i++) {
        const auto &attribute = attributes[i];
        glEnableVertexAttribArray(i);
        glVertexAttribPointer(
            i,
            ShaderDataTypeComponentCount(attribute.Type),
            ShaderDataTypeToOpenGLBaseType(attribute.Type), 
            attribute.Normalized ? GL_TRUE : GL_FALSE,
            layout.GetStride(),
            (const void*)(uintptr_t)offset
        );
        offset += attribute.Size;
    }
}

void VertexArray::SetIndexBuffer(const std::shared_ptr<IndexBuffer> &IndexBuffer)
{
    glBindVertexArray(m_vertexArrayID);
    IndexBuffer->Bind();

    IdxBuffer = IndexBuffer;

    glBindVertexArray(0);
}