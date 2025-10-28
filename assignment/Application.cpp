#include "Application.h"


unsigned Application::Run() const 
{
    const long DivisionX = 8, DivisionY = 8;
    const int TotalUnits = 16;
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

    auto cubeShader = std::make_shared<Shader>(cubeVertexShaderSrc, cubeFragmentShaderSrc);

    const std::string vertexShaderSrc = R"(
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

const std::string fragmentShaderSrc = R"(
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

    auto grid = GeometricTools::UnitGridGeometry2DWTCoords<DivisionX, DivisionY>::Vertices;
    auto indices = GeometricTools::UnitGridTopologyTriangles<DivisionX, DivisionY>::indices;

    auto gridIndexBuffer = std::make_shared<IndexBuffer>(indices.data(), indices.size());
    auto gridBufferLayout = BufferLayout({
        {ShaderDataType::Float2, "position"},
        {ShaderDataType::Float2, "texCoord"}
    });
    auto gridVertexBuffer = std::make_shared<VertexBuffer>(grid.data(), grid.size() * sizeof(float));
    gridVertexBuffer->SetLayout(gridBufferLayout);

    auto chessBoardVertexArray = std::make_shared<VertexArray>();
    chessBoardVertexArray->AddVertexBuffer(gridVertexBuffer);
    chessBoardVertexArray->SetIndexBuffer(gridIndexBuffer);

    float orbitAngle = 0.0f;
    float orbitRadius = 5.0f;
    float zoom = 1.0f;

    auto cubeVerticies = GeometricTools::UnitCubeWithTexture;
    auto cubeIndicies = GeometricTools::UnitCubeIndices;

    auto cubeIndexBuffer = std::make_shared<IndexBuffer>(cubeIndicies.data(), cubeIndicies.size());
    auto cubeBufferLayout = BufferLayout({
        {ShaderDataType::Float3, "position"},
        {ShaderDataType::Float2, "texCoord"}
    });
    auto cubeVertexBuffer = std::make_shared<VertexBuffer>(cubeVerticies.data(), cubeVerticies.size() * sizeof(float));
    cubeVertexBuffer->SetLayout(cubeBufferLayout);

    auto cubeVertexArray = std::make_shared<VertexArray>();
    cubeVertexArray->AddVertexBuffer(cubeVertexBuffer);
    cubeVertexArray->SetIndexBuffer(cubeIndexBuffer);

    const float cellSizeX = 2.0f / static_cast<float>(DivisionX);
    const float cellSizeZ = 2.0f / static_cast<float>(DivisionY);

    auto toBoardCoords = [cellSizeX, cellSizeZ](int row, int col) {
        const float x = -1.0f + (static_cast<float>(col) + 0.5f) * cellSizeX;
        const float z = -1.0f + (static_cast<float>(row) + 0.5f) * cellSizeZ;
        return glm::vec3(x, 0.0f, z);
    };

    std::vector<Unit> redTeam;
    std::vector<Unit> blueTeam;

    const float levitate = 0.1f;

    redTeam.reserve(TotalUnits);
    blueTeam.reserve(TotalUnits);


    for (int row = 0; row < 2; ++row) {
        for (int col = 0; col < 8; ++col) {
            auto pos = toBoardCoords(row, col);
            pos.y += levitate;
            redTeam.push_back({ pos, glm::vec3(1.0f, 0.0f, 0.0f) });
            occupiedCells[positionToGridIndex(pos, cellSizeX, cellSizeZ)] = &redTeam.back();
        }
    }

    for (int row = 6; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            auto pos = toBoardCoords(row, col);
            pos.y += levitate;
            blueTeam.push_back({ pos, glm::vec3(0.0f, 0.0f, 1.0f) });
            occupiedCells[positionToGridIndex(pos, cellSizeX, cellSizeZ)] = &blueTeam.back();
        }
    }

    TextureManager* textureManager = TextureManager::GetInstance();
    std::string cubeTexturePath = std::string(TEXTURES_DIR) + "cube_texture.png";
    if (!textureManager->LoadTexture2DRGBA("cubeTexture", cubeTexturePath, 0, true)) {
        std::cerr << "Failed to load texture from: " << cubeTexturePath << std::endl;
        return -1;
    }

    std::string floorTexturePath = std::string(TEXTURES_DIR) + "floor_texture.png";
    if (!textureManager->LoadTexture2DRGBA("floorTexture", floorTexturePath, 1, true)) {
        std::cerr << "Failed to load texture from: " << floorTexturePath << std::endl;
        return -1;
    }
    int selected[2] = {0, 0};
    bool keyPressedUp = false, 
        keyPressedDown = false, 
        keyPressedLeft = false, 
        keyPressedRight = false,
        selectPiece = false,
        enterPressed = false,
        changeTexture = false,
        useTextures = true;

    static glm::vec3 selectedUnitPos = glm::vec3(999.0f);
    
    while (!glfwWindowShouldClose(m_window)) {
        glfwPollEvents();
        RenderCommands::Clear();

        RenderCommands::SetPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        RenderCommands::SetSolidMode(GL_FRONT_AND_BACK, GL_FILL);

        bool changeTexturePressedNow = glfwGetKey(m_window, GLFW_KEY_T) == GLFW_PRESS;

        if (changeTexturePressedNow && !changeTexture) {
            useTextures = !useTextures;
        }

        changeTexture = changeTexturePressedNow;

        if (glfwGetKey(m_window, GLFW_KEY_Q) == GLFW_PRESS) 
            glfwSetWindowShouldClose(m_window, true);

        if (glfwGetKey(m_window, GLFW_KEY_P) == GLFW_PRESS) {
            zoom -= 0.05f; 
            if (zoom < 0.5f) zoom = 0.5f;
        }
        if (glfwGetKey(m_window, GLFW_KEY_O) == GLFW_PRESS) {
            zoom += 0.05f;
            if (zoom > 5.0f) zoom = 5.0f; 
        }
        if (glfwGetKey(m_window, GLFW_KEY_L) == GLFW_PRESS) orbitAngle -= 0.02f;
        if (glfwGetKey(m_window, GLFW_KEY_H) == GLFW_PRESS) orbitAngle += 0.02f;

        float camX = sin(orbitAngle) * orbitRadius;
        float camZ = cos(orbitAngle) * orbitRadius;
        float camY = 3.0f;

        glm::vec3 basePosition = glm::vec3(camX, camY, camZ);
        glm::vec3 lookAtPoint = glm::vec3(0.0f, 0.0f, 0.0f);
        glm::vec3 direction = glm::normalize(lookAtPoint - basePosition);

        float zoomDistance = orbitRadius * zoom;
        glm::vec3 zoomedPosition = lookAtPoint + direction * (-zoomDistance);

        camera.SetPosition(zoomedPosition);
        
        chessBoardShader->Bind();
        chessBoardVertexArray->Bind();

        chessBoardShader->UploadUniformInt("u_useTexture", useTextures ? 1 : 0);
        chessBoardShader->UploadUniformInt("u_texture", 1);
        chessBoardShader->UploadUniformMat4("u_projection", camera.GetProjectionMatrix());
        chessBoardShader->UploadUniformMat4("u_view", camera.GetViewMatrix());
        chessBoardShader->UploadUniformMat4("u_model", glm::mat4(1.0f));

        int upState = glfwGetKey(m_window, GLFW_KEY_UP);
        int downState = glfwGetKey(m_window, GLFW_KEY_DOWN);
        int leftState = glfwGetKey(m_window, GLFW_KEY_LEFT);
        int rightState = glfwGetKey(m_window, GLFW_KEY_RIGHT);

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
        
        glm::vec3 targetPos = toBoardCoords(selected[0], selected[1]);
        targetPos.y += levitate;

        bool enterPressedNow = glfwGetKey(m_window, GLFW_KEY_ENTER) == GLFW_PRESS;

        if (enterPressedNow && !enterPressed) { // only triggers on key down
            if (!selectPiece) {
                for (const auto& unit : redTeam) {
                    if (glm::distance(unit.position, targetPos) < 0.01f) {
                        selectedUnitPos = unit.position;
                        selectPiece = true;
                        break;
                    }
                }
                for (const auto& unit : blueTeam) {
                    if (glm::distance(unit.position, targetPos) < 0.01f) {
                        selectedUnitPos = unit.position;
                        selectPiece = true;
                        break;
                    }
                }
            } else {
                int oldIdx = positionToGridIndex(selectedUnitPos, cellSizeX, cellSizeZ);
                int newIdx = positionToGridIndex(targetPos, cellSizeX, cellSizeZ);

                if (occupiedCells.find(newIdx) == occupiedCells.end()) {
                    Unit* unitToMove = occupiedCells[oldIdx];
                    occupiedCells.erase(oldIdx);
                    unitToMove->position = targetPos;
                    occupiedCells[newIdx] = unitToMove;
                    selectedUnitPos = glm::vec3(999.0f);
                    selectPiece = false;
                } else {
                    selectedUnitPos = glm::vec3(999.0f);
                    selectPiece = false;
                }
            }
        }

        enterPressed = enterPressedNow;

        chessBoardShader->UploadUniformFloat2("u_selected", glm::ivec2(selected[1], selected[0]));

        RenderCommands::DrawIndex(chessBoardVertexArray, GL_TRIANGLES);

        chessBoardVertexArray->Unbind();
        chessBoardShader->Unbind();

        cubeShader->Bind();
        cubeVertexArray->Bind();

        cubeShader->UploadUniformInt("u_useTexture", useTextures ? 1 : 0);
        cubeShader->UploadUniformInt("u_Texture", 1);

        for (const auto& unit : redTeam) {
            glm::mat4 model = glm::translate(glm::mat4(1.0f), unit.position);
            model = glm::scale(model, glm::vec3(0.1f, 0.1f, 0.1f));

            cubeShader->UploadUniformMat4("u_projection", camera.GetProjectionMatrix());
            cubeShader->UploadUniformMat4("u_view", camera.GetViewMatrix());
            cubeShader->UploadUniformMat4("u_model", model);
            if (unit.position == targetPos && unit.position != selectedUnitPos)
                cubeShader->UploadUniformFloat3("u_color", glm::vec3(0.0f, 1.0f, 0.0f));
            else if (unit.position == selectedUnitPos)
                cubeShader->UploadUniformFloat3("u_color", glm::vec3(1.0f, 1.0f, 0.0f));
            else
                cubeShader->UploadUniformFloat3("u_color", unit.color);

            RenderCommands::DrawIndex(cubeVertexArray, GL_TRIANGLES);
        }

        for (const auto& unit : blueTeam) {
            glm::mat4 model = glm::translate(glm::mat4(1.0f), unit.position);
            model = glm::scale(model, glm::vec3(0.1f, 0.1f, 0.1f));

            cubeShader->UploadUniformMat4("u_projection", camera.GetProjectionMatrix());
            cubeShader->UploadUniformMat4("u_view", camera.GetViewMatrix());
            cubeShader->UploadUniformMat4("u_model", model);
            if (unit.position == targetPos && unit.position != selectedUnitPos)
                cubeShader->UploadUniformFloat3("u_color", glm::vec3(0.0f, 1.0f, 0.0f));
            else if (unit.position == selectedUnitPos)
                cubeShader->UploadUniformFloat3("u_color", glm::vec3(1.0f, 1.0f, 0.0f));
            else
                cubeShader->UploadUniformFloat3("u_color", unit.color);

            RenderCommands::DrawIndex(cubeVertexArray, GL_TRIANGLES);
        }
        cubeVertexArray->Unbind();
        cubeShader->Unbind();

        glfwSwapBuffers(m_window);
    }

    return EXIT_SUCCESS;
}