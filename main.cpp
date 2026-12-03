#include <raylib.h>
#include "src/constants.hpp"
#include "src/utils.hpp"
#include "src/cell/ameba.hpp"
#include "src/food_particle/food.hpp"

static bool isPaused = false;
static std::vector<Food> cellFoodSupply(3 * kColumns * kRows);
static std::vector<Ameba> amebaColony(std::floor((kColumns * kRows)/5.0f));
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
            grid[i][j].reserve((4 * kColumns * kRows) / (kRows * kColumns));
        }
    }
}

static void InitiateFoodSupply()
{
    int id = 1;
    for (Food &food : cellFoodSupply)
    {
        const float posX = Utils::GetRandomFValue(kFoodSize, kWorldWidth - kFoodSize);
        const float posY = Utils::GetRandomFValue(kFoodSize, kWorldHeight - kFoodSize);

        food.position = {posX,posY};
        food.color.r = GetRandomValue(0, 255);
        food.color.g = GetRandomValue(0, 255);
        food.color.b = GetRandomValue(0, 255);
        food.color.a = 255;
        food.id = -id;

        const int gridPosX = std::floor(posX / kGridCellSize);
        const int gridPosY = std::floor(posY / kGridCellSize);
        grid[gridPosY][gridPosX].push_back(food.id);
        ++id;
    }
}

static void InitiateAmebaColony()
{
    int id = 1;
    for (Ameba &ameba : amebaColony)
    {
        const float posX = Utils::GetRandomFValue(kAmebaBaseSize, kWorldWidth - kAmebaBaseSize);
        const float posY = Utils::GetRandomFValue(kAmebaBaseSize, kWorldHeight - kAmebaBaseSize);
        const float velocityX = Utils::GetRandomFValue(-kWorldWidth, kWorldWidth);
        const float velocityY = Utils::GetRandomFValue(-kWorldHeight, kWorldHeight);
        const int colorIndex = GetRandomValue(0, 3);

        ameba.position = {posX,posY};
        ameba.velocity = {velocityX, velocityY};
        ameba.color = kAmebaColors[colorIndex];
        ameba.id = id;

        const int gridPosX = std::floor(posX / kGridCellSize);
        const int gridPosY = std::floor(posY / kGridCellSize);
        grid[gridPosY][gridPosX].push_back(ameba.id);

        ++id;
    }
}

static void SpawnNewFood()
{
    const int newFoodId = (3 * kRows * kColumns) + GetRandomValue(0, 100);
    Food thisFood;

    const float posX = Utils::GetRandomFValue(kFoodSize, kWorldWidth - kFoodSize);
    const float posY = Utils::GetRandomFValue(kFoodSize, kWorldHeight - kFoodSize);

    thisFood.position = {posX,posY};
    thisFood.color.r = GetRandomValue(100, 255);
    thisFood.color.g = GetRandomValue(100, 255);
    thisFood.color.b = GetRandomValue(100, 255);
    thisFood.color.a = 255;
    thisFood.id = 0-newFoodId;
    cellFoodSupply.push_back(thisFood);


    const int gridPosX = std::floor(posX / kGridCellSize);
    const int gridPosY = std::floor(posY / kGridCellSize);
    grid[gridPosY][gridPosX].push_back(thisFood.id);
}

static void InitSimulation()
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    SetTargetFPS(60);

    InitWindow(kWindowWidth, kWindowHeight, "Agorio");
    SetWindowState(FLAG_FULLSCREEN_MODE);

    AllocateVectorSpace();
    InitiateFoodSupply();
    InitiateAmebaColony();
}

static void ClearWorldGrid()
{
    for (int i{}; i < kRows; ++i)
    {
        for (int j{}; j < kColumns; ++j)
        {
            grid[i][j].clear();
        }
    }
}

static void PopulateWorldGrid()
{

    for (const Ameba &ameba : amebaColony)
    {
        const int gridPosX = std::floor(ameba.position.x / kGridCellSize);
        const int gridPosY = std::floor(ameba.position.y / kGridCellSize);
        grid[gridPosY][gridPosX].push_back(ameba.id);
    }
    for (const Food &food : cellFoodSupply)
    {
        const int gridPosX = std::floor(food.position.x / kGridCellSize);
        const int gridPosY = std::floor(food.position.y / kGridCellSize);
        grid[gridPosY][gridPosX].push_back(food.id);
    }
}

static void RunSimulation(float &timeCounter)
{

    ClearWorldGrid();

    if (timeCounter >= 300.0f*kDeltaTime)
    {
        SpawnNewFood();
        timeCounter -= 300.0f*kDeltaTime;
    }

    PopulateWorldGrid();

    for (Ameba &ameba : amebaColony)
    {
        ameba.Steer(grid, amebaColony);
    }

    for (Ameba &ameba : amebaColony)
    {
        ameba.Move();
    }
}

static void DrawSimulation()
{
    DrawRectangleLines(0, 0, kWorldWidth, kWorldHeight,LIGHTGRAY);

    for (const Food food : cellFoodSupply) { DrawRectangleV({food.position.x - (kFoodSize/2.0f),food.position.y - (kFoodSize/2.0f)}, {kFoodSize, kFoodSize}, food.color); }
    for (const Ameba ameba : amebaColony) { ameba.Draw(); }

    if (isPaused)
    {
        for (int i{}; i < kRows; ++i)
        {
            for (int j{}; j < kColumns; ++j)
            {
                DrawRectangleLines(kGridCellSize * j, kGridCellSize * i, kGridCellSize, kGridCellSize, DARKGRAY);
            }
        }
    }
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
        ClearBackground({11,11,23,255});
        BeginMode2D(camera);

        DrawText(TextFormat("FPS: %d", GetFPS()), 1, 1 - 500, 200, RAYWHITE);

        if (!isPaused) RunSimulation(timeCounter);
        DrawSimulation();


        EndMode2D();
        EndDrawing();
    }

    return 0;
}
