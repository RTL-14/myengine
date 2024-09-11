#include <iostream>
#include "Engine.h"
#include <windows.h>
#include <thread>
#include <functional>

int main( int argc, const char* argv[] ) {
    Engine engine;

    engine.Startup();
    
    //going to print "Hi!!" when spacebar is pressed
    engine.RunGameLoop([&]() { std::cout << "Hi!!\n"; });

    engine.Shutdown();

    return 0;
}