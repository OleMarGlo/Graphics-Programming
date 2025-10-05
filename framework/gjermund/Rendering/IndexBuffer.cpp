//
// Created by gjermund on 10/5/25.
//

#include "IndexBuffer.h"
#include <iostream>

IndexBuffer::IndexBuffer(const GLuint* indices, GLsizei count)
    : Count(count)
{
    glGenBuffers(1, &IndexBufferID);
    Bind();
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * sizeof(GLuint), indices, GL_STATIC_DRAW);
}

IndexBuffer::~IndexBuffer()
{
    Unbind();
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
