#include "Ameba.hpp"

void Ameba::Draw() const
{
    DrawCircleV(this->position, this->size, this->color);
}

void Ameba::Move( )
{
    this->position +=(Vector2Normalize((this->velocity)) * this->speed) *kDeltaTime;
    this->position = Utils::VectorMod(this->position, {kWorldWidth, kWorldHeight});

}

void Ameba::Eat() {}

void Ameba::Steer(Grid worldGrid, std::vector<Ameba> amebaColony) {}