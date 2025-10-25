#include "IndexBuffer.h"

IndexBuffer::IndexBuffer(GLuint *indices, GLsizei count)
{
    glGenBuffers(1, &IndexBufferID);
    
    this->Bind();
    
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * sizeof(GLuint), indices, GL_STATIC_DRAW);
    
    this->Count = count;
}

IndexBuffer::~IndexBuffer()
{
    this->Unbind();
    glDeleteBuffers(1, &IndexBufferID);
}

void IndexBuffer::Bind() const
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IndexBufferID);
}

void IndexBuffer::Unbind() const
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}