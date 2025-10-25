#include <iostream>
#include "lab5.h"

int main(int argc, char *argv[])
{
    Lab5 app("lab5", "1.0");

    if(app.Init() == EXIT_FAILURE)
    {
        std::cout << "Not good" << std::endl;
        return EXIT_FAILURE;
    }
    return app.Run();
}