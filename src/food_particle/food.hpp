#pragma once
#include <raylib.h>


struct Food
{
    Vector2 position;
    Color color;

    void Draw() const;

    explicit Food() : position(), color(RAYWHITE) {}
};
