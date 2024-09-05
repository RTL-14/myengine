#include <iostream>
#include "GraphicsManager.h"
#include "Engine.h"
#include <windows.h>
#include <thread>

int main( int argc, const char* argv[] ) {
    Engine engine;
    int i = 0;

    engine.Startup();
    
    engine.RunGameLoop();

    engine.Shutdown();

    return 0;
}