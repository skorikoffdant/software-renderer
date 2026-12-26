#include <SDL.h>
#include <iostream>
#include <exception>

#include "Application.hpp"

int main(int argc, char* argv[])
{
    try
    {
        sandbox::Application application(800, 600);

        application.run();
    }
    catch (const std::exception& exception)
    {
        std::cerr << exception.what() << '\n';

        return 1;
    }

    return 0;
}