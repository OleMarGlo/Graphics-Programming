#define GLFW_INCLUDE_NONE
#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

int main(int argc, char **argv) 
{
    // GLFW initialization code (SECTION 2)
  if (!glfwInit())
  {
    std::cerr << "Failed to initialize GLFW" << std::endl;
    glfwTerminate();
    return EXIT_FAILURE;
  }
  // OpenGL initialization code (SECTION 3)

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

  auto window = glfwCreateWindow(640, 480, "hello", NULL, NULL);
  if (window == nullptr) 
  {
    std::cerr << "Failed to initialize window" << std::endl;
    glfwTerminate();
    return EXIT_FAILURE;
  }

  glfwMakeContextCurrent(window);
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
  {
    std::cerr << "Failed to initialize glad" << std::endl;
    glfwTerminate();
    return EXIT_FAILURE;
  }

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  float triangle[3*2] = { // 3 vertices x 2 coordinate components
    -0.5f, -0.5f,
    0.5f, -0.5f,
    0.0f,  0.5f
  };

  float square[6*2] = {
    // First triangle
    -0.5f, -0.5f, // bottom left
     0.5f, -0.5f, // bottom right
     0.5f,  0.5f, // top right
    // Second triangle
    -0.5f, -0.5f, // bottom left
     0.5f,  0.5f, // top right
    -0.5f,  0.5f  // top left
  };

  GLuint triangleVAO, triangleVBO;
  glGenVertexArrays(1, &triangleVAO);
  glGenBuffers(1, &triangleVBO);

  glBindVertexArray(triangleVAO);
  glBindBuffer(GL_ARRAY_BUFFER, triangleVBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(triangle), triangle, GL_STATIC_DRAW);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*2, nullptr);
  glEnableVertexAttribArray(0);

  // Square VAO/VBO
  GLuint squareVAO, squareVBO;
  glGenVertexArrays(1, &squareVAO);
  glGenBuffers(1, &squareVBO);

  glBindVertexArray(squareVAO);
  glBindBuffer(GL_ARRAY_BUFFER, squareVBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(square), square, GL_STATIC_DRAW);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*2, nullptr);
  glEnableVertexAttribArray(0);

  const std::string vertexShaderSrc = R"(
  #version 430 core

  layout(location = 0) in vec2 position;

  void main()
  {
    gl_Position = vec4(position, 0.0, 1.0); // Homogeneous coordinates 3D+1
  }
  )";

  const std::string fragmentShaderSrc = R"(
  #version 430 core

  out vec4 color;
  uniform vec4 shapeColor;
  void main()
  {
    color = shapeColor;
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

  glClearColor(0.5f, 0.0f, 0.0f, 1.0f);

  GLint colorLoc = glGetUniformLocation(shaderProgram, "shapeColor");

  // Application loop code (SECTION 5)
  while (!glfwWindowShouldClose(window)) {
    glfwPollEvents();
    glClear(GL_COLOR_BUFFER_BIT);
    
    glUseProgram(shaderProgram);

    glUniform4f(colorLoc, 1.0f, 0.0f, 0.0f, 1.0f);
    glBindVertexArray(triangleVAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    glUniform4f(colorLoc, 0.0f, 1.0f, 0.0f, 0.3f);
    glBindVertexArray(squareVAO);
    glDrawArrays(GL_TRIANGLES, 0 ,6);

    glfwSwapBuffers(window);
  }

  // Termination code (SECTION 6)
  glfwTerminate();
  return EXIT_SUCCESS;
}
