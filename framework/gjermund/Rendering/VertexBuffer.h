//
// Created by gjermund on 10/4/25.
//

#ifndef PROG2002_VERTEXBUFFER_H
#define PROG2002_VERTEXBUFFER_H


#include <glad/glad.h>

#include "BufferLayout.h"

class VertexBuffer
{
public:
    // Constructor: initializes the VertexBuffer with a data buffer and its size.
    // Note that the buffer is bound upon construction.
    VertexBuffer(const void *vertices, GLsizei size);
    ~VertexBuffer();

    // Bind the VertexBuffer
    void Bind() const;

    // Unbind the VertexBuffer
    static void Unbind() ;

    // Fill a specific segment of the buffer specified by an offset and size with data.
    void BufferSubData(GLintptr offset, GLsizeiptr size, const void *data) const;

    const BufferLayout& GetLayout() const {return Layout;}
    void SetLayout(const BufferLayout& layout) {Layout = layout;}

private:
    GLuint VertexBufferID;
    BufferLayout Layout;
};



#endif //PROG2002_VERTEXBUFFER_H