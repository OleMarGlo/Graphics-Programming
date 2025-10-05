//
// Created by gjermund on 10/4/25.
//

#include "VertexBuffer.h"
#include <iostream>

VertexBuffer::VertexBuffer(const void* vertices, GLsizei size)
{
    glGenBuffers(1, &VertexBufferID);
    Bind();
    glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);
}

VertexBuffer::~VertexBuffer()
{
    Unbind();
    glDeleteBuffers(1, &VertexBufferID);
}


void VertexBuffer::Bind() const
{
    glBindBuffer(GL_ARRAY_BUFFER, VertexBufferID);
}

void VertexBuffer::Unbind()
{
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void VertexBuffer::BufferSubData(GLintptr offset, GLsizeiptr size, const void* data) const
{
    glBufferSubData(GL_ARRAY_BUFFER, offset, size, data);
}
