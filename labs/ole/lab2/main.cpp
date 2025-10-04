#include <iostream>

int main(int argc, char *argv[])
{
    GLFWApplication app("Lab2", "1.0");

    if(app.Init() == EXIT_FAILURE)
    {
        std::cout << "Not good" << std::endl;
    }
}