#include <iostream>
#include "Application.h"

int main() 
{
    Application app("Graphics Assignment", "1.0");
    if(app.Init(800, 600) == EXIT_FAILURE)
    {
        std::cerr << "Initialization failed." << std::endl;
        return EXIT_FAILURE;
    }
    return app.Run();
}