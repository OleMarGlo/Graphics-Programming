#include "lab4.h"
#include <glm/gtc/matrix_transform.hpp>
#include <stb_image.h>

unsigned Lab4::Run() const {
    const long DivisionX = 8, DivisionY = 8;

    const std::string vertexShaderSrc = R"(
        #version 410 core
        layout(location = 0) in vec3 position;
        layout(location = 1) in vec2 texCoord;
        uniform mat4 u_projection;
        uniform mat4 u_view;
        uniform mat4 u_model;

        out vec2 v_TexCoord;

        void main() {
            gl_Position = u_projection * u_view * u_model * vec4(position.x, 0.0, position.y, 1.0);
            v_TexCoord = texCoord;
        }
    )";

    const std::string fragmentShaderSrc = R"(
        #version 410 core
        out vec4 FragColor;

        in vec2 v_TexCoord;

        uniform sampler2D u_Texture;

        void main() {
            FragColor = texture(u_Texture, v_TexCoord);
        }
    )";

    auto shader = std::make_shared<Shader>(vertexShaderSrc, fragmentShaderSrc);
    shader->Bind();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    float fov = glm::radians(45.0f);
    float aspect = 1.0f;
    float near = 1.0f;
    float far = -10.0f;

    glm::mat4 projectionMatrix = glm::perspective(fov, aspect, near, far);
    glm::vec3 cameraPos   = glm::vec3(0.0f, 3.0f, 5.0f);
    glm::vec3 cameraTarget= glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 cameraUp    = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::mat4 viewMatrix  = glm::lookAt(cameraPos, cameraTarget, cameraUp);

    auto floor = GeometricTools::UnitGridGeometry2DWTCoords<DivisionX, DivisionY>::Vertices;
    auto indices = GeometricTools::UnitGridTopologyTriangles<DivisionX, DivisionY>::indices;

    auto floorIndexBuffer = std::make_shared<IndexBuffer>(indices.data(), indices.size());
    auto floorBufferLayout = BufferLayout({
        {ShaderDataType::Float2, "position"},
        {ShaderDataType::Float2, "texCoord"},
    });
    auto floorVertexBuffer = std::make_shared<VertexBuffer>(floor.data(), floor.size() * sizeof(float));
    floorVertexBuffer->SetLayout(floorBufferLayout);

    auto vertexArray = std::make_shared<VertexArray>();
    vertexArray->AddVertexBuffer(floorVertexBuffer);
    vertexArray->SetIndexBuffer(floorIndexBuffer);

    float rotationX = 0.0f;
    float rotationY = 0.0f;
    float rotationZ = 0.0f;

    GLuint slot = 0;
    this->LoadTexture(std::string(TEXTURES_DIR) + std::string("floor_texture.png"), slot);


    while (!glfwWindowShouldClose(window)) {

        glfwPollEvents();

        RenderCommands::Clear();

        RenderCommands::SetPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        RenderCommands::SetSolidMode(GL_FRONT_AND_BACK, GL_FILL);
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
        

        glm::mat4 modelMatrix = glm::mat4(1.0f);

        modelMatrix = glm::translate(modelMatrix, glm::vec3(0.0f, -0.5f, 0.0f));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(5.0f, 1.0f, 5.0f));

        modelMatrix = glm::rotate(modelMatrix, rotationY, glm::vec3(0.0f, 1.0f, 0.0f));
        modelMatrix = glm::rotate(modelMatrix, rotationX, glm::vec3(1.0f, 0.0f, 0.0f));
        modelMatrix = glm::rotate(modelMatrix, rotationZ, glm::vec3(0.0f, 0.0f, 1.0f));
                
        shader->UploadUniformMat4("u_projection", projectionMatrix);
        shader->UploadUniformMat4("u_view", viewMatrix);
        shader->UploadUniformMat4("u_model", modelMatrix);
        shader->UploadUniformInt("u_Texture", slot);

        RenderCommands::DrawIndex(vertexArray, GL_TRIANGLES);

        vertexArray->Unbind();
        glfwSwapBuffers(window);
    }

    return EXIT_SUCCESS;
}

GLuint Lab4::LoadTexture(const std::string& filepath, GLuint slot) const {
    int width, height, bpp;
    auto pixels = stbi_load(filepath.c_str(), &width, &height, &bpp, STBI_rgb_alpha);
    if (!pixels) {
        std::cerr << "Failed to load texture: " << filepath << std::endl;
        return 0;
    }

    GLuint tex;
    glGenTextures(1, &tex);

    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, tex);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    if (pixels) {
        stbi_image_free(pixels);
    }

    return tex;
}