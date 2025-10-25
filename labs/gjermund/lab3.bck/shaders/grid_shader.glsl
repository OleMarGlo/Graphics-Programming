#version 330 core

// --- Vertex shader ---
layout(location = 0) in vec2 aPos; // expects UnitGridGeometry positions in [-1,1]
out vec2 v_pos;

void main()
{
    v_pos = aPos;
    gl_Position = vec4(aPos, 0.0, 1.0);
}
