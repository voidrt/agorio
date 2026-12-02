#include "food.hpp"

#include <raylib.h>

#include "../constants.hpp"

void Food::Draw() const
{
    DrawCircleV(this->position, kFoodSize, this->color);
}
