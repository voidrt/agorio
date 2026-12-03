#include "ameba.hpp"

void Ameba::Draw() const
{
    DrawCircleV(this->position, this->size, this->color);
}

void Ameba::Move()
{
    this->position += (Vector2Normalize((this->velocity)) * this->speed) * kDeltaTime;
    this->position = Utils::VectorMod(this->position, {kWorldWidth, kWorldHeight});
}

void Ameba::Eat(Grid& worldGrid)
{
}

void Ameba::Steer(const Grid& worldGrid, const std::vector<Ameba>& amebaColony)
{
    Vector2 predatorEvasion{};
    Vector2 foodAttraction{};

    const int gridPosX = std::floor(this->position.x / kGridCellSize);
    const int gridPosY = std::floor(this->position.y / kGridCellSize);

    for (int i{-1}; i <= 1; ++i)
    {
        for (int j{-1}; j <= 1; ++j)
        {
            const int warpProtectedGridX = ((gridPosX + i) + kColumns) % (kColumns);
            const int warpProtectedGridY = ((gridPosY + j) + kRows) % (kRows);

            for (const int otherId : worldGrid[warpProtectedGridY][warpProtectedGridX])
            {
                if (otherId == this->id) continue;
                if (otherId > 0)
                {
                    const Ameba& otherAmeba = amebaColony[otherId-1];
                    const float distanceToOtherSqr = Vector2LengthSqr(this->position - otherAmeba.position) - (this->size);
                    if (distanceToOtherSqr > 1.0f && distanceToOtherSqr < 62500.0f)
                    {
                        predatorEvasion += ((this->position - otherAmeba.position) / (distanceToOtherSqr)*(distanceToOtherSqr));
                    }
                }
            }
        }
    }
    predatorEvasion = Vector2Normalize(predatorEvasion) * this->speed;
    this->velocity += predatorEvasion;
}
