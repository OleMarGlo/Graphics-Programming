#include <iostream>
#include "lab3.h"

int main(int argc, char *argv[])
{
    Lab3 app("Lab3", "1.0");

    if(app.Init() == EXIT_FAILURE)
    {
        std::cout << "Not good" << std::endl;
        return EXIT_FAILURE;
    }
    return app.Run();
}