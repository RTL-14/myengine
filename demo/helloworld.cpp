#include <iostream>
#include "Engine.h"
#include <windows.h>
#include <thread>
#include <functional>
#include "Types.h"

using namespace myEngine;

int main( int argc, const char* argv[] ) {
    Engine engine;

    engine.Startup();
    
    const char* name1 = "face1";
    const char* path1 = engine.ResolvePath(R"(C:\Users\ldefa\Desktop\Coding\myengine\assets\sprites\face2.png)");
    engine.LoadTexture(name1, path1);

    const char* name2 = "face2";
    const char* path2 = engine.ResolvePath(R"(C:\Users\ldefa\Desktop\Coding\myengine\assets\sprites\face.png)");
    engine.LoadTexture(name2, path2);

    const char* sc1= "s1";
    const char* path3 = engine.ResolvePath(R"(C:\Users\ldefa\Desktop\Coding\myengine\assets\scripts\script1.lua)");
    engine.LoadScript(sc1, path3);

    const char* sc2 = "s2";
    const char* path4 = engine.ResolvePath(R"(C:\Users\ldefa\Desktop\Coding\myengine\assets\scripts\script2.lua)");
    engine.LoadScript(sc2, path4);

    int Face1 = engine.createE();
    int Face2 = engine.createE();

    Sprite s1 = {
        .sprite_name = name1,
        .x = 0,
        .y = 0,
        .z = 1,
        .scale = 20
    };
    Sprite s2 = {
        .sprite_name = name2,
        .x = -150,
        .y = -80,
        .z = 0,
        .scale = 20
    };
    Entity e1 = {
        .sprite = s1,
        .script = {.name = sc1}
    };
    Entity e2 = {
        .sprite = s2,
        .script = {.name = sc2}
    };

    engine.setE(Face1, e1);
    engine.setE(Face2, e2);

    engine.RunGameLoop([&]() {
        engine.Draw(); 
    });

    engine.Shutdown();

    return 0;
}