//
// Created by gjermund on 10/5/25.
//

#include "VertexArray.h"
#include <iostream>

VertexArray::VertexArray()
{
    glGenVertexArrays(1, &m_vertexArrayID);
    Bind();
}

VertexArray::~VertexArray()
{
    glBindVertexArray(0);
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

void VertexArray::AddVertexBuffer(const std::shared_ptr<VertexBuffer>& vertexBuffer)
{
    // Bind VAO first - this is crucial!
    Bind();
    
    // Bind the vertex buffer
    vertexBuffer->Bind();
    
    // Get the layout from the vertex buffer
    const auto& layout = vertexBuffer->GetLayout();
    const auto& attributes = layout.GetAttributes();
    
    // Calculate the starting attribute index based on how many buffers we already have
    GLuint attributeIndex = 0;
    for (const auto& vb : VertexBuffers)
    {
        attributeIndex += vb->GetLayout().GetAttributes().size();
    }
    
    // Set up vertex attributes for this buffer
    for (const auto& attribute : attributes)
    {
        glEnableVertexAttribArray(attributeIndex);

        GLenum glType = ShaderDataTypeToOpenGLBaseType(attribute.Type);
        GLint componentCount = ShaderDataTypeComponentCount(attribute.Type);
        
        glVertexAttribPointer(
            attributeIndex,
            componentCount,
            glType,
            attribute.Normalized,
            layout.GetStride(),
            reinterpret_cast<const void*>(static_cast<uintptr_t>(attribute.Offset))
        );
        
        attributeIndex++;
    }
    
    // Store the shared_ptr in the vector (keeps the buffer alive)
    VertexBuffers.push_back(vertexBuffer);
}

void VertexArray::SetIndexBuffer(const std::shared_ptr<IndexBuffer>& indexBuffer)
{
    Bind();
    indexBuffer->Bind();
    IdxBuffer = indexBuffer;
}




