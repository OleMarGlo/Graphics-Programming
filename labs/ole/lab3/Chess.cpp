#include "Chess.h"
#include <glm/gtc/matrix_transform.hpp>

unsigned Chess::Run() const {
    const long DivisionX = 8, DivisionY = 8;


    const std::string vertexShaderSrc = R"(
        #version 410 core
        layout(location = 0) in vec2 position;
        out vec2 fragPos;
        uniform mat4 u_projection;
        uniform mat4 u_view;
        uniform mat4 u_model;

        void main() {
            gl_Position = u_projection * u_view * u_model * vec4(position, 0.0, 1.0);
            fragPos = position;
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

    float fov = glm::radians(45.0f);
    float aspect = 1.0f;
    float near = 1.0f;
    float far = 10.0f;

    glm::mat4 projectionMatrix = glm::perspective(fov, aspect, near, far);
    glm::vec3 cameraPos   = glm::vec3(0.0f, 0.0f, 5.0f);
    glm::vec3 cameraTarget= glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 cameraUp    = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::mat4 viewMatrix  = glm::lookAt(cameraPos, cameraTarget, cameraUp);

    glm::mat4 modelMatrix = glm::mat4(1.0f);
    modelMatrix = glm::translate(modelMatrix, glm::vec3(0.0f, 0.0f, 0.0f));
    modelMatrix = glm::rotate(modelMatrix, glm::radians(0.0f), glm::vec3(0.0f, 0.0f, 1.0f));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(1.0f, 1.0f, 1.0f));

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

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) cameraPos.z -= 0.15f;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) cameraPos.z += 0.15f;
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) cameraPos.x -= 0.25f;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) cameraPos.x += 0.25f;
        viewMatrix = glm::lookAt(cameraPos, cameraTarget, cameraUp);

        // Upload selected square to shader
        chessBoardShader->UploadUniformFloat2("selected", glm::ivec2(selected[1], selected[0]));

        chessBoardShader->UploadUniformMat4("u_projection", projectionMatrix);
        chessBoardShader->UploadUniformMat4("u_view", viewMatrix);
        chessBoardShader->UploadUniformMat4("u_model", modelMatrix);

        glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, nullptr);

        vertexArray->Unbind();
        glfwSwapBuffers(window);
    }

    return EXIT_SUCCESS;
}
