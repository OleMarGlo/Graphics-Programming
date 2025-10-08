#ifndef BUFFERATTRIBUTE_H
#define BUFFERATTRIBUTE_H

#include <string>

struct BufferAttribute {
    // Constructor
    BufferAttribute(ShaderDataType type, const std::string &name, GLboolean normalized = false)
        : Name(name), Type(type), Size(ShaderDataTypeSize(type)), Offset(0),
            Normalized(normalized) {}

    std::string Name;
    ShaderDataType Type;
    GLuint Size;
    GLuint Offset;
    GLboolean Normalized;
};

#endif // BUFFERATTRIBUTE_H
