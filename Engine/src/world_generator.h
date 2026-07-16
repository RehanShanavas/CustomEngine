#pragma once

#include "world.h"


class WorldGenerator
{
public:

    static World GenerateGrid(
        int width,
        int height
    );

};