#include "Application.h"


unsigned Application::Run() const 
{
    constexpr float CUBE_SCALE = 0.1f;
    constexpr float UNIT_LEVITATE_HEIGHT = 0.1f;
    constexpr float ZOOM_MIN = 0.5f;
    constexpr float ZOOM_MAX = 5.0f;

    constexpr long DIVISION_X = 8, DIVISION_Y = 8;
    constexpr int TOTAL_UNITS = 16;

    // Compile Shaders
    auto chessBoardShader = std::make_shared<Shader>(boardVertexShader, boardFragmentShader);
    auto cubeShader = std::make_shared<Shader>(cubeVertexShaderSrc, cubeFragmentShaderSrc);

    // OpenGL settings needed for drawing
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_DEPTH_TEST);

    // Load Textures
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

    PerspectiveCamera::Frustrum frustrum = {45.0f, -1.0f, 1.0f, 1.0f, -10.0f};
    PerspectiveCamera camera(frustrum, 
        glm::vec3(0.0f, 3.0f, 5.0f),
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f)
    );

    // Generate the grid with index drawing
    auto grid = GeometricTools::UnitGridGeometry2DWTCoords<DIVISION_X, DIVISION_Y>::Vertices;
    auto indices = GeometricTools::UnitGridTopologyTriangles<DIVISION_X, DIVISION_Y>::indices;

    // Create buffers and layout in the Shader
    auto gridIndexBuffer = std::make_shared<IndexBuffer>(indices.data(), indices.size());
    auto gridBufferLayout = BufferLayout({
        {ShaderDataType::Float2, "position"},
        {ShaderDataType::Float2, "texCoord"}
    });

    // Create vertex buffer
    auto gridVertexBuffer = std::make_shared<VertexBuffer>(grid.data(), grid.size() * sizeof(float));

    // Set layout
    gridVertexBuffer->SetLayout(gridBufferLayout);

    // Create vertex array and bind buffers
    auto chessBoardVertexArray = std::make_shared<VertexArray>();
    chessBoardVertexArray->AddVertexBuffer(gridVertexBuffer);
    chessBoardVertexArray->SetIndexBuffer(gridIndexBuffer);

    // Create cube geometry
    auto cubeVertices = GeometricTools::UnitCubeWithTexture;
    auto cubeIndices = GeometricTools::UnitCubeIndices;

    // Create cube buffers and layout in the Shader
    auto cubeIndexBuffer = std::make_shared<IndexBuffer>(cubeIndices.data(), cubeIndices.size());
    auto cubeBufferLayout = BufferLayout({
        {ShaderDataType::Float3, "position"},
        {ShaderDataType::Float2, "texCoord"}
    });

    // Create cube vertex buffer
    auto cubeVertexBuffer = std::make_shared<VertexBuffer>(cubeVertices.data(), cubeVertices.size() * sizeof(float));
    cubeVertexBuffer->SetLayout(cubeBufferLayout);

    // Create cube vertex array and bind buffers
    auto cubeVertexArray = std::make_shared<VertexArray>();
    cubeVertexArray->AddVertexBuffer(cubeVertexBuffer);
    cubeVertexArray->SetIndexBuffer(cubeIndexBuffer);

    // Precompute cell sizes 
    const float cellSizeX = 2.0f / static_cast<float>(DIVISION_X);
    const float cellSizeZ = 2.0f / static_cast<float>(DIVISION_Y);

    const float levitate = 0.1f;

    // Lambda to convert grid coordinates to board coordinates
    auto toBoardCoords = [cellSizeX, cellSizeZ](int row, int col, float levitate) {
        const float x = -1.0f + (static_cast<float>(col) + 0.5f) * cellSizeX;
        const float z = -1.0f + (static_cast<float>(row) + 0.5f) * cellSizeZ;
        return glm::vec3(x, levitate, z);
    };

    std::vector<Unit> redTeam;
    std::vector<Unit> blueTeam;

    redTeam.reserve(TOTAL_UNITS);
    blueTeam.reserve(TOTAL_UNITS);

    // Create red team units
    for (int row = 0; row < 2; ++row) {
        for (int col = 0; col < 8; ++col) {
            auto pos = toBoardCoords(row, col, levitate);
            redTeam.push_back({ pos, glm::vec3(1.0f, 0.0f, 0.0f) });
            occupiedCells[positionToGridIndex(pos, cellSizeX, cellSizeZ)] = &redTeam.back();
        }
    }

    // Create blue team units
    for (int row = 6; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            auto pos = toBoardCoords(row, col, levitate);
            blueTeam.push_back({ pos, glm::vec3(0.0f, 0.0f, 1.0f) });
            occupiedCells[positionToGridIndex(pos, cellSizeX, cellSizeZ)] = &blueTeam.back();
        }
    }

    int selected[2] = {0, 0};

    // State for keypresses
    bool keyPressedUp = false, keyPressedDown = false, 
        keyPressedLeft = false, keyPressedRight = false,
        selectPiece = false, enterPressed = false,
        changeTexture = false, useTextures = false;

    static glm::vec3 selectedUnitPos = glm::vec3(999.0f);
    
    // Camera control variables
    float orbitAngle = 0.0f;
    float orbitRadius = 5.0f;
    float zoom = 1.0f;

    while (!glfwWindowShouldClose(m_window)) {
        glfwPollEvents();
        // Clear the screen
        RenderCommands::Clear();

        // Set polygon mode to fill
        RenderCommands::SetPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        RenderCommands::SetSolidMode(GL_FRONT_AND_BACK, GL_FILL);

        bool changeTexturePressedNow = glfwGetKey(m_window, GLFW_KEY_T) == GLFW_PRESS;

        if (changeTexturePressedNow && !changeTexture) {
            useTextures = !useTextures;
        }

        changeTexture = changeTexturePressedNow;

        // Handle camera controls before drawing as this will affect the view matrix
        if (glfwGetKey(m_window, GLFW_KEY_Q) == GLFW_PRESS) 
            glfwSetWindowShouldClose(m_window, true);

        if (glfwGetKey(m_window, GLFW_KEY_P) == GLFW_PRESS) {
            zoom -= 0.05f; 
            if (zoom < ZOOM_MIN) zoom = ZOOM_MIN;
        }
        if (glfwGetKey(m_window, GLFW_KEY_O) == GLFW_PRESS) {
            zoom += 0.05f;
            if (zoom > ZOOM_MAX) zoom = ZOOM_MAX; 
        }
        if (glfwGetKey(m_window, GLFW_KEY_L) == GLFW_PRESS) orbitAngle -= 0.02f;
        if (glfwGetKey(m_window, GLFW_KEY_H) == GLFW_PRESS) orbitAngle += 0.02f;

        // Rotate around the origin based on orbit angle and radius
        float camX = sin(orbitAngle) * orbitRadius;
        float camZ = cos(orbitAngle) * orbitRadius;
        float camY = 3.0f;

        glm::vec3 basePosition = glm::vec3(camX, camY, camZ);
        glm::vec3 lookAtPoint = glm::vec3(0.0f, 0.0f, 0.0f);
        glm::vec3 direction = glm::normalize(lookAtPoint - basePosition);

        // Set the zoom of the camera
        float zoomDistance = orbitRadius * zoom;
        glm::vec3 zoomedPosition = lookAtPoint + direction * (-zoomDistance);

        // Update camera position
        camera.SetPosition(zoomedPosition);
        
        // Bind the chessboard shader and vertex array for drawing
        chessBoardShader->Bind();
        chessBoardVertexArray->Bind();

        // Set texture uniforms for shader
        chessBoardShader->UploadUniformInt("u_useTexture", useTextures ? 1 : 0);
        chessBoardShader->UploadUniformInt("u_texture", 1);
        chessBoardShader->UploadUniformMat4("u_projection", camera.GetProjectionMatrix());
        chessBoardShader->UploadUniformMat4("u_view", camera.GetViewMatrix());
        chessBoardShader->UploadUniformMat4("u_model", glm::mat4(1.0f));

        // Current state of the arrow keys
        int upState = glfwGetKey(m_window, GLFW_KEY_UP);
        int downState = glfwGetKey(m_window, GLFW_KEY_DOWN);
        int leftState = glfwGetKey(m_window, GLFW_KEY_LEFT);
        int rightState = glfwGetKey(m_window, GLFW_KEY_RIGHT);

        // Handle piece selection
        if (upState == GLFW_PRESS && !keyPressedUp) {
            selected[0] = (selected[0] < DIVISION_Y - 1) ? selected[0] + 1 : 0;
            keyPressedUp = true;
        }
        if (upState == GLFW_RELEASE) keyPressedUp = false;

        if (downState == GLFW_PRESS && !keyPressedDown) {
            selected[0] = (selected[0] > 0) ? selected[0] - 1 : DIVISION_Y - 1;
            keyPressedDown = true;
        }
        if (downState == GLFW_RELEASE) keyPressedDown = false;

        if (leftState == GLFW_PRESS && !keyPressedLeft) {
            selected[1] = (selected[1] > 0) ? selected[1] - 1 : DIVISION_X - 1;
            keyPressedLeft = true;
        }
        if (leftState == GLFW_RELEASE) keyPressedLeft = false;

        if (rightState == GLFW_PRESS && !keyPressedRight) {
            selected[1] = (selected[1] < DIVISION_X - 1) ? selected[1] + 1 : 0;
            keyPressedRight = true;
        }
        if (rightState == GLFW_RELEASE) keyPressedRight = false;
        
        glm::vec3 targetPos = toBoardCoords(selected[0], selected[1], levitate);

        bool enterPressedNow = glfwGetKey(m_window, GLFW_KEY_ENTER) == GLFW_PRESS;

        if (enterPressedNow && !enterPressed) {
            int targetIdx = positionToGridIndex(targetPos, cellSizeX, cellSizeZ);
            
            if (!selectPiece) {
                // Try to select a unit at target position
                if (occupiedCells.find(targetIdx) != occupiedCells.end()) {
                    selectedUnitPos = occupiedCells[targetIdx]->position;
                    selectPiece = true;
                }
            } else {
                // Try to move the selected unit
                int oldIdx = positionToGridIndex(selectedUnitPos, cellSizeX, cellSizeZ);
                
                if (occupiedCells.find(targetIdx) == occupiedCells.end()) {
                    // Target cell is empty, move the unit
                    Unit* unitToMove = occupiedCells[oldIdx];
                    occupiedCells.erase(oldIdx);
                    unitToMove->position = targetPos;
                    occupiedCells[targetIdx] = unitToMove;
                }
                // Deselect regardless of whether move succeeded
                selectedUnitPos = glm::vec3(999.0f);
                selectPiece = false;
            }
        }

        // Make sure you cant hold enter to repeatedly select/move
        enterPressed = enterPressedNow;

        chessBoardShader->UploadUniformFloat2("u_selected", glm::ivec2(selected[1], selected[0]));

        RenderCommands::DrawIndex(chessBoardVertexArray, GL_TRIANGLES);

        // Done drawing the chessboard for this frame
        chessBoardVertexArray->Unbind();
        chessBoardShader->Unbind();

        // Bind the units shader and vertex array for drawing
        cubeShader->Bind();
        cubeVertexArray->Bind();

        // Set texture uniforms
        cubeShader->UploadUniformInt("u_useTexture", useTextures ? 1 : 0);
        cubeShader->UploadUniformInt("u_Texture", 1);

        // Draw red team units
        for (const auto& unit : redTeam) {

            // Set up the model matrix for the unit
            glm::mat4 model = glm::translate(glm::mat4(1.0f), unit.position);

            // Scale down the cube, as the default is between -0.5 to 0.5 (1 unit size)
            model = glm::scale(model, glm::vec3(CUBE_SCALE));

            // Upload matricies to the shader
            cubeShader->UploadUniformMat4("u_projection", camera.GetProjectionMatrix());
            cubeShader->UploadUniformMat4("u_view", camera.GetViewMatrix());
            cubeShader->UploadUniformMat4("u_model", model);

            // If this unit is at the target position and not the selected unit, color it green
            if (unit.position == targetPos && unit.position != selectedUnitPos)
                cubeShader->UploadUniformFloat3("u_color", glm::vec3(0.0f, 1.0f, 0.0f));
            // If this unit is the selected unit, color it yellow
            else if (unit.position == selectedUnitPos)
                cubeShader->UploadUniformFloat3("u_color", glm::vec3(1.0f, 1.0f, 0.0f));
            // Default the color is the unit's own
            else
                cubeShader->UploadUniformFloat3("u_color", unit.color);

            RenderCommands::DrawIndex(cubeVertexArray, GL_TRIANGLES);
        }

        // Draw blue team units
        for (const auto& unit : blueTeam) {

            // Set up the model matrix for the unit
            glm::mat4 model = glm::translate(glm::mat4(1.0f), unit.position);

            // Scale down the cube, as the default is between -0.5 to 0.5 (1 unit size)
            model = glm::scale(model, glm::vec3(CUBE_SCALE));

            // Upload matricies to the shader
            cubeShader->UploadUniformMat4("u_projection", camera.GetProjectionMatrix());
            cubeShader->UploadUniformMat4("u_view", camera.GetViewMatrix());
            cubeShader->UploadUniformMat4("u_model", model);

            // If this unit is at the target position and not the selected unit, color it green
            if (unit.position == targetPos && unit.position != selectedUnitPos)
                cubeShader->UploadUniformFloat3("u_color", glm::vec3(0.0f, 1.0f, 0.0f));
            // If this unit is the selected unit, color it yellow
            else if (unit.position == selectedUnitPos)
                cubeShader->UploadUniformFloat3("u_color", glm::vec3(1.0f, 1.0f, 0.0f));
            // Default the color is the unit's own
            else
                cubeShader->UploadUniformFloat3("u_color", unit.color);

            // Draw the cube
            RenderCommands::DrawIndex(cubeVertexArray, GL_TRIANGLES);
        }

        // Done drawing units for this frame
        cubeVertexArray->Unbind();
        cubeShader->Unbind();

        glfwSwapBuffers(m_window);
    }

    return EXIT_SUCCESS;
}