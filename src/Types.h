#pragma once

#include <iostream>
#include <string>
#include <complex>

#include "glm/glm.hpp"

namespace myEngine {
	typedef double real;
	typedef std::string string;
	
    struct Sprite { const char* sprite_name; int x, y, z, scale; };
	struct Script { const char* name; };
    struct Entity { Sprite sprite; Script script; };

    enum input_code
    {
        space = 32,

        right = 262,
        left,
        down,
        up,

        a = 65,
        s = 83,
        d = 68,
        z = 90,
        x = 88,
        c = 67,

        escape = 256,
        enter
    };

    enum component_code
    {
        sprite = 0,
        script = 1
    };
}