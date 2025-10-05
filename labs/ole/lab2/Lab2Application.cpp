// Include the grid header
#include "Lab2Application.h"

unsigned Lab2Application::Run() const {
  const long DivisionX = 300, DivisionY = 300;

  const std::string vertexShaderSrc = R"(
    #version 410 core

    layout(location = 0) in vec2 position;
    uniform vec3 color;

    out vec3 vertexColor;

    void main() {
        gl_Position = vec4(position, 0.0, 1.0);
        vertexColor = color;
    }
  )";

  const std::string fragmentShaderSrc = R"(
    #version 410 core

    in vec3 vertexColor;
    out vec4 FragColor;

    void main() {
        FragColor = vec4(vertexColor, 1.0);
    }
  )";

  auto vertexShader = glCreateShader(GL_VERTEX_SHADER);
  const GLchar* vss = vertexShaderSrc.c_str();
  glShaderSource(vertexShader, 1, &vss, nullptr);
  glCompileShader(vertexShader);
  GLint success;
  glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
  if (!success) {
    char infoLog[512];
    glGetShaderInfoLog(vertexShader, 512, nullptr, infoLog);
    std::cerr << "Vertex shader compilation failed:\n" << infoLog << std::endl;
    glfwTerminate();
    return EXIT_FAILURE;
  }

  auto fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
  const GLchar* fss = fragmentShaderSrc.c_str();
  glShaderSource(fragmentShader, 1, &fss, nullptr);
  glCompileShader(fragmentShader);
  glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
  if (!success) {
    char infoLog[512];
    glGetShaderInfoLog(fragmentShader, 512, nullptr, infoLog);
    std::cerr << "Fragment shader compilation failed:\n" << infoLog << std::endl;
    glfwTerminate();
    return EXIT_FAILURE;
  }

  auto shaderProgram = glCreateProgram();
  glAttachShader(shaderProgram, vertexShader);
  glAttachShader(shaderProgram, fragmentShader);
  glLinkProgram(shaderProgram);
  glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
  if (!success) {
    char infoLog[512];
    glGetProgramInfoLog(shaderProgram, 512, nullptr, infoLog);
    std::cerr << "Shader program linking failed:\n" << infoLog << std::endl;
    glfwTerminate();
    return EXIT_FAILURE;
  }

  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);

  glUseProgram(shaderProgram);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  const auto grid = GeometricTools::UnitGridGeometry2D<DivisionX, DivisionY>::Vertices;
  const auto indices = GeometricTools::UnitGridTopologyTriangles<DivisionX, DivisionY>::indices;

  // Create VAO and VBO for the grid
  GLuint gridVAO, gridVBO, gridEBO;
  glGenVertexArrays(1, &gridVAO);
  glGenBuffers(1, &gridVBO);
  glGenBuffers(1, &gridEBO);

  glBindVertexArray(gridVAO);

  // Bind and buffer grid vertex positions
  glBindBuffer(GL_ARRAY_BUFFER, gridVBO);
  glBufferData(
      GL_ARRAY_BUFFER,
      grid.size() * sizeof(float),
      grid.data(),
      GL_STATIC_DRAW
  );

  // Position attribute (location = 0)
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, (void*)0);
  glEnableVertexAttribArray(0);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, gridEBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

  int squareColorLocation = glGetUniformLocation(shaderProgram, "color");
  int indicesPerSquare = 6;

  while (!glfwWindowShouldClose(window)) {
      glfwPollEvents();
      glClear(GL_COLOR_BUFFER_BIT);

      glBindVertexArray(gridVAO);

      for (int i = 0; i < DivisionY; ++i) {
          for (int j = 0; j < DivisionX; ++j) {
              int squareIndex = i * DivisionX + j;
              if ((i + j) % 2 != 0) {
                  glUniform3f(squareColorLocation, 1.0f, 1.0f, 1.0f);
              } else {
                  glUniform3f(squareColorLocation, 0.0f, 0.0f, 0.0f);
              }
              glDrawElements(
                  GL_TRIANGLES,
                  indicesPerSquare,
                  GL_UNSIGNED_INT,
                  (void*)(squareIndex * indicesPerSquare * sizeof(unsigned int))
              );
          }
      }

      glfwSwapBuffers(window);
  }
  return EXIT_SUCCESS;
}