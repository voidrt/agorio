#include <raylib.h>
#include "src/constants.hpp"
#include "src/utils.hpp"
#include "src/food_particle/food.hpp"

static bool isPaused = false;
static std::vector<Food> cellFoodSupply(3 * kColumns * kRows);
static Grid grid{};
static Camera2D camera = {
    .offset = {.x = kWindowWidth / 2.0f, .y = kWindowHeight / 2.0f},
    .target = {.x = kWorldWidth / 2.0f, .y = kWorldHeight / 2.0f},
    .rotation = 0,
    .zoom = 1.0f
};

static void AllocateVectorSpace()
{
    for (size_t i{}; i < kRows; ++i)
    {
        for (size_t j{}; j < kColumns; ++j)
        {
            grid[i][j].reserve((3 * kColumns * kRows) / (kRows * kColumns));
        }
    }
}

static void InitiateFoodSupply()
{
    for (int i{}; i < cellFoodSupply.size() / sizeof(Food); ++i)
    {
        const float posX = Utils::GetRandomFValue(kFoodSize, kWorldWidth - kFoodSize);
        const float posY = Utils::GetRandomFValue(kFoodSize, kWorldHeight - kFoodSize);

        cellFoodSupply[i].position = {posX,posY};
        cellFoodSupply[i].color.r = GetRandomValue(0, 255);
        cellFoodSupply[i].color.g = GetRandomValue(0, 255);
        cellFoodSupply[i].color.b = GetRandomValue(0, 255);
        cellFoodSupply[i].color.a = 255;


        const int gridPosX = std::floor(posX / kGridCellSize);
        const int gridPosY = std::floor(posY / kGridCellSize);
        grid[gridPosY][gridPosX].push_back(-i);
    }
}

static void SpawnNewFood()
{
    const int newFoodId = (kRows * kColumns) + GetRandomValue(0, 100);
    Food thisFood = {};

    const float posX = Utils::GetRandomFValue(kFoodSize, kWorldWidth - kFoodSize);
    const float posY = Utils::GetRandomFValue(kFoodSize, kWorldHeight - kFoodSize);

    thisFood.position = {posX,posY};
    thisFood.color.r = GetRandomValue(100, 255);
    thisFood.color.g = GetRandomValue(100, 255);
    thisFood.color.b = GetRandomValue(100, 255);
    thisFood.color.a = 255;
    cellFoodSupply.push_back(thisFood);


    const int gridPosX = std::floor(posX / kGridCellSize);
    const int gridPosY = std::floor(posY / kGridCellSize);
    grid[gridPosY][gridPosX].push_back(-newFoodId);
}

static void InitSimulation()
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    SetTargetFPS(60);

    InitWindow(kWindowWidth, kWindowHeight, "Agorio");
    SetWindowState(FLAG_FULLSCREEN_MODE);

    AllocateVectorSpace();
    InitiateFoodSupply();
}


int main()
{
    InitSimulation();
    float timeCounter = 0;
    while (!WindowShouldClose())
    {
        timeCounter += kDeltaTime;
        Utils::HandleSimulationControl(camera, isPaused);
        BeginDrawing();
        BeginMode2D(camera);

        ClearBackground(BLACK);

        for (const Food food : cellFoodSupply) { DrawRectangleV({food.position.x - (kFoodSize/2.0f),food.position.y - (kFoodSize/2.0f)}, {kFoodSize, kFoodSize}, food.color); }

        DrawCircleV(kWorldCenter, kParticleMaxSize, RAYWHITE);

        if (isPaused)
        {
            for (int i{}; i < kRows; ++i)
            {
                for (int j{}; j < kColumns; ++j)
                {
                    DrawRectangleLines(kGridCellSize * static_cast<int>(j), kGridCellSize * static_cast<int>(i), kGridCellSize, kGridCellSize, DARKGRAY);
                }
            }
        }

        if (timeCounter >= 300.0f*kDeltaTime)
        {
            SpawnNewFood();
            timeCounter -= 300.0f*kDeltaTime;
        }

        DrawRectangleLines(0, 0, kWorldWidth, kWorldHeight,LIGHTGRAY);
        EndMode2D();
        EndDrawing();
    }

    return 0;
}
