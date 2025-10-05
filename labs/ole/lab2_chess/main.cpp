#include <iostream>
#include "Chess.h"

int main(int argc, char *argv[])
{
    Chess app("Lab2", "1.0");

    if(app.Init() == EXIT_FAILURE)
    {
        std::cout << "Not good" << std::endl;
        return EXIT_FAILURE;
    }
    return app.Run();
}