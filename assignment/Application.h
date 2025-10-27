#include "GLFWApplication.h"
#include "GeometricTools.h"
#include "VertexBuffer/VertexBuffer.h"
#include "IndexBuffer/IndexBuffer.h"
#include "VertexArray/VertexArray.h"
#include "BufferAttribute/BufferAttribute.h"
#include "BufferLayout/BufferLayout.h"
#include "Shaders/Shader.h"
#include "RenderCommands.h"
#include "PerspectiveCamera.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/common.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <unordered_map>

struct Unit {
    glm::vec3 position;
    glm::vec3 color;
};


class Application : public GLFWApplication {
public:
    Application(const std::string& name, const std::string& version)
        : GLFWApplication(name, version) {};
    unsigned Run() const override;
private:
    bool Occupied(const glm::vec3& position, const std::vector<Unit> team1, const std::vector<Unit> team2) const;
    int positionToGridIndex(const glm::vec3& pos, float cellSizeX, float cellSizeY) const {
        int col = static_cast<int>((pos.x + 1.0f) / cellSizeX);
        int row = static_cast<int>((pos.z + 1.0f) / cellSizeY);
        return row * 8 + col;
    }
    mutable std::unordered_map<int, Unit*> occupiedCells;
};
