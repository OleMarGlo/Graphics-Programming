#include "lab3.h"
#include <glm/gtc/matrix_transform.hpp>

unsigned Lab3::Run() const {
    const long DivisionX = 8, DivisionY = 8;

    const std::string vertexShaderSrc = R"(
        #version 410 core
        layout(location = 0) in vec3 position;
        uniform mat4 u_projection;
        uniform mat4 u_view;
        uniform mat4 u_model;

        void main() {
            gl_Position = u_projection * u_view * u_model * vec4(position, 1.0);
        }
    )";

    const std::string fragmentShaderSrc = R"(
        #version 410 core
        out vec4 FragColor;

        void main() {
            FragColor = vec4(0.2, 0.7, 1.0, 1.0); // light blue
        }
    )";

    float fov = glm::radians(45.0f);
    float aspect = 1.0f;
    float near = 1.0f;
    float far = -10.0f;

    glm::mat4 projectionMatrix = glm::perspective(fov, aspect, near, far);
    glm::vec3 cameraPos   = glm::vec3(0.0f, 0.0f, 5.0f);
    glm::vec3 cameraTarget= glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 cameraUp    = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::mat4 viewMatrix  = glm::lookAt(cameraPos, cameraTarget, cameraUp);

    glm::mat4 modelMatrix = glm::mat4(1.0f);
    modelMatrix = glm::translate(modelMatrix, glm::vec3(0.0f, 0.0f, 0.0f));
    modelMatrix = glm::rotate(modelMatrix, glm::radians(0.0f), glm::vec3(0.0f, 0.0f, 1.0f));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(1.0f, 1.0f, 1.0f));

    auto cubeShader = std::make_shared<Shader>(vertexShaderSrc, fragmentShaderSrc);
    cubeShader->Bind();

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

    bool keyPressedUp = false, keyPressedDown = false, keyPressedLeft = false, keyPressedRight = false;

    float rotationX = 0.0f;
    float rotationY = 0.0f;
    float rotationZ = 0.0f;

    while (!glfwWindowShouldClose(window)) {

        glfwPollEvents();
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        vertexArray->Bind();

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) cameraPos.z -= 0.15f;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) cameraPos.z += 0.15f;
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) cameraPos.x -= 0.25f;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) cameraPos.x += 0.25f;

        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)    rotationX -= 0.05f;
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)  rotationX += 0.05f;
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)  rotationY -= 0.05f;
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) rotationY += 0.05f;
        if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) rotationZ -= 0.05f;
        if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) rotationZ += 0.05f;

        viewMatrix = glm::lookAt(cameraPos, cameraTarget, cameraUp);
        
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glDrawElements(GL_TRIANGLES, cubeIndicies.size(), GL_UNSIGNED_INT, nullptr);

        glm::mat4 modelMatrix = glm::mat4(1.0f);
        // First rotate around Y (global up), then X (global right)
        modelMatrix = glm::rotate(modelMatrix, rotationY, glm::vec3(0.0f, 1.0f, 0.0f));
        modelMatrix = glm::rotate(modelMatrix, rotationX, glm::vec3(1.0f, 0.0f, 0.0f));
        modelMatrix = glm::rotate(modelMatrix, rotationZ, glm::vec3(0.0f, 0.0f, 1.0f));
                
        cubeShader->UploadUniformMat4("u_projection", projectionMatrix);
        cubeShader->UploadUniformMat4("u_view", viewMatrix);
        cubeShader->UploadUniformMat4("u_model", modelMatrix);

        vertexArray->Unbind();
        glfwSwapBuffers(window);
    }

    return EXIT_SUCCESS;
}
