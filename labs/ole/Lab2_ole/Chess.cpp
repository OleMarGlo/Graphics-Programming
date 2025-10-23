#include "Chess.h"

unsigned Chess::Run() const {
    const long DivisionX = 8, DivisionY = 8;

    const std::string vertexShaderSrc = R"(
        #version 410 core
        layout(location = 0) in vec2 position;
        layout(location = 1) in vec2 selected; 
        out vec2 fragPos;
        out vec2 fragPosSelected;
        void main() {
            gl_Position = vec4(position, 0.0, 1.0);
            fragPos = position;
            fragPosSelected = selected;
        }
    )";

    const std::string fragmentShaderSrc = R"(
    #version 410 core
    in vec2 fragPos;
    out vec4 FragColor;

    uniform vec2 selected;

    void main() {
        int i = int((fragPos.x + 1.0) / 2.0 * 8.0);
        int j = int((fragPos.y + 1.0) / 2.0 * 8.0);
  
        vec3 color;
        if (i == int(selected.x) && j == int(selected.y))
            color = vec3(0.0, 1.0, 0.0); // selected square
        else if ((i + j) % 2 == 0)
            color = vec3(1.0, 1.0, 1.0); // white
        else
           color = vec3(0.0, 0.0, 0.0); // black
        FragColor = vec4(color, 1.0);
      }
    )";

    auto chessBoardShader = std::make_shared<Shader>(vertexShaderSrc, fragmentShaderSrc);
    chessBoardShader->Bind();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    auto grid = GeometricTools::UnitGridGeometry2D<DivisionX, DivisionY>::Vertices;
    auto indices = GeometricTools::UnitGridTopologyTriangles<DivisionX, DivisionY>::indices;

    auto gridIndexBuffer = std::make_shared<IndexBuffer>(indices.data(), indices.size());
    auto gridBufferLayout = BufferLayout({
        {ShaderDataType::Float2, "position"},
    });
    auto gridVertexBuffer = std::make_shared<VertexBuffer>(grid.data(), grid.size() * sizeof(float));
    gridVertexBuffer->SetLayout(gridBufferLayout);

    auto vertexArray = std::make_shared<VertexArray>();
    vertexArray->AddVertexBuffer(gridVertexBuffer);
    vertexArray->SetIndexBuffer(gridIndexBuffer);

    int selected[2] = {0, 0}; // row, col
    bool keyPressedUp = false, keyPressedDown = false, keyPressedLeft = false, keyPressedRight = false;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        glClear(GL_COLOR_BUFFER_BIT);

        vertexArray->Bind();

        int upState = glfwGetKey(window, GLFW_KEY_UP);
        int downState = glfwGetKey(window, GLFW_KEY_DOWN);
        int leftState = glfwGetKey(window, GLFW_KEY_LEFT);
        int rightState = glfwGetKey(window, GLFW_KEY_RIGHT);

        if (upState == GLFW_PRESS && !keyPressedUp) {
            selected[0] = (selected[0] < DivisionY - 1) ? selected[0] + 1 : 0;
            keyPressedUp = true;
        }
        if (upState == GLFW_RELEASE) keyPressedUp = false;

        if (downState == GLFW_PRESS && !keyPressedDown) {
            selected[0] = (selected[0] > 0) ? selected[0] - 1 : DivisionY - 1;
            keyPressedDown = true;
        }
        if (downState == GLFW_RELEASE) keyPressedDown = false;

        if (leftState == GLFW_PRESS && !keyPressedLeft) {
            selected[1] = (selected[1] > 0) ? selected[1] - 1 : DivisionX - 1;
            keyPressedLeft = true;
        }
        if (leftState == GLFW_RELEASE) keyPressedLeft = false;

        if (rightState == GLFW_PRESS && !keyPressedRight) {
            selected[1] = (selected[1] < DivisionX - 1) ? selected[1] + 1 : 0;
            keyPressedRight = true;
        }
        if (rightState == GLFW_RELEASE) keyPressedRight = false;

        // Upload selected square to shader
        chessBoardShader->UploadUniformFloat2("selected", glm::ivec2(selected[1], selected[0]));

        glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, nullptr);

        vertexArray->Unbind();
        glfwSwapBuffers(window);
    }

    return EXIT_SUCCESS;
}
