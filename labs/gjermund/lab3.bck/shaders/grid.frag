// glsl
#version 330 core

// --- Fragment shader ---
/*
  Uniforms:
    u_cells      - number of cells in x and y (e.g. ivec2(X,Y))
    u_colorA/B   - two checker colors
*/
uniform vec2 u_cells = vec2(8.0,8.0);
uniform vec3 u_colorA = vec3(0.9, 0.9, 0.9);
uniform vec3 u_colorB = vec3(0.2, 0.2, 0.2);
uniform vec2 u_pos = vec2(0.0, 0.0);

in vec2 v_pos;
out vec4 FragColor;

void main()
{
    // Map from [-1,1] to [0,1]
    vec2 norm = (v_pos + 1.0) * 0.5;

    // Compute which cell we're in
    vec2 cellPosF = norm * vec2(u_cells);
    ivec2 cell = ivec2(floor(cellPosF));
    if (floor(u_pos)==cell){
        FragColor = vec4(1.0, 0.0, 0.0, 1.0);
        return;
    }

    // Checker parity
    int parity = (cell.x + cell.y) & 1;

    vec3 baseCol = (parity == 0) ? u_colorA : u_colorB;

    FragColor = vec4(baseCol, 1.0);
}
