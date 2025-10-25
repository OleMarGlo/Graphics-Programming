#include "lab3.h"
#include <glm/gtc/matrix_transform.hpp>

unsigned Lab3::Run() const {
    const long DivisionX = 8, DivisionY = 8;

    const std::string cubeVertexShaderSrc = R"(
        #version 410 core
        layout(location = 0) in vec3 position;
        uniform mat4 u_projection;
        uniform mat4 u_view;
        uniform mat4 u_model;

        void main() {
            gl_Position = u_projection * u_view * u_model * vec4(position, 1.0);
        }
    )";

    const std::string cubeFragmentShaderSrc = R"(
        #version 410 core
        out vec4 FragColor;

        void main() {
            FragColor = vec4(0.2, 0.7, 1.0, 1.0);
            
        }
    )";

    auto cubeShader = std::make_shared<Shader>(cubeVertexShaderSrc, cubeFragmentShaderSrc);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    auto cubeVerticies = GeometricTools::UnitCube;
    auto cubeIndicies = GeometricTools::UnitCubeIndices;

    auto cubeIndexBuffer = std::make_shared<IndexBuffer>(cubeIndicies.data(), cubeIndicies.size());
    auto cubeBufferLayout = BufferLayout({
        {ShaderDataType::Float3, "position"},
    });

    auto cubeVertexBuffer = std::make_shared<VertexBuffer>(cubeVerticies.data(), cubeVerticies.size() * sizeof(float));
    cubeVertexBuffer->SetLayout(cubeBufferLayout);

    auto vertexArray = std::make_shared<VertexArray>();
    vertexArray->AddVertexBuffer(cubeVertexBuffer);
    vertexArray->SetIndexBuffer(cubeIndexBuffer);

    glEnable(GL_DEPTH_TEST);

    const std::string vertexShaderSrc = R"(
        #version 410 core
        layout(location = 0) in vec2 position;

        uniform mat4 u_projection;
        uniform mat4 u_view;
        uniform mat4 u_model;

        out vec2 fragPos;

        void main() {
            fragPos = position;
            gl_Position = u_projection * u_view * u_model * vec4(position.x, 0.0, position.y, 1.0);
        }
    )";

    const std::string fragmentShaderSrc = R"(
    #version 410 core
    in vec2 fragPos;
    out vec4 FragColor;

    void main() {
        int i = int((fragPos.x + 1.0) / 2.0 * 8.0);
        int j = int((fragPos.y + 1.0) / 2.0 * 8.0);
  
        vec3 color;
        if ((i + j) % 2 == 0)
            color = vec3(1.0, 1.0, 1.0);
        else
           color = vec3(0.0, 0.0, 0.0); 
        FragColor = vec4(color, 1.0);
      }
    )";

    auto chessBoardShader = std::make_shared<Shader>(vertexShaderSrc, fragmentShaderSrc);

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

    auto chessBoardVertexArray = std::make_shared<VertexArray>();
    chessBoardVertexArray->AddVertexBuffer(gridVertexBuffer);
    chessBoardVertexArray->SetIndexBuffer(gridIndexBuffer);

    int selected[2] = {0, 0}; // row, col

    // ---- Projection and View ----
    float fov = glm::radians(45.0f);
    float aspect = 1.0f;
    float near = 0.1f;
    float far = 100.0f;

    glm::mat4 projectionMatrix = glm::perspective(fov, aspect, near, far);
    glm::vec3 cameraPos = glm::vec3(0.0f, 3.0f, 5.0f);
    glm::vec3 cameraTarget = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::mat4 viewMatrix = glm::lookAt(cameraPos, cameraTarget, cameraUp);

    // ---- Main Loop ----
    float rotationY = 0.0f;
    float rotationX = 0.0f;
    while (!glfwWindowShouldClose(m_window)) {
        glfwPollEvents();
        RenderCommands::Clear();

        // --- Update camera rotation ---
        if (glfwGetKey(m_window, GLFW_KEY_LEFT) == GLFW_PRESS) rotationX -= 0.02f;
        if (glfwGetKey(m_window, GLFW_KEY_RIGHT) == GLFW_PRESS) rotationX += 0.02f;
        if (glfwGetKey(m_window, GLFW_KEY_UP) == GLFW_PRESS) rotationY -= 0.02f;
        if (glfwGetKey(m_window, GLFW_KEY_DOWN) == GLFW_PRESS) rotationY += 0.02f;

        viewMatrix = glm::lookAt(cameraPos, cameraTarget, cameraUp);
        
        // --- Draw chessboard floor ---
        chessBoardShader->Bind();
        chessBoardVertexArray->Bind();

        glm::mat4 boardModel = glm::mat4(1.0f);
        boardModel = glm::translate(boardModel, glm::vec3(0.0f, -0.5f, 0.0f));
        boardModel = glm::scale(boardModel, glm::vec3(5.0f, 1.0f, 5.0f));

        chessBoardShader->UploadUniformMat4("u_projection", projectionMatrix);
        chessBoardShader->UploadUniformMat4("u_view", viewMatrix);
        chessBoardShader->UploadUniformMat4("u_model", boardModel);

        RenderCommands::DrawIndex(chessBoardVertexArray, GL_TRIANGLES);
        chessBoardVertexArray->Unbind();
        chessBoardShader->Unbind();

        // --- Draw cube above floor ---
        
        RenderCommands::SetPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

        vertexArray->Bind();
        cubeShader->Bind();
        glm::mat4 cubeModel = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.5f, 0.0f));
        cubeModel = glm::rotate(cubeModel, rotationX, glm::vec3(0, 1, 0));
        cubeModel = glm::rotate(cubeModel, rotationY, glm::vec3(1, 0, 0));

        cubeShader->UploadUniformMat4("u_projection", projectionMatrix);
        cubeShader->UploadUniformMat4("u_view", viewMatrix);
        cubeShader->UploadUniformMat4("u_model", cubeModel);

        RenderCommands::DrawIndex(vertexArray, GL_TRIANGLES);
        
        vertexArray->Unbind();
        cubeShader->Unbind();

        glfwSwapBuffers(m_window);
    }

    return EXIT_SUCCESS;
}
