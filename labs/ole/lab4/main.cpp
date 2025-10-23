#include <iostream>
#include "lab4.h"

int main(int argc, char *argv[])
{
    Lab4 app("lab4", "1.0");

    if(app.Init() == EXIT_FAILURE)
    {
        std::cout << "Not good" << std::endl;
        return EXIT_FAILURE;
    }
    return app.Run();
}