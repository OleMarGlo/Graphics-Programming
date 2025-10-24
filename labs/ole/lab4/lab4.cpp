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
        out vec3 fragPos;

        void main() {
            gl_Position = u_projection * u_view * u_model * vec4(position, 1.0);
            v_TexCoord = texCoord;
            fragPos = vec3(position);
        }
    )";

const std::string fragmentShaderSrc = R"(
    #version 410 core

    in vec2 v_TexCoord;
    out vec4 FragColor;

    uniform sampler2D u_Texture;

    void main() {
        vec2 uv = fract(v_TexCoord);
        float i = floor(uv.x * 8.0);
        float j = floor(uv.y * 8.0);

        float checker = mod(i + j, 2.0);

        vec3 checkerColor = mix(vec3(1.0), vec3(0.0), checker);
        vec4 texColor = texture(u_Texture, v_TexCoord);

        FragColor = mix(vec4(checkerColor, 1.0), texColor, 0.9);
    }
)";

    const std::string cubeVertexShaderSrc = R"(
        #version 430 core

        layout(location = 0) in vec3 position;

        uniform mat4 u_model;
        uniform mat4 u_ViewProjection;

        out vec3 vs_position;

        void main() {
            gl_Position = u_ViewProjection * u_model * vec4(position, 1.0);
            vs_position = position;
        }
    )";

    const std::string cubeFragmentShaderSrc = R"(
        #version 430 core
        layout(binding = 1) uniform samplerCube u_Texture;

        in vec3 vs_position;
        uniform vec4 u_Tint;
        out vec4 color;

        void main() {
            vec4 texColor = texture(u_Texture, vs_position);
            color = vec4(texColor.rgb, 0.7) * u_Tint;
        }
    )";

    glm::vec4 backgroundColor(0.529f, 0.808f, 0.922f, 1.0f);
    RenderCommands::SetClearColor(backgroundColor);

    auto cubeShader = std::make_shared<Shader>(cubeVertexShaderSrc, cubeFragmentShaderSrc);

    auto shader = std::make_shared<Shader>(vertexShaderSrc, fragmentShaderSrc);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    float fov = glm::radians(45.0f);
    float aspect = 1.0f;
    float near = 1.0f;
    float far = 100.0f;

    glm::mat4 projectionMatrix = glm::perspective(fov, aspect, near, far);
    
    glm::vec3 cameraPos = glm::vec3(0.0f, 3.0f, 5.0f);
    glm::vec3 cameraTarget = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 cameraUp    = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::mat4 viewMatrix  = glm::lookAt(cameraPos, cameraTarget, cameraUp);

    auto floor = GeometricTools::UnitGridGeometry2DWTCoords<DivisionX, DivisionY>::Vertices;
    auto indices = GeometricTools::UnitGridTopologyTriangles<DivisionX, DivisionY>::indices;

    auto floorIndexBuffer = std::make_shared<IndexBuffer>(indices.data(), indices.size());
    auto floorBufferLayout = BufferLayout({
        {ShaderDataType::Float3, "position"},
        {ShaderDataType::Float2, "texCoord"},
    });
    auto floorVertexBuffer = std::make_shared<VertexBuffer>(floor.data(), floor.size() * sizeof(float));
    floorVertexBuffer->SetLayout(floorBufferLayout);

    auto vertexArray = std::make_shared<VertexArray>();
    vertexArray->AddVertexBuffer(floorVertexBuffer);
    vertexArray->SetIndexBuffer(floorIndexBuffer);

    auto cube = GeometricTools::UnitCube;
    auto cubeIndices = GeometricTools::UnitCubeIndices;

    auto cubeIndexBuffer = std::make_shared<IndexBuffer>(cubeIndices.data(), cubeIndices.size());
    auto cubeBufferLayout = BufferLayout({
        {ShaderDataType::Float3, "position"},
    });
    auto cubeVertexBuffer = std::make_shared<VertexBuffer>(cube.data(), cube.size() * sizeof(float));
    cubeVertexBuffer->SetLayout(cubeBufferLayout);

    auto cubeVertexArray = std::make_shared<VertexArray>();
    cubeVertexArray->AddVertexBuffer(cubeVertexBuffer);
    cubeVertexArray->SetIndexBuffer(cubeIndexBuffer);

    float rotationX = 0.0f;
    float rotationY = 0.0f;
    float rotationZ = 0.0f;

    this->LoadTexture(std::string(TEXTURES_DIR) + std::string("floor_texture.png"), 0);
    this->LoadCubemap(std::string(TEXTURES_DIR) + std::string("cube_texture.jpg"), 1);

    glEnable(GL_DEPTH_TEST);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    while (!glfwWindowShouldClose(window)) {

        glfwPollEvents();

        RenderCommands::Clear();
        shader->Bind();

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

        shader->UploadUniformMat4("u_projection", projectionMatrix);
        shader->UploadUniformMat4("u_view", viewMatrix);
        shader->UploadUniformMat4("u_model", modelMatrix);
        shader->UploadUniformInt("u_Texture", 0);

        RenderCommands::DrawIndex(vertexArray, GL_TRIANGLES);

        vertexArray->Unbind();
        shader->Unbind();

        cubeShader->Bind();
        cubeVertexArray->Bind();
        
        glm::vec4 cubeTint = glm::vec4(1.0f, 1.0f, 1.0f, 0.7f);

        // Color presets on number keys
        if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) cubeTint = glm::vec4(1.0f, 1.0f, 1.0f, 0.7f); // white
        if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) cubeTint = glm::vec4(1.0f, 0.2f, 0.2f, 0.7f); // red
        if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) cubeTint = glm::vec4(0.2f, 1.0f, 0.2f, 0.7f); // green
        if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS) cubeTint = glm::vec4(0.2f, 0.2f, 1.0f, 0.7f); // blue

        // Optional: adjust alpha with +/- for finer control
        if (glfwGetKey(window, GLFW_KEY_KP_ADD) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_EQUAL) == GLFW_PRESS) {
            cubeTint.a = glm::clamp(cubeTint.a + 0.01f, 0.0f, 1.0f);
        }
        if (glfwGetKey(window, GLFW_KEY_KP_SUBTRACT) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_MINUS) == GLFW_PRESS) {
            cubeTint.a = glm::clamp(cubeTint.a - 0.01f, 0.0f, 1.0f);
        }

        glm::mat4 cubeModelMatrix = glm::mat4(1.0f);
        glm::mat4 viewProjection = projectionMatrix * viewMatrix;

        glm::mat4 cubeModel = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        cubeModel = glm::scale(cubeModel, glm::vec3(1.0f));

        cubeModel = glm::rotate(cubeModel, rotationX, glm::vec3(1.0f, 0.0f, 0.0f));
        cubeModel = glm::rotate(cubeModel, rotationY, glm::vec3(0.0f, 1.0f, 0.0f));
        cubeModel = glm::rotate(cubeModel, rotationZ, glm::vec3(0.0f, 0.0f, 1.0f));

        cubeShader->UploadUniformMat4("u_model", cubeModel);
        cubeShader->UploadUniformMat4("u_ViewProjection", viewProjection);
        cubeShader->UploadUniformInt("u_Texture", 1);
        cubeShader->UploadUniformFloat4("u_Tint", cubeTint);

        RenderCommands::DrawIndex(cubeVertexArray, GL_TRIANGLES);
        
        cubeVertexArray->Unbind();

        glfwSwapBuffers(window);
    }

    return EXIT_SUCCESS;
}

GLuint Lab4::LoadCubemap(const std::string& filepath, GLuint slot) const {
    int width, height, bpp;

    auto pixels = stbi_load(filepath.c_str(), &width, &height, &bpp, STBI_rgb_alpha);
    if (!pixels) {
        std::cerr << "Failed to load texture: " << filepath << std::endl;
        return 0;  
    }

    GLuint tex;
    glGenTextures(1, &tex);

    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_CUBE_MAP, tex);

    for (unsigned int i = 0; i < 6; i++) {
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    }

    //Wrapping
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    //Filtering
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    if (pixels) {
        stbi_image_free(pixels);
    }

    return tex;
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