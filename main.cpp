#include <raylib.h>
#include "src/constants.hpp"
#include "src/utils.hpp"

static bool isPaused = false;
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
            grid[i][j].reserve(kParticleCount / (kRows * kColumns));
        }
    }
}


static void InitSimulation()
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    SetTargetFPS(60);

    InitWindow(kWindowWidth, kWindowHeight, "Agorio");
    SetWindowState(FLAG_FULLSCREEN_MODE);
}


int main()
{
    InitSimulation();
    AllocateVectorSpace();

    while (!WindowShouldClose())
    {
        Utils::HandleSimulationControl(camera, isPaused);
        BeginDrawing();
        BeginMode2D(camera);

        ClearBackground(BLACK);

        DrawCircleV(kWorldCenter, kParticleBaseSize, RED);

        if (isPaused)
        {
            for (int i{}; i < kRows; ++i)
            {
                for (int j{}; j < kColumns; ++j)
                {
                    DrawRectangleLines(kColumnWidth * static_cast<int>(j), kRowHeight * static_cast<int>(i), kColumnWidth, kRowHeight, DARKGRAY);
                }
            }
        }

        DrawRectangleLines(0,0,kWorldWidth,kWorldHeight,LIGHTGRAY);
        EndMode2D();
        EndDrawing();
    }

    return 0;
}
