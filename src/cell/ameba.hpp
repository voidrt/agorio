#pragma once
#include <raylib.h>

#include "../constants.hpp"
#include "../utils.hpp"

struct Ameba
{
    Vector2 velocity;
    float speed;
    Vector2 position;
    float size;
    Color color;
    int id;
    void Move();
    void Steer(const Grid &worldGrid, const std::vector<Ameba> &amebaColony);
    void Eat(Grid &worldGrid);
    void Draw() const;

    explicit Ameba() : position{}, velocity{}, speed{kAmebaBaseSpeed}, size{kAmebaBaseSize}, color{RAYWHITE}, id{0}
    {
    };
};
