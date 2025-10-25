#include <iostream>
#include "Lab2Application.h"

int main(int argc, char *argv[])
{
    Lab2Application app("Lab2", "1.0");

    if(app.Init() == EXIT_FAILURE)
    {
        std::cout << "Not good" << std::endl;
        return EXIT_FAILURE;
    }
    return app.Run();
}