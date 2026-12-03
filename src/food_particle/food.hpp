#pragma once
#include <raylib.h>


struct Food
{
    Vector2 position;
    int id;
    Color color;

    void Draw() const;

    explicit Food() : position(), color(RAYWHITE), id{} {}
};
