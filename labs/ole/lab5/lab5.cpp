#include "lab5.h"
#include <glm/gtc/matrix_transform.hpp>

unsigned Lab5::Run() const {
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
    uniform float u_ambientStrength;

    void main() {
        vec2 uv = fract(v_TexCoord);
        float i = floor(uv.x * 8.0);
        float j = floor(uv.y * 8.0);

        float checker = mod(i + j, 2.0);

        vec3 checkerColor = mix(vec3(1.0), vec3(0.0), checker);
        vec4 texColor = texture(u_Texture, v_TexCoord);

        FragColor = mix(vec4(checkerColor, 1.0), texColor, 0.9) * u_ambientStrength;
    }
)";

    const std::string cubeVertexShaderSrc = R"(
        #version 430 core

        layout(location = 0) in vec3 position;
        layout(location = 1) in vec3 i_normal;

        uniform mat4 u_model;
        uniform mat4 u_ViewProjection;

        out vec3 vs_position;
        out vec4 vs_normal;
        out vec4 vs_fragPosition;

        void main() {
            gl_Position = u_ViewProjection * u_model * vec4(position, 1.0);
            vs_position = position;
            vs_normal = normalize(u_model * vec4(i_normal, 1.0));
            vs_fragPosition = u_model * vec4(position, 1.0);
        }
    )";

    const std::string cubeFragmentShaderSrc = R"(
        #version 430 core

        layout(binding = 1) uniform samplerCube u_Texture;

        in vec3 vs_position;
        in vec4 vs_normal;
        in vec4 vs_fragPosition;

        uniform vec3 u_cameraPosition;
        uniform vec3 u_lightSourcePosition;
        uniform float u_specularStrength = 0.5f;
        uniform float u_diffuseStrength;
        
        out vec4 color;
        
        void main() {
            vec4 texColor = texture(u_Texture, vs_position);

            vec3 lightDirection = normalize(vec3(u_lightSourcePosition - vs_fragPosition.xyz));
            float diffuseStrength = max(dot(lightDirection, vs_normal.xyz), 0.0f) * u_diffuseStrength;

            vec3 reflectedLight = normalize(reflect(-lightDirection, vs_normal.xyz));
            vec3 observerDirection = normalize(u_cameraPosition - vs_fragPosition.xyz);
            float specFactor = pow(max(dot(observerDirection, reflectedLight), 0.0), 12);
            float specular = specFactor * u_specularStrength;

            color = vec4(texColor.rgb, 1.0) * 1.0 + diffuseStrength + specular;
        }
    )";

    glm::vec4 backgroundColor(0.529f, 0.808f, 0.922f, 1.0f);
    RenderCommands::SetClearColor(backgroundColor);

    auto cubeShader = std::make_shared<Shader>(cubeVertexShaderSrc, cubeFragmentShaderSrc);

    auto shader = std::make_shared<Shader>(vertexShaderSrc, fragmentShaderSrc);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    auto cameraPosition = glm::vec3(0.0f, 3.0f, 5.0f);

    PerspectiveCamera::Frustrum frustrum = {45.0f, -1.0f, 1.0f, 1.0f, -10.0f};
    PerspectiveCamera camera(frustrum, cameraPosition,
                             glm::vec3(0.0f, 0.0f, 0.0f),
                             glm::vec3(0.0f, 1.0f, 0.0f));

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

    auto cube = GeometricTools::UnitCube3D24WNormals;
    auto cubeIndices = GeometricTools::UnitCube3DTopologyTriangles24;

    auto cubeIndexBuffer = std::make_shared<IndexBuffer>(cubeIndices.data(), cubeIndices.size());
    auto cubeBufferLayout = BufferLayout({
        {ShaderDataType::Float3, "position"},
        {ShaderDataType::Float3, "i_normal"},
    });
    auto cubeVertexBuffer = std::make_shared<VertexBuffer>(cube.data(), cube.size() * sizeof(float));
    cubeVertexBuffer->SetLayout(cubeBufferLayout);

    auto cubeVertexArray = std::make_shared<VertexArray>();
    cubeVertexArray->AddVertexBuffer(cubeVertexBuffer);
    cubeVertexArray->SetIndexBuffer(cubeIndexBuffer);

    float rotationX = 0.0f;
    float rotationY = 0.0f;
    float rotationZ = 0.0f;

    TextureManager* textureManager = TextureManager::GetInstance();
    std::string cubeTexturePath = std::string(TEXTURES_DIR) + "cube_texture.png";

    std::string floorTexturePath = std::string(TEXTURES_DIR) + "floor_texture.png";
    if (!textureManager->LoadTexture2DRGBA("floorTexture", floorTexturePath, 0, true)) {
        std::cerr << "Failed to load floor texture from: " << floorTexturePath << std::endl;
        return -1;
    }

    if (!textureManager->LoadCubeMapRGBA("cubeTexture", cubeTexturePath, 1, true)) {
        std::cerr << "Failed to load cubemap texture from: " << cubeTexturePath << std::endl;
        return -1;
    }



    glEnable(GL_DEPTH_TEST);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    while (!glfwWindowShouldClose(m_window)) {
        static float time = 0.0f;
        time += 0.01f;

        float cycle = 0.5f * (sin(time) + 1.0f);

        glm::vec4 lightColor(1.0f, 1.0f, 1.0f, 1.0f);
        glm::vec4 darkColor(0.0f, 0.0f, 0.0f, 1.0f);
        glm::vec4 bgColor = glm::mix(darkColor, lightColor, cycle);
        
        RenderCommands::SetClearColor(bgColor);

        float ambientStrength = glm::mix(0.2f, 1.0f, cycle);


        glfwPollEvents();

        RenderCommands::Clear();
        shader->Bind();

        RenderCommands::SetPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        RenderCommands::SetSolidMode(GL_FRONT_AND_BACK, GL_FILL);
        vertexArray->Bind();

        if (glfwGetKey(m_window, GLFW_KEY_UP) == GLFW_PRESS)    rotationX -= 0.05f;
        if (glfwGetKey(m_window, GLFW_KEY_DOWN) == GLFW_PRESS)  rotationX += 0.05f;
        if (glfwGetKey(m_window, GLFW_KEY_LEFT) == GLFW_PRESS)  rotationY -= 0.05f;
        if (glfwGetKey(m_window, GLFW_KEY_RIGHT) == GLFW_PRESS) rotationY += 0.05f;

        glm::mat4 modelMatrix = glm::mat4(1.0f);

        modelMatrix = glm::translate(modelMatrix, glm::vec3(0.0f, -0.5f, 0.0f));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(4.0f, 0.0f, 3.0f));

        shader->UploadUniformMat4("u_projection", camera.GetProjectionMatrix());
        shader->UploadUniformMat4("u_view", camera.GetViewMatrix());
        shader->UploadUniformMat4("u_model", modelMatrix);
        shader->UploadUniformInt("u_Texture", 0);
        shader->UploadUniformFloat("u_ambientStrength", ambientStrength);

        RenderCommands::DrawIndex(vertexArray, GL_TRIANGLES);

        vertexArray->Unbind();
        shader->Unbind();

        cubeShader->Bind();
        cubeVertexArray->Bind();
        
        glm::vec4 cubeTint = glm::vec4(1.0f, 1.0f, 1.0f, 0.7f);

        if (glfwGetKey(m_window, GLFW_KEY_1) == GLFW_PRESS) cubeTint = glm::vec4(1.0f, 1.0f, 1.0f, 0.7f); // white
        if (glfwGetKey(m_window, GLFW_KEY_2) == GLFW_PRESS) cubeTint = glm::vec4(1.0f, 0.2f, 0.2f, 0.7f); // red
        if (glfwGetKey(m_window, GLFW_KEY_3) == GLFW_PRESS) cubeTint = glm::vec4(0.2f, 1.0f, 0.2f, 0.7f); // green
        if (glfwGetKey(m_window, GLFW_KEY_4) == GLFW_PRESS) cubeTint = glm::vec4(0.2f, 0.2f, 1.0f, 0.7f); // blue

        if (glfwGetKey(m_window, GLFW_KEY_KP_ADD) == GLFW_PRESS || glfwGetKey(m_window, GLFW_KEY_EQUAL) == GLFW_PRESS) {
            cubeTint.a = glm::clamp(cubeTint.a + 0.01f, 0.0f, 1.0f);
        }
        if (glfwGetKey(m_window, GLFW_KEY_KP_SUBTRACT) == GLFW_PRESS || glfwGetKey(m_window, GLFW_KEY_MINUS) == GLFW_PRESS) {
            cubeTint.a = glm::clamp(cubeTint.a - 0.01f, 0.0f, 1.0f);
        }

        glm::vec3 move(0.0f);
        if (glfwGetKey(m_window, GLFW_KEY_W) == GLFW_PRESS) move.z -= 1.0f;
        if (glfwGetKey(m_window, GLFW_KEY_S) == GLFW_PRESS) move.z += 1.0f;
        if (glfwGetKey(m_window, GLFW_KEY_A) == GLFW_PRESS) move.x -= 1.0f;
        if (glfwGetKey(m_window, GLFW_KEY_D) == GLFW_PRESS) move.x += 1.0f;
        if (glfwGetKey(m_window, GLFW_KEY_Q) == GLFW_PRESS) move.y -= 1.0f;
        if (glfwGetKey(m_window, GLFW_KEY_E) == GLFW_PRESS) move.y += 1.0f;

        if (glm::length(move) > 0.0f) {
            move = glm::normalize(move) * 0.1f; // Adjust speed as necessary
            cameraPosition += move;
            camera.SetPosition(cameraPosition);
        }

        glm::mat4 cubeModelMatrix = glm::mat4(1.0f);

        glm::mat4 cubeModel = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 1.0f, -2.0f));
        cubeModel = glm::scale(cubeModel, glm::vec3(1.0f));

        cubeModel = glm::rotate(cubeModel, rotationX, glm::vec3(1.0f, 0.0f, 0.0f));
        cubeModel = glm::rotate(cubeModel, rotationY, glm::vec3(0.0f, 1.0f, 0.0f));
        cubeModel = glm::rotate(cubeModel, rotationZ, glm::vec3(0.0f, 0.0f, 1.0f));

        cubeShader->UploadUniformMat4("u_model", cubeModel);
        cubeShader->UploadUniformMat4("u_ViewProjection", camera.GetViewProjectionMatrix());
        cubeShader->UploadUniformInt("u_Texture", 1);
        cubeShader->UploadUniformFloat3("u_lightSourcePosition", camera.GetPosition());
        cubeShader->UploadUniformFloat3("u_cameraPosition", camera.GetPosition());
        cubeShader->UploadUniformFloat("u_specularStrength", 0.5f);
        cubeShader->UploadUniformFloat("u_diffuseStrength", 0.5f);

        RenderCommands::DrawIndex(cubeVertexArray, GL_TRIANGLES);
        
        cubeVertexArray->Unbind();

        glfwSwapBuffers(m_window);
    }

    return EXIT_SUCCESS;
}