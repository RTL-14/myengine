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

    //const char* name2 = "face2";
    //const char* path2 = engine.ResolvePath(R"(C:\Users\ldefa\Desktop\Coding\myengine\assets\sprites\face.png)");
    //engine.LoadTexture(name2, path2);

    int Face1 = engine.createE();
    //int Face2 = engine.createE();

    Sprite s1 = {
        .sprite_name = name1,
        .x = 0,
        .y = 0,
        .z = 1,
        .scale = 20
    };
    //Sprite s2 = {
    //    .sprite_name = name2,
    //    .x = -100,
    //    .y = -80,
    //    .z = 0,
    //    .scale = 20
    //};
    Entity e1 = {
        .sprite = s1,
        .script = NULL
    };
    //Entity e2 = {
    //   .sprite = s2,
    //   .script = NULL
    //};

    engine.setE(Face1, e1);
    //engine.setE(Face2, e2);

    engine.RunGameLoop([&]() { 
        Entity e1 = engine.getE(Face1);
        if (engine.KeyPressed(input_code::up)) {
            e1.sprite.y += 2;
        }
        if (engine.KeyPressed(input_code::down)) {
            e1.sprite.y -= 2;
        }
        if (engine.KeyPressed(input_code::right)) {
            e1.sprite.x += 2;
        }
        if (engine.KeyPressed(input_code::left)) {
            e1.sprite.x -= 2;
        }
        engine.setE(Face1, e1);
        /*
        Entity e2 = engine.getE(Face2);
        if(e2.sprite.x == -100 && e2.sprite.y < 80){
            e2.sprite.y += 1;
        }
        if (e2.sprite.x < 100 && e2.sprite.y == 80) {
            e2.sprite.x += 1;
        }
        if (e2.sprite.x == 100 && e2.sprite.y > -80) {
            e2.sprite.y -= 1;
        }
        if (e2.sprite.x > -100 && e2.sprite.y == -80) {
            e2.sprite.x -= 1;
        }
        engine.setE(Face2, e2);
        */
        engine.Draw(); 
        });

    engine.Shutdown();

    return 0;
}