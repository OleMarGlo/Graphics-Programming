#include "Application.h"

unsigned Application::Run() const 
{
    const long DivisionX = 8, DivisionY = 8;
    const std::string vertexShaderSrc = R"(
        #version 430 core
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
        #version 430 core
        in vec2 fragPos;
        out vec4 FragColor;

        uniform vec2 u_selected;

        void main() {
            int i = int((fragPos.x + 1.0) * 4.0);
            int j = int((fragPos.y + 1.0) * 4.0);

            if (i == int(u_selected.x) && j == int(u_selected.y)) {
                FragColor = vec4(0.0, 1.0, 0.0, 1.0);
            } else {
                vec3 color = ((i + j) % 2 == 0) ? vec3(1.0) : vec3(0.0);
                FragColor = vec4(color, 1.0);
            }
        }
    )";


    auto chessBoardShader = std::make_shared<Shader>(vertexShaderSrc, fragmentShaderSrc);
    
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_DEPTH_TEST);

    PerspectiveCamera::Frustrum frustrum = {45.0f, -1.0f, 1.0f, 1.0f, -10.0f};
    PerspectiveCamera camera(frustrum, 
        glm::vec3(0.0f, 3.0f, 5.0f),
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f)
    );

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

    int selected[2] = {DivisionX - 1, DivisionY - 1}; // row, col
    bool keyPressedUp = false, keyPressedDown = false, keyPressedLeft = false, keyPressedRight = false;

    float orbitAngle = 0.0f;
    float orbitRadius = 5.0f;
    float zoom = 1.0f;

    while (!glfwWindowShouldClose(m_window)) {
        glfwPollEvents();
        RenderCommands::Clear();

        if (glfwGetKey(m_window, GLFW_KEY_Q) == GLFW_PRESS) 
            glfwSetWindowShouldClose(m_window, true);

        RenderCommands::SetPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        RenderCommands::SetSolidMode(GL_FRONT_AND_BACK, GL_FILL);

        if (glfwGetKey(m_window, GLFW_KEY_W) == GLFW_PRESS) {
            zoom -= 0.05f; 
            if (zoom < 0.3f) zoom = 0.3f;
        }
        if (glfwGetKey(m_window, GLFW_KEY_S) == GLFW_PRESS) {
            zoom += 0.05f;
            if (zoom > 5.0f) zoom = 5.0f; 
        }
        if (glfwGetKey(m_window, GLFW_KEY_A) == GLFW_PRESS) orbitAngle -= 0.02f;
        if (glfwGetKey(m_window, GLFW_KEY_D) == GLFW_PRESS) orbitAngle += 0.02f;

        float camX = sin(orbitAngle) * orbitRadius * zoom;
        float camZ = cos(orbitAngle) * orbitRadius * zoom;
        camera.SetPosition(glm::vec3(camX, zoom + 2.0f, camZ));

        chessBoardShader->Bind();
        chessBoardVertexArray->Bind();

        glm::mat4 modelMatrix = glm::mat4(1.0f);

        modelMatrix = glm::translate(modelMatrix, glm::vec3(0.0f, -0.5f, 0.0f));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(2.0f, 0.0f, 2.0f));

        chessBoardShader->UploadUniformMat4("u_projection", camera.GetProjectionMatrix());
        chessBoardShader->UploadUniformMat4("u_view", camera.GetViewMatrix());
        chessBoardShader->UploadUniformMat4("u_model", modelMatrix);

        int upState = glfwGetKey(m_window, GLFW_KEY_UP);
        int downState = glfwGetKey(m_window, GLFW_KEY_DOWN);
        int leftState = glfwGetKey(m_window, GLFW_KEY_LEFT);
        int rightState = glfwGetKey(m_window, GLFW_KEY_RIGHT);

        if (upState == GLFW_PRESS && !keyPressedUp) {
            selected[0] = (selected[0] > 0) ? selected[0] - 1 : DivisionY - 1;
            keyPressedUp = true;
        }
        if (upState == GLFW_RELEASE) keyPressedUp = false;

        if (downState == GLFW_PRESS && !keyPressedDown) {
            selected[0] = (selected[0] < DivisionY - 1) ? selected[0] + 1 : 0;
            keyPressedDown = true;
        }
        if (downState == GLFW_RELEASE) keyPressedDown = false;

        if (leftState == GLFW_PRESS && !keyPressedLeft) {
            selected[1] = (selected[1] < DivisionX - 1) ? selected[1] + 1 : 0;
            keyPressedLeft = true;
        }
        if (leftState == GLFW_RELEASE) keyPressedLeft = false;

        if (rightState == GLFW_PRESS && !keyPressedRight) {
            selected[1] = (selected[1] > 0) ? selected[1] - 1 : DivisionX - 1;
            keyPressedRight = true;
        }
        if (rightState == GLFW_RELEASE) keyPressedRight = false;

        chessBoardShader->UploadUniformFloat2("u_selected", glm::ivec2(selected[1], selected[0]));

        RenderCommands::DrawIndex(chessBoardVertexArray, GL_TRIANGLES);

        chessBoardVertexArray->Unbind();
        chessBoardShader->Unbind();
        glfwSwapBuffers(m_window);
    }

    return EXIT_SUCCESS;
}