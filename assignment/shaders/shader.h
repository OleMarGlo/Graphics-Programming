#ifndef __SQUARE_H_
#define __SQUARE_H_

#include <string>
    
    const std::string cubeVertexShaderSrc = R"(
        #version 430 core
        layout(location = 0) in vec3 position;
        layout(location = 1) in vec2 texCoord;

        uniform mat4 u_projection;
        uniform mat4 u_view;
        uniform mat4 u_model;

        out vec2 v_TexCoord;

        void main() {
            v_TexCoord = texCoord;
            gl_Position = u_projection * u_view * u_model * vec4(position, 1.0);
        }
    )";

    const std::string cubeFragmentShaderSrc = R"(
        #version 430 core
        out vec4 FragColor;

        in vec2 v_TexCoord;

        uniform sampler2D u_texture;
        uniform vec3 u_color;
        uniform bool u_useTexture;

        void main() {
            if (u_useTexture) {
                vec4 texColor = texture(u_texture, v_TexCoord);
                FragColor = texColor * vec4(u_color, 1.0);
            } else {
                FragColor = vec4(u_color, 1.0);
            }
        }
    )";

    const std::string boardVertexShader = R"(
        #version 430 core
        layout(location = 0) in vec2 position;
        layout(location = 1) in vec2 texCoord;

        uniform mat4 u_projection;
        uniform mat4 u_view;
        uniform mat4 u_model;

        out vec2 fragPos;
        out vec2 fragTexCoord;

        void main() {
            fragPos = position;
            fragTexCoord = texCoord;
            gl_Position = u_projection * u_view * u_model * vec4(position.x, 0.0, position.y, 1.0);
        }
    )";

    const std::string boardFragmentShader = R"(
        #version 430 core

        in vec2 fragPos;
        in vec2 fragTexCoord;

        out vec4 FragColor;

        uniform vec2 u_selected;
        uniform sampler2D u_texture;
        uniform bool u_useTexture;

        void main() {
            int i = int((fragPos.x + 1.0) * 4.0);
            int j = int((fragPos.y + 1.0) * 4.0);

            vec3 checkerColor = ((i + j) % 2 == 0) ? vec3(1.0) : vec3(0.0);
            vec4 baseColor;
            
            if (u_useTexture) {
                vec4 texColor = texture(u_texture, fragTexCoord);
                baseColor = mix(vec4(checkerColor, 1.0), texColor, 0.5);
            } else {
                baseColor = vec4(checkerColor, 1.0);
            }

            if (i == int(u_selected.x) && j == int(u_selected.y)) {
                FragColor = mix(baseColor, vec4(0.0, 1.0, 0.0, 1.0), 0.5);
            } else {
                FragColor = baseColor;
            }
        }
    )";

#endif // __SQUARE_H_