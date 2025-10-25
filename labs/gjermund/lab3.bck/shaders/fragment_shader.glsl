#version 430 core

in vec4 vertexColor; // Receive color from vertex shader
out vec4 color;

void main()
{
    color = vertexColor; // Use the interpolated vertex color with alpha
}